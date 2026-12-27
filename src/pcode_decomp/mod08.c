/* Main.exe 38CD P-Code 1:1 Pure-C Decompilation — mod08 (47 functions) */
#include "../pcode_decomp_internal.h"

/* 5) 2078:4660 (0x24DE0, Mod 8, 31 insns) */
Vm38cdStatus decomp_2078_4660(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t unit_id = (nargs > 0) ? args[0] : 0u;
    uint16_t mor = call_w16_1(vm, 0x43B3u, 0x397Eu, unit_id);
    uint16_t penalty = (uint16_t)(((uint16_t)(100u - mor)) / 40u);

    uint16_t ap = 8u;
    uint16_t sub_args[2] = { (uint16_t)(vm->bp - 22u), penalty };
    uint32_t dummy = 0u;
    (void)call_sub(vm, 0x3B1Au, 0x5B0Cu, sub_args, 2u, &dummy);

    uint16_t tile = call_w16_1(vm, 0x43B3u, 0x3572u, unit_id);
    if (call_w16_1(vm, 0x18A6u, 0x1C62u, tile) != 0u) {
        uint16_t oid = call_w16_1(vm, 0x43B3u, 0x35FAu, unit_id);
        if (call_w16_1(vm, 0x43B3u, 0x136Cu, oid) != 0u) ap++;
    } else {
        uint16_t oid = call_w16_1(vm, 0x43B3u, 0x35FAu, unit_id);
        if (call_w16_1(vm, 0x43B3u, 0x07D8u, oid) >= 80u) ap++;
    }
    uint16_t wr_args[2] = { unit_id, ap };
    uint32_t ret = 0u;
    (void)call_sub(vm, 0x43B3u, 0x3B00u, wr_args, 2u, &ret);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 329..332) mod08_seg2078 (+4 -> 6/71) */
Vm38cdStatus decomp_2078_154c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_void_fwd_helper(vm, 0x20780u, out_ret); }

Vm38cdStatus decomp_2078_1556(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x91E4u, out_ret); }

Vm38cdStatus decomp_2078_43e4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) { (void)args; (void)nargs; (void)ud; return decomp_crect_4arg_helper(vm, 0x9224u, out_ret); }

/* 332) 2078:5ADA (0x2625A, Mod 8, 7 insns) — 18A6:1C62(43B3:3572(arg0)) == 0 ? 1 : 0 */
Vm38cdStatus decomp_2078_5ada(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t mid = call_w16_1(vm, 0x43B3u, 0x3572u, a0);
    uint16_t v   = call_w16_1(vm, 0x18A6u, 0x1C62u, mid);
    if (out_ret) *out_ret = (v == 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 556) 2078:174E (0x21ECE, Mod 8, 16 insns): find first empty clan slot 0..3 */
Vm38cdStatus decomp_2078_174e(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)args; (void)nargs; (void)user;
    uint32_t r = 0u;
    Vm38cdStatus st;
    for (uint16_t i = 0u; (int16_t)i < 4; i++) {
        if ((st = call_sub(vm, 0x43B3u, 0x170Eu, &i, 1, &r)) != VM38CD_OK) return st;
        if ((uint16_t)r == 0xFFFFu) {
            if (out_ret) *out_ret = i;
            return VM38CD_OK;
        }
    }
    if (out_ret) *out_ret = 0xFFFFu;
    return VM38CD_OK;
}

/* 557) 2078:652C (0x26CAC, Mod 8, 17 insns): unit has any officer with 43B3:1336 != 0 */
Vm38cdStatus decomp_2078_652c(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    return decomp_2078_4a0e(vm, args, nargs, out_ret, user);
}

/* 558) 2078:6DCE (0x2754E, Mod 8, 19 insns): unit has any officer with 43B3:0D12 < 100 */
Vm38cdStatus decomp_2078_6dce(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t u = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x35E4u, &u, 1, &r)) != VM38CD_OK) return st;
    uint16_t o = (uint16_t)r;
    while (o != 0xFFFFu) {
        if ((st = call_sub(vm, 0x43B3u, 0x0D12u, &o, 1, &r)) != VM38CD_OK) return st;
        if ((int16_t)(uint16_t)r < 100) { if (out_ret) *out_ret = 1u; return VM38CD_OK; }
        if ((st = call_sub(vm, 0x3B1Au, 0x750Au, &o, 1, &r)) != VM38CD_OK) return st;
        o = (uint16_t)r;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 559) 2078:46E2 (0x24E62, Mod 8, 14 insns): clear unit+0x14 for all 81 active units */
Vm38cdStatus decomp_2078_46e2(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)args; (void)nargs; (void)user;
    uint32_t r = 0u;
    Vm38cdStatus st;
    for (uint16_t i = 0u; (int16_t)i < 81; i++) {
        if ((st = call_sub(vm, 0x43B3u, 0x3D48u, &i, 1, &r)) != VM38CD_OK) return st;
        if ((uint16_t)r != 0u) {
            if ((st = call_sub(vm, 0x43B3u, 0x3BBAu, &i, 1, &r)) != VM38CD_OK) return st;
        }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 578) 2078:47F2 (0x24F72, Mod 8, 4 insns): call 3B1A:0446(&DS:938C, 18) */
Vm38cdStatus decomp_2078_47f2(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)args; (void)nargs; (void)user;
    uint16_t a[2] = { 0x938Cu, 18u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x3B1Au, 0x0442u, a, 2, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 579) 2078:4800 (0x24F80, Mod 8, 4 insns): call 3B1A:0446(&DS:938C, 19) */
Vm38cdStatus decomp_2078_4800(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)args; (void)nargs; (void)user;
    uint16_t a[2] = { 0x938Cu, 19u };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x3B1Au, 0x0442u, a, 2, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 585) 2078:14D2 (0x21C52, Mod 8, 5 insns): 2078:1442(a0) + 2078:148C(a0) */
