/* Main.exe 38CD P-Code 1:1 Pure-C Decompilation — mod03 (mod03_officer_mgmt: Officer Training, Castle Shuffling & Turn Messages, 124 functions) */
#include "../pcode_decomp_internal.h"

/* 45) 18A6:5D04 (0x1E764, Mod 3, 7 insns) — crect_4arg(&DS:91BA, 16, 280, 376, 216) (V49) */
DEF_CRECT_4ARG(decomp_18a6_5d04_init_rect_91ba, 0x91BAu, 16u, 280u, 376u, 216u)

/* mod03 18A6:6B52 (0x1F5B2): return *(u16*)(a0+21) */
Vm38cdStatus decomp_18a6_6b52_get_obj_w21(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    if (out_ret) *out_ret = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 21u));
    return VM38CD_OK;
}

/* mod03 18A6:2A4E (0x1B4AE): *(u16*)(a0+15) = 0 */
Vm38cdStatus decomp_18a6_2a4e_clear_obj_w15(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 15u), 0u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod03 18A6:067E (0x190DE): init rect DS:0x808E via 3B1A:001A */
Vm38cdStatus decomp_18a6_067e_init_rect_808e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x808Eu, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod03 18A6:0056 (0x18AB6): init list DS:0x8074 (cnt=6) via 3B1A:3B7E */
Vm38cdStatus decomp_18a6_0056_init_list_8074(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x8074u, 0x0D7Au, 0x17E6u, 6u, 0x0D56u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x3B1Au, 0x3B7Eu, cargs, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* mod03 18A6:4674 (0x1D0D4): 3B1A:72C6(a0, 45) */
Vm38cdStatus decomp_18a6_4674_wrap_3b1a_72c6_45(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint16_t p[2] = { a0, 45u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x3B1Au, 0x72C6u, p, 2u, &r);
    if (out_ret) *out_ret = (uint16_t)r;
    return st;
}

/* mod03 18A6:30F8 (0x1BB58): if unit active (43B3:3D48), update 33CA + 34CE */
Vm38cdStatus decomp_18a6_30f8_update_active_unit(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t a0 = (nargs >= 1u) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x3D48u, &a0, 1u, &r);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)r != 0u) {
        st = call_sub(vm, 0x43B3u, 0x33CAu, &a0, 1u, &r);
        if (st != VM38CD_OK) return st;
        st = call_sub(vm, 0x43B3u, 0x34CEu, &a0, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* === V72 Batch 27 === */
/* mod00 1055:1ACC (0x1201C) insns=9 */
Vm38cdStatus decomp_1055_1acc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[64] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP_NOFRAME(0x3B1Au, 0x306Eu, 3);
    stk[sp++] = 0x0114u;
    stk[sp++] = 0x7FFFu;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP_NOFRAME(0x3B1Au, 0x49A0u, 3);
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | (uint32_t)stk[sp - 2]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod00 1055:1AFC (0x1204C) insns=9 */
Vm38cdStatus decomp_1055_1afc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[64] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP_NOFRAME(0x3B1Au, 0x306Eu, 3);
    stk[sp++] = 0x0128u;
    stk[sp++] = 0x7FFFu;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP_NOFRAME(0x3B1Au, 0x49A0u, 3);
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | (uint32_t)stk[sp - 2]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod00 1055:71BE (0x1770E) insns=16 */
Vm38cdStatus decomp_1055_71be(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[64] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0007u;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = 2u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (_b == 0u) return VM38CD_ERR_DIV_ZERO; if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] % _b); }
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - _b); }
    stk[sp++] = 0u;
    stk[sp++] = 4u;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP_NOFRAME(0x3B1Au, 0x308Cu, 4);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 96u)); }
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    { uint16_t _i = ((sp > 0) ? stk[--sp] : 0u), _b = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    st = call_sub(vm, 0x1055u, 0x6FD0u, NULL, 0u, &cr); if (st != VM38CD_OK) return st;
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod00 1055:744A (0x1799A) insns=5 */
Vm38cdStatus decomp_1055_744a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[64] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 96u)); }
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    { uint16_t _i = ((sp > 0) ? stk[--sp] : 0u), _b = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | (uint32_t)stk[sp - 2]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod00 1055:75B0 (0x17B00) insns=16 */
Vm38cdStatus decomp_1055_75b0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[64] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0007u;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = 2u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (_b == 0u) return VM38CD_ERR_DIV_ZERO; if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] % _b); }
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - _b); }
    stk[sp++] = 0u;
    stk[sp++] = 4u;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP_NOFRAME(0x3B1Au, 0x308Cu, 4);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 96u)); }
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    { uint16_t _i = ((sp > 0) ? stk[--sp] : 0u), _b = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_CALL_SUB_POP_NOFRAME(0x1055u, 0x73D8u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod00 1055:7852 (0x17DA2) insns=5 */
Vm38cdStatus decomp_1055_7852(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[64] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 96u)); }
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    { uint16_t _i = ((sp > 0) ? stk[--sp] : 0u), _b = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | (uint32_t)stk[sp - 2]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod00 1055:7B4E (0x1809E) insns=5 */
Vm38cdStatus decomp_1055_7b4e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[64] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 96u)); }
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    { uint16_t _i = ((sp > 0) ? stk[--sp] : 0u), _b = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | (uint32_t)stk[sp - 2]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod00 1055:7C48 (0x18198) insns=16 */
Vm38cdStatus decomp_1055_7c48(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[64] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0007u;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = 2u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (_b == 0u) return VM38CD_ERR_DIV_ZERO; if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] % _b); }
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - _b); }
    stk[sp++] = 0u;
    stk[sp++] = 4u;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP_NOFRAME(0x3B1Au, 0x308Cu, 4);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 96u)); }
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    { uint16_t _i = ((sp > 0) ? stk[--sp] : 0u), _b = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_CALL_SUB_POP_NOFRAME(0x1055u, 0x7B04u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod02 18A6:0494 (0x18EF4) insns=5 */
Vm38cdStatus decomp_18a6_0494(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[64] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 96u)); }
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    { uint16_t _i = ((sp > 0) ? stk[--sp] : 0u), _b = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | (uint32_t)stk[sp - 2]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod02 18A6:058E (0x18FEE) insns=16 */
Vm38cdStatus decomp_18a6_058e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[64] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0007u;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = 2u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (_b == 0u) return VM38CD_ERR_DIV_ZERO; if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] % _b); }
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - _b); }
    stk[sp++] = 0u;
    stk[sp++] = 4u;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP_NOFRAME(0x3B1Au, 0x308Cu, 4);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 96u)); }
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    { uint16_t _i = ((sp > 0) ? stk[--sp] : 0u), _b = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_CALL_SUB_POP_NOFRAME(0x18A6u, 0x0456u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod04 18A6:5006 (0x1DA66) insns=17 */
Vm38cdStatus decomp_18a6_5006(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[64] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem));
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u), _v = ((sp > 0) ? stk[--sp] : 0u); vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 66u), _v); }
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u), _v = ((sp > 0) ? stk[--sp] : 0u); vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 68u), _v); }
    stk[sp++] = 0x8001u;
    stk[sp++] = 0u;
    if (sp > 0 && sp < 64) { stk[sp] = stk[sp - 1]; sp++; }
    stk[sp++] = 0u;
    stk[sp++] = 0x01D8u;
    stk[sp++] = 168u;
    if (sp > 0) sp--;
    stk[sp++] = 20u;
    PCODE_CALL_SUB_POP_NOFRAME(0x1055u, 0x0E28u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[486] = (uint8_t)(_v & 0xFFu); lmem[487] = (uint8_t)(_v >> 8); }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | (uint32_t)stk[sp - 2]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod05 18A6:01AE (0x18C0E) insns=5 */
Vm38cdStatus decomp_18a6_01ae(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[64] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 96u)); }
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    { uint16_t _i = ((sp > 0) ? stk[--sp] : 0u), _b = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | (uint32_t)stk[sp - 2]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod05 18A6:4834 (0x1D294) insns=47 */
Vm38cdStatus decomp_18a6_4834(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[64] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem));
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[486] = (uint8_t)(_v & 0xFFu); lmem[487] = (uint8_t)(_v >> 8); }
    stk[sp++] = 0u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x0264u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a == _b) goto L_4850; }
    stk[sp++] = (uint16_t)((uint16_t)lmem[488] | ((uint16_t)lmem[489] << 8));
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    cmp_b = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_v = 1;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a < _b) goto L_484D; }
    stk[sp++] = 0xFFFFu;
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_4872; }
L_484D: ;
    stk[sp++] = (uint16_t)((uint16_t)lmem[488] | ((uint16_t)lmem[489] << 8));
    PCODE_CALL_SUB_POP_NOFRAME(0x18A6u, 0x2850u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[486] = (uint8_t)(_v & 0xFFu); lmem[487] = (uint8_t)(_v >> 8); }
L_4850: ;
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
L_4852: ;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    cmp_b = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_v = 1;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_4871; }
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    PCODE_CALL_SUB_POP_NOFRAME(0x18A6u, 0x275Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 255u;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_486E; }
    stk[sp++] = 0u;
    stk[sp++] = (uint16_t)((uint16_t)lmem[486] | ((uint16_t)lmem[487] << 8));
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    PCODE_CALL_SUB_POP_NOFRAME(0x18A6u, 0x2850u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    cmp_b = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_v = 1;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_4865; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_4865: ;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[484] = (uint8_t)(_v & 0xFFu); lmem[485] = (uint8_t)(_v >> 8); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_486E;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x31CAu, 0x315Eu, 18);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_486E;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_4872; }
L_486E: ;
    { uint16_t _p = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8)); vm->tmp = _p; { uint16_t _v = (uint16_t)(_p + 1u); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); } }
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_4852; }
L_4871: ;
    stk[sp++] = 0xFFFFu;
L_4872: ;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod05 18A6:4CCA (0x1D72A) insns=26 */
Vm38cdStatus decomp_18a6_4cca(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[64] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem));
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x35E4u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
L_4CD3: ;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a == _b) goto L_4CED; }
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    PCODE_CALL_SUB_POP_NOFRAME(0x3B1Au, 0x750Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a == _b) goto L_4CE9; }
    stk[sp++] = 0u;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a == _b) goto L_4CE4; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_4CE4: ;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[486] = (uint8_t)(_v & 0xFFu); lmem[487] = (uint8_t)(_v >> 8); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4CE9;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_4CEE; }
L_4CE9: ;
    stk[sp++] = (uint16_t)((uint16_t)lmem[488] | ((uint16_t)lmem[489] << 8));
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_4CD3; }
L_4CED: ;
    stk[sp++] = 0xFFFFu;
L_4CEE: ;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod05 18A6:4E6E (0x1D8CE) insns=42 */
Vm38cdStatus decomp_18a6_4e6e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[64] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x34ECu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_4E7D;
    stk[sp++] = 0x0001u;
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_4EA9; }
L_4E7D: ;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    stk[sp++] = 114u;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_4E88; }
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x18A6u, 0x4A8Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4E88;
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_4E91; }
L_4E88: ;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    stk[sp++] = 97u;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_4E95; }
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x18A6u, 0x4B2Cu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4E95;
L_4E91: ;
    st = call_sub(vm, 0x18A6u, 0x4E54u, NULL, 0u, &cr); if (st != VM38CD_OK) return st;
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0u;
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_4EA9; }
L_4E95: ;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    stk[sp++] = 54u;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_4E9C; }
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x18A6u, 0x4BBCu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_4E9C: ;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    stk[sp++] = 46u;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_4EA8; }
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x18A6u, 0x4CF2u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_4EA8;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x18A6u, 0x4DD2u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_4EA8: ;
    stk[sp++] = 0x0001u;
L_4EA9: ;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod03 18A6:4154 (0x1CBB4) insns=16 */
Vm38cdStatus decomp_18a6_4154(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[64] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(vm->sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 128u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 128u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    int _rstk[16] = {0}; int _rsp = 0; (void)_rstk; (void)_rsp;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_416A;
    stk[sp++] = 0x013Fu;
    stk[sp++] = 199u;
L_4162: ;
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_CALL_SUB_POP_SAFE(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = 0x0001u;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_SAFE(0x3B1Au, 0x6D9Eu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_rsp > 0) { int _rk = _rstk[--_rsp]; switch (_rk) { case 0: goto R_0; default: break; } }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | (uint32_t)stk[sp - 2]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { if (++_guard > 20000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; } goto L_4170; }
L_416A: ;
    stk[sp++] = 213u;
    stk[sp++] = 133u;
    { if (_rsp >= 16) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_CALL_DEPTH; } _rstk[_rsp++] = 0; if (++_guard > 20000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; } goto L_4162; }
R_0: ;
L_4170: ;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = 0u;
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

/* mod04 18A6:583E (0x1E29E) insns=78 */
Vm38cdStatus decomp_18a6_583e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[64] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem));
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 20u;
    PCODE_CALL_SUB_POP_NOFRAME(0x1055u, 0x0E28u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[484] = (uint8_t)(_v & 0xFFu); lmem[485] = (uint8_t)(_v >> 8); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_584D;
    stk[sp++] = 0u;
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_585F; }
L_584D: ;
    stk[sp++] = 0x3E79u;
    stk[sp++] = 0x3E78u;
    stk[sp++] = 0x3E77u;
    stk[sp++] = 0x3E76u;
    stk[sp++] = 0x3E75u;
    stk[sp++] = 0x3E74u;
    stk[sp++] = 0x3E73u;
    stk[sp++] = 0x3E72u;
    stk[sp++] = 0x3E71u;
    stk[sp++] = 0x3E70u;
    stk[sp++] = (uint16_t)((uint16_t)lmem[484] | ((uint16_t)lmem[485] << 8));
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x440Au, 11);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_585F: ;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[486] = (uint8_t)(_v & 0xFFu); lmem[487] = (uint8_t)(_v >> 8); }
    stk[sp++] = 86u;
    PCODE_CALL_SUB_POP_NOFRAME(0x1055u, 0x0E28u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[484] = (uint8_t)(_v & 0xFFu); lmem[485] = (uint8_t)(_v >> 8); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_5868;
    stk[sp++] = 0u;
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_586A; }
L_5868: ;
    stk[sp++] = (uint16_t)((uint16_t)lmem[484] | ((uint16_t)lmem[485] << 8));
    PCODE_CALL_SUB_POP_NOFRAME(0x18A6u, 0x56D6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_586A: ;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
    stk[sp++] = 0u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
L_586D: ;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    cmp_b = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_v = 1;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_5886; }
    stk[sp++] = 0u;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    stk[sp++] = 10u;
    cmp_b = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_v = 1;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_5879; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_5879: ;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[484] = (uint8_t)(_v & 0xFFu); lmem[485] = (uint8_t)(_v >> 8); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5886;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    { uint16_t _i = ((sp > 0) ? stk[--sp] : 0u), _b = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = (uint16_t)((uint16_t)lmem[486] | ((uint16_t)lmem[487] << 8));
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x4438u, 24);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _p = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8)); vm->tmp = _p; { uint16_t _v = (uint16_t)(_p + 1u); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); } }
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_586D; }
L_5886: ;
    stk[sp++] = (uint16_t)((uint16_t)lmem[486] | ((uint16_t)lmem[487] << 8));
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = 0xFFFFu;
    stk[sp++] = (uint16_t)((uint16_t)lmem[488] | ((uint16_t)lmem[489] << 8));
    PCODE_CALL_SUB_POP_NOFRAME(0x18A6u, 0x577Cu, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    st = call_sub(vm, 0x1055u, 0x5DF8u, NULL, 0u, &cr); if (st != VM38CD_OK) return st;
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = (uint16_t)((uint16_t)lmem[488] | ((uint16_t)lmem[489] << 8));
    if (sp > 0) sp--;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x08AAu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[482] = (uint8_t)(_v & 0xFFu); lmem[483] = (uint8_t)(_v >> 8); }
    stk[sp++] = 0u;
    vm38cd_wr16(vm, vm->ds, 0x08A8u, ((sp > 0) ? stk[--sp] : 0u));
    stk[sp++] = 0xFFFFu;
    vm38cd_wr16(vm, vm->ds, 0x08AAu, ((sp > 0) ? stk[--sp] : 0u));
    stk[sp++] = (uint16_t)((uint16_t)lmem[486] | ((uint16_t)lmem[487] << 8));
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[484] = (uint8_t)(_v & 0xFFu); lmem[485] = (uint8_t)(_v >> 8); }
    PCODE_CALL_SUB_POP_NOFRAME(0x1055u, 0x0E06u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = (uint16_t)((uint16_t)lmem[488] | ((uint16_t)lmem[489] << 8));
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[480] = (uint8_t)(_v & 0xFFu); lmem[481] = (uint8_t)(_v >> 8); }
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[484] = (uint8_t)(_v & 0xFFu); lmem[485] = (uint8_t)(_v >> 8); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_58A5;
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_58AA; }
L_58A5: ;
    stk[sp++] = 0x0001u;
    stk[sp++] = (uint16_t)((uint16_t)lmem[484] | ((uint16_t)lmem[485] << 8));
    if (sp > 0) sp--;
L_58AA: ;
    stk[sp++] = (uint16_t)((uint16_t)lmem[482] | ((uint16_t)lmem[483] << 8));
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod05 18A6:4434 (0x1CE94) insns=40 */
Vm38cdStatus decomp_18a6_4434(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[64] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem));
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1A5Au);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1A5Cu);
    lmem[488] = (uint8_t)((((sp > 0) ? stk[--sp] : 0u)) & 0xFFu);
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    cmp_b = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_v = 1;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_4447; }
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_444C; }
L_4447: ;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    cmp_b = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_v = 1;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a <= _b) goto L_444E; }
L_444C: ;
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_445F; }
L_444E: ;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_4462; }
    stk[sp++] = 0u;
    stk[sp++] = (uint16_t)lmem[488];
    stk[sp++] = (uint16_t)lmem[8];
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_445C; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_445C: ;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[486] = (uint8_t)(_v & 0xFFu); lmem[487] = (uint8_t)(_v >> 8); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4462;
L_445F: ;
    stk[sp++] = 0u;
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_4476; }
L_4462: ;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_4475; }
    stk[sp++] = 0u;
    stk[sp++] = (uint16_t)lmem[488];
    stk[sp++] = (uint16_t)lmem[12];
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a <= _b) goto L_4470; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_4470: ;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[486] = (uint8_t)(_v & 0xFFu); lmem[487] = (uint8_t)(_v >> 8); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4475;
    stk[sp++] = 0u;
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_4476; }
L_4475: ;
    stk[sp++] = 0x0001u;
L_4476: ;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod05 18A6:51EE (0x1DC4E) insns=29 */
Vm38cdStatus decomp_18a6_51ee(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[64] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(vm->sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 138u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 138u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (472));
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x8788u);
    cmp_b = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_v = 1;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a > _b) goto L_51FF; }
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    { if (++_guard > 20000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; } goto L_5204; }
L_51FF: ;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x8788u);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (-472));
L_5204: ;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 168u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x878Au);
    cmp_b = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_v = 1;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a > _b) goto L_520F; }
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    { if (++_guard > 20000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; } goto L_5213; }
L_520F: ;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x878Au);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 168u);
L_5213: ;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x01D8u;
    stk[sp++] = 168u;
    PCODE_PUSH_BP_ADDR(-32);
    PCODE_CALL_SUB_POP_SAFE(0x3B1Au, 0x001Au, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_SAFE(0x3B1Au, 0x1C1Eu, 2);
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = 0u;
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

/* mod00 1055:6588 (0x16AD8) insns=23 */
Vm38cdStatus decomp_1055_6588(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(vm->sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 210u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 210u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP_ADDR(-112);
    PCODE_CALL_SUB_POP_SAFE(0x3B1Au, 0x39F4u, 22);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u); stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = 0x0140u;
    stk[sp++] = 200u;
    PCODE_PUSH_BP_ADDR(-116);
    PCODE_CALL_SUB_POP_SAFE(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-112);
    PCODE_CALL_SUB_POP_SAFE(0x3B1Au, 0x6982u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    st = call_sub(vm, 0x28FDu, 0x3752u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; }
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_65A5;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x37C4u, 1);
    { if (++_guard > 20000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; } goto L_65A6; }
L_65A5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    st = call_sub(vm, 0x28FDu, 0x3748u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; }
L_65A6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    st = call_sub(vm, 0x28FDu, 0x3752u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; }
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP_ADDR(-74);
    PCODE_CALL_SUB_POP_SAFE(0x3B1Au, 0x1CCEu, 2);
    PCODE_PUSH_BP_ADDR(-74);
    PCODE_CALL_SUB_POP_SAFE(0x3B1Au, 0x3A0Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = 0u;
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

/* mod02 18A6:341A (0x1BE7A) insns=6 */
Vm38cdStatus decomp_18a6_341a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    stk[sp++] = 0x3BC4u;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = ((sp > 0) ? stk[--sp] : 0u), _b = ((sp > 0) ? stk[--sp] : 0u); uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | (uint32_t)stk[sp - 2]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod05 18A6:6038 (0x1EA98) insns=15 */
Vm38cdStatus decomp_18a6_6038(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem));
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)((nargs > 0u) ? args[0] : 0u) + (0)));
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u); stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)((nargs > 0u) ? args[0] : 0u) + (4)));
    PCODE_CALL_SUB_POP_NOFRAME(0x18A6u, 0x5F14u, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_604A; }
    stk[sp++] = 0u;
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_604F; }
L_604A: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    stk[sp++] = 0x0001u;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x18A6u, 0x5F9Au, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
L_604F: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod09 2078:0868 (0x20FE8) insns=50 */
Vm38cdStatus decomp_2078_0868(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem));
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x91D1u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] &= _b; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_087A;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x91D1u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] |= _b; }
    vm38cd_wr8(vm, vm->ds, 0x91D1u, (uint8_t)(((sp > 0) ? stk[--sp] : 0u) & 0xFFu));
L_087A: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x91D1u);
    stk[sp++] = 2u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] &= _b; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0886;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x91D1u);
    stk[sp++] = 2u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] |= _b; }
    vm38cd_wr8(vm, vm->ds, 0x91D1u, (uint8_t)(((sp > 0) ? stk[--sp] : 0u) & 0xFFu));
L_0886: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 0x3600u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[486] = (uint8_t)(_v & 0xFFu); lmem[487] = (uint8_t)(_v >> 8); }
    stk[sp++] = 0u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
L_088C: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    cmp_b = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_v = 1;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_08B3; }
    stk[sp++] = 0x418Eu;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    { uint16_t _i = ((sp > 0) ? stk[--sp] : 0u), _b = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 120u);
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + _b); }
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = 0x9380u;
    PCODE_CALL_SUB_POP_NOFRAME(0x544Fu, 0x05F2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 4u;
    stk[sp++] = 48u;
    if (sp > 0 && sp < 64) { stk[sp] = stk[sp - 1]; sp++; }
    stk[sp++] = 0x419Au;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    { uint16_t _i = ((sp > 0) ? stk[--sp] : 0u), _b = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = (uint16_t)((uint16_t)lmem[488] | ((uint16_t)lmem[489] << 8));
    stk[sp++] = 128u;
    stk[sp++] = 160u;
    stk[sp++] = (uint16_t)((uint16_t)lmem[486] | ((uint16_t)lmem[487] << 8));
    stk[sp++] = 0x9380u;
    PCODE_CALL_SUB_POP_NOFRAME(0x544Fu, 0x05F2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_NOFRAME(0x1055u, 0x0107u, 11);
    { uint16_t _p = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8)); vm->tmp = _p; { uint16_t _v = (uint16_t)(_p + 1u); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); } }
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_088C; }
L_08B3: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod09 2078:096E (0x210EE) insns=49 */
Vm38cdStatus decomp_2078_096e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem));
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x91D0u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] &= _b; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0980;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x91D0u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] |= _b; }
    vm38cd_wr8(vm, vm->ds, 0x91D0u, (uint8_t)(((sp > 0) ? stk[--sp] : 0u) & 0xFFu));
L_0980: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x91D0u);
    stk[sp++] = 2u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] &= _b; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_098C;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x91D0u);
    stk[sp++] = 2u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] |= _b; }
    vm38cd_wr8(vm, vm->ds, 0x91D0u, (uint8_t)(((sp > 0) ? stk[--sp] : 0u) & 0xFFu));
L_098C: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 0x3B20u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[486] = (uint8_t)(_v & 0xFFu); lmem[487] = (uint8_t)(_v >> 8); }
    stk[sp++] = 0u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
L_0992: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    cmp_b = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_v = 1;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_09B7; }
    stk[sp++] = 0x41AEu;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    { uint16_t _i = ((sp > 0) ? stk[--sp] : 0u), _b = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - _b); }
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = 0x9380u;
    PCODE_CALL_SUB_POP_NOFRAME(0x544Fu, 0x05F2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 4u;
    stk[sp++] = 56u;
    if (sp > 0 && sp < 64) { stk[sp] = stk[sp - 1]; sp++; }
    stk[sp++] = 0x41B4u;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    { uint16_t _i = ((sp > 0) ? stk[--sp] : 0u), _b = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = (uint16_t)((uint16_t)lmem[488] | ((uint16_t)lmem[489] << 8));
    stk[sp++] = 128u;
    stk[sp++] = 160u;
    stk[sp++] = (uint16_t)((uint16_t)lmem[486] | ((uint16_t)lmem[487] << 8));
    stk[sp++] = 0x9380u;
    PCODE_CALL_SUB_POP_NOFRAME(0x544Fu, 0x05F2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_NOFRAME(0x1055u, 0x0107u, 11);
    { uint16_t _p = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8)); vm->tmp = _p; { uint16_t _v = (uint16_t)(_p + 1u); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); } }
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_0992; }
L_09B7: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod11 28FD:2CF4 (0x2BCC4) insns=41 */
Vm38cdStatus decomp_28fd_2cf4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = 40u;
    PCODE_PUSH_BP_ADDR(-104);
    PCODE_CALL_SUB_POP_SAFE(0x1055u, 0x734Cu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-104);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x172Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-106)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = 0xFFFFu;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = 0u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
L_2D0A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-106);
    cmp_b = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_v = 1;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_2D1B; }
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_PUSH_BP_ADDR(-104);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = ((sp > 0) ? stk[--sp] : 0u), _b = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x2CCEu, 13);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2D18;
    { if (++_guard > 20000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; } goto L_2D1B; }
L_2D18: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _p = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22))); vm->tmp = _p; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (uint16_t)(_p + 1u)); }
    { if (++_guard > 20000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; } goto L_2D0A; }
L_2D1B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_2D23; }
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x2924u, 14);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (++_guard > 20000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; } goto L_2D32; }
L_2D23: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP_SAFE(0x3B1Au, 0x71C2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0462u;
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x3CF2u, 15);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x3F04u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = 0x158Au;
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x2782u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2D32: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = 0u;
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

/* mod19 31CA:2DBA (0x34A5A) insns=50 */
Vm38cdStatus decomp_31ca_2dba(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem));
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    int _rstk[16] = {0}; int _rsp = 0; (void)_rstk; (void)_rsp;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x23CCu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
L_2DC4: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a == _b) goto L_2DD7; }
L_2DC8: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    PCODE_CALL_SUB_POP_NOFRAME(0x3B1Au, 0x750Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    if (_rsp > 0) { int _rk = _rstk[--_rsp]; switch (_rk) { case 0: goto R_0; default: break; } }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | (uint32_t)stk[sp - 2]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    return VM38CD_OK;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_2DD3; }
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x10A8u, 2);
L_2DD3: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = (uint16_t)((uint16_t)lmem[488] | ((uint16_t)lmem[489] << 8));
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_2DC4; }
L_2DD7: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x238Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
L_2DDA: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a == _b) goto L_2DF9; }
    { if (_rsp >= 16) return VM38CD_ERR_CALL_DEPTH; _rstk[_rsp++] = 0; if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_2DC8; }
R_0: ;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_2DE4; }
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x10A8u, 2);
L_2DE4: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x21A8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_2DF5; }
    stk[sp++] = 0u;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_2DEF; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_2DEF: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[486] = (uint8_t)(_v & 0xFFu); lmem[487] = (uint8_t)(_v >> 8); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2DF5;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    PCODE_CALL_SUB_POP_NOFRAME(0x3B1Au, 0x7ADAu, 2);
L_2DF5: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = (uint16_t)((uint16_t)lmem[488] | ((uint16_t)lmem[489] << 8));
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_2DDA; }
L_2DF9: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod19 31CA:2FCA (0x34C6A) insns=89 */
Vm38cdStatus decomp_31ca_2fca(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem));
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    int _rstk[16] = {0}; int _rsp = 0; (void)_rstk; (void)_rsp;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x10D2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = (uint16_t)((uint16_t)lmem[488] | ((uint16_t)lmem[489] << 8));
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x2746u, 2);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[480] = (uint8_t)(_v & 0xFFu); lmem[481] = (uint8_t)(_v >> 8); }
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x1B90u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[482] = (uint8_t)(_v & 0xFFu); lmem[483] = (uint8_t)(_v >> 8); }
    stk[sp++] = 60u;
    cmp_b = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_v = 1;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a < _b) goto L_2FE7; }
    stk[sp++] = 0u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_2FFD; }
L_2FE7: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    stk[sp++] = 30u;
    cmp_b = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_v = 1;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a < _b) goto L_2FFB; }
    stk[sp++] = 0u;
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    stk[sp++] = 60u;
    cmp_b = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_v = 1;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_2FF5; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_2FF5: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[484] = (uint8_t)(_v & 0xFFu); lmem[485] = (uint8_t)(_v >> 8); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2FFB;
    stk[sp++] = 0x0001u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_2FFD; }
