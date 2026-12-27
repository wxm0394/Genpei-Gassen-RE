/* Main.exe 38CD P-Code 1:1 Pure-C Decompilation — mod21 (97 functions) */
#include "../pcode_decomp_internal.h"

/* 79) 3B1A:3376 (0x3E516, Mod 21, 3 insns) — *(u16*)DS:(this+0x12) = arg1 (V50) */
Vm38cdStatus decomp_3b1a_3376(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t val  = (nargs > 1) ? args[1] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x12u), val);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 80) 3B1A:3C40 (0x3EDE0, Mod 21, 4 insns) — *(u16*)DS:(arg0+0x5C) = arg1 (V50) */
Vm38cdStatus decomp_3b1a_3c40(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    uint16_t val = (nargs > 1) ? args[1] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(obj + 0x5Cu), val);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_0350(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 88) 3B1A:3526 (0x3E6C6, Mod 21, 2 insns) — return 0 (V51) */
Vm38cdStatus decomp_3b1a_3526(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 89) 3B1A:3794 (0x3E934, Mod 21, 2 insns) — return 1 (V51) */
Vm38cdStatus decomp_3b1a_3794(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

/* 90) 3B1A:3488 (0x3E628, Mod 21, 3 insns) — CWin dtor forwarder -> 3B1A:19E8 (V51) */
Vm38cdStatus decomp_3b1a_3488(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x19E8u, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 91) 3B1A:3494 (0x3E634, Mod 21, 3 insns) — CWin dtor forwarder -> 3B1A:19E8 (V51) */
Vm38cdStatus decomp_3b1a_3494(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x19E8u, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 92) 3B1A:6FEA (0x4218A, Mod 21, 4 insns) — *(u16*)DS:(arg0+0x5C) = arg1 (V51) */
Vm38cdStatus decomp_3b1a_6fea(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    uint16_t val = (nargs > 1) ? args[1] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(obj + 0x5Cu), val);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 93) 3B1A:315A (0x3E2FA, Mod 21, 5 insns) — *(u16*)DS:(arg0+17) = arg1 (V51) */
Vm38cdStatus decomp_3b1a_315a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    uint16_t val = (nargs > 1) ? args[1] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(obj + 17u), val);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 253..259) mod21 empty void RET stubs */
Vm38cdStatus decomp_3b1a_035a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_void_noop_helper(vm, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3276(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_void_noop_helper(vm, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_351e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_void_noop_helper(vm, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3988(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_void_noop_helper(vm, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3b94(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_void_noop_helper(vm, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3b9c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_void_noop_helper(vm, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3ba4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_void_noop_helper(vm, args, nargs, out_ret); }

/* 260..263) mod21 CALL_VIRTUAL no-ops in VM38CD */
Vm38cdStatus decomp_3b1a_327e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_void_noop_helper(vm, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3530(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_void_noop_helper(vm, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3382(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_void_noop_helper(vm, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_33ea(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_void_noop_helper(vm, args, nargs, out_ret); }

/* 264) 3B1A:3990 (0x3EB30, Mod 21, 2 insns) — return 0 */
Vm38cdStatus decomp_3b1a_3990(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 265..268) mod21 CRect initializers & forwarders */
Vm38cdStatus decomp_3b1a_2dd0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t ca[5] = { 0x7D78u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, ca, 5u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_3018(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void0_fwd_helper(vm, 0x3DF70u, out_ret); }

Vm38cdStatus decomp_3b1a_3de6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t ca[5] = { 0x809Au, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, ca, 5u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_41d6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void0_fwd_helper(vm, 0x3EF86u, out_ret); }

/* 269..276) mod21 dtor forwarders -> 1055:5F8A / 1055:6A28 */
Vm38cdStatus decomp_3b1a_3a28(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x164DAu, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3a34(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x164DAu, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3c28(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x16F78u, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3c34(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x16F78u, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3cb4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x16F78u, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3cc0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x16F78u, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3d4a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x16F78u, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3d56(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x16F78u, args, nargs, out_ret); }

/* 277) 3B1A:3A50 (0x3EBF0, Mod 21, 6 insns) — vtable 0x6676 + free(*(self+2)) */
Vm38cdStatus decomp_3b1a_3a50(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    vm38cd_wr16(vm, vm->ss, self, 0x6676u);
    uint16_t ptr = vm38cd_rd16(vm, vm->ss, (uint16_t)(self + 2u));
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &ptr, 1u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 303..306) mod21 3B1A:27AA destructor chain */
Vm38cdStatus decomp_3b1a_32e6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_3b1a_27aa_fwd(vm, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_32f2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_3b1a_27aa_fwd(vm, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3592(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_3b1a_27aa_fwd(vm, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3586(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x3E732u, args, nargs, out_ret); }

/* 307) 3B1A:6794 (0x41934, Mod 21, 7 insns) — vtable 0x6676 + malloc(256) -> *(self+2) */
Vm38cdStatus decomp_3b1a_6794(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    vm38cd_wr16(vm, vm->ss, self, 0x6676u);
    uint16_t sz = 256u;
    uint32_t ptr = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x1055u, 0x0E28u, &sz, 1u, &ptr);
    if (st != VM38CD_OK) return st;
    vm38cd_wr16(vm, vm->ss, (uint16_t)(self + 2u), (uint16_t)ptr);
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

DEF_SCALAR_DTOR(decomp_3b1a_3188, 0x1055u, 0x1D04u)

DEF_SCALAR_DTOR(decomp_3b1a_328a, 0x3B1Au, 0x32F2u)

DEF_SCALAR_DTOR(decomp_3b1a_329e, 0x3B1Au, 0x32DAu)

DEF_SCALAR_DTOR(decomp_3b1a_32fe, 0x3B1Au, 0x31ACu)

DEF_SCALAR_DTOR(decomp_3b1a_3312, 0x3B1Au, 0x3238u)

DEF_SCALAR_DTOR(decomp_3b1a_338e, 0x1055u, 0x202Au)

DEF_SCALAR_DTOR(decomp_3b1a_33a2, 0x1055u, 0x2200u)

DEF_SCALAR_DTOR(decomp_3b1a_3474, 0x3B1Au, 0x3494u)

DEF_SCALAR_DTOR(decomp_3b1a_3572, 0x3B1Au, 0x3586u)

DEF_SCALAR_DTOR(decomp_3b1a_359e, 0x3B1Au, 0x3488u)

DEF_SCALAR_DTOR(decomp_3b1a_35b2, 0x3B1Au, 0x3468u)

DEF_SCALAR_DTOR(decomp_3b1a_37ae, 0x1055u, 0x5B32u)

DEF_SCALAR_DTOR(decomp_3b1a_3808, 0x3B1Au, 0x37D2u)

DEF_SCALAR_DTOR(decomp_3b1a_399a, 0x1055u, 0x5F8Au)

DEF_SCALAR_DTOR(decomp_3b1a_39ae, 0x3B1Au, 0x3A28u)

DEF_SCALAR_DTOR(decomp_3b1a_3bac, 0x1055u, 0x6A28u)

DEF_SCALAR_DTOR(decomp_3b1a_3bc0, 0x3B1Au, 0x3BF4u)

DEF_SCALAR_DTOR(decomp_3b1a_3bd4, 0x3B1Au, 0x3BE8u)

DEF_SCALAR_DTOR(decomp_3b1a_3c4c, 0x3B1Au, 0x3C80u)

DEF_SCALAR_DTOR(decomp_3b1a_3c60, 0x3B1Au, 0x3C74u)

DEF_SCALAR_DTOR(decomp_3b1a_3ca0, 0x3B1Au, 0x3CB4u)

DEF_SCALAR_DTOR(decomp_3b1a_3ce2, 0x3B1Au, 0x3D16u)

DEF_SCALAR_DTOR(decomp_3b1a_3d22, 0x3B1Au, 0x3D56u)

DEF_SCALAR_DTOR(decomp_3b1a_3d36, 0x3B1Au, 0x3D4Au)

DEF_SCALAR_DTOR(decomp_3b1a_3daa, 0x18A6u, 0x0E66u)

DEF_SCALAR_DTOR(decomp_3b1a_3dbe, 0x18A6u, 0x10FCu)

DEF_SCALAR_DTOR(decomp_3b1a_3dd2, 0x18A6u, 0x12C4u)

/* --- mod21: 2 thunk deleting destructors (-38) --- */
Vm38cdStatus decomp_3b1a_6ff6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud; return decomp_thunk_del_dtor38(vm, args, nargs, out_ret, 0x3B1Au, 0x6F94u);
}

Vm38cdStatus decomp_3b1a_700e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud; return decomp_thunk_del_dtor38(vm, args, nargs, out_ret, 0x3B1Au, 0x6F1Cu);
}

/* --- mod21: 21 UI/object/sound/geometry functions --- */
Vm38cdStatus decomp_3b1a_3d62(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    (void)call_w16_2(vm, 0x3B1Au, 0x27F6u, a0, a1);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_319c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    (void)call_w16_1(vm, 0x3B1Au, 0x31B8u, a0);
    vm38cd_wr16(vm, vm->ds, a0, 0x5FAEu);
    if (out_ret) *out_ret = a0;
    return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_379e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    (void)call_w16_1(vm, 0x1055u, 0x5AB4u, a0);
    vm38cd_wr16(vm, vm->ds, a0, 0x6532u);
    if (out_ret) *out_ret = a0;
    return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_37c2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    (void)call_w16_1(vm, 0x3B1Au, 0x320Au, a0);
    vm38cd_wr16(vm, vm->ds, a0, 0x64D6u);
    if (out_ret) *out_ret = a0;
    return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_6b46(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    if (vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x40u)) != 0u) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x3Eu), 0u);
    }
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_6f82(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t a3 = (nargs > 3) ? args[3] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x08u), a3);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x0Au), a2);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x0Cu), a1);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_3326(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    (void)call_w16_2(vm, 0x3B1Au, 0x27F6u, a0, a2);
    if (a1 != 0u) {
        (void)call_w16_2(vm, 0x3B1Au, 0x3338u, a0, a2);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_3508(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    (void)call_w16_1(vm, 0x3B1Au, 0x322Au, (uint16_t)(a0 + 52u));
    (void)call_w16_1(vm, 0x3B1Au, 0x3250u, a0);
    vm38cd_wr16(vm, vm->ds, a0, 0x627Au);
    if (out_ret) *out_ret = a0;
    return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_3168(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t addr = (uint16_t)(a0 + 19u);
    uint16_t v = vm38cd_rd16(vm, vm->ds, addr);
    if (a1 != 0u) {
        vm38cd_wr16(vm, vm->ds, addr, (uint16_t)(v | 2u));
    } else {
        vm38cd_wr16(vm, vm->ds, addr, (uint16_t)(v & (uint16_t)(~2u)));
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_2ce2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)ud;
    int16_t x  = (int16_t)((nargs > 0) ? args[0] : 0u);
    int16_t y  = (int16_t)((nargs > 1) ? args[1] : 0u);
    int16_t x0 = (int16_t)((nargs > 2) ? args[2] : 0u);
    int16_t y0 = (int16_t)((nargs > 3) ? args[3] : 0u);
    int16_t x1 = (int16_t)((nargs > 4) ? args[4] : 0u);
    int16_t y1 = (int16_t)((nargs > 5) ? args[5] : 0u);
    uint16_t outside = (x < x0 || y < y0 || x > x1 || y > y1) ? 1u : 0u;
    if (out_ret) *out_ret = outside;
    return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_6fca(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    (void)call_w16_1(vm, 0x3B1Au, 0x6794u, a0);
    (void)call_w16_1(vm, 0x3B1Au, 0x3508u, (uint16_t)(a0 + 38u));
    vm38cd_wr16(vm, vm->ds, a0, 0x6E52u);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x26u), 0x6E56u);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x08u), a2);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x5Cu), a1);
    if (out_ret) *out_ret = a0;
    return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_02de(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    if ((vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 1u)) & 1u) != 0u) {
        (void)call_w16_1(vm, 0x3B1Au, 0x01B0u, a1);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_047c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    if ((vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 1u)) & 1u) != 0u) {
        (void)call_w16_1(vm, 0x3B1Au, 0x03B4u, a1);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_0496(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t r = 0u;
    if ((vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 1u)) & 1u) != 0u) {
        uint32_t ret = 0u;
        (void)call_sub(vm, 0x3B1Au, 0x0362u, NULL, 0u, &ret);
        r = (uint16_t)(ret & 0xFFFFu);
    }
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_0456(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t flags = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 1u));
    if ((flags & 2u) != 0u) {
        (void)call_sub(vm, 0x3B1Au, 0x0350u, NULL, 0u, NULL);
    } else if ((flags & 1u) != 0u) {
        (void)call_sub(vm, 0x3B1Au, 0x0384u, NULL, 0u, NULL);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_00f0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    (void)call_w16_1(vm, 0x3B1Au, 0x04B8u, 0x9308u);
    uint32_t ret = 0u;
    (void)call_sub(vm, 0x3B1Au, 0x00AAu, NULL, 0u, &ret);
    if ((ret & 0xFFFFu) != 0u) {
        (void)call_w16_1(vm, 0x3B1Au, 0x00C4u, 0x0000u);
        uint16_t v1 = vm38cd_rd16(vm, vm->ds, 0x938Du);
        vm38cd_wr16(vm, vm->ds, 0x938Du, (uint16_t)(v1 | 1u));
        uint16_t v2 = vm38cd_rd16(vm, vm->ds, 0x9389u);
        vm38cd_wr16(vm, vm->ds, 0x9389u, (uint16_t)(v2 | 1u));
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_026a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    if (vm38cd_rd8(vm, vm->ds, a0) != 0xFFu) {
        uint16_t flags = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 1u));
        if ((flags & 2u) == 0u && (flags & 1u) != 0u) {
            (void)call_w16_1(vm, 0x3B1Au, 0x0150u, (uint16_t)(a1 & 0xFFu));
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_01da(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint8_t song = (uint8_t)(a1 & 0xFFu);
    if ((vm38cd_rd16(vm, vm->ds, 0x1A28u) & 2u) != 0u && (int16_t)song < 22) {
        if (call_w16_1(vm, 0x3B1Au, 0x029Cu, a0) != 0u) {
            if (vm38cd_rd8(vm, vm->ds, a0) == song) {
                if (out_ret) *out_ret = 0u;
                return VM38CD_OK;
            }
            (void)call_w16_2(vm, 0x3B1Au, 0x023Au, a0, 16u);
        }
        uint16_t flags = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 1u));
        if ((flags & 2u) == 0u && (flags & 1u) != 0u) {
            (void)call_w16_1(vm, 0x3B1Au, 0x018Au, (uint16_t)song);
        }
        vm38cd_wr8(vm, vm->ds, a0, song);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_03de(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint8_t sfx = (uint8_t)(a2 & 0xFFu);
    if ((vm38cd_rd16(vm, vm->ds, 0x1A28u) & 1u) != 0u) {
        if ((int16_t)sfx >= 25) {
            if (out_ret) *out_ret = 0u;
            return VM38CD_OK;
        }
        if (call_w16_1(vm, 0x3B1Au, 0x0496u, a0) != 0u) {
            (void)call_w16_1(vm, 0x3B1Au, 0x0456u, a0);
            while (call_w16_1(vm, 0x3B1Au, 0x0496u, a0) != 0u) {
            }
        }
        uint16_t flags = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 1u));
        if ((flags & 8u) != 0u) {
            (void)call_w16_1(vm, 0x3B1Au, 0x035Au, (uint16_t)sfx);
        } else if ((flags & 1u) != 0u) {
            (void)call_w16_1(vm, 0x3B1Au, 0x0398u, (uint16_t)sfx);
        }
    }
    vm38cd_wr8(vm, vm->ds, a0, sfx);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_00c4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = 0x0010u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-34));
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, _p, (uint8_t)(_v & 0xFFu)); }
    stk[sp++] = vm->ss;
    stk[sp++] = (uint16_t)((int)vm->bp + (6));
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, _o); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-42));
    stk[sp++] = 0x0006u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 0u), _v); }
    stk[sp++] = vm->ss;
    stk[sp++] = (uint16_t)((int)vm->bp + (6));
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, _o); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-34));
    stk[sp++] = 0x0006u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 0u), _v); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-42));
    stk[sp++] = (uint16_t)((int)vm->bp + (-34));
    stk[sp++] = (uint16_t)((int)vm->bp + (-34));
    stk[sp++] = 0x0066u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x1055u, 0x19D2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_2e56(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 130u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 130u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm->ss;
    stk[sp++] = 0x1822u;
    { uint16_t _b = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int32_t)_b + (0))); }
    stk[sp++] = 0x0007u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a << (_b & 15u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _hi = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-48)), ((uint32_t)_hi << 16) | _lo); }
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x1660u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { uint16_t _hi = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-44)), ((uint32_t)_hi << 16) | _lo); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-36));
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x1628u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-36));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; for (int _k = 3; _k >= 0; _k--) stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(_p + (uint16_t)_k * 2u)); }
    stk[sp++] = (uint16_t)((int)vm->bp + (8));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x25AAu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_v + 94u); }
    stk[sp++] = 0x0020u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)((int16_t)_a / (int16_t)_b); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_v + 78u); }
    stk[sp++] = 0x0020u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)((int16_t)_a / (int16_t)_b); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)), _v); }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0004u;
    stk[sp++] = 0x80E0u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x3034u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = 0xFFC0u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = 0xFFE0u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    stk[sp++] = 0x80E0u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x3026u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-56));
    stk[sp++] = (uint16_t)((int)vm->bp + (8));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x1566u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x42C8u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _v); }
