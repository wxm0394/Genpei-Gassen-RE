/* Main.exe 38CD P-Code 1:1 Pure-C Decompilation — mod24 (45 functions) */
#include "../pcode_decomp_internal.h"

/* 15) 43B3:4438 (0x47F68, Mod 24, 5 insns) */
Vm38cdStatus decomp_43b3_4438(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t base = (nargs > 0) ? args[0] : 0u;
    uint16_t val  = (nargs > 1) ? args[1] : 0u;
    uint16_t idx  = (nargs > 2) ? args[2] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(base + idx * 2u), val);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 16) 43B3:4444 (0x47F74, Mod 24, 4 insns) */
Vm38cdStatus decomp_43b3_4444(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t base = (nargs > 0) ? args[0] : 0u;
    uint16_t idx  = (nargs > 1) ? args[1] : 0u;
    uint16_t val  = vm38cd_rd16(vm, vm->ds, (uint16_t)(base + idx * 2u));
    if (out_ret) *out_ret = val;
    return VM38CD_OK;
}

/* 17) 43B3:4532 (0x48062, Mod 24, 10 insns) */
Vm38cdStatus decomp_43b3_4532(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    uint16_t a1  = (nargs > 1) ? args[1] : 0u;
    uint16_t a2  = (nargs > 2) ? args[2] : 0u;
    uint16_t a3  = (nargs > 3) ? args[3] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(obj + 0x40u), a3);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(obj + 0x42u), a2);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(obj + 0x44u), a1);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 18) 43B3:4742 (0x48272, Mod 24, 9 insns) — init struct byte=0xFF, word@+1=0 (V47) */
Vm38cdStatus decomp_43b3_4742(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    vm38cd_wr8(vm, vm->ds, obj, 0xFFu);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(obj + 1u), 0u);
    if (out_ret) *out_ret = obj;
    return VM38CD_OK;
}

/* 19) 43B3:4754 (0x48284, Mod 24, 9 insns) — init struct byte=0xFF, word@+1=0 (V47) */
Vm38cdStatus decomp_43b3_4754(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    vm38cd_wr8(vm, vm->ds, obj, 0xFFu);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(obj + 1u), 0u);
    if (out_ret) *out_ret = obj;
    return VM38CD_OK;
}

/* 20) 43B3:47B0 (0x482E0, Mod 24, 3 insns) — return *(u16*)DS:(arg0+0x64) (V47) */
Vm38cdStatus decomp_43b3_47b0(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    uint16_t val = vm38cd_rd16(vm, vm->ds, (uint16_t)(obj + 0x64u));
    if (out_ret) *out_ret = val;
    return VM38CD_OK;
}

/* 21) 43B3:47BC (0x482EC, Mod 24, 4 insns) — DS:08AA = 0x0B01; return 1 (V47) */
Vm38cdStatus decomp_43b3_47bc(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    vm38cd_wr16(vm, vm->ds, 0x08AAu, 0x0B01u);
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

/* 22) 43B3:48AC (0x483DC, Mod 24, 9 insns) — *(u8*)DS:(arg0 + arg2*13 + arg1) = 0 (V47) */
Vm38cdStatus decomp_43b3_48ac(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t base = (nargs > 0) ? args[0] : 0u;
    uint16_t col  = (nargs > 1) ? args[1] : 0u;
    uint16_t row  = (nargs > 2) ? args[2] : 0u;
    uint16_t addr = (uint16_t)(base + (uint16_t)(row * 13u) + col);
    vm38cd_wr8(vm, vm->ds, addr, 0u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 23) 43B3:49CC (0x484FC, Mod 24, 8 insns) — RET_LOCAL bottom value = 0 (V47) */
Vm38cdStatus decomp_43b3_49cc(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 100u;
    return VM38CD_OK;
}

/* 24) 43B3:4D6A (0x4889A, Mod 24, 7 insns) — DS:94E8 = 0x00002BE0 + 0x0000F560 (V47) */
Vm38cdStatus decomp_43b3_4d6a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t sum = (uint32_t)(0x2BE00000u + 0xF5600000u);
    vm38cd_wr32(vm, vm->ds, 0x94E8u, sum);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 25) 43B3:5394 (0x48EC4, Mod 24, 9 insns) — *(u8*)DS:(arg0+3) ^= 0x80 (V47) */
Vm38cdStatus decomp_43b3_5394(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    uint16_t addr = (uint16_t)(obj + 3u);
    uint8_t v = vm38cd_rd8(vm, vm->ds, addr);
    vm38cd_wr8(vm, vm->ds, addr, (uint8_t)(v ^ 0x80u));
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_43b3_4492(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t a1   = (nargs > 1) ? args[1] : 0u;
    uint16_t a2   = (nargs > 2) ? args[2] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x00u), a2);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x02u), 0xFFFFu);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x04u), a1);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x06u), 0u);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x08u), 0u);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x0Au), 0u);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x0Cu), 0u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 27) 43B3:4516 (0x48046, Mod 24, 5 insns) — set this+0x38=a2, this+0x3A=a1 (V48) */