L_2FFB: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 2u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
L_2FFD: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x3B1Au, 0x7F9Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3011;
    stk[sp++] = 0x0124u;
L_3004: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    stk[sp++] = 0u;
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x6302u, 3);
    stk[sp++] = (uint16_t)((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    if (_rsp > 0) { int _rk = _rstk[--_rsp]; switch (_rk) { case 0: goto R_0; default: break; } }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | (uint32_t)stk[sp - 2]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    return VM38CD_OK;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (293));
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = 0x0001u;
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x6302u, 3);
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_3033; }
L_3011: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x0A6Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[486] = (uint8_t)(_v & 0xFFu); lmem[487] = (uint8_t)(_v >> 8); }
    stk[sp++] = 70u;
    cmp_b = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_v = 1;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a < _b) goto L_3028; }
    stk[sp++] = 0x011Eu;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    stk[sp++] = 0u;
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x6302u, 3);
    stk[sp++] = 0x011Fu;
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = 0x0001u;
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x6302u, 3);
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_3033; }
L_3028: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 0x0120u;
    { if (_rsp >= 16) return VM38CD_ERR_CALL_DEPTH; _rstk[_rsp++] = 0; if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_3004; }
R_0: ;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (289));
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = 0x0001u;
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x6302u, 3);
L_3033: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 0x0128u;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    stk[sp++] = 0u;
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x6302u, 3);
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = 200u;
    cmp_b = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_v = 1;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a < _b) goto L_3048; }
    stk[sp++] = 0x0129u;
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = 0x0001u;
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x6302u, 3);
    stk[sp++] = 0x0001u;
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_304F; }
L_3048: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 0x012Au;
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = 0x0001u;
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x6302u, 3);
    stk[sp++] = 0u;
L_304F: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_29ca(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = 40u;
    PCODE_PUSH_BP_ADDR(-102);
    PCODE_CALL_SUB_POP_SAFE(0x1055u, 0x734Cu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-102);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x172Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-106)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = 0xFFFFu;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-104)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = 0u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-20)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
L_29E0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-106);
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_29F9; }
L_29E6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-102);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = ((sp > 0) ? stk[--sp] : 0u), _b = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (_rsp > 0) { switch (_rstk[--_rsp]) { case 0: goto LR_0; default: break; } }
    *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x24DCu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 200u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_29F6; }
    { if (_rsp >= 16) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_CALL_DEPTH; } _rstk[_rsp++] = 0; goto L_29E6; }
LR_0: ;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-104)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    goto L_29F9;
L_29F6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _p = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-12))); vm->tmp = _p; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-12)), (uint16_t)(_p + 1u)); }
    goto L_29E0;
L_29F9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-104);
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_2A02; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x2924u, 14);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_2A09;
L_2A02: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    stk[sp++] = 0x045Du;
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x3CF2u, 15);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x2782u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2A09: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

Vm38cdStatus decomp_28fd_3074(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = 40u;
    PCODE_PUSH_BP_ADDR(-104);
    PCODE_CALL_SUB_POP_SAFE(0x1055u, 0x734Cu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-104);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x172Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-106)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = 0xFFFFu;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = 0u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-20)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
L_308A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-106);
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_309E; }
    PCODE_PUSH_BP_ADDR(-104);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = ((sp > 0) ? stk[--sp] : 0u), _b = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x2F32u, 14);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)));
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a == _b) goto L_309B; }
    goto L_309E;
L_309B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _p = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-12))); vm->tmp = _p; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-12)), (uint16_t)(_p + 1u)); }
    goto L_308A;
L_309E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_30A6; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x2D3Au, 14);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_30B5;
L_30A6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0476u;
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x3CF2u, 15);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x3F04u, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    stk[sp++] = 0x158Au;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x2782u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_30B5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

Vm38cdStatus decomp_28fd_0b8e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x3AE8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0B9A;
    goto L_0BFA;
L_0B9A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0005u;
    PCODE_PUSH_BP_ADDR(-34);
    PCODE_CALL_SUB_POP_SAFE(0x1055u, 0x6618u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-34);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    PCODE_CALL_SUB_POP_SAFE(0x2078u, 0x5568u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-44)), (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)));
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0BA6;
    goto L_0BFA;
L_0BA6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)));
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a == _b) goto L_0BB1; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x3572u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
L_0BB1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a == _b) goto L_0BB8; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x217Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
L_0BB8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)));
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = 0u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
L_0BBE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-44);
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_0BE1; }
    PCODE_PUSH_BP_ADDR(-34);
    PCODE_PUSH_BP16(-24);
    { uint16_t _i = ((sp > 0) ? stk[--sp] : 0u), _b = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP16(-40);
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_0BCC; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-20)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    goto L_0BE1;
L_0BCC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-34);
    PCODE_PUSH_BP16(-24);
    { uint16_t _i = ((sp > 0) ? stk[--sp] : 0u), _b = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP16(-28);
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_0BDE; }
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP_SAFE(0x18A6u, 0x1A1Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-42)), (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)));
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_0BDB; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    goto L_0BDD;
L_0BDB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-42);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-20)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
L_0BDD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_0BE1;
L_0BDE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _p = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-14))); vm->tmp = _p; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-14)), (uint16_t)(_p + 1u)); }
    goto L_0BBE;
L_0BE1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 39u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a < _b) goto L_0BF6; }
    stk[sp++] = 0u;
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 81u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a < _b) goto L_0BEF; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_0BEF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-46)), (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0BF6;
    PCODE_PUSH_BP_ADDR(-18);
    PCODE_PUSH_BP_ADDR(-22);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x0B44u, 16);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_0BF6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-26);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x0A78u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_0BFA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

Vm38cdStatus decomp_28fd_2938(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = 40u;
    PCODE_PUSH_BP_ADDR(-102);
    PCODE_CALL_SUB_POP_SAFE(0x1055u, 0x734Cu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-102);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x172Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-106)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = 0xFFFFu;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-104)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = 0u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-20)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
L_294E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-106);
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_2967; }
L_2954: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-102);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = ((sp > 0) ? stk[--sp] : 0u), _b = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (_rsp > 0) { switch (_rstk[--_rsp]) { case 0: goto LR_0; default: break; } }
    *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x257Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 50u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_2964; }
    { if (_rsp >= 16) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_CALL_DEPTH; } _rstk[_rsp++] = 0; goto L_2954; }
LR_0: ;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-104)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    goto L_2967;
L_2964: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _p = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-12))); vm->tmp = _p; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-12)), (uint16_t)(_p + 1u)); }
    goto L_294E;
L_2967: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-104);
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_2970; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x2924u, 14);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_2977;
L_2970: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    stk[sp++] = 0x045Bu;
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x3CF2u, 15);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x2782u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2977: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

Vm38cdStatus decomp_28fd_2b40(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = 40u;
    PCODE_PUSH_BP_ADDR(-102);
    PCODE_CALL_SUB_POP_SAFE(0x1055u, 0x734Cu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-102);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x172Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-106)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = 0xFFFFu;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-104)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = 0u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-20)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
L_2B56: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-106);
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_2B6B; }
L_2B5C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-102);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = ((sp > 0) ? stk[--sp] : 0u), _b = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (_rsp > 0) { switch (_rstk[--_rsp]) { case 0: goto LR_0; default: break; } }
    *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x2B0Cu, 15);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2B68;
    { if (_rsp >= 16) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_CALL_DEPTH; } _rstk[_rsp++] = 0; goto L_2B5C; }
LR_0: ;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-104)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    goto L_2B6B;
L_2B68: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _p = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-12))); vm->tmp = _p; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-12)), (uint16_t)(_p + 1u)); }
    goto L_2B56;
L_2B6B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-104);
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_2B74; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x2924u, 14);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_2B7B;
L_2B74: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    stk[sp++] = 0x0460u;
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x3CF2u, 15);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x2782u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2B7B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

Vm38cdStatus decomp_28fd_2f5a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = 40u;
    PCODE_PUSH_BP_ADDR(-104);
    PCODE_CALL_SUB_POP_SAFE(0x1055u, 0x734Cu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-104);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x172Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-106)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = 0xFFFFu;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = 0u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-20)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
L_2F70: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-106);
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_2F84; }
    PCODE_PUSH_BP_ADDR(-104);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = ((sp > 0) ? stk[--sp] : 0u), _b = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x2F32u, 14);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)));
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a == _b) goto L_2F81; }
    goto L_2F84;
L_2F81: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _p = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-12))); vm->tmp = _p; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-12)), (uint16_t)(_p + 1u)); }
    goto L_2F70;
L_2F84: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_2F8C; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x2D3Au, 14);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_2F9B;
L_2F8C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0473u;
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x3CF2u, 15);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x3F04u, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    stk[sp++] = 0x158Au;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x2782u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2F9B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

Vm38cdStatus decomp_28fd_3eb0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = 0x0140u;
    stk[sp++] = 200u;
    PCODE_PUSH_BP_ADDR(-20);
    PCODE_CALL_SUB_POP_SAFE(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x3E88u, 2);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

Vm38cdStatus decomp_28fd_54ae(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem)); (void)lmem;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    stk[sp++] = 0x0003u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] >> (_b & 15u)); }
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)((int16_t)stk[sp - 1] * _b); }
    stk[sp++] = 2u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << (_b & 15u)); }
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
    stk[sp++] = ((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)((int16_t)stk[sp - 1] * _b); }
    stk[sp++] = 0x9380u;
    { st = call_sub(vm, 0x544Fu, 0x05F2u, NULL, 0u, &cr); if (st != VM38CD_OK) return st; }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_5a56(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 98u)); }
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + _b); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x8788u);
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a > _b) goto L_5A68; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    goto L_5A6E;
L_5A68: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x8788u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 98u)); }
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - _b); }
L_5A6E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 100u)); }
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + _b); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x878Au);
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a > _b) goto L_5A7B; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    goto L_5A81;
L_5A7B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x878Au);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 100u)); }
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - _b); }
L_5A81: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-20)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-22);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 98u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 100u)); }
    PCODE_PUSH_BP_ADDR(-28);
    PCODE_CALL_SUB_POP_SAFE(0x3B1Au, 0x001Au, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    PCODE_CALL_SUB_POP_SAFE(0x3B1Au, 0x1C1Eu, 2);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

Vm38cdStatus decomp_28fd_76fa(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    PCODE_PUSH_BP_ADDR(-62);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x7690u, 12);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x3CF2u, 15);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x3F04u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    PCODE_PUSH_BP_ADDR(-62);
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x76AAu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

Vm38cdStatus decomp_28fd_44bc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem)); (void)lmem;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    int _rstk[16] = {0}; int _rsp = 0; (void)_rstk; (void)_rsp;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x34ECu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_44E4;
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x3B1Au, 0x71C2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x35E4u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_NOFRAME(0x3B1Au, 0x71C2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0253u;
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x3CF2u, 15);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x3F04u, 6);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x5D8Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_44E2;
L_44DB: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x447Eu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_rsp > 0) { switch (_rstk[--_rsp]) { case 0: goto LR_0; default: break; } }
    *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); return VM38CD_OK;
    stk[sp++] = 0x0001u;
    goto L_44E7;
L_44E2: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 0u;
    goto L_44E7;
L_44E4: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    { if (_rsp >= 16) return VM38CD_ERR_CALL_DEPTH; _rstk[_rsp++] = 0; goto L_44DB; }
LR_0: ;
    stk[sp++] = 0x0001u;
L_44E7: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_46c2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem)); (void)lmem;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    int _rstk[16] = {0}; int _rsp = 0; (void)_rstk; (void)_rsp;
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x0A6Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x09D0u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + _b); }
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x07D8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x0886u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + _b); }
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[486] = (uint8_t)(_v & 0xFFu); lmem[487] = (uint8_t)(_v >> 8); }
    stk[sp++] = ((uint16_t)lmem[488] | ((uint16_t)lmem[489] << 8));
    PCODE_CALL_SUB_POP_NOFRAME(0x3B1Au, 0x597Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[492] = (uint8_t)(_v & 0xFFu); lmem[493] = (uint8_t)(_v >> 8); }
    stk[sp++] = ((uint16_t)lmem[488] | ((uint16_t)lmem[489] << 8));
    stk[sp++] = 100u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_46EF; }
    stk[sp++] = 0u;
    stk[sp++] = ((uint16_t)lmem[486] | ((uint16_t)lmem[487] << 8));
    stk[sp++] = 100u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_46E7; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_46E7: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[484] = (uint8_t)(_v & 0xFFu); lmem[485] = (uint8_t)(_v >> 8); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_46EF;
    stk[sp++] = 0x0D00u;
    goto L_4712;
L_46EF: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = 2u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a > _b) goto L_4702; }
    stk[sp++] = 0x0D00u;
L_46F7: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    stk[sp++] = 0x0001u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] >> (_b & 15u)); }
    PCODE_CALL_SUB_POP_NOFRAME(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_rsp > 0) { switch (_rstk[--_rsp]) { case 0: goto LR_0; default: break; } }
    *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); return VM38CD_OK;
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4700;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_4700: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    goto L_4712;
L_4702: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x42A6u, 14);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_470B;
    stk[sp++] = 0x0D02u;
    goto L_4712;
L_470B: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 0x0D01u;
    { if (_rsp >= 16) return VM38CD_ERR_CALL_DEPTH; _rstk[_rsp++] = 0; goto L_46F7; }
LR_0: ;
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4712;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
L_4712: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_2980(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = 40u;
    PCODE_PUSH_BP_ADDR(-102);
    PCODE_CALL_SUB_POP_SAFE(0x1055u, 0x734Cu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-102);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x172Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-106)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = 0xFFFFu;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-104)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = 0u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-20)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
L_2997: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-106);
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_29B1; }
L_299D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-102);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = ((sp > 0) ? stk[--sp] : 0u), _b = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (_rsp > 0) { switch (_rstk[--_rsp]) { case 0: goto LR_0; case 1: goto LR_1; default: break; } }
    *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x2630u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_rsp >= 16) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_CALL_DEPTH; } _rstk[_rsp++] = 0; goto L_299D; }
LR_0: ;
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x261Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_29AE; }
    { if (_rsp >= 16) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_CALL_DEPTH; } _rstk[_rsp++] = 1; goto L_299D; }
LR_1: ;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-104)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    goto L_29B1;
L_29AE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _p = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-12))); vm->tmp = _p; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-12)), (uint16_t)(_p + 1u)); }
    goto L_2997;
L_29B1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-104);
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_29BA; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x2924u, 14);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_29C1;
L_29BA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    stk[sp++] = 0x045Cu;
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x3CF2u, 15);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x2782u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_29C1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

Vm38cdStatus decomp_28fd_3020(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x0BB6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 30u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a < _b) goto L_3030; }
    goto L_3057;
L_3030: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 40u;
    PCODE_PUSH_BP_ADDR(-104);
    PCODE_CALL_SUB_POP_SAFE(0x1055u, 0x734Cu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-104);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x172Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-106)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = 0xFFFFu;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = 0u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-20)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
L_3040: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-106);
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_3054; }
    PCODE_PUSH_BP_ADDR(-104);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = ((sp > 0) ? stk[--sp] : 0u), _b = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x2F32u, 14);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)));
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a == _b) goto L_3051; }
    goto L_3054;
L_3051: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _p = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-12))); vm->tmp = _p; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-12)), (uint16_t)(_p + 1u)); }
    goto L_3040;
L_3054: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_305C; }
L_3057: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x2D3Au, 14);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_306B;
L_305C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0475u;
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x3CF2u, 15);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x3F04u, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    stk[sp++] = 0x158Au;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x2782u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_306B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

Vm38cdStatus decomp_28fd_2d8e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = 40u;
    PCODE_PUSH_BP_ADDR(-102);
    PCODE_CALL_SUB_POP_SAFE(0x1055u, 0x734Cu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-102);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x172Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-108)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x170Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x10D2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-106)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = 0xFFFFu;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-104)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = 0u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-20)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
L_2DAC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-108);
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_2DCF; }
L_2DB2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-102);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = ((sp > 0) ? stk[--sp] : 0u), _b = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (_rsp > 0) { switch (_rstk[--_rsp]) { case 0: goto LR_0; case 1: goto LR_1; default: break; } }
    *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_PUSH_BP16(-106);
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a == _b) goto L_2DCC; }
    stk[sp++] = 0u;
    { if (_rsp >= 16) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_CALL_DEPTH; } _rstk[_rsp++] = 0; goto L_2DB2; }
LR_0: ;
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x2ED6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_2DC4; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_2DC4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-110)), (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2DCC;
    { if (_rsp >= 16) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_CALL_DEPTH; } _rstk[_rsp++] = 1; goto L_2DB2; }
LR_1: ;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-104)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    goto L_2DCF;
L_2DCC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _p = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-12))); vm->tmp = _p; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-12)), (uint16_t)(_p + 1u)); }
    goto L_2DAC;
L_2DCF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-104);
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_2DD8; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x2D3Au, 14);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_2DE8;
L_2DD8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-104);
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x046Du;
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x3CF2u, 15);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x3F04u, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    stk[sp++] = 0x158Au;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x2782u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2DE8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

Vm38cdStatus decomp_28fd_33b2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem)); (void)lmem;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x07D8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 80u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a < _b) goto L_33D3; }
    stk[sp++] = 0u;
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x0A6Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 60u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_33C8; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_33C8: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_33D3;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = 0x0488u;
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x3CF2u, 15);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x2782u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_33D6;
L_33D3: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x31F4u, 13);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_33D6: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_0c8c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = 0u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-20)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_0C99; }
    goto L_0CC7;
L_0C99: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x26D4u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0xC350u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a < _b) goto L_0CC9; }
    stk[sp++] = 0u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x2774u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_0CA6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xC350u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a < _b) goto L_0CAD; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_0CAD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)));
    if (_rsp > 0) { switch (_rstk[--_rsp]) { case 0: goto LR_0; case 1: goto LR_1; default: break; } }
    *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0CC9;
    stk[sp++] = 0u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x2814u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_rsp >= 16) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_CALL_DEPTH; } _rstk[_rsp++] = 0; goto L_0CA6; }
LR_0: ;
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0CC9;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 81u;
L_0CBE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x3CF2u, 15);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x3F04u, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_rsp > 0) { switch (_rstk[--_rsp]) { case 0: goto LR_0; case 1: goto LR_1; default: break; } }
    *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x5D4Cu, 14);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_0CC7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_0CDD;
L_0CC9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    PCODE_CALL_SUB_POP_SAFE(0x31CAu, 0x0C32u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)));
    stk[sp++] = 0x0B00u;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_0CF8; }
    stk[sp++] = 0x0003u;
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x7668u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0CE0;
    stk[sp++] = 6u;
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x5D5Cu, 13);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_0CDD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    goto L_0CF9;
L_0CE0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    PCODE_CALL_SUB_POP_SAFE(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 79u;
    { if (_rsp >= 16) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_CALL_DEPTH; } _rstk[_rsp++] = 1; goto L_0CBE; }
LR_1: ;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x526Au);
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB_POP_SAFE(0x1055u, 0x0E74u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x5D8Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0CF8;
    PCODE_PUSH_BP_ADDR(-24);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    PCODE_CALL_SUB_POP_SAFE(0x31CAu, 0x0C12u, 18);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 80u;
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x5D7Au, 12);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-20)), (uint16_t)(((sp > 0) ? stk[--sp] : 0u)));
L_0CF8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
L_0CF9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

Vm38cdStatus decomp_31ca_27a0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem)); (void)lmem;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    int _rstk[16] = {0}; int _rsp = 0; (void)_rstk; (void)_rsp;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x3B1Au, 0x7F9Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_27AB;
    goto L_281E;
L_27AB: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 236u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[492] = (uint8_t)(_v & 0xFFu); lmem[493] = (uint8_t)(_v >> 8); }
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x0886u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[488] = (uint8_t)(_v & 0xFFu); lmem[489] = (uint8_t)(_v >> 8); }
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x0A6Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[490] = (uint8_t)(_v & 0xFFu); lmem[491] = (uint8_t)(_v >> 8); }
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_27DE;
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_27BE;
    stk[sp++] = 239u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[492] = (uint8_t)(_v & 0xFFu); lmem[493] = (uint8_t)(_v >> 8); }
    goto L_27DC;
L_27BE: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = 200u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_27C9; }
    stk[sp++] = 240u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[492] = (uint8_t)(_v & 0xFFu); lmem[493] = (uint8_t)(_v >> 8); }
    goto L_27DC;
L_27C9: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((uint16_t)lmem[486] | ((uint16_t)lmem[487] << 8));
    stk[sp++] = 2u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] >> (_b & 15u)); }
    stk[sp++] = ((uint16_t)lmem[488] | ((uint16_t)lmem[489] << 8));
    stk[sp++] = 0x0003u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] >> (_b & 15u)); }
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + _b); }
    stk[sp++] = 30u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a < _b) goto L_27D9; }
    stk[sp++] = 236u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[492] = (uint8_t)(_v & 0xFFu); lmem[493] = (uint8_t)(_v >> 8); }
    goto L_27DC;
L_27D9: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 237u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[492] = (uint8_t)(_v & 0xFFu); lmem[493] = (uint8_t)(_v >> 8); }
L_27DC: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    goto L_281B;
L_27DE: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = 0x0003u;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a == _b) goto L_27EC; }
    stk[sp++] = 0u;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = 0x0005u;
L_27E5: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a != _b) goto L_27E7; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_27E7: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[sp - 1] : 0u)); lmem[484] = (uint8_t)(_v & 0xFFu); lmem[485] = (uint8_t)(_v >> 8); }
    if (_rsp > 0) { switch (_rstk[--_rsp]) { case 0: goto LR_0; default: break; } }
    *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); return VM38CD_OK;
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2806;
L_27EC: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = 200u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_27F7; }
    stk[sp++] = 240u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[492] = (uint8_t)(_v & 0xFFu); lmem[493] = (uint8_t)(_v >> 8); }
    goto L_2804;
L_27F7: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((uint16_t)lmem[488] | ((uint16_t)lmem[489] << 8));
    stk[sp++] = 70u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a < _b) goto L_2801; }
    stk[sp++] = 236u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[492] = (uint8_t)(_v & 0xFFu); lmem[493] = (uint8_t)(_v >> 8); }
    goto L_2804;
L_2801: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 237u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[492] = (uint8_t)(_v & 0xFFu); lmem[493] = (uint8_t)(_v >> 8); }
L_2804: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    goto L_281B;
L_2806: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((uint16_t)lmem[486] | ((uint16_t)lmem[487] << 8));
    stk[sp++] = 70u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_v = 1; }
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a < _b) goto L_2818; }
    stk[sp++] = 0u;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x43B3u, 0x072Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 100u;
    { if (_rsp >= 16) return VM38CD_ERR_CALL_DEPTH; _rstk[_rsp++] = 0; goto L_27E5; }
LR_0: ;
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2818;
    stk[sp++] = 236u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[492] = (uint8_t)(_v & 0xFFu); lmem[493] = (uint8_t)(_v >> 8); }
    goto L_281B;
L_2818: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = 237u;
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[492] = (uint8_t)(_v & 0xFFu); lmem[493] = (uint8_t)(_v >> 8); }
L_281B: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((uint16_t)lmem[490] | ((uint16_t)lmem[491] << 8));
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x28FDu, 0x6122u, 2);
L_281E: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_3a40(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    PCODE_PUSH_BP_ADDR(-20);
    PCODE_CALL_SUB_POP_SAFE(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); uint32_t _l = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    { uint16_t _hi = ((sp > 0) ? stk[--sp] : 0u), _lo = ((sp > 0) ? stk[--sp] : 0u); vm38cd_wr32(vm, vm->ss, (uint16_t)((int32_t)vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)) + (4)), ((uint32_t)_hi << 16) | _lo); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

Vm38cdStatus decomp_3b1a_6d70(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    { uint16_t _off = (uint16_t)(vm->bp + 0x0008u); stk[sp++] = _off; stk[sp++] = vm->ds; }
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    PCODE_CALL_SUB_POP_SAFE(0x28FDu, 0x3CF2u, 15);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
    PCODE_CALL_SUB_POP_SAFE(0x3B1Au, 0x6D52u, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

Vm38cdStatus decomp_3b1a_6d2a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    PCODE_PUSH_BP_ADDR(-112);
    PCODE_CALL_SUB_POP_SAFE(0x3B1Au, 0x39F4u, 22);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 10u));
    PCODE_PUSH_BP_ADDR(-112);
    PCODE_CALL_SUB_POP_SAFE(0x3B1Au, 0x6944u, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-74);
    PCODE_CALL_SUB_POP_SAFE(0x3B1Au, 0x3A0Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

Vm38cdStatus decomp_43b3_43ec(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem)); (void)lmem;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x3B1Au, 0x27FAu, 2);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_43FA;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    PCODE_CALL_SUB_POP_NOFRAME(0x3B1Au, 0x34E8u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_43FA: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; return VM38CD_OK;
}

Vm38cdStatus decomp_43b3_481c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem)); (void)lmem;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = 11u;
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << (_b & 15u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1024));
    *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; return VM38CD_OK;
}

