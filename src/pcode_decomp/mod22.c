/* Main.exe 38CD P-Code 1:1 Pure-C Decompilation — mod22 (61 functions) */
#include "../pcode_decomp_internal.h"

/* 81) 3B1A:3552 (0x3E6F2, Mod 22, 3 insns) — return arg0 + 20 (V50) */
Vm38cdStatus decomp_3b1a_3552(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    if (out_ret) *out_ret = (uint16_t)(a0 + 20u);
    return VM38CD_OK;
}

/* 82) 3B1A:3B72 (0x3ED12, Mod 22, 4 insns) — return *(u16*)DS:(arg0+17) (V50) */
Vm38cdStatus decomp_3b1a_3b72(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    if (out_ret) *out_ret = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 17u));
    return VM38CD_OK;
}

/* 83) 3B1A:3022 (0x3E1C2, Mod 22, 5 insns) — set DS:80BA=arg2, DS:80BC=arg1 (V50) */
Vm38cdStatus decomp_3b1a_3022(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    vm38cd_wr16(vm, vm->ds, 0x80BAu, a2);
    vm38cd_wr16(vm, vm->ds, 0x80BCu, a1);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 94) 3B1A:0346 (0x3B4E6, Mod 22, 2 insns) — return 0 (V51) */
Vm38cdStatus decomp_3b1a_0346(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 95) 3B1A:37DE (0x3E97E, Mod 22, 2 insns) — return 1 (V51) */
Vm38cdStatus decomp_3b1a_37de(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

/* 96) 3B1A:3244 (0x3E3E4, Mod 22, 3 insns) — CWin dtor forwarder -> 3B1A:19E8 (V51) */
Vm38cdStatus decomp_3b1a_3244(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x19E8u, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 97) 3B1A:0094 (0x3B234, Mod 22, 7 insns) — crect_4arg(&DS:7D54, 16, 280, 376, 216) (V51) */
Vm38cdStatus decomp_3b1a_0094(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x7D54u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 98) 3B1A:675E (0x418FE, Mod 22, 7 insns) — crect_4arg(&DS:8E46, 16, 280, 376, 216) (V51) */
Vm38cdStatus decomp_3b1a_675e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x8E46u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 99) 3B1A:677E (0x4191E, Mod 22, 7 insns) — crect_4arg(&DS:8E4E, 16, 280, 376, 216) (V51) */
Vm38cdStatus decomp_3b1a_677e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x8E4Eu, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 100) 3B1A:4218 (0x3F3B8, Mod 22, 8 insns) — return (*(u8*)(arg0+0x11) & 2) ? 1 : 0 (V51) */
Vm38cdStatus decomp_3b1a_4218(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    uint8_t  v   = vm38cd_rd8(vm, vm->ds, (uint16_t)(obj + 0x11u));
    if (out_ret) *out_ret = (v & 2u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 101) 3B1A:4228 (0x3F3C8, Mod 22, 8 insns) — return (*(u8*)(arg0+0x11) & 1) ? 1 : 0 (V51) */
Vm38cdStatus decomp_3b1a_4228(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    uint8_t  v   = vm38cd_rd8(vm, vm->ds, (uint16_t)(obj + 0x11u));
    if (out_ret) *out_ret = (v & 1u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 102) 3B1A:4238 (0x3F3D8, Mod 22, 8 insns) — return (*(u8*)(arg0+0x11) & 2) ? 1 : 0 (V51) */
Vm38cdStatus decomp_3b1a_4238(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    uint8_t  v   = vm38cd_rd8(vm, vm->ds, (uint16_t)(obj + 0x11u));
    if (out_ret) *out_ret = (v & 2u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 103) 3B1A:3964 (0x3EB04, Mod 22, 9 insns) — return (*(u16*)(arg0+19) & 1) ? 1 : 0 (V51) */
Vm38cdStatus decomp_3b1a_3964(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    uint16_t v   = vm38cd_rd16(vm, vm->ds, (uint16_t)(obj + 19u));
    if (out_ret) *out_ret = (v & 1u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 278..280) mod22 CRect forwarders */
Vm38cdStatus decomp_3b1a_04ae(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void0_fwd_helper(vm, 0x3B234u, out_ret); }

Vm38cdStatus decomp_3b1a_6774(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void0_fwd_helper(vm, 0x418FEu, out_ret); }

Vm38cdStatus decomp_3b1a_6f36(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void0_fwd_helper(vm, 0x4191Eu, out_ret); }

/* 281..291) mod22 dtor forwarders */
Vm38cdStatus decomp_3b1a_31ac(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x3E3D8u, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3238(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x3E3E4u, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3468(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x3E628u, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_37d2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x3E3E4u, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_37fc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x16082u, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3be8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x16F78u, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3bf4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x16F78u, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3c74(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x16F78u, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3c80(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x16F78u, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3d0a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x16F78u, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3d16(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x16F78u, args, nargs, out_ret); }

/* 292) 3B1A:3B7E (0x3ED1E, Mod 22, 10 insns) — MenuTable/CRect 4-word ctor */
Vm38cdStatus decomp_3b1a_3b7e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t a1   = (nargs > 1) ? args[1] : 0u;
    uint16_t a2   = (nargs > 2) ? args[2] : 0u;
    uint16_t a3   = (nargs > 3) ? args[3] : 0u;
    uint16_t a4   = (nargs > 4) ? args[4] : 0u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)(self + 0u), a4);
    vm38cd_wr16(vm, vm->ss, (uint16_t)(self + 2u), a3);
    vm38cd_wr16(vm, vm->ss, (uint16_t)(self + 4u), a2);
    vm38cd_wr16(vm, vm->ss, (uint16_t)(self + 6u), a1);
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 293) 3B1A:3458 (0x3E5F8, Mod 22, 6 insns) — CWin ctor (3B1A:350C + vtable 0x62D6) */
Vm38cdStatus decomp_3b1a_3458(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3E6A8u, &self, 1u, &r);
    if (st != VM38CD_OK) return st;
    vm38cd_wr16(vm, vm->ss, self, 0x62D6u);
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 294) 3B1A:322A (0x3E3CA, Mod 22, 5 insns) — CWin ctor (3B1A:2E3C(self, -1)) */
Vm38cdStatus decomp_3b1a_322a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t ca[2] = { self, 0xFFFFu };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3DFD8u, ca, 2u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 295..302) mod22 scalar deleting destructors */
Vm38cdStatus decomp_3b1a_32b2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x3E3E4u, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_33b6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x129A8u, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3444(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x12ECEu, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_37e8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x3E99Cu, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_39e0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x3EBD4u, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3c00(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x3EDD4u, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3c14(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x3EDC8u, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3c8c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x3EE60u, args, nargs, out_ret); }

/* 308..309) mod22 3B1A:32F2 dtor forwarders */
Vm38cdStatus decomp_3b1a_32da(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x3E492u, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_33de(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_dtor_fwd_helper(vm, 0x3E492u, args, nargs, out_ret); }

/* 310..316) mod22 scalar deleting destructors */
Vm38cdStatus decomp_3b1a_32c6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x3E486u, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_33ca(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x3E57Eu, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_355e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x3E732u, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3cf6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x3EEAAu, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3d6e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x19136u, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3d82(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x192B6u, args, nargs, out_ret); }

Vm38cdStatus decomp_3b1a_3d96(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)ud; return decomp_scalar_dtor_helper(vm, 0x1956Cu, args, nargs, out_ret); }

/* 317) 3B1A:3976 (0x3EB16, Mod 22, 9 insns) — (*(u16*)(self+19) & 2) ? 1 : 0 */
Vm38cdStatus decomp_3b1a_3976(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t v = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 19u));
    if (out_ret) *out_ret = (v & 2u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 318) 3B1A:3954 (0x3EAF4, Mod 22, 7 insns) — 3B1A:3A40(self, arg1 - 1, arg2 - 1) */
Vm38cdStatus decomp_3b1a_3954(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t a1   = (nargs > 1) ? (uint16_t)(args[1] - 1u) : 0xFFFFu;
    uint16_t a2   = (nargs > 2) ? (uint16_t)(args[2] - 1u) : 0xFFFFu;
    uint16_t ca[3] = { self, a1, a2 };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3EBE0u, ca, 3u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 319) 3B1A:011E (0x3B2BE, Mod 22, 9 insns) — DS:9389 & 4 flag check (void no-op) */
Vm38cdStatus decomp_3b1a_011e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 320) 3B1A:39F4 (0x3EB94, Mod 22, 11 insns) — MI CWin ctor (6794, 3508, vtables 0x6616/0x661A) */
Vm38cdStatus decomp_3b1a_39f4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x41934u, &self, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t sub = (uint16_t)(self + 38u);
    st = vm38cd_call(vm, 0x3E6A8u, &sub, 1u, &r);
    if (st != VM38CD_OK) return st;
    vm38cd_wr16(vm, vm->ss, self, 0x6616u);
    vm38cd_wr16(vm, vm->ss, sub,  0x661Au);
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 321) 3B1A:3A62 (0x3EC02, Mod 22, 12 insns) — MI scalar deleting dtor (self - 38) */
Vm38cdStatus decomp_3b1a_3a62(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self  = (nargs > 0) ? args[0] : 0u;
    uint16_t flags = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3EBAEu, &self, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t base = (uint16_t)(self - 38u);
    if (flags & 1u) {
        st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &base, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = base;
    return VM38CD_OK;
}

/* 323) 3B1A:2C96 (0x3DE36, Mod 22, 13 insns) — CPoint operator!= */
Vm38cdStatus decomp_3b1a_2c96(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)ud;
    uint16_t x1 = (nargs > 0) ? args[0] : 0u;
    uint16_t y1 = (nargs > 1) ? args[1] : 0u;
    uint16_t x2 = (nargs > 2) ? args[2] : 0u;
    uint16_t y2 = (nargs > 3) ? args[3] : 0u;
    if (out_ret) *out_ret = (x1 != x2 || y1 != y2) ? 1u : 0u;
    return VM38CD_OK;
}

/* 323) 3B1A:2E38 (0x3DFD8, Mod 22, 17 insns) — set CWin clan/rank slot clamped <= 3 */
Vm38cdStatus decomp_3b1a_2e38(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t arg1 = (nargs > 1) ? args[1] : 0xFFFFu;
    uint16_t val = 3u;
    if (arg1 != 0xFFFFu) {
        uint16_t v = call_w16_1(vm, 0x43B3u, 0x1874u, arg1);
        if ((int16_t)v < 3) {
            val = call_w16_1(vm, 0x43B3u, 0x1874u, arg1);
        }
    }
    vm38cd_wr16(vm, vm->ss, self, val);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_2c36(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 264u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 264u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    goto L_2C3C;
L_2AF7: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-50));
    stk[sp++] = (uint16_t)((int)vm->bp + (-70));
    stk[sp++] = 0xDD1Cu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x26E8u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2B77u: goto L_2B77; case 0x2B8Fu: goto L_2B8F; case 0x2BA0u: goto L_2BA0; case 0x2BA9u: goto L_2BA9; case 0x2BABu: goto L_2BAB; case 0x2BADu: goto L_2BAD; case 0x2BB1u: goto L_2BB1; case 0x2BBAu: goto L_2BBA; case 0x2C40u: goto L_2C40; case 0x2C5Bu: goto L_2C5B; case 0x2C6Eu: goto L_2C6E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0000u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-74));
    { st = call_sub_ostk(vm, 0x3B1Au, 0x7115u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0xA37Cu;
    { st = call_sub_ostk(vm, 0x3B1Au, 0xA915u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0xA37Cu;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x0015u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x000Fu;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0xA37Cu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x1055u, 0x2982u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_2B11: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)_bo + (28))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x17A8u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _src = (sp > 0) ? stk[--sp] : 0u; for (int _k = 4 - 1; _k >= 0; _k--) stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(_src + (uint16_t)_k * 2u)); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-78));
    { st = call_sub_ostk(vm, 0x3B1Au, 0x6E8Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2B77u: goto L_2B77; case 0x2B8Fu: goto L_2B8F; case 0x2BA0u: goto L_2BA0; case 0x2BA9u: goto L_2BA9; case 0x2BABu: goto L_2BAB; case 0x2BADu: goto L_2BAD; case 0x2BB1u: goto L_2BB1; case 0x2BBAu: goto L_2BBA; case 0x2C40u: goto L_2C40; case 0x2C5Bu: goto L_2C5B; case 0x2C6Eu: goto L_2C6E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-36));
    stk[sp++] = 0x0008u;
    { uint16_t _cnt = (sp > 0) ? stk[--sp] : 0u, _dst = (sp > 0) ? stk[--sp] : 0u, _src = (sp > 0) ? stk[--sp] : 0u; uint32_t _sl = ((uint32_t)vm->ss << 4) + _src, _dl = ((uint32_t)vm->ss << 4) + _dst; if (_sl + _cnt <= VM38CD_RAM_SIZE && _dl + _cnt <= VM38CD_RAM_SIZE && _cnt > 0u) memmove(vm->ram + _dl, vm->ram + _sl, _cnt); }
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)_bo + (52))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { uint16_t _hi = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-48)), ((uint32_t)_hi << 16) | _lo); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x32EAu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_2B28: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { vm->sp = (uint16_t)(vm->sp - 4u); for (uint8_t _ai = 0; _ai < 2u; _ai++) { vm38cd_wr16(vm, vm->ss, (uint16_t)(vm->sp + (uint16_t)_ai * 2u), 0u); stk[sp++] = 0u; } stk[sp++] = vm->sp; }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2B77u: goto L_2B77; case 0x2B8Fu: goto L_2B8F; case 0x2BA0u: goto L_2BA0; case 0x2BA9u: goto L_2BA9; case 0x2BABu: goto L_2BAB; case 0x2BADu: goto L_2BAD; case 0x2BB1u: goto L_2BB1; case 0x2BBAu: goto L_2BBA; case 0x2C40u: goto L_2C40; case 0x2C5Bu: goto L_2C5B; case 0x2C6Eu: goto L_2C6E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-68));
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-68)));
    { st = call_sub_ostk(vm, 0x3B1Au, 0xDC15u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)_bo + (56))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-78));
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5AA4u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-74));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12C6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { uint16_t _hi = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-44)), ((uint32_t)_hi << 16) | _lo); }
    { uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-40))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)_bo + (28))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-48));
    { uint16_t _src = (sp > 0) ? stk[--sp] : 0u; for (int _k = 4 - 1; _k >= 0; _k--) stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(_src + (uint16_t)_k * 2u)); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-94));
    { st = call_sub_ostk(vm, 0x3B1Au, 0x6B04u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _src = (sp > 0) ? stk[--sp] : 0u; for (int _k = 4 - 1; _k >= 0; _k--) stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(_src + (uint16_t)_k * 2u)); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-86));
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x308Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _src = (sp > 0) ? stk[--sp] : 0u; for (int _k = 4 - 1; _k >= 0; _k--) stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(_src + (uint16_t)_k * 2u)); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-66));
L_2B5B: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _src = (sp > 0) ? stk[--sp] : 0u; for (int _k = 4 - 1; _k >= 0; _k--) stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(_src + (uint16_t)_k * 2u)); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-78));
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2B77u: goto L_2B77; case 0x2B8Fu: goto L_2B8F; case 0x2BA0u: goto L_2BA0; case 0x2BA9u: goto L_2BA9; case 0x2BABu: goto L_2BAB; case 0x2BADu: goto L_2BAD; case 0x2BB1u: goto L_2BB1; case 0x2BBAu: goto L_2BBA; case 0x2C40u: goto L_2C40; case 0x2C5Bu: goto L_2C5B; case 0x2C6Eu: goto L_2C6E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x381Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_2B63: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _src = (sp > 0) ? stk[--sp] : 0u; for (int _k = 4 - 1; _k >= 0; _k--) stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(_src + (uint16_t)_k * 2u)); }
    stk[sp++] = 0xDD1Cu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x348Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2B77u: goto L_2B77; case 0x2B8Fu: goto L_2B8F; case 0x2BA0u: goto L_2BA0; case 0x2BA9u: goto L_2BA9; case 0x2BABu: goto L_2BAB; case 0x2BADu: goto L_2BAD; case 0x2BB1u: goto L_2BB1; case 0x2BBAu: goto L_2BBA; case 0x2C40u: goto L_2C40; case 0x2C5Bu: goto L_2C5B; case 0x2C6Eu: goto L_2C6E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0xDD1Cu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x0D70u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-78));
    stk[sp++] = (uint16_t)((int)vm->bp + (-36));
    { st = call_sub_ostk(vm, 0x3B1Au, 0x6D88u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0xA37Cu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x0D70u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0xDD1Cu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12B2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } if (_an >= 2 && _ca[0] == vm->sp && sp >= 2) { stk[sp - 2] = _ca[1]; stk[sp - 1] = _ca[1]; } }
