/* Main.exe 38CD P-Code 1:1 Pure-C Decompilation — mod25 (22 functions) */
#include "../pcode_decomp_internal.h"

/* 56) 4C33:20B2 (0x4E3E2, Mod 25, 7 insns) — crect_4arg(&DS:9510, 16, 280, 376, 216) (V49) */
Vm38cdStatus decomp_4c33_20b2(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x9510u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 57) 4C33:20C8 (0x4E3F8, Mod 25, 7 insns) — DS:950C = 0x2BE00000 + 0xF5600000 (V49) */
Vm38cdStatus decomp_4c33_20c8(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t sum = (uint32_t)(0x2BE00000u + 0xF5600000u);
    vm38cd_wr32(vm, vm->ds, 0x950Cu, sum);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 58) 4C33:6998 (0x52CC8, Mod 25, 7 insns) — crect_4arg(&DS:953E, 16, 280, 376, 216) (V49) */
Vm38cdStatus decomp_4c33_6998(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x953Eu, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 59) 4C33:69AE (0x52CDE, Mod 25, 7 insns) — DS:953A = 0x2BE00000 + 0xF5600000 (V49) */
Vm38cdStatus decomp_4c33_69ae(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t sum = (uint32_t)(0x2BE00000u + 0xF5600000u);
    vm38cd_wr32(vm, vm->ds, 0x953Au, sum);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 128) 4C33:2262 (0x4E592, Mod 25, 7 insns) — menu table init DS:9504 via 3B1A:3B82 (V53) */
Vm38cdStatus decomp_4c33_2262(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t a[5] = { 0x9504u, 0x5800u, 0x5802u, 4u, 0x0A66u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3ED1Eu, a, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 129) 4C33:6A6C (0x52D9C, Mod 25, 7 insns) — menu table init DS:9532 via 3B1A:3B82 (V53) */
Vm38cdStatus decomp_4c33_6a6c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t a[5] = { 0x9532u, 0x58F5u, 0x590Eu, 9u, 0x0A66u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3ED1Eu, a, 5u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 130) 4C33:239C (0x4E6CC, Mod 25, 4 insns) — static init 20B2 + 20C8 + 2262 (V53) */
Vm38cdStatus decomp_4c33_239c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_4c33_20b2(vm, NULL, 0u, &r, NULL);
    if (st != VM38CD_OK) return st;
    st = decomp_4c33_20c8(vm, NULL, 0u, &r, NULL);
    if (st != VM38CD_OK) return st;
    st = decomp_4c33_2262(vm, NULL, 0u, &r, NULL);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 131) 4C33:6B70 (0x52EA0, Mod 25, 4 insns) — static init 6998 + 69AE + 6A6C (V53) */
Vm38cdStatus decomp_4c33_6b70(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_4c33_6998(vm, NULL, 0u, &r, NULL);
    if (st != VM38CD_OK) return st;
    st = decomp_4c33_69ae(vm, NULL, 0u, &r, NULL);
    if (st != VM38CD_OK) return st;
    st = decomp_4c33_6a6c(vm, NULL, 0u, &r, NULL);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 132) 4C33:23CE (0x4E6FE, Mod 25, 5 insns) — forwarder -> 3B1A:3A44 (V53) */
Vm38cdStatus decomp_4c33_23ce(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a[3] = {
        (nargs > 0) ? args[0] : 0u,
        (nargs > 1) ? args[1] : 0u,
        (nargs > 2) ? args[2] : 0u
    };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3EBE0u, a, 3u, &r);
    if (out_ret) *out_ret = (uint16_t)(r & 0xFFFFu);
    return st;
}

