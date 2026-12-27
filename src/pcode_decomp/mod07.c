/* Main.exe 38CD P-Code 1:1 Pure-C Decompilation — mod07 (57 functions) */
#include "../pcode_decomp_internal.h"

/* 64) 2078:1E18 (0x22598, Mod 7, 7 insns) — crect_4arg(&DS:91FA, 16, 280, 376, 216) (V50) */
Vm38cdStatus decomp_2078_1e18(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x91FAu, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 65) 2078:54F0 (0x25C70, Mod 7, 7 insns) — crect_4arg(&DS:9238, 16, 280, 376, 216) (V50) */
Vm38cdStatus decomp_2078_54f0(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x9238u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 66) 2078:5E9C (0x2661C, Mod 7, 7 insns) — crect_4arg(&DS:924E, 16, 280, 376, 216) (V50) */
Vm38cdStatus decomp_2078_5e9c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x924Eu, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 324..328) mod07_seg2078 (+5 -> 9/96) */
Vm38cdStatus decomp_2078_1e0e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x221BEu, out_ret); }

Vm38cdStatus decomp_2078_54e6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x24EB0u, out_ret); }

Vm38cdStatus decomp_2078_5e92(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x2603Cu, out_ret); }

Vm38cdStatus decomp_2078_7408(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x27538u, out_ret); }

Vm38cdStatus decomp_2078_7412(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x927Eu, out_ret); }

/* 543) 2078:4694 (0x24E14, Mod 7, 14 insns): recalc AP for all 81 active units */
Vm38cdStatus decomp_2078_4694(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)args; (void)nargs; (void)user;
    uint32_t r = 0u;
    Vm38cdStatus st;
    for (uint16_t i = 0u; (int16_t)i < 81; i++) {
        if ((st = call_sub(vm, 0x43B3u, 0x3D48u, &i, 1, &r)) != VM38CD_OK) return st;
        if ((uint16_t)r != 0u) {
            if ((st = call_sub(vm, 0x2078u, 0x4660u, &i, 1, &r)) != VM38CD_OK) return st;
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 544) 2078:43FA (0x24B7A, Mod 7, 16 insns): officer avg of 3 stats < 50 */
Vm38cdStatus decomp_2078_43fa(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t o = (nargs > 0) ? args[0] : 0u;
    uint32_t r1 = 0u, r2 = 0u, r3 = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x072Au, &o, 1, &r1)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x0D12u, &o, 1, &r2)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x07D8u, &o, 1, &r3)) != VM38CD_OK) return st;
    uint16_t sum = (uint16_t)((uint16_t)r1 + (uint16_t)r2 + (uint16_t)r3);
    uint16_t avg = (uint16_t)(sum / 3u);
    if (out_ret) *out_ret = ((int16_t)avg < 50) ? 1u : 0u;
    return VM38CD_OK;
}

/* 545) 2078:513A (0x258BA, Mod 7, 16 insns): CWin header draw (30DC, 308C, 4A08) */
Vm38cdStatus decomp_2078_513a(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x3B1Au, 0x30DCu, &self, 1, &r)) != VM38CD_OK) return st;
    uint16_t a308c[4] = { 0x80E0u, 4u, 0u, 7u };
    if ((st = call_sub(vm, 0x3B1Au, 0x308Cu, a308c, 4, &r)) != VM38CD_OK) return st;
    uint16_t f48 = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x48u));
    uint16_t a4a08[6] = { 0x80E0u, 0x7FFFu, f48, 7u, 12u, 8u };
    if ((st = call_sub(vm, 0x3B1Au, 0x4A08u, a4a08, 6, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 546) 2078:5C08 (0x26388, Mod 7, 16 insns): officer mentor/master clan mismatch */
Vm38cdStatus decomp_2078_5c08(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t o = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x3B1Au, 0x7E9Au, &o, 1, &r)) != VM38CD_OK) return st;
    uint16_t v22 = (uint16_t)r;
    if (v22 == 0xFFFFu) { if (out_ret) *out_ret = 1u; return VM38CD_OK; }
    uint32_t c1 = 0u, c2 = 0u;
    if ((st = call_sub(vm, 0x43B3u, 0x1092u, &o, 1, &c1)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x1092u, &v22, 1, &c2)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)c1 != (uint16_t)c2) ? 1u : 0u;
    return VM38CD_OK;
}

/* 547) 2078:4A0E (0x2518E, Mod 7, 17 insns): unit has any officer with 43B3:1336 != 0 */
Vm38cdStatus decomp_2078_4a0e(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t u = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x35E4u, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t o = (uint16_t)r;
    while (o != 0xFFFFu) {
        if ((st = call_sub(vm, 0x43B3u, 0x1336u, &o, 1, &r)) != VM38CD_OK) return st;
        if ((uint16_t)r != 0u) { if (out_ret) *out_ret = 1u; return VM38CD_OK; }
        if ((st = call_sub(vm, 0x3B1Au, 0x750Au, &o, 1, &r)) != VM38CD_OK) return st;
        o = (uint16_t)r;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 548) 2078:5362 (0x25AE2, Mod 7, 17 insns): CWin string draw (30DC, 306E, 308C, 49A0) */
Vm38cdStatus decomp_2078_5362(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x3B1Au, 0x30DCu, &self, 1, &r)) != VM38CD_OK) return st;
    uint16_t a306e[3] = { 0x80E0u, 12u, 8u };
    if ((st = call_sub(vm, 0x3B1Au, 0x306Eu, a306e, 3, &r)) != VM38CD_OK) return st;
    uint16_t a308c[4] = { 0x80E0u, 4u, 0u, 7u };
    if ((st = call_sub(vm, 0x3B1Au, 0x308Cu, a308c, 4, &r)) != VM38CD_OK) return st;
    uint16_t f4c = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x4Cu));
    uint16_t a49a0[3] = { 0x80E0u, 0x7FFFu, f4c };
    if ((st = call_sub(vm, 0x3B1Au, 0x49A0u, a49a0, 3, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 549) 2078:7428 (0x27BA8, Mod 7, 27 insns): AI unit action prob #1 */
Vm38cdStatus decomp_2078_7428(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t u = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t clan = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x18BAu, &clan, 1, &r)) != VM38CD_OK) return st;
    uint16_t div = ((uint16_t)r != 0u) ? 2u : 3u;
    if ((st = call_sub(vm, 0x43B3u, 0x3C32u, &u, 1, &r)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r < 2) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x35FAu, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t ldr = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x0D12u, &ldr, 1, &r)) != VM38CD_OK) return st;
    uint16_t pct = (uint16_t)((uint16_t)(124u - (uint16_t)r) / div);
    if ((st = call_sub(vm, 0x3B1Au, 0x5C02u, &pct, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 550) 2078:779E (0x27F1E, Mod 7, 27 insns): AI unit action prob #2 */
Vm38cdStatus decomp_2078_779e(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t u = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t clan = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x18BAu, &clan, 1, &r)) != VM38CD_OK) return st;
    uint16_t div = ((uint16_t)r != 0u) ? 5u : 3u;
    if ((st = call_sub(vm, 0x43B3u, 0x3C32u, &u, 1, &r)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r < 2) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x35FAu, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t ldr = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x0D12u, &ldr, 1, &r)) != VM38CD_OK) return st;
    uint16_t pct = (uint16_t)((uint16_t)(124u - (uint16_t)r) / div);
    if ((st = call_sub(vm, 0x3B1Au, 0x5C02u, &pct, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 551) 2078:4A2C (0x251AC, Mod 7, 28 insns): diplomacy relation tier lookup DS:1A22 */
Vm38cdStatus decomp_2078_4a2c(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x1EB6u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 0u) {
        if ((st = call_sub(vm, 0x43B3u, 0x1EB6u, &a1, 1, &r)) != VM38CD_OK) return st;
        if ((uint16_t)r == 0u) {
            if (out_ret) *out_ret = vm38cd_rd16(vm, vm->ds, 0x1A22u);
            return VM38CD_OK;
        }
    }
    uint16_t adip[2] = { a0, a1 };
    if ((st = call_sub(vm, 0x43B3u, 0x19D6u, adip, 2, &r)) != VM38CD_OK) return st;
    uint16_t tier = (uint16_t)((uint16_t)r / 30u);
    uint16_t idx = ((int16_t)tier > 1) ? 2u : tier;
    if (out_ret) *out_ret = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x1A22u + idx * 2u));
    return VM38CD_OK;
}

/* 552) 2078:02F6 (0x20A76, Mod 7, 33 insns): clamp (x,y,w,h) to screen & show CWin */
Vm38cdStatus decomp_2078_02f6(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t h    = (nargs > 1) ? args[1] : 0u;
    uint16_t w    = (nargs > 2) ? args[2] : 0u;
    uint16_t y    = (nargs > 3) ? args[3] : 0u;
    uint16_t x    = (nargs > 4) ? args[4] : 0u;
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

/* 553) 2078:57EA (0x25F6A, Mod 7, 35 insns): dip > 60 -> boost all 400 clan officers */
Vm38cdStatus decomp_2078_57ea(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    uint16_t adip[2] = { a1, a0 };
    if ((st = call_sub(vm, 0x43B3u, 0x19D6u, adip, 2, &r)) != VM38CD_OK) return st;
    uint16_t dip = (uint16_t)r;
    if ((int16_t)dip <= 60) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint16_t dloy = (uint16_t)(dip / 15u);
    uint16_t dtr  = (uint16_t)(dip / 35u);
    for (uint16_t o = 0u; (int16_t)o < 400; o++) {
        uint16_t achk[2] = { a0, o };
        if ((st = call_sub(vm, 0x43B3u, 0x0032u, achk, 2, &r)) != VM38CD_OK) return st;
        if ((uint16_t)r != 0u) {
            uint16_t a_loy[2] = { o, dloy };
            if ((st = call_sub(vm, 0x43B3u, 0x0BA4u, a_loy, 2, &r)) != VM38CD_OK) return st;
            uint16_t a_tr[2]  = { o, dtr };
            if ((st = call_sub(vm, 0x43B3u, 0x0CEEu, a_tr, 2, &r)) != VM38CD_OK) return st;
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 554) 2078:717A (0x278FA, Mod 7, 36 insns): AI unit action prob #3 (370C >= 700) */
Vm38cdStatus decomp_2078_717a(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t u = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t clan = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x18BAu, &clan, 1, &r)) != VM38CD_OK) return st;
    uint16_t div = ((uint16_t)r != 0u) ? 2u : 3u;
    if ((st = call_sub(vm, 0x43B3u, 0x3C32u, &u, 1, &r)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r < 2) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x370Cu, &u, 1, &r)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r < 700) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x35FAu, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t ldr = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x0D12u, &ldr, 1, &r)) != VM38CD_OK) return st;
    uint16_t pct = (uint16_t)((uint16_t)(124u - (uint16_t)r) / div);
    if ((st = call_sub(vm, 0x3B1Au, 0x5C02u, &pct, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 555) 2078:4C1E (0x2539E, Mod 7, 46 insns): treasure selection CWin event handler */
Vm38cdStatus decomp_2078_4c1e(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t ev   = (nargs > 1) ? args[1] : 0u;
    uint16_t ev_type = vm38cd_rd16(vm, vm->ds, ev);
    if (ev_type == 1u) {
        uint16_t ev_id = vm38cd_rd16(vm, vm->ds, (uint16_t)(ev + 2u));
        if (ev_id == 0x0D00u) {
            vm38cd_wr16(vm, vm->ds, 0x08AAu, 0u);
        } else if ((int16_t)ev_id >= 0x0D01) {
            uint16_t cnt = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x66u));
            if ((int16_t)ev_id < (int16_t)(uint16_t)(cnt + 0x0D01u)) {
                uint16_t idx = (uint16_t)(ev_id - 0x0D01u);
                uint16_t val = vm38cd_rd16(vm, vm->ds, (uint16_t)((uint16_t)(self + 84u) + idx * 2u));
                uint16_t dst = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x52u));
                vm38cd_wr16(vm, vm->ds, dst, val);
                vm38cd_wr16(vm, vm->ds, 0x08AAu, 1u);
            }
        }
    } else if (ev_type == 2u) {
        vm38cd_wr16(vm, vm->ds, 0x08AAu, 0u);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 582) 2078:14E0 (0x21C60, Mod 7, 5 insns): 2078:1466(a0) + 2078:148C(a0) */