L_2B74: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { if (_lrsp < 32) _lret[_lrsp++] = 0x2B77u; goto L_2AF7; }
L_2B77: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-50)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2BA7;
    { uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-40))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x7452u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { st = call_sub_ostk(vm, 0x544Fu, 0x0BDCu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2BA5;
L_2B85: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0xDD1Cu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x0D70u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-86));
    { uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-36));
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2B77u: goto L_2B77; case 0x2B8Fu: goto L_2B8F; case 0x2BA0u: goto L_2BA0; case 0x2BA9u: goto L_2BA9; case 0x2BABu: goto L_2BAB; case 0x2BADu: goto L_2BAD; case 0x2BB1u: goto L_2BB1; case 0x2BBAu: goto L_2BBA; case 0x2C40u: goto L_2C40; case 0x2C5Bu: goto L_2C5B; case 0x2C6Eu: goto L_2C6E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x2B8Fu; goto L_2B5B; }
L_2B8F: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { st = call_sub_ostk(vm, 0x3B1Au, 0x6E8Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x3B1Au, 0x6D88u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0xA37Cu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x0D70u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2B77u: goto L_2B77; case 0x2B8Fu: goto L_2B8F; case 0x2BA0u: goto L_2BA0; case 0x2BA9u: goto L_2BA9; case 0x2BABu: goto L_2BAB; case 0x2BADu: goto L_2BAD; case 0x2BB1u: goto L_2BB1; case 0x2BBAu: goto L_2BBA; case 0x2C40u: goto L_2C40; case 0x2C5Bu: goto L_2C5B; case 0x2C6Eu: goto L_2C6E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-86));
    { uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-36));