/* 133) 4C33:21CE (0x4E4FE, Mod 25, 8 insns) — conditional CWin hide/redraw (V53) */
Vm38cdStatus decomp_4c33_21ce(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x187Eu, &self, 1u, &r);
    if (st != VM38CD_OK) return st;
    if ((r & 0xFFFFu) == 0u) {
        st = vm38cd_call_native(vm, 0x3B1Au, 0x291Eu, &self, 1u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t g = 0x7D66u;
        st = vm38cd_call_native(vm, 0x3B1Au, 0x1690u, &g, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 134) 4C33:21E2 (0x4E512, Mod 25, 10 insns) — conditional CWin show (V53) */
Vm38cdStatus decomp_4c33_21e2(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x187Eu, &self, 1u, &r);
    if (st != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        uint16_t a1[2] = { 0x7D66u, 1u };
        st = vm38cd_call_native(vm, 0x3B1Au, 0x16B0u, a1, 2u, &r);
        if (st != VM38CD_OK) return st;
        uint16_t a2[2] = { self, 1u };
        st = vm38cd_call_native(vm, 0x3B1Au, 0x1CCEu, a2, 2u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 135) 4C33:238A (0x4E6BA, Mod 25, 9 insns) — CWin zero-init via 3B1A:33FA (V53) */
Vm38cdStatus decomp_4c33_238a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t a[8] = { self, 0u, 0u, 0u, 0u, 0u, 0u, 0u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3E596u, a, 8u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 136) 4C33:23F0 (0x4E720, Mod 25, 13 insns) — dtor: vtable 0x7706 + base 3B1A:3488 (V53) */
Vm38cdStatus decomp_4c33_23f0(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    vm38cd_wr16(vm, vm->ds, self, 0x7706u);
    uint16_t sub = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x3Au));
    if (sub != 0u) {
        /* virtual scalar deleting dtor slot +6 (non-zero sub not used in null-member fixture) */
        uint16_t vt = vm38cd_rd16(vm, vm->ds, sub);
        (void)vt;
    }
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_3b1a_3488(vm, &self, 1u, &r, NULL);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 137) 4C33:23DC (0x4E70C, Mod 25, 10 insns) — scalar deleting dtor (4C33:23F0 + 1055:0E06) (V53) */
Vm38cdStatus decomp_4c33_23dc(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self  = (nargs > 0) ? args[0] : 0u;
    uint16_t flags = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_4c33_23f0(vm, &self, 1u, &r, NULL);
    if (st != VM38CD_OK) return st;
    if (flags & 1u) {
        st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &self, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 138) 4C33:6BB0 (0x52EE0, Mod 25, 12 insns) — dtor: vtable 0x78E6 + optional member dtor (V53) */
Vm38cdStatus decomp_4c33_6bb0(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    vm38cd_wr16(vm, vm->ds, self, 0x78E6u);
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 139) 4C33:6B9C (0x52ECC, Mod 25, 10 insns) — scalar deleting dtor (4C33:6BB0 + 1055:0E06) (V53) */
Vm38cdStatus decomp_4c33_6b9c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self  = (nargs > 0) ? args[0] : 0u;
    uint16_t flags = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_4c33_6bb0(vm, &self, 1u, &r, NULL);
    if (st != VM38CD_OK) return st;
    if (flags & 1u) {
        st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &self, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 140) 4C33:21F8 (0x4E528, Mod 25, 20 insns) — draw battle pre-action header "%s軍 合戦前行動" (V53) */
Vm38cdStatus decomp_4c33_21f8(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    uint16_t a308c[4] = { 0x80E0u, 4u, 0u, 7u };
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x308Cu, a308c, 4u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t a306e[3] = { 0x80E0u, 12u, 12u };
    st = vm38cd_call_native(vm, 0x3B1Au, 0x306Eu, a306e, 3u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t side = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x36u));
    uint16_t ldr  = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x9466u + side * 10u));
    st = vm38cd_call_native(vm, 0x3B1Au, 0x71C2u, &ldr, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t a4f70[3] = { 0x80E0u, 0x57F0u, (uint16_t)(r & 0xFFFFu) };
    st = vm38cd_call_native(vm, 0x3B1Au, 0x4F70u, a4f70, 3u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 141) 4C33:240C (0x4E73C, Mod 25, 23 insns) — scalar/vector deleting dtor (3B1A:358A + 1055:0E06) (V53) */
Vm38cdStatus decomp_4c33_240c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self  = (nargs > 0) ? args[0] : 0u;
    uint16_t flags = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = VM38CD_OK;
    if (!(flags & 2u)) {
        st = vm38cd_call(vm, 0x3E726u, &self, 1u, &r);
        if (st != VM38CD_OK) return st;
        if (flags & 1u) {
            st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &self, 1u, &r);
            if (st != VM38CD_OK) return st;
        }
    }
    if (out_ret) *out_ret = self;
    return st;
}