Vm38cdStatus decomp_2078_14e0(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    { st = call_sub_ostk(vm, 0x2078u, 0x1466u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x2078u, 0x148Cu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

/* 583) 2078:4892 (0x25012, Mod 7, 5 insns): call 2078:4876(a0, a1, 18) */
Vm38cdStatus decomp_2078_4892(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a[3] = { (nargs > 0) ? args[0] : 0u, (nargs > 1) ? args[1] : 0u, 18u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x2078u, 0x4872u, a, 3, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 584) 2078:602E (0x267AE, Mod 7, 5 insns): call 2078:5FB0(a0, a1); return &DS:158A */
Vm38cdStatus decomp_2078_602e(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a[2] = { (nargs > 0) ? args[0] : 0u, (nargs > 1) ? args[1] : 0u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x2078u, 0x5FACu, a, 2, &r);
    if (out_ret) *out_ret = 0x158Au;
    return st;
}

/* 589) 2078:48A0 (0x25020, Mod 7, 6 insns): 2078:4876(a0, 28FD:3CF6(a1), 18) */
Vm38cdStatus decomp_2078_48a0(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x28FDu, 0x3CF2u, &a1, 1, &r)) != VM38CD_OK) return st;
    uint16_t a[3] = { a0, (uint16_t)r, 18u };
    if ((st = call_sub(vm, 0x2078u, 0x4872u, a, 3, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 597) 2078:55DC (0x25D5C, Mod 7, 10 insns): r = 2078:556C(a0, a1); if r -> 1055:22FE(1, a1) */
Vm38cdStatus decomp_2078_55dc(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t ab[2] = { a0, a1 };
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x5568u, ab, 2, &r)) != VM38CD_OK) return st;
    uint16_t res = (uint16_t)r;
    if (res != 0u) {
        uint16_t a2[2] = { 1u, a1 };
        if ((st = call_sub(vm, 0x1055u, 0x22FAu, a2, 2, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = res;
    return VM38CD_OK;
}

/* 599) 2078:4714 (0x24E94, Mod 7, 7 insns): monthly turn phase 2 sequence if 18A6:5E24 */
Vm38cdStatus decomp_2078_4714(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)args; (void)nargs; (void)user;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x18A6u, 0x5E20u, NULL, 0, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        if ((st = call_sub(vm, 0x2078u, 0x4550u, NULL, 0, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x2078u, 0x4576u, NULL, 0, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x2078u, 0x4602u, NULL, 0, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 602) 2078:674E (0x26ECE, Mod 7, 14 insns): rumor failure diplomacy penalty + msg 0x081E */
Vm38cdStatus decomp_2078_674e(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t c1 = 0u, c0 = 0u, s1 = 0u, fmt = 0u, r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a1, 1, &c1)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &c0)) != VM38CD_OK) return st;
    uint16_t ad[3] = { (uint16_t)c0, (uint16_t)c1, 10u };
    if ((st = call_sub(vm, 0x43B3u, 0x1B26u, ad, 3, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x3680u, &a1, 1, &s1)) != VM38CD_OK) return st;
    uint16_t mid = 0x081Eu;
    if ((st = call_sub(vm, 0x28FDu, 0x3CF2u, &mid, 1, &fmt)) != VM38CD_OK) return st;
    uint16_t af[2] = { (uint16_t)fmt, (uint16_t)s1 };
    if ((st = call_sub(vm, 0x28FDu, 0x3F04u, af, 2, &r)) != VM38CD_OK) return st;
    uint16_t buf = 0x158Au;
    if ((st = call_sub(vm, 0x28FDu, 0x5D4Cu, &buf, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 603) 2078:684E (0x26FCE, Mod 7, 14 insns): agitate failure diplomacy penalty + msg 0x0820 */
Vm38cdStatus decomp_2078_684e(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t c1 = 0u, c0 = 0u, s1 = 0u, fmt = 0u, r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a1, 1, &c1)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &c0)) != VM38CD_OK) return st;
    uint16_t ad[3] = { (uint16_t)c0, (uint16_t)c1, 10u };
    if ((st = call_sub(vm, 0x43B3u, 0x1B26u, ad, 3, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x3680u, &a1, 1, &s1)) != VM38CD_OK) return st;
    uint16_t mid = 0x0820u;
    if ((st = call_sub(vm, 0x28FDu, 0x3CF2u, &mid, 1, &fmt)) != VM38CD_OK) return st;
    uint16_t af[2] = { (uint16_t)fmt, (uint16_t)s1 };
    if ((st = call_sub(vm, 0x28FDu, 0x3F04u, af, 2, &r)) != VM38CD_OK) return st;
    uint16_t buf = 0x158Au;
    if ((st = call_sub(vm, 0x28FDu, 0x5D4Cu, &buf, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 611) 2078:7212 (0x27992, Mod 7, 18 insns): show msg 0x083F & boost unit officers by rand(5)+2 */
Vm38cdStatus decomp_2078_7212(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t mid = 0x083Fu;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x4844u, &mid, 1, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x35E4u, &a0, 1, &r)) != VM38CD_OK) return st;
    uint16_t o = (uint16_t)r;
    while (o != 0xFFFFu) {
        uint16_t five = 5u;
        if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &five, 1, &r)) != VM38CD_OK) return st;
        uint16_t as[2] = { o, (uint16_t)((r & 0xFFFFu) + 2u) };
        if ((st = call_sub(vm, 0x43B3u, 0x0F0Cu, as, 2, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x3B1Au, 0x750Au, &o, 1, &r)) != VM38CD_OK) return st;
        o = (uint16_t)r;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 621) 2078:55F0 (0x25D70, Mod 7, 12 insns): select enemy army to attack if available */
Vm38cdStatus decomp_2078_55f0(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x5506u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) == 0u) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint16_t af[5] = { a0, a1, a2, 0u, 0x448Cu };
    if ((st = call_sub(vm, 0x2078u, 0x4FB8u, af, 5, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = r & 0xFFFFu;
    return VM38CD_OK;
}

/* 622) 2078:59F8 (0x26178, Mod 7, 12 insns): select recon target if available */
Vm38cdStatus decomp_2078_59f8(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x59BAu, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) == 0u) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint16_t af[5] = { a0, a1, a2, 1u, 0x4524u };
    if ((st = call_sub(vm, 0x2078u, 0x4FB8u, af, 5, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = r & 0xFFFFu;
    return VM38CD_OK;
}

/* 630) 2078:707C (0x277FC, Mod 7, 24 insns): 4-branch AI unit event dispatcher */
Vm38cdStatus decomp_2078_707c(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x6DF0u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        if ((st = call_sub(vm, 0x2078u, 0x6E1Au, &a0, 1, &r)) != VM38CD_OK) return st;
    } else {
        if ((st = call_sub(vm, 0x2078u, 0x6ECCu, &a0, 1, &r)) != VM38CD_OK) return st;
        if ((r & 0xFFFFu) != 0u) {
            if ((st = call_sub(vm, 0x2078u, 0x6EFAu, &a0, 1, &r)) != VM38CD_OK) return st;
        } else {
            if ((st = call_sub(vm, 0x2078u, 0x6F40u, &a0, 1, &r)) != VM38CD_OK) return st;
            if ((r & 0xFFFFu) != 0u) {
                if ((st = call_sub(vm, 0x2078u, 0x6F70u, &a0, 1, &r)) != VM38CD_OK) return st;
            } else {
                if ((st = call_sub(vm, 0x2078u, 0x6FB6u, &a0, 1, &r)) != VM38CD_OK) return st;
                if ((r & 0xFFFFu) != 0u) {
                    if ((st = call_sub(vm, 0x2078u, 0x6FE6u, &a0, 1, &r)) != VM38CD_OK) return st;
                }
            }
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 639) 2078:6448 (0x26BC8, Mod 7, 38 insns): check if any espionage command is available */
Vm38cdStatus decomp_2078_6448(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &r)) != VM38CD_OK) return st;
    uint16_t c = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x1874u, &c, 1, &r)) != VM38CD_OK) return st;
    int16_t ctrl = (int16_t)(r & 0xFFFFu);
    if (ctrl > 2) ctrl = 2;
    uint16_t cnt = 0u;
    for (uint16_t i = 0u; i < 2u; i++) {
        uint16_t cmd = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x45E8u + (uint16_t)(i * 2u)));
        uint16_t ac[2] = { a0, cmd };
        if ((st = call_sub(vm, 0x2078u, 0x503Au, ac, 2, &r)) != VM38CD_OK) return st;
        if ((r & 0xFFFFu) != 0u) cnt++;
    }
    uint16_t cmd2 = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x45E8u + (uint16_t)((ctrl + 2) * 2)));
    uint16_t ac2[2] = { a0, cmd2 };
    if ((st = call_sub(vm, 0x2078u, 0x503Au, ac2, 2, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) cnt++;
    if (out_ret) *out_ret = (cnt != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 649) 2078:1154 (0x218D4, Mod 7, 7 insns): dispatch 2078:1014 with 2078:1138 */
Vm38cdStatus decomp_2078_1154(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t p[5] = { a0, 0x1138u, 0x2078u, 0u, 255u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x2078u, 0x1014u, p, 5, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 650) 2078:0512 (0x20C92, Mod 7, 11 insns): set DS:40F8 & open dialog 192x128 */
Vm38cdStatus decomp_2078_0512(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    vm38cd_wr16(vm, vm->ds, 0x40F8u, a0);
    uint16_t p[4] = { 0x03E2u, 0x2078u, 192u, 128u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x2078u, 0x0370u, p, 4, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 651) 2078:6DF0 (0x27570, Mod 7, 23 insns): AI unit prob check (3C32>=2, 6DCE, 0D12/3) */
Vm38cdStatus decomp_2078_6df0(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x3C32u, &a0, 1, &r);
    if (st != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r < 2) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x2078u, 0x6DCEu, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r == 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x35FAu, &a0, 1, &r)) != VM38CD_OK) return st;
    uint16_t ldr = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x0D12u, &ldr, 1, &r)) != VM38CD_OK) return st;
    uint16_t pct = (uint16_t)((uint16_t)r / 3u);
    if ((st = call_sub(vm, 0x3B1Au, 0x5C02u, &pct, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 652) 2078:67D0 (0x26F50, Mod 7, 28 insns): non-sea enemy unit occupies tile a1 (variant A) */
Vm38cdStatus decomp_2078_67d0(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    return decomp_2078_69f6(vm, args, nargs, out_ret, user);
}

/* 653) 2078:68DE (0x2705E, Mod 7, 28 insns): non-sea enemy unit occupies tile a1 (variant B) */
Vm38cdStatus decomp_2078_68de(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    return decomp_2078_69f6(vm, args, nargs, out_ret, user);
}

/* 654) 2078:7498 (0x27C18, Mod 7, 28 insns): AI unit prob check (!ctrl2, 3C32>1, (124-0D12)/3) */
Vm38cdStatus decomp_2078_7498(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &r);
    if (st != VM38CD_OK) return st;
    uint16_t c = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x18D2u, &c, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x3C32u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r <= 1) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x35FAu, &a0, 1, &r)) != VM38CD_OK) return st;
    uint16_t ldr = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x0D12u, &ldr, 1, &r)) != VM38CD_OK) return st;
    uint16_t pct = (uint16_t)((uint16_t)(124u - (uint16_t)r) / 3u);
    if ((st = call_sub(vm, 0x3B1Au, 0x5C02u, &pct, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 659) 2078:4ECA (0x2564A, Mod 7, 52 insns): strategic tile unit/castle picker */
Vm38cdStatus decomp_2078_4eca(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x18A6u, 0x1A8Eu, &a1, 1, &r);
    if (st != VM38CD_OK) return st;
    uint16_t cnt = (uint16_t)r;
    if ((int16_t)cnt > 1) {
        uint16_t ah[2] = { a0, 1u };
        if ((st = call_sub(vm, 0x3B1Au, 0x1CCEu, ah, 2, &r)) != VM38CD_OK) return st;
        uint16_t p[5] = {
            vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x4Au)),
            a1,
            vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x4Cu)),
            vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x66u)),
            0u
        };
        if ((st = call_sub(vm, 0x2078u, 0x4C6Au, p, 5, &r)) != VM38CD_OK) return st;
        vm38cd_wr16(vm, vm->ds, 0x08AAu, ((uint16_t)r != 0u) ? 1u : 0xFFFFu);
        if ((st = call_sub(vm, 0x3B1Au, 0x291Eu, &a0, 1, &r)) != VM38CD_OK) return st;
    } else if (cnt == 1u) {
        if ((st = call_sub(vm, 0x18A6u, 0x1A1Au, &a1, 1, &r)) != VM38CD_OK) return st;
        uint16_t ptr = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x4Cu));
        vm38cd_wr16(vm, vm->ds, ptr, (uint16_t)r);
        vm38cd_wr16(vm, vm->ds, 0x08AAu, 1u);
    } else {
        if ((st = call_sub(vm, 0x18A6u, 0x19A2u, &a1, 1, &r)) != VM38CD_OK) return st;
        uint16_t cid = (uint16_t)r;
        uint16_t ptr = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x4Eu));
        vm38cd_wr16(vm, vm->ds, ptr, cid);
        vm38cd_wr16(vm, vm->ds, 0x08AAu, (cid != 0xFFFFu) ? 1u : 0u);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 660) 2078:75A8 (0x27D28, Mod 7, 59 insns): unit desertion/morale event */