L_2B98: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _src = (sp > 0) ? stk[--sp] : 0u; for (int _k = 4 - 1; _k >= 0; _k--) stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(_src + (uint16_t)_k * 2u)); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-78));
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2B77u: goto L_2B77; case 0x2B8Fu: goto L_2B8F; case 0x2BA0u: goto L_2BA0; case 0x2BA9u: goto L_2BA9; case 0x2BABu: goto L_2BAB; case 0x2BADu: goto L_2BAD; case 0x2BB1u: goto L_2BB1; case 0x2BBAu: goto L_2BBA; case 0x2C40u: goto L_2C40; case 0x2C5Bu: goto L_2C5B; case 0x2C6Eu: goto L_2C6E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x2BA0u; goto L_2B8F; }
L_2BA0: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xDD1Cu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12B2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } if (_an >= 2 && _ca[0] == vm->sp && sp >= 2) { stk[sp - 2] = _ca[1]; stk[sp - 1] = _ca[1]; } }
    { uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { uint16_t _hi = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), ((uint32_t)_hi << 16) | _lo); }
L_2BA5: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_2B74;
L_2BA7: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x2BA9u; goto L_2B85; }
L_2BA9: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x2BABu; goto L_2B98; }
L_2BAB: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x2BADu; goto L_2B8F; }
L_2BAD: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-66));
    { if (_lrsp < 32) _lret[_lrsp++] = 0x2BB1u; goto L_2B63; }