Vm38cdStatus decomp_2078_14d2(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 174u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 174u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x2078u, 0x1442u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x2078u, 0x148Cu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

/* 591) 2078:153E (0x21CBE, Mod 8, 6 insns): 2078:1514(a0, a1, a2, 0) */
Vm38cdStatus decomp_2078_153e(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a[4] = {
        (nargs > 0) ? args[0] : 0u, (nargs > 1) ? args[1] : 0u,
        (nargs > 2) ? args[2] : 0u, 0u
    };
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x2078u, 0x1510u, a, 4, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 593) 2078:716A (0x278EA, Mod 8, 6 insns): if 2078:70CC(u) -> 2078:70F4(u) */
Vm38cdStatus decomp_2078_716a(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x70C8u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        if ((st = call_sub(vm, 0x2078u, 0x70F0u, &a0, 1, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 598) 2078:46FC (0x24E7C, Mod 8, 10 insns): monthly turn phase 1 sequence if 18A6:5E24 */
Vm38cdStatus decomp_2078_46fc(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)args; (void)nargs; (void)user;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x18A6u, 0x5E20u, NULL, 0, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        if ((st = call_sub(vm, 0x2078u, 0x44CAu, NULL, 0, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x2078u, 0x44B0u, NULL, 0, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x2078u, 0x44F4u, NULL, 0, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x2078u, 0x4694u, NULL, 0, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x2078u, 0x46AEu, NULL, 0, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x2078u, 0x46E2u, NULL, 0, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 600) 2078:57D6 (0x25F56, Mod 8, 10 insns): 2078:57B0(a0,a1,a2); if 43B3:3E10(a1) -> 2078:6D50(a1) */
Vm38cdStatus decomp_2078_57d6(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t a3[3] = { a0, a1, a2 };
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x57ACu, a3, 3, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x3E10u, &a1, 1, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        if ((st = call_sub(vm, 0x2078u, 0x6D4Cu, &a1, 1, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 601) 2078:6732 (0x26EB2, Mod 8, 11 insns): rumor success effect + msg 0x081D */
Vm38cdStatus decomp_2078_6732(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t ab[2] = { a0, a1 };
    uint32_t r = 0u, s1 = 0u, fmt = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x6704u, ab, 2, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x3680u, &a1, 1, &s1)) != VM38CD_OK) return st;
    uint16_t mid = 0x081Du;
    if ((st = call_sub(vm, 0x28FDu, 0x3CF2u, &mid, 1, &fmt)) != VM38CD_OK) return st;
    uint16_t af[2] = { (uint16_t)fmt, (uint16_t)s1 };
    if ((st = call_sub(vm, 0x28FDu, 0x3F04u, af, 2, &r)) != VM38CD_OK) return st;
    uint16_t buf = 0x158Au;
    if ((st = call_sub(vm, 0x28FDu, 0x5D6Au, &buf, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 605) 2078:683C (0x26FBC, Mod 8, 6 insns): agitate success effect + msg 0x081F */
Vm38cdStatus decomp_2078_683c(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t ab[2] = { (nargs > 0) ? args[0] : 0u, (nargs > 1) ? args[1] : 0u };
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x67FCu, ab, 2, &r)) != VM38CD_OK) return st;
    uint16_t mid = 0x081Fu;
    if ((st = call_sub(vm, 0x28FDu, 0x5D7Au, &mid, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 610) 2078:71F2 (0x27972, Mod 8, 18 insns): scale officer stat 072A by a1/a2 across unit */
Vm38cdStatus decomp_2078_71f2(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x35E4u, &a0, 1, &r)) != VM38CD_OK) return st;
    uint16_t o = (uint16_t)r;
    while (o != 0xFFFFu) {
        if ((st = call_sub(vm, 0x43B3u, 0x072Au, &o, 1, &r)) != VM38CD_OK) return st;
        uint16_t am[3] = { (uint16_t)r, a1, a2 };
        if ((st = call_sub(vm, 0x3B1Au, 0x5A0Eu, am, 3, &r)) != VM38CD_OK) return st;
        uint16_t as[2] = { o, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x07C6u, as, 2, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x3B1Au, 0x750Au, &o, 1, &r)) != VM38CD_OK) return st;
        o = (uint16_t)r;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 624) 2078:620C (0x2698C, Mod 8, 14 insns): dispatch 61FA/61D6 + 49CC(a0, 3, 5) */
Vm38cdStatus decomp_2078_620c(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t ab[2] = { a0, a1 };
    uint32_t r = 0u;
    Vm38cdStatus st;
    if (a2 != 0u) {
        if ((st = call_sub(vm, 0x2078u, 0x61F6u, ab, 2, &r)) != VM38CD_OK) return st;
    } else {
        if ((st = call_sub(vm, 0x2078u, 0x61D2u, ab, 2, &r)) != VM38CD_OK) return st;
    }
    uint16_t a3[3] = { a0, 3u, 5u };
    if ((st = call_sub(vm, 0x2078u, 0x49C8u, a3, 3, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 626) 2078:19F2 (0x22172, Mod 8, 19 insns): Imperial Court AI strategic turn */
Vm38cdStatus decomp_2078_19f2(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)args; (void)nargs; (void)user;
    uint8_t fl = vm38cd_rd8(vm, vm->ds, 0x91E2u);
    if ((fl & 1u) == 0u) vm38cd_wr8(vm, vm->ds, 0x91E2u, (uint8_t)(fl | 1u));
    uint16_t ab[4] = { 0x426Eu, 255u, 0u, 2u };
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x28FDu, 0x5C92u, ab, 4, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x2078u, 0x15B6u, NULL, 0, &r)) != VM38CD_OK) return st;
    uint16_t v = (uint16_t)r;
    if ((st = call_sub(vm, 0x2078u, 0x15F6u, &v, 1, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x2078u, 0x16B4u, NULL, 0, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x2078u, 0x19B0u, NULL, 0, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 629) 2078:5646 (0x25DC6, Mod 8, 23 insns): castle invasion alert msg using 43B3:17F0 */
Vm38cdStatus decomp_2078_5646(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint8_t fl = vm38cd_rd8(vm, vm->ds, 0x9236u);
    if ((fl & 1u) == 0u) vm38cd_wr8(vm, vm->ds, 0x9236u, (uint8_t)(fl | 1u));
    uint32_t s_cas = 0u, s_unit = 0u, c1 = 0u, s_c1 = 0u, c0 = 0u, s_c0 = 0u, r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x43B3u, 0x2074u, &a0, 1, &s_cas)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x3680u, &a1, 1, &s_unit)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a1, 1, &c1)) != VM38CD_OK) return st;
    uint16_t c1w = (uint16_t)c1;
    if ((st = call_sub(vm, 0x43B3u, 0x17F0u, &c1w, 1, &s_c1)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x21A8u, &a0, 1, &c0)) != VM38CD_OK) return st;
    uint16_t c0w = (uint16_t)c0;
    if ((st = call_sub(vm, 0x43B3u, 0x17F0u, &c0w, 1, &s_c0)) != VM38CD_OK) return st;
    uint16_t af[5] = { 0x44CAu, (uint16_t)s_c0, (uint16_t)s_c1, (uint16_t)s_unit, (uint16_t)s_cas };
    if ((st = call_sub(vm, 0x28FDu, 0x3F04u, af, 5, &r)) != VM38CD_OK) return st;
    uint16_t buf = 0x158Au;
    if ((st = call_sub(vm, 0x28FDu, 0x5D4Cu, &buf, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 631) 2078:66B4 (0x26E34, Mod 8, 28 insns): arson espionage command */
Vm38cdStatus decomp_2078_66b4(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t tgt_addr = 0xFF00u;
    vm38cd_wr16(vm, vm->ds, tgt_addr, 0xFFFFu);
    uint16_t a503[2] = { a0, 1u };
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x503Au, a503, 2, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) == 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint16_t a521[4] = { a0, tgt_addr, 1u, 0x4660u };
    if ((st = call_sub(vm, 0x2078u, 0x5218u, a521, 4, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) == 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint16_t tgt = vm38cd_rd16(vm, vm->ds, tgt_addr);
    uint16_t ab[2] = { a0, tgt };
    if ((st = call_sub(vm, 0x2078u, 0x6660u, ab, 2, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        if ((st = call_sub(vm, 0x2078u, 0x65D6u, ab, 2, &r)) != VM38CD_OK) return st;
    } else {
        if ((st = call_sub(vm, 0x2078u, 0x654Au, ab, 2, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

/* 633) 2078:68AC (0x2702C, Mod 8, 32 insns): agitate espionage command */
Vm38cdStatus decomp_2078_68ac(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t tgt_addr = 0xFF00u;
    vm38cd_wr16(vm, vm->ds, tgt_addr, 0xFFFFu);
    uint16_t a503[2] = { a0, 3u };
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x2078u, 0x503Au, a503, 2, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) == 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint16_t a521[4] = { a0, tgt_addr, 3u, 0x468Cu };
    if ((st = call_sub(vm, 0x2078u, 0x5218u, a521, 4, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) == 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint16_t v21 = 21u, v3 = 3u;
    if ((st = call_sub(vm, 0x2078u, 0x4792u, &v21, 1, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x2078u, 0x545Eu, &v3, 1, &r)) != VM38CD_OK) return st;
    uint16_t tgt = vm38cd_rd16(vm, vm->ds, tgt_addr);
    uint16_t ab[2] = { a0, tgt };
    if ((st = call_sub(vm, 0x2078u, 0x686Eu, ab, 2, &r)) != VM38CD_OK) return st;
    if ((r & 0xFFFFu) != 0u) {
        if ((st = call_sub(vm, 0x2078u, 0x683Cu, ab, 2, &r)) != VM38CD_OK) return st;
    } else {
        if ((st = call_sub(vm, 0x2078u, 0x684Eu, ab, 2, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

/* 637) 2078:7380 (0x27B00, Mod 8, 34 insns): storm/flood disaster on unit (3B1A:5A38) */
Vm38cdStatus decomp_2078_7380(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u, trp = 0u;
    Vm38cdStatus st;
    if ((st = call_sub(vm, 0x28FDu, 0x5704u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x3840u, &a0, 1, &trp)) != VM38CD_OK) return st;
    if ((int16_t)trp >= 10) {
        uint16_t mid = 0x0843u;
        if ((st = call_sub(vm, 0x2078u, 0x4862u, &mid, 1, &r)) != VM38CD_OK) return st;
        uint16_t v11 = 11u;
        if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v11, 1, &r)) != VM38CD_OK) return st;
        uint16_t pct = (uint16_t)((r & 0xFFFFu) + 10u);
        if ((st = call_sub(vm, 0x43B3u, 0x3840u, &a0, 1, &trp)) != VM38CD_OK) return st;
        uint16_t am[2] = { (uint16_t)trp, pct };
        if ((st = call_sub(vm, 0x3B1Au, 0x5A38u, am, 2, &r)) != VM38CD_OK) return st;
        uint16_t d1[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x388Au, d1, 2, &r)) != VM38CD_OK) return st;
        uint16_t v4 = 4u;
        if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v4, 1, &r)) != VM38CD_OK) return st;
        uint16_t d2[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x3ABAu, d2, 2, &r)) != VM38CD_OK) return st;
    } else {
        uint16_t pt = 0xFF00u;
        uint16_t a007c[3] = { pt, 200u, 320u };
        if ((st = call_sub(vm, 0x3B1Au, 0x007Cu, a007c, 3, &r)) != VM38CD_OK) return st;
        uint16_t lo = vm38cd_rd16(vm, vm->ds, pt);
        uint16_t hi = vm38cd_rd16(vm, vm->ds, (uint16_t)(pt + 2u));
        uint16_t am[3] = { 0x0844u, lo, hi };
        if ((st = call_sub(vm, 0x28FDu, 0x3D8Cu, am, 3, &r)) != VM38CD_OK) return st;
        uint16_t v5 = 5u;
        if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v5, 1, &r)) != VM38CD_OK) return st;
        uint16_t d2[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x3ABAu, d2, 2, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 643) 2078:726A (0x279EA, Mod 8, 20 insns): 3-iteration unit map flash/effect */
Vm38cdStatus decomp_2078_726a(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    uint16_t pt = 0xFF00u;
    for (uint16_t i = 0u; i < 3u; i++) {
        uint16_t v10 = 10u, v0 = 0u;
        if ((st = call_sub(vm, 0x2078u, 0x4792u, &v10, 1, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x2078u, 0x4792u, &v10, 1, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x2078u, 0x4792u, &v0, 1, &r)) != VM38CD_OK) return st;
        uint16_t ap[2] = { pt, a0 };
        if ((st = call_sub(vm, 0x43B3u, 0x3D68u, ap, 2, &r)) != VM38CD_OK) return st;
        uint16_t lo = vm38cd_rd16(vm, vm->ds, pt);
        uint16_t hi = vm38cd_rd16(vm, vm->ds, (uint16_t)(pt + 2u));
        uint16_t a59[2] = { lo, hi };
        if ((st = call_sub(vm, 0x28FDu, 0x5912u, a59, 2, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 655) 2078:6ECC (0x2764C, Mod 8, 25 insns): AI unit prob check (3C32>=2, 37A6<5000, 0BB6/3) */
Vm38cdStatus decomp_2078_6ecc(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x3C32u, &a0, 1, &r);
    if (st != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r < 2) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x37A6u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((int16_t)(uint16_t)r >= 5000) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x35FAu, &a0, 1, &r)) != VM38CD_OK) return st;
    uint16_t ldr = (uint16_t)r;
    if ((st = call_sub(vm, 0x43B3u, 0x0BB6u, &ldr, 1, &r)) != VM38CD_OK) return st;
    uint16_t pct = (uint16_t)((uint16_t)r / 3u);
    if ((st = call_sub(vm, 0x3B1Au, 0x5C02u, &pct, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 656) 2078:6C4C (0x273CC, Mod 8, 52 insns): can unit a0 procure gold/food/troops from castle? */
Vm38cdStatus decomp_2078_6c4c(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u, cr = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x3572u, &a0, 1, &r);
    if (st != VM38CD_OK) return st;
    uint16_t tl = (uint16_t)r;
    if ((st = call_sub(vm, 0x18A6u, 0x19A2u, &tl, 1, &r)) != VM38CD_OK) return st;
    uint16_t cid = (uint16_t)r;
    if (cid == 0xFFFFu) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x370Cu, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 5000u) {
        if ((st = call_sub(vm, 0x43B3u, 0x26D4u, &cid, 1, &cr)) != VM38CD_OK) return st;
        if ((uint16_t)cr != 0u) { if (out_ret) *out_ret = 1u; return VM38CD_OK; }
    }
    if ((st = call_sub(vm, 0x43B3u, 0x37A6u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 5000u) {
        if ((st = call_sub(vm, 0x43B3u, 0x2774u, &cid, 1, &cr)) != VM38CD_OK) return st;
        if ((uint16_t)cr != 0u) { if (out_ret) *out_ret = 1u; return VM38CD_OK; }
    }
    if ((st = call_sub(vm, 0x43B3u, 0x3840u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 20000u) {
        if ((st = call_sub(vm, 0x43B3u, 0x2814u, &cid, 1, &cr)) != VM38CD_OK) return st;
        if ((uint16_t)cr != 0u) { if (out_ret) *out_ret = 1u; return VM38CD_OK; }
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 657) 2078:5AEA (0x2626A, Mod 8, 53 insns): officer betrayal/defection prob check */
Vm38cdStatus decomp_2078_5aea(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u, s1 = 0u, s2 = 0u;
    Vm38cdStatus st = call_sub(vm, 0x43B3u, 0x07D8u, &a0, 1, &s1);
    if (st != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x0D12u, &a0, 1, &s2)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x006Cu, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r == 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x1092u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r == a1) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((int16_t)(uint16_t)s1 >= 90) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((int16_t)(uint16_t)s2 >= 70) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x1336u, &a0, 1, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r != 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    uint16_t pct = (uint16_t)(100u - (uint16_t)(((uint16_t)((uint16_t)s1 + (uint16_t)s2)) / 3u));
    if ((st = call_sub(vm, 0x3B1Au, 0x5C02u, &pct, 1, &r)) != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((uint16_t)r != 0u) ? 1u : 0u;
    return VM38CD_OK;
}

/* 658) 2078:7680 (0x27E00, Mod 8, 68 insns): supply/gold/morale raid event */
Vm38cdStatus decomp_2078_7680(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u, g = 0u, fd = 0u;
    Vm38cdStatus st;
    uint16_t p14 = 14u, p8 = 8u;
    if ((st = call_sub(vm, 0x2078u, 0x478Eu, &p14, 1, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x2078u, 0x545Eu, &p8, 1, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x2078u, 0x47A6u, NULL, 0, &r)) != VM38CD_OK) return st;
    if ((st = call_sub(vm, 0x43B3u, 0x370Cu, &a0, 1, &g)) != VM38CD_OK) return st;
    bool has_res = ((int16_t)(uint16_t)g >= 5);
    if (!has_res) {
        if ((st = call_sub(vm, 0x43B3u, 0x37A6u, &a0, 1, &fd)) != VM38CD_OK) return st;
        has_res = ((int16_t)(uint16_t)fd >= 5);
    }
    if (has_res) {
        if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &r)) != VM38CD_OK) return st;
        uint16_t c = (uint16_t)r;
        if ((st = call_sub(vm, 0x43B3u, 0x18BAu, &c, 1, &r)) != VM38CD_OK) return st;
        uint16_t pct, mlim;
        if ((uint16_t)r != 0u) {
            uint16_t v11 = 11u;
            if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v11, 1, &r)) != VM38CD_OK) return st;
            pct = (uint16_t)((uint16_t)r + 20u);
            mlim = 8u;
        } else {
            uint16_t v6 = 6u;
            if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v6, 1, &r)) != VM38CD_OK) return st;
            pct = (uint16_t)((uint16_t)r + 10u);
            mlim = 4u;
        }
        if ((st = call_sub(vm, 0x43B3u, 0x370Cu, &a0, 1, &g)) != VM38CD_OK) return st;
        uint16_t pm1[2] = { (uint16_t)g, pct };
        if ((st = call_sub(vm, 0x3B1Au, 0x5A38u, pm1, 2, &r)) != VM38CD_OK) return st;
        uint16_t dg[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x3746u, dg, 2, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x43B3u, 0x37A6u, &a0, 1, &fd)) != VM38CD_OK) return st;
        uint16_t pm2[2] = { (uint16_t)fd, pct };
        if ((st = call_sub(vm, 0x3B1Au, 0x5A38u, pm2, 2, &r)) != VM38CD_OK) return st;
        uint16_t df[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x37E0u, df, 2, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &mlim, 1, &r)) != VM38CD_OK) return st;
        uint16_t dm[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x3ABAu, dm, 2, &r)) != VM38CD_OK) return st;
        uint16_t mid = 0x084Fu;
        if ((st = call_sub(vm, 0x2078u, 0x4862u, &mid, 1, &r)) != VM38CD_OK) return st;
    } else {
        uint16_t d1[2] = { a0, 1u };
        if ((st = call_sub(vm, 0x43B3u, 0x3746u, d1, 2, &r)) != VM38CD_OK) return st;
        if ((st = call_sub(vm, 0x43B3u, 0x37E0u, d1, 2, &r)) != VM38CD_OK) return st;
        uint16_t v3 = 3u;
        if ((st = call_sub(vm, 0x3B1Au, 0x5C1Cu, &v3, 1, &r)) != VM38CD_OK) return st;
        uint16_t dm[2] = { a0, (uint16_t)r };
        if ((st = call_sub(vm, 0x43B3u, 0x3ABAu, dm, 2, &r)) != VM38CD_OK) return st;
        uint16_t mid = 0x0850u;
        if ((st = call_sub(vm, 0x2078u, 0x4862u, &mid, 1, &r)) != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* #670: mod08 2078:4904 (0x25084) — load message and dispatch to 2078:48CE */
Vm38cdStatus decomp_2078_4904(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)out_ret; (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t b2 = (nargs > 2) ? (uint16_t)(args[2] & 0xFFu) : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x28FDu, 0x3CF2u, &a1, 1, &r);
    if (st != VM38CD_OK) return st;
    uint16_t p3[3] = { a0, (uint16_t)r, b2 };
    return call_sub(vm, 0x2078u, 0x48CEu, p3, 3, &r);
}

/* #671: mod08 2078:4872 (0x24FF2) — play SE (<25) and show busho message dialog */
Vm38cdStatus decomp_2078_4872(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)out_ret; (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t b2 = (nargs > 2) ? (uint16_t)(args[2] & 0xFFu) : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st;
    if ((int16_t)b2 < 25) {
        uint16_t p[2] = { 0x938Cu, b2 };
        if ((st = call_sub(vm, 0x3B1Au, 0x0442u, p, 2, &r)) != VM38CD_OK) return st;
    }
    uint16_t p3[3] = { a0, a1, vm->ds };
    return call_sub(vm, 0x28FDu, 0x3EB0u, p3, 3, &r);
}

/* #672: mod08 2078:7604 (0x27D84) — prompt player choice and dispatch 7516/75A8 */
Vm38cdStatus decomp_2078_7604(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)out_ret; (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint8_t f = vm38cd_rd8(vm, vm->ds, 0x927Cu);
    if ((f & 1u) == 0u) vm38cd_wr8(vm, vm->ds, 0x927Cu, (uint8_t)(f | 1u));
    uint32_t r = 0u;
    Vm38cdStatus st;
    uint16_t msg_id = 0x0847u;
    if ((st = call_sub(vm, 0x28FDu, 0x3CF2u, &msg_id, 1, &r)) != VM38CD_OK) return st;
    uint16_t s7 = 7u;
    if ((st = call_sub(vm, 0x2078u, 0x5488u, &s7, 1, &r)) != VM38CD_OK) return st;
    uint16_t p4[4] = { 0x4750u, 0x475Eu, 2u, 0u };
    if ((st = call_sub(vm, 0x28FDu, 0x76AAu, p4, 4, &r)) != VM38CD_OK) return st;
    if ((uint16_t)r == 0x0D00u) return call_sub(vm, 0x2078u, 0x7516u, &a0, 1, &r);
    return call_sub(vm, 0x2078u, 0x75A8u, &a0, 1, &r);
}

/* #673: mod08 2078:5850 (0x25FD0) — strategic AI attack/march dispatcher */
Vm38cdStatus decomp_2078_5850(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = call_sub(vm, 0x2078u, 0x5506u, &a0, 1, &r);
    if (st != VM38CD_OK) return st;
    if ((uint16_t)r == 0u) { if (out_ret) *out_ret = 0u; return VM38CD_OK; }
    if ((st = call_sub(vm, 0x43B3u, 0x3572u, &a0, 1, &r)) != VM38CD_OK) return st;
    uint16_t saved_sp = vm->sp, saved_bp = vm->bp;
    uint16_t bp = (uint16_t)(saved_sp - 6u);
    uint16_t sp = (uint16_t)(bp - 64u);
    vm->bp = bp; vm->sp = sp;
    uint16_t ptr_v22 = (uint16_t)(bp - 22u);
    uint16_t ptr_v24 = (uint16_t)(bp - 24u);
    uint16_t ptr_v30 = (uint16_t)(bp - 30u);
    vm38cd_wr16(vm, vm->ss, ptr_v22, 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, ptr_v24, 0xFFFFu);
    uint16_t p3[3] = { a0, ptr_v22, ptr_v24 };
    if ((st = call_sub(vm, 0x2078u, 0x55F0u, p3, 3, &r)) != VM38CD_OK) goto done;
    if ((uint16_t)r == 0u) { if (out_ret) *out_ret = 0u; goto done; }
    uint16_t v22 = vm38cd_rd16(vm, vm->ss, ptr_v22);
    uint16_t v24 = vm38cd_rd16(vm, vm->ss, ptr_v24);
    uint16_t p3b[3] = { a0, v22, v24 };
    if ((st = call_sub(vm, 0x2078u, 0x5824u, p3b, 3, &r)) != VM38CD_OK) goto done;
    if (v22 == 0xFFFFu) {
        uint16_t p3c[3] = { a0, v24, 1u };
        if ((st = call_sub(vm, 0x2078u, 0x5788u, p3c, 3, &r)) != VM38CD_OK) goto done;
        v22 = (uint16_t)r;
        if (v22 == 0xFFFFu) {
            uint16_t p2[2] = { ptr_v30, 3u };
            if ((st = call_sub(vm, 0x1055u, 0x6618u, p2, 2, &r)) != VM38CD_OK) goto done;
            if ((st = call_sub(vm, 0x43B3u, 0x3572u, &a0, 1, &r)) != VM38CD_OK) goto done;
            vm38cd_wr16(vm, vm->ss, ptr_v30, (uint16_t)r);
            if ((st = call_sub(vm, 0x43B3u, 0x217Cu, &v24, 1, &r)) != VM38CD_OK) goto done;
            vm38cd_wr16(vm, vm->ss, (uint16_t)(bp - 28u), (uint16_t)r);
            uint32_t r1 = 0u, r2 = 0u;
            if ((st = call_sub(vm, 0x43B3u, 0x21A8u, &v24, 1, &r1)) != VM38CD_OK) goto done;
            if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &r2)) != VM38CD_OK) goto done;
            uint16_t p2b[2] = { (uint16_t)r2, (uint16_t)r1 };
            if ((st = call_sub(vm, 0x2078u, 0x57EAu, p2b, 2, &r)) != VM38CD_OK) goto done;
            uint16_t p3d[3] = { v24, a0, ptr_v30 };
            if ((st = call_sub(vm, 0x2078u, 0x57D6u, p3d, 3, &r)) != VM38CD_OK) goto done;
            if (out_ret) *out_ret = 1u;
            goto done;
        }
    }
    uint32_t c1 = 0u, c2 = 0u;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &v22, 1, &c1)) != VM38CD_OK) goto done;
    if ((st = call_sub(vm, 0x43B3u, 0x34ECu, &a0, 1, &c2)) != VM38CD_OK) goto done;
    {
        uint16_t p2[2] = { (uint16_t)c2, (uint16_t)c1 };
        if ((st = call_sub(vm, 0x2078u, 0x57EAu, p2, 2, &r)) != VM38CD_OK) goto done;
        uint16_t p2b[2] = { a0, v22 };
        if ((st = call_sub(vm, 0x2078u, 0x5608u, p2b, 2, &r)) != VM38CD_OK) goto done;
        vm38cd_wr16(vm, vm->ds, 0x878Cu, a0);
        vm38cd_wr16(vm, vm->ds, 0x878Eu, v22);
        if ((st = call_sub(vm, 0x18A6u, 0x5D26u, NULL, 0, &r)) != VM38CD_OK) goto done;
        vm38cd_wr16(vm, vm->ds, 0x08AAu, 1u);
        if (out_ret) *out_ret = 1u;
    }