Vm38cdStatus decomp_2078_75a8(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x3A4Cu, &a0, 1, &r);
    if (st != VM38CD_OK) return st;
    uint16_t pct = (uint16_t)(100u - (uint16_t)r);
    if ((st = call_sub(vm, 0x3B1Au, 0x5C02u, &pct, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r == 0u) {
        uint16_t mid = 0x084Eu;
        if ((st = call_sub(vm, 0x2078u, 0x4844u, &mid, 1, &r)) != VM38CD_OK) return st;
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    if ((st = call_sub(vm, 0x43B3u, 0x3840u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r >= 5) {
        if ((st = call_sub(vm, 0x28FDu, 0x5830u, &a0, 1, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &r)) != VM38CD_OK) return st;
        uint16_t c = (uint16_t)r;
        if ((st = call_sub(vm, 0x43B3u, 0x18BAu, &c, 1, &r)) != VM38CD_OK) return st;
        uint16_t base_p = ((uint16_t)r != 0u) ? 20u : 10u;
        uint16_t mlim   = ((uint16_t)r != 0u) ? 10u : 6u;
        uint16_t v11 = 11u;
        if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v11, 1, &r)) != VM38CD_OK) return st;
        uint16_t lp = (uint16_t)(base_p + (uint16_t)r);
        uint32_t trp = 0u;
        if ((st = call_sub(vm, 0x43B3u, 0x3840u, &a0, 1, &trp)) != VM38CD_OK) return st;
        uint16_t pm[2] = { (uint16_t)trp, lp };
        if ((st = call_sub(vm, 0x3B1Au, 0x5A38u, pm, 2, &r)) != VM38CD_OK) return st;
        uint16_t dt[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x388Au, dt, 2, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &mlim, 1, &r)) != VM38CD_OK) return st;
        uint16_t dm[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x3ABAu, dm, 2, &r)) != VM38CD_OK) return st;
        uint16_t mid = 0x084Cu;
        if ((st = call_sub(vm, 0x2078u, 0x4862u, &mid, 1, &r)) != VM38CD_OK) return st;
    } else {
        if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &r)) != VM38CD_OK) return st;
        uint16_t c = (uint16_t)r;
        if ((st = call_sub(vm, 0x43B3u, 0x18BAu, &c, 1, &r)) != VM38CD_OK) return st;
        uint16_t mlim = ((uint16_t)r != 0u) ? 8u : 4u;
        if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &mlim, 1, &r)) != VM38CD_OK) return st;
        uint16_t dm[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x3ABAu, dm, 2, &r)) != VM38CD_OK) return st;
        uint16_t mid = 0x084Du;
        if ((st = call_sub(vm, 0x2078u, 0x4862u, &mid, 1, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 661) 2078:728A (0x27A0A, Mod 7, 86 insns): army attrition/plague/rout cascade */
Vm38cdStatus decomp_2078_728a(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u, trp = 0u, sub = 0u;
    Vm38cdStatus st = call_sub(vm, 0x2078u, 0x726Au, &a0, 1, &r);
    if (st != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x35FAu, &a0, 1, &r)) != VM38CD_OK) return st;
    uint16_t ldr = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x0BB6u, &ldr, 1, &r)) != VM38CD_OK) return st;
    uint16_t stat = (uint16_t)r;
    uint16_t v100 = 100u;
    if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v100, 1, &r)) != VM38CD_OK) return st;
    uint16_t dmg = (uint16_t)((uint16_t)((int16_t)(uint16_t)(100u - stat) * 5) + (uint16_t)r);
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &r)) != VM38CD_OK) return st;
    uint16_t c = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x18BAu, &c, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r == 0u) dmg = (uint16_t)(dmg / 3u);
    uint16_t d5 = (uint16_t)((int16_t)dmg * 5);
    if ((st = call_sub(vm, 0x43B3u, 0x3840u, &a0, 1, &trp)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)trp >= (int16_t)d5) {
        uint16_t dt[2] = { a0, d5 };
        if ((st = call_sub(vm, 0x43B3u, 0x388Au, dt, 2, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x2078u, 0x7212u, &a0, 1, &r)) != VM38CD_OK) return st;
    } else {
        if ((st = call_sub(vm, 0x43B3u, 0x3840u, &a0, 1, &trp)) != VM38CD_OK) return st;
        dmg = (uint16_t)(dmg - (uint16_t)((uint16_t)trp / 10u));
        uint16_t z[2] = { a0, 0u };
        if ((st = call_sub(vm, 0x43B3u, 0x3856u, z, 2, &r)) != VM38CD_OK) return st;
        uint16_t d2 = (uint16_t)(dmg << 1);
        if ((st = call_sub(vm, 0x43B3u, 0x38EAu, &a0, 1, &sub)) != VM38CD_OK) return st;
        if ((int16_t)(uint16_t)sub >= (int16_t)d2) {
            uint16_t ds[2] = { a0, d2 };
            if ((st = call_sub(vm, 0x43B3u, 0x392Eu, ds, 2, &r)) != VM38CD_OK) return st;
            if ((st = call_sub(vm, 0x2078u, 0x7212u, &a0, 1, &r)) != VM38CD_OK) return st;
        } else {
            if ((st = call_sub(vm, 0x43B3u, 0x38EAu, &a0, 1, &sub)) != VM38CD_OK) return st;
            dmg = (uint16_t)(dmg - (uint16_t)((uint16_t)sub >> 1));
            if ((st = call_sub(vm, 0x43B3u, 0x38EAu, &a0, 1, &sub)) != VM38CD_OK) return st;
            uint16_t ds[2] = { a0, (uint16_t)sub };
            if ((st = call_sub(vm, 0x43B3u, 0x392Eu, ds, 2, &r)) != VM38CD_OK) return st;
            uint32_t rem = 0u;
            if ((st = call_sub(vm, 0x2078u, 0x71D2u, &a0, 1, &rem)) != VM38CD_OK) return st;
            if ((int16_t)(uint16_t)rem >= (int16_t)dmg) {
                uint16_t p3[3] = { a0, dmg, (uint16_t)rem };
                if ((st = call_sub(vm, 0x2078u, 0x71F2u, p3, 3, &r)) != VM38CD_OK) return st;
                if ((st = call_sub(vm, 0x2078u, 0x7212u, &a0, 1, &r)) != VM38CD_OK) return st;
            } else {
                if ((st = call_sub(vm, 0x2078u, 0x7234u, &a0, 1, &r)) != VM38CD_OK) return st;
            }
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 662) 2078:771C (0x27E9C, Mod 7, 89 insns): supply/gold/troop raid event */
Vm38cdStatus decomp_2078_771c(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u, g = 0u, fd = 0u, trp = 0u;
    Vm38cdStatus st = call_sub(vm, 0x28FDu, 0x5768u, &a0, 1, &r);
    if (st != VM38CD_OK) return st;
    bool ok = false;
    if ((st = call_sub(vm, 0x43B3u, 0x370Cu, &a0, 1, &g)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)g >= 5) {
        if ((st = call_sub(vm, 0x43B3u, 0x37A6u, &a0, 1, &fd)) != VM38CD_OK) return st;
        if ((int16_t)(uint16_t)fd >= 5) {
            if ((st = call_sub(vm, 0x43B3u, 0x3840u, &a0, 1, &trp)) != VM38CD_OK) return st;
            if ((int16_t)(uint16_t)trp >= 10) ok = true;
        }
    }
    if (ok) {
        if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &r)) != VM38CD_OK) return st;
        uint16_t c = (uint16_t)r;
        if ((st = call_sub(vm, 0x43B3u, 0x18BAu, &c, 1, &r)) != VM38CD_OK) return st;
        uint16_t p1, p2, mlim;
        if ((uint16_t)r != 0u) {
            uint16_t v6 = 6u;
            if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v6, 1, &r)) != VM38CD_OK) return st;
            p1 = (uint16_t)((uint16_t)r + 10u);
            if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v6, 1, &r)) != VM38CD_OK) return st;
            p2 = (uint16_t)((uint16_t)r + 5u);
            mlim = 4u;
        } else {
            uint16_t v11 = 11u;
            if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v11, 1, &r)) != VM38CD_OK) return st;
            p1 = (uint16_t)((uint16_t)r + 20u);
            if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v11, 1, &r)) != VM38CD_OK) return st;
            p2 = (uint16_t)((uint16_t)r + 10u);
            mlim = 10u;
        }
        if ((st = call_sub(vm, 0x43B3u, 0x370Cu, &a0, 1, &g)) != VM38CD_OK) return st;
        uint16_t pm1[2] = { (uint16_t)g, p1 };
        if ((st = call_sub(vm, 0x3B1Au, 0x5A38u, pm1, 2, &r)) != VM38CD_OK) return st;
        uint16_t dg[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x3746u, dg, 2, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x43B3u, 0x37A6u, &a0, 1, &fd)) != VM38CD_OK) return st;
        uint16_t pm2[2] = { (uint16_t)fd, p1 };
        if ((st = call_sub(vm, 0x3B1Au, 0x5A38u, pm2, 2, &r)) != VM38CD_OK) return st;
        uint16_t df[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x37E0u, df, 2, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x43B3u, 0x3840u, &a0, 1, &trp)) != VM38CD_OK) return st;
        uint16_t pm3[2] = { (uint16_t)trp, p2 };
        if ((st = call_sub(vm, 0x3B1Au, 0x5A38u, pm3, 2, &r)) != VM38CD_OK) return st;
        uint16_t dt[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x388Au, dt, 2, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &mlim, 1, &r)) != VM38CD_OK) return st;
        uint16_t dm[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x3ABAu, dm, 2, &r)) != VM38CD_OK) return st;
        uint16_t mid = 0x0851u;
        if ((st = call_sub(vm, 0x2078u, 0x4862u, &mid, 1, &r)) != VM38CD_OK) return st;
    } else {
        uint16_t d1[2] = { a0, 1u };
        if ((st = call_sub(vm, 0x43B3u, 0x3746u, d1, 2, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x43B3u, 0x37E0u, d1, 2, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x43B3u, 0x388Au, d1, 2, &r)) != VM38CD_OK) return st;
        uint16_t v3 = 3u;
        if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v3, 1, &r)) != VM38CD_OK) return st;
        uint16_t dm[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x3ABAu, dm, 2, &r)) != VM38CD_OK) return st;
        uint16_t mid = 0x0852u;
        if ((st = call_sub(vm, 0x2078u, 0x4862u, &mid, 1, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_2078_478e(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)out_ret; (void)user;
    uint16_t a0 = (nargs > 0) ? (uint16_t)(args[0] & 0xFFu) : 0u;
    if ((int16_t)a0 < 25) {
        uint16_t p[2] = { 0x938Cu, a0 };
        uint32_t r = 0u;
        Vm38cdStatus st = call_sub(vm, 0x3B1Au, 0x0442u, p, 2, &r);
        if (st != VM38CD_OK) return st;
    }
    return VM38CD_OK;
}

/* #667: mod07 2078:14EE (0x21C6E) — dispatch on [this+0x6C] */
Vm38cdStatus decomp_2078_14ee(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)out_ret; (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t flg = vm38cd_rd16(vm, vm->ss, (uint16_t)(a0 + 0x6Cu));
    uint32_t r = 0u;
    if (flg != 0u) return call_sub(vm, 0x2078u, 0x14D2u, &a0, 1, &r);
    return call_sub(vm, 0x2078u, 0x14E0u, &a0, 1, &r);
}

/* #668: mod07 2078:480E (0x24F8E) — play SE (<25) and show centered message */
Vm38cdStatus decomp_2078_480e(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)out_ret; (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t b1 = (nargs > 1) ? (uint16_t)(args[1] & 0xFFu) : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((int16_t)b1 < 25) {
        uint16_t p[2] = { 0x938Cu, b1 };
        if ((st = call_sub(vm, 0x3B1Au, 0x0442u, p, 2, &r)) != VM38CD_OK) return st;
    }
    uint16_t saved_sp = vm->sp, saved_bp = vm->bp;
    uint16_t bp = (uint16_t)(saved_sp - 6u);
    uint16_t sp = (uint16_t)(bp - 64u);
    vm->bp = bp; vm->sp = sp;
    uint16_t tmp = (uint16_t)(bp - 24u);
    uint16_t p3[3] = { tmp, 200u, 320u };
    if ((st = call_sub(vm, 0x3B1Au, 0x007Cu, p3, 3, &r)) != VM38CD_OK) goto done;
    uint16_t pt_lo = vm38cd_rd16(vm, vm->ds, (uint16_t)r);
    uint16_t pt_hi = vm38cd_rd16(vm, vm->ds, (uint16_t)((uint16_t)r + 2u));
    uint16_t p4[4] = { a0, vm->ds, pt_lo, pt_hi };
    st = call_sub(vm, 0x28FDu, 0x3D7Eu, p4, 4, &r);
done:
    vm->sp = saved_sp; vm->bp = saved_bp;
    return st;
}

/* #669: mod07 2078:4916 (0x25096) — swap BGM temporarily & show centered message */
Vm38cdStatus decomp_2078_4916(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)out_ret; (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t b1 = (nargs > 1) ? (uint16_t)(args[1] & 0xFFu) : 0u;
    if ((int16_t)b1 >= 22) b1 = 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    uint16_t bgm_obj = 0x9388u;
    if ((st = call_sub(vm, 0x43B3u, 0x436Au, &bgm_obj, 1, &r)) != VM38CD_OK) return st;
    uint8_t old_bgm = (uint8_t)(r & 0xFFu);
    uint16_t p2[2] = { bgm_obj, 0u };
    if ((st = call_sub(vm, 0x3B1Au, 0x026Au, p2, 2, &r)) != VM38CD_OK) return st;
    p2[1] = b1;
    if ((st = call_sub(vm, 0x3B1Au, 0x01DAu, p2, 2, &r)) != VM38CD_OK) return st;
    uint16_t saved_sp = vm->sp, saved_bp = vm->bp;
    uint16_t bp = (uint16_t)(saved_sp - 6u);
    uint16_t sp = (uint16_t)(bp - 64u);
    vm->bp = bp; vm->sp = sp;
    uint16_t tmp = (uint16_t)(bp - 24u);
    uint16_t p3[3] = { tmp, 200u, 320u };
    if ((st = call_sub(vm, 0x3B1Au, 0x007Cu, p3, 3, &r)) != VM38CD_OK) goto done;
    uint16_t pt_lo = vm38cd_rd16(vm, vm->ds, (uint16_t)r);
    uint16_t pt_hi = vm38cd_rd16(vm, vm->ds, (uint16_t)((uint16_t)r + 2u));
    uint16_t p4[4] = { a0, vm->ds, pt_lo, pt_hi };
    if ((st = call_sub(vm, 0x28FDu, 0x3D7Eu, p4, 4, &r)) != VM38CD_OK) goto done;
    p2[1] = 1u;
    if ((st = call_sub(vm, 0x3B1Au, 0x026Au, p2, 2, &r)) != VM38CD_OK) goto done;
    p2[1] = (uint16_t)old_bgm;
    st = call_sub(vm, 0x3B1Au, 0x01DAu, p2, 2, &r);
done:
    vm->sp = saved_sp; vm->bp = saved_bp;
    return st;
}

/* mod00 1055:591C (0x15E6C) insns=24 */
Vm38cdStatus decomp_1055_591c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem));
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + _b); }
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[5] = (uint8_t)(_v & 0xFFu); lmem[6] = (uint8_t)(_v >> 8); }
L_5928: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    cmp_b = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_v = 1;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_5943; }
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = ((nargs > 4u) ? args[4] : 0u);
    stk[sp++] = ((nargs > 3u) ? args[3] : 0u);
    stk[sp++] = 0u;
    if (sp > 0 && sp < 64) { stk[sp] = stk[sp - 1]; sp++; }
    stk[sp++] = ((nargs > 5u) ? args[5] : 0u); stk[sp++] = ((nargs > 6u) ? args[6] : 0u);
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | (uint32_t)stk[sp - 2]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    return VM38CD_OK;
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[9] = {0}; int _n = (sp < 9) ? sp : 9; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x3B1Au, 0x303Eu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) return st; }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    stk[sp++] = ((nargs > 4u) ? args[4] : 0u);
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + _b); }
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[3] = (uint8_t)(_v & 0xFFu); lmem[4] = (uint8_t)(_v >> 8); }
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_5928; }
L_5943: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* mod21 3B1A:2DE6 (0x3DF86) insns=24 */
Vm38cdStatus decomp_3b1a_2de6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint8_t lmem[512]; memset(lmem, 0, sizeof(lmem));
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + _b); }
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[5] = (uint8_t)(_v & 0xFFu); lmem[6] = (uint8_t)(_v >> 8); }
L_2DF2: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    stk[sp++] = ((nargs > 2u) ? args[2] : 0u);
    cmp_b = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_a = (int16_t)((sp > 0) ? stk[--sp] : 0u); cmp_v = 1;
    { int32_t _a, _b; if (cmp_v) { _a = cmp_a; _b = cmp_b; cmp_v = 0; } else { _b = (int16_t)((sp > 0) ? stk[--sp] : 0u); _a = (int16_t)((sp > 0) ? stk[--sp] : 0u); } if (_a >= _b) goto L_2E0D; }
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    stk[sp++] = ((nargs > 1u) ? args[1] : 0u);
    stk[sp++] = ((nargs > 4u) ? args[4] : 0u);
    stk[sp++] = ((nargs > 3u) ? args[3] : 0u);
    stk[sp++] = 0u;
    if (sp > 0 && sp < 64) { stk[sp] = stk[sp - 1]; sp++; }
    stk[sp++] = ((nargs > 5u) ? args[5] : 0u); stk[sp++] = ((nargs > 6u) ? args[6] : 0u);
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | (uint32_t)stk[sp - 2]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    return VM38CD_OK;
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[9] = {0}; int _n = (sp < 9) ? sp : 9; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x3B1Au, 0x303Eu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) return st; }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    stk[sp++] = ((nargs > 4u) ? args[4] : 0u);
    { uint16_t _b = ((sp > 0) ? stk[--sp] : 0u); if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + _b); }
    { uint16_t _v = (uint16_t)(((sp > 0) ? stk[--sp] : 0u)); lmem[3] = (uint8_t)(_v & 0xFFu); lmem[4] = (uint8_t)(_v >> 8); }
    { if (++_guard > 20000) return VM38CD_ERR_STEP_LIMIT; goto L_2DF2; }