Vm38cdStatus decomp_4c33_2276(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t saved_sp = vm->sp, saved_bp = vm->bp;
    uint16_t bp = (uint16_t)(saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t sp_loc = (uint16_t)(bp - 128u);
    for (uint8_t i = 0; i < nargs; i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(bp + 6u + (uint16_t)i * 2u), args[i]);
    for (uint16_t off = 0u; off < 128u; off += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(sp_loc + off), 0u);
    vm->bp = bp; vm->sp = sp_loc;

#define RD_ARG0() vm38cd_rd16(vm, vm->ss, (uint16_t)(bp + 6u))
#define RD_ARG1() vm38cd_rd16(vm, vm->ss, (uint16_t)(bp + 8u))
#define RD_ARG2() vm38cd_rd16(vm, vm->ss, (uint16_t)(bp + 10u))
    uint32_t cr = 0u;
    Vm38cdStatus st = VM38CD_OK;
    int saved_osp = vm->osp;

    /* 227C..22A6: filter officers into [bp-150] terminated by -1 */
    vm38cd_wr16(vm, vm->ss, (uint16_t)(bp - 152u), 0u);
    vm38cd_wr16(vm, vm->ss, (uint16_t)(bp - 26u), 0u);
    int guard = 0;
    while ((int16_t)vm38cd_rd16(vm, vm->ss, (uint16_t)(bp - 26u)) <
           (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(0x947Au + RD_ARG0() * 2u))) {
        if (++guard > 20000) { vm->sp = saved_sp; vm->bp = saved_bp; vm->osp = saved_osp; return VM38CD_ERR_STEP_LIMIT; }
        uint16_t idx = vm38cd_rd16(vm, vm->ss, (uint16_t)(bp - 26u));
        uint16_t flg = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x9482u + (uint16_t)(RD_ARG0() * 10u) + idx * 2u));
        if (flg == 0u) {
            uint16_t val = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x9466u + (uint16_t)(RD_ARG0() * 10u) + idx * 2u));
            uint16_t cnt = vm38cd_rd16(vm, vm->ss, (uint16_t)(bp - 152u));
            vm->tmp = cnt;
            vm38cd_wr16(vm, vm->ss, (uint16_t)(bp - 152u), (uint16_t)(cnt + 1u));
            vm38cd_wr16(vm, vm->ds, (uint16_t)((uint16_t)(bp - 150u) + cnt * 2u), val);
        }
        vm38cd_wr16(vm, vm->ss, (uint16_t)(bp - 26u), (uint16_t)(idx + 1u));
    }
    {
        uint16_t cnt = vm38cd_rd16(vm, vm->ss, (uint16_t)(bp - 152u));
        vm38cd_wr16(vm, vm->ds, (uint16_t)((uint16_t)(bp - 150u) + cnt * 2u), 0xFFFFu);
    }

    /* 22A7..22B3: alloc 92B -> 3B1A:39F8 */
    uint16_t obj24 = 0u;
    {
        uint16_t sz = 92u;
        st = call_sub(vm, 0x1055u, 0x0E28u, &sz, 1u, &cr);
        if (st != VM38CD_OK) { vm->sp = saved_sp; vm->bp = saved_bp; vm->osp = saved_osp; return st; }
        uint16_t p = (uint16_t)(cr & 0xFFFFu);
        vm38cd_wr16(vm, vm->ss, (uint16_t)(bp - 154u), p);
        if (p != 0u) {
            st = call_sub(vm, 0x3B1Au, 0x39F8u, &p, 1u, &cr);
            if (st != VM38CD_OK) { vm->sp = saved_sp; vm->bp = saved_bp; vm->osp = saved_osp; return st; }
            obj24 = (uint16_t)(cr & 0xFFFFu);
        }
        vm38cd_wr16(vm, vm->ss, (uint16_t)(bp - 24u), obj24);
    }

    /* 22B4..22C8: 3B1A:6F86 (nargs=4), 3B1A:007C, 3B1A:69A2 (vm_nargs=0) */
    {
        uint16_t ca[4] = { obj24, 0xFFFFu, 0xFFFFu, RD_ARG2() };
        st = call_sub(vm, 0x3B1Au, 0x6F86u, ca, 4u, &cr);
        if (st != VM38CD_OK) { vm->sp = saved_sp; vm->bp = saved_bp; vm->osp = saved_osp; return st; }
    }
    {
        uint16_t msg_id = (uint16_t)(0x0C0Bu + ((RD_ARG1() != 0u) ? 1u : 0u));
        uint16_t ca0[3] = { (uint16_t)(bp - 156u), 60u, 320u };
        st = call_sub(vm, 0x3B1Au, 0x007Cu, ca0, 3u, &cr);
        if (st != VM38CD_OK) { vm->sp = saved_sp; vm->bp = saved_bp; vm->osp = saved_osp; return st; }
        uint16_t pt_ptr = (uint16_t)(cr & 0xFFFFu);
        uint16_t pw[3] = { msg_id, pt_ptr, obj24 };
        for (int i = 0; i < 3 && vm->osp < VM38CD_OSTK_SIZE; i++) vm->ostk[vm->osp++] = pw[i];
        st = call_sub(vm, 0x3B1Au, 0x69A2u, NULL, 0u, &cr);
        if (st != VM38CD_OK) { vm->sp = saved_sp; vm->bp = saved_bp; vm->osp = saved_osp; return st; }
        if (vm->osp < VM38CD_OSTK_SIZE) vm->ostk[vm->osp++] = (uint16_t)(cr & 0xFFFFu);
    }

    /* 22CA..22E7: alloc 100B -> 1055:6F88 (vm_nargs=0) */
    uint16_t obj22 = 0u;
    {
        uint16_t sz = 100u;
        st = call_sub(vm, 0x1055u, 0x0E28u, &sz, 1u, &cr);
        if (st != VM38CD_OK) { vm->sp = saved_sp; vm->bp = saved_bp; vm->osp = saved_osp; return st; }
        uint16_t p = (uint16_t)(cr & 0xFFFFu);
        vm38cd_wr16(vm, vm->ss, (uint16_t)(bp - 154u), p);
        if (p != 0u) {
            uint16_t ca0[3] = { (uint16_t)(bp - 158u), 32u, 160u };
            st = call_sub(vm, 0x3B1Au, 0x007Cu, ca0, 3u, &cr);
            if (st != VM38CD_OK) { vm->sp = saved_sp; vm->bp = saved_bp; vm->osp = saved_osp; return st; }
            uint32_t pt = vm38cd_rd32(vm, vm->ds, (uint16_t)(cr & 0xFFFFu));
            uint16_t pw[8] = { (uint16_t)(bp - 150u), (uint16_t)(bp - 138u), 1u, 0x9504u, 1u, (uint16_t)(pt & 0xFFFFu), (uint16_t)(pt >> 16), p };
            for (int i = 0; i < 8 && vm->osp < VM38CD_OSTK_SIZE; i++) vm->ostk[vm->osp++] = pw[i];
            st = call_sub(vm, 0x1055u, 0x6F88u, NULL, 0u, &cr);
            if (st != VM38CD_OK) { vm->sp = saved_sp; vm->bp = saved_bp; vm->osp = saved_osp; return st; }
            obj22 = (uint16_t)(cr & 0xFFFFu);
        }
        vm38cd_wr16(vm, vm->ss, (uint16_t)(bp - 22u), obj22);
    }

    /* 22E8..22FC: 3B1A:3C44 (nargs=2), 3B1A:007C, 3B1A:6F44 (vm_nargs=0) */
    {
        uint16_t ca[2] = { obj22, 0x580Au };
        st = call_sub(vm, 0x3B1Au, 0x3C44u, ca, 2u, &cr);
        if (st != VM38CD_OK) { vm->sp = saved_sp; vm->bp = saved_bp; vm->osp = saved_osp; return st; }
    }
    {
        uint16_t ca0[3] = { (uint16_t)(bp - 156u), 200u, 320u };
        st = call_sub(vm, 0x3B1Au, 0x007Cu, ca0, 3u, &cr);
        if (st != VM38CD_OK) { vm->sp = saved_sp; vm->bp = saved_bp; vm->osp = saved_osp; return st; }
        uint32_t pt = vm38cd_rd32(vm, vm->ds, (uint16_t)(cr & 0xFFFFu));
        uint16_t pw[3] = { (uint16_t)(pt & 0xFFFFu), (uint16_t)(pt >> 16), obj22 };
        for (int i = 0; i < 3 && vm->osp < VM38CD_OSTK_SIZE; i++) vm->ostk[vm->osp++] = pw[i];
        st = call_sub(vm, 0x3B1Au, 0x6F44u, NULL, 0u, &cr);
        vm->osp = saved_osp;
        if (st != VM38CD_OK) { vm->sp = saved_sp; vm->bp = saved_bp; return st; }
    }

    /* 22FC..2353: selection loop */
    vm38cd_wr16(vm, vm->ss, (uint16_t)(bp - 136u), 1u);
    guard = 0;
    while (vm38cd_rd16(vm, vm->ss, (uint16_t)(bp - 136u)) != 0u) {
        if (++guard > 20000) { vm->sp = saved_sp; vm->bp = saved_bp; vm->osp = saved_osp; return VM38CD_ERR_STEP_LIMIT; }
        vm38cd_wr16(vm, vm->ds, 0x08A8u, 0u);
        vm38cd_wr16(vm, vm->ds, 0x08AAu, 0xFFFFu);
        {
            uint16_t ca[2] = { 0x7D66u, 1u };
            st = call_sub(vm, 0x3B1Au, 0x16B0u, ca, 2u, &cr);
            if (st != VM38CD_OK) { vm->sp = saved_sp; vm->bp = saved_bp; vm->osp = saved_osp; return st; }
        }
        st = call_sub(vm, 0x1055u, 0x5DFCu, NULL, 0u, &cr);
        if (st != VM38CD_OK) { vm->sp = saved_sp; vm->bp = saved_bp; vm->osp = saved_osp; return st; }
        {
            uint16_t ca[1] = { 0x7D66u };
            st = call_sub(vm, 0x3B1Au, 0x1690u, ca, 1u, &cr);
            if (st != VM38CD_OK) { vm->sp = saved_sp; vm->bp = saved_bp; vm->osp = saved_osp; return st; }
        }
        if (vm38cd_rd16(vm, vm->ds, 0x08AAu) != 0u) {
            uint16_t ca0[2] = { (uint16_t)(bp - 134u), 1u };
            st = call_sub(vm, 0x3B1Au, 0x69DAu, ca0, 2u, &cr);
            if (st != VM38CD_OK) { vm->sp = saved_sp; vm->bp = saved_bp; vm->osp = saved_osp; return st; }
            uint16_t sel = vm38cd_rd16(vm, vm->ss, (uint16_t)(bp - 138u));
            uint16_t ca1[4] = { (uint16_t)(bp - 134u), 0xFFFFu, 0xFFFFu, sel };
            st = call_sub(vm, 0x3B1Au, 0x6F86u, ca1, 4u, &cr);
            if (st != VM38CD_OK) { vm->sp = saved_sp; vm->bp = saved_bp; vm->osp = saved_osp; return st; }
            uint16_t ca2[2] = { (uint16_t)(bp - 156u), 0xFFFFu };
            st = call_sub(vm, 0x3B1Au, 0x12B2u, ca2, 2u, &cr);
            if (st != VM38CD_OK) { vm->sp = saved_sp; vm->bp = saved_bp; vm->osp = saved_osp; return st; }
            uint32_t pt = vm38cd_rd32(vm, vm->ds, (uint16_t)(cr & 0xFFFFu));
            uint16_t ca3[4] = { (uint16_t)(bp - 134u), (uint16_t)(pt >> 16), (uint16_t)(pt & 0xFFFFu), 0x0BE1u };
            st = call_sub(vm, 0x3B1Au, 0x6AF0u, ca3, 4u, &cr);
            if (st != VM38CD_OK) { vm->sp = saved_sp; vm->bp = saved_bp; vm->osp = saved_osp; return st; }
            if ((cr & 0xFFFFu) != 0u) {
                vm38cd_wr16(vm, vm->ss, (uint16_t)(bp - 136u), 0u);
            } else {
                uint16_t ca4[1] = { vm38cd_rd16(vm, vm->ss, (uint16_t)(bp - 22u)) };
                st = call_sub(vm, 0x1055u, 0x715Au, ca4, 1u, &cr);
                if (st != VM38CD_OK) { vm->sp = saved_sp; vm->bp = saved_bp; vm->osp = saved_osp; return st; }
            }
            uint16_t ca5[1] = { (uint16_t)(bp - 96u) };
            st = call_sub(vm, 0x3B1Au, 0x6F98u, ca5, 1u, &cr);
            if (st != VM38CD_OK) { vm->sp = saved_sp; vm->bp = saved_bp; vm->osp = saved_osp; return st; }
        } else {
            bool cancel = true;
            if (RD_ARG1() != 0u) {
                uint16_t ca0[2] = { (uint16_t)(bp - 158u), 0xFFFFu };
                st = call_sub(vm, 0x3B1Au, 0x12B2u, ca0, 2u, &cr);
                if (st != VM38CD_OK) { vm->sp = saved_sp; vm->bp = saved_bp; vm->osp = saved_osp; return st; }
                uint32_t pt = vm38cd_rd32(vm, vm->ds, (uint16_t)(cr & 0xFFFFu));
                uint16_t ca1[4] = { 0x0BE2u, (uint16_t)(pt >> 16), (uint16_t)(pt & 0xFFFFu), 1u };
                st = call_sub(vm, 0x3B1Au, 0x6F0Cu, ca1, 4u, &cr);
                if (st != VM38CD_OK) { vm->sp = saved_sp; vm->bp = saved_bp; vm->osp = saved_osp; return st; }
                uint16_t rv = (uint16_t)(cr & 0xFFFFu);
                vm38cd_wr16(vm, vm->ss, (uint16_t)(bp - 154u), rv);
                if (rv == 0u) cancel = false;
            }
            if (cancel) {
                vm38cd_wr16(vm, vm->ss, (uint16_t)(bp - 138u), 0xFFFFu);
                vm38cd_wr16(vm, vm->ss, (uint16_t)(bp - 136u), 0u);
            }
        }
    }

    /* 2355..237F: cleanup & return [bp-138] */
    {
        uint16_t p24 = vm38cd_rd16(vm, vm->ss, (uint16_t)(bp - 24u));
        vm38cd_wr16(vm, vm->ss, (uint16_t)(bp - 156u), p24);
        vm38cd_wr16(vm, vm->ss, (uint16_t)(bp - 154u), p24);
        uint16_t p22 = vm38cd_rd16(vm, vm->ss, (uint16_t)(bp - 22u));
        vm38cd_wr16(vm, vm->ss, (uint16_t)(bp - 156u), p22);
        vm38cd_wr16(vm, vm->ss, (uint16_t)(bp - 154u), p22);
    }
    uint16_t ret_val = vm38cd_rd16(vm, vm->ss, (uint16_t)(bp - 138u));
    vm->sp = saved_sp; vm->bp = saved_bp; vm->osp = saved_osp;
    if (out_ret) *out_ret = ret_val;
    return VM38CD_OK;
#undef RD_ARG0
#undef RD_ARG1
#undef RD_ARG2
}

Vm38cdStatus decomp_1055_7198(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 458u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB0(0x1055u, 0x6F6Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = 2u;
    stk[sp++] = 128u;
    stk[sp++] = 32u;
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    PCODE_PUSH_BP16(6);
    { int _n = (sp >= 7) ? 7 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x686Eu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x667Au;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)_bo + (0)), _w); }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 96u), _v); }
    stk[sp++] = 2u;
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 80u), _v); }
    PCODE_PUSH_BP16(6);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_1055_758a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 326u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB0(0x1055u, 0x736Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = 2u;
    stk[sp++] = 128u;
    stk[sp++] = 32u;
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    PCODE_PUSH_BP16(6);
    { int _n = (sp >= 7) ? 7 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x686Eu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x67B2u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)_bo + (0)), _w); }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 96u), _v); }
    stk[sp++] = 2u;
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 80u), _v); }
    PCODE_PUSH_BP16(6);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_1055_7920(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 334u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(10);
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x77A8u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = 2u;
    stk[sp++] = 128u;
    stk[sp++] = 32u;
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    PCODE_PUSH_BP16(6);
    { int _n = (sp >= 7) ? 7 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x686Eu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x6882u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)_bo + (0)), _w); }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 96u), _v); }
    stk[sp++] = 2u;
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 80u), _v); }
    stk[sp++] = 0x0CC0u;
    PCODE_PUSH_BP16(6);
    { int _n = (sp >= 2) ? 2 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x3C44u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    PCODE_PUSH_BP16(6);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_1055_7c1c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 276u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB0(0x1055u, 0x7A96u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = 2u;
    stk[sp++] = 128u;
    stk[sp++] = 32u;
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    PCODE_PUSH_BP16(6);
    { int _n = (sp >= 7) ? 7 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x686Eu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x6952u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)_bo + (0)), _w); }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 96u), _v); }
    stk[sp++] = 2u;
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 80u), _v); }
    stk[sp++] = 0x0D24u;
    PCODE_PUSH_BP16(6);
    { int _n = (sp >= 2) ? 2 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x3C44u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    PCODE_PUSH_BP16(6);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_18a6_027c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB0(0x18A6u, 0x008Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = 2u;
    stk[sp++] = 128u;
    stk[sp++] = 32u;
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    PCODE_PUSH_BP16(6);
    { int _n = (sp >= 7) ? 7 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x686Eu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x6A8Au;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)_bo + (0)), _w); }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 96u), _v); }
    stk[sp++] = 2u;
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 80u), _v); }
    stk[sp++] = 0x0DCAu;
    PCODE_PUSH_BP16(6);
    { int _n = (sp >= 2) ? 2 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x3C44u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    PCODE_PUSH_BP16(6);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_18a6_0562(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 212u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB0(0x18A6u, 0x03E6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = 2u;
    stk[sp++] = 128u;
    stk[sp++] = 32u;
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    PCODE_PUSH_BP16(6);
    { int _n = (sp >= 7) ? 7 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x686Eu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x6AF2u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)_bo + (0)), _w); }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 96u), _v); }
    stk[sp++] = 2u;
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 80u), _v); }
    stk[sp++] = 0x0E7Cu;
    PCODE_PUSH_BP16(6);
    { int _n = (sp >= 2) ? 2 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x3C44u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    PCODE_PUSH_BP16(6);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_18a6_089e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0190u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_u = 0; cmp_v = 1; }
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a >= (uint32_t)_b) : (_a >= _b)) goto L_08AE; }
    PCODE_PUSH_BP16(10);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)_bo + (62)), _w); }
L_08AE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x18A6u, 0x087Eu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_18a6_349a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 188u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0u;
    PCODE_POP_BP16(-24);
L_34A2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x0003u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_u = 0; cmp_v = 1; }
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a >= (uint32_t)_b) : (_a >= _b)) goto L_34AE; }
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(-24);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _pv = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pv; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pv + 1u)); }
    goto L_34A2;
L_34AE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB0(0x18A6u, 0x33FAu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x18A6u, 0x33A8u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _t = (sp > 0) ? stk[sp - 1] : 0u; stk[sp++] = _t; }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)_bo + (0)), _w); }
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a != (uint32_t)_b) : (_a != _b)) goto L_34BC; }
    stk[sp++] = 0xFFFFu;
    goto L_34D4;
L_34BC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_bo + (0))); }
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP_EXACT(0x1055u, 0x0EB4u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_bo + (0))); }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x18A6u, 0x33A8u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _t = (sp > 0) ? stk[sp - 1] : 0u; stk[sp++] = _t; }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)_bo + (2)), _w); }
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a == (uint32_t)_b) : (_a == _b)) goto L_34D3; }
    stk[sp++] = 0x3BECu;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP_EXACT(0x1055u, 0x0E74u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_bo + (2))); }
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP_EXACT(0x1055u, 0x0E74u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_34D3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
L_34D4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_18a6_3d38(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(6);
    PCODE_POP_BP16(-22);
L_3D40: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a == (uint32_t)_b) : (_a == _b)) goto L_3D50; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x750Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(-22);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    { uint16_t _fseg = (sp > 0) ? stk[--sp] : 0u, _foff = (sp > 0) ? stk[--sp] : 0u; uint16_t _ca[16] = {0}; for (int _k = 0; _k < 1; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; if (_fseg != 0u || _foff != 0u) { st = call_sub(vm, _fseg, _foff, _ca, 1u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } } }
    PCODE_PUSH_BP16(-24);
    PCODE_POP_BP16(-22);
    goto L_3D40;
L_3D50: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_18a6_4c72(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0u;
    stk[sp++] = 0x100Au;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x18A6u, 0x4158u);
    stk[sp++] = 0u;
    stk[sp++] = 0x100Bu;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x18A6u, 0x4158u);
    stk[sp++] = 0u;
    stk[sp++] = 0x100Cu;
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB0(0x18A6u, 0x4158u);
    stk[sp++] = 0u;
    stk[sp++] = 0x100Du;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x18A6u, 0x4158u);
    stk[sp++] = 0u;
    stk[sp++] = 0x100Eu;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x18A6u, 0x4158u);
    stk[sp++] = 0u;
    stk[sp++] = 0x100Fu;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x18A6u, 0x4158u);
    stk[sp++] = 0x0003u;
    PCODE_CALL_SUB0(0x18A6u, 0x4140u);
    stk[sp++] = 40u;
    PCODE_CALL_SUB0(0x18A6u, 0x4C26u);
    stk[sp++] = 0u;
    stk[sp++] = 0x1010u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x18A6u, 0x4158u);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_18a6_4d68(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 242u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0u;
    stk[sp++] = 0x100Au;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x18A6u, 0x4158u);
    stk[sp++] = 0u;
    stk[sp++] = 0x100Bu;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x18A6u, 0x4158u);
    stk[sp++] = 0u;
    stk[sp++] = 0x1011u;
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB0(0x18A6u, 0x4158u);
    stk[sp++] = 0u;
    PCODE_POP_BP16(-22);
L_4D82: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 6u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_u = 0; cmp_v = 1; }
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a >= (uint32_t)_b) : (_a >= _b)) goto L_4D9A; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 2u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] % _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_4D8E;
    PCODE_PUSH_BP16(6);
    goto L_4D8F;
L_4D8E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
L_4D8F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_POP_BP16(-28);
    stk[sp++] = 0u;
    PCODE_PUSH_BP16(-22);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (4114));
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB0(0x18A6u, 0x4158u);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pv = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pv; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pv + 1u)); }
    goto L_4D82;
L_4D9A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0u;
    stk[sp++] = 0x100Fu;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x18A6u, 0x4158u);
    stk[sp++] = 40u;
    PCODE_POP_BP16(-26);
    stk[sp++] = 4u;
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x0922u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x0922u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_u = 0; cmp_v = 1; }
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a < (uint32_t)_b) : (_a < _b)) goto L_4DAE; }
    stk[sp++] = 0x0003u;
    PCODE_POP_BP16(-24);
L_4DAE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB0(0x18A6u, 0x4140u);
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x0003u;
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a != (uint32_t)_b) : (_a != _b)) goto L_4DBF; }
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x18A6u, 0x4C26u);
    stk[sp++] = 0u;
    stk[sp++] = 0x1010u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x18A6u, 0x4158u);
    stk[sp++] = 0x0001u;
    goto L_4DCC;
L_4DBF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0u;
    stk[sp++] = 0x1018u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x18A6u, 0x4158u);
    stk[sp++] = 0u;
    stk[sp++] = 0x1019u;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x18A6u, 0x4158u);
    stk[sp++] = 0u;
L_4DCC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_2078_0296(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(6);
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x31BCu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x7176u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)_bo + (0)), _w); }
    stk[sp++] = 0u; stk[sp++] = 0u;
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _hi = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, (uint16_t)(_p + 68u), (_hi << 16) | _lo); }
    stk[sp++] = 0u;
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 64u), _v); }
    stk[sp++] = 0u;
    PCODE_PUSH_BP16(6);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 66u), _v); }
    stk[sp++] = 0x8006u;
    stk[sp++] = 0u;
    { uint16_t _t = (sp > 0) ? stk[sp - 1] : 0u; stk[sp++] = _t; }
    stk[sp++] = 0u;
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    if (sp > 0) sp--;
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x294Eu, 2);
    PCODE_PUSH_BP16(6);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_2078_4ffa(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(6);
    stk[sp++] = 81u;
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_u = 0; cmp_v = 1; }
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a < (uint32_t)_b) : (_a < _b)) goto L_5009; }
    stk[sp++] = 0u;
    goto L_5036;
L_5009: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x18A6u, 0x2480u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x34ECu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-28);
    stk[sp++] = 0u;
    PCODE_PEEK_BP16(-24);
    PCODE_POP_BP16(-22);
L_5014: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-26);
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_u = 0; cmp_v = 1; }
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a >= (uint32_t)_b) : (_a >= _b)) goto L_5031; }
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x4434u;
    PCODE_PUSH_BP16(10);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    { uint16_t _fseg = (sp > 0) ? stk[--sp] : 0u, _foff = (sp > 0) ? stk[--sp] : 0u; uint16_t _ca[16] = {0}; for (int _k = 0; _k < 2; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; if (_fseg != 0u || _foff != 0u) { st = call_sub(vm, _fseg, _foff, _ca, 2u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } stk[sp++] = (uint16_t)(cr & 0xFFFFu); } else stk[sp++] = 0u; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_502E;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP16(8);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _pv = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pv; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pv + 1u)); }
    stk[sp++] = (uint16_t)(vm->tmp & 0xFFFFu);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
L_502E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pv = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pv; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pv + 1u)); }
    goto L_5014;
L_5031: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(-24);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    PCODE_PUSH_BP16(-24);
L_5036: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_037c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 202u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9291u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u; if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_038E;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9291u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u; if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x9291u, (uint8_t)(_w & 0xFFu)); }
L_038E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] % _b); }
    PCODE_POP_BP16(5);
    stk[sp++] = 157u;
    PCODE_PUSH_BP_ADDR(-338);
    { int _n = (sp >= 2) ? 2 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x661Cu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP_ADDR(-338);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x2078u, 0x4FFEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-342);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_03A5;
    stk[sp++] = 0xFFFFu;
    goto L_03CE;
L_03A5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x34ECu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-340);
    stk[sp++] = 0u;
    PCODE_POP_BP16(-22);
L_03AB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-342);
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_u = 0; cmp_v = 1; }
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a >= (uint32_t)_b) : (_a >= _b)) goto L_03CD; }
    PCODE_PUSH_BP_ADDR(-338);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_CALL_SUB_POP_EXACT(0x18A6u, 0x1A1Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-24);
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a != (uint32_t)_b) : (_a != _b)) goto L_03BD; }
L_03BA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pv = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pv; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pv + 1u)); }
    goto L_03AB;
L_03BD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-340);
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x34ECu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x19D6u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x4772u;
    PCODE_PUSH_BP16(10);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { int16_t _b = (int16_t)((sp > 0) ? stk[--sp] : 0u), _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = _a; cmp_b = _b; cmp_u = 0; cmp_v = 1; }
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a >= (uint32_t)_b) : (_a >= _b)) goto L_03CB; }
    PCODE_PUSH_BP16(-24);
    goto L_03CE;
L_03CB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_03BA;
L_03CD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
L_03CE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_2078_57ac(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 134u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x28FDu, 0x4C1Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x07D5u;
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_EXACT(0x28FDu, 0x3F08u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0140u;
    stk[sp++] = 0x00C8u;
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    stk[sp++] = vm->ss;
    stk[sp++] = 0x158Au;
    { int _n = (sp >= 4) ? 4 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3D82u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB0(0x18A6u, 0x637Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_2078_624a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(10);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6256;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x2078u, 0x623Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_6259;
L_6256: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x2078u, 0x6228u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_6259: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_2078_62a8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0u;
    PCODE_POP_BP16(-36);
    stk[sp++] = 0u;
    PCODE_POP_BP16(-34);
    stk[sp++] = 0x03E8u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x370Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x596Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-32);
    stk[sp++] = 0u;
    PCODE_POP_BP16(-30);
    stk[sp++] = 0x0001u;
    PCODE_POP_BP16(-28);
    stk[sp++] = 0u;
    PCODE_POP_BP16(-26);
    stk[sp++] = 0x03E8u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x37A6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x596Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-24);
    stk[sp++] = 0u;
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x004Eu;
    PCODE_CALL_SUB_POP_EXACT(0x1055u, 0x0E28u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)), _w); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_62D0;
    stk[sp++] = 0u;
    goto L_62D5;
L_62D0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-36);
    stk[sp++] = 2u;
    stk[sp++] = 0x45BCu;
    PCODE_PUSH_BP16(-40);
    PCODE_CALL_SUB0(0x2078u, 0x525Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_62D5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)), _w); }
    if (sp > 0) sp--;
    PCODE_CALL_SUB0(0x1055u, 0x5DFCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(-38);
    if (sp > 0) sp--;
    PCODE_PUSH_BP16(-30);
    PCODE_PUSH_BP16(8);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 0u), _v); }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(10);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 0u), _v); }
    PCODE_PUSH_BP16(-38);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-42)), _w); }
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)), _w); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_62ED;
    goto L_62F2;
L_62ED: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(-40);
    if (sp > 0) sp--;
L_62F2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-30);
    PCODE_PUSH_BP16(-22);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_0a78(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0051u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a >= (uint32_t)_b) : (_a >= _b)) goto L_0A9A; }
    stk[sp++] = 0u;
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0x0027u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a < (uint32_t)_b) : (_a < _b)) goto L_0A97; }
    stk[sp++] = 0u;
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0051u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a < (uint32_t)_b) : (_a < _b)) goto L_0A93; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_0A93: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), _w); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0A97;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_0A97: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _w); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0A9C;
L_0A9A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_0AF9;
L_0A9C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x1055u, 0x44F4u, 2);
    stk[sp++] = 0x0003u;
    PCODE_PUSH_BP_ADDR(-26);
    { int _n = (sp >= 2) ? 2 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x661Cu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x2078u, 0x5828u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a != (uint32_t)_b) : (_a != _b)) goto L_0AD1; }
    stk[sp++] = 0u;
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a == (uint32_t)_b) : (_a == _b)) goto L_0AB3; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_0AB3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _w); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0AD1;
    stk[sp++] = 0u;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    { int _n = (sp >= 3) ? 3 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x2078u, 0x578Cu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) { uint16_t _w = stk[sp - 1]; stk[sp++] = _w; }
    PCODE_POP_BP16(5);
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a != (uint32_t)_b) : (_a != _b)) goto L_0AD1; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x3572u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x217Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP_ADDR(-26);
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x2078u, 0x57DAu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_0AF9;
L_0AD1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a == (uint32_t)_b) : (_a == _b)) goto L_0AF9; }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x2078u, 0x560Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x878Cu, _w); }
    PCODE_PUSH_BP16(10);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x878Eu, _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1A28u);
    stk[sp++] = 8u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0AEB;
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x34ECu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _w); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0AEE;
L_0AEB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x18A6u, 0x6428u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_0AF9;
L_0AEE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x3572u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x3572u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x28FDu, 0x02A0u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-26);
    PCODE_CALL_SUB0(0x18A6u, 0x637Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_0AF9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_2782(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 224u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x92BBu);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_27AA;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x92BBu);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x92BBu, (uint8_t)(_w & 0xFFu)); }
    stk[sp++] = 8u;
    stk[sp++] = 0x0040u;
    stk[sp++] = 0x49BEu;
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 8u;
    stk[sp++] = 0x00B0u;
    stk[sp++] = 0x49C2u;
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 8u;
    stk[sp++] = 0x0120u;
    stk[sp++] = 0x49C6u;
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x3624u;
    PCODE_CALL_SUB_POP_EXACT(0x1055u, 0x13C4u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_27AA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-88);
    PCODE_CALL_SUB0(0x28FDu, 0x25AEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x49BEu;
    PCODE_PUSH_BP16(10);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _idx = (sp > 0) ? stk[--sp] : 0u, _base = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_base + _idx * 2u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0u;
    PCODE_PUSH_BP_ADDR(-88);
    PCODE_CALL_SUB0(0x28FDu, 0x2604u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0u;
    PCODE_PUSH_BP_ADDR(-88);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x1CCEu, 2);
    PCODE_PUSH_BP_ADDR(-88);
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x25EEu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_2ee8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0028u;
    PCODE_PUSH_BP_ADDR(-104);
    PCODE_CALL_SUB0(0x1055u, 0x7350u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-104);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x172Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-106);
    stk[sp++] = 0xFFFFu;
    PCODE_POP_BP16(-24);
    stk[sp++] = 0u;
    PCODE_POP_BP16(-22);
L_2EFE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-106);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a >= (uint32_t)_b) : (_a >= _b)) goto L_2F13; }
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP_ADDR(-104);
    PCODE_PUSH_BP16(-22);
    { uint16_t _idx = (sp > 0) ? stk[--sp] : 0u, _base = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_base + _idx * 2u)); }
    PCODE_CALL_SUB0(0x28FDu, 0x2EB8u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _w); }
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a == (uint32_t)_b) : (_a == _b)) goto L_2F10; }
    goto L_2F13;
L_2F10: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _old = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _old; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_old + 1u)); }
    goto L_2EFE;
L_2F13: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a != (uint32_t)_b) : (_a != _b)) goto L_2F1B; }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x28FDu, 0x2D3Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_2F2A;
L_2F1B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x71C2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0472u;
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_EXACT(0x28FDu, 0x3F08u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x158Au;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x28FDu, 0x2786u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2F2A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_2fd6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0028u;
    PCODE_PUSH_BP_ADDR(-104);
    PCODE_CALL_SUB0(0x1055u, 0x7350u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-104);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x172Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-106);
    stk[sp++] = 0xFFFFu;
    PCODE_POP_BP16(-24);
    stk[sp++] = 0u;
    PCODE_POP_BP16(-22);