done:
    vm->sp = saved_sp; vm->bp = saved_bp;
    return st;
}

/* #674: mod08 2078:0370 (0x20AF0) — modal dialog runner with saved position */
Vm38cdStatus decomp_2078_0370(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)out_ret; (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t a1 = (nargs > 1) ? args[1] : 0u;
    uint16_t a2 = (nargs > 2) ? args[2] : 0u;
    uint16_t a3 = (nargs > 3) ? args[3] : 0u;
    uint8_t f = vm38cd_rd8(vm, vm->ds, 0x91E1u);
    if ((f & 1u) == 0u) { f |= 1u; vm38cd_wr8(vm, vm->ds, 0x91E1u, f); }
    if ((f & 2u) == 0u) { f |= 2u; vm38cd_wr8(vm, vm->ds, 0x91E1u, f); }
    if ((a0 | a1) == 0u) return VM38CD_OK;
    if (vm38cd_rd16(vm, vm->ds, 0x4098u) == 0xFFFFu) {
        int16_t gx = (int16_t)vm38cd_rd16(vm, vm->ds, 0x8788u);
        int16_t gy = (int16_t)vm38cd_rd16(vm, vm->ds, 0x878Au);
        vm38cd_wr16(vm, vm->ds, 0x4098u, (uint16_t)((int16_t)(gx - (int16_t)a2) / 2));
        vm38cd_wr16(vm, vm->ds, 0x409Au, (uint16_t)((int16_t)(gy - (int16_t)a3) / 2));
    }
    uint16_t saved_sp = vm->sp, saved_bp = vm->bp;
    uint16_t bp = (uint16_t)(saved_sp - 6u);
    uint16_t sp = (uint16_t)(bp - 128u);
    vm->bp = bp; vm->sp = sp;
    uint16_t obj = (uint16_t)(bp - 92u);
    uint32_t r = 0u;
    Vm38cdStatus st;
    uint16_t p3[3] = { obj, a3, a2 };
    if ((st = call_sub(vm, 0x2078u, 0x0296u, p3, 3, &r)) != VM38CD_OK) goto done;
    uint16_t p3b[3] = { obj, a0, a1 };
    if ((st = call_sub(vm, 0x2078u, 0x02C2u, p3b, 3, &r)) != VM38CD_OK) goto done;
    uint16_t p2[2] = { obj, 0u };
    if ((st = call_sub(vm, 0x43B3u, 0x44F0u, p2, 2, &r)) != VM38CD_OK) goto done;
    if ((st = call_sub(vm, 0x2078u, 0x02D0u, &obj, 1, &r)) != VM38CD_OK) goto done;
    uint16_t px = vm38cd_rd16(vm, vm->ds, 0x4098u);
    uint16_t py = vm38cd_rd16(vm, vm->ds, 0x409Au);
    uint16_t p5[5] = { obj, a3, a2, py, px };
    if ((st = call_sub(vm, 0x2078u, 0x02F6u, p5, 5, &r)) != VM38CD_OK) goto done;
    if ((st = call_sub(vm, 0x1055u, 0x5DF8u, NULL, 0, &r)) != VM38CD_OK) goto done;
    vm38cd_wr16(vm, vm->ds, 0x4098u, vm38cd_rd16(vm, vm->ss, (uint16_t)(bp - 64u)));
    vm38cd_wr16(vm, vm->ds, 0x409Au, vm38cd_rd16(vm, vm->ss, (uint16_t)(bp - 62u)));
    if ((st = call_sub(vm, 0x2078u, 0x0328u, &obj, 1, &r)) != VM38CD_OK) goto done;
    uint16_t p2b[2] = { obj, 1u };
    if ((st = call_sub(vm, 0x3B1Au, 0x1CCEu, p2b, 2, &r)) != VM38CD_OK) goto done;
    vm38cd_wr16(vm, vm->ds, 0x08AAu, 0xFFFFu);
    if ((st = call_sub(vm, 0x28FDu, 0x3752u, NULL, 0, &r)) != VM38CD_OK) goto done;
    st = call_sub(vm, 0x43B3u, 0x458Eu, &obj, 1, &r);
done:
    vm->sp = saved_sp; vm->bp = saved_bp;
    return st;
}