L_2E0D: if (++_guard > 20000 || sp >= 240) return VM38CD_ERR_STEP_LIMIT;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    return VM38CD_OK;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_1055_7ab2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 376u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 376u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = 0x8064u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (18)));
    { st = call_sub(vm, 0x1055u, 0x7A96u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { int _n = (sp >= 7) ? 7 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x686Eu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x69BAu;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)_bo + (0)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (18)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 96u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (16)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 98u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 80u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 98u)); }
    { st = call_sub(vm, 0x1055u, 0x7A78u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0D02u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { int _n = (sp >= 2) ? 2 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x3C44u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_3124(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (18)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (16)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x3B1Au, 0x31D2u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x6032u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)_bo + (0)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x3B1Au, 0x315Eu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 2u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 19u);
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 0u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_6e2e(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 222u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 222u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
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
    { int _n = (sp >= 4) ? 4 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x6F86u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-114));
    { st = call_sub(vm, 0x3B1Au, 0x6FEEu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (12))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    stk[sp++] = 0x00D5u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_6E50;
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 213u);
L_6E50: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0085u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-212));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 3; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x007Cu, _ca, 3u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = (uint16_t)((int)vm->bp + (-114));
    { st = call_sub(vm, 0x3B1Au, 0x6CD4u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0xFFFFu;
    stk[sp++] = (uint16_t)((int)vm->bp + (-208));
    { int _n = (sp >= 4) ? 4 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x6F86u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-208));
    { st = call_sub(vm, 0x3B1Au, 0x6FEEu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (16))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    stk[sp++] = 0x00D5u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6E6D;
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 213u);
L_6E6D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x010Au;
    stk[sp++] = (uint16_t)((int)vm->bp + (-212));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 3; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x007Cu, _ca, 3u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = (uint16_t)((int)vm->bp + (-208));
    { st = call_sub(vm, 0x3B1Au, 0x6C96u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-76));
    { uint16_t _ca[16] = {0}; for (int _k = 0; _k < 2; _k++) _ca[_k] = (sp > 0) ? stk[--sp] : 0u; st = call_sub(vm, 0x3B1Au, 0x1CCEu, _ca, 2u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-170));
    { st = call_sub(vm, 0x3B1Au, 0x6F20u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = (uint16_t)((int)vm->bp + (-76));
    { st = call_sub(vm, 0x3B1Au, 0x6F20u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_1055_686a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    { st = call_sub(vm, 0x3B1Au, 0x37C6u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x66E2u;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (0)), _w); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x0072u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (18)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 6u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 92u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 92u)); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-34));
    { st = call_sub(vm, 0x1055u, 0x67BAu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), ((uint32_t)_h << 16) | _lo); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a << (_b & 15u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 80u);
    stk[sp++] = 0x00F0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x597Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 72u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x0012u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 50u);
    stk[sp++] = 0x0044u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x597Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 74u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 74u)); }
    stk[sp++] = 0x0044u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <= (uint32_t)cmp_b) : (cmp_a <= cmp_b)); if (_tk) goto L_68AE; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (10)); vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)vm38cd_rd16(vm, vm->ss, _a) + (18))); }