L_2FEC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-106);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a >= (uint32_t)_b) : (_a >= _b)) goto L_3000; }
    PCODE_PUSH_BP_ADDR(-104);
    PCODE_PUSH_BP16(-22);
    { uint16_t _idx = (sp > 0) ? stk[--sp] : 0u, _base = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_base + _idx * 2u)); }
    PCODE_CALL_SUB0(0x28FDu, 0x2FA8u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _w); }
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a == (uint32_t)_b) : (_a == _b)) goto L_2FFD; }
    goto L_3000;
L_2FFD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _old = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _old; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_old + 1u)); }
    goto L_2FEC;
L_3000: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a != (uint32_t)_b) : (_a != _b)) goto L_3008; }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x28FDu, 0x2D3Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_3017;
L_3008: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0474u;
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_EXACT(0x28FDu, 0x3F08u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x158Au;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x28FDu, 0x2786u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_3017: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_30fa(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 132u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0028u;
    PCODE_PUSH_BP_ADDR(-104);
    PCODE_CALL_SUB0(0x1055u, 0x7350u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-104);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x172Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-106);
    stk[sp++] = 0xFFFFu;
    PCODE_POP_BP16(-24);
    stk[sp++] = 0u;
    PCODE_POP_BP16(-22);
L_3110: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-106);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a >= (uint32_t)_b) : (_a >= _b)) goto L_3124; }
    PCODE_PUSH_BP_ADDR(-104);
    PCODE_PUSH_BP16(-22);
    { uint16_t _idx = (sp > 0) ? stk[--sp] : 0u, _base = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_base + _idx * 2u)); }
    PCODE_CALL_SUB0(0x28FDu, 0x30C2u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _w); }
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a == (uint32_t)_b) : (_a == _b)) goto L_3121; }
    goto L_3124;
L_3121: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _old = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _old; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_old + 1u)); }
    goto L_3110;
L_3124: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a != (uint32_t)_b) : (_a != _b)) goto L_312C; }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x28FDu, 0x2D3Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_313B;
L_312C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0477u;
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_EXACT(0x28FDu, 0x3F08u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x158Au;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x28FDu, 0x2786u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_313B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_3da0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP_ADDR(-112);
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x39F8u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0xFFFFu;
    if (sp > 0) { uint16_t _w = stk[sp - 1]; stk[sp++] = _w; }
    PCODE_PUSH_BP_ADDR(-112);
    { int _n = (sp >= 4) ? 4 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x6F86u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    PCODE_PUSH_BP_ADDR(12);
    PCODE_PUSH_BP_ADDR(-112);
    PCODE_CALL_SUB0(0x3B1Au, 0x6948u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-74);
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x3A12u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_3e1c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 184u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP_ADDR(-112);
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x39F8u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0xFFFFu;
    if (sp > 0) { uint16_t _w = stk[sp - 1]; stk[sp++] = _w; }
    PCODE_PUSH_BP_ADDR(-112);
    PCODE_CALL_SUB0(0x43B3u, 0x4790u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    PCODE_PUSH_BP_ADDR(12);
    PCODE_PUSH_BP_ADDR(-112);
    PCODE_CALL_SUB0(0x3B1Au, 0x6948u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-74);
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x3A12u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_3e64(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 162u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP_ADDR(-112);
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x39F8u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0xFFFFu;
    if (sp > 0) { uint16_t _w = stk[sp - 1]; stk[sp++] = _w; }
    PCODE_PUSH_BP_ADDR(-112);
    PCODE_CALL_SUB0(0x43B3u, 0x476Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    PCODE_PUSH_BP_ADDR(12);
    PCODE_PUSH_BP_ADDR(-112);
    PCODE_CALL_SUB0(0x3B1Au, 0x6948u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-74);
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x3A12u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_466c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 214u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP_ADDR(-90);
    PCODE_CALL_SUB0(0x18A6u, 0x07FCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x28FDu, 0x42AAu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-92);
    stk[sp++] = 0u;
    PCODE_PUSH_BP_ADDR(-90);
    PCODE_CALL_SUB0(0x18A6u, 0x087Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0D00u;
    PCODE_POP_BP16(-22);
L_4686: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x71C2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0236u;
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_EXACT(0x28FDu, 0x3F08u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0u;
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x4F5Au;
    stk[sp++] = 0x158Au;
    { int _n = (sp >= 4) ? 4 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x76AEu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(-92);
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x28FDu, 0x4306u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0D02u;
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a != (uint32_t)_b) : (_a != _b)) goto L_46AD; }
    stk[sp++] = 0u;
    PCODE_PUSH_BP16(-92);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_46A8;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_46A8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-94)), _w); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_46AD;
    goto L_4686;
L_46AD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP_ADDR(-90);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x1CCEu, 2);
    PCODE_PUSH_BP16(-22);
    PCODE_POP_BP16(-94);
    PCODE_PUSH_BP_ADDR(-90);
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x18A6u, 0x085Au, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-94);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_7716(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 140u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP_ADDR(-102);
    PCODE_CALL_SUB0(0x28FDu, 0x5E06u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x28FDu, 0x7622u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x51F6u, (uint8_t)(_w & 0xFFu)); }
    PCODE_CALL_SUB0(0x28FDu, 0x7632u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP_ADDR(-102);
    PCODE_CALL_SUB0(0x28FDu, 0x5F6Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x52D0u);
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a != (uint32_t)_b) : (_a != _b)) goto L_7744; }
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
L_7744: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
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

Vm38cdStatus decomp_31ca_134e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9436u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1360;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9436u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x9436u, (uint8_t)(_w & 0xFFu)); }
L_1360: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0u;
    PCODE_POP_BP16(-22);
    stk[sp++] = 0u;
    PCODE_POP_BP16(-24);
L_1364: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a >= (uint32_t)_b) : (_a >= _b)) goto L_1370; }
    stk[sp++] = 0u;
    PCODE_PUSH_BP_ADDR(-30);
    PCODE_PUSH_BP16(-24);
    { uint16_t _idx = (sp > 0) ? stk[--sp] : 0u, _base = (sp > 0) ? stk[--sp] : 0u, _val = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_base + _idx * 2u), _val); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _old = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _old; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_old + 1u)); }
    goto L_1364;
L_1370: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1376;
    stk[sp++] = 0x0003u;
    PCODE_PUSH_BP_ADDR(-30);
    PCODE_CALL_SUB0(0x28FDu, 0x766Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_1376: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x540Au);
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB_POP_EXACT(0x1055u, 0x0EB4u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x526Au);
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB_POP_EXACT(0x1055u, 0x0E74u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB_POP_EXACT(0x28FDu, 0x5D8Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1387;
    PCODE_PUSH_BP16(-22);
    goto L_13A7;
L_1387: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-30);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x31CAu, 0x132Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), _w); }
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a == (uint32_t)_b) : (_a == _b)) goto L_139C; }
    PCODE_PUSH_BP16(-32);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x35E4u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x71C2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0067u;
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_EXACT(0x28FDu, 0x3F08u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x158Au;
    { int _n = (sp >= 1) ? 1 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x5D6Eu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_139C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x2238u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a != (uint32_t)_b) : (_a != _b)) goto L_13A6; }
    stk[sp++] = 0x8000u;
    PCODE_POP_BP16(-22);
L_13A6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
L_13A7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_145a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0u;
    PCODE_POP_BP16(-26);
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP16(10);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 0u), _v); }
    stk[sp++] = 0u;
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(8);
    PCODE_POP_BP16(-22);
L_1469: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a == (uint32_t)_b) : (_a == _b)) goto L_14AA; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x0922u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0064u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a >= (uint32_t)_b) : (_a >= _b)) goto L_149C; }
    stk[sp++] = 0x001Eu;
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _w); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_149C;
    stk[sp++] = 0u;
    PCODE_PUSH_BP16(-22);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x7442u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1483;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_1483: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _w); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_149C;
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(-22);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x09ACu, 2);
    stk[sp++] = 0x0001u;
    PCODE_POP_BP16(-26);
    stk[sp++] = 0x0001u;
    stk[sp++] = 10u;
    PCODE_PUSH_BP16(-22);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    PCODE_CALL_SUB_POP_EXACT(0x28FDu, 0x6CFAu, 1);
    PCODE_PUSH_BP16(10);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a != (uint32_t)_b) : (_a != _b)) goto L_149A; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    PCODE_PUSH_BP16(10);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 0u), _v); }
L_149A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _old = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _old; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_old + 1u)); }
    goto L_14A1;
L_149C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    if (sp > 0) { uint16_t _w = stk[sp - 1]; stk[sp++] = _w; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    PCODE_CALL_SUB_POP_EXACT(0x28FDu, 0x6CFAu, 1);
L_14A1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0032u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x2746u, 2);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _old = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _old; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_old + (2))); }
    goto L_1469;
L_14AA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 2u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_u ? ((uint32_t)_a < (uint32_t)_b) : (_a < _b)) goto L_14B2; }
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP16(10);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 0u), _v); }
L_14B2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_1ca8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x001Eu;
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1CB5;
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x0C40u, 2);
L_1CB5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB0(0x31CAu, 0x1C74u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0064u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x2746u, 2);
    stk[sp++] = 0x0064u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x27E6u, 2);
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x0FB2u, 1);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_41ec(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    int _cb_stk[32]; int _cb_sp = 0;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 146u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 146u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x2814u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x0886u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 4u;
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 7u);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    stk[sp++] = 10u;
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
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
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4216;
    stk[sp++] = 0x0005u;
    stk[sp++] = 0x0003u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x5A0Eu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
L_4216: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x31CAu, 0x3FB2u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x0FF2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4223;
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _old = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _old; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_old + (10))); }
L_4223: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    /* BITF_LD nb=0 no-op */
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_425B;
    PCODE_PUSH_BP16(-22);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _w); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_425B;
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
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x2854u, 2);
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x2948u, 2);
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x2886u, 2);
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 10u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
L_4249: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x21A8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x21A8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x1B26u, 3);
    stk[sp++] = 0x0001u;
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) { case 0: goto L_4261; default: break; } }
    else { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x0886u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 6u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP_EXACT(0x28FDu, 0x6CFAu, 1);
    goto L_4266;
L_425B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 6u;
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 5u);
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 0; goto L_4249; }
L_4261: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) { uint16_t _w = stk[sp - 1]; stk[sp++] = _w; }
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP_EXACT(0x28FDu, 0x6CFAu, 1);
    stk[sp++] = 0u;
    PCODE_POP_BP16(-22);
L_4266: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_18a6_02a8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 180u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a % _b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0004u;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x308Cu, 4);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 96u)); }
    PCODE_PUSH_BP16(10);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_CALL_SUB0(0x18A6u, 0x0100u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_18a6_5f9a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_bo + (0))); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5FAE;
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0051u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; }
    if (cmp_u ? ((uint32_t)cmp_a < (uint32_t)cmp_b) : (cmp_a < cmp_b)) goto L_5FAC;
    goto L_601C;
L_5FAC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_5FB6;
L_5FAE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0027u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; }
    if (cmp_u ? ((uint32_t)cmp_a < (uint32_t)cmp_b) : (cmp_a < cmp_b)) goto L_5FB6;
    goto L_601C;
L_5FB6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)_bo + (2)), _w); }
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_bo + (0))); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5FEE;
    PCODE_PUSH_BP16(10);
    PCODE_POP_BP16(-28);
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_bo + (8))); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_5FD1;
    stk[sp++] = 0x0236u;
    PCODE_CALL_SUB_POP_EXACT(0x1055u, 0x0E28u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_5FCC;
    stk[sp++] = 0x0000u;
    goto L_5FCF;
L_5FCC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x1055u, 0x2386u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_5FCF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)_bo + (8)), _w); }
L_5FD1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5FE8;
    stk[sp++] = 0x0001u;
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_bo + (8))); }
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x3D48u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5FE7;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP_EXACT(0x1055u, 0x44F4u, 2);
    PCODE_PUSH_BP16(-28);
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_bo + (8))); }
    PCODE_CALL_SUB0(0x1055u, 0x24CCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_5FE7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_5FEC;
L_5FE8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_bo + (8))); }
    PCODE_CALL_SUB0(0x1055u, 0x2554u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_5FEC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_601C;
L_5FEE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    PCODE_POP_BP16(-26);
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_bo + (6))); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_6001;
    stk[sp++] = 0x0052u;
    PCODE_CALL_SUB_POP_EXACT(0x1055u, 0x0E28u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_5FFC;
    stk[sp++] = 0x0000u;
    goto L_5FFF;
L_5FFC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP_EXACT(0x1055u, 0x1C66u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_5FFF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)_bo + (6)), _w); }
L_6001: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_bo + (6))); }
    PCODE_CALL_SUB_POP_EXACT(0x1055u, 0x1D6Au, 1);
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 0x0027u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; }
    if (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)) goto L_601C;
    PCODE_PUSH_BP16(8);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6018;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x217Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_CALL_SUB_POP_EXACT(0x18A6u, 0x1672u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0018u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    PCODE_CALL_SUB_POP_EXACT(0x1055u, 0x45A2u, 2);
L_6018: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_bo + (6))); }
    PCODE_CALL_SUB_POP_EXACT(0x1055u, 0x1D48u, 2);
L_601C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_2078_5788(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x21A8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_579E;
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x2078u, 0x564Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x2078u, 0x567Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_579D;
    stk[sp++] = 0xFFFFu;
    goto L_57A5;
L_579D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_57A3;
L_579E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x2078u, 0x570Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_57A3;
    stk[sp++] = 0xFFFFu;
    goto L_57A5;
L_57A3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0050u;
L_57A5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_2ac2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    int _cb_stk[32]; int _cb_sp = 0; (void)_cb_stk; (void)_cb_sp;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 164u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 164u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0028u;
    PCODE_PUSH_BP_ADDR(-104);
    PCODE_CALL_SUB0(0x1055u, 0x7350u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-104);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x172Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-106);
    stk[sp++] = 0xFFFFu;
    PCODE_POP_BP16(-24);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_2AD8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-106);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; }
    if (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)) goto L_2AEC;
L_2ADE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-104);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) { case 0: goto L_2AE7; default: break; } }
    else if (!vm->enable_ret_quote) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x2D20u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2AE9;
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 0; goto L_2ADE; }
L_2AE7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_POP_BP16(-24);
    goto L_2AEC;
L_2AE9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _old = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _old; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_old + 1u)); }
    goto L_2AD8;
L_2AEC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0xFFFFu;
    if (cmp_a != cmp_b) goto L_2AF4;
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x28FDu, 0x2928u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_2B03;
L_2AF4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0464u;
    { uint16_t _ca[16] = {0}; int _pn = (1 > sp) ? sp : 1; for (int _k = 0; _k < _pn; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_pn, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _ca[16] = {0}; int _pn = (2 > sp) ? sp : 2; for (int _k = 0; _k < _pn; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_pn, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x158Au;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x28FDu, 0x2786u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2B03: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_2ba6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = 0x0028u;
    PCODE_PUSH_BP_ADDR(-104);
    PCODE_CALL_SUB0(0x1055u, 0x7350u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-104);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x172Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-106);
    stk[sp++] = 0xFFFFu;
    PCODE_POP_BP16(-24);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_2BBD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-106);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; }
    if (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)) goto L_2BD2;
L_2BC3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-104);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) { case 0: goto L_2BCD; default: break; } }
    else if (!vm->enable_ret_quote) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_CALL_SUB0(0x28FDu, 0x2B88u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2BCF;
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 0; goto L_2BC3; }
L_2BCD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_POP_BP16(-24);
    goto L_2BD2;
L_2BCF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _old = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _old; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_old + 1u)); }
    goto L_2BBD;
L_2BD2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0xFFFFu;
    if (cmp_a != cmp_b) goto L_2BDA;
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x28FDu, 0x2928u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_2BEC;
L_2BDA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x2278u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x71C2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0461u;
    { uint16_t _ca[16] = {0}; int _pn = (1 > sp) ? sp : 1; for (int _k = 0; _k < _pn; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_pn, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _ca[16] = {0}; int _pn = (3 > sp) ? sp : 3; for (int _k = 0; _k < _pn; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_pn, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x158Au;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x28FDu, 0x2786u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2BEC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_2c52(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    int _cb_stk[32]; int _cb_sp = 0; (void)_cb_stk; (void)_cb_sp;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 204u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 204u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x28FDu, 0x2BF8u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2C5E;
    goto L_2C87;
L_2C5E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0028u;
    PCODE_PUSH_BP_ADDR(-102);
    PCODE_CALL_SUB0(0x1055u, 0x7350u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-102);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x172Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-106);
    stk[sp++] = 0xFFFFu;
    PCODE_POP_BP16(-104);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_2C6E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-106);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; }
    if (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)) goto L_2C83;
L_2C74: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-102);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) { case 0: goto L_2C7D; default: break; } }
    else if (!vm->enable_ret_quote) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_CALL_SUB0(0x28FDu, 0x2C28u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2C80;
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 0; goto L_2C74; }
L_2C7D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_POP_BP16(-104);
    goto L_2C83;
L_2C80: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _old = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _old; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_old + 1u)); }
    goto L_2C6E;
L_2C83: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-104);
    stk[sp++] = 0xFFFFu;
    if (cmp_a != cmp_b) goto L_2C8C;
L_2C87: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x28FDu, 0x2928u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_2C93;
L_2C8C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0460u;
    { uint16_t _ca[16] = {0}; int _pn = (1 > sp) ? sp : 1; for (int _k = 0; _k < _pn; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_pn, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x28FDu, 0x2786u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2C93: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_3352(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0028u;
    PCODE_PUSH_BP_ADDR(-104);
    PCODE_CALL_SUB0(0x1055u, 0x7350u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-104);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x172Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-106);
    stk[sp++] = 0xFFFFu;
    PCODE_POP_BP16(-24);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_3368: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-106);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; }
    if (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)) goto L_3379;
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_PUSH_BP_ADDR(-104);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_CALL_SUB0(0x28FDu, 0x3322u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3376;
    goto L_3379;
L_3376: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _old = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _old; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_old + 1u)); }
    goto L_3368;
L_3379: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0xFFFFu;
    if (cmp_a != cmp_b) goto L_3381;
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x28FDu, 0x31F8u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_3390;
L_3381: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x71C2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0486u;
    { uint16_t _ca[16] = {0}; int _pn = (1 > sp) ? sp : 1; for (int _k = 0; _k < _pn; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3CF6u, _ca, (uint8_t)_pn, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _ca[16] = {0}; int _pn = (2 > sp) ? sp : 2; for (int _k = 0; _k < _pn; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_pn, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x158Au;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x28FDu, 0x2786u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_3390: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_2c9a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x19D6u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), _w); }
    stk[sp++] = 0x003Cu;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; }
    if (cmp_u ? ((uint32_t)cmp_a > (uint32_t)cmp_b) : (cmp_a > cmp_b)) goto L_2CB2;
    goto L_2CC5;
L_2CB2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x8000u;
    PCODE_CALL_SUB_POP_EXACT(0x28FDu, 0x68DEu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-28);
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x8000u;
    PCODE_CALL_SUB_POP_EXACT(0x28FDu, 0x68DEu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(-28);
    PCODE_PUSH_BP16(-26);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; }
    if (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)) goto L_2CC8;
L_2CC5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    goto L_2CD1;
L_2CC8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x31CAu, 0x2C6Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), _w); }
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2CD1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_2cd8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    int _cb_stk[32]; int _cb_sp = 0; (void)_cb_stk; (void)_cb_sp;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 202u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 202u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2D04;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x526Cu);
    PCODE_CALL_SUB0(0x31CAu, 0x2B56u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), _w); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2CFA;
L_2CF1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0148u;
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0x0001u;
    PCODE_CALL_SUB_POP_EXACT(0x28FDu, 0x6302u, 3);
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) { case 0: goto L_2D10; case 1: goto L_2D1E; case 2: goto L_2D39; case 3: goto L_2D3D; default: break; } }
    else if (!vm->enable_ret_quote) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    goto L_2D01;
L_2CFA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0146u;
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0x0001u;
    PCODE_CALL_SUB_POP_EXACT(0x28FDu, 0x6302u, 3);
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) { case 0: goto L_2D10; case 1: goto L_2D1E; case 2: goto L_2D39; case 3: goto L_2D3D; default: break; } }
    else if (!vm->enable_ret_quote) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
L_2D01: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-30);
    goto L_2D3E;
L_2D04: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x19D6u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)), _w); }
    stk[sp++] = 0x003Cu;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; }
    if (cmp_u ? ((uint32_t)cmp_a > (uint32_t)cmp_b) : (cmp_a > cmp_b)) goto L_2D12;
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 0; goto L_2CFA; }
L_2D10: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_2D2A;
L_2D12: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-24);
L_2D14: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x8000u;
    PCODE_CALL_SUB_POP_EXACT(0x28FDu, 0x68DEu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) { case 0: goto L_2D10; case 1: goto L_2D1E; case 2: goto L_2D39; case 3: goto L_2D3D; default: break; } }
    else if (!vm->enable_ret_quote) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_POP_BP16(-28);
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-22);
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 1; goto L_2D14; }
L_2D1E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(-28);
    PCODE_PUSH_BP16(-26);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; }
    if (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)) goto L_2D2D;
    stk[sp++] = 0x0147u;
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0x0001u;
    PCODE_CALL_SUB_POP_EXACT(0x28FDu, 0x6302u, 3);
L_2D2A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    goto L_2D3E;
L_2D2D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x31CAu, 0x2C6Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), _w); }
    PCODE_CALL_SUB_POP_EXACT(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2D3B;
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 2; goto L_2CF1; }
L_2D39: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    goto L_2D3E;
L_2D3B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 3; goto L_2CFA; }
L_2D3D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_2D3E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_32ca(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    int _cb_stk[32]; int _cb_sp = 0; (void)_cb_stk; (void)_cb_sp;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 142u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 142u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x1092u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(8);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_330E;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0xFFFFu;
    if (cmp_a == cmp_b) goto L_32DF;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_32DF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), _w); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_330E;
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0xFFFFu;
    if (cmp_a == cmp_b) goto L_3304;
    stk[sp++] = 0x0001u;
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x170Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _w); }
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x0264u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-30);
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x02DCu, 1);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x02AEu, 2);
    PCODE_PUSH_BP16(-22);
L_32F6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x31CAu, 0x32AEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _w); }
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP_EXACT(0x43B3u, 0x1BEAu, 2);
    stk[sp++] = 0x0001u;
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) { case 0: goto L_3309; case 1: goto L_3313; default: break; } }
    else if (!vm->enable_ret_quote) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x001Eu;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x28FDu, 0x6CFAu, 1);
    goto L_330C;
L_3304: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0002u;
    { uint16_t _w = (sp > 0) ? stk[sp - 1] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 0; goto L_32F6; }
L_3309: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) { uint16_t _w = stk[sp - 1]; stk[sp++] = _w; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x28FDu, 0x6CFAu, 1);
L_330C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_3316;
L_330E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(-22);
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 1; goto L_32F6; }
L_3313: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) { uint16_t _w = stk[sp - 1]; stk[sp++] = _w; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP_EXACT(0x28FDu, 0x6CFAu, 1);
L_3316: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_1055_265c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 440u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x1055u, 0x2560u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x18A6u, 0x5D4Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0320u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D8Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_26D5;
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0119u;
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = 0x0000u;
    PCODE_CALL_SUB0(0x1055u, 0x232Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2677: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0118u;
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP16(6);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2683u: goto L_2683; case 0x2721u: goto L_2721; case 0x2723u: goto L_2723; case 0x272Bu: goto L_272B; case 0x272Du: goto L_272D; case 0x2735u: goto L_2735; case 0x273Bu: goto L_273B; case 0x273Du: goto L_273D; case 0x2745u: goto L_2745; case 0x274Bu: goto L_274B; case 0x274Du: goto L_274D; case 0x2755u: goto L_2755; case 0x275Bu: goto L_275B; case 0x275Du: goto L_275D; case 0x2765u: goto L_2765; case 0x276Bu: goto L_276B; case 0x276Du: goto L_276D; case 0x277Du: goto L_277D; case 0x2784u: goto L_2784; case 0x2786u: goto L_2786; case 0x27A4u: goto L_27A4; case 0x27AAu: goto L_27AA; case 0x27ACu: goto L_27AC; case 0x27B1u: goto L_27B1; case 0x27C7u: goto L_27C7; case 0x27C9u: goto L_27C9; case 0x27DAu: goto L_27DA; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 84u), _v); }
    stk[sp++] = 0x0001u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2683u; } goto L_2677; }
L_2683: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 86u);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0118u;
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x3572u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x18A6u, 0x2152u, 5);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0003u;
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 82u);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x3B1Au, 0x21CEu);
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0118u;
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x3C22u, 1);
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0118u;
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_CALL_SUB0(0x2078u, 0x5854u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-22);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_26BA;
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0118u;
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x3572u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1BDAu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-24);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_26BA;
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0118u;
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_CALL_SUB0(0x2078u, 0x6D50u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
L_26BA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_26C9;
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0118u;
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_CALL_SUB0(0x2078u, 0x73D8u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0118u;
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x3F46u, 1);
L_26C9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x011Au;
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_CALL_SUB0(0x1055u, 0x2630u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_26D3;
    stk[sp++] = 0x0001u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x08A8u, _w); }
L_26D3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_26DC;
L_26D5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0118u;
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x1055u, 0x24CCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_26DC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP_ADDR(-26);
    PCODE_CALL_SUB0(0x1055u, 0x2630u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(-28);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, _a); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (14));
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-26);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0046u);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_CALL_SUB0(0x1055u, 0x6EA2u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_POP_BP16(-44);
    stk[sp++] = 0xFFFFu;
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(8);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0004u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_26FF; }
L_26F3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0320u;
    PCODE_CALL_SUB0(0x3B1Au, 0x39C6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2683u: goto L_2683; case 0x2721u: goto L_2721; case 0x2723u: goto L_2723; case 0x272Bu: goto L_272B; case 0x272Du: goto L_272D; case 0x2735u: goto L_2735; case 0x273Bu: goto L_273B; case 0x273Du: goto L_273D; case 0x2745u: goto L_2745; case 0x274Bu: goto L_274B; case 0x274Du: goto L_274D; case 0x2755u: goto L_2755; case 0x275Bu: goto L_275B; case 0x275Du: goto L_275D; case 0x2765u: goto L_2765; case 0x276Bu: goto L_276B; case 0x276Du: goto L_276D; case 0x277Du: goto L_277D; case 0x2784u: goto L_2784; case 0x2786u: goto L_2786; case 0x27A4u: goto L_27A4; case 0x27AAu: goto L_27AA; case 0x27ACu: goto L_27AC; case 0x27B1u: goto L_27B1; case 0x27C7u: goto L_27C7; case 0x27C9u: goto L_27C9; case 0x27DAu: goto L_27DA; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_CALL_SUB_POP(0x28FDu, 0x36D0u, 1);
    stk[sp++] = 0x0320u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x3572u, 1);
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
    stk[sp++] = 0x0320u;
    PCODE_CALL_SUB0(0x3B1Au, 0x39C6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x1055u, 0x2630u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2683u: goto L_2683; case 0x2721u: goto L_2721; case 0x2723u: goto L_2723; case 0x272Bu: goto L_272B; case 0x272Du: goto L_272D; case 0x2735u: goto L_2735; case 0x273Bu: goto L_273B; case 0x273Du: goto L_273D; case 0x2745u: goto L_2745; case 0x274Bu: goto L_274B; case 0x274Du: goto L_274D; case 0x2755u: goto L_2755; case 0x275Bu: goto L_275B; case 0x275Du: goto L_275D; case 0x2765u: goto L_2765; case 0x276Bu: goto L_276B; case 0x276Du: goto L_276D; case 0x277Du: goto L_277D; case 0x2784u: goto L_2784; case 0x2786u: goto L_2786; case 0x27A4u: goto L_27A4; case 0x27AAu: goto L_27AA; case 0x27ACu: goto L_27AC; case 0x27B1u: goto L_27B1; case 0x27C7u: goto L_27C7; case 0x27C9u: goto L_27C9; case 0x27DAu: goto L_27DA; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0320u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x3572u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x279Du: goto L_279D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_2715: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
L_2716: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0118u;
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2683u: goto L_2683; case 0x2721u: goto L_2721; case 0x2723u: goto L_2723; case 0x272Bu: goto L_272B; case 0x272Du: goto L_272D; case 0x2735u: goto L_2735; case 0x273Bu: goto L_273B; case 0x273Du: goto L_273D; case 0x2745u: goto L_2745; case 0x274Bu: goto L_274B; case 0x274Du: goto L_274D; case 0x2755u: goto L_2755; case 0x275Bu: goto L_275B; case 0x275Du: goto L_275D; case 0x2765u: goto L_2765; case 0x276Bu: goto L_276B; case 0x276Du: goto L_276D; case 0x277Du: goto L_277D; case 0x2784u: goto L_2784; case 0x2786u: goto L_2786; case 0x27A4u: goto L_27A4; case 0x27AAu: goto L_27AA; case 0x27ACu: goto L_27AC; case 0x27B1u: goto L_27B1; case 0x27C7u: goto L_27C7; case 0x27C9u: goto L_27C9; case 0x27DAu: goto L_27DA; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_CALL_SUB0(0x3B1Au, 0x20FAu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_271F;
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x279Du: goto L_279D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_271F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2721u; } goto L_270B; }
L_2721: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2723u; } goto L_2715; }
L_2723: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1822u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x0320u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x3572u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x279Du: goto L_279D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x272Bu; } goto L_270B; }
L_272B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x272Du; } goto L_2715; }
L_272D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x2898u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x0320u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x3572u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x279Du: goto L_279D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2735u; } goto L_2715; }
L_2735: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x3B1Au, 0x19DAu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2739;
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x279Du: goto L_279D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_2739: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x273Bu; } goto L_270B; }
L_273B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x273Du; } goto L_2715; }
L_273D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x1EB6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x0320u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x3572u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x279Du: goto L_279D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2745u; } goto L_2715; }
L_2745: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x3B1Au, 0x315Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2749;
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x279Du: goto L_279D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_2749: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x274Bu; } goto L_270B; }
L_274B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x274Du; } goto L_2715; }
L_274D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x3B1Au, 0x314Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x0320u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x3572u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x279Du: goto L_279D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2755u; } goto L_2715; }
L_2755: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x27FAu, 2);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2759;
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x279Du: goto L_279D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_2759: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x275Bu; } goto L_270B; }
L_275B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x275Du; } goto L_2715; }
L_275D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x2D30u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x0320u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x3572u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x279Du: goto L_279D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2765u; } goto L_2715; }
L_2765: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x21A8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2769;
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x279Du: goto L_279D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_2769: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x276Bu; } goto L_270B; }
L_276B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x276Du; } goto L_2715; }
L_276D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x1B60u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x0320u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x3572u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x279Du: goto L_279D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0320u;
    PCODE_CALL_SUB0(0x3B1Au, 0x39C6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(8);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (-3591));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x277Du; } goto L_2715; }