/* #675: mod08 2078:5126 (0x258A6) — clear list, close CWin, invalidate UI strip */
Vm38cdStatus decomp_2078_5126(Vm38cd *vm, const uint16_t *args, uint8_t nargs,
                                     uint32_t *out_ret, void *user) {
    (void)out_ret; (void)user;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint16_t fld = vm38cd_rd16(vm, vm->ds, (uint16_t)(a0 + 0x44u));
    uint32_t r = 0u;
    Vm38cdStatus st;
    uint16_t p2[2] = { 0u, fld };
    if ((st = call_sub(vm, 0x1055u, 0x2328u, p2, 2, &r)) != VM38CD_OK) return st;
    uint16_t p2b[2] = { a0, 1u };
    if ((st = call_sub(vm, 0x3B1Au, 0x1CCEu, p2b, 2, &r)) != VM38CD_OK) return st;
    return call_sub(vm, 0x1055u, 0x3E64u, NULL, 0, &r);
}

/* mod05 18A6:6574 (0x1EFD4) insns=14 */
Vm38cdStatus decomp_18a6_6574(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    uint16_t stk[256] = {0}; int sp = 0; int _guard = 0; (void)stk; (void)sp; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(vm->sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 232u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 232u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = ((nargs > 7u) ? args[7] : 0u);
    stk[sp++] = ((nargs > 5u) ? args[5] : 0u); stk[sp++] = ((nargs > 6u) ? args[6] : 0u);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 23u);
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 0u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 104u);
    stk[sp++] = 42u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-32));
    { uint16_t _ca[3] = {0}; int _n = (sp < 3) ? sp : 3; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x3B1Au, 0x007Cu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _p = ((sp > 0) ? stk[--sp] : 0u); uint32_t _l = vm38cd_rd32(vm, vm->ds, _p); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { uint16_t _ca[5] = {0}; int _n = (sp < 5) ? sp : 5; for (int _k = 0; _k < _n; _k++) _ca[_k] = ((sp > 0) ? stk[--sp] : 0u); st = call_sub(vm, 0x3B1Au, 0x1990u, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = ((nargs > 0u) ? args[0] : 0u);
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | (uint32_t)stk[sp - 2]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = 0u;
    { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

Vm38cdStatus decomp_1055_6f84(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 428u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 428u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (20)));
    { st = call_sub(vm, 0x1055u, 0x6F6Au, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (16)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { int _n = (sp >= 7) ? 7 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x686Eu, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x674Au;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; uint16_t _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)_bo + (0)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (20)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 96u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (18)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_p + 98u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 80u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _p = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_p + 98u)); }
    { st = call_sub(vm, 0x1055u, 0x6F4Cu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_3b1a_33f6(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (20)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (18)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (16)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x3B1Au, 0x34A4u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x624Au;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, vm->ss, (uint16_t)((int32_t)_bo + (0)), _w); }
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (8))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)(_l >> 16); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { int _n = (sp >= 3) ? 3 : 0; uint16_t _ca[16] = {0}; for (int _k = 0; _k < _n; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x401Au, _ca, (uint8_t)_n, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_1055_6276(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 208u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 208u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x3B1Au, 0x39C6u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x65EAu;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (0)), _w); }
L_6282: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0015u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x62A3u: goto L_62A3; case 0x62A9u: goto L_62A9; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_628C;
    stk[sp++] = 0x0000u;
    goto L_629D;
L_628C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (20)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (18)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (16)));
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x62A3u: goto L_62A3; case 0x62A9u: goto L_62A9; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    stk[sp++] = 0x0010u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0xD8A0u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { st = call_sub(vm, 0x3B1Au, 0x3128u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_629D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 43u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x62A3u; } goto L_6282; }
L_62A3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_62A7;
    stk[sp++] = 0x0000u;
    goto L_62B6;