L_2BB1: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_2BB8;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-68)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_2BEB;
L_2BB8: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x2BBAu; goto L_2B11; }
L_2BBA: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-58));
    stk[sp++] = 0x0008u;
    { uint16_t _cnt = (sp > 0) ? stk[--sp] : 0u, _dst = (sp > 0) ? stk[--sp] : 0u, _src = (sp > 0) ? stk[--sp] : 0u; uint32_t _sl = ((uint32_t)vm->ss << 4) + _src, _dl = ((uint32_t)vm->ss << 4) + _dst; if (_sl + _cnt <= VM38CD_RAM_SIZE && _dl + _cnt <= VM38CD_RAM_SIZE && _cnt > 0u) memmove(vm->ram + _dl, vm->ram + _sl, _cnt); }
    { uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (28)); }
    { st = call_sub_ostk(vm, 0x3B1Au, 0x2915u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 0u), _v); }
    stk[sp++] = 0xF002u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 2u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x3B1Au, 0x1A28u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 2u)); }
    stk[sp++] = 0xF002u;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a != (int16_t)_b); } if (_tk) goto L_2BEB; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-58));
    { uint16_t _src = (sp > 0) ? stk[--sp] : 0u; for (int _k = 4 - 1; _k >= 0; _k--) stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(_src + (uint16_t)_k * 2u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0xDD1Cu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x1A1Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0xDD1Cu;
    { st = call_sub_ostk(vm, 0x0000u, 0x0000u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 0u), _v); }
    stk[sp++] = 0xFFFFu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 2u), _v); }