Vm38cdStatus decomp_43b3_4516(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t a1   = (nargs > 1) ? args[1] : 0u;
    uint16_t a2   = (nargs > 2) ? args[2] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x38u), a2);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x3Au), a1);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 28) 43B3:4524 (0x48054, Mod 24, 5 insns) — set this+0x3C=a2, this+0x3E=a1 (V48) */
Vm38cdStatus decomp_43b3_4524(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t a1   = (nargs > 1) ? args[1] : 0u;
    uint16_t a2   = (nargs > 2) ? args[2] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x3Cu), a2);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x3Eu), a1);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 29) 43B3:4546 (0x48076, Mod 24, 3 insns) — set this+0x36=a1 (V48) */
Vm38cdStatus decomp_43b3_4546(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t a1   = (nargs > 1) ? args[1] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x36u), a1);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 30) 43B3:4650 (0x48180, Mod 24, 2 insns) — return *(u16*)DS:(this+0x0A) (V48) */
Vm38cdStatus decomp_43b3_4650(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t val  = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x0Au));
    if (out_ret) *out_ret = val;
    return VM38CD_OK;
}

/* 31) 43B3:484C (0x4837C, Mod 24, 4 insns) — return (int16_t)DS:(this+0x12) / 2048 (V48) */
Vm38cdStatus decomp_43b3_484c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    int16_t  raw  = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x12u));
    int16_t  q    = (int16_t)(raw / 2048);
    if (out_ret) *out_ret = (uint16_t)q;
    return VM38CD_OK;
}

/* 32) 43B3:485A (0x4838A, Mod 24, 4 insns) — return (int16_t)DS:(this+0x14) / 2048 (V48) */
Vm38cdStatus decomp_43b3_485a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    int16_t  raw  = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x14u));
    int16_t  q    = (int16_t)(raw / 2048);
    if (out_ret) *out_ret = (uint16_t)q;
    return VM38CD_OK;
}