L_62A7: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x62A9u; } goto L_628C; }
L_62A9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 18u);
    stk[sp++] = 0x0010u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0xD920u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { st = call_sub(vm, 0x3B1Au, 0x3128u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_62B6: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 45u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (20)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (18)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (16)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x1055u, 0x62D2u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x03FCu, _w); }
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _s, (uint16_t)(_o + 6u), _v); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, _a); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_1055_63fe(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 204u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 204u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x3B1Au, 0x39C6u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x6592u;
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)), _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _sg, (uint16_t)((int32_t)_bo + (0)), _w); }
L_640A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0015u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x642Bu: goto L_642B; case 0x643Bu: goto L_643B; case 0x6446u: goto L_6446; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_6414;
    stk[sp++] = 0x0000u;
    goto L_6425;
L_6414: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (20)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (18)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
L_6419: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (16)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (2));
    stk[sp++] = 0x0010u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x642Bu: goto L_642B; case 0x643Bu: goto L_643B; case 0x6446u: goto L_6446; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0xD9A0u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { st = call_sub(vm, 0x3B1Au, 0x3128u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_6425: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 43u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x642Bu; } goto L_640A; }
L_642B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_642F;
    stk[sp++] = 0x0000u;
    goto L_6440;
L_642F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (20)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (18)));
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x642Bu: goto L_642B; case 0x643Bu: goto L_643B; case 0x6446u: goto L_6446; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] - 18u);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x643Bu; } goto L_6419; }
L_643B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xDA20u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { st = call_sub(vm, 0x3B1Au, 0x3128u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_6440: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] + 45u);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_a + 0u), _v); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x6446u; } goto L_642F; }
L_6446: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (16)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x1055u, 0x645Au, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x03FCu, _w); }
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, _s, (uint16_t)(_o + 2u), _v); }
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, _a); }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_28fd_099c(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[256]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 166u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 166u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0x0051u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_09AF; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_09AC;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_09AC: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-116)), (sp > 0) ? stk[sp - 1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_09B2;
L_09AF: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
    goto L_0A1B;
L_09B2: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0028u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-112));
    { st = call_sub(vm, 0x1055u, 0x7350u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0027u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-112));
    stk[sp++] = 0x0046u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x3572u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x18A6u, 0x1CFCu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x34ECu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), _w); }
    stk[sp++] = 0xFFFFu;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _w); }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), _w); }
    stk[sp++] = 0xFFFFu;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _w); }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _w); }