L_277D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x22A2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0320u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x3572u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x279Du: goto L_279D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2784u; } goto L_26F3; }
L_2784: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2786u; } goto L_2716; }
L_2786: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x2E3Au, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0320u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x3572u, 1);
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
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x162Du, _w); }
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
    PCODE_CALL_SUB0(0x3B1Au, 0x3386u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_27B5;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x27AAu; } goto L_26F3; }
L_27AA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x27ACu; } goto L_2716; }
L_27AC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x3B1Au, 0x337Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x27B1u; } goto L_2716; }
L_27B1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x2078u, 0x638Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0320u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x3572u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_27B5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x011Au;
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_CALL_SUB0(0x2078u, 0x6C50u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_27C0;
    stk[sp++] = 0x0001u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x667Au, _w); }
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
    PCODE_CALL_SUB0(0x2078u, 0x6D3Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0320u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x3572u, 1);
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
    stk[sp++] = 0x0320u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x3572u, 1);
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
    PCODE_CALL_SUB_POP(0x3B1Au, 0x4A08u, 6);
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 0x0001u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_27F5; }
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0320u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_27F5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 0x0002u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_2814; }
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 86u)); }
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 84u)); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x34ECu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x2078u, 0x6D50u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-24);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_2814; }
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0119u;
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB0(0x2078u, 0x73D8u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-28);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2814;
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3F46u, 1);
L_2814: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = 0xFFFFu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_CALL_SUB0(0x1055u, 0x24CCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x1055u, 0x24CCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-410)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_POP_BP16(-24);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_1055_6718(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 244u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x16B0u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0002u;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x3AE4u, 2);
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB0(0x3B1Au, 0x2D14u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
L_672B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0x0008u;
    stk[sp++] = 0x0014u;
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0000u;
    stk[sp++] = vm->ss;
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x674Cu: goto L_674C; case 0x675Au: goto L_675A; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x08CCu;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB0(0x3B1Au, 0x3042u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 2u);
    PCODE_POP_BP16(-24);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_673F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-24);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_6753; }
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a << (_b & 15u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x674Cu; } goto L_672B; }
L_674C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0908u;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB0(0x3B1Au, 0x3042u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_673F;
L_6753: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(10);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 8u);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x675Au; } goto L_672B; }
L_675A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0944u;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB0(0x3B1Au, 0x3042u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x3AE4u, 2);
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 20u), _v); }
    stk[sp++] = 0x009Bu;
    PCODE_CALL_SUB0(0x1055u, 0x65E6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-46);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_18a6_408e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 162u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x30DCu, 1);
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB0(0x3B1Au, 0x2D14u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0008u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0x00A0u;
    stk[sp++] = 0x0080u;
L_40A3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0x9380u;
    PCODE_CALL_SUB_POP(0x544Fu, 0x05F6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x56EEu, 8);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x40D6u: goto L_40D6; case 0x412Du: goto L_412D; case 0x4153u: goto L_4153; case 0x4170u: goto L_4170; case 0x41B9u: goto L_41B9; case 0x421Cu: goto L_421C; case 0x4225u: goto L_4225; case 0x422Au: goto L_422A; case 0x422Du: goto L_422D; case 0x4230u: goto L_4230; case 0x427Eu: goto L_427E; case 0x4287u: goto L_4287; case 0x428Cu: goto L_428C; case 0x428Fu: goto L_428F; case 0x4292u: goto L_4292; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (62))); }
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_4130; }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_40B2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0017u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_40C5; }
    stk[sp++] = 0x0096u;
L_40BA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP_ADDR(-78);
    PCODE_PUSH_BP16(-22);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x40D6u: goto L_40D6; case 0x412Du: goto L_412D; case 0x4153u: goto L_4153; case 0x4170u: goto L_4170; case 0x41B9u: goto L_41B9; case 0x421Cu: goto L_421C; case 0x4225u: goto L_4225; case 0x422Au: goto L_422A; case 0x422Du: goto L_422D; case 0x4230u: goto L_4230; case 0x427Eu: goto L_427E; case 0x4287u: goto L_4287; case 0x428Cu: goto L_428C; case 0x428Fu: goto L_428F; case 0x4292u: goto L_4292; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_40B2;
L_40C5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (62))); }
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <= (uint32_t)cmp_b) : (cmp_a <= cmp_b)); if (_tk) goto L_40DC; }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_40CD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0004u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_40DC; }
    stk[sp++] = 0x555Cu;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x40D6u; } goto L_40BA; }
L_40D6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 19u);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_40CD;
L_40DC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_40DE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0017u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_4130; }
    stk[sp++] = 0x000Cu;
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0010u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_40ED; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
L_40ED: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x28FDu, 0x36D0u, 1);
    PCODE_PUSH_BP_ADDR(-78);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PEEK_BP16(-32);
    stk[sp++] = 0x0007u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >  (uint32_t)cmp_b) : (cmp_a >  cmp_b)); if (_tk) goto L_4103; }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-30);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-28);
    stk[sp++] = 0x0080u;
    PCODE_PEEK_BP16(-26);
    PCODE_POP_BP16(-24);
    goto L_410F;
L_4103: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0080u;
    PCODE_POP_BP16(-30);
    stk[sp++] = 0x0040u;
    PCODE_POP_BP16(-28);
    stk[sp++] = 0x0020u;
    PCODE_POP_BP16(-26);
    stk[sp++] = 0x0040u;
    PCODE_POP_BP16(-24);
L_410F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x3C40u;
    PCODE_PUSH_BP16(-32);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x93A8u;
    PCODE_CALL_SUB0(0x3B1Au, 0x04BCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x3C74u;
    PCODE_PUSH_BP16(-32);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = 0x9348u;
    PCODE_CALL_SUB_POP(0x544Fu, 0x091Cu, 6);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x9380u;
    PCODE_CALL_SUB0(0x3B1Au, 0x04BCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x93A8u;
    PCODE_CALL_SUB0(0x3B1Au, 0x04BCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5EFAu, 4);
    PCODE_PUSH_BP16(-30);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
    PCODE_PUSH_BP16(-28);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(-24);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x412Du; } goto L_40A3; }
L_412D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_40DE;
L_4130: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 256u), _v); }
    PCODE_PUSH_BP16(-500);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x40D6u: goto L_40D6; case 0x412Du: goto L_412D; case 0x4153u: goto L_4153; case 0x4170u: goto L_4170; case 0x41B9u: goto L_41B9; case 0x421Cu: goto L_421C; case 0x4225u: goto L_4225; case 0x422Au: goto L_422A; case 0x422Du: goto L_422D; case 0x4230u: goto L_4230; case 0x427Eu: goto L_427E; case 0x4287u: goto L_4287; case 0x428Cu: goto L_428C; case 0x428Fu: goto L_428F; case 0x4292u: goto L_4292; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_CALL_SUB0(0x18A6u, 0x2102u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 464u), _v); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_4141;
    PCODE_POP_BP16(-26);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x555Cu);
L_4141: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD52u);
    PCODE_PUSH_BP_ADDR(-84);
    PCODE_CALL_SUB0(0x18A6u, 0x0D04u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x3B1Au, 0x04BCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP_ADDR(-84);
    PCODE_CALL_SUB_POP(0x544Fu, 0x05F6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x3B1Au, 0x04BCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-84);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x56EEu, 8);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x18A6u, 0xAD15u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x9380u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4153u; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_4153: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_POP_BP16(-34);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x3DE6u);
    PCODE_POP_BP16(-34);
    PCODE_PUSH_BP16(-36);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (10));
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD52u);
    PCODE_PUSH_BP16(10);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_416A;
    stk[sp++] = 0x013Fu;
    stk[sp++] = 0x00C7u;
L_4162: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x56EEu, 8);
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x3B1Au, 0x04BCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x40D6u: goto L_40D6; case 0x412Du: goto L_412D; case 0x4153u: goto L_4153; case 0x4170u: goto L_4170; case 0x41B9u: goto L_41B9; case 0x421Cu: goto L_421C; case 0x4225u: goto L_4225; case 0x422Au: goto L_422A; case 0x422Du: goto L_422D; case 0x4230u: goto L_4230; case 0x427Eu: goto L_427E; case 0x4287u: goto L_4287; case 0x428Cu: goto L_428C; case 0x428Fu: goto L_428F; case 0x4292u: goto L_4292; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    goto L_4170;
L_416A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x00D5u;
    stk[sp++] = 0x0085u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4170u; } goto L_4162; }
L_4170: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-48);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_b + _i * 2u); }
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x7FFFu);
    PCODE_POP_BP16(-42);
    PCODE_POP_BP16(-40);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD52u);
    stk[sp++] = 0xFFFFu;
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP_ADDR(-208);
    PCODE_CALL_SUB0(0x3B1Au, 0x556Au);
    stk[sp++] = 0xFFFFu;
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP_ADDR(-114);
    PCODE_CALL_SUB0(0x3B1Au, 0x556Au);
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP_ADDR(-208);
    PCODE_CALL_SUB0(0x3B1Au, 0x63E4u);
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(10);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    PCODE_PUSH_BP_ADDR(-208);
    PCODE_CALL_SUB_POP(0x28FDu, 0x36D0u, 1);
    { uint16_t _o = (uint16_t)(vm->bp + 0x000Cu); stk[sp++] = _o; stk[sp++] = vm->ds; }
L_4197: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x544Fu, 0x091Cu, 6);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x00D5u;
    PCODE_PUSH_BP16(10);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x40D6u: goto L_40D6; case 0x412Du: goto L_412D; case 0x4153u: goto L_4153; case 0x4170u: goto L_4170; case 0x41B9u: goto L_41B9; case 0x421Cu: goto L_421C; case 0x4225u: goto L_4225; case 0x422Au: goto L_422A; case 0x422Du: goto L_422D; case 0x4230u: goto L_4230; case 0x427Eu: goto L_427E; case 0x4287u: goto L_4287; case 0x428Cu: goto L_428C; case 0x428Fu: goto L_428F; case 0x4292u: goto L_4292; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_41A0;
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 133u);
L_41A0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0085u;
    PCODE_PUSH_BP_ADDR(-212);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5EFAu, 4);
    PCODE_PUSH_BP_ADDR(-208);
    PCODE_CALL_SUB_POP(0x544Fu, 0x05F6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(8);
L_41A9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP_ADDR(-114);
    PCODE_CALL_SUB0(0x3B1Au, 0x63E4u);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP_ADDR(-114);
    PCODE_CALL_SUB_POP(0x28FDu, 0x36D0u, 1);
    { uint16_t _o = (uint16_t)(vm->bp + 0x000Eu); stk[sp++] = _o; stk[sp++] = vm->ds; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x41B9u; } goto L_4197; }
L_41B9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_41BC;
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 133u);
L_41BC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x010Au;
    PCODE_PUSH_BP_ADDR(-212);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5EFAu, 4);
    PCODE_PUSH_BP_ADDR(-114);
    PCODE_CALL_SUB_POP(0x544Fu, 0x05F6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0006u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x3726u, 2);
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP_ADDR(-76);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x56EEu, 8);
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP_ADDR(-170);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x56EEu, 8);
    PCODE_PUSH_BP_ADDR(-76);
    PCODE_CALL_SUB0(0x3B1Au, 0x04BCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-170);
    PCODE_CALL_SUB0(0x3B1Au, 0x04BCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-40);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (14));
    PCODE_PUSH_BP_ADDR(-36);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (12));
    PCODE_PUSH_BP_ADDR(57898);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x804Bu);
    PCODE_POP_BP16(-34);
    PCODE_POP_BP16(-42);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-28)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x793Du);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x3A62u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_41F0;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x3A62u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x3A62u, (uint8_t)(_w & 0xFFu)); }
L_41F0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x3A62u);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_41FC;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x3A62u);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x3A62u, (uint8_t)(_w & 0xFFu)); }
L_41FC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x544Fu, 0x091Cu, 6);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5EFAu, 4);
    PCODE_PEEK_BP16(-22);
    stk[sp++] = 0x044Eu;
    PCODE_PUSH_BP16(6);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_4209; }
    goto L_4235;
L_4209: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x3C40u;
    stk[sp++] = 0x0002u;
    PCODE_CALL_SUB_POP(0x544Fu, 0x05F6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_b + _i * 2u); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_POP_BP16(-24);
L_4211: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x94B4u;
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0005u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x40D6u: goto L_40D6; case 0x412Du: goto L_412D; case 0x4153u: goto L_4153; case 0x4170u: goto L_4170; case 0x41B9u: goto L_41B9; case 0x421Cu: goto L_421C; case 0x4225u: goto L_4225; case 0x422Au: goto L_422A; case 0x422Du: goto L_422D; case 0x4230u: goto L_4230; case 0x427Eu: goto L_427E; case 0x4287u: goto L_4287; case 0x428Cu: goto L_428C; case 0x428Fu: goto L_428F; case 0x4292u: goto L_4292; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x421Cu; } goto L_4211; }
L_421C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x3B1Au, 0x04BCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x40D6u: goto L_40D6; case 0x412Du: goto L_412D; case 0x4153u: goto L_4153; case 0x4170u: goto L_4170; case 0x41B9u: goto L_41B9; case 0x421Cu: goto L_421C; case 0x4225u: goto L_4225; case 0x422Au: goto L_422A; case 0x422Du: goto L_422D; case 0x4230u: goto L_4230; case 0x427Eu: goto L_427E; case 0x4287u: goto L_4287; case 0x428Cu: goto L_428C; case 0x428Fu: goto L_428F; case 0x4292u: goto L_4292; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4225u; } goto L_4211; }
L_4225: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x422Au; } goto L_4211; }
L_422A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x422Du; } goto L_421C; }
L_422D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4230u; } goto L_4211; }
L_4230: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (4));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x18A6u, 0x0D02u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_4235: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    goto L_41A9;
    PCODE_CALL_SUB0(0x18A6u, 0xAD15u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5EFAu, 4);
    PCODE_PUSH_BP16(-36);
    PCODE_PEEK_BP16(-230);
    PCODE_PUSH_BP_ADDR(-24);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x5013u);
    PCODE_POP_BP16(-28);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-28)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x9380u, _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x793Du);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x044Eu);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_4252;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x044Eu);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x044Eu, (uint8_t)(_w & 0xFFu)); }
L_4252: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x044Eu);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_425E;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x044Eu);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x044Eu, (uint8_t)(_w & 0xFFu)); }
L_425E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x544Fu, 0x091Cu, 6);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5EFAu, 4);
    PCODE_PEEK_BP16(-22);
    stk[sp++] = 0x3C40u;
    PCODE_PUSH_BP16(6);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_426B; }
    goto L_4297;
L_426B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x93A8u;
    stk[sp++] = 0x0002u;
    PCODE_CALL_SUB_POP(0x544Fu, 0x05F6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_b + _i * 2u); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_POP_BP16(-24);
L_4273: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x6F1Eu;
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0005u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x40D6u: goto L_40D6; case 0x412Du: goto L_412D; case 0x4153u: goto L_4153; case 0x4170u: goto L_4170; case 0x41B9u: goto L_41B9; case 0x421Cu: goto L_421C; case 0x4225u: goto L_4225; case 0x422Au: goto L_422A; case 0x422Du: goto L_422D; case 0x4230u: goto L_4230; case 0x427Eu: goto L_427E; case 0x4287u: goto L_4287; case 0x428Cu: goto L_428C; case 0x428Fu: goto L_428F; case 0x4292u: goto L_4292; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x427Eu; } goto L_4273; }
L_427E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x3B1Au, 0x04BCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x40D6u: goto L_40D6; case 0x412Du: goto L_412D; case 0x4153u: goto L_4153; case 0x4170u: goto L_4170; case 0x41B9u: goto L_41B9; case 0x421Cu: goto L_421C; case 0x4225u: goto L_4225; case 0x422Au: goto L_422A; case 0x422Du: goto L_422D; case 0x4230u: goto L_4230; case 0x427Eu: goto L_427E; case 0x4287u: goto L_4287; case 0x428Cu: goto L_428C; case 0x428Fu: goto L_428F; case 0x4292u: goto L_4292; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4287u; } goto L_4273; }
L_4287: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x428Cu; } goto L_4273; }
L_428C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x428Fu; } goto L_427E; }
L_428F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4292u; } goto L_4273; }
L_4292: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (4));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x56EEu, 8);
L_4297: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_POP_BP16(-44);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 2u), _v); }
    PCODE_CALL_SUB0(0x18A6u, 0x4ED6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-40);
    PCODE_PUSH_BP_ADDR(38952);
    PCODE_CALL_SUB0(0x3B1Au, 0x04BCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_18a6_4174(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 148u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0xFFFFu;
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP_ADDR(-208);
    PCODE_CALL_SUB0(0x3B1Au, 0x6FCEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0xFFFFu;
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP_ADDR(-114);
    PCODE_CALL_SUB0(0x3B1Au, 0x6FCEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP_ADDR(-208);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x6F86u, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(10);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    PCODE_PUSH_BP_ADDR(-208);
    PCODE_CALL_SUB0(0x3B1Au, 0x6FEEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _o = (uint16_t)(vm->bp + 0x000Cu); stk[sp++] = _o; stk[sp++] = vm->ds; }
L_4197: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x00D5u;
    PCODE_PUSH_BP16(10);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x41B9u: goto L_41B9; case 0x421Cu: goto L_421C; case 0x4225u: goto L_4225; case 0x422Au: goto L_422A; case 0x422Du: goto L_422D; case 0x4230u: goto L_4230; case 0x427Eu: goto L_427E; case 0x4287u: goto L_4287; case 0x428Cu: goto L_428C; case 0x428Fu: goto L_428F; case 0x4292u: goto L_4292; case 0x42ECu: goto L_42EC; case 0x42F5u: goto L_42F5; case 0x42FAu: goto L_42FA; case 0x42FDu: goto L_42FD; case 0x4300u: goto L_4300; case 0x435Au: goto L_435A; case 0x4363u: goto L_4363; case 0x4368u: goto L_4368; case 0x436Bu: goto L_436B; case 0x436Eu: goto L_436E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_41A0;
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 133u);
L_41A0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0085u;
    PCODE_PUSH_BP_ADDR(-212);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-208);
    PCODE_CALL_SUB0(0x3B1Au, 0x6CD4u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(8);
L_41A9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP_ADDR(-114);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x6F86u, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP_ADDR(-114);
    PCODE_CALL_SUB0(0x3B1Au, 0x6FEEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _o = (uint16_t)(vm->bp + 0x000Eu); stk[sp++] = _o; stk[sp++] = vm->ds; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x41B9u; } goto L_4197; }
L_41B9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_41BC;
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 133u);
L_41BC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x010Au;
    PCODE_PUSH_BP_ADDR(-212);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-114);
    PCODE_CALL_SUB0(0x3B1Au, 0x6CD4u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0006u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x37C4u, 1);
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP_ADDR(-76);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1CCEu, 2);
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP_ADDR(-170);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1CCEu, 2);
    PCODE_PUSH_BP_ADDR(-76);
    PCODE_CALL_SUB0(0x3B1Au, 0x6F20u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-170);
    PCODE_CALL_SUB0(0x3B1Au, 0x6F20u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-40);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (14));
    PCODE_PUSH_BP_ADDR(-36);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (12));
    PCODE_PUSH_BP_ADDR(57898);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x8012u);
    PCODE_POP_BP16(-34);
    PCODE_POP_BP16(-42);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-28)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x998Cu);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0D7Cu);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_41F0;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0D7Cu);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x0D7Cu, (uint8_t)(_w & 0xFFu)); }
L_41F0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0D7Cu);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_41FC;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0D7Cu);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x0D7Cu, (uint8_t)(_w & 0xFFu)); }
L_41FC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-22);
    stk[sp++] = 0x1818u;
    PCODE_PUSH_BP16(6);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_4209; }
    goto L_4235;
L_4209: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0DC6u;
    stk[sp++] = 0x0002u;
    PCODE_CALL_SUB0(0x3B1Au, 0x6CD4u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_b + _i * 2u); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_POP_BP16(-24);
L_4211: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x6F62u;
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0005u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x41B9u: goto L_41B9; case 0x421Cu: goto L_421C; case 0x4225u: goto L_4225; case 0x422Au: goto L_422A; case 0x422Du: goto L_422D; case 0x4230u: goto L_4230; case 0x427Eu: goto L_427E; case 0x4287u: goto L_4287; case 0x428Cu: goto L_428C; case 0x428Fu: goto L_428F; case 0x4292u: goto L_4292; case 0x42ECu: goto L_42EC; case 0x42F5u: goto L_42F5; case 0x42FAu: goto L_42FA; case 0x42FDu: goto L_42FD; case 0x4300u: goto L_4300; case 0x435Au: goto L_435A; case 0x4363u: goto L_4363; case 0x4368u: goto L_4368; case 0x436Bu: goto L_436B; case 0x436Eu: goto L_436E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x421Cu; } goto L_4211; }
L_421C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x3B1Au, 0x6F20u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x41B9u: goto L_41B9; case 0x421Cu: goto L_421C; case 0x4225u: goto L_4225; case 0x422Au: goto L_422A; case 0x422Du: goto L_422D; case 0x4230u: goto L_4230; case 0x427Eu: goto L_427E; case 0x4287u: goto L_4287; case 0x428Cu: goto L_428C; case 0x428Fu: goto L_428F; case 0x4292u: goto L_4292; case 0x42ECu: goto L_42EC; case 0x42F5u: goto L_42F5; case 0x42FAu: goto L_42FA; case 0x42FDu: goto L_42FD; case 0x4300u: goto L_4300; case 0x435Au: goto L_435A; case 0x4363u: goto L_4363; case 0x4368u: goto L_4368; case 0x436Bu: goto L_436B; case 0x436Eu: goto L_436E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4225u; } goto L_4211; }
L_4225: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x422Au; } goto L_4211; }
L_422A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x422Du; } goto L_421C; }
L_422D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4230u; } goto L_4211; }
L_4230: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (4));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x18A6u, 0x0698u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_4235: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    goto L_41A9;
    PCODE_CALL_SUB0(0x18A6u, 0x110Bu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-36);
    PCODE_PEEK_BP16(-230);
    PCODE_PUSH_BP_ADDR(-24);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1728u);
    PCODE_POP_BP16(-28);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-28)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0xDD8Bu, _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x998Cu);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1818u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_4252;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1818u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x1818u, (uint8_t)(_w & 0xFFu)); }
L_4252: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1818u);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_425E;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1818u);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x1818u, (uint8_t)(_w & 0xFFu)); }
L_425E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-22);
    stk[sp++] = 0x0DC6u;
    PCODE_PUSH_BP16(6);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_426B; }
    goto L_4297;
L_426B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x1A2Fu;
    stk[sp++] = 0x0002u;
    PCODE_CALL_SUB0(0x3B1Au, 0x6CD4u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_b + _i * 2u); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_POP_BP16(-24);
L_4273: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x6F62u;
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0005u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x41B9u: goto L_41B9; case 0x421Cu: goto L_421C; case 0x4225u: goto L_4225; case 0x422Au: goto L_422A; case 0x422Du: goto L_422D; case 0x4230u: goto L_4230; case 0x427Eu: goto L_427E; case 0x4287u: goto L_4287; case 0x428Cu: goto L_428C; case 0x428Fu: goto L_428F; case 0x4292u: goto L_4292; case 0x42ECu: goto L_42EC; case 0x42F5u: goto L_42F5; case 0x42FAu: goto L_42FA; case 0x42FDu: goto L_42FD; case 0x4300u: goto L_4300; case 0x435Au: goto L_435A; case 0x4363u: goto L_4363; case 0x4368u: goto L_4368; case 0x436Bu: goto L_436B; case 0x436Eu: goto L_436E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x427Eu; } goto L_4273; }
L_427E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x3B1Au, 0x6F20u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x41B9u: goto L_41B9; case 0x421Cu: goto L_421C; case 0x4225u: goto L_4225; case 0x422Au: goto L_422A; case 0x422Du: goto L_422D; case 0x4230u: goto L_4230; case 0x427Eu: goto L_427E; case 0x4287u: goto L_4287; case 0x428Cu: goto L_428C; case 0x428Fu: goto L_428F; case 0x4292u: goto L_4292; case 0x42ECu: goto L_42EC; case 0x42F5u: goto L_42F5; case 0x42FAu: goto L_42FA; case 0x42FDu: goto L_42FD; case 0x4300u: goto L_4300; case 0x435Au: goto L_435A; case 0x4363u: goto L_4363; case 0x4368u: goto L_4368; case 0x436Bu: goto L_436B; case 0x436Eu: goto L_436E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4287u; } goto L_4273; }
L_4287: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x428Cu; } goto L_4273; }
L_428C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x428Fu; } goto L_427E; }
L_428F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4292u; } goto L_4273; }
L_4292: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (4));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1CCEu, 2);
L_4297: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_POP_BP16(-44);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 2u), _v); }
    PCODE_CALL_SUB0(0x18A6u, 0x3836u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-40);
    PCODE_PUSH_BP_ADDR(38952);
    PCODE_CALL_SUB0(0x3B1Au, 0x6F20u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x10B4u);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-38)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-492);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xAB99u);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x91ACu);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_42B4;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x91ACu);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x91ACu, (uint8_t)(_w & 0xFFu)); }
L_42B4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x91ACu);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_42C0;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x91ACu);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x91ACu, (uint8_t)(_w & 0xFFu)); }
L_42C0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0002u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_42C5; }
    goto L_4305;
L_42C5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-22);
    stk[sp++] = 0x91A9u;
    PCODE_PUSH_BP16(6);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_42D2; }
    goto L_4305;
L_42D2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x3EBCu;
    stk[sp++] = 0x0002u;
    PCODE_CALL_SUB0(0x3B1Au, 0x6CD4u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_b + _i * 2u); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0003u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_42E1; }
    stk[sp++] = 0x0002u;
    PCODE_POP_BP16(3);
L_42E1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x5400u;
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0005u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x41B9u: goto L_41B9; case 0x421Cu: goto L_421C; case 0x4225u: goto L_4225; case 0x422Au: goto L_422A; case 0x422Du: goto L_422D; case 0x4230u: goto L_4230; case 0x427Eu: goto L_427E; case 0x4287u: goto L_4287; case 0x428Cu: goto L_428C; case 0x428Fu: goto L_428F; case 0x4292u: goto L_4292; case 0x42ECu: goto L_42EC; case 0x42F5u: goto L_42F5; case 0x42FAu: goto L_42FA; case 0x42FDu: goto L_42FD; case 0x4300u: goto L_4300; case 0x435Au: goto L_435A; case 0x4363u: goto L_4363; case 0x4368u: goto L_4368; case 0x436Bu: goto L_436B; case 0x436Eu: goto L_436E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x42ECu; } goto L_42E1; }
L_42EC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x3B1Au, 0x6F20u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x41B9u: goto L_41B9; case 0x421Cu: goto L_421C; case 0x4225u: goto L_4225; case 0x422Au: goto L_422A; case 0x422Du: goto L_422D; case 0x4230u: goto L_4230; case 0x427Eu: goto L_427E; case 0x4287u: goto L_4287; case 0x428Cu: goto L_428C; case 0x428Fu: goto L_428F; case 0x4292u: goto L_4292; case 0x42ECu: goto L_42EC; case 0x42F5u: goto L_42F5; case 0x42FAu: goto L_42FA; case 0x42FDu: goto L_42FD; case 0x4300u: goto L_4300; case 0x435Au: goto L_435A; case 0x4363u: goto L_4363; case 0x4368u: goto L_4368; case 0x436Bu: goto L_436B; case 0x436Eu: goto L_436E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x42F5u; } goto L_42E1; }
L_42F5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x42FAu; } goto L_42E1; }
L_42FA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x42FDu; } goto L_42EC; }
L_42FD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4300u; } goto L_42E1; }
L_4300: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (4));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1CCEu, 2);
L_4305: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = 0xDD8Bu;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    PCODE_CALL_SUB0(0x18A6u, 0x3836u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (24))); }
    stk[sp++] = 0x4748u;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x8205u);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-482)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xAB99u);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xA39Au);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_4322;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xA39Au);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0xA39Au, (uint8_t)(_w & 0xFFu)); }