/* 33) 43B3:45BA (0x480EA, Mod 24, 3 insns) — CWin dtor forwarder -> 3B1A:19E8 (V48) */
Vm38cdStatus decomp_43b3_45ba(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x19E8u, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 34) 43B3:46CE (0x481FE, Mod 24, 3 insns) — CWin dtor forwarder -> 3B1A:19E8 (V48) */
Vm38cdStatus decomp_43b3_46ce(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x19E8u, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 35) 43B3:45A6 (0x480D6, Mod 24, 10 insns) — scalar deleting dtor (45BA + 1055:0E06) (V48) */
Vm38cdStatus decomp_43b3_45a6(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self  = (nargs > 0) ? args[0] : 0u;
    uint16_t flags = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_43b3_45ba(vm, &self, 1u, &r, NULL);
    if (st != VM38CD_OK) return st;
    if (flags & 1u) {
        st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &self, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 36) 43B3:46BA (0x481EA, Mod 24, 10 insns) — scalar deleting dtor (46CE + 1055:0E06) (V48) */
Vm38cdStatus decomp_43b3_46ba(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self  = (nargs > 0) ? args[0] : 0u;
    uint16_t flags = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_43b3_46ce(vm, &self, 1u, &r, NULL);
    if (st != VM38CD_OK) return st;
    if (flags & 1u) {
        st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &self, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 37) 43B3:4394 (0x47EC4, Mod 24, 10 insns) — scalar deleting dtor (3B1A:3690 + 1055:0E06) (V48) */
Vm38cdStatus decomp_43b3_4394(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self  = (nargs > 0) ? args[0] : 0u;
    uint16_t flags = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x3690u, &self, 0u, &r);
    if (st != VM38CD_OK) return st;
    if (flags & 1u) {
        st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &self, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 38) 43B3:4726 (0x48256, Mod 24, 5 insns) — init DS:9388 & DS:938C via 4742/4754 (V48) */
Vm38cdStatus decomp_43b3_4726(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t p1 = 0x9388u, p2 = 0x938Cu;
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_43b3_4742(vm, &p1, 1u, &r, NULL);
    if (st != VM38CD_OK) return st;
    st = decomp_43b3_4754(vm, &p2, 1u, &r, NULL);
    if (out_ret) *out_ret = r;
    return st;
}

/* 39) 43B3:4960 (0x48490, Mod 24, 7 insns) — crect_4arg(&DS:94D0, 16, 280, 376, 216) (V48) */
Vm38cdStatus decomp_43b3_4960(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x94D0u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 40) 43B3:4D54 (0x48884, Mod 24, 7 insns) — crect_4arg(&DS:94DC, 16, 280, 376, 216) (V48) */
Vm38cdStatus decomp_43b3_4d54(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x94DCu, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 41) 43B3:5388 (0x48EB8, Mod 24, 3 insns) — static init pair (4D54 + 4D6A) (V48) */
Vm38cdStatus decomp_43b3_5388(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t r1 = 0u, r2 = 0u;
    Vm38cdStatus st = decomp_43b3_4d54(vm, NULL, 0u, &r1, NULL);
    if (st != VM38CD_OK) return st;
    st = decomp_43b3_4d6a(vm, NULL, 0u, &r2, NULL);
    if (out_ret) *out_ret = r1;
    return st;
}

/* 42) 43B3:48BE (0x483EE, Mod 24, 13 insns) — reset vtable=0x762A & optional vcall (V48) */
Vm38cdStatus decomp_43b3_48be(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    vm38cd_wr16(vm, vm->ds, self, 0x762Au);
    uint16_t sub = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x50u));
    (void)sub; /* 0xCB CALL_VIRTUAL is a C++ vtable dtor stub (no-op in VM38CD) */
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 43) 43B3:4940 (0x48470, Mod 24, 10 insns) — scalar deleting dtor (48BE + 1055:0E06) (V48) */
Vm38cdStatus decomp_43b3_4940(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self  = (nargs > 0) ? args[0] : 0u;
    uint16_t flags = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_43b3_48be(vm, &self, 1u, &r, NULL);
    if (st != VM38CD_OK) return st;
    if (flags & 1u) {
        st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &self, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 112) 43B3:44C4 (0x47FF4, Mod 24, 3 insns) — dtor forwarder -> 1055:5B32 (V52) */
Vm38cdStatus decomp_43b3_44c4(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x16082u, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 113) 43B3:459A (0x480CA, Mod 24, 3 insns) — dtor forwarder -> 3B1A:3238 (V52) */
Vm38cdStatus decomp_43b3_459a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3E3D8u, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 114) 43B3:462A (0x4815A, Mod 24, 3 insns) — dtor forwarder -> 3B1A:31AC (V52) */
Vm38cdStatus decomp_43b3_462a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3E34Cu, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 115) 43B3:46AE (0x481DE, Mod 24, 3 insns) — dtor forwarder -> 3B1A:3488 (V52) */
Vm38cdStatus decomp_43b3_46ae(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_3b1a_3488(vm, &self, 1u, &r, NULL);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 116) 43B3:4954 (0x48484, Mod 24, 3 insns) — dtor forwarder -> 3B1A:3488 (V52) */
Vm38cdStatus decomp_43b3_4954(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_3b1a_3488(vm, &self, 1u, &r, NULL);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 117) 43B3:4736 (0x48266, Mod 24, 3 insns) — static init 43B3:4710 + 43B3:4726 (V52) */
Vm38cdStatus decomp_43b3_4736(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x48240u, NULL, 0u, &r);
    if (st != VM38CD_OK) return st;
    st = decomp_43b3_4726(vm, NULL, 0u, &r, NULL);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 118) 43B3:4D48 (0x48878, Mod 24, 3 insns) — static init 43B3:4960 + 43B3:4976 (V52) */