L_2BEB: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xDD1Cu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12B2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } if (_an >= 2 && _ca[0] == vm->sp && sp >= 2) { stk[sp - 2] = _ca[1]; stk[sp - 1] = _ca[1]; } }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
L_2C3C: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x2876u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x2C40u; goto L_2B28; }
L_2C40: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _v); }
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12B2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } if (_an >= 2 && _ca[0] == vm->sp && sp >= 2) { stk[sp - 2] = _ca[1]; stk[sp - 1] = _ca[1]; } }
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)_bo + (56))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-30));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12DEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12FEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)_bo + (52))); }
L_2C4D: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a < (uint32_t)cmp_b) : (cmp_a < cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a < (int16_t)_b); } if (_tk) goto L_2C54; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    goto L_2C56;
L_2C54: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
L_2C56: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2B77u: goto L_2B77; case 0x2B8Fu: goto L_2B8F; case 0x2BA0u: goto L_2BA0; case 0x2BA9u: goto L_2BA9; case 0x2BABu: goto L_2BAB; case 0x2BADu: goto L_2BAD; case 0x2BB1u: goto L_2BB1; case 0x2BBAu: goto L_2BBA; case 0x2C40u: goto L_2C40; case 0x2C5Bu: goto L_2C5B; case 0x2C6Eu: goto L_2C6E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a > (uint32_t)cmp_b) : (cmp_a > cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a > (int16_t)_b); } if (_tk) goto L_2C5C; }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x2C5Bu; goto L_2C4D; }
L_2C5B: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_2C5E;
L_2C5C: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)_bo + (52))); }
L_2C5E: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)_bo + (54))); }
L_2C60: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 2u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a < (uint32_t)cmp_b) : (cmp_a < cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a < (int16_t)_b); } if (_tk) goto L_2C67; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    goto L_2C69;
L_2C67: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 2u)); }
L_2C69: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2B77u: goto L_2B77; case 0x2B8Fu: goto L_2B8F; case 0x2BA0u: goto L_2BA0; case 0x2BA9u: goto L_2BA9; case 0x2BABu: goto L_2BAB; case 0x2BADu: goto L_2BAD; case 0x2BB1u: goto L_2BB1; case 0x2BBAu: goto L_2BBA; case 0x2C40u: goto L_2C40; case 0x2C5Bu: goto L_2C5B; case 0x2C6Eu: goto L_2C6E; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a > (uint32_t)cmp_b) : (cmp_a > cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a > (int16_t)_b); } if (_tk) goto L_2C6F; }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x2C6Eu; goto L_2C60; }
L_2C6E: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_2C71;
L_2C6F: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)_bo + (54))); }
L_2C71: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x007Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { uint16_t _hi = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr32(vm, vm->ss, (uint16_t)((int)_bo + (28)), ((uint32_t)_hi << 16) | _lo); }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_2cae(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 220u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 220u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    { uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (16))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12DEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (16))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (12))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12DEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x1916u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_2fba(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 202u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 202u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    { vm->sp = (uint16_t)(vm->sp - 4u); for (uint8_t _ai = 0; _ai < 2u; _ai++) { vm38cd_wr16(vm, vm->ss, (uint16_t)(vm->sp + (uint16_t)_ai * 2u), 0u); stk[sp++] = 0u; } stk[sp++] = vm->sp; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _v); }
    stk[sp++] = 0x0006u;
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
L_2FD2: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm->ss;
    stk[sp++] = 0x00A4u;
    stk[sp++] = 0x0010u;
    stk[sp++] = 0x0006u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - 6u); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2FE1u: goto L_2FE1; case 0x2FF3u: goto L_2FF3; case 0x3004u: goto L_3004; case 0x3008u: goto L_3008; case 0x300Cu: goto L_300C; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0006u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x2DEAu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x2FE1u; goto L_2FD2; }