L_4322: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xA39Au);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_432E;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xA39Au);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0xA39Au, (uint8_t)(_w & 0xFFu)); }
L_432E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0002u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_4333; }
    goto L_4373;
L_4333: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-22);
    stk[sp++] = 0xCD09u;
    PCODE_PUSH_BP16(6);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_4340; }
    goto L_4373;
L_4340: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xB838u;
    stk[sp++] = 0x0002u;
    PCODE_CALL_SUB0(0x3B1Au, 0x6CD4u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_b + _i * 2u); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0003u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_434F; }
    stk[sp++] = 0x0002u;
    PCODE_POP_BP16(3);
L_434F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x602Bu;
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0005u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x41B9u: goto L_41B9; case 0x421Cu: goto L_421C; case 0x4225u: goto L_4225; case 0x422Au: goto L_422A; case 0x422Du: goto L_422D; case 0x4230u: goto L_4230; case 0x427Eu: goto L_427E; case 0x4287u: goto L_4287; case 0x428Cu: goto L_428C; case 0x428Fu: goto L_428F; case 0x4292u: goto L_4292; case 0x42ECu: goto L_42EC; case 0x42F5u: goto L_42F5; case 0x42FAu: goto L_42FA; case 0x42FDu: goto L_42FD; case 0x4300u: goto L_4300; case 0x435Au: goto L_435A; case 0x4363u: goto L_4363; case 0x4368u: goto L_4368; case 0x436Bu: goto L_436B; case 0x436Eu: goto L_436E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x435Au; } goto L_434F; }
L_435A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x3B1Au, 0x6F20u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x41B9u: goto L_41B9; case 0x421Cu: goto L_421C; case 0x4225u: goto L_4225; case 0x422Au: goto L_422A; case 0x422Du: goto L_422D; case 0x4230u: goto L_4230; case 0x427Eu: goto L_427E; case 0x4287u: goto L_4287; case 0x428Cu: goto L_428C; case 0x428Fu: goto L_428F; case 0x4292u: goto L_4292; case 0x42ECu: goto L_42EC; case 0x42F5u: goto L_42F5; case 0x42FAu: goto L_42FA; case 0x42FDu: goto L_42FD; case 0x4300u: goto L_4300; case 0x435Au: goto L_435A; case 0x4363u: goto L_4363; case 0x4368u: goto L_4368; case 0x436Bu: goto L_436B; case 0x436Eu: goto L_436E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4363u; } goto L_434F; }
L_4363: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4368u; } goto L_434F; }
L_4368: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x436Bu; } goto L_435A; }
L_436B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x436Eu; } goto L_434F; }
L_436E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (4));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1CCEu, 2);
L_4373: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (4));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    PCODE_CALL_SUB0(0x18A6u, 0x3836u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (24))); }
    stk[sp++] = 0x4748u;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_2078_58d2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x370Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0032u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_58E1; }
    goto L_58EA;
L_58E1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0009u;
    PCODE_PUSH_BP_ADDR(-40);
    PCODE_CALL_SUB0(0x18A6u, 0x03C8u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-40);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1A54u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-46);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_58ED;
L_58EA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    goto L_590F;
L_58ED: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x34ECu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-44);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_58F2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-46);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_590E; }
    PCODE_PUSH_BP_ADDR(-40);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PEEK_BP16(-42);
    PCODE_CALL_SUB_POP(0x43B3u, 0x34ECu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-44);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_590B; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(-42);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3ED6u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_5906;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_5906: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-48);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_590B;
    stk[sp++] = 0x0001u;
    goto L_590F;
L_590B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_58F2;
L_590E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_590F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0004u;
    stk[sp++] = 0x59FDu;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0800u);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x6E00u);
    PCODE_POP_BP16(-38);
    PCODE_POP_BP16(-378);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 6u)); }
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x370Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x18A6u, 0x03C8u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_5923;
    stk[sp++] = 0x0001u;
    goto L_5942;
L_5923: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_5925: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0051u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_5941; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1A54u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_593E;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3ED6u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_5935; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_5935: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-24);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_593E;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x34ECu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_593E;
    stk[sp++] = 0x0000u;
    goto L_5942;
L_593E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_5925;
L_5941: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
L_5942: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (31250));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; uint16_t _c = vm38cd_rd16(vm, vm->ds, _a); vm38cd_wr16(vm, vm->ds, _a, (uint16_t)((_c & ~0xFFFFu) | ((_v << 1u) & 0xFFFFu))); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9216u);
    PCODE_POP_BP16(-46);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 8u)); }
    goto L_5953;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 6u)); }
    stk[sp++] = 0x0009u;
    PCODE_PUSH_BP_ADDR(-44);
L_5953: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x3ABAu, 2);
    PCODE_PUSH_BP_ADDR(-44);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x18A6u, 0x03C8u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x370Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-24);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (10))); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = 0x000Au;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_5965; }
    stk[sp++] = 0x0000u;
    goto L_59B2;
L_5965: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (6))); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x34ECu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(-26);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5995;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-44);
    PCODE_CALL_SUB_POP(0x43B3u, 0x34ECu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
L_5970: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_5973; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_5973: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-46);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x599Du: goto L_599D; case 0x59A5u: goto L_59A5; case 0x59ADu: goto L_59AD; case 0x59B0u: goto L_59B0; case 0x5A4Eu: goto L_5A4E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5995;
    stk[sp++] = 0x0000u;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (6))); }
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x18A6u, 0x03C8u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_597D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_597F;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_597F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-46);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x599Du: goto L_599D; case 0x59A5u: goto L_59A5; case 0x59ADu: goto L_59AD; case 0x59B0u: goto L_59B0; case 0x5A4Eu: goto L_5A4E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5995;
L_5984: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (8))); }
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (10));
    PCODE_PEEK_BP16(-46);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    PCODE_PUSH_BP16(-46);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    stk[sp++] = 0x0001u;
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x599Du: goto L_599D; case 0x59A5u: goto L_59A5; case 0x59ADu: goto L_59AD; case 0x59B0u: goto L_59B0; case 0x5A4Eu: goto L_5A4E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    goto L_59B2;
L_5995: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_59B1;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0xFFFFu;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x599Du; } goto L_5970; }
L_599D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_59B1;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1A54u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x59A5u; } goto L_5970; }
L_59A5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_59B1;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3ED6u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x59ADu; } goto L_597D; }
L_59AD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_59B1;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x59B0u; } goto L_5984; }
L_59B0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_59B2;
L_59B1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_59B2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_CALL_SUB0(0x2078u, 0x6D15u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(-28);
    PCODE_PUSH_BP16(-30);
    PCODE_PUSH_BP16(-32);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x6205u);
    PCODE_POP_BP16(-48);
    PCODE_POP_BP16(-44);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_5A19;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3ED6u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x34ECu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_59C6;
    stk[sp++] = 0x0000u;
    goto L_59C7;
L_59C6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
L_59C7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x2078u, 0x5FF1u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-40);
    PCODE_PUSH_BP_ADDR(-12288);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, (uint16_t)(vm->tmp & 0xFFFFu), (uint8_t)(_w & 0xFFu)); }
    PCODE_POP_BP16(-48);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 6u)); }
    stk[sp++] = vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-167)));
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP_ADDR(-32);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1336u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3ED6u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x18A6u, 0x03C8u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_59E2;
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-34);
    PCODE_PUSH_BP_ADDR(-32);
    PCODE_CALL_SUB_POP(0x43B3u, 0x34ECu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-34);
    goto L_59F0;
L_59E2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3ED6u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0002u;
    PCODE_PUSH_BP_ADDR(-32);
    PCODE_CALL_SUB_POP(0x43B3u, 0x370Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0x0002u;
    PCODE_CALL_SUB0(0x18A6u, 0x03C8u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-32);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1A54u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-34);
    PCODE_PUSH_BP_ADDR(-32);
    PCODE_CALL_SUB_POP(0x43B3u, 0x34ECu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-34);
L_59F0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP_ADDR(-38);
    PCODE_PUSH_BP_ADDR(14394);
    PCODE_PUSH_BP_ADDR(-36);
    PCODE_PUSH_BP_ADDR(-40);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x8264u);
    PCODE_PUSH_BP_ADDR(-30);
    PCODE_POP_BP16(23052);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3ED6u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_5A03;
    stk[sp++] = 0x0000u;
    goto L_5A09;
L_5A03: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xDD60u;
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x2078u, 0x6D15u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_5A09: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_POP_BP16(2629);
    PCODE_PUSH_BP16(-26);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xDA00u);
    PCODE_POP_BP16(-40);
    PCODE_CALL_SUB0(0x2078u, 0x5FF1u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, _o); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 8u)); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x927Cu);
    stk[sp++] = 0x0001u;
L_5A19: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_5A22;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x927Cu);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x927Cu, (uint8_t)(_w & 0xFFu)); }
L_5A22: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_PEEK_BP16(-24);
    PCODE_POP_BP16(-22);
L_5A26: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0004u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_5A43; }
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x475Eu;
    stk[sp++] = 0x9342u;
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _fs = (sp > 0) ? stk[--sp] : 0u, _fo = (sp > 0) ? stk[--sp] : 0u; uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; if (_fs != 0u || _fo != 0u) { st = call_sub(vm, _fs, _fo, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } stk[sp++] = (uint16_t)(cr & 0xFFFFu); } else { stk[sp++] = 0u; } }
    PCODE_PEEK_BP16(-26);
    PCODE_PUSH_BP16(-24);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <= (uint32_t)cmp_b) : (cmp_a <= cmp_b)); if (_tk) goto L_5A40; }
    PCODE_PUSH_BP16(-26);
    PCODE_POP_BP16(-24);
L_5A40: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_5A26;
L_5A43: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x67BAu);
    PCODE_CALL_SUB0(0x3B1Au, 0x04BCu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x45DCu);
    PCODE_POP_BP16(-48);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x5A4Eu; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_5A4E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x18A6u, 0x03C8u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5A54;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1A54u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_5A59;
L_5A54: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3ED6u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5A59;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x34ECu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_5A59: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, _o); }
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-374);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x75F4u);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_2078_5916(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 134u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x34ECu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_5923;
    stk[sp++] = 0x0001u;
    goto L_5942;
L_5923: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_5925: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0051u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_5941; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3D48u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_593E;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3572u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_5935; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_5935: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-24);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_593E;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3ED6u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_593E;
    stk[sp++] = 0x0000u;
    goto L_5942;
L_593E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_5925;
L_5941: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
L_5942: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (31250));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; uint16_t _c = vm38cd_rd16(vm, vm->ds, _a); vm38cd_wr16(vm, vm->ds, _a, (uint16_t)((_c & ~0xFFFFu) | ((_v << 1u) & 0xFFFFu))); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x7849u);
    PCODE_POP_BP16(-46);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 8u)); }
    goto L_5953;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 6u)); }
    stk[sp++] = 0x0009u;
    PCODE_PUSH_BP_ADDR(-44);
L_5953: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x3A8Au, 2);
    PCODE_PUSH_BP_ADDR(-44);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x001Au, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x34ECu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-24);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (10))); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = 0x000Au;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_5965; }
    stk[sp++] = 0x0000u;
    goto L_59B2;
L_5965: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (6))); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x3ED6u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(-26);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5995;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-44);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3ED6u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
L_5970: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_5973; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_5973: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-46);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x599Du: goto L_599D; case 0x59A5u: goto L_59A5; case 0x59ADu: goto L_59AD; case 0x59B0u: goto L_59B0; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5995;
    stk[sp++] = 0x0000u;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (6))); }
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_597D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_597F;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_597F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-46);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x599Du: goto L_599D; case 0x59A5u: goto L_59A5; case 0x59ADu: goto L_59AD; case 0x59B0u: goto L_59B0; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_5995;
L_5984: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (8))); }
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (10));
    PCODE_PEEK_BP16(-46);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    PCODE_PUSH_BP16(-46);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    stk[sp++] = 0x0001u;
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x599Du: goto L_599D; case 0x59A5u: goto L_59A5; case 0x59ADu: goto L_59AD; case 0x59B0u: goto L_59B0; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    goto L_59B2;
L_5995: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_59B1;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0xFFFFu;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x599Du; } goto L_5970; }
L_599D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_59B1;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3D48u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x59A5u; } goto L_5970; }
L_59A5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_59B1;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3572u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x59ADu; } goto L_597D; }
L_59AD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_59B1;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x59B0u; } goto L_5984; }
L_59B0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_59B2;
L_59B1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_59B2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_CALL_SUB0(0x2078u, 0x3808u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(-28);
    PCODE_PUSH_BP16(-30);
    PCODE_PUSH_BP16(-32);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0ADDu);
    PCODE_POP_BP16(-48);
    PCODE_POP_BP16(-44);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3572u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3ED6u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_59C6;
    stk[sp++] = 0x0000u;
    goto L_59C7;
L_59C6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
L_59C7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x2078u, 0x0004u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-40);
    PCODE_PUSH_BP_ADDR(-12288);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, (uint16_t)(vm->tmp & 0xFFFFu), (uint8_t)(_w & 0xFFu)); }
    PCODE_POP_BP16(-48);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 6u)); }
    stk[sp++] = vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-167)));
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP_ADDR(-32);
    PCODE_CALL_SUB_POP(0x544Fu, 0x05F6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3572u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x001Au, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_59E2;
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-34);
    PCODE_PUSH_BP_ADDR(-32);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3ED6u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-34);
    goto L_59F0;
L_59E2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3572u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0002u;
    PCODE_PUSH_BP_ADDR(-32);
    PCODE_CALL_SUB_POP(0x43B3u, 0x34ECu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0x0002u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-32);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3D48u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-34);
    PCODE_PUSH_BP_ADDR(-32);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3ED6u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-34);
L_59F0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP_ADDR(-38);
    PCODE_PUSH_BP_ADDR(14394);
    PCODE_PUSH_BP_ADDR(-36);
    PCODE_PUSH_BP_ADDR(-40);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1317u);
    PCODE_PUSH_BP_ADDR(-30);
    PCODE_POP_BP16(23052);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3572u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_5A03;
    stk[sp++] = 0x0000u;
    goto L_5A09;
L_5A03: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xDD67u;
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x2078u, 0x3808u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_5A09: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_POP_BP16(2629);
    PCODE_PUSH_BP16(-26);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_2078_6168(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 152u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9257u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_617A;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9257u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x9257u, (uint8_t)(_w & 0xFFu)); }
L_617A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0A6Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0A6Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    stk[sp++] = 0x45B4u;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1A5Cu);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)((int16_t)_a / (int16_t)_b); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    stk[sp++] = 0x0004u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_PEEK_BP16(-22);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3A8Au, 2);
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x080Du;
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D6Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0019u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_61C7;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0A6Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0064u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_61AE; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_61AE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-24);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_61C7;
    stk[sp++] = 0x0002u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    PCODE_PEEK_BP16(-22);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0AF6u, 2);
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x71C2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x080Eu;
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D6Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_61C7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x0D12u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0u; stk[sp++] = 0u;
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 37u);
    PCODE_POP_BP16(-34);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0A6Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, _sg, (uint16_t)((int32_t)_bo + (0)), ((uint32_t)_h << 16) | _lo); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xE400u);
    PCODE_PUSH_BP_ADDR(-22);
    PCODE_POP_BP16(-24);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) {  default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = 0x0002u;
    stk[sp++] = 0x0015u;
    stk[sp++] = 0x8788u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x0AF6u, 2);
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x8788u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x71C2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D6Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(8);
    { uint32_t _l = vm38cd_rd32(vm, vm->ds, 0x878Au); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _fs = (sp > 0) ? stk[--sp] : 0u, _fo = (sp > 0) ? stk[--sp] : 0u; uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; if (_fs != 0u || _fo != 0u) { st = call_sub(vm, _fs, _fo, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } stk[sp++] = (uint16_t)(cr & 0xFFFFu); } else { stk[sp++] = 0u; } }
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0A6Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0xFFFFu;
    stk[sp++] = 0x000Au;
    PCODE_PUSH_BP16(-36);
    stk[sp++] = 0x0008u;
    { uint16_t _a = (uint16_t)((int)vm->bp + (-36)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-34)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_01de(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(10);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x94B4u, _w); }
    PCODE_PUSH_BP16(10);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a % _b); }
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x35E4u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
L_01F1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_020A; }
    stk[sp++] = 0x0005u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0F0Cu, 2);
    stk[sp++] = 0x0015u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 70u);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x072Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5A38u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x078Au, 2);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x750Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    goto L_01F1;
L_020A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x006Fu;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 20u);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3A4Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5A38u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3A64u, 2);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x35E4u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-24);
L_021C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_024C; }
L_0220: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0064u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0D12u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x0235u: goto L_0235; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0005u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0233;
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_SUB0(0x28FDu, 0x01D0u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_0246;
L_0233: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x0235u; } goto L_0220; }
L_0235: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 30u);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0242;
    stk[sp++] = 0x0003u;
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_SUB0(0x28FDu, 0x01D0u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_0246;
L_0242: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0002u;
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_SUB0(0x28FDu, 0x01D0u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_0246: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x750Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_021C;
L_024C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-48);
    { uint16_t _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-474)), ((uint32_t)_h << 16) | _lo); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-414))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x28FDu, 0x4E26u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1A00u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    PCODE_POP_BP16(-34);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (10));
    PCODE_CALL_SUB0(0x28FDu, 0x781Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0265;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x28FDu, 0x01D0u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    goto L_0270;
L_0265: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_026F;
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB0(0x28FDu, 0x01D0u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    goto L_0270;
L_026F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_0270: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0xA052u, _w); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_1c88(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 152u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x3B5Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-28);
    stk[sp++] = 0x0008u;
    { uint16_t _c = (sp > 0) ? stk[--sp] : 0u, _d = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; uint32_t _sl = (((uint32_t)vm->ss) << 4) + _s, _dl = (((uint32_t)vm->ss) << 4) + _d; if (_sl + _c <= VM38CD_RAM_SIZE && _dl + _c <= VM38CD_RAM_SIZE && _c > 0u) memmove(vm->ram + _dl, vm->ram + _sl, _c); }
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (64))); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1C9B;
    goto L_1CF0;
L_1C9B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x16B0u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 164u)); }
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 168u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 166u)); }
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 170u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    PCODE_PUSH_BP_ADDR(-32);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 164u);
    PCODE_CALL_SUB0(0x3B1Au, 0x6B5Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-44);
L_1CBA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 164u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 166u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (4));
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x1CDFu: goto L_1CDF; case 0x1D0Fu: goto L_1D0F; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 168u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 16u);
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 170u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 8u);
    PCODE_PUSH_BP_ADDR(-36);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x001Au, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1566u, 1);
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x3B32u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0014u;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x3B1Cu, 2);
    stk[sp++] = 0x0000u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0x0004u;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x308Cu, 4);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x1CDFu; } goto L_1CBA; }
L_1CDF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-32);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 64u);
    stk[sp++] = 0x7FFFu;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x35C6u, 5);
    PCODE_PUSH_BP_ADDR(-28);
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x3B32u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_1CF0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 12u), _v); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 8u)); }
    PCODE_POP_BP16(-42);
    stk[sp++] = 0x005Du;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9482u);
    stk[sp++] = 0x0006u;
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-243)), 0u);
    PCODE_PUSH_BP_ADDR(-32);
    stk[sp++] = 0x9482u;
    stk[sp++] = 0x0015u;
    stk[sp++] = 0x8DD4u;
    stk[sp++] = 0x80E0u;
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x3B32u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = 0x80E0u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x1D0Fu; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_1D0F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_2716(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 188u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x3B5Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-28);
    stk[sp++] = 0x0008u;
    { uint16_t _c = (sp > 0) ? stk[--sp] : 0u, _d = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; uint32_t _sl = (((uint32_t)vm->ss) << 4) + _s, _dl = (((uint32_t)vm->ss) << 4) + _d; if (_sl + _c <= VM38CD_RAM_SIZE && _dl + _c <= VM38CD_RAM_SIZE && _c > 0u) memmove(vm->ram + _dl, vm->ram + _sl, _c); }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (54))); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (0))); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2729;
    goto L_2777;
L_2729: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x16B0u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 66u)); }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (56))); }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (60))); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (58))); }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (62))); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    PCODE_PUSH_BP_ADDR(-32);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 56u);
    PCODE_CALL_SUB0(0x3B1Au, 0x6B5Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-44);
L_2746: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (56))); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (58))); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (4));
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2767u: goto L_2767; case 0x277Eu: goto L_277E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (60))); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 16u);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (62))); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 8u);
    PCODE_PUSH_BP_ADDR(-36);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x001Au, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1566u, 1);
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x3B32u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0014u;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x3B1Cu, 2);
    stk[sp++] = 0x0000u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0x0004u;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x308Cu, 4);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x2767u; } goto L_2746; }
L_2767: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-32);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (54))); }
    stk[sp++] = 0x7FFFu;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x35C6u, 5);
    PCODE_PUSH_BP_ADDR(-28);
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x3B32u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x7D66u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_2777: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 12u), _v); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x277Eu; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_277E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); uint32_t _l = vm38cd_rd32(vm, _sg, (uint16_t)((int32_t)_bo + (-54))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0xE800u;
    PCODE_PUSH_BP_ADDR(-28);
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x80E0u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_278B; }
    PCODE_POP_BP16(-46);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1A5Au);
    stk[sp++] = 0x0001u;
L_278B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_27AA;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1A5Au);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x1A5Au, (uint8_t)(_w & 0xFFu)); }
    stk[sp++] = 0x0008u;
    stk[sp++] = 0x0040u;
    stk[sp++] = 0x1A5Cu;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x3B32u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0008u;
    stk[sp++] = 0x00B0u;
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x3B32u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0008u;
    stk[sp++] = 0x0120u;
    stk[sp++] = 0x93F6u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x3B32u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x92BCu;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x3B1Cu, 2);
L_27AA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-88);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x308Cu, 4);
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x1A5Cu;
    PCODE_PUSH_BP16(10);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP_ADDR(-88);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x35C6u, 5);
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP_ADDR(-88);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-88);
    PCODE_CALL_SUB0(0x28FDu, 0x2928u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_27C7;
    PCODE_CALL_SUB_POP(0x43B3u, 0x1C18u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-30);
    PCODE_PUSH_BP_ADDR(-34);
L_27C7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-22);
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_PUSH_BP_ADDR(-26);
    PCODE_PUSH_BP_ADDR(-28);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x4200u);
    stk[sp++] = 0x1F8Eu;
    PCODE_POP_BP16(-30);
    PCODE_PUSH_BP16(-22);
    PCODE_POP_BP16(-44);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x308Cu, 4);
    stk[sp++] = 0x1A30u;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (0)), _w); }
    stk[sp++] = 0x8006u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0160u;
    stk[sp++] = 0x0080u;
    stk[sp++] = 0x00E0u;
    stk[sp++] = 0x0080u;
    PCODE_PUSH_BP_ADDR(-30);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x35C6u, 5);
    if (sp > 0) sp--;
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_27EC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_2815; }
    stk[sp++] = 0x0016u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-24);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_27FA;
    stk[sp++] = 0x0000u;
    goto L_280A;
L_27FA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3328));
    stk[sp++] = 0x0038u;
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0018u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 40u);
    stk[sp++] = 0x0002u;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_280A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    PCODE_PUSH_BP16(6);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 56u);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x3B32u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_27EC;
L_2815: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB_POP(0x28FDu, 0x531Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 168u)); }
    PCODE_POP_BP16(-44);
    stk[sp++] = 0x8B50u;
    stk[sp++] = 0x084Fu;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_3c0a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 148u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_CALL_SUB0(0x28FDu, 0x3950u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_3C35;
    PCODE_CALL_SUB0(0x28FDu, 0x3966u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3A80u, 1);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x3C47u: goto L_3C47; case 0x3CBAu: goto L_3CBA; case 0x3CBFu: goto L_3CBF; case 0x3CE6u: goto L_3CE6; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x4EC0u);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    PCODE_CALL_SUB_POP(0x28FDu, 0x3922u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x4EBEu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3922u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x28FDu, 0x3966u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3A80u, 1);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x3C47u: goto L_3C47; case 0x3CBAu: goto L_3CBA; case 0x3CBFu: goto L_3CBF; case 0x3CE6u: goto L_3CE6; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    PCODE_CALL_SUB0(0x28FDu, 0x3B96u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3C26;
    PCODE_CALL_SUB0(0x28FDu, 0x3BF6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_3C26: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x3C47u: goto L_3C47; case 0x3CBAu: goto L_3CBA; case 0x3CBFu: goto L_3CBF; case 0x3CE6u: goto L_3CE6; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = 0x0000u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x3ACAu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-24);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_3C2C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-24);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_3C34; }
    PCODE_CALL_SUB0(0x28FDu, 0x3BF6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_3C2C;
L_3C34: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x3C47u: goto L_3C47; case 0x3CBAu: goto L_3CBA; case 0x3CBFu: goto L_3CBF; case 0x3CE6u: goto L_3CE6; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_3C35: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x3C47u;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x4901u);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_b + _i * 2u); }
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-8);
    PCODE_CALL_SUB0(0x28FDu, 0x140Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0xDEEBu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 166u), _v); }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x3C47u: goto L_3C47; case 0x3CBAu: goto L_3CBA; case 0x3CBFu: goto L_3CBF; case 0x3CE6u: goto L_3CE6; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    goto L_3C34;
L_3C47: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x28FDu, 0x4E0Du);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _ov = vm38cd_rd16(vm, vm->ds, 0x1000u); vm->tmp = _ov; vm38cd_wr16(vm, vm->ds, 0x1000u, (uint16_t)((int)_ov + (26))); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (19865));
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xBA00u);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP_ADDR(-40);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_CALL_SUB0(0x28FDu, 0x3BF6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-22);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_3C5E; }
    stk[sp++] = 0x0001u;
    goto L_3C74;
L_3C5E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3C6D;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-22);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x4834u);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_3C68; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_3C68: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-24);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3C6D;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3922u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_3C6D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x4834u, _w); }
    PCODE_CALL_SUB0(0x28FDu, 0x3BF6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x93F6u, _w); }
    stk[sp++] = 0x0000u;
L_3C74: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x28FDu, 0x4E0Du);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) sp--;
    PCODE_POP_BP16(-42);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); uint32_t _l = vm38cd_rd32(vm, _sg, (uint16_t)((int32_t)_bo + (-61))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x3CBAu;
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x8788u, _w); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(vm->bp + 0x0006u));
    goto L_3CD2;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x308Cu, 4);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3C8E;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x35C6u, 5);
    goto L_3CE7;
L_3C8E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x3C47u: goto L_3C47; case 0x3CBAu: goto L_3CBA; case 0x3CBFu: goto L_3CBF; case 0x3CE6u: goto L_3CE6; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(vm->bp + 0x0006u));
    PCODE_CALL_SUB0(0x28FDu, 0x3BF6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x3C47u: goto L_3C47; case 0x3CBAu: goto L_3CBA; case 0x3CBFu: goto L_3CBF; case 0x3CE6u: goto L_3CE6; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x1690u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-44)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    goto L_3CAE;
    stk[sp++] = 0x0001u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x8788u, _w); }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x3C47u: goto L_3C47; case 0x3CBAu: goto L_3CBA; case 0x3CBFu: goto L_3CBF; case 0x3CE6u: goto L_3CE6; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x8788u, _w); }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x3C47u: goto L_3C47; case 0x3CBAu: goto L_3CBA; case 0x3CBFu: goto L_3CBF; case 0x3CE6u: goto L_3CE6; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(vm->bp + 0x0006u));
    PCODE_CALL_SUB0(0x28FDu, 0x3BF6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-44)));
    PCODE_CALL_SUB0(0x28FDu, 0x3BF6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_3CAD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x3C47u: goto L_3C47; case 0x3CBAu: goto L_3CBA; case 0x3CBFu: goto L_3CBF; case 0x3CE6u: goto L_3CE6; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_3CAE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x3CBFu;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x4901u);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3CB5;
L_3CB5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x3CB8u; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _sg = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u)), _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); uint32_t _l = vm38cd_rd32(vm, _sg, (uint16_t)((int32_t)_bo + (-20))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
L_3CBA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 174u), _v); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    goto L_3CAD;
L_3CBF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x3C47u: goto L_3C47; case 0x3CBAu: goto L_3CBA; case 0x3CBFu: goto L_3CBF; case 0x3CE6u: goto L_3CE6; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    PCODE_CALL_SUB_POP(0x3B1Au, 0x3B5Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x3C47u: goto L_3C47; case 0x3CBAu: goto L_3CBA; case 0x3CBFu: goto L_3CBF; case 0x3CE6u: goto L_3CE6; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = 0x0001u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x3ACAu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)), 0u);
    PCODE_PUSH_BP_ADDR(-40);
    PCODE_CALL_SUB0(0x28FDu, 0x3966u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-42);
    stk[sp++] = vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3CCF;
    PCODE_PUSH_BP_ADDR(-40);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7C52u, 2);
    goto L_3CD1;
L_3CCF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-42);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3922u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_3CD1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x3C47u: goto L_3C47; case 0x3CBAu: goto L_3CBA; case 0x3CBFu: goto L_3CBF; case 0x3CE6u: goto L_3CE6; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_3CD2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x3CE6u;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x28FDu, 0x140Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x28FDu, 0x140Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 237u);
    PCODE_CALL_SUB0(0x28FDu, 0xD715u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_3CDE;
    PCODE_CALL_SUB0(0x28FDu, 0x7317u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
L_3CDE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3CE1;
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3CE3;
L_3CE1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 54u), _v); }
L_3CE3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3CE9;
    goto L_3CD1;