L_68AE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (18)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 64u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (18)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 4u)); }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (62)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (18)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (60)), _w); }
    stk[sp++] = 0x0030u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 66u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 66u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (18)));
    { st = call_sub(vm, 0x1055u, 0x67F6u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_68CB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 66u)); }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (62))); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
L_68D1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 64u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x68DAu; } goto L_68CB; }
L_68DA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (60))); }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (62))); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x68E3u; } goto L_68D1; }
L_68E3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0006u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (2))); }
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a << (_b & 15u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 72u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x596Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 68u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (16)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 78u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 78u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x596Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 80u), _v); }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 82u), _v); }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 70u), _v); }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (60))); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (2))); }
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a << (_b & 15u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 68u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _w); }
L_6916: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 78u)); }
    stk[sp++] = 0x0006u;
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <= (uint32_t)cmp_b) : (cmp_a <= cmp_b)); if (_tk) goto L_6921; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_ov + (24))); }
L_6921: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6923u; } goto L_6916; }
L_6923: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x596Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0014u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 74u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _w); }
L_692E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 72u)); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <= (uint32_t)cmp_b) : (cmp_a <= cmp_b)); if (_tk) goto L_6939; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-28)); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_ov + (24))); }
L_6939: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x8006u;
    stk[sp++] = 0x0000u;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-42));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x007Cu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-38));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1990u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) sp--;
    stk[sp++] = 0x000Du;
    if (sp > 0) sp--;
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 94u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 76u), _v); }
L_6958: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0014u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), (sp > 0) ? stk[sp - 1] : 0u);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_6962;
    stk[sp++] = 0x0000u;
    goto L_696D;
L_6962: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0B00u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (-104));
    stk[sp++] = 0x0008u;
    stk[sp++] = 0x0002u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    { st = call_sub(vm, 0x3B1Au, 0x30C0u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_696D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 86u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1B20u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 80u)); }
    stk[sp++] = 0x0001u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_698C; }
L_6979: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 76u)); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0002u;
L_697F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_6981; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_6981: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), (sp > 0) ? stk[sp - 1] : 0u);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_698C;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6988u; } goto L_6979; }
L_6988: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0004u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x698Bu; } goto L_697F; }
L_698B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6992;
L_698C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 86u)); }
    { st = call_sub(vm, 0x3B1Au, 0x332Au, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_6992: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6994u; } goto L_6958; }
L_6994: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_6998;
    stk[sp++] = 0x0000u;
    goto L_69A3;
L_6998: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0B01u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (-56));
    stk[sp++] = 0x0008u;
    stk[sp++] = 0x0003u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    { st = call_sub(vm, 0x3B1Au, 0x30C0u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_69A3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 84u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1B20u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 76u)); }
    stk[sp++] = 0x0003u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_69B5; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x69B1u; } goto L_6979; }
L_69B1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0004u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x69B4u; } goto L_697F; }
L_69B4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_69BB;
L_69B5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 84u)); }
    { st = call_sub(vm, 0x3B1Au, 0x332Au, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_69BB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x002Fu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), (sp > 0) ? stk[sp - 1] : 0u);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_69C5;
    stk[sp++] = 0x0000u;
    goto L_69D9;
L_69C5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0B02u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 32u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 74u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x69D0u; } goto L_6916; }
L_69D0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x69D2u; } goto L_6923; }
L_69D2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 78u)); }
    stk[sp++] = 0x0006u;
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    { st = call_sub(vm, 0x1055u, 0x627Au, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_69D9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 88u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 88u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1B20u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x69E3u; } goto L_6916; }
L_69E3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >  (uint32_t)cmp_b) : (cmp_a >  cmp_b)); if (_tk) goto L_69EB; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 88u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x27FAu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_69EB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x69EDu; } goto L_69BB; }
L_69ED: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_69F1;
    stk[sp++] = 0x0000u;
    goto L_6A0C;
L_69F1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0B03u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x69F6u; } goto L_68CB; }
L_69F6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 32u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 68u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 64u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 68u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (18)));
    { st = call_sub(vm, 0x1055u, 0x6836u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    { st = call_sub(vm, 0x1055u, 0x6402u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_6A0C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 90u), _v); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6A11u; } goto L_692E; }
L_6A11: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >  (uint32_t)cmp_b) : (cmp_a >  cmp_b)); if (_tk) goto L_6A19; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 90u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x27FAu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_6A19: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 90u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1B20u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)));
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0000u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    stk[sp++] = 0xFC8Eu;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x3A4Fu;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (0)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 66u)); }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
    { st = call_sub(vm, 0x1055u, 0x3852u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 86u)); }
L_6A3B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (sp > 0) ? stk[sp - 1] : 0u);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_6A41;
    goto L_6A46;
L_6A41: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    if (sp > 0) sp--;
L_6A46: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 84u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6A4Cu; } goto L_6A3B; }
L_6A4C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 88u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6A50u; } goto L_6A3B; }
L_6A50: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 90u)); }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (sp > 0) ? stk[sp - 1] : 0u);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_6A58;
    goto L_6A5D;
L_6A58: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    if (sp > 0) sp--;
L_6A5D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { st = call_sub(vm, 0x1055u, 0x2150u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0xFC8Eu, _w); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x8054u, (uint8_t)(_w & 0xFFu)); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xE618u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    goto L_6A6E;
    goto L_6A6F;
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x8054u;
    { st = call_sub(vm, 0x3B1Au, 0x332Au, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_6A6E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
L_6A6F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = 0x0005u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x27FAu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0xDDFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1B20u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (uint16_t)((int)vm->bp + (6)); vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)vm38cd_rd16(vm, vm->ss, _a) + (-1))); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (8)); vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)vm38cd_rd16(vm, vm->ss, _a) + (-1))); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
L_6A87: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 33u);
    stk[sp++] = 0xDDFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
L_6A8E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a << (_b & 15u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0xDDFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0xDDFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1B20u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6A9Fu; } goto L_6A8E; }
L_6A9F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6AA2u; } goto L_6A8E; }
L_6AA2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6AA4u; } goto L_6A87; }
L_6AA4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 33u);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6AAAu; } goto L_6A8E; }
L_6AAA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 33u);
    stk[sp++] = 0xDDFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x8054u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x596Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 24u), _v); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-46)), _w); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x588Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _w); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x2110u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (4));
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); uint32_t _l = vm38cd_rd32(vm, _sg, (uint16_t)((int32_t)_bo + (-21))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (60))); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (2))); }
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a << (_b & 15u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 88u)); }
    { st = call_sub(vm, 0x18A6u, 0x6850u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 34u);
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { st = call_sub(vm, 0x0000u, 0x0000u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x8054u;
    { st = call_sub(vm, 0x3B1Au, 0x310Eu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 2u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 2u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 68u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (4));
    stk[sp++] = 0x0024u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-40));
    { st = call_sub(vm, 0x3B1Au, 0x30C0u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _src = (sp > 0) ? stk[--sp] : 0u; for (int _k = 3; _k >= 0; _k--) stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(_src + (uint16_t)_k * 2u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x588Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 90u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x27FAu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 66u)); }
L_6AF1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (62))); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), _w); }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 70u), _v); }
L_6AFE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 64u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_6B47; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6B07u; } goto L_6AF1; }
L_6B07: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _w); }
L_6B08: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 66u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
L_6B10: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (60))); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    stk[sp++] = 0x0006u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (2))); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a << (_b & 15u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 68u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <= (uint32_t)cmp_b) : (cmp_a <= cmp_b)); if (_tk) goto L_6B23; }
    goto L_6B47;
L_6B23: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    if (sp > 0) sp--;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x8044u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x596Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6B2Du; } goto L_6B10; }
L_6B2D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (60))); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    stk[sp++] = 0x0006u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6B38u; } goto L_6B08; }
L_6B38: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    { st = call_sub(vm, 0x1055u, 0x3852u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-28)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 70u);
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    goto L_6AFE;
L_6B47: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x8054u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { st = call_sub(vm, 0x1055u, 0x2150u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x588Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_6B54;
    { st = call_sub(vm, 0x1055u, 0x7A58u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-46)));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x6061u);
L_6B54: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x27FAu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_6B5A; }
    stk[sp++] = 0x0009u;
L_6B58: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (60))); }
L_6B5A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (2))); }
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a << (_b & 15u)); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 74u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { st = call_sub(vm, 0x3B1Au, 0x30C0u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6B67u; } goto L_6B58; }
L_6B67: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 68u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 88u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1B20u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 90u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1B20u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _w); }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x8054u;
    { st = call_sub(vm, 0x3B1Au, 0x332Au, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 74u)); }
L_6B7F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = 0x0014u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0008u;
    { st = call_sub(vm, 0x1055u, 0x0AC6u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 66u)); }
L_6B8A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (62))); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)), _w); }
    stk[sp++] = 0x0008u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6B95u; } goto L_6B7F; }
L_6B95: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x8044u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0000u;
    if (sp > 0) sp--;
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), _w); }
L_6BA2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 70u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_6BC2; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6BABu; } goto L_6B8A; }
L_6BAB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 66u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6BB8u; } goto L_6B7F; }
L_6BB8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6BBAu; } goto L_6B95; }
L_6BBA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    if (sp > 0) sp--;
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-30)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_6BA2;
L_6BC2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x8054u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x596Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 4u)); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)), _w); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x588Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 8u)); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0xFFFFu;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xFDFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 486u), _v); }
    stk[sp++] = 0x0009u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 88u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x27FAu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    stk[sp++] = 0x0014u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _w); }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x8054u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x596Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
