/* Main.exe 38CD P-Code 1:1 Pure-C Decompilation — mod20 (18 functions) */
#include "../pcode_decomp_internal.h"

/* 77) 31CA:0000 (0x31CA0, Mod 20, 7 insns) — crect_4arg(&DS:941A, 16, 280, 376, 216) (V50) */
Vm38cdStatus decomp_31ca_0000(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x941Au, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 78) 31CA:4410 (0x360B0, Mod 20, 7 insns) — DS:94CA = 0x2BE00000 + 0xF5600000 (V50) */
Vm38cdStatus decomp_31ca_4410(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t sum = (uint32_t)(0x2BE00000u + 0xF5600000u);
    vm38cd_wr32(vm, vm->ds, 0x94CAu, sum);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 248) 31CA:5372 (0x37012, Mod 20, 3 insns) — static init 31CA:43FA + 31CA:4410 (V57) */
Vm38cdStatus decomp_31ca_5372(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3609Au, NULL, 0u, &r);
    if (st != VM38CD_OK) return st;
    st = vm38cd_call(vm, 0x360B0u, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 249) 31CA:031A (0x31FBA, Mod 20, 5 insns) — 43B3:09D0(oid) >> 4 (V57) */
Vm38cdStatus decomp_31ca_031a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t oid = (nargs > 0) ? args[0] : 0u;
    uint16_t pol = call_w16_1(vm, 0x43B3u, 0x09D0u, oid);
    if (out_ret) *out_ret = (uint16_t)(pol >> 4);
    return VM38CD_OK;
}

/* 250) 31CA:449A (0x3613A, Mod 20, 7 insns) — *(u16*)(*(u16*)(43B3:707A(DS:9496, arg0) + 53) + 0x2C) (V57) */
Vm38cdStatus decomp_31ca_449a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t idx  = (nargs > 0) ? args[0] : 0u;
    uint16_t base = vm38cd_rd16(vm, vm->ds, 0x9496u);
    uint16_t ptr  = call_w16_2(vm, 0x43B3u, 0x707Au, base, idx);
    uint16_t sub  = vm38cd_rd16(vm, vm->ds, (uint16_t)(ptr + 53u));
    if (out_ret) *out_ret = vm38cd_rd16(vm, vm->ds, (uint16_t)(sub + 0x2Cu));
    return VM38CD_OK;
}