L_3CE6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_3CE7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_3CE9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-250)), 0u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xFC46u);
    stk[sp++] = 0x4748u;
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-374);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x3800u);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (36))); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x37C4u, 1);
    PCODE_CALL_SUB_POP(0x18A6u, 0x06DAu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x94B4u, _w); }
    stk[sp++] = 0xFFFFu;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x3B5Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_3D02: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x28FDu, 0x3922u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (uint8_t)(((sp > 0) ? stk[sp - 1] : 0u) & 0xFFu));
    stk[sp++] = 0x0020u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_3D11; }
    stk[sp++] = vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    PCODE_CALL_SUB0(0x28FDu, 0xD715u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3D0F;
    goto L_3D38;
L_3D0F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_3D32;
L_3D11: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x00A6u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_3D27; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x00DFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >  (uint32_t)cmp_b) : (cmp_a >  cmp_b)); if (_tk) goto L_3D1F; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_3D1F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-24);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3D27;
    stk[sp++] = vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    PCODE_CALL_SUB0(0x28FDu, 0x4E0Du);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_3D32;
L_3D27: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    PCODE_CALL_SUB0(0x28FDu, 0x3BF6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7C52u, 2);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3D32;
    PCODE_CALL_SUB_POP(0x28FDu, 0x3922u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x28FDu, 0x3BF6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_3D32: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x4F32u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3D36;
    goto L_3D38;
L_3D36: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_3D02;
L_3D38: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_CALL_SUB0(0x28FDu, 0x3BF6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x1A2Du;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x28FDu, 0x3B96u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xFC46u);
    { uint16_t _sg = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u)), _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (40)), _w); }
    PCODE_POP_BP16(-378);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (0))); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x4834u);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xDD13u);
    PCODE_POP_BP16(-44);
    stk[sp++] = 0xDD13u;
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x0000u;
    PCODE_CALL_SUB0(0x28FDu, 0x3BF6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x4EBEu, _w); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x28FDu, 0x4E0Du);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9A00u);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP16(-38);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x4834u, _w); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x28FDu, 0x4E0Du);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0E00u);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_POP_BP16(-28);
    stk[sp++] = 0xFFFFu;
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_CALL_SUB0(0x28FDu, 0x3BF6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x28FDu, 0x4E0Du);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x93F4u);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-254)), 0u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x00D8u;
    stk[sp++] = 0x0178u;
    stk[sp++] = 0x0118u;
    stk[sp++] = 0x0010u;
    stk[sp++] = 0x7516u;
    PCODE_CALL_SUB0(0x28FDu, 0x3BF6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x28FDu, 0x4E0Du);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0xFFFFu;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x4EC2u);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (-60))); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; uint16_t _c = vm38cd_rd16(vm, vm->ds, _a); vm38cd_wr16(vm, vm->ds, _a, (uint16_t)((_c & ~0xFFF8u) | ((_v << 3u) & 0xFFF8u))); }
    PCODE_PUSH_BP_ADDR(10);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_CALL_SUB0(0x28FDu, 0x3BF6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-44);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x4901u);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_41ac(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 154u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
L_41B2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x9388u;
    PCODE_CALL_SUB0(0x3B1Au, 0x02A0u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_41C1;
    PCODE_CALL_SUB0(0x28FDu, 0x36F2u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_41BF;
    stk[sp++] = 0x0010u;
    stk[sp++] = 0x9388u;
    PCODE_CALL_SUB0(0x3B1Au, 0x023Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_41C1;
L_41BF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_41B2;
L_41C1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x28FDu, 0x4830u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x47F6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 284u)); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xCA8Cu);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x49E6u);
    stk[sp++] = 0x0007u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x4F10u);
    stk[sp++] = 0xDD0Fu;
    PCODE_CALL_SUB_POP(0x43B3u, 0x0B92u, 2);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (uint8_t)(_w & 0xFFu)); }
    stk[sp++] = 0x0012u;
    stk[sp++] = 0xDD0Fu;
    PCODE_CALL_SUB0(0x3B1Au, 0x023Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    stk[sp++] = 0xDD0Fu;
    PCODE_CALL_SUB0(0x28FDu, 0x203Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x28FDu, 0x3B30u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x1055u, 0x0E28u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-28);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_41F5; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x37C4u, 1);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_41EE;
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x18A6u, 0x06DAu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_41F4;
L_41EE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    PCODE_CALL_SUB_POP(0x43B3u, 0x46B2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x28FDu, 0x4482u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_41F4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_41F9;
L_41F5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0304u, 1);
L_41F9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x02AEu, 2);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x3B1Au, 0x02A0u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x020Du;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7F9Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5AF8u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x1A2Du;
    PCODE_CALL_SUB0(0x28FDu, 0x5AD0u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x001Eu;
    PCODE_CALL_SUB_POP(0x43B3u, 0x0EB6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0264u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x000Fu;
    stk[sp++] = 0xDD0Fu;
    PCODE_CALL_SUB0(0x3B1Au, 0x023Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x9388u;
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0041u;
    PCODE_CALL_SUB_POP(0x1055u, 0x7760u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-26);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_423D;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x3B1Au, 0x02A0u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0223u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7F9Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5AF8u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0002u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x00FFu;
    stk[sp++] = 0x1A2Du;
    PCODE_CALL_SUB0(0x28FDu, 0x235Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x28FDu, 0x766Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x16F4u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x28FDu, 0x184Au, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_4244;
L_423D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 0x9388u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x28FDu, 0x0F52u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_4244: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x28FDu, 0x0FD0u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x1055u, 0x7350u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1672u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x47F6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1618u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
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
    stk[sp++] = 0xDD0Fu;
    PCODE_CALL_SUB0(0x3B1Au, 0x023Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_4267: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, _a, (uint8_t)(_v & 0xFFu)); }
    PCODE_PUSH_BP16(-492);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, _sg, (uint16_t)((int32_t)_bo + (18)), ((uint32_t)_h << 16) | _lo); }
    PCODE_PUSH_BP16(-34);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (3))); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (1))); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (0))); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9390u);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-36)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP16(-30);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x4F10u);
    PCODE_CALL_SUB0(0x3B1Au, 0x023Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x28FDu, 0x4830u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    PCODE_PUSH_BP_ADDR(-32);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-36)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_POP_BP16(-24);
    PCODE_CALL_SUB_POP(0x18A6u, 0x1672u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x4F10u);
    stk[sp++] = 0x00D8u;
    stk[sp++] = 0x0178u;
    stk[sp++] = 0x0118u;
    stk[sp++] = 0x0010u;
    stk[sp++] = 0x48DEu;
    PCODE_CALL_SUB0(0x3B1Au, 0x023Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x28FDu, 0x4830u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x00E8u;
    PCODE_PUSH_BP16(-38);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0xB98Du);
    PCODE_PUSH_BP_ADDR(-30);
    stk[sp++] = 0u; stk[sp++] = 0u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x4F10u);
L_4298: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x4EBEu;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7F9Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_42A1;
    PCODE_CALL_SUB0(0x3B1Au, 0x023Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_429F;
    goto L_42A1;
L_429F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_4298;
L_42A1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x28FDu, 0x4830u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_0082(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 238u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x51FAu);
    PCODE_PEEK_BP16(-22);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0090;
    stk[sp++] = 0x0006u;
    goto L_009F;
L_0090: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(8);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0094;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_0094: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_POP_BP16(-28);
    stk[sp++] = 0x0005u;
    stk[sp++] = 0x0003u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5A0Eu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-24);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_00A2;
    stk[sp++] = 0x0026u;
L_009F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D60u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_00B3;
L_00A2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0029u;
    PCODE_PUSH_BP16(8);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_00A7;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_00A7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D8Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_00B6;
L_00B3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    goto L_00F6;
L_00B6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_00BE;
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x31CAu, 0x006Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_00C3;
L_00BE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x31CAu, 0x004Au);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_00C3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x1790u;
    PCODE_PUSH_BP16(-28);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x0024u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x43B3u, 0x07D8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0046u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_00F3; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x43B3u, 0x09D0u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x003Cu;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_00E1; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_00E1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-30);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_00F3;
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB0(0x28FDu, 0x5D50u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0025u;
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6122u, 2);
    stk[sp++] = 0x000Bu;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (10));
    PCODE_PUSH_BP16(10);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0E2Cu, 2);
    goto L_00F5;
L_00F3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D6Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_00F5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
L_00F6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; uint16_t _c = vm38cd_rd16(vm, vm->ds, _a); vm38cd_wr16(vm, vm->ds, _a, (uint16_t)((_c & ~0x003Eu) | ((_v << 1u) & 0x003Eu))); }
    PCODE_PUSH_BP16(-48);
    PCODE_CALL_SUB_POP(0x31CAu, 0x5036u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x31CAu, 0x5760u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x31CAu, 0x1352u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x31CAu, 0x22ACu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x31CAu, 0x2434u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_0272(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9424u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0284;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9424u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x9424u, (uint8_t)(_w & 0xFFu)); }
L_0284: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0u; stk[sp++] = 0u;
    stk[sp++] = 0x8790u;
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0008u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x6560u, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-30);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0294;
    stk[sp++] = 0x000Bu;
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D60u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_02B8;
L_0294: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0003u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_029B; }
    stk[sp++] = 0x00C8u;
    PCODE_POP_BP16(-24);
    goto L_029E;
L_029B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0032u;
    PCODE_POP_BP16(-24);
L_029E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x26D4u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-24);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    PCODE_PEEK_BP16(-22);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_02BB;
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x5318u;
    PCODE_PUSH_BP16(10);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = 0x000Eu;
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB0(0x28FDu, 0x5D50u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_02B8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    goto L_030E;
L_02BB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0190u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x596Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-30);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x596Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0002u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_02D1; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x000Cu;
    stk[sp++] = 0x8790u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x15C8u, 3);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0006u;
    stk[sp++] = 0x8790u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x15C8u, 3);
    goto L_02D5;
L_02D1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0003u;
    stk[sp++] = 0x8790u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x15C8u, 3);
L_02D5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_02F1;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x261Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2630u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-26);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5B0Cu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x8790u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x6C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-28);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_02F1; }
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 0x001Fu;
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6122u, 3);
L_02F1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0002u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_02F9; }
    stk[sp++] = 0x0B76u;
    stk[sp++] = 0x8790u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x6A3Au, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_02FD;
L_02F9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x2078u;
    stk[sp++] = 0x8790u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x6A3Au, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_02FD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0001u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x5328u;
    stk[sp++] = 0x158Au;
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0x8790u;
    PCODE_CALL_SUB0(0x28FDu, 0x77E8u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_030E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_POP_BP16(-28524);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 4u), _v); }
    PCODE_PUSH_BP16(-48);
    PCODE_PUSH_BP_ADDR(-32);
    stk[sp++] = 0x9424u;
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_CALL_SUB0(0x31CAu, 0x2C6Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-36);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x94A8u);
    stk[sp++] = 0x0009u;
    PCODE_PUSH_BP16(-30);
    PCODE_PEEK_BP16(-506);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x15C8u, 3);
    stk[sp++] = 0x0004u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x31CAu, 0x3E0Fu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-44);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0062u);
    stk[sp++] = 0xFFFFu;
    PCODE_PUSH_BP16(-34);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-36)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_CALL_SUB0(0x31CAu, 0xA015u);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6A3Au, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x15C8u, 3);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_b + _i * 2u); }
    stk[sp++] = 0x0006u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x31CAu, 0x3E0Fu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-42);
    PCODE_POP_BP16(-34);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0D02u);
    stk[sp++] = 0xFFFFu;
    PCODE_POP_BP16(-22);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x0341u; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_0341: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x28FDu, 0x6A3Au, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x15C8u, 3);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_b + _i * 2u); }
    stk[sp++] = 0x0006u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x31CAu, 0x3E0Fu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-28);
    PCODE_PUSH_BP16(-40);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x5282u);
    stk[sp++] = 0x0004u;
    PCODE_CALL_SUB0(0x31CAu, 0x3E0Fu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0xFFFFu;
    PCODE_CALL_SUB0(0x31CAu, 0xA015u);
    PCODE_PUSH_BP16(8);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0359;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x15C8u, 3);
    PCODE_POP_BP16(-22);
    goto L_0364;
L_0359: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0x0002u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_0360; }
    stk[sp++] = 0x0064u;
    PCODE_POP_BP16(-22);
    goto L_0364;
L_0360: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x03E7u;
    PCODE_POP_BP16(-22);
L_0364: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (uint8_t)(_w & 0xFFu)); }
    PCODE_CALL_SUB0(0x31CAu, 0xA015u);
    stk[sp++] = 0x0004u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x036Eu; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_036E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x938Cu);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_037A;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x938Cu);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x938Cu, (uint8_t)(_w & 0xFFu)); }
L_037A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(8);
    PCODE_POP_BP16(-22);
L_037E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_039D; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x51A0u;
    PCODE_PUSH_BP16(10);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _fs = (sp > 0) ? stk[--sp] : 0u, _fo = (sp > 0) ? stk[--sp] : 0u; uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; if (_fs != 0u || _fo != 0u) { st = call_sub(vm, _fs, _fo, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } stk[sp++] = (uint16_t)(cr & 0xFFFFu); } else { stk[sp++] = 0u; } }
    PCODE_PEEK_BP16(-26);
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x15C8u, 3);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-26);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_POP_BP16(-24);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_ov + (2))); }
    goto L_037E;
L_039D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP_ADDR(-22);
    PCODE_PUSH_BP16(24074);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0060u);
    stk[sp++] = 0x0007u;
    PCODE_PUSH_BP_ADDR(-30);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x50FDu);
    PCODE_CALL_SUB_POP(0x31CAu, 0x5036u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x94BCu);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_03B6;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x94BCu);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x94BCu, (uint8_t)(_w & 0xFFu)); }
L_03B6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x94BCu);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_03C2;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x94BCu);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x94BCu, (uint8_t)(_w & 0xFFu)); }
L_03C2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x94BCu);
    stk[sp++] = 0x0004u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_03CE;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x94BCu);
    stk[sp++] = 0x0004u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x94BCu, (uint8_t)(_w & 0xFFu)); }
L_03CE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0003u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_03D5; }
    stk[sp++] = 0x00C8u;
    PCODE_POP_BP16(-32);
    goto L_03D8;
L_03D5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0032u;
    PCODE_POP_BP16(-32);
L_03D8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0002u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_03DE; }
    stk[sp++] = 0x0004u;
    PCODE_POP_BP16(-30);
    goto L_03E0;
L_03DE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0003u;
    PCODE_POP_BP16(-30);
L_03E0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x31CAu, 0x18B6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-34);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(8);
    PCODE_POP_BP16(-22);
L_03E9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_043E; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x94BEu;
L_03F2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _fs = (sp > 0) ? stk[--sp] : 0u, _fo = (sp > 0) ? stk[--sp] : 0u; uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; if (_fs != 0u || _fo != 0u) { st = call_sub(vm, _fs, _fo, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } stk[sp++] = (uint16_t)(cr & 0xFFFFu); } else { stk[sp++] = 0u; } }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x0341u: goto L_0341; case 0x036Eu: goto L_036E; case 0x0416u: goto L_0416; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_PEEK_BP16(-24);
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x28FDu, 0x6C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-24);
    PCODE_PUSH_BP16(-30);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    PCODE_POP_BP16(-28);
    PCODE_CALL_SUB0(0x28FDu, 0x77E8u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0422;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x596Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-36);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0422;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x563Au;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x0416u; } goto L_03F2; }
L_0416: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-34);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_041B; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_041B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-36);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0422;
    stk[sp++] = 0x0001u;
    PCODE_POP_BP16(-28);
    goto L_042D;
L_0422: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x158Au;
    PCODE_PUSH_BP16(10);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _fs = (sp > 0) ? stk[--sp] : 0u, _fo = (sp > 0) ? stk[--sp] : 0u; uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; if (_fs != 0u || _fo != 0u) { st = call_sub(vm, _fs, _fo, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; }  } else {  } }
L_042D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(-24);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(-32);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6A3Au, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(-28);
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x43B3u, 0x15C8u, 3);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_ov + (2))); }
    goto L_03E9;
L_043E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP_ADDR(-40);
    PCODE_PUSH_BP16(1290);
    PCODE_PUSH_BP16(-30);
    PCODE_PUSH_BP_ADDR(-32);
    PCODE_CALL_SUB0(0x31CAu, 0xA015u);
    PCODE_PUSH_BP_ADDR(-34);
    PCODE_PUSH_BP_ADDR(-36);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0080u);
    stk[sp++] = 0x000Au;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); uint32_t _l = vm38cd_rd32(vm, _sg, (uint16_t)((int32_t)_bo + (-43))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_CALL_SUB_POP(0x31CAu, 0x5036u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x15C8u, 3);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 6u)); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x945Cu);
    stk[sp++] = 0x0002u;
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 0x0006u;
    PCODE_CALL_SUB_POP(0x31CAu, 0x5036u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x15C8u, 3);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(-38);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x158Au);
    stk[sp++] = 0x0002u;
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (10));
    PCODE_CALL_SUB_POP(0x31CAu, 0x5036u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x15C8u, 3);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(-38);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0060u);
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0002u;
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x0341u: goto L_0341; case 0x036Eu: goto L_036E; case 0x0416u: goto L_0416; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_CALL_SUB_POP(0x31CAu, 0x5036u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0002u;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x15C8u, 3);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(-38);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_03a4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9419u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_03B6;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9419u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x9419u, (uint8_t)(_w & 0xFFu)); }
L_03B6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9419u);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_03C2;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9419u);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
L_03C0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x9419u, (uint8_t)(_w & 0xFFu)); }
L_03C2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9419u);
    stk[sp++] = 0x0004u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_03CE;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9419u);
    stk[sp++] = 0x0004u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x9419u, (uint8_t)(_w & 0xFFu)); }
L_03CE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0003u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_03D5; }
    stk[sp++] = 0x00C8u;
    PCODE_POP_BP16(-32);
    goto L_03D8;
L_03D5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0032u;
    PCODE_POP_BP16(-32);
L_03D8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0002u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_03DE; }
    stk[sp++] = 0x0004u;
    PCODE_POP_BP16(-30);
    goto L_03E0;
L_03DE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0003u;
    PCODE_POP_BP16(-30);
L_03E0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x31CAu, 0x0350u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-34);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(8);
    PCODE_POP_BP16(-22);
L_03E9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_043E; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x5348u;
L_03F2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _fs = (sp > 0) ? stk[--sp] : 0u, _fo = (sp > 0) ? stk[--sp] : 0u; uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; if (_fs != 0u || _fo != 0u) { st = call_sub(vm, _fs, _fo, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } stk[sp++] = (uint16_t)(cr & 0xFFFFu); } else { stk[sp++] = 0u; } }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x0416u: goto L_0416; case 0x04DFu: goto L_04DF; case 0x053Cu: goto L_053C; case 0x0548u: goto L_0548; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_PEEK_BP16(-24);
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x28FDu, 0x60E4u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-24);
    PCODE_PUSH_BP16(-30);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    PCODE_POP_BP16(-28);
    PCODE_CALL_SUB0(0x3B1Au, 0x5CBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0422;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x21A8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-36);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0422;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x5358u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x0416u; } goto L_03F2; }
L_0416: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-34);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_041B; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_041B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-36);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0422;
    stk[sp++] = 0x0001u;
    PCODE_POP_BP16(-28);
    goto L_042D;
L_0422: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x5368u;
    PCODE_PUSH_BP16(10);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _fs = (sp > 0) ? stk[--sp] : 0u, _fo = (sp > 0) ? stk[--sp] : 0u; uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; if (_fs != 0u || _fo != 0u) { st = call_sub(vm, _fs, _fo, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; }  } else {  } }
L_042D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(-24);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(-32);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2746u, 2);
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(-28);
    PCODE_PUSH_BP16(-22);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_CALL_SUB_POP(0x28FDu, 0x6CFAu, 1);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_ov + (2))); }
    goto L_03E9;
L_043E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP_ADDR(-40);
    PCODE_PUSH_BP16(1290);
    PCODE_PUSH_BP16(-30);
    PCODE_PUSH_BP_ADDR(-32);
    PCODE_CALL_SUB_POP(0x31CAu, 0x0842u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-34);
    PCODE_PUSH_BP_ADDR(-36);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0D0Eu);
    stk[sp++] = 0x000Au;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); uint32_t _l = vm38cd_rd32(vm, _sg, (uint16_t)((int32_t)_bo + (-43))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_CALL_SUB0(0x31CAu, 0x276Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6CFAu, 1);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 6u)); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x94B6u);
    stk[sp++] = 0x0002u;
    PCODE_PUSH_BP16(-26);
    stk[sp++] = 0x0006u;
    PCODE_CALL_SUB0(0x31CAu, 0x276Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6CFAu, 1);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(-38);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x5368u);
    stk[sp++] = 0x0002u;
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (10));
    PCODE_CALL_SUB0(0x31CAu, 0x276Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6CFAu, 1);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(-38);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1B9Eu);
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0002u;
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x0416u: goto L_0416; case 0x04DFu: goto L_04DF; case 0x053Cu: goto L_053C; case 0x0548u: goto L_0548; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_CALL_SUB0(0x31CAu, 0x276Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0002u;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6CFAu, 1);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(-38);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1284u);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP_ADDR(-22);
    PCODE_PUSH_BP16(-50);
    PCODE_CALL_SUB0(0x31CAu, 0x4526u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0F3Au);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0494;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0F3Au);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x0F3Au, (uint8_t)(_w & 0xFFu)); }
L_0494: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0F3Au);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_04A0;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0F3Au);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x0F3Au, (uint8_t)(_w & 0xFFu)); }
L_04A0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0F3Au);
    stk[sp++] = 0x0004u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_04AC;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0F3Au);
    stk[sp++] = 0x0004u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x0F3Au, (uint8_t)(_w & 0xFFu)); }
L_04AC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0x526Eu;
    PCODE_CALL_SUB0(0x0000u, 0x0000u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x18A6u, 0x5D4Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-22);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    stk[sp++] = 0x0064u;
    PCODE_CALL_SUB0(0x0000u, 0x0000u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0F3Au;
L_04C0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x0416u: goto L_0416; case 0x04DFu: goto L_04DF; case 0x053Cu: goto L_053C; case 0x0548u: goto L_0548; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_CALL_SUB0(0x0000u, 0x0000u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x0000u, 0x0000u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x9460u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x2238u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_04FE;
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x0000u, 0x0000u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0F3Au;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x04DFu; } goto L_04C0; }
L_04DF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _fs = (sp > 0) ? stk[--sp] : 0u, _fo = (sp > 0) ? stk[--sp] : 0u; uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; if (_fs != 0u || _fo != 0u) { st = call_sub(vm, _fs, _fo, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } stk[sp++] = (uint16_t)(cr & 0xFFFFu); } else { stk[sp++] = 0u; } }
    PCODE_PUSH_BP16(-24);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_04F4; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x6057u;
    PCODE_PUSH_BP16(10);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x60E4u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x6CFAu, 1);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5B0Cu, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_04FA;
L_04F4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0F3Au;
    PCODE_PUSH_BP16(10);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_CALL_SUB_POP(0x28FDu, 0x6CFAu, 1);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2746u, 2);
L_04FA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x5368u;
    PCODE_CALL_SUB0(0x3B1Au, 0x5CBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_0504;
L_04FE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0009u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x6CFAu, 1);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2746u, 2);
    stk[sp++] = 0x5368u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x21A8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_0504: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP_ADDR(5416);
    PCODE_CALL_SUB0(0x31CAu, 0x32AEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    goto L_0511;
    PCODE_PUSH_BP16(-44);
    PCODE_CALL_SUB0(0x31CAu, 0x4526u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x1B16u;
L_0511: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-28)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x5579u);
    PCODE_CALL_SUB0(0x31CAu, 0x4526u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x60E4u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x3B1Au, 0x5CBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_052E; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x6057u);
    stk[sp++] = 0x000Du;
    PCODE_CALL_SUB_POP(0x43B3u, 0x21A8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5B0Cu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x5368u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-22);
    goto L_0540;
L_052E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP_ADDR(-824);
    PCODE_PUSH_BP16(6);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x0416u: goto L_0416; case 0x04DFu: goto L_04DF; case 0x053Cu: goto L_053C; case 0x0548u: goto L_0548; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_CALL_SUB0(0x31CAu, 0x031Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    PCODE_POP_BP16(-413);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_053F;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x053Cu; } goto L_052E; }
L_053C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB0(0x31CAu, 0x32AEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0002u;
    PCODE_POP_BP16(-22);
L_053F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
L_0540: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB_POP(0x31CAu, 0x2154u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-22);
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(-44);
    PCODE_CALL_SUB0(0x31CAu, 0x32AEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x0548u; } goto L_03C0; }
L_0548: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1C3Eu);
    stk[sp++] = 0x0008u;
    { uint16_t _a = (uint16_t)((int)vm->bp + (-30)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_CALL_SUB0(0x31CAu, 0x4526u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0186u;
    PCODE_POP_BP16(-28);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x60E4u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
L_0555: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_0578; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB0(0x3B1Au, 0x5CBEu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x21A8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0574;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-24);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_0574; }
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2746u, 2);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6CFAu, 1);
    stk[sp++] = 0x002Fu;
    PCODE_PUSH_BP16(-28);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2746u, 4);
    stk[sp++] = 0x0001u;
    goto L_0579;
L_0574: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    PCODE_POP_BP16(-22);
    goto L_0555;
L_0578: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_0579: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB_POP(0x31CAu, 0x2154u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2746u, 2);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_CALL_SUB_POP(0x28FDu, 0x6CFAu, 1);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (10))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0002u;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1284u);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(-42);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (1))); }
    PCODE_CALL_SUB0(0x31CAu, 0x4526u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6CFAu, 1);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_058D;
    goto L_05A4;
L_058D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-22);
L_058F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x0007u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_05A4; }
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2746u, 2);
    PCODE_PEEK_BP16(-24);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_059D; }
    goto L_05A4;
L_059D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6CFAu, 1);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_05A1;
    goto L_05A4;
L_05A1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_058F;
L_05A4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB_POP(0x31CAu, 0x2154u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _bh = (sp > 0) ? stk[--sp] : 0u, _bl = (sp > 0) ? stk[--sp] : 0u, _ah = (sp > 0) ? stk[--sp] : 0u, _al = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(((uint32_t)_ah << 16) | _al); cmp_b = (int32_t)(((uint32_t)_bh << 16) | _bl); cmp_u = 0; cmp_v = 1; }
    { uint16_t _bh = (sp > 0) ? stk[--sp] : 0u, _bl = (sp > 0) ? stk[--sp] : 0u, _ah = (sp > 0) ? stk[--sp] : 0u, _al = (sp > 0) ? stk[--sp] : 0u; uint32_t _r = (((uint32_t)_ah << 16) | _al) + (((uint32_t)_bh << 16) | _bl); stk[sp++] = (uint16_t)(_r & 0xFFFFu); stk[sp++] = (uint16_t)((_r >> 16) & 0xFFFFu); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_0482(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 132u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9418u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0494;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9418u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x9418u, (uint8_t)(_w & 0xFFu)); }
L_0494: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9418u);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_04A0;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9418u);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x9418u, (uint8_t)(_w & 0xFFu)); }
L_04A0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9418u);
    stk[sp++] = 0x0004u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_04AC;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9418u);
    stk[sp++] = 0x0004u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x9418u, (uint8_t)(_w & 0xFFu)); }
L_04AC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0x8790u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x6B9Eu, 3);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x31CAu, 0x036Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-22);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    stk[sp++] = 0x0064u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x596Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x5388u;
L_04C0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x04DFu: goto L_04DF; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_CALL_SUB0(0x2078u, 0x05C6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x31CAu, 0x03A8u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x7DA8u;
    PCODE_CALL_SUB_POP(0x1055u, 0x3532u, 2);
    PCODE_PUSH_BP16(-22);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_04FE;
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x31CAu, 0x0350u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x5378u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x04DFu; } goto L_04C0; }
L_04DF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _fs = (sp > 0) ? stk[--sp] : 0u, _fo = (sp > 0) ? stk[--sp] : 0u; uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; if (_fs != 0u || _fo != 0u) { st = call_sub(vm, _fs, _fo, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } stk[sp++] = (uint16_t)(cr & 0xFFFFu); } else { stk[sp++] = 0u; } }
    PCODE_PUSH_BP16(-24);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_04F4; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0x5320u;
    PCODE_PUSH_BP16(10);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_04FA;
L_04F4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x5398u;
    PCODE_PUSH_BP16(10);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_04FA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D6Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_0504;