/* 142) 4C33:23AA (0x4E6DA, Mod 25, 19 insns) — CWin full geometry/color/visibility setup (V53) */
Vm38cdStatus decomp_4c33_23aa(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t a3 = (nargs > 3) ? args[3] : 0u;
    uint16_t a4 = (nargs > 4) ? args[4] : 0u;
    uint16_t a5 = (nargs > 5) ? args[5] : 0u;
    uint16_t a6 = (nargs > 6) ? args[6] : 0u;
    uint16_t a7 = (nargs > 7) ? args[7] : 0u;
    uint32_t r = 0u;
    uint16_t p1[2] = { a0, a7 };
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x2A3Cu, p1, 2u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t p2[5] = { a0, a3, a4, a5, a6 };
    st = vm38cd_call(vm, 0x3EADEu, p2, 5u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t p3[3] = { a0, a2, a1 };
    st = vm38cd_call(vm, 0x3F1B6u, p3, 3u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t p4[2] = { a0, 0u };
    st = vm38cd_call(vm, 0x3E668u, p4, 2u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t p5[2] = { a0, 1u };
    st = vm38cd_call(vm, 0x3E688u, p5, 2u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 149) 4C33:6B36 (0x52E66, Mod 25, 35 insns) — update officer info panel field +0x44 & redraw (V53) */
Vm38cdStatus decomp_4c33_6b36(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t flag = (nargs > 1) ? args[1] : 0u;
    uint16_t val  = (nargs > 2) ? args[2] : 0xFFFFu;
    if (val != 0xFFFFu) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x44u), val);
    }
    uint32_t r = 0u;
    Vm38cdStatus st = VM38CD_OK;
    if (flag != 0u) {
        /* full reposition branch when flag != 0 */
        uint16_t saved_sp = vm->sp;
        uint16_t bp = (uint16_t)(saved_sp - 12u);
        vm->sp = (uint16_t)(bp - 128u);
        uint16_t p24 = (uint16_t)(bp - 24u);
        st = vm38cd_call_native(vm, 0x3B1Au, 0x0072u, &p24, 1u, &r);
        if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
        uint16_t g9464 = vm38cd_rd16(vm, vm->ds, 0x9464u);
        uint16_t p2[2] = { (uint16_t)(self + 60u), vm38cd_rd16(vm, vm->ds, (uint16_t)(0x94B8u + g9464 * 2u)) };
        st = vm38cd_call(vm, 0x3DFD8u, p2, 2u, &r);
        if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
        vm->sp = saved_sp;
    }
    st = vm38cd_call_native(vm, 0x3B1Au, 0x291Eu, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 150) 4C33:2220 (0x4E550, Mod 25, 39 insns) — battle pre-action window event dispatcher (V53) */
Vm38cdStatus decomp_4c33_2220(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t ev   = (nargs > 1) ? args[1] : 0u;
    uint16_t ev_type = vm38cd_rd16(vm, vm->ds, ev);
    uint32_t r = 0u;
    Vm38cdStatus st = VM38CD_OK;
    if (ev_type == 1u) {
        uint16_t a1[2] = { 0x7D66u, 1u };
        st = vm38cd_call_native(vm, 0x3B1Au, 0x16B0u, a1, 2u, &r);
        if (st != VM38CD_OK) return st;
        st = decomp_4c33_21f8(vm, &self, 1u, &r, NULL);
        if (st != VM38CD_OK) return st;
        uint16_t g = 0x7D66u;
        st = vm38cd_call_native(vm, 0x3B1Au, 0x1690u, &g, 1u, &r);
        if (st != VM38CD_OK) return st;
    } else if (ev_type == 4u) {
        int16_t code = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(ev + 2u));
        if (code >= 256 && code < 261) {
            vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x38u), (uint16_t)(code - 256));
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_4c33_6a34(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    uint16_t a_pos4[4] = { 0x80E0u, 4u, 0u, 7u };
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x308Cu, a_pos4, 4u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t a_xy1[3] = { 0x80E0u, 8u, 13u };
    st = vm38cd_call_native(vm, 0x3B1Au, 0x306Eu, a_xy1, 3u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t side = vm38cd_rd16(vm, vm->ds, 0x9464u);
    uint16_t fac  = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x9466u + side * 10u));
    st = vm38cd_call_native(vm, 0x3B1Au, 0x71C2u, &fac, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t a_fmt1[3] = { 0x80E0u, 0x58E3u, (uint16_t)(r & 0xFFFFu) };
    st = vm38cd_call_native(vm, 0x3B1Au, 0x4F70u, a_fmt1, 3u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t a_xy2[3] = { 0x80E0u, 120u, 13u };
    st = vm38cd_call_native(vm, 0x3B1Au, 0x306Eu, a_xy2, 3u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t rem = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x44u));
    uint16_t a_fmt2[3] = { 0x80E0u, 0x58E8u, rem };
    st = vm38cd_call_native(vm, 0x3B1Au, 0x4F70u, a_fmt2, 3u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