Vm38cdStatus decomp_43b3_4d48(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_43b3_4960(vm, NULL, 0u, &r, NULL);
    if (st != VM38CD_OK) return st;
    st = vm38cd_call(vm, 0x484A6u, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 119) 43B3:43BC (0x47EEC, Mod 24, 6 insns) — ctor: 3B1A:3458 + vtable 0x6FD6 (V52) */
Vm38cdStatus decomp_43b3_43bc(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3E5F8u, &self, 1u, &r);
    if (st != VM38CD_OK) return st;
    vm38cd_wr16(vm, vm->ds, self, 0x6FD6u);
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 120) 43B3:43A8 (0x47ED8, Mod 24, 10 insns) — scalar deleting dtor (18A6:4F5A + 1055:0E06) (V52) */
Vm38cdStatus decomp_43b3_43a8(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self  = (nargs > 0) ? args[0] : 0u;
    uint16_t flags = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x1D9BAu, &self, 1u, &r);
    if (st != VM38CD_OK) return st;
    if (flags & 1u) {
        st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &self, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 121) 43B3:44B0 (0x47FE0, Mod 24, 10 insns) — scalar deleting dtor (43B3:44C4 + 1055:0E06) (V52) */
Vm38cdStatus decomp_43b3_44b0(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self  = (nargs > 0) ? args[0] : 0u;
    uint16_t flags = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_43b3_44c4(vm, &self, 1u, &r, NULL);
    if (st != VM38CD_OK) return st;
    if (flags & 1u) {
        st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &self, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 122) 43B3:45C6 (0x480F6, Mod 24, 10 insns) — scalar deleting dtor (2078:4AF4 + 1055:0E06) (V52) */
Vm38cdStatus decomp_43b3_45c6(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self  = (nargs > 0) ? args[0] : 0u;
    uint16_t flags = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x25274u, &self, 1u, &r);
    if (st != VM38CD_OK) return st;
    if (flags & 1u) {
        st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &self, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 123) 43B3:47CA (0x482FA, Mod 24, 10 insns) — scalar deleting dtor (43B3:459A + 1055:0E06) (V52) */
Vm38cdStatus decomp_43b3_47ca(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self  = (nargs > 0) ? args[0] : 0u;
    uint16_t flags = (nargs > 1) ? args[1] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = decomp_43b3_459a(vm, &self, 1u, &r, NULL);
    if (st != VM38CD_OK) return st;
    if (flags & 1u) {
        st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &self, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 124) 43B3:4636 (0x48166, Mod 24, 12 insns) — ctor: 18A6:2508 + vtable 0x73FA + fields +6/+8/+10 (V52) */
Vm38cdStatus decomp_43b3_4636(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t a1   = (nargs > 1) ? args[1] : 0u;
    uint16_t a2   = (nargs > 2) ? args[2] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x18A6u, 0x2508u, &self, 1u, &r);
    if (st != VM38CD_OK) return st;
    vm38cd_wr16(vm, vm->ds, self, 0x73FAu);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 6u), a2);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 8u), a1);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 10u), 0u);
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 125) 43B3:4DD4 (0x48904, Mod 24, 40 insns) — pick active battle officer passing 43B3:12CA (V52) */
Vm38cdStatus decomp_43b3_4dd4(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t side = (nargs > 0) ? args[0] : 0u;
    int16_t  cnt  = (int16_t)(vm38cd_rd16(vm, vm->ds, (uint16_t)(0x947Au + side * 2u)) - 1u);
    uint32_t r = 0u;
    if (vm38cd_rd16(vm, vm->ds, (uint16_t)(0x9482u + side * 10u)) == 0u) {
        uint16_t oid = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x9466u + side * 10u));
        Vm38cdStatus st = vm38cd_call_native(vm, 0x43B3u, 0x12CAu, &oid, 1u, &r);
        if (st != VM38CD_OK) return st;
        if ((r & 0xFFFFu) != 0u) {
            if (out_ret) *out_ret = oid;
            return VM38CD_OK;
        }
    }
    uint16_t cnt_u = (uint16_t)cnt;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x5C1Cu, &cnt_u, 1u, &r);
    if (st != VM38CD_OK) return st;
    int16_t idx = (int16_t)((uint16_t)(r & 0xFFFFu) + 1u);
    for (int16_t iter = 0; iter < cnt; iter++) {
        if (vm38cd_rd16(vm, vm->ds, (uint16_t)(0x9482u + side * 10u + (uint16_t)idx * 2u)) == 0u) {
            uint16_t oid = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x9466u + side * 10u + (uint16_t)idx * 2u));
            st = vm38cd_call_native(vm, 0x43B3u, 0x12CAu, &oid, 1u, &r);
            if (st != VM38CD_OK) return st;
            if ((r & 0xFFFFu) != 0u) {
                if (out_ret) *out_ret = oid;
                return VM38CD_OK;
            }
        }
        idx++;
        if (idx > cnt) idx = 1;
    }
    if (out_ret) *out_ret = 0xFFFFu;
    return VM38CD_OK;
}