L_6BE4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_6BEF; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x1055u, 0x3852u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_6BE4;
L_6BEF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x8054u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { st = call_sub(vm, 0x1055u, 0x2150u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x588Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x27FAu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 232u);
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)));
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-30)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 80u);
    { st = call_sub(vm, 0x1055u, 0x1124u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    stk[sp++] = 0x0008u;
    { uint16_t _c = (sp > 0) ? stk[--sp] : 0u, _d = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; uint32_t _sl = (((uint32_t)vm->ss) << 4) + _s, _dl = (((uint32_t)vm->ss) << 4) + _d; if (_sl + _c <= VM38CD_RAM_SIZE && _dl + _c <= VM38CD_RAM_SIZE && _c > 0u) memmove(vm->ram + _dl, vm->ram + _sl, _c); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (0))); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_6C0A;
    goto L_6C36;
L_6C0A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x8054u;
    { st = call_sub(vm, 0x3B1Au, 0x310Eu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = (uint16_t)((int)vm->bp + (-44));
    stk[sp++] = 0x0008u;
    stk[sp++] = 0x000Cu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = 0x0024u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-36));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x429Au, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { st = call_sub(vm, 0x3B1Au, 0x30C0u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0xDDFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0012u;
    stk[sp++] = 0xDDFCu;
    { st = call_sub(vm, 0x3B1Au, 0x332Au, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0004u;
    stk[sp++] = 0xDDFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x27FAu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0008u;
    stk[sp++] = 0x000Cu;
    stk[sp++] = 0x0007u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0x7FFFu;
    stk[sp++] = 0xDDFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x596Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    stk[sp++] = 0xDDFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x8054u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1B20u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_6C36: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 16u), _v); }
    { st = call_sub(vm, 0x1055u, 0x732Eu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x588Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub(vm, 0x1055u, 0x0AC6u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub(vm, 0x1055u, 0x7A58u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { st = call_sub(vm, 0x1055u, 0x3852u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1A7Eu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)));
    stk[sp++] = 0x0009u;
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 108u);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x8054u;
    { st = call_sub(vm, 0x3B1Au, 0x30C0u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 32u);
    { uint16_t _src = (sp > 0) ? stk[--sp] : 0u; for (int _k = 3; _k >= 0; _k--) stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(_src + (uint16_t)_k * 2u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x588Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x1055u, 0x0AC6u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x1055u, 0x7A58u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 76u)); }
    stk[sp++] = 0x0001u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_6C60; }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (36))); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 64u);
    goto L_6C64;
L_6C60: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (36))); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 112u);
L_6C64: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 92u)); }
    { st = call_sub(vm, 0x1055u, 0x3852u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x8054u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { st = call_sub(vm, 0x1055u, 0x2150u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x588Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_6C71;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 220u), _v); }
L_6C71: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 14u)); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x7E0Au);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6C7A;
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
L_6C7A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x544Fu, 0x0290u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0008u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 74u)); }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (60))); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (2))); }
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a << (_b & 15u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 68u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    stk[sp++] = 0x0014u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-46));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x429Au, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    stk[sp++] = 0x0008u;
    { uint16_t _c = (sp > 0) ? stk[--sp] : 0u, _d = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; uint32_t _sl = (((uint32_t)vm->ss) << 4) + _s, _dl = (((uint32_t)vm->ss) << 4) + _d; if (_sl + _c <= VM38CD_RAM_SIZE && _dl + _c <= VM38CD_RAM_SIZE && _c > 0u) memmove(vm->ram + _dl, vm->ram + _sl, _c); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 6u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    stk[sp++] = 0x0014u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), _w); }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x8CFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 6) ? sp : 6; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x4A08u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0xDDFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x27FAu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    stk[sp++] = 0x0014u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _w); }
L_6CAD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-62));
    vm->sp = (uint16_t)(vm->sp - 4u);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)), _w); }
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-54));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E06u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    vm->sp = (uint16_t)(vm->sp - 4u);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)), _w); }
    stk[sp++] = 0x0002u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-50));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x31B0u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-46));
    { st = call_sub(vm, 0x3B1Au, 0x30C0u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x596Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x8CFCu;
    { st = call_sub(vm, 0x3B1Au, 0x332Au, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0xDDFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1B20u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
L_6CD3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (4));
    stk[sp++] = (uint16_t)((int)vm->bp + (-38));
    stk[sp++] = (uint16_t)((int)vm->bp + (-64));
    stk[sp++] = 0xDDFCu;
    { st = call_sub(vm, 0x3B1Au, 0x3650u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6CDF;
    goto L_6CD3;
L_6CDF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0xDDFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x27FAu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6CE4u; } goto L_6CAD; }
L_6CE4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-46));
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x596Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _src = (sp > 0) ? stk[--sp] : 0u; for (int _k = 3; _k >= 0; _k--) stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(_src + (uint16_t)_k * 2u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_o + 4u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { st = call_sub(vm, 0x3B1Au, 0x20FAu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6CF4;
    goto L_6D1A;
L_6CF4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 88u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x36D0u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), _w); }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0xDDFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x27FAu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (sp > 0) sp--;
    stk[sp++] = 0xDDFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1B20u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 80u)); }
    stk[sp++] = 0x0001u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_6D0D; }
    stk[sp++] = 0x0001u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x08AAu, _w); }
L_6D0D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); uint32_t _l = vm38cd_rd32(vm, _sg, (uint16_t)((int32_t)_bo + (28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x26E8u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { uint16_t _src = (sp > 0) ? stk[--sp] : 0u; for (int _k = 3; _k >= 0; _k--) stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(_src + (uint16_t)_k * 2u)); }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0xDDFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1822u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_6D1A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 204u), _v); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-502)), _w); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-440)), (sp > 0) ? stk[sp - 1] : 0u);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x61E8u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), _w); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-30)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 94u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 94u)); }
    if (sp > 0) sp--;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x1055u, 0x732Eu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x8054u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (6))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    stk[sp++] = (uint16_t)((int)vm->bp + (-32));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x544Fu, 0x0290u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (60))); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (2))); }
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a << (_b & 15u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 7u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 88u)); }
    { st = call_sub(vm, 0x18A6u, 0x6850u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 35u);
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { st = call_sub(vm, 0x0000u, 0x0000u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 90u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x36D0u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 66u)); }
L_6D61: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (62))); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-42)), _w); }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)), _w); }
L_6D6A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 70u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_6DD3; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6D73u; } goto L_6D61; }
L_6D73: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)), _w); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-60));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 66u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-42)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (60))); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)));
    stk[sp++] = 0x0006u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (2))); }
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a << (_b & 15u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    stk[sp++] = 0x0022u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-50));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x429Au, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = (uint16_t)((int)vm->bp + (-32));
    stk[sp++] = 0x0008u;
    { uint16_t _c = (sp > 0) ? stk[--sp] : 0u, _d = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; uint32_t _sl = (((uint32_t)vm->ss) << 4) + _s, _dl = (((uint32_t)vm->ss) << 4) + _d; if (_sl + _c <= VM38CD_RAM_SIZE && _dl + _c <= VM38CD_RAM_SIZE && _c > 0u) memmove(vm->ram + _dl, vm->ram + _sl, _c); }
L_6D94: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-32));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _src = (sp > 0) ? stk[--sp] : 0u; for (int _k = 3; _k >= 0; _k--) stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(_src + (uint16_t)_k * 2u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_o + 4u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { st = call_sub(vm, 0x28FDu, 0x288Eu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6DCF;
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x8CFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 6) ? sp : 6; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x4A08u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_6DA8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0xDDFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x27FAu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-50));
    stk[sp++] = (uint16_t)((int)vm->bp + (-32));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x8CFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x596Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0xDDFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1B20u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
L_6DB5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (4));
    stk[sp++] = (uint16_t)((int)vm->bp + (-40));
    stk[sp++] = (uint16_t)((int)vm->bp + (-52));
    stk[sp++] = 0xDDFCu;
    { st = call_sub(vm, 0x3B1Au, 0x3650u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6DC1;
    goto L_6DB5;
L_6DC1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6DC3u; } goto L_6DA8; }
L_6DC3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-50));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6DC7u; } goto L_6D94; }
L_6DC7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { st = call_sub(vm, 0x3B1Au, 0x30C0u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6DCB;
    goto L_6DD3;
L_6DCB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x588Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_6DD3;
L_6DCF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-36)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-38)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_6D6A;
L_6DD3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 204u), _v); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x588Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-498)), (sp > 0) ? stk[sp - 1] : 0u);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), _w); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)), _w); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x00A5u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6DE5u; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_6DE5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (4));
    stk[sp++] = 0x0008u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 74u)); }
L_6DEA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (60))); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (2))); }
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a << (_b & 15u)); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 68u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 88u)); }
    { st = call_sub(vm, 0x0000u, 0x0000u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-36));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6DFFu; } goto L_6DEA; }
L_6DFF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 88u)); }
    { st = call_sub(vm, 0x18A6u, 0x6850u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 34u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 68u)); }
    stk[sp++] = 0x0020u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0001u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_6E7E; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    stk[sp++] = 0x0B00u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_6E22; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 82u)); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x8CFCu, _w); }
    goto L_6E7C;
L_6E22: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    stk[sp++] = 0x0B01u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_6E2D; }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x08AAu, _w); }
    goto L_6E7C;
L_6E2D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    stk[sp++] = 0x0B02u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_6E3E; }
L_6E34: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0xDDFCu;
    { st = call_sub(vm, 0x3B1Au, 0x30C0u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x588Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0xDDFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x27FAu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_6E7C;
L_6E3E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    stk[sp++] = 0x0B03u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_6E4F; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6E47u; } goto L_6E34; }
L_6E47: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { st = call_sub(vm, 0x1055u, 0x004Cu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x588Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0xDDFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x27FAu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_6E7C;
L_6E4F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-44));
    stk[sp++] = (uint16_t)((int)vm->bp + (-36));
L_6E52: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x596Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _src = (sp > 0) ? stk[--sp] : 0u; for (int _k = 3; _k >= 0; _k--) stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)(_src + (uint16_t)_k * 2u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_o + 4u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1B20u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6E6F;
L_6E5E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 2u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_6E65; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_6E65: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)), (sp > 0) ? stk[sp - 1] : 0u);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6E6F;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x1055u, 0x005Du, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_6E7C;
L_6E6F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-44));
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6E74u; } goto L_6E52; }
L_6E74: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6E7C;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6E77u; } goto L_6E5E; }
L_6E77: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6E7C;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x1055u, 0x0C73u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_6E7C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_6E92;
L_6E7E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    stk[sp++] = 0x0002u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_6E92; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 76u)); }
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_6E8C; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_6E8C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)), (sp > 0) ? stk[sp - 1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6E92;
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x08AAu, _w); }
L_6E92: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = (uint16_t)(vm->tmp & 0xFFFFu);
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0xFFFFu;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ds, _a, ((uint32_t)_h << 16) | _lo); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-30)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = 0x0009u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x588Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 14u), _v); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1FE8u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6EA4;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (4));
L_6EA4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x8054u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x596Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_6EA8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6EB8;
    stk[sp++] = 0xDDFCu;
    stk[sp++] = 0x7FFFu;
    stk[sp++] = 0x8044u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1B20u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (uint16_t)((int)vm->bp + (6)); vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)vm38cd_rd16(vm, vm->ss, _a) + (-1))); }
    goto L_6EA8;