L_2FE1: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x0006u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x2DEAu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_2FE4: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm->ss;
    stk[sp++] = 0x00D4u;
    stk[sp++] = 0x0010u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - 6u); }
    stk[sp++] = 0x0006u;
    if (sp > 0) stk[sp] = stk[sp - 1], sp++;
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2FE1u: goto L_2FE1; case 0x2FF3u: goto L_2FF3; case 0x3004u: goto L_3004; case 0x3008u: goto L_3008; case 0x300Cu: goto L_300C; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0000u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x2E14u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { if (_lrsp < 32) _lret[_lrsp++] = 0x2FF3u; goto L_2FE4; }
L_2FF3: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { st = call_sub_ostk(vm, 0x3B1Au, 0x2E14u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    if (sp > 0) stk[sp] = stk[sp - 1], sp++;
L_2FF7: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0006u;
    if (sp > 0) stk[sp] = stk[sp - 1], sp++;
    stk[sp++] = 0x0000u;
    if (sp > 0) stk[sp] = stk[sp - 1], sp++;
    stk[sp++] = vm->ss;
    stk[sp++] = 0x008Cu;
    stk[sp++] = 0x80E0u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x3042u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x2FE1u: goto L_2FE1; case 0x2FF3u: goto L_2FF3; case 0x3004u: goto L_3004; case 0x3008u: goto L_3008; case 0x300Cu: goto L_300C; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0x0000u;
    { if (_lrsp < 32) _lret[_lrsp++] = 0x3004u; goto L_2FF7; }
L_3004: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { if (_lrsp < 32) _lret[_lrsp++] = 0x3008u; goto L_2FF7; }
L_3008: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { if (_lrsp < 32) _lret[_lrsp++] = 0x300Cu; goto L_2FF7; }
L_300C: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_68e8(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    stk[sp++] = 0x0008u;
    { uint16_t _cnt = (sp > 0) ? stk[--sp] : 0u, _dst = (sp > 0) ? stk[--sp] : 0u, _src = (sp > 0) ? stk[--sp] : 0u; uint32_t _sl = ((uint32_t)vm->ss << 4) + _src, _dl = ((uint32_t)vm->ss << 4) + _dst; if (_sl + _cnt <= VM38CD_RAM_SIZE && _dl + _cnt <= VM38CD_RAM_SIZE && _cnt > 0u) memmove(vm->ram + _dl, vm->ram + _sl, _cnt); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-44));
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x43A4u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, (uint16_t)(_p + 4u)); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-36));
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
    { uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)_bo + (2))); }
    stk[sp++] = 0x7FFFu;
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x35C6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x3B32u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_6f40(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 276u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 276u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    { vm->sp = (uint16_t)(vm->sp - 4u); for (uint8_t _ai = 0; _ai < 2u; _ai++) { vm38cd_wr16(vm, vm->ss, (uint16_t)(vm->sp + (uint16_t)_ai * 2u), 0u); stk[sp++] = 0u; } stk[sp++] = vm->sp; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12B2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } if (_an >= 2 && _ca[0] == vm->sp && sp >= 2) { stk[sp - 2] = _ca[1]; stk[sp - 1] = _ca[1]; } }
    { uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x131Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6F67;
    { vm->sp = (uint16_t)(vm->sp - 4u); for (uint8_t _ai = 0; _ai < 2u; _ai++) { vm38cd_wr16(vm, vm->ss, (uint16_t)(vm->sp + (uint16_t)_ai * 2u), 0u); stk[sp++] = 0u; } stk[sp++] = vm->sp; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
    stk[sp++] = 0x0002u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12B2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } if (_an >= 2 && _ca[0] == vm->sp && sp >= 2) { stk[sp - 2] = _ca[1]; stk[sp - 1] = _ca[1]; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-34));
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x43A4u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, (uint16_t)(_p + 4u)); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-26));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x18B2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { uint16_t _hi = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, (uint16_t)(vm->bp + 0x0008u), ((uint32_t)_hi << 16) | _lo); }
L_6F67: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { vm->sp = (uint16_t)(vm->sp - 4u); for (uint8_t _ai = 0; _ai < 2u; _ai++) { vm38cd_wr16(vm, vm->ss, (uint16_t)(vm->sp + (uint16_t)_ai * 2u), 0u); stk[sp++] = 0u; } stk[sp++] = vm->sp; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), _v); }
    stk[sp++] = 0x0002u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12B2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } if (_an >= 2 && _ca[0] == vm->sp && sp >= 2) { stk[sp - 2] = _ca[1]; stk[sp - 1] = _ca[1]; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x2876u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x18B2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12FEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x3B1Au, 0x2C3Au, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_6a7c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = (uint16_t)((int)vm->bp + (-34));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x17A8u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (12))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    if (sp > 0) sp--;
    { vm->sp = (uint16_t)(vm->sp - 4u); for (uint8_t _ai = 0; _ai < 2u; _ai++) { vm38cd_wr16(vm, vm->ss, (uint16_t)(vm->sp + (uint16_t)_ai * 2u), 0u); stk[sp++] = 0u; } stk[sp++] = vm->sp; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12B2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } if (_an >= 2 && _ca[0] == vm->sp && sp >= 2) { stk[sp - 2] = _ca[1]; stk[sp - 1] = _ca[1]; } }
    { uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x131Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6AA5;
    stk[sp++] = 0x0140u;
    stk[sp++] = 0x00C8u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x007Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { uint16_t _hi = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, (uint16_t)(vm->bp + 0x0008u), ((uint32_t)_hi << 16) | _lo); }
    goto L_6AB3;