/* 127) 43B3:4BCC (0x486FC, Mod 24, 135 insns) — battle AI command & rout selector (V52) */
Vm38cdStatus decomp_43b3_4bcc(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t side = (nargs > 0) ? args[0] : 0u;
    uint16_t saved_sp = vm->sp;
    uint16_t saved_bp = vm->bp;
    uint16_t bp = (uint16_t)(saved_sp - 8u);
    uint16_t sp = (uint16_t)(bp - 128u);
    for (uint16_t off = 0u; off < 128u; off += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(sp + off), 0u);
    vm->bp = bp;
    vm->sp = sp;
    uint32_t r = 0u;

    uint16_t ldr = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x9466u + side * 10u));
    uint16_t a39f8[1] = { (uint16_t)(bp - 112u) };
    Vm38cdStatus st = vm38cd_call(vm, 0x3EB94u, a39f8, 1u, &r);
    if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }

    uint16_t clan_w = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x94B8u + side * 2u));
    uint16_t a2e3c[2] = { (uint16_t)(bp - 22u), clan_w };
    st = vm38cd_call(vm, 0x3DFD8u, a2e3c, 2u, &r);
    if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }

    uint16_t a6f86[4] = { (uint16_t)(bp - 112u), 0xFFFFu, 0xFFFFu, ldr };
    st = vm38cd_call(vm, 0x42122u, a6f86, 4u, &r);
    if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }

    uint16_t a007c[4] = { (uint16_t)(bp - 118u), 200u, 320u, 0x0BF1u };
    st = vm38cd_call_native(vm, 0x3B1Au, 0x007Cu, a007c, 4u, &r);
    if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }

    uint16_t a6972[1] = { (uint16_t)(bp - 112u) };
    st = vm38cd_call(vm, 0x41B0Eu, a6972, 1u, &r);
    if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }

    uint16_t chosen = 4u;
    bool decided = false;

    /* Branch 1: Rout check (43B3:18A4 + units >= 3 + troops ratio + DS:94B6 != 3) */
    uint16_t clan_cur = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x94B8u + side * 2u));
    st = vm38cd_call_native(vm, 0x43B3u, 0x18A4u, &clan_cur, 1u, &r);
    if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
    if ((r & 0xFFFFu) != 0u &&
        (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(0x947Eu + side * 2u)) >= 3) {
        uint16_t grid = vm38cd_rd16(vm, vm->ds, 0x9496u);
        uint16_t as[2] = { grid, side };
        uint32_t rs = 0u, rr = 0u, ro = 0u, rv = 0u;
        st = vm38cd_call_native(vm, 0x43B3u, 0x7286u, as, 2u, &rs);
        if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
        uint16_t t_self = (uint16_t)((rs & 0xFFFFu) / 100u);
        uint16_t c100 = 100u;
        st = vm38cd_call_native(vm, 0x3B1Au, 0x5C1Cu, &c100, 1u, &rr);
        if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
        int16_t lhs = (int16_t)((uint16_t)(t_self * (uint16_t)(rr & 0xFFFFu)));
        uint16_t ao[2] = { grid, (uint16_t)(1u - side) };
        st = vm38cd_call_native(vm, 0x43B3u, 0x7286u, ao, 2u, &ro);
        if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
        uint16_t t_opp = (uint16_t)((ro & 0xFFFFu) / 100u);
        st = vm38cd_call_native(vm, 0x43B3u, 0x07D8u, &ldr, 1u, &rv);
        if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
        int16_t rhs = (int16_t)(((uint16_t)(t_opp * (uint16_t)(rv & 0xFFFFu))) >> 1);
        if (lhs < rhs && vm38cd_rd16(vm, vm->ds, 0x94B6u) != 3u) {
            chosen = 2u;
            decided = true;
        }
    }

    /* Branch 2: Stratagem check (43B3:18BA + 4D7E/4DD4 + rand(200) < 0A6C(ldr)) */
    if (!decided) {
        clan_cur = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x94B8u + side * 2u));
        st = vm38cd_call_native(vm, 0x43B3u, 0x18BAu, &clan_cur, 1u, &r);
        if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
        if ((r & 0xFFFFu) != 0u) {
            uint32_t r1 = 0u, r2 = 0u;
            st = vm38cd_call(vm, 0x488AEu, &side, 1u, &r1);
            if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
            bool has_off = ((r1 & 0xFFFFu) != 0xFFFFu);
            if (!has_off) {
                st = decomp_43b3_4dd4(vm, &side, 1u, &r2, NULL);
                if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
                has_off = ((r2 & 0xFFFFu) != 0xFFFFu);
            }
            if (has_off) {
                uint16_t c200 = 200u;
                uint32_t rr = 0u, rv = 0u;
                st = vm38cd_call_native(vm, 0x3B1Au, 0x5C1Cu, &c200, 1u, &rr);
                if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
                st = vm38cd_call_native(vm, 0x43B3u, 0x0A6Cu, &ldr, 1u, &rv);
                if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
                if ((int16_t)(rr & 0xFFFFu) < (int16_t)(rv & 0xFFFFu)) {
                    chosen = 1u;
                    decided = true;
                }
            }
        }
    }

    /* Branch 3 & 4: Attack (0), Defend (3), Wait (4) */
    if (!decided) {
        uint16_t c100 = 100u;
        uint32_t rr = 0u, rv = 0u;
        st = vm38cd_call_native(vm, 0x3B1Au, 0x5C1Cu, &c100, 1u, &rr);
        if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
        st = vm38cd_call_native(vm, 0x43B3u, 0x0886u, &ldr, 1u, &rv);
        if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
        if ((int16_t)(rr & 0xFFFFu) < (int16_t)(rv & 0xFFFFu)) {
            chosen = 0u;
        } else {
            st = vm38cd_call_native(vm, 0x3B1Au, 0x5C1Cu, &c100, 1u, &rr);
            if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
            st = vm38cd_call_native(vm, 0x43B3u, 0x0BB6u, &ldr, 1u, &rv);
            if (st != VM38CD_OK) { vm->sp = saved_sp; return st; }
            chosen = ((int16_t)(rr & 0xFFFFu) < (int16_t)(rv & 0xFFFFu)) ? 3u : 4u;
        }
    }

    uint16_t a3a12[1] = { (uint16_t)(bp - 74u) };
    st = vm38cd_call(vm, 0x3EBAEu, a3a12, 1u, &r);
    vm->sp = saved_sp; vm->bp = saved_bp;
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = chosen;
    return VM38CD_OK;
}