L_6EB8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x8054u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 18u), _v); }
    { st = call_sub(vm, 0x1055u, 0x2150u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x588Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0008u;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-28))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x4F8Du);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)));
    stk[sp++] = 0xDDFCu;
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_6ECB;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (4));
    stk[sp++] = 0x0000u;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { st = call_sub(vm, 0x1055u, 0x2150u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_6ECB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x39E8u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)));
    stk[sp++] = 0xFFFFu;
    { uint16_t _bh = (sp > 0) ? stk[--sp] : 0u, _bl = (sp > 0) ? stk[--sp] : 0u, _ah = (sp > 0) ? stk[--sp] : 0u, _al = (sp > 0) ? stk[--sp] : 0u; uint32_t _r = (((uint32_t)_ah << 16) | _al) - (((uint32_t)_bh << 16) | _bl); stk[sp++] = (uint16_t)(_r & 0xFFFFu); stk[sp++] = (uint16_t)((_r >> 16) & 0xFFFFu); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (4));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0x0190u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_6EDC; }
    stk[sp++] = 0x0000u;
    goto L_6EE3;
L_6EDC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1B20u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6EE1;
    stk[sp++] = 0xFFFFu;
    goto L_6EE3;
L_6EE1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_6EE3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { st = call_sub(vm, 0x1055u, 0x2150u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x000Au;
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0086u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)));
    { st = call_sub(vm, 0x1055u, 0x1FBEu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (6));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0x0190u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_6EF8; }
    stk[sp++] = 0x0000u;
    goto L_6EFF;
L_6EF8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1B20u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6EFD;
    stk[sp++] = 0xFFFFu;
    goto L_6EFF;
L_6EFD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_6EFF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { st = call_sub(vm, 0x1055u, 0x2150u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0006u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0006u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6F0C;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), _w); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (6));
    stk[sp++] = 0x0005u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)), _w); }
L_6F0C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0008u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)), _w); }
    stk[sp++] = 0x0007u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)), _w); }
    stk[sp++] = 0x0001u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), _w); }
    stk[sp++] = 0x0002u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), _w); }
    stk[sp++] = 0x0003u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _w); }
    stk[sp++] = 0x0004u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _w); }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _w); }
    stk[sp++] = 0x0006u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x596Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1B20u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_6F2A;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-42)), (sp > 0) ? stk[sp - 1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_6F2A;
    stk[sp++] = 0x0008u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)), _w); }
L_6F2A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-38));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { st = call_sub(vm, 0x1055u, 0x2150u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = (uint16_t)((int)vm->bp + (-22));
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    stk[sp++] = (uint16_t)((int)vm->bp + (-26));
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x80E0u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x05D0u);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (6));
    stk[sp++] = 0x5629u;
    stk[sp++] = 0x0014u;
    stk[sp++] = 0xDD0Fu;
    stk[sp++] = 0xDDFCu;
    stk[sp++] = 0x7849u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_6F47;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-50)));
    { st = call_sub(vm, 0x1055u, 0x0AC6u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (3))); }
L_6F47: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x31E8u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-42)));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0008u;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (6));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_6F52;
    goto L_6F63;
L_6F52: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
L_6F54: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_6F63; }
    stk[sp++] = 0xFFFFu;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (0)), _w); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (6)); vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)vm38cd_rd16(vm, vm->ss, _a) + (2))); }
    goto L_6F54;
L_6F63: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xFD23u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-42)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)(_b + _i)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (6));
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
L_6F6E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_6F7E; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x0190u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_6F7B; }
L_6F7B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_6F6E;
L_6F7E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_6F81;
L_6F81: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { st = call_sub(vm, 0x1055u, 0x2150u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x176Eu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-42)));
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(vm->tmp & 0xFFFFu), _w); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (6));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (20)));
    { st = call_sub(vm, 0x1055u, 0x7A58u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (16)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1B20u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x01FEu;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (0)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (20)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 96u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (18)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 98u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 80u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 98u)); }
    { st = call_sub(vm, 0x1055u, 0x732Eu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-46)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x2955u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-42)));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)), _w); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
L_6FBA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 82u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_6FCD; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 98u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_6FCA; }
    stk[sp++] = 0x0001u;
    goto L_6FCE;
L_6FCA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_6FBA;
L_6FCD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_6FCE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x1079u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-42)));
    stk[sp++] = 0x0008u;
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x05D0u);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
L_6FD6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x5629u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = 0x0006u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (3))); }
    goto L_702C;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x596Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0xDD8Bu;
L_6FE4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xDDFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x0000u, 0x0000u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x7038u: goto L_7038; case 0x7096u: goto L_7096; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = 0x0007u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_6FF8; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = 0x0002u;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_6FF4; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_6FF4: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_7007;
L_6FF8: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1B20u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_7007;
    stk[sp++] = 0x2D55u;
L_6FFF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x7FFFu;
    stk[sp++] = 0xDDFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    goto L_701A;
L_7007: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0x8CFCu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _fs = (sp > 0) ? stk[--sp] : 0u, _fo = (sp > 0) ? stk[--sp] : 0u; uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; if (_fs != 0u || _fo != 0u) { st = call_sub(vm, _fs, _fo, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } stk[sp++] = (uint16_t)(cr & 0xFFFFu); } else { stk[sp++] = 0u; } }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0xB8E8u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x7015u; } goto L_6FD6; }
L_7015: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd8(vm, vm->ds, (uint16_t)((int)_a + (2))); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x701Au; } goto L_6FE4; }
L_701A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x7038u: goto L_7038; case 0x7096u: goto L_7096; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x701Du; } goto L_7007; }
L_701D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_7020;
    stk[sp++] = 0xFC8Eu;
    goto L_7021;
L_7020: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x2D55u;
L_7021: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x7023u; } goto L_6FFF; }
L_7023: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x7038u: goto L_7038; case 0x7096u: goto L_7096; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = 0xAA06u;
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x7028u; } goto L_7007; }
L_7028: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x702Bu; } goto L_6FFF; }
L_702B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x7038u: goto L_7038; case 0x7096u: goto L_7096; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_702C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x7038u;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { st = call_sub(vm, 0x1055u, 0x3852u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 24u), _v); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_703A;
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x7038u: goto L_7038; case 0x7096u: goto L_7096; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_7038: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), _w); }
L_703A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-46)));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-46)));
    { uint16_t _a = (uint16_t)((int)vm->bp + (-30)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-46)));
    { uint16_t _a = (uint16_t)((int)vm->bp + (-36)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-46)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-48)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-48)));
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 16u), _v); }
    stk[sp++] = 0x0008u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x704Au; } goto L_704A; }
L_704A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x7F81u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-44)));
    vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + (-148)), 0u);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
L_7050: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 96u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x1055u, 0x7A58u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_7061;
    stk[sp++] = 0x0007u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a % _b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    goto L_7062;
L_7061: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0002u;
L_7062: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0004u;
    stk[sp++] = 0x8044u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1B20u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x706Au; } goto L_7050; }
L_706A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { st = call_sub(vm, 0x1055u, 0x732Eu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-48)));
    stk[sp++] = 0x0008u;
    { st = call_sub(vm, 0x1055u, 0x7A58u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)), _w); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xC77Fu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-44)));
    { st = call_sub(vm, 0x3B1Au, 0x332Au, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _bh = (sp > 0) ? stk[--sp] : 0u, _bl = (sp > 0) ? stk[--sp] : 0u, _ah = (sp > 0) ? stk[--sp] : 0u, _al = (sp > 0) ? stk[--sp] : 0u; uint32_t _r = (((uint32_t)_ah << 16) | _al) + (((uint32_t)_bh << 16) | _bl); stk[sp++] = (uint16_t)(_r & 0xFFFFu); stk[sp++] = (uint16_t)((_r >> 16) & 0xFFFFu); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _w); }
L_7078: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0x000Au;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    stk[sp++] = 0x000Du;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a / _b); }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (sp > 0) ? stk[sp - 1] : 0u);
    goto L_708A;
    stk[sp++] = 0x0001u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _w); }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x7038u: goto L_7038; case 0x7096u: goto L_7096; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    stk[sp++] = 0x000Bu;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _w); }
L_7089: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) { case 0x7038u: goto L_7038; case 0x7096u: goto L_7096; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_708A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x7096u;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-50)));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (498))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    goto L_7089;
L_7096: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)), _w); }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
L_709E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-34)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_70D0; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_70CD; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-28)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
L_70CD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_709E;
L_70D0: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_70D5;
    goto L_7078;
L_70D5: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <= (uint32_t)cmp_b) : (cmp_a <= cmp_b)); if (_tk) goto L_70DC; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_70DC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)), (sp > 0) ? stk[sp - 1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_70E2;
    goto L_7078;
L_70E2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-48)));
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xDD0Fu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-44)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_70EE;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (8));
    stk[sp++] = 0x0001u;
    stk[sp++] = 0xBE8Bu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
L_70EE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 96u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (3));
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x3A4Fu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-44)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (29013));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 96u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _w); }
    stk[sp++] = 0x0000u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (sp > 0) ? stk[sp - 1] : 0u);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
L_7108: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 82u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_7130; }
L_710F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 98u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_7119; }
    stk[sp++] = 0x0001u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _w); }
L_7119: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_712D;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 80u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_7126; }
    stk[sp++] = 0xFFFFu;
    goto L_712A;
L_7126: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x7128u; } goto L_710F; }
L_7128: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
L_712A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x712Cu; } goto L_710F; }
L_712C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
L_712D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_7108;
L_7130: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_713E;
L_7133: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 82u);
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 0u)); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x68DAu: goto L_68DA; case 0x68E3u: goto L_68E3; case 0x6923u: goto L_6923; case 0x6988u: goto L_6988; case 0x698Bu: goto L_698B; case 0x6994u: goto L_6994; case 0x69B1u: goto L_69B1; case 0x69B4u: goto L_69B4; case 0x69D0u: goto L_69D0; case 0x69D2u: goto L_69D2; case 0x69E3u: goto L_69E3; case 0x69EDu: goto L_69ED; case 0x69F6u: goto L_69F6; case 0x6A11u: goto L_6A11; case 0x6A4Cu: goto L_6A4C; case 0x6A50u: goto L_6A50; case 0x6A9Fu: goto L_6A9F; case 0x6AA2u: goto L_6AA2; case 0x6AA4u: goto L_6AA4; case 0x6AAAu: goto L_6AAA; case 0x6B07u: goto L_6B07; case 0x6B2Du: goto L_6B2D; case 0x6B38u: goto L_6B38; case 0x6B67u: goto L_6B67; case 0x6B95u: goto L_6B95; case 0x6BABu: goto L_6BAB; case 0x6BB8u: goto L_6BB8; case 0x6BBAu: goto L_6BBA; case 0x6CE4u: goto L_6CE4; case 0x6D73u: goto L_6D73; case 0x6DC3u: goto L_6DC3; case 0x6DC7u: goto L_6DC7; case 0x6DE5u: goto L_6DE5; case 0x6DFFu: goto L_6DFF; case 0x6E47u: goto L_6E47; case 0x6E74u: goto L_6E74; case 0x6E77u: goto L_6E77; case 0x7015u: goto L_7015; case 0x701Au: goto L_701A; case 0x701Du: goto L_701D; case 0x7023u: goto L_7023; case 0x7028u: goto L_7028; case 0x702Bu: goto L_702B; case 0x704Au: goto L_704A; case 0x706Au: goto L_706A; case 0x7128u: goto L_7128; case 0x712Cu: goto L_712C; case 0x7151u: goto L_7151; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 1u);
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    goto L_7154;
L_713E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 82u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 80u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_7154; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 98u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 82u)); }
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x7151u; } goto L_7133; }
L_7151: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
L_7154: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0DBDu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-46)));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (14))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { st = call_sub(vm, 0x3B1Au, 0x30C0u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (10));
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _w); }
L_715E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 82u)); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_716E; }
    stk[sp++] = 0xFFFFu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 98u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-26)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_715E;