L_6AA5: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x12B2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; uint32_t _v = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x131Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6AB3;
    stk[sp++] = (uint16_t)((int)vm->bp + (8));
    stk[sp++] = (uint16_t)((int)vm->bp + (-26));
    stk[sp++] = (uint16_t)((int)vm->bp + (-36));
    stk[sp++] = 0x7D66u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x2746u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_6AB3: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint32_t _v = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)_v; stk[sp++] = (uint16_t)(_v >> 16); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + 38u); }
    { st = call_sub_ostk(vm, 0x3B1Au, 0x6F44u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + 38u); }
    if (sp > 0) sp--;
L_6ABE: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-30));
    stk[sp++] = (uint16_t)((int)vm->bp + (-26));
    stk[sp++] = (uint16_t)((int)vm->bp + (-36));
    stk[sp++] = 0x7D66u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x26E8u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6AC7;
    goto L_6ABE;
L_6AC7: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x00FFu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 100u), _v); }
L_6ACC: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 100u)); }
    stk[sp++] = 0x00FFu;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a != (int16_t)_b); } if (_tk) goto L_6AD7; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-34));
    stk[sp++] = 0x7D66u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x0EFCu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_6ACC;
L_6AD7: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + 38u); }
    if (sp > 0) sp--;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 100u)); }
    { if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

/* mod22 3B1A:353C (0x3E6DC) insns=8 */

Vm38cdStatus decomp_3b1a_353c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    if (sp > 0) sp--; /* CALL_VIRTUAL */
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + 20u); }
    stk[sp++] = 0x7FFFu;
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x35C6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u);
    vm->sp = _saved_sp; vm->bp = _saved_bp;
    return VM38CD_OK;
}