L_09CD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    stk[sp++] = 0x0027u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_0A1A; }
    stk[sp++] = 0x0000u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-112));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
L_09DA: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
L_09DB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_09DE; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_09DE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-116)), (sp > 0) ? stk[sp - 1] : 0u);
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x09FDu: goto L_09FD; case 0x0A04u: goto L_0A04; case 0x0A23u: goto L_0A23; case 0x0A5Du: goto L_0A5D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0A1A;
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x26D4u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x2774u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _bh = (sp > 0) ? stk[--sp] : 0u, _bl = (sp > 0) ? stk[--sp] : 0u, _ah = (sp > 0) ? stk[--sp] : 0u, _al = (sp > 0) ? stk[--sp] : 0u; uint32_t _r = (((uint32_t)_ah << 16) | _al) + (((uint32_t)_bh << 16) | _bl); stk[sp++] = (uint16_t)(_r & 0xFFFFu); stk[sp++] = (uint16_t)((_r >> 16) & 0xFFFFu); }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0002u;
    { uint16_t _bh = (sp > 0) ? stk[--sp] : 0u, _bl = (sp > 0) ? stk[--sp] : 0u, _ah = (sp > 0) ? stk[--sp] : 0u, _al = (sp > 0) ? stk[--sp] : 0u; uint32_t _l2 = ((uint32_t)_bh << 16) | _bl; if (_l2 == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } uint32_t _r = (uint32_t)((int32_t)(((uint32_t)_ah << 16) | _al) / (int32_t)_l2); stk[sp++] = (uint16_t)(_r & 0xFFFFu); stk[sp++] = (uint16_t)((_r >> 16) & 0xFFFFu); }
    if (sp >= 2) { uint16_t _t = stk[sp - 1]; stk[sp - 1] = stk[sp - 2]; stk[sp - 2] = _t; }
    if (sp > 0) sp--;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-114)), (sp > 0) ? stk[sp - 1] : 0u);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <= (uint32_t)cmp_b) : (cmp_a <= cmp_b)); if (_tk) goto L_0A17; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x21A8u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), (sp > 0) ? stk[sp - 1] : 0u);
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x09FDu; } goto L_09DA; }
L_09FD: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0A17;
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x0A04u; } goto L_09DB; }
L_0A04: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0A17;
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x19D6u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_0A0F; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_0A0F: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-116)), (sp > 0) ? stk[sp - 1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0A17;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-114)));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _w); }
L_0A17: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-24)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_09CD;
L_0A1A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
L_0A1B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint32_t _l = vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + (-24))); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    { st = call_sub(vm, 0x28FDu, 0x9618u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _sg = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); stk[sp++] = vm38cd_rd16(vm, _sg, (uint16_t)((int32_t)_bo + (-55))); }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x0A23u; } { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
L_0A23: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0xB400u);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (4));
    { st = call_sub(vm, 0x28FDu, 0x9618u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (10));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-48)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-500));
    { st = call_sub(vm, 0x28FDu, 0x001Au, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x19D6u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_0A34; }
    goto L_0A70;
L_0A34: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-498)), _w); }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-496));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x19D6u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x18A6u, 0x1CFCu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x34ECu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-506)), _w); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-496));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-502)), _w); }
    stk[sp++] = 0x0000u;
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), (sp > 0) ? stk[sp - 1] : 0u);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-504)), _w); }
L_0A4B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-506)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_0A66; }
L_0A51: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-502)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (_lrsp > 0) { switch (_lret[--_lrsp]) { case 0x09FDu: goto L_09FD; case 0x0A04u: goto L_0A04; case 0x0A23u: goto L_0A23; case 0x0A5Du: goto L_0A5D; default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } } else if (!vm->enable_ret_quote) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x26D4u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0A5B;
    goto L_0A66;