L_2EA5: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a >= (int16_t)_b); } if (_tk) goto L_2ECF; }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a % _b); }
    stk[sp++] = 0xFFF0u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _v); }
L_2EB5: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a >= (int16_t)_b); } if (_tk) goto L_2EC9; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0x0020u;
    { uint16_t _v = (sp > 0) ? stk[sp - 1] : 0u; stk[sp++] = _v; }
    { uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-48))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = 0x80E0u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x305Cu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _p = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _p; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_p + 1u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _p = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _p; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_p + (32))); }
    goto L_2EB5;
L_2EC9: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _p = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _p; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_p + 1u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-28)); uint16_t _p = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _p; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_p + (32))); }
    goto L_2EA5;
L_2ECF: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-44));
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x164Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-56));
    stk[sp++] = (uint16_t)((int)vm->bp + (-36));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x1566u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x42C8u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_2bfa(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 316u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 316u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x1E88u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2C08;
    stk[sp++] = 0x0000u;
    goto L_2C2D;
L_2C08: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 2u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x19DAu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a != (int16_t)_b); } if (_tk) goto L_2C2C; }
    stk[sp++] = 0x0008u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-42));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12B2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = 0x0009u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12B2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)_bo + (36))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12FEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-38));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x1916u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _src = (sp > 0) ? stk[--sp] : 0u; for (int _k = 4 - 1; _k >= 0; _k--) stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(_src + (uint16_t)_k * 2u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, (uint16_t)(_p + 4u)); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { st = call_sub_ostk(vm, 0x3B1Au, 0x2CE6u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2C2C;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x3B1Au, 0x2ADAu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_2C2C: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
L_2C2D: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_2cc8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    { uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (16))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12FEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (16))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (12))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12FEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x1916u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_2ee4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 178u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 178u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x2876u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { uint16_t _hi = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), ((uint32_t)_hi << 16) | _lo); }
    { vm->sp = (uint16_t)(vm->sp - 4u); for (uint8_t _ai = 0; _ai < 2u; _ai++) { vm38cd_wr16(vm, vm->ss, (uint16_t)(vm->sp + (uint16_t)_ai * 2u), 0u); stk[sp++] = 0u; } stk[sp++] = vm->sp; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _v); }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12B2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } if (_an >= 2 && _ca[0] == vm->sp && sp >= 2) { stk[sp - 2] = _ca[1]; stk[sp - 1] = _ca[1]; } }
    { uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x131Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2F11;
L_2EFB: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { vm->sp = (uint16_t)(vm->sp - 4u); for (uint8_t _ai = 0; _ai < 2u; _ai++) { vm38cd_wr16(vm, vm->ss, (uint16_t)(vm->sp + (uint16_t)_ai * 2u), 0u); stk[sp++] = 0u; } stk[sp++] = vm->sp; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _v); }
    stk[sp++] = 0x0002u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12B2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } if (_an >= 2 && _ca[0] == vm->sp && sp >= 2) { stk[sp - 2] = _ca[1]; stk[sp - 1] = _ca[1]; } }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2F13u: goto L_2F13; case 0x2F27u: goto L_2F27; case 0x2F2Eu: goto L_2F2E; case 0x2F32u: goto L_2F32; case 0x2F42u: goto L_2F42; case 0x2F49u: goto L_2F49; case 0x2F4Du: goto L_2F4D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-38));
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x43A4u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, (uint16_t)(_p + 4u)); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-30));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x18B2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { uint16_t _hi = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, (uint16_t)(vm->bp + 0x0008u), ((uint32_t)_hi << 16) | _lo); }
L_2F11: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x2F13u; goto L_2EFB; }
L_2F13: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-30));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x18B2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)(vm->bp + 0x0008u);
    { st = call_sub_ostk(vm, 0x3B1Au, 0x2C82u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
L_2F1D: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0280u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2F13u: goto L_2F13; case 0x2F27u: goto L_2F27; case 0x2F2Eu: goto L_2F2E; case 0x2F32u: goto L_2F32; case 0x2F42u: goto L_2F42; case 0x2F49u: goto L_2F49; case 0x2F4Du: goto L_2F4D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a < (uint32_t)cmp_b) : (cmp_a < cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a < (int16_t)_b); } if (_tk) goto L_2F28; }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x2F27u; goto L_2F1D; }
L_2F27: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_2F29;
L_2F28: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
L_2F29: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a > (uint32_t)cmp_b) : (cmp_a > cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a > (int16_t)_b); } if (_tk) goto L_2F35; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { if (_lrsp < 32) _lret[_lrsp++] = 0x2F2Eu; goto L_2F1D; }
L_2F2E: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a < (uint32_t)cmp_b) : (cmp_a < cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a < (int16_t)_b); } if (_tk) goto L_2F33; }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x2F32u; goto L_2F1D; }
L_2F32: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_2F34;
L_2F33: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
L_2F34: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_2F36;
L_2F35: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_2F36: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
L_2F38: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0190u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2F13u: goto L_2F13; case 0x2F27u: goto L_2F27; case 0x2F2Eu: goto L_2F2E; case 0x2F32u: goto L_2F32; case 0x2F42u: goto L_2F42; case 0x2F49u: goto L_2F49; case 0x2F4Du: goto L_2F4D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a < (uint32_t)cmp_b) : (cmp_a < cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a < (int16_t)_b); } if (_tk) goto L_2F43; }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x2F42u; goto L_2F38; }
L_2F42: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_2F44;
L_2F43: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
L_2F44: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a > (uint32_t)cmp_b) : (cmp_a > cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a > (int16_t)_b); } if (_tk) goto L_2F50; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { if (_lrsp < 32) _lret[_lrsp++] = 0x2F49u; goto L_2F38; }
L_2F49: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a < (uint32_t)cmp_b) : (cmp_a < cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a < (int16_t)_b); } if (_tk) goto L_2F4E; }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x2F4Du; goto L_2F38; }
L_2F4D: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_2F4F;
L_2F4E: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
L_2F4F: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_2F51;
L_2F50: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_2F51: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x007Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { uint16_t _hi = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr32(vm, vm->ss, (uint16_t)((int)_bo + (28)), ((uint32_t)_hi << 16) | _lo); }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_2f5e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 148u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 148u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    { vm->sp = (uint16_t)(vm->sp - 4u); for (uint8_t _ai = 0; _ai < 2u; _ai++) { vm38cd_wr16(vm, vm->ss, (uint16_t)(vm->sp + (uint16_t)_ai * 2u), 0u); stk[sp++] = 0u; } stk[sp++] = vm->sp; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _v); }
    stk[sp++] = 0x0005u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12B2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } if (_an >= 2 && _ca[0] == vm->sp && sp >= 2) { stk[sp - 2] = _ca[1]; stk[sp - 1] = _ca[1]; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x2876u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12FEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    if (sp > 0) stk[sp] = stk[sp - 1], sp++;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x80E0u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x2D14u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_2F76: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm->ss;
    stk[sp++] = 0x0058u;
    stk[sp++] = 0x0008u;
    stk[sp++] = 0x0005u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - 5u); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2F84u: goto L_2F84; case 0x2F95u: goto L_2F95; case 0x2FA6u: goto L_2FA6; case 0x2FAAu: goto L_2FAA; case 0x2FAEu: goto L_2FAE; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0005u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x2DEAu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x2F84u; goto L_2F76; }