L_04FE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0009u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB0(0x28FDu, 0x5D50u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_0504: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6CBEu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP_ADDR(5416);
    PCODE_CALL_SUB_POP(0x31CAu, 0x5036u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    PCODE_PUSH_BP16(-44);
    PCODE_CALL_SUB0(0x31CAu, 0x22ACu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_0dba(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 142u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(10);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0DC4;
    goto L_0E11;
L_0DC4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2192u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2814u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-36);
    PCODE_PUSH_BP16(10);
    PCODE_PEEK_BP16(-34);
    stk[sp++] = 0x000Au;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2452u, 2);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2FC6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2814u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2920u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5A4Au, 4);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-32);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2948u, 2);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2854u, 2);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2814u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-30);
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x01F4u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    PCODE_POP_BP16(-24);
    stk[sp++] = 0x0064u;
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0886u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5B0Cu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x0064u;
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5A0Eu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-28);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x25ECu, 2);
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2746u, 2);
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x09C4u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6CFAu, 1);
L_0E11: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-48);
    stk[sp++] = (uint16_t)(vm->tmp & 0xFFFFu);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _sg = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u)), _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); uint32_t _l = vm38cd_rd32(vm, _sg, (uint16_t)((int32_t)_bo + (54))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_CALL_SUB0(0x31CAu, 0xAF17u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_0E1A;
L_0E1A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x53A0u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    PCODE_POP_BP16(-28);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-32)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP16(-40);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2948u, 2);
    stk[sp++] = 0x0001u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x5580u, (uint8_t)(_w & 0xFFu)); }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5B0Cu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-22);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5A0Eu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x25ECu, 2);
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x0054u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x2746u, 2);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6CFAu, 1);
    PCODE_PUSH_BP16(-22);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x51F0u);
    stk[sp++] = 0x1A2Du;
    PCODE_CALL_SUB_POP(0x43B3u, 0x2814u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_CALL_SUB0(0x31CAu, 0xAF17u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    PCODE_POP_BP16(-46);
    PCODE_PUSH_BP16(-30);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); uint32_t _l = vm38cd_rd32(vm, _sg, (uint16_t)((int32_t)_bo + (-54))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_1636(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 232u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x257Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-34);
    PCODE_PUSH_BP16(10);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2714u, 2);
    PCODE_PUSH_BP16(10);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x27B4u, 2);
    PCODE_PUSH_BP16(10);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    PCODE_PUSH_BP16(10);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_POP_BP16(-24);
    stk[sp++] = 0x0064u;
    PCODE_POP_BP16(-28);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0BB6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP_ADDR(-28);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5B0Cu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x0064u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    PCODE_PUSH_BP16(-28);
    stk[sp++] = 0x0005u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_PEEK_BP16(-32);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x25ECu, 2);
L_1667: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0x0006u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    PCODE_PUSH_BP16(6);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x1670u: goto L_1670; case 0x16B9u: goto L_16B9; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x254Eu, 2);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x1670u; } goto L_1667; }
L_1670: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x26A6u, 2);
    stk[sp++] = 0x0062u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2480u, 2);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0BB6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0004u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    PCODE_POP_BP16(-22);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2CD0u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1688;
    stk[sp++] = 0x0032u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x21A8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1BEAu, 2);
L_1688: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0002u;
    stk[sp++] = 0x0003u;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0BB6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5A0Eu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-30);
    stk[sp++] = 0x0070u;
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(-30);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_16A8;
    stk[sp++] = 0x0071u;
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0BB6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0CEEu, 2);
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6CFAu, 1);
    goto L_16B9;
L_16A8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x001Eu;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_16B7;
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x0C52u, 2);
L_16B1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(-22);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6CFAu, 1);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x1670u: goto L_1670; case 0x16B9u: goto L_16B9; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    goto L_16B9;
L_16B7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x16B9u; } goto L_16B1; }
L_16B9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x21A8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x43B3u, 0x1CA2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_16CF;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2D30u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_16C5;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_16C5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-36);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_16CF;
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x7F9Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_16CF;
    PCODE_PUSH_BP16(-26);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6122u, 2);
L_16CF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-34);
    PCODE_PUSH_BP16(-32);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x596Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    PCODE_PUSH_BP16(-48);
    PCODE_POP_BP16(-34);
    PCODE_PUSH_BP16(-44);
    PCODE_POP_BP16(-30);
    PCODE_POP_BP16(-32);
    PCODE_POP_BP16(-28);
    PCODE_PUSH_BP16(-30);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0082u);
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-182)), 0u);
    PCODE_POP_BP16(-466);
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x31CAu, 0x5594u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-32);
    stk[sp++] = 0x0B00u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_1721; }
    stk[sp++] = 0x0002u;
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_CALL_SUB0(0x31CAu, 0x53D6u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-30);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_16F8;
    stk[sp++] = 0x0006u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x0BB6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-26);
    goto L_1722;
L_16F8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-30);
    stk[sp++] = 0x0A6Cu;
    PCODE_CALL_SUB0(0x3B1Au, 0x5EC6u);
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x4A08u, 6);
    PCODE_POP_BP16(-28);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x94C0u;
    PCODE_CALL_SUB0(0x31CAu, 0x53B4u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-28);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6122u, 2);
    stk[sp++] = 0x006Eu;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x596Eu, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x31CAu, 0x1972u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(-28);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1717;
    stk[sp++] = 0x936Au;
    PCODE_CALL_SUB_POP(0x43B3u, 0x21A8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_1717: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C02u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x28FDu, 0x6CFAu, 1);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_171F;
    stk[sp++] = 0x0072u;
    PCODE_CALL_SUB_POP(0x43B3u, 0x0BB6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_171F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0002u;
    PCODE_POP_BP16(-26);
L_1721: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
L_1722: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (4));
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x525Cu);
    PCODE_POP_BP16(-46);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_3b52(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 202u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x945Cu);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3B64;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x945Cu);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x945Cu, (uint8_t)(_w & 0xFFu)); }
L_3B64: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x945Cu);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3B70;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x945Cu);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x945Cu, (uint8_t)(_w & 0xFFu)); }
L_3B70: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x945Cu);
    stk[sp++] = 0x0004u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3B7C;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x945Cu);
    stk[sp++] = 0x0004u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x945Cu, (uint8_t)(_w & 0xFFu)); }
L_3B7C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x945Cu);
    stk[sp++] = 0x0008u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3B88;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x945Cu);
    stk[sp++] = 0x0008u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x945Cu, (uint8_t)(_w & 0xFFu)); }
L_3B88: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    PCODE_POP_BP16(-30);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x26D4u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0032u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_3BA3; }
    stk[sp++] = 0x0032u;
    stk[sp++] = 0x55F2u;
    PCODE_PUSH_BP16(8);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = 0x000Fu;
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB0(0x28FDu, 0x5D50u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_3BB2;
L_3BA3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x8DD4u;
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0090u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x66DEu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-40);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3BB4;
    stk[sp++] = 0x0161u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D60u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_3BB2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_3BC0;
L_3BB4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0u; stk[sp++] = 0u;
    stk[sp++] = 0x8790u;
    PCODE_PUSH_BP16(6);
    stk[sp++] = 0x0008u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x6560u, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-38);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3BC2;
    stk[sp++] = 0x000Bu;
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D60u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_3BC0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_3BE8;
L_3BC2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x55F8u;
    PCODE_PUSH_BP16(8);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x158Au;
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP_ADDR(-24);
    stk[sp++] = 0x8DD4u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x7800u, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-34);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3C34;
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-24);
    PCODE_PEEK_BP16(-32);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_3BDC; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_3BDC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-36);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3C34;
    PCODE_PUSH_BP16(-32);
    PCODE_CALL_SUB_POP(0x43B3u, 0x221Eu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3BEA;
    stk[sp++] = 0x0160u;
    PCODE_CALL_SUB_POP(0x28FDu, 0x5D60u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_3BE8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_3C03;
L_3BEA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(8);
    stk[sp++] = 0x0001u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_3C06; }
    PCODE_PUSH_BP16(-32);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2E98u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-36);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3C06;
    PCODE_PUSH_BP16(-32);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2074u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x016Eu;
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 2);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x158Au;
    PCODE_CALL_SUB0(0x28FDu, 0x5D50u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_3C03: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-30);
    goto L_3C35;
L_3C06: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
L_3C07: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x55FEu;
    PCODE_PUSH_BP16(8);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x8790u;
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x3C15u: goto L_3C15; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_CALL_SUB_POP(0x43B3u, 0x1630u, 4);
    PCODE_PUSH_BP16(8);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3C17;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x3C15u; } goto L_3C07; }
L_3C15: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_CALL_SUB_POP(0x28FDu, 0x6A3Au, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_3C17: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x000Cu;
    PCODE_CALL_SUB_POP(0x28FDu, 0x3CF6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB_POP(0x28FDu, 0x3F08u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x55A4u;
    stk[sp++] = 0x158Au;
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP_ADDR(-28);
    stk[sp++] = 0x8790u;
    PCODE_CALL_SUB0(0x28FDu, 0x77E8u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PEEK_BP16(-34);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3C34;
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(-28);
    PCODE_PUSH_BP16(-32);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x31CAu, 0x3A18u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_3C34;
    stk[sp++] = 0x0032u;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x2746u, 2);
    stk[sp++] = 0x0001u;
    PCODE_POP_BP16(-30);
L_3C34: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-30);
L_3C35: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; uint16_t _c = vm38cd_rd16(vm, vm->ds, _a); vm38cd_wr16(vm, vm->ds, _a, (uint16_t)((_c & ~0x003Eu) | ((_v << 1u) & 0x003Eu))); }
    PCODE_CALL_SUB0(0x31CAu, 0x3A18u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 4u), _v); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(264);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP16(-44);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); uint32_t _l = vm38cd_rd32(vm, _sg, (uint16_t)((int32_t)_bo + (-54))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_4554(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x35E4u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-46);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3A4Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0x94A4u;
    PCODE_PUSH_BP16(10);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    PCODE_POP_BP16(-76);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x397Eu, 1);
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
    stk[sp++] = 0x9466u;
L_4578: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x000Au;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x4584u: goto L_4584; case 0x4597u: goto L_4597; case 0x45EBu: goto L_45EB; case 0x462Au: goto L_462A; case 0x462Cu: goto L_462C; case 0x462Eu: goto L_462E; case 0x4630u: goto L_4630; case 0x4632u: goto L_4632; case 0x464Cu: goto L_464C; case 0x4655u: goto L_4655; case 0x467Eu: goto L_467E; case 0x46F5u: goto L_46F5; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x9482u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4584u; } goto L_4578; }
L_4584: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x09BEu;
L_4586: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0014u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x4584u: goto L_4584; case 0x4597u: goto L_4597; case 0x45EBu: goto L_45EB; case 0x462Au: goto L_462A; case 0x462Cu: goto L_462C; case 0x462Eu: goto L_462E; case 0x4630u: goto L_4630; case 0x4632u: goto L_4632; case 0x464Cu: goto L_464C; case 0x4655u: goto L_4655; case 0x467Eu: goto L_467E; case 0x46F5u: goto L_46F5; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
L_458C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
L_4590: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-42);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x4584u: goto L_4584; case 0x4597u: goto L_4597; case 0x45EBu: goto L_45EB; case 0x462Au: goto L_462A; case 0x462Cu: goto L_462C; case 0x462Eu: goto L_462E; case 0x4630u: goto L_4630; case 0x4632u: goto L_4632; case 0x464Cu: goto L_464C; case 0x4655u: goto L_4655; case 0x467Eu: goto L_467E; case 0x46F5u: goto L_46F5; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x4597u; } goto L_4584; }
L_4597: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_b + _i * 2u); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
    PCODE_PUSH_BP_ADDR(-32);
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x4584u: goto L_4584; case 0x4597u: goto L_4597; case 0x45EBu: goto L_45EB; case 0x462Au: goto L_462A; case 0x462Cu: goto L_462C; case 0x462Eu: goto L_462E; case 0x4630u: goto L_4630; case 0x4632u: goto L_4632; case 0x464Cu: goto L_464C; case 0x4655u: goto L_4655; case 0x467Eu: goto L_467E; case 0x46F5u: goto L_46F5; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_PUSH_BP16(-46);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_45B5; }
    PCODE_PUSH_BP16(-46);
    PCODE_CALL_SUB_POP(0x43B3u, 0x072Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x9498u;
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x0005u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, (uint16_t)(_b + _i), (uint8_t)(_v & 0xFFu)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-44)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    PCODE_PUSH_BP16(-46);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x750Au, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-46);
L_45B5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_4571;
L_45B8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-44);
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0x947Eu;
    PCODE_PUSH_BP16(10);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    stk[sp++] = 0x947Au;
    PCODE_PUSH_BP16(10);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    stk[sp++] = 0x9460u;
    PCODE_PUSH_BP16(10);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = 0x0001u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_45E6; }
    PCODE_PUSH_BP16(10);
    PCODE_PUSH_BP16(-44);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3840u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_45CD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-76);
    PCODE_PUSH_BP16(-74);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x4584u: goto L_4584; case 0x4597u: goto L_4597; case 0x45EBu: goto L_45EB; case 0x462Au: goto L_462A; case 0x462Cu: goto L_462C; case 0x462Eu: goto L_462E; case 0x4630u: goto L_4630; case 0x4632u: goto L_4632; case 0x464Cu: goto L_464C; case 0x4655u: goto L_4655; case 0x467Eu: goto L_467E; case 0x46F5u: goto L_46F5; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
L_45D2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x9466u;
    PCODE_PUSH_BP16(10);
    stk[sp++] = 0x000Au;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    PCODE_PUSH_BP_ADDR(-70);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x4584u: goto L_4584; case 0x4597u: goto L_4597; case 0x45EBu: goto L_45EB; case 0x462Au: goto L_462A; case 0x462Cu: goto L_462C; case 0x462Eu: goto L_462E; case 0x4630u: goto L_4630; case 0x4632u: goto L_4632; case 0x464Cu: goto L_464C; case 0x4655u: goto L_4655; case 0x467Eu: goto L_467E; case 0x46F5u: goto L_46F5; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_PUSH_BP_ADDR(-42);
    PCODE_PUSH_BP_ADDR(-164);
    PCODE_CALL_SUB0(0x4C33u, 0x1768u);
    PCODE_PUSH_BP_ADDR(-164);
    PCODE_CALL_SUB_POP(0x43B3u, 0x48C2u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_4663;
L_45E6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-44);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3840u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x45EBu; } goto L_45D2; }
L_45EB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-56);
    PCODE_CALL_SUB0(0x4C33u, 0x0B8Cu);
    stk[sp++] = 0x0004u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_4606;
    PCODE_PUSH_BP_ADDR(-56);
    PCODE_CALL_SUB0(0x4C33u, 0x0CD2u);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x4610u: goto L_4610; case 0x46FCu: goto L_46FC; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    PCODE_PUSH_BP_ADDR(-56);
    PCODE_CALL_SUB0(0x4C33u, 0x0CFEu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x4610u: goto L_4610; case 0x46FCu: goto L_46FC; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    PCODE_PUSH_BP_ADDR(-56);
    PCODE_CALL_SUB0(0x4C33u, 0x0D44u);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x4610u: goto L_4610; case 0x46FCu: goto L_46FC; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    PCODE_PUSH_BP_ADDR(-56);
    PCODE_CALL_SUB0(0x4C33u, 0x0D8Cu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x4610u: goto L_4610; case 0x46FCu: goto L_46FC; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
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
    PCODE_CALL_SUB_POP(0x43B3u, 0x39B8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x39B8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_CALL_SUB0(0x31CAu, 0x4526u);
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
    stk[sp++] = 0x09BEu;
    PCODE_PUSH_BP16(-72);
    stk[sp++] = 0x0028u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x4584u: goto L_4584; case 0x4597u: goto L_4597; case 0x45EBu: goto L_45EB; case 0x462Au: goto L_462A; case 0x462Cu: goto L_462C; case 0x462Eu: goto L_462E; case 0x4630u: goto L_4630; case 0x4632u: goto L_4632; case 0x464Cu: goto L_464C; case 0x4655u: goto L_4655; case 0x467Eu: goto L_467E; case 0x46F5u: goto L_46F5; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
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
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-48);
    PCODE_PUSH_BP_ADDR(-42);
L_4641: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    PCODE_POP_BP16(-58);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x4584u: goto L_4584; case 0x4597u: goto L_4597; case 0x45EBu: goto L_45EB; case 0x462Au: goto L_462A; case 0x462Cu: goto L_462C; case 0x462Eu: goto L_462E; case 0x4630u: goto L_4630; case 0x4632u: goto L_4632; case 0x464Cu: goto L_464C; case 0x4655u: goto L_4655; case 0x467Eu: goto L_467E; case 0x46F5u: goto L_46F5; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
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
    stk[sp++] = 0x947Au;
    PCODE_PUSH_BP16(10);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_4688; }
    stk[sp++] = 0x9466u;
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
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9496u);
    PCODE_CALL_SUB0(0x43B3u, 0x7118u);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_4665;
L_4688: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-60);
    stk[sp++] = 0x94B0u;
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
    stk[sp++] = 0x0078u;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, _a); }
    stk[sp++] = vm->ss; PCODE_PUSH_BP_ADDR(-320);
    PCODE_PUSH_BP16(8);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x39B8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(6);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x39B8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x947Au);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_POP_BP16(-36);
    PCODE_POP_BP16(-34);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x94C4u);
    PCODE_POP_BP16(-502);
    PCODE_PUSH_BP_ADDR(-36);
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, _o); }
    PCODE_PUSH_BP16(8);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 40u)); }
    PCODE_PEEK_BP16(-22);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C7Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-28);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x7DA8u);
    PCODE_CALL_SUB_POP(0x43B3u, 0x09ACu, 2);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x7DA8u);
    PCODE_CALL_SUB0(0x4C33u, 0x0D8Cu);
    PCODE_PUSH_BP16(8);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 16u)); }
    PCODE_POP_BP16(-24);
    stk[sp++] = 0x9348u;
    PCODE_PUSH_BP16(-24);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_b + _i * 2u); }
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    stk[sp++] = 0x01F4u;
    PCODE_CALL_SUB0(0x31CAu, 0x4526u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0064u;
    PCODE_PUSH_BP16(-28);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_46F2; }
    stk[sp++] = 0x0001u;
L_46DE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x3840u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-26);
    stk[sp++] = 0x0013u;
    stk[sp++] = 0x0A0Au;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x4584u: goto L_4584; case 0x4597u: goto L_4597; case 0x45EBu: goto L_45EB; case 0x462Au: goto L_462A; case 0x462Cu: goto L_462C; case 0x462Eu: goto L_462E; case 0x4630u: goto L_4630; case 0x4632u: goto L_4632; case 0x464Cu: goto L_464C; case 0x4655u: goto L_4655; case 0x467Eu: goto L_467E; case 0x46F5u: goto L_46F5; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0BBDu;
    stk[sp++] = 0x0BBCu;
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x39B8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_46FE;
L_46F2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0003u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x46F5u; } goto L_46DE; }
L_46F5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0BBFu;
    stk[sp++] = 0x0BBEu;
    PCODE_PUSH_BP16(-24);
L_46FC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_SUB_POP(0x43B3u, 0x39B8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_46FE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x31CAu);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_4706; }
    stk[sp++] = 0x0002u;
    if (sp > 0) stk[sp - 1] = (uint16_t)(-(int16_t)stk[sp - 1]);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x31CAu, _w); }
L_4706: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_471A;
    stk[sp++] = 0x0000u;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (42))); }
    stk[sp++] = 0x0001u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_470F; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_470F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-30);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_471A;
    stk[sp++] = 0x000Fu;
    PCODE_PUSH_BP16(-26);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4717;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (10));
L_4717: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (40))); }
    PCODE_CALL_SUB0(0x43B3u, 0x7118u);
L_471A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-374))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_4724;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x9323u, _w); }
    stk[sp++] = 0xDD82u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9323u);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x5278u);
L_4724: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_POP_BP16(-46);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, _o); }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-28);
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB_POP(0x43B3u, 0x39B8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-24);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x5C1Cu, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-26);
    PCODE_PUSH_BP16(8);
    PCODE_CALL_SUB_POP(0x43B3u, 0x39B8u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    PCODE_POP_BP16(-22);
    stk[sp++] = 0x0001u;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (48)), _w); }
    PCODE_PUSH_BP16(8);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 48u)); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_473F;
    stk[sp++] = 0x0001u;
    PCODE_PUSH_BP16(8);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 48u), _v); }
L_473F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-22);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_474A; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-24);
    PCODE_PUSH_BP16(-22);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_4749; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_4749: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_4750;
L_474A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0002u;
    PCODE_PUSH_BP16(-28);
    PCODE_PUSH_BP16(-26);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_4750; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_4750: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (30)), _w); }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (30))); }
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a ^ _b); }
    PCODE_PUSH_BP16(8);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 30u), _v); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (6));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_3fb6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(256, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x3B1Au, 0x421Cu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_3FC2;
    goto L_4009;
L_3FC2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-24);
L_3FC3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x12A4u;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (20))); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x3FD3u: goto L_3FD3; case 0x3FEEu: goto L_3FEE; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    PCODE_PUSH_BP16(6);
    PCODE_CALL_SUB0(0x3B1Au, 0x3E1Eu);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB0(0x3B1Au, 0x2D14u);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x3FD3u; } goto L_3FC2; }
L_3FD3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 4u);
    stk[sp++] = 0x0014u;
    PCODE_PUSH_BP_ADDR(-28);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0x0030u;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (20))); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = 0x934Eu;
    PCODE_CALL_SUB_POP(0x544Fu, 0x05F6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x38B2u, 7);
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0004u;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x308Cu, 4);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x3FEEu; } goto L_3FC3; }
L_3FEE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 4u);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (18))); }
    PCODE_CALL_SUB_POP(0x1055u, 0x0EE6u, 1);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a << (_b & 15u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    stk[sp++] = 0x0002u;
    PCODE_PUSH_BP_ADDR(-32);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x007Cu, 3);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    PCODE_PUSH_BP_ADDR(-28);
    PCODE_CALL_SUB_POP(0x3B1Au, 0x12DEu, 5);
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) sp--;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (18))); }
    stk[sp++] = 0x7FFFu;
    stk[sp++] = 0x80E0u;
    PCODE_CALL_SUB_POP(0x3B1Au, 0x35C6u, 5);
L_4009: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (18))); }
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 12u), _v); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x80E0u, _w); }
    stk[sp++] = 0x000Au;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, _a); }
    stk[sp++] = 0x0008u;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (2))); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_401B;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x626Du);
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x084Cu);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x12A4u);
L_401B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x12A4u);
    stk[sp++] = 0x0000u;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (18)), _w); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    if (sp > 0) sp--;
    PCODE_POP_BP16(-22);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_18a6_5f14(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(1024, 202u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    PCODE_CALL_OSTK(0x18A6u, 0x15AEu, 1, 1024, VM38CD_RET_W16);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _v); }
    stk[sp++] = 0xFFFFu;
    PCODE_PEEK_BP16(-24);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_OSTK(0x18A6u, 0x1A8Eu, 1, 1024, VM38CD_RET_W16);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a > (uint32_t)cmp_b) : (cmp_a > cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a > (int16_t)_b); } if (_tk) goto L_5F36; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_OSTK(0x18A6u, 0x1A8Eu, 1, 1024, VM38CD_RET_W16);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_5F33; }
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_OSTK(0x18A6u, 0x1BDAu, 1, 1024, VM38CD_RET_W16);
    PCODE_PEEK_BP16(-30);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_5F33; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_v + (1)); }
L_5F33: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-28);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_5F3D; }
L_5F36: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP_ADDR(-22);
    PCODE_PUSH_BP_ADDR(-24);
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_OSTK(0x1055u, 0x588Eu, 3, 1024, VM38CD_RET_VOID);
    goto L_5F45;
L_5F3D: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_OSTK(0x18A6u, 0x1A1Au, 1, 1024, VM38CD_RET_W16);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _v); }
    PCODE_PUSH_BP16(-26);
    PCODE_CALL_OSTK(0x18A6u, 0x19A2u, 1, 1024, VM38CD_RET_W16);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
L_5F45: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(12);
    stk[sp++] = 0x0001u;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a != (int16_t)_b); } if (_tk) goto L_5F6B; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-24);
L_5F4B: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a == (int16_t)_b); } if (_tk) goto L_5F4F; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_v + (1)); }
L_5F4F: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-28);
    { if (_lrsp > 0) { uint16_t _r = _lret[--_lrsp]; switch (_r) { case 0x5F72u: goto L_5F72; case 0x5F7Fu: goto L_5F7F; default: break; } } else if (!vm->enable_ret_quote) { if (out_ret) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_5F6B; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_OSTK(0x43B3u, 0x3C0Au, 1, 1024, VM38CD_RET_W16);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v != 0u) goto L_5F5A; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_v + (1)); }
L_5F5A: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-28);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_5F6B; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-24);
    PCODE_CALL_OSTK(0x43B3u, 0x34ECu, 1, 1024, VM38CD_RET_W16);
L_5F61: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(6);
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a != (int16_t)_b); } if (_tk) goto L_5F64; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_v + (1)); }
L_5F64: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PEEK_BP16(-28);
    { if (_lrsp > 0) { uint16_t _r = _lret[--_lrsp]; switch (_r) { case 0x5F72u: goto L_5F72; case 0x5F7Fu: goto L_5F7F; default: break; } } else if (!vm->enable_ret_quote) { if (out_ret) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_5F6B; }
    PCODE_PUSH_BP16(-24);
    goto L_5F91;
L_5F6B: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(12);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v != 0u) goto L_5F83; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-22);
    { if (_lrsp < 32) _lret[_lrsp++] = 0x5F72u; goto L_5F4B; }
L_5F72: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_5F83; }
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_OSTK(0x43B3u, 0x22A2u, 1, 1024, VM38CD_RET_W16);
    PCODE_PEEK_BP16(-28);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_5F83; }
    stk[sp++] = 0x0000u;
    PCODE_PUSH_BP16(-22);
    PCODE_CALL_OSTK(0x43B3u, 0x21A8u, 1, 1024, VM38CD_RET_W16);
    { if (_lrsp < 32) _lret[_lrsp++] = 0x5F7Fu; goto L_5F61; }
L_5F7F: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_5F83; }
    PCODE_PUSH_BP16(-22);
    goto L_5F91;
L_5F83: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-24);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a == (int16_t)_b); } if (_tk) goto L_5F8A; }
    PCODE_PUSH_BP16(-24);
    { st = call_sub_ostk(vm, 0x18A6u, 0x100Au, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_5F90;
L_5F8A: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    PCODE_PUSH_BP16(-22);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a == (int16_t)_b); } if (_tk) goto L_5F90; }
    PCODE_PUSH_BP16(-22);
    { st = call_sub_ostk(vm, 0x18A6u, 0x0D98u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_5F90: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
L_5F91: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

/* V86 mod03 18A6:2BD2 (0x1B632) fidx=0x04 bx=0x2C05 insns=28 */
Vm38cdStatus decomp_18a6_2bd2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(1024, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    { uint8_t _c = vm38cd_rd8(vm, vm->ds, 0x1A5Cu); vm38cd_wr8(vm, vm->ds, 0x1A5Cu, (uint8_t)((int)_c + (1))); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1A5Cu);
    /* BITF_LD nb=0 noop */
    stk[sp++] = 0x000Du;
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u, _wa = (sp > 0) ? stk[--sp] : 0u; _a = (int32_t)(int16_t)_wa; _b = (int32_t)(int16_t)_wb; } if (_u ? ((uint32_t)_a != (uint32_t)_b) : (_a != _b)) goto L_2BEA; }
    stk[sp++] = 0x0001u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x1A5Cu, (uint8_t)(_w & 0xFFu)); }
    { uint16_t _pv = vm38cd_rd16(vm, vm->ds, 0x1A5Au); vm->tmp = _pv; vm38cd_wr16(vm, vm->ds, 0x1A5Au, (uint16_t)((int)_pv + (1))); }
L_2BEA: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1A5Cu);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)((int16_t)_a / (int16_t)_b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x1A5Du, (uint8_t)(_w & 0xFFu)); }
    { st = call_sub_ostk(vm, 0x18A6u, 0x2BBAu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x18A6u, 0x2E44u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x1055u, 0x379Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x18A6u, 0x3FFAu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1A5Cu);
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)((int16_t)_a % (int16_t)_b); }
    stk[sp++] = 0x0001u;
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u, _wa = (sp > 0) ? stk[--sp] : 0u; _a = (int32_t)(int16_t)_wa; _b = (int32_t)(int16_t)_wb; } if (_u ? ((uint32_t)_a != (uint32_t)_b) : (_a != _b)) goto L_2BFD; }
    { st = call_sub_ostk(vm, 0x18A6u, 0x3350u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_2BFD: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1A5Cu);
    stk[sp++] = 0x0001u;
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u, _wa = (sp > 0) ? stk[--sp] : 0u; _a = (int32_t)(int16_t)_wa; _b = (int32_t)(int16_t)_wb; } if (_u ? ((uint32_t)_a != (uint32_t)_b) : (_a != _b)) goto L_2C02; }
    { st = call_sub_ostk(vm, 0x18A6u, 0x2DFCu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_2C02: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

/* V86 mod03 18A6:2CDA (0x1B73A) fidx=0x0B bx=0x2CF1 insns=11 */
Vm38cdStatus decomp_18a6_2cda(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(1024, 128u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1A28u);
    stk[sp++] = 0x0020u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2CE7;
    goto L_2CEE;
L_2CE7: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { st = call_sub_ostk(vm, 0x18A6u, 0x2BD6u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x1A28u);
    stk[sp++] = 0xFFBFu;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x1A28u, _w); }
L_2CEE: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

/* V86 mod03 18A6:3BB8 (0x1C618) fidx=0x25 bx=0x3BC2 insns=4 */
Vm38cdStatus decomp_18a6_3bb8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    PCODE_FRAME_PROLOGUE(1024, 138u);
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    { st = call_sub_ostk(vm, 0x18A6u, 0x3A5Cu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x18A6u, 0x38D0u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x18A6u, 0x3ACEu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