/* 251) 31CA:3ADE (0x3577E, Mod 20, 11 insns) — (43B3:07D8(oid) + 43B3:09D0(oid)) >= 140 ? 1 : 0 (V57) */
Vm38cdStatus decomp_31ca_3ade(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t oid = (nargs > 0) ? args[0] : 0u;
    uint16_t war = call_w16_1(vm, 0x43B3u, 0x07D8u, oid);
    uint16_t pol = call_w16_1(vm, 0x43B3u, 0x09D0u, oid);
    if (out_ret) *out_ret = ((uint16_t)(war + pol) >= 140u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 252) 31CA:1062 (0x32D02, Mod 20, 14 insns) — ai_officer_commander_qual_31ca_1062 (V43/V57) */
Vm38cdStatus decomp_31ca_1062(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t oid = (nargs > 0) ? args[0] : 0u;
    uint16_t a = call_w16_1(vm, 0x43B3u, 0x0886u, oid);
    uint16_t b = call_w16_1(vm, 0x43B3u, 0x07D8u, oid);
    uint16_t c = call_w16_1(vm, 0x43B3u, 0x0B08u, oid);
    if (out_ret) *out_ret = ((uint16_t)(a + b + c) >= 210u) ? 1u : 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_2f1a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a3 = (nargs > 3) ? args[3] : 0u;
    uint16_t r = call_w16_4(vm, 0x31CAu, 0x2EACu, a0, a1, a3, 2u);
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_2a7a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t c0 = call_w16_1(vm, 0x43B3u, 0x1092u, a0);
    uint16_t c1 = call_w16_1(vm, 0x43B3u, 0x1092u, a1);
    uint16_t v = (uint16_t)(call_w16_1(vm, 0x43B3u, 0x0886u, a0) >> 2);
    v = (uint16_t)(v + (uint16_t)(call_w16_1(vm, 0x43B3u, 0x0A6Cu, a0) >> 3));
    v = (uint16_t)(v + (uint16_t)(call_w16_2(vm, 0x43B3u, 0x19D6u, c0, c1) / 5u));
    v = (uint16_t)(v + (uint16_t)(a2 / 250u));
    uint16_t r = call_w16_2(vm, 0x3B1Au, 0x596Eu, v, 100u);
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_2250(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t r = 0u;
    if (call_w16_1(vm, 0x43B3u, 0x0D12u, a0) < 100u) {
        if (a0 == 1u) {
            (void)call_w16_2(vm, 0x28FDu, 0x611Eu, a1, 207u);
            (void)call_w16_2(vm, 0x2078u, 0x05C2u, 0x0018u, 0u);
            (void)call_w16_2(vm, 0x28FDu, 0x611Eu, a0, 208u);
            (void)call_w16_2(vm, 0x43B3u, 0x0D9Cu, a0, 1u);
            (void)call_w16_1(vm, 0x28FDu, 0x5D7Au, 209u);
        } else {
            (void)call_w16_4(vm, 0x31CAu, 0x219Eu, a1, a0, 187u, 186u);
        }
        r = 1u;
    }
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_2768(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t r = 0xFFFFu;
    if (a1 < 3u) {
        uint16_t c = call_w16_1(vm, 0x43B3u, 0x10D2u, a0);
        if (c != 0xFFFFu) {
            uint16_t cnt = call_w16_4(vm, 0x28FDu, 0x655Cu, 1u, c, 0x8790u, 0u);
            if (cnt != 0u) {
                (void)call_w16_3(vm, 0x43B3u, 0x15C8u, 0x8790u, 3u, 1u);
                uint16_t best = vm38cd_rd16(vm, vm->ds, 0x8790u);
                if (call_w16_1(vm, 0x43B3u, 0x09D0u, best) >= 70u) {
                    r = best;
                }
            }
        }
    }
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_4522(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t r = 0u;
    if ((uint16_t)(a0 << 1) <= a1) {
        r = (a2 != 0u) ? 2u : 0u;
    } else if (a0 >= (uint16_t)(a1 << 1)) {
        if (vm38cd_rd16(vm, vm->ds, 0x94BEu) != 0u) {
            r = (a2 == 1u) ? 0u : 1u;
        } else {
            r = 1u;
        }
    } else {
        if (a2 != 0u) {
            r = (vm38cd_rd16(vm, vm->ds, 0x94BEu) != 0u) ? 2u : 0u;
        } else {
            r = 1u;
        }
    }
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_5166(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    (void)call_sub(vm, 0x31CAu, 0x50ECu, NULL, 0u, NULL);
    if (call_w16_1(vm, 0x43B3u, 0x4CA6u, 0u) == 0u &&
        call_w16_1(vm, 0x43B3u, 0x4CA6u, 1u) == 0u) {
        (void)call_sub(vm, 0x31CAu, 0x511Au, NULL, 0u, NULL);
        (void)call_w16_1(vm, 0x3B1Au, 0x0456u, 0x938Cu);
        for (uint16_t i = 0u; i < 10u; i++) {
            (void)call_w16_2(vm, 0x31CAu, 0x5032u, 0u, (uint16_t)(10u - i));
            (void)call_w16_2(vm, 0x31CAu, 0x5032u, 1u, (uint16_t)(10u - i));
            uint32_t ok = 0u;
            (void)call_sub(vm, 0x31CAu, 0x509Eu, NULL, 0u, &ok);
            if ((ok & 0xFFFFu) == 0u) break;
        }
        (void)call_w16_1(vm, 0x3B1Au, 0x0456u, 0x938Cu);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_4722(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    int16_t x0 = (int16_t)call_w16_1(vm, 0x43B3u, 0x4850u, a0);
    int16_t y0 = (int16_t)call_w16_1(vm, 0x43B3u, 0x485Eu, a0);
    int16_t x1 = (int16_t)call_w16_1(vm, 0x43B3u, 0x4850u, a1);
    int16_t y1 = (int16_t)call_w16_1(vm, 0x43B3u, 0x485Eu, a1);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x30u), 1u);
    if (vm38cd_rd16(vm, vm->ds, (uint16_t)(a1 + 0x30u)) == 0u) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + 0x30u), 1u);
    }
    uint16_t dir;
    if (y0 != y1) {
        dir = (y0 < y1) ? 1u : 0u;
    } else {
        dir = (x0 < x1) ? 2u : 3u;
    }
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a0 + 0x1Eu), dir);
    uint16_t opp = (uint16_t)(vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x1Eu)) ^ 1u);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + 0x1Eu), opp);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_3748(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t clan = call_w16_1(vm, 0x43B3u, 0x21A8u, a0);
    uint16_t cnt = 0u;
    for (uint16_t i = 0u; i < 2u; i++) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + cnt * 2u), i);
        cnt++;
    }
    if (call_w16_1(vm, 0x43B3u, 0x18BAu, clan) != 0u) {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + cnt * 2u), 2u); cnt++;
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + cnt * 2u), 3u); cnt++;
    } else {
        vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + cnt * 2u), 4u); cnt++;
    }
    vm38cd_wr16(vm, vm->ds, (uint16_t)(a1 + cnt * 2u), 0xFFFFu);
    if (out_ret) *out_ret = cnt;
    return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_32aa(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t res = 1u;
    if (a1 != 2u) {
        uint16_t saved = vm38cd_rd16(vm, vm->ds, 0xC1F0u);
        vm38cd_wr16(vm, vm->ds, 0xC1F0u, 100u);
        uint16_t stat = call_w16_1(vm, 0x43B3u, 0x0A6Cu, a0);
        (void)call_w16_2(vm, 0x3B1Au, 0x5B0Cu, 0xC1F0u, stat);
        res = (uint16_t)(vm38cd_rd16(vm, vm->ds, 0xC1F0u) / 10u);
        vm38cd_wr16(vm, vm->ds, 0xC1F0u, saved);
    }
    if (out_ret) *out_ret = res;
    return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_3c68(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t v = (uint16_t)((call_w16_1(vm, 0x43B3u, 0x09D0u, a2) >> 2) +
                            (call_w16_1(vm, 0x43B3u, 0x0D12u, a2) >> 1));
    uint16_t saved = vm38cd_rd16(vm, vm->ds, 0xC1F0u);
    vm38cd_wr16(vm, vm->ds, 0xC1F0u, 100u);
    uint16_t stat = call_w16_1(vm, 0x43B3u, 0x257Cu, a1);
    (void)call_w16_2(vm, 0x3B1Au, 0x5B0Cu, 0xC1F0u, stat);
    uint16_t rem = vm38cd_rd16(vm, vm->ds, 0xC1F0u);
    vm38cd_wr16(vm, vm->ds, 0xC1F0u, saved);
    v = (uint16_t)(v + (rem >> 2));
    if (call_w16_1(vm, 0x43B3u, 0x1336u, a2) != 0u) {
        v = (uint16_t)(v + 10u);
    }
    uint16_t r = call_w16_2(vm, 0x3B1Au, 0x596Eu, v, 100u);
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

Vm38cdStatus decomp_31ca_526a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x34ECu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[sp - 1] : 0u; stk[sp++] = _v; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x94B8u, _v); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x1C74u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x9460u, _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x34ECu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[sp - 1] : 0u; stk[sp++] = _v; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x94BAu, _v); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x1C74u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x9462u, _v); }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x38EAu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x38EAu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a >= (int16_t)_b); } if (_tk) goto L_5295; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x3840u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x3840u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a >= (int16_t)_b); } if (_tk) goto L_5291; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_v + (1)); }
L_5291: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_5295; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_v + (1)); }
L_5295: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x94C4u, _v); }
    { st = call_sub_ostk(vm, 0x31CAu, 0x4428u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0252u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v != 0u) goto L_52A3; }
    stk[sp++] = 0x0000u;
    goto L_52A8;
L_52A3: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { st = call_sub_ostk(vm, 0x4C33u, 0x545Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_52A8: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x94C0u, _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x94C0u);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_w + (536)); }
    { if (sp > 0) sp--; }
    stk[sp++] = 0xFFFFu;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x94C6u, _v); }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x94CEu, (uint8_t)(_v & 0xFFu)); }
    stk[sp++] = 0x0018u;
    stk[sp++] = 0x9380u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x04BCu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { if (!vm->enable_ret_quote) { if (out_ret) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; } }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