L_2F84: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x0005u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x2DEAu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_2F87: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm->ss;
    stk[sp++] = 0x006Cu;
    stk[sp++] = 0x0008u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - 5u); }
    stk[sp++] = 0x0005u;
    if (sp > 0) stk[sp] = stk[sp - 1], sp++;
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2F84u: goto L_2F84; case 0x2F95u: goto L_2F95; case 0x2FA6u: goto L_2FA6; case 0x2FAAu: goto L_2FAA; case 0x2FAEu: goto L_2FAE; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0000u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x2E14u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x2F95u; goto L_2F87; }
L_2F95: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { st = call_sub_ostk(vm, 0x3B1Au, 0x2E14u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    if (sp > 0) stk[sp] = stk[sp - 1], sp++;
L_2F99: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0005u;
    if (sp > 0) stk[sp] = stk[sp - 1], sp++;
    stk[sp++] = 0x0000u;
    if (sp > 0) stk[sp] = stk[sp - 1], sp++;
    stk[sp++] = vm->ss;
    stk[sp++] = 0x0044u;
    stk[sp++] = 0x80E0u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x3042u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2F84u: goto L_2F84; case 0x2F95u: goto L_2F95; case 0x2FA6u: goto L_2FA6; case 0x2FAAu: goto L_2FAA; case 0x2FAEu: goto L_2FAE; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0x0000u;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x2FA6u; goto L_2F99; }
L_2FA6: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { if (_lrsp < 32) _lret[_lrsp++] = 0x2FAAu; goto L_2F99; }
L_2FAA: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { if (_lrsp < 32) _lret[_lrsp++] = 0x2FAEu; goto L_2F99; }
L_2FAE: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_30d8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    { vm->sp = (uint16_t)(vm->sp - 4u); for (uint8_t _ai = 0; _ai < 2u; _ai++) { vm38cd_wr16(vm, vm->ss, (uint16_t)(vm->sp + (uint16_t)_ai * 2u), 0u); stk[sp++] = 0u; } stk[sp++] = vm->sp; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)), _v); }
    stk[sp++] = 0x0006u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12B2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } if (_an >= 2 && _ca[0] == vm->sp && sp >= 2) { stk[sp - 2] = _ca[1]; stk[sp - 1] = _ca[1]; } }
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)_bo + (28))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12DEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { vm->sp = (uint16_t)(vm->sp - 4u); for (uint8_t _ai = 0; _ai < 2u; _ai++) { vm38cd_wr16(vm, vm->ss, (uint16_t)(vm->sp + (uint16_t)_ai * 2u), 0u); stk[sp++] = 0u; } stk[sp++] = vm->sp; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)), _v); }
    stk[sp++] = 0x000Cu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12B2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } if (_an >= 2 && _ca[0] == vm->sp && sp >= 2) { stk[sp - 2] = _ca[1]; stk[sp - 1] = _ca[1]; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x2876u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12FEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-36));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x1990u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _src = (sp > 0) ? stk[--sp] : 0u; for (int _k = 4 - 1; _k >= 0; _k--) stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(_src + (uint16_t)_k * 2u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (60)); }
    { st = call_sub_ostk(vm, 0x3B1Au, 0x2E5Au, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_3414(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 250u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 250u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    { vm->sp = (uint16_t)(vm->sp - 4u); for (uint8_t _ai = 0; _ai < 2u; _ai++) { vm38cd_wr16(vm, vm->ss, (uint16_t)(vm->sp + (uint16_t)_ai * 2u), 0u); stk[sp++] = 0u; } stk[sp++] = vm->sp; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)), _v); }
    stk[sp++] = 0x0005u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12B2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } if (_an >= 2 && _ca[0] == vm->sp && sp >= 2) { stk[sp - 2] = _ca[1]; stk[sp - 1] = _ca[1]; } }
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)_bo + (28))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12DEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { vm->sp = (uint16_t)(vm->sp - 4u); for (uint8_t _ai = 0; _ai < 2u; _ai++) { vm38cd_wr16(vm, vm->ss, (uint16_t)(vm->sp + (uint16_t)_ai * 2u), 0u); stk[sp++] = 0u; } stk[sp++] = vm->sp; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)), _v); }
    stk[sp++] = 0x000Au;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12B2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } if (_an >= 2 && _ca[0] == vm->sp && sp >= 2) { stk[sp - 2] = _ca[1]; stk[sp - 1] = _ca[1]; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x2876u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12FEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-36));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x1990u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _src = (sp > 0) ? stk[--sp] : 0u; for (int _k = 4 - 1; _k >= 0; _k--) stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(_src + (uint16_t)_k * 2u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (52)); }
    { st = call_sub_ostk(vm, 0x3B1Au, 0x2E5Au, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_41f0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 290u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 290u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x1916u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 0) ? sp : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x43FAu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_6bde(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 260u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 260u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x3418u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x0072u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x2876u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { uint16_t _hi = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), ((uint32_t)_hi << 16) | _lo); }
    stk[sp++] = 0x0006u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0004u;
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x308Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)_bo + (54))); }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6C28;
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)_bo + (-30))); }
    stk[sp++] = 0x000Eu;