L_0A5B: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp < 32) { _lret[_lrsp++] = 0x0A5Du; } goto L_0A51; }
L_0A5D: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x2774u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0A63;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-504)), _w); }
L_0A63: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pr = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pr; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pr + 1u)); }
    goto L_0A4B;
L_0A66: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-502)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-504)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u, _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, (uint16_t)(_b + _i * 2u), _v); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-496));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x21A8u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_0A70: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x67C0u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, _s, (uint16_t)(_o + 482u)); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(int16_t)(int8_t)(stk[sp - 1] & 0xFFu);
    { uint16_t _jt = (sp > 0) ? stk[--sp] : 0u; switch (_jt) {  default: vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_UNHANDLED_OP; } }
    { uint16_t _o = (sp > 0) ? stk[--sp] : 0u, _s = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, _s, (uint16_t)(_o + 142u)); stk[sp++] = (uint16_t)(_l & 0xFFFFu); stk[sp++] = (uint16_t)((_l >> 16) & 0xFFFFu); }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x0A01u);
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-38)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (20)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0x0051u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b)); if (_tk) goto L_0A9A; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = 0x0027u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_0A97; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = 0x0051u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a <  (uint32_t)cmp_b) : (cmp_a <  cmp_b)); if (_tk) goto L_0A93; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_0A93: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), (sp > 0) ? stk[sp - 1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0A97;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_0A97: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), (sp > 0) ? stk[sp - 1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0A9C;
L_0A9A: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_0AF9;
L_0A9C: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x3B1Au, 0x5586u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0003u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-26));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x18A6u, 0x27B2u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x28FDu, 0x505Cu, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_0AD1; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_0AB3; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_0AB3: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), (sp > 0) ? stk[sp - 1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0AD1;
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x18A6u, 0x1672u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (5)), _w); }
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b)); if (_tk) goto L_0AD1; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x19D6u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x28FDu, 0x3F08u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _w); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-26));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { st = call_sub(vm, 0x28FDu, 0x50E8u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_0AF9;
L_0AD1: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (!cmp_v) { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u; uint16_t _wa = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_wa; cmp_b = (int32_t)(int16_t)_wb; cmp_u = 0; } else { cmp_v = 0; } _tk = (cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b)); if (_tk) goto L_0AF9; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub(vm, 0x28FDu, 0x5080u, NULL, 0u, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x75CEu, _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ds, 0x5250u, _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x92A2u);
    stk[sp++] = 0x0008u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_0AEB;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 4) ? sp : 4; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x18A6u, 0x1CFCu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x34ECu, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), (sp > 0) ? stk[sp - 1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_0AEE;
L_0AEB: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x26D4u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    goto L_0AF9;
L_0AEE: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x19D6u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x19D6u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x2774u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
    stk[sp++] = (uint16_t)((int)vm->bp + (-26));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub(vm, 0x43B3u, 0x21A8u, _ca, (uint8_t)_an, &cr); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)(cr & 0xFFFFu);
L_0AF9: if (++_guard > 20000 || sp >= 240) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-48)));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-40)), _w); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_2078_13c4(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 138u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 138u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a << (_b & 15u)); }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (5)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = 0x0014u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _v = (sp > 0) ? stk[sp - 1] : 0u; stk[sp++] = _v; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (4)), _v); }
    stk[sp++] = 0x0028u;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a <= (uint32_t)cmp_b) : (cmp_a <= cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a <= (int16_t)_b); } if (_tk) goto L_13DD; }
    goto L_13E2;
L_13DD: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0028u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (4)), _v); }
L_13E2: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0008u;
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5620u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    stk[sp++] = 0x0008u;
    { uint16_t _v = (sp > 0) ? stk[sp - 1] : 0u; stk[sp++] = _v; }
    stk[sp++] = 0x0407u;
    { if (!vm->enable_ret_quote) { if (out_ret) { *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 1] << 16) | stk[sp - 2]) : ((sp == 1) ? stk[0] : 0u); } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; } }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_2078_5d74(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 140u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 140u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0044u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x1055u, 0x0E28u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), (sp > 0) ? stk[sp - 1] : 0u);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v != 0u) goto L_5D83; }
    stk[sp++] = 0x0000u;
    goto L_5D87;
L_5D83: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    { st = call_sub_ostk(vm, 0x18A6u, 0x07FCu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_5D87: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x34ECu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x3572u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x18A6u, 0x1D3Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _v); }
    stk[sp++] = 0x0000u;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _v); }
L_5D93: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a >= (int16_t)_b); } if (_tk) goto L_5DCC; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { st = call_sub_ostk(vm, 0x18A6u, 0x08A2u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x454Cu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x5D8Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v == 0u) goto L_5DBB; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x3C32u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0005u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a >= (int16_t)_b); } if (_tk) goto L_5DB0; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x2078u, 0x5CF4u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    goto L_5DB9;
L_5DB0: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a == (uint32_t)cmp_b) : (cmp_a == cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a == (int16_t)_b); } if (_tk) goto L_5DB9; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { st = call_sub_ostk(vm, 0x2078u, 0x5D3Cu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_5DB9: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    goto L_5DC4;
L_5DBB: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0002u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5C1Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_w + (2043)); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x3E98u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_5DC4: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { if (sp > 0) sp--; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _p = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _p; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_p + 1u)); }
    goto L_5D93;
L_5DCC: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), (sp > 0) ? stk[sp - 1] : 0u);
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), (sp > 0) ? stk[sp - 1] : 0u);
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; if (_v != 0u) goto L_5DD3; }
    goto L_5DD8;
L_5DD3: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    { if (sp > 0) sp--; }
L_5DD8: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

/* mod08 2078:1244 (0x219C4) insns=118 */

Vm38cdStatus decomp_2078_1b62(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x91F8u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1B74;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x91F8u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    vm38cd_wr8(vm, vm->ds, 0x91F8u, (uint8_t)(((sp > 0) ? stk[--sp] : 0u) & 0xFFu));
L_1B74: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0008u;
    stk[sp++] = 0x8790u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0x0008u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x63C6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (sp > 0) vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), stk[sp - 1]);
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1B81;
    stk[sp++] = 0x0001u;
    goto L_1BBF;
L_1B81: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    stk[sp++] = 0x0005u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int16_t)_a; cmp_b = (int16_t)_b; cmp_v = 1; cmp_u = 0; }
    { int _t = 0; if (cmp_v) { _t = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); cmp_v = 0; } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _t = ((int16_t)_a >= (int16_t)_b); } if (_t) goto L_1B8E; }
    stk[sp++] = 0x0014u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5C02u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (sp > 0) vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), stk[sp - 1]);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1B8E;
    goto L_1B9B;
L_1B8E: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9216u);
    stk[sp++] = 0x001Eu;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int16_t)_a; cmp_b = (int16_t)_b; cmp_v = 1; cmp_u = 0; }
    { int _t = 0; if (cmp_v) { _t = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); cmp_v = 0; } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _t = ((int16_t)_a >= (int16_t)_b); } if (_t) goto L_1B9E; }
    stk[sp++] = 0x0032u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5C02u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (sp > 0) vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), stk[sp - 1]);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1B9E;