/* 126) 43B3:5172 (0x48CA2, Mod 24, 83 insns) — pick battle officer for duel/event if outnumbered (V52) */
Vm38cdStatus decomp_43b3_5172(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t side   = (nargs > 0) ? args[0] : 0u;
    int16_t  thresh = (int16_t)((nargs > 1) ? args[1] : 0u);
    uint16_t opp    = (uint16_t)(1u - side);
    uint16_t cur_cnt = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x947Eu + side * 2u));
    if (cur_cnt == 1u) {
        if (out_ret) *out_ret = 0xFFFFu;
        return VM38CD_OK;
    }
    uint16_t grid = vm38cd_rd16(vm, vm->ds, 0x9496u);
    uint16_t a_self[2] = { grid, side };
    uint16_t a_opp[2]  = { grid, opp };
    uint32_t r1 = 0u, r2 = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x43B3u, 0x7286u, a_self, 2u, &r1);
    if (st != VM38CD_OK) return st;
    st = vm38cd_call_native(vm, 0x43B3u, 0x7286u, a_opp, 2u, &r2);
    if (st != VM38CD_OK) return st;
    int16_t t_self = (int16_t)(r1 & 0xFFFFu);
    int16_t t_opp2 = (int16_t)((uint16_t)(r2 & 0xFFFFu) << 1);
    if (t_self >= t_opp2) {
        if (out_ret) *out_ret = 0xFFFFu;
        return VM38CD_OK;
    }
    int16_t opp_cnt = (int16_t)vm38cd_rd16(vm, vm->ds, (uint16_t)(0x947Eu + opp * 2u));
    if ((int16_t)(cur_cnt + 2u) < opp_cnt) {
        if (out_ret) *out_ret = 0xFFFFu;
        return VM38CD_OK;
    }
    int16_t cnt = (int16_t)(vm38cd_rd16(vm, vm->ds, (uint16_t)(0x947Au + side * 2u)) - 1u);
    uint16_t cnt_u = (uint16_t)cnt;
    uint32_t r = 0u;
    st = vm38cd_call_native(vm, 0x3B1Au, 0x5C1Cu, &cnt_u, 1u, &r);
    if (st != VM38CD_OK) return st;
    int16_t idx = (int16_t)((uint16_t)(r & 0xFFFFu) + 1u);
    for (int16_t iter = 0; iter < cnt; iter++) {
        if (vm38cd_rd16(vm, vm->ds, (uint16_t)(0x9482u + side * 10u + (uint16_t)idx * 2u)) == 0u) {
            uint16_t oid = vm38cd_rd16(vm, vm->ds, (uint16_t)(0x9466u + side * 10u + (uint16_t)idx * 2u));
            st = vm38cd_call_native(vm, 0x43B3u, 0x07D8u, &oid, 1u, &r);
            if (st != VM38CD_OK) return st;
            int16_t val = (int16_t)((uint16_t)(r & 0xFFFFu) + 10u);
            if (val >= thresh) {
                if (out_ret) *out_ret = oid;
                return VM38CD_OK;
            }
        }
        idx++;
        if (idx > cnt) idx = 1;
    }
    if (out_ret) *out_ret = 0xFFFFu;
    return VM38CD_OK;
}