L_716E: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 82u), _v); }
    stk[sp++] = 0xDDFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x294Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { uint16_t _h = (sp > 0) ? stk[--sp] : 0u, _lo = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), ((uint32_t)_h << 16) | _lo); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-34));
    stk[sp++] = 0xDDFCu;
    { st = call_sub(vm, 0x0000u, 0x0000u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x3B1Au, 0x30C0u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x3B1Au, 0x332Au, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x1055u, 0x0AC6u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    stk[sp++] = 0xDDFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x596Eu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = (uint16_t)((int)vm->bp + (-42));
    stk[sp++] = (uint16_t)((int)vm->bp + (-34));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1B20u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0xDDFCu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 12u), _v); }
    { uint16_t _ov = vm38cd_rd16(vm, vm->ds, 0x8054u); vm->tmp = _ov; vm38cd_wr16(vm, vm->ds, 0x8054u, (uint16_t)((int)_ov + (-105))); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 300u), _v); }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-12288)); vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)vm38cd_rd16(vm, vm->ss, _a) + (-92))); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-46)));
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_719D; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_719F;
L_719D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (10));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
L_719F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { st = call_sub(vm, 0x1055u, 0x7A58u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x0002u;
    stk[sp++] = 0x0080u;
    stk[sp++] = 0x0020u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1B20u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _a); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x08A8u;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (0)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 96u), _v); }
    stk[sp++] = 0x0002u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 80u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-48)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-46)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-48)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x508Cu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-46)));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), _w); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (10));
    stk[sp++] = 0x0007u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a % _b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0004u;
    stk[sp++] = 0x8044u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x1B20u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_a + 96u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { st = call_sub(vm, 0x1055u, 0x732Eu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-48)));
    stk[sp++] = 0x0008u;
    { st = call_sub(vm, 0x1055u, 0x7A58u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xDF10u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-46)));
    stk[sp++] = 0x0000u;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_2078_5676(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 240u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 240u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9240u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v != 0u) goto L_5688; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9240u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x9240u, (uint8_t)(_v & 0xFFu)); }
L_5688: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9240u);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v != 0u) goto L_5694; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x9240u);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x9240u, (uint8_t)(_v & 0xFFu)); }
L_5694: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x2ED6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (sp > 0) ? stk[sp - 1] : 0u);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v != 0u) goto L_569D; }
    stk[sp++] = 0x0000u;
    goto L_56FF;
L_569D: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0191u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-838));
    { st = call_sub_ostk(vm, 0x1055u, 0x6F4Cu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0006u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-36));
    { st = call_sub_ostk(vm, 0x1055u, 0x6F4Cu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x2238u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[sp - 1] : 0u; stk[sp++] = _v; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-422)), _v); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x750Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _v); }
L_56B2: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a == (int16_t)_b); } if (_tk) goto L_56C2; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-838));
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _p = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _p; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_p + 1u)); }
    stk[sp++] = (uint16_t)(vm->tmp & 0xFFFFu);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x750Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
    goto L_56B2;
L_56C2: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-422)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-36)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_56E4; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0x0004u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x596Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[sp - 1] : 0u; stk[sp++] = _v; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-421)), _v); }
    stk[sp++] = 0x4504u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x44F4u;
    stk[sp++] = 0x158Au;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-421)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-34));
    stk[sp++] = (uint16_t)((int)vm->bp + (-838));
    { st = call_sub_ostk(vm, 0x1055u, 0x7286u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_56E4: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0050u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-420)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x2920u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[sp - 1] : 0u; stk[sp++] = _v; }
    stk[sp++] = 0x4E20u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x2814u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x596Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-36));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x217Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x21A8u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-420)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 7) ? sp : 7; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x405Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0001u;
L_56FF: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_2078_1c04(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x91F7u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1C16;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x91F7u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    vm38cd_wr8(vm, vm->ds, 0x91F7u, (uint8_t)(((sp > 0) ? stk[--sp] : 0u) & 0xFFu));
L_1C16: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x1112u;
    stk[sp++] = 0x8790u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0x0008u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x63C6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (sp > 0) vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), stk[sp - 1]);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1C23;
    stk[sp++] = 0x0001u;
    goto L_1C5B;
L_1C23: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    stk[sp++] = 0x0005u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int16_t)_a; cmp_b = (int16_t)_b; cmp_v = 1; cmp_u = 0; }
    { int _t = 0; if (cmp_v) { _t = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); cmp_v = 0; } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _t = ((int16_t)_a >= (int16_t)_b); } if (_t) goto L_1C30; }
    stk[sp++] = 0x0014u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5C02u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (sp > 0) vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), stk[sp - 1]);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1C30;
    goto L_1C37;
L_1C30: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9216u);
    stk[sp++] = 0x001Eu;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int16_t)_a; cmp_b = (int16_t)_b; cmp_v = 1; cmp_u = 0; }
    { int _t = 0; if (cmp_v) { _t = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); cmp_v = 0; } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _t = ((int16_t)_a >= (int16_t)_b); } if (_t) goto L_1C3A; }
L_1C37: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    goto L_1C5B;
L_1C3A: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0004u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5C1Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (sp > 0) vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), stk[sp - 1]);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (4)); }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (sp > 0) ? stk[--sp] : 0u);
L_1C40: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int16_t)_a; cmp_b = (int16_t)_b; cmp_v = 1; cmp_u = 0; }
    { int _t = 0; if (cmp_v) { _t = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); cmp_v = 0; } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _t = ((int16_t)_a >= (int16_t)_b); } if (_t) goto L_1C5A; }
    stk[sp++] = 0x8790u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0x435Eu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x0004u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a % _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)_l; stk[sp++] = (uint16_t)(_l >> 16); }
    { uint16_t _fs = (sp > 0) ? stk[--sp] : 0u, _fo = (sp > 0) ? stk[--sp] : 0u; uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; if (_fs != 0u || _fo != 0u) { st = call_sub_ostk(vm, _fs, _fo, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } } else { stk[sp++] = 0u; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1C57;
    stk[sp++] = 0x0001u;
    goto L_1C5B;
L_1C57: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _o = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _o; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_o + 1u)); }
    goto L_1C40;
L_1C5A: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_1C5B: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u);
    vm->sp = _saved_sp; vm->bp = _saved_bp;
    return VM38CD_OK;
}

/* V88 mod07 2078:0E30 (0x215B0) fidx=1 bx=0x0ED2 */
Vm38cdStatus decomp_2078_0e30(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    int _cb_stk[32]; int _cb_sp = 0;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 128u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 128u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    Vm38cdStatus st = VM38CD_OK;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0;
    stk[sp++] = 0x0003u;
    stk[sp++] = 0x0208u;
    stk[sp++] = 0x9380u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x04BCu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x2DC0u;
    stk[sp++] = 0x9342u;
    { uint16_t _ca[16] = {0}; int _an = (sp >= 6) ? 6 : sp; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x091Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x2DC0u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp - 24), _w); }
    stk[sp++] = 0x1E00u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp - 40), _w); }
    stk[sp++] = 0x2280u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp - 38), _w); }
    stk[sp++] = 0x2820u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp - 36), _w); }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp - 28), _w); }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp - 26), _w); }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp - 22), _w); }
L_0E5A: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 22));
    stk[sp++] = 0x0005u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (uint32_t)_a; cmp_b = (uint32_t)_b; cmp_u = 1; cmp_v = 1; }
    { int _t = cmp_v ? (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)) : 0; cmp_v = 0; if (_t) goto L_0ECD; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 40));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 22));
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a % _b); }
    stk[sp++] = 0x0240u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp - 34), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 38));
L_0E6B:
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 22));
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a % _b); }
    stk[sp++] = 0x01E0u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) { case 1: goto L_0E79; case 2: goto L_0EA8; case 3: goto L_0EAB; case 4: goto L_0EB2; default: break; } }
    else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp - 32), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 36));
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 1; goto L_0E6B; }
L_0E79:
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp - 30), _w); }
    stk[sp++] = 0x5000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 24));
    stk[sp++] = 0x9380u;
    { uint16_t _ca[16] = {0}; int _an = (vm->enable_switch_w && sp >= 1) ? 1 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x05F6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x9380u;
    { uint16_t _ca[16] = {0}; int _an = (vm->enable_switch_w && sp >= 1) ? 1 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x05F6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp >= 5) ? 5 : sp; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x1055u, 0x0099u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 34));
    stk[sp++] = 0x9380u;
    { uint16_t _ca[16] = {0}; int _an = (vm->enable_switch_w && sp >= 1) ? 1 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x05F6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0004u;
    stk[sp++] = 0x0030u;
    stk[sp++] = 0x0018u;
    stk[sp++] = 0x0048u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
L_0E8F:
    stk[sp++] = 0x0080u;
    stk[sp++] = 0x00A0u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 24));
    stk[sp++] = 0x9380u;
    { uint16_t _ca[16] = {0}; int _an = (vm->enable_switch_w && sp >= 1) ? 1 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x05F6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp >= 11) ? 11 : sp; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x1055u, 0x0107u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) { case 1: goto L_0E79; case 2: goto L_0EA8; case 3: goto L_0EAB; case 4: goto L_0EB2; default: break; } }
    else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 32));
L_0E99:
    stk[sp++] = 0x9380u;
    { uint16_t _ca[16] = {0}; int _an = (vm->enable_switch_w && sp >= 1) ? 1 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x05F6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0004u;
    stk[sp++] = 0x0028u;
    stk[sp++] = 0x0018u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 26));
    if (_cb_sp > 0) { switch (_cb_stk[--_cb_sp]) { case 1: goto L_0E79; case 2: goto L_0EA8; case 3: goto L_0EAB; case 4: goto L_0EB2; default: break; } }
    else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0088u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 28));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 2; goto L_0E8F; }
L_0EA8:
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 30));
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 3; goto L_0E99; }
L_0EAB:
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + 8);
    stk[sp++] = 0x0060u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 28));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    { if (_cb_sp < 32) _cb_stk[_cb_sp++] = 4; goto L_0E8F; }
L_0EB2:
    stk[sp++] = 0x0008u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0x00A0u;
    stk[sp++] = 0x0080u;
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp - 24));
    stk[sp++] = 0x9380u;
    { uint16_t _ca[16] = {0}; int _an = (vm->enable_switch_w && sp >= 1) ? 1 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x05F6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp >= 8) ? 8 : sp; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x56EEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _a = (uint16_t)((int)vm->bp - 28); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_ov + 8)); }
    { uint16_t _a = (uint16_t)((int)vm->bp - 26); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)((int)_ov + 8)); }
    stk[sp++] = 0x0014u;
    { uint16_t _ca[16] = {0}; int _an = (sp >= 1) ? 1 : sp; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x2078u, 0x05D6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_0ECA; }
    goto L_0ECD;
L_0ECA:
    { uint16_t _a = (uint16_t)((int)vm->bp - 22); uint16_t _ov = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _ov; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_ov + 1u)); }
    goto L_0E5A;
L_0ECD:
    stk[sp++] = 0x0001u;
    { uint16_t _ca[16] = {0}; int _an = (sp >= 1) ? 1 : sp; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x37C4u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    (void)cmp_v;
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