L_1B9B: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    goto L_1BBF;
L_1B9E: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0003u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5C1Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (sp > 0) vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), stk[sp - 1]);
    { uint16_t _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_a + (3)); }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), (sp > 0) ? stk[--sp] : 0u);
L_1BA4: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int16_t)_a; cmp_b = (int16_t)_b; cmp_v = 1; cmp_u = 0; }
    { int _t = 0; if (cmp_v) { _t = cmp_u ? ((uint32_t)cmp_a >= (uint32_t)cmp_b) : (cmp_a >= cmp_b); cmp_v = 0; } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _t = ((int16_t)_a >= (int16_t)_b); } if (_t) goto L_1BBE; }
    stk[sp++] = 0x8790u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0x433Eu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x0003u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; if (_b == 0u) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_DIV_ZERO; } stk[sp++] = (uint16_t)(_a % _b); }
    if (sp > 0) stk[sp - 1] = (uint16_t)(stk[sp - 1] << 1);
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, (uint16_t)(_b + _i * 2u)); stk[sp++] = (uint16_t)_l; stk[sp++] = (uint16_t)(_l >> 16); }
    { uint16_t _fs = (sp > 0) ? stk[--sp] : 0u, _fo = (sp > 0) ? stk[--sp] : 0u; uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; if (_fs != 0u || _fo != 0u) { st = call_sub_ostk(vm, _fs, _fo, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } } else { stk[sp++] = 0u; } }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_1BBB;
    stk[sp++] = 0x0001u;
    goto L_1BBF;
L_1BBB: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _o = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _o; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_o + 1u)); }
    goto L_1BA4;
L_1BBE: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
L_1BBF: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp-1] << 16) | stk[sp-2]) : ((sp == 1) ? stk[0] : 0u);
    vm->sp = _saved_sp; vm->bp = _saved_bp;
    return VM38CD_OK;
}

/* V86 mod08 2078:1244 (0x219C4) fidx=0x39 bx=0x1304 insns=118 */
Vm38cdStatus decomp_2078_1244(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x91D4u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1256;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x91D4u);
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x91D4u, (uint8_t)(_w & 0xFFu)); }
L_1256: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x91D4u);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a & _b); }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_1262;
    stk[sp++] = vm38cd_rd8(vm, vm->ds, 0x91D4u);
    stk[sp++] = 0x0002u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a | _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr8(vm, vm->ds, 0x91D4u, (uint8_t)(_w & 0xFFu)); }
L_1262: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x4C52u;
    stk[sp++] = 0x0100u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-30));
    { uint16_t _ca[16] = {0}; int _an = (sp >= 3) ? 3 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x0830u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0u; stk[sp++] = 0u;
    stk[sp++] = vm->ss; stk[sp++] = (uint16_t)((int)vm->bp + (-272));
    stk[sp++] = 0x00C0u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-30));
    { uint16_t _ca[16] = {0}; int _an = (sp < 6) ? sp : 6; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x091Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-30));
    { uint16_t _ca[16] = {0}; int _an = (sp >= 1) ? 1 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x08E0u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x2078u, 0x116Au, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x3B1Au, 0x5ED0u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0x80E0u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x3026u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x80E0u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x2D14u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = 0x027Fu;
    stk[sp++] = 0x018Fu;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 6) ? sp : 6; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x57E4u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x2078u, 0x1182u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x8640u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-80)), _w); }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _w); }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
L_129A: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x0004u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)_a; cmp_b = (int32_t)_b; cmp_u = 1; cmp_v = 1; }
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u, _wa = (sp > 0) ? stk[--sp] : 0u; _a = (int32_t)(int16_t)_wa; _b = (int32_t)(int16_t)_wb; } if (_u ? ((uint32_t)_a >= (uint32_t)_b) : (_a >= _b)) goto L_12F5; }
    stk[sp++] = 0x0030u;
    stk[sp++] = vm->ss; stk[sp++] = (uint16_t)((int)vm->bp + (-78));
    stk[sp++] = vm->ss; stk[sp++] = (uint16_t)((int)vm->bp + (-272));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x0030u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x0290u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-78));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5EB0u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_12BF;
    stk[sp++] = 0x0004u;
    stk[sp++] = 0x4433u;
    stk[sp++] = 0x9380u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x04BCu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-80)));
    stk[sp++] = 0x932Eu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 6) ? sp : 6; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x091Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_12BF: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x000Au;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x28FDu, 0x36D0u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_12E1;
L_12C5: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x423Eu;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    stk[sp++] = 0x9380u;
    { st = call_sub_ostk(vm, 0x544Fu, 0x05F6u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (_lrsp > 0) { uint16_t _rt = _lret[--_lrsp]; switch (_rt) { case 0x12E6u: goto L_12E6; case 0x12ECu: goto L_12EC; case 0x12EFu: goto L_12EF; default: break; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
L_12CC: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x4246u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _i = (sp > 0) ? stk[--sp] : 0u, _b = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_b + _i * 2u)); }
    if (_lrsp > 0) { uint16_t _rt = _lret[--_lrsp]; switch (_rt) { case 0x12E6u: goto L_12E6; case 0x12ECu: goto L_12EC; case 0x12EFu: goto L_12EF; default: break; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0030u;
    stk[sp++] = 0x0018u;
L_12D5: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x01A0u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0x0050u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    if (_lrsp > 0) { uint16_t _rt = _lret[--_lrsp]; switch (_rt) { case 0x12E6u: goto L_12E6; case 0x12ECu: goto L_12EC; case 0x12EFu: goto L_12EF; default: break; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { st = call_sub_ostk(vm, 0x2078u, 0x11B0u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _w); }
L_12E1: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_12F2;
    { if (_lrsp >= 32) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_CALL_DEPTH; } _lret[_lrsp++] = 0x12E6u; goto L_12D5; }
L_12E6: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0018u;
    stk[sp++] = 0x0030u;
    { if (_lrsp >= 32) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_CALL_DEPTH; } _lret[_lrsp++] = 0x12ECu; goto L_12CC; }
L_12EC: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0004u;
    { if (_lrsp >= 32) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_CALL_DEPTH; } _lret[_lrsp++] = 0x12EFu; goto L_12C5; }
L_12EF: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 8) ? sp : 8; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x56EEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_12F2: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _a = (uint16_t)((int)vm->bp + (-22)); uint16_t _pv = vm38cd_rd16(vm, vm->ss, _a); vm->tmp = _pv; vm38cd_wr16(vm, vm->ss, _a, (uint16_t)(_pv + 1u)); }
    goto L_129A;
L_12F5: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { st = call_sub_ostk(vm, 0x28FDu, 0x3752u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x28FDu, 0x3748u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0010u;
    stk[sp++] = 0x9388u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x023Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x3B1Au, 0x6640u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

/* V88 mod08 2078:10BE (0x2183E) fidx=70 bx=0x10DC */
Vm38cdStatus decomp_2078_10be(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 204u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 204u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    Vm38cdStatus st = VM38CD_OK;
    stk[sp++] = 0x0001u;
    stk[sp++] = 0x54FCu;
    stk[sp++] = 0x9380u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x04BCu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x10ABu;
    stk[sp++] = 0x932Eu;
    { uint16_t _ca[16] = {0}; int _an = (sp >= 6) ? 6 : sp; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x091Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x10ABu;
    stk[sp++] = 0x9380u;
    { uint16_t _ca[16] = {0}; int _an = (vm->enable_switch_w && sp >= 1) ? 1 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x05F6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x9380u;
    { uint16_t _ca[16] = {0}; int _an = (vm->enable_switch_w && sp >= 1) ? 1 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x544Fu, 0x05F6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _ca[16] = {0}; int _an = (sp >= 4) ? 4 : sp; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5EFAu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u);
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