L_6BFE: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0014u;
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9556u);
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x4C33u, 0x7DCAu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x6C2Fu: goto L_6C2F; case 0x6C34u: goto L_6C34; case 0x6C38u: goto L_6C38; case 0x6C3Eu: goto L_6C3E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x005Eu;
L_6C07: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x000Eu;
    stk[sp++] = 0x0006u;
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)_bo + (-30))); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x71C2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x7FFFu;
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 6) ? sp : 6; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x4A08u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x6C2Fu: goto L_6C2F; case 0x6C34u: goto L_6C34; case 0x6C38u: goto L_6C38; case 0x6C3Eu: goto L_6C3E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x005Eu;
L_6C15: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0026u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-32));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x007Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { uint16_t _hi = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), ((uint32_t)_hi << 16) | _lo); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x6C2Fu: goto L_6C2F; case 0x6C34u: goto L_6C34; case 0x6C38u: goto L_6C38; case 0x6C3Eu: goto L_6C3E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x000Eu;
    if (sp > 0) stk[sp] = stk[sp - 1], sp++;
L_6C20: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-32));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x007Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { st = call_sub_ostk(vm, 0x3B1Au, 0x2C82u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x6C2Fu: goto L_6C2F; case 0x6C34u: goto L_6C34; case 0x6C38u: goto L_6C38; case 0x6C3Eu: goto L_6C3E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    goto L_6C3E;
L_6C28: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)_bo + (-30))); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - 78u); }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x6C2Fu; goto L_6BFE; }
L_6C2F: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - 174u); }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x6C34u; goto L_6C07; }
L_6C34: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x000Eu;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x6C38u; goto L_6C15; }
L_6C38: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x005Eu;
    stk[sp++] = 0x000Eu;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x6C3Eu; goto L_6C20; }
L_6C3E: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)_bo + (54))); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { st = call_sub_ostk(vm, 0x3B1Au, 0x6B5Au, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

