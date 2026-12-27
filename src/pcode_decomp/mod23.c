/* Main.exe 38CD P-Code 1:1 Pure-C Decompilation — mod23 (48 functions) */
#include "../pcode_decomp_internal.h"

/* 13) 43B3:44F0 (0x48020, Mod 23, 4 insns) */
Vm38cdStatus decomp_43b3_44f0(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    uint16_t val = (nargs > 1) ? args[1] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(obj + 0x42u), val);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 14) 43B3:44FC (0x4802C, Mod 23, 7 insns) */
Vm38cdStatus decomp_43b3_44fc(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    if (vm38cd_rd16(vm, vm->ds, (uint16_t)(obj + 0x40u)) != 0u) {
        vm38cd_wr16(vm, vm->ds, 0x08AAu, 0x0B00u);
    }
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_43b3_4474(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x00u), 0u);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x02u), 0xFFFFu);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x04u), 0u);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x06u), 0u);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x08u), 0u);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x0Au), 0u);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x0Cu), 0u);
    if (out_ret) *out_ret = self;
    return VM38CD_OK;
}

/* 161) 43B3:436A (0x47E9A, Mod 23, 3 insns) — return *(u8*)(self + 0) (V55) */
Vm38cdStatus decomp_43b3_436a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    if (out_ret) *out_ret = vm38cd_rd8(vm, vm->ds, self);
    return VM38CD_OK;
}

/* 162) 43B3:44E4 (0x48014, Mod 23, 3 insns) — return *(u16*)(self + 0x62) (V55) */
Vm38cdStatus decomp_43b3_44e4(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    if (out_ret) *out_ret = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x62u));
    return VM38CD_OK;
}

/* 163) 43B3:450E (0x4803E, Mod 23, 1 insn) — empty void RET (V55) */
Vm38cdStatus decomp_43b3_450e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 164) 43B3:4552 (0x48082, Mod 23, 1 insn) — empty void RET (V55) */
Vm38cdStatus decomp_43b3_4552(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 165) 43B3:4666 (0x48196, Mod 23, 3 insns) — return *(u16*)(self + 0x5E) (V55) */
Vm38cdStatus decomp_43b3_4666(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    if (out_ret) *out_ret = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x5Eu));
    return VM38CD_OK;
}

/* 166) 43B3:4680 (0x481B0, Mod 23, 3 insns) — *(u16*)(self + 0x38) = arg1 (V55) */
Vm38cdStatus decomp_43b3_4680(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t val  = (nargs > 1) ? args[1] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x38u), val);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 167) 43B3:468C (0x481BC, Mod 23, 6 insns) — *(u16*)(self + 0x36) = (arg1 != 0) ? 1 : 0 (V55) */
Vm38cdStatus decomp_43b3_468c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t val  = (nargs > 1) ? args[1] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x36u), (val != 0u) ? 1u : 0u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 168) 43B3:4766 (0x48296, Mod 23, 7 insns) — set self+0x0E/0x10/0x12 = arg3/arg2/arg1 (V55) */
Vm38cdStatus decomp_43b3_4766(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t a1   = (nargs > 1) ? args[1] : 0u;
    uint16_t a2   = (nargs > 2) ? args[2] : 0u;
    uint16_t a3   = (nargs > 3) ? args[3] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x0Eu), a3);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x10u), a2);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x12u), a1);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 169) 43B3:4778 (0x482A8, Mod 23, 7 insns) — set 3x u32 fields self+0x14/0x18/0x1C (V55) */
Vm38cdStatus decomp_43b3_4778(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t l1 = ((uint32_t)((nargs > 2) ? args[2] : 0u) << 16) | ((nargs > 1) ? args[1] : 0u);
    uint32_t l2 = ((uint32_t)((nargs > 4) ? args[4] : 0u) << 16) | ((nargs > 3) ? args[3] : 0u);
    uint32_t l3 = ((uint32_t)((nargs > 6) ? args[6] : 0u) << 16) | ((nargs > 5) ? args[5] : 0u);
    vm38cd_wr32(vm, vm->ds, (uint16_t)(self + 0x14u), l3);
    vm38cd_wr32(vm, vm->ds, (uint16_t)(self + 0x18u), l2);
    vm38cd_wr32(vm, vm->ds, (uint16_t)(self + 0x1Cu), l1);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 170) 43B3:478C (0x482BC, Mod 23, 7 insns) — set self+0x20/0x22/0x24 = arg3/arg2/arg1 (V55) */
Vm38cdStatus decomp_43b3_478c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t a1   = (nargs > 1) ? args[1] : 0u;
    uint16_t a2   = (nargs > 2) ? args[2] : 0u;
    uint16_t a3   = (nargs > 3) ? args[3] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x20u), a3);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x22u), a2);
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 0x24u), a1);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 171) 43B3:479E (0x482CE, Mod 23, 7 insns) — if *(self+0x60) DS:08AA=0x0B01; return 1 (V55) */
Vm38cdStatus decomp_43b3_479e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    if (vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x60u)) != 0u) {
        vm38cd_wr16(vm, vm->ds, 0x08AAu, 0x0B01u);
    }
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

/* 172) 43B3:47FE (0x4832E, Mod 23, 3 insns) — return *(u16*)(self + 0x4E) (V55) */
Vm38cdStatus decomp_43b3_47fe(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    if (out_ret) *out_ret = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x4Eu));
    return VM38CD_OK;
}

/* 173) 43B3:4922 (0x48452, Mod 23, 2 insns) — return 0 (V55) */
Vm38cdStatus decomp_43b3_4922(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 174) 43B3:4976 (0x484A6, Mod 23, 7 insns) — DS:94D8 = 0x2BE00000 + 0xF5600000 (V55) */
Vm38cdStatus decomp_43b3_4976(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    vm38cd_wr32(vm, vm->ds, 0x94D8u, 0x2BE00000u + 0xF5600000u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 175) 43B3:4710 (0x48240, Mod 23, 7 insns) — crect_4arg(&DS:933A, 16, 280, 376, 216) (V55) */
Vm38cdStatus decomp_43b3_4710(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t ca[5] = { 0x933Au, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, ca, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 176) 43B3:4672 (0x481A2, Mod 23, 5 insns) — strcpy(self + 64, arg1) via 1055:0EB4 (V55) */
Vm38cdStatus decomp_43b3_4672(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t src  = (nargs > 1) ? args[1] : 0u;
    uint16_t ca[2] = { (uint16_t)(self + 64u), src };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x1055u, 0x0EB4u, ca, 2u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 177) 43B3:46DA (0x4820A, Mod 23, 4 insns) — strcpy(*(self + 0x36), arg1) via 1055:0EB4 (V55) */
Vm38cdStatus decomp_43b3_46da(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t src  = (nargs > 1) ? args[1] : 0u;
    uint16_t dst  = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 0x36u));
    uint16_t ca[2] = { dst, src };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x1055u, 0x0EB4u, ca, 2u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 178) 43B3:4912 (0x48442, Mod 23, 6 insns) — free(*(self + 169)) via 1055:0E06 (V55) */
Vm38cdStatus decomp_43b3_4912(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t ptr  = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 169u));
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &ptr, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 179) 43B3:48F2 (0x48422, Mod 23, 10 insns) — scalar deleting dtor 43B3:4912 + 1055:0E06 (V55) */
Vm38cdStatus decomp_43b3_48f2(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x48442u, args, nargs, out_ret);
}

/* 180) 43B3:4388 (0x47EB8, Mod 23, 3 insns) — dtor forwarder -> 3B1A:31AC (V55) */
Vm38cdStatus decomp_43b3_4388(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3E34Cu, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 181) 43B3:4374 (0x47EA4, Mod 23, 10 insns) — scalar deleting dtor 43B3:4388 + 1055:0E06 (V55) */
Vm38cdStatus decomp_43b3_4374(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x47EB8u, args, nargs, out_ret);
}

/* 182) 43B3:43CC (0x47EFC, Mod 23, 3 insns) — dtor forwarder -> 3B1A:3468 (V55) */
Vm38cdStatus decomp_43b3_43cc(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3E608u, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 183) 43B3:43D8 (0x47F08, Mod 23, 10 insns) — scalar deleting dtor 43B3:43CC + 1055:0E06 (V55) */
Vm38cdStatus decomp_43b3_43d8(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x47EFCu, args, nargs, out_ret);
}

/* 184) 43B3:456E (0x4809E, Mod 23, 3 insns) — dtor forwarder -> 3B1A:19E8 (V55) */
Vm38cdStatus decomp_43b3_456e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x19E8u, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 185) 43B3:455A (0x4808A, Mod 23, 10 insns) — scalar deleting dtor 43B3:456E + 1055:0E06 (V55) */
Vm38cdStatus decomp_43b3_455a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x4809Eu, args, nargs, out_ret);
}

/* 186) 43B3:458E (0x480BE, Mod 23, 3 insns) — dtor forwarder -> 3B1A:3238 (V55) */
Vm38cdStatus decomp_43b3_458e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3E3D8u, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 187) 43B3:457A (0x480AA, Mod 23, 10 insns) — scalar deleting dtor 43B3:458E + 1055:0E06 (V55) */
Vm38cdStatus decomp_43b3_457a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x480BEu, args, nargs, out_ret);
}

/* 188) 43B3:47F2 (0x48322, Mod 23, 3 insns) — dtor forwarder -> 3B1A:3238 (V55) */
Vm38cdStatus decomp_43b3_47f2(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3E3D8u, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 189) 43B3:47DE (0x4830E, Mod 23, 10 insns) — scalar deleting dtor 43B3:47F2 + 1055:0E06 (V55) */
Vm38cdStatus decomp_43b3_47de(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x48322u, args, nargs, out_ret);
}

/* 190) 43B3:4906 (0x48436, Mod 23, 3 insns) — dtor forwarder -> 3B1A:3488 (V55) */
Vm38cdStatus decomp_43b3_4906(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x3E628u, &self, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 191) 43B3:4616 (0x48146, Mod 23, 10 insns) — scalar deleting dtor 43B3:462A + 1055:0E06 (V55) */
Vm38cdStatus decomp_43b3_4616(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x4815Au, args, nargs, out_ret);
}

/* 192) 43B3:469A (0x481CA, Mod 23, 10 insns) — scalar deleting dtor 43B3:46AE + 1055:0E06 (V55) */
Vm38cdStatus decomp_43b3_469a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x481DEu, args, nargs, out_ret);
}

/* 193) 43B3:492C (0x4845C, Mod 23, 10 insns) — scalar deleting dtor 43B3:4954 + 1055:0E06 (V55) */
Vm38cdStatus decomp_43b3_492c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x48484u, args, nargs, out_ret);
}

/* 194) 43B3:4450 (0x47F80, Mod 23, 10 insns) — scalar deleting dtor 18A6:5750 + 1055:0E06 (V55) */
Vm38cdStatus decomp_43b3_4450(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x1E1B0u, args, nargs, out_ret);
}

/* 195) 43B3:44D0 (0x48000, Mod 23, 10 insns) — scalar deleting dtor 18A6:6626 + 1055:0E06 (V55) */
Vm38cdStatus decomp_43b3_44d0(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x1F086u, args, nargs, out_ret);
}

/* 196) 43B3:45DA (0x4810A, Mod 23, 10 insns) — scalar deleting dtor 2078:4D1A + 1055:0E06 (V55) */
Vm38cdStatus decomp_43b3_45da(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x2549Au, args, nargs, out_ret);
}

/* 197) 43B3:45EE (0x4811E, Mod 23, 10 insns) — scalar deleting dtor 2078:5096 + 1055:0E06 (V55) */
Vm38cdStatus decomp_43b3_45ee(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x25816u, args, nargs, out_ret);
}

/* 198) 43B3:4602 (0x48132, Mod 23, 10 insns) — scalar deleting dtor 2078:532C + 1055:0E06 (V55) */
Vm38cdStatus decomp_43b3_4602(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x25AACu, args, nargs, out_ret);
}

/* 199) 43B3:46E8 (0x48218, Mod 23, 10 insns) — scalar deleting dtor 28FD:25EA + 1055:0E06 (V55) */
Vm38cdStatus decomp_43b3_46e8(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x2B5BAu, args, nargs, out_ret);
}

/* 200) 43B3:46FC (0x4822C, Mod 23, 10 insns) — scalar deleting dtor 28FD:281E + 1055:0E06 (V55) */
Vm38cdStatus decomp_43b3_46fc(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    return decomp_scalar_dtor_helper(vm, 0x2B7EEu, args, nargs, out_ret);
}

Vm38cdStatus decomp_43b3_4a04(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    stk[sp++] = 0x9466u;
    /* CALL_LOCAL oob */
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)), _v); }
    stk[sp++] = 0x9466u;
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    /* CALL_LOCAL oob */
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0886u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-32)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0886u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _v); }
    /* CALL_LOCAL oob */
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x007Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0BF3u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-30)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x6DA2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x938Cu;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x0446u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    /* CALL_LOCAL oob */
    stk[sp++] = (uint16_t)((int)vm->bp + (-24));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x007Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0BF4u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x6D44u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)(int16_t)_a; cmp_b = (int32_t)(int16_t)_b; cmp_u = 0; cmp_v = 1; }
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a > (uint32_t)cmp_b) : (cmp_a > cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a > (int16_t)_b); } if (_tk) goto L_4A3D; }
    stk[sp++] = 0x0000u;
    goto L_4A43;
L_4A3D: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-28)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    stk[sp++] = 0x0001u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a >> (_b & 15u)); }
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5C1Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_4A43: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int)_v + (1)); }
    { st = call_sub_ostk(vm, 0x43B3u, 0x49D0u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x43B3u, 0x498Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_43b3_440a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 192u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 192u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (26)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; uint16_t _s = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, _s, (uint16_t)((int)_bo + (0)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (24)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; uint16_t _s = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, _s, (uint16_t)((int)_bo + (2)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (22)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; uint16_t _s = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, _s, (uint16_t)((int)_bo + (4)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (20)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; uint16_t _s = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, _s, (uint16_t)((int)_bo + (6)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (18)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; uint16_t _s = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, _s, (uint16_t)((int)_bo + (8)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (16)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; uint16_t _s = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, _s, (uint16_t)((int)_bo + (10)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (14)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; uint16_t _s = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, _s, (uint16_t)((int)_bo + (12)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (12)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; uint16_t _s = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, _s, (uint16_t)((int)_bo + (14)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (10)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; uint16_t _s = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, _s, (uint16_t)((int)_bo + (16)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (8)));
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; uint16_t _s = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, _s, (uint16_t)((int)_bo + (18)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_43b3_4464(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x1055u, 0x5AB8u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x708Eu;
    { uint16_t _v = (sp > 0) ? stk[--sp] : 0u; uint16_t _s = vm->ss, _bo = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u)); vm38cd_wr16(vm, _s, (uint16_t)((int)_bo + (0)), _v); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

Vm38cdStatus decomp_43b3_465a(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x18A6u, 0x253Au, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u; vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (out_ret) *out_ret = (sp > 0) ? stk[sp - 1] : 0u;
    vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

/* V86 mod23 43B3:4EBC (0x489EC) fidx=0x34 bx=0x4FBC insns=166 */
Vm38cdStatus decomp_43b3_4ebc(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t stk[1024]; int sp = 0; int _guard = 0; (void)_guard;
    uint16_t _saved_sp = vm->sp, _saved_bp = vm->bp;
    uint16_t _nbp = (uint16_t)(_saved_sp - (uint16_t)nargs * 2u - 6u);
    uint16_t _nsp = (uint16_t)(_nbp - 256u);
    for (uint8_t _i = 0; _i < nargs; _i++) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nbp + 6u + (uint16_t)_i * 2u), args[_i]);
    for (uint16_t _o = 0; _o < 256u; _o += 2u) vm38cd_wr16(vm, vm->ss, (uint16_t)(_nsp + _o), 0u);
    vm->bp = _nbp; vm->sp = _nsp;
    int32_t cmp_a = 0, cmp_b = 0; int cmp_v = 0; int cmp_u = 0; (void)cmp_a; (void)cmp_b; (void)cmp_v; (void)cmp_u;
    uint16_t _lret[32] = {0}; int _lrsp = 0; (void)_lret; (void)_lrsp;
    Vm38cdStatus st = VM38CD_OK; uint32_t cr = 0u; (void)st; (void)cr;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x43B3u, 0x4D82u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x43B3u, 0x4DD8u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)), _w); }
    stk[sp++] = 0x9466u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = 0x000Au;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)((int16_t)_a * (int16_t)_b); }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a + _b); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = vm38cd_rd16(vm, vm->ds, (uint16_t)(_w + 0u)); }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u, _wa = (sp > 0) ? stk[--sp] : 0u; _a = (int32_t)(int16_t)_wa; _b = (int32_t)(int16_t)_wb; } if (_u ? ((uint32_t)_a != (uint32_t)_b) : (_a != _b)) goto L_4EF1; }
L_4ED6: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
L_4ED8: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0xFFFFu;
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u, _wa = (sp > 0) ? stk[--sp] : 0u; _a = (int32_t)(int16_t)_wa; _b = (int32_t)(int16_t)_wb; } if (_u ? ((uint32_t)_a != (uint32_t)_b) : (_a != _b)) goto L_4EDB; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_4EDB: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-232)), (sp > 0) ? stk[sp - 1] : 0u);
    if (_lrsp > 0) { uint16_t _rt = _lret[--_lrsp]; switch (_rt) { case 0x4F01u: goto L_4F01; case 0x4F0Eu: goto L_4F0E; case 0x4F13u: goto L_4F13; case 0x4F6Fu: goto L_4F6F; case 0x4F75u: goto L_4F75; case 0x4FAAu: goto L_4FAA; case 0x4FBBu: goto L_4FBB; default: break; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4EF1;
L_4EE0: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0140u;
    stk[sp++] = 0x00C8u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-234));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x007Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (_lrsp > 0) { uint16_t _rt = _lret[--_lrsp]; switch (_rt) { case 0x4F01u: goto L_4F01; case 0x4F0Eu: goto L_4F0E; case 0x4F13u: goto L_4F13; case 0x4F6Fu: goto L_4F6F; case 0x4F75u: goto L_4F75; case 0x4FAAu: goto L_4FAA; case 0x4FBBu: goto L_4FBB; default: break; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0C06u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { uint16_t _ca[16] = {0}; int _an = (sp >= 2) ? 2 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x6D74u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0001u;
    goto L_4FBB;
L_4EF1: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u, _wa = (sp > 0) ? stk[--sp] : 0u; _a = (int32_t)(int16_t)_wa; _b = (int32_t)(int16_t)_wb; } if (_u ? ((uint32_t)_a != (uint32_t)_b) : (_a != _b)) goto L_4EFF; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
L_4EF7: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u, _wa = (sp > 0) ? stk[--sp] : 0u; _a = (int32_t)(int16_t)_wa; _b = (int32_t)(int16_t)_wb; } if (_u ? ((uint32_t)_a == (uint32_t)_b) : (_a == _b)) goto L_4EFB; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_4EFB: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-232)), (sp > 0) ? stk[sp - 1] : 0u);
    if (_lrsp > 0) { uint16_t _rt = _lret[--_lrsp]; switch (_rt) { case 0x4F01u: goto L_4F01; case 0x4F0Eu: goto L_4F0E; case 0x4F13u: goto L_4F13; case 0x4F6Fu: goto L_4F6F; case 0x4F75u: goto L_4F75; case 0x4FAAu: goto L_4FAA; case 0x4FBBu: goto L_4FBB; default: break; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_4F02;
L_4EFF: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp >= 32) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_CALL_DEPTH; } _lret[_lrsp++] = 0x4F01u; goto L_4ED6; }
L_4F01: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4F07;
L_4F02: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-122)), _w); }
    goto L_4F22;
L_4F07: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u, _wa = (sp > 0) ? stk[--sp] : 0u; _a = (int32_t)(int16_t)_wa; _b = (int32_t)(int16_t)_wb; } if (_u ? ((uint32_t)_a != (uint32_t)_b) : (_a != _b)) goto L_4F0F; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { if (_lrsp >= 32) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_CALL_DEPTH; } _lret[_lrsp++] = 0x4F0Eu; goto L_4EF7; }
L_4F0E: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_4F14;
L_4F0F: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { if (_lrsp >= 32) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_CALL_DEPTH; } _lret[_lrsp++] = 0x4F13u; goto L_4ED8; }
L_4F13: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4F1B;
L_4F14: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-122)), _w); }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
    goto L_4F22;
L_4F1B: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0002u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5C1Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-122)), (sp > 0) ? stk[sp - 1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4F22;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-26)));
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)), _w); }
L_4F22: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = (uint16_t)((int)vm->bp + (-120));
    { st = call_sub_ostk(vm, 0x3B1Au, 0x6FCEu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0001u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-230));
    { uint16_t _ca[16] = {0}; int _an = (sp >= 2) ? 2 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x69DAu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0C07u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-24)));
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u, _wa = (sp > 0) ? stk[--sp] : 0u; _a = (int32_t)(int16_t)_wa; _b = (int32_t)(int16_t)_wb; } if (_u ? ((uint32_t)_a == (uint32_t)_b) : (_a == _b)) goto L_4F35; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_4F35: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x00D5u;
    stk[sp++] = 0x0085u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-234));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x007Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-120));
    { st = call_sub_ostk(vm, 0x3B1Au, 0x6CF0u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = 0xFFFFu;
    stk[sp] = (sp > 0) ? stk[sp - 1] : 0u; sp++;
    stk[sp++] = (uint16_t)((int)vm->bp + (-230));
    { uint16_t _ca[16] = {0}; int _an = (sp >= 4) ? 4 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x6F86u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0C0Au;
    stk[sp++] = 0x01AAu;
    stk[sp++] = 0x010Au;
    stk[sp++] = (uint16_t)((int)vm->bp + (-234));
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x007Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; uint32_t _l = vm38cd_rd32(vm, vm->ds, _w); stk[sp++] = (uint16_t)(_l >> 16); stk[sp++] = (uint16_t)(_l & 0xFFFFu); }
    stk[sp++] = (uint16_t)((int)vm->bp + (-230));
    { uint16_t _ca[16] = {0}; int _an = (sp >= 3) ? 3 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x6AF0u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (((sp > 0) ? stk[--sp] : 0u) != 0u) goto L_4F6D;
L_4F5A: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0001u;
    stk[sp++] = (uint16_t)((int)vm->bp + (-82));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x1CCEu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (_lrsp > 0) { uint16_t _rt = _lret[--_lrsp]; switch (_rt) { case 0x4F01u: goto L_4F01; case 0x4F0Eu: goto L_4F0E; case 0x4F13u: goto L_4F13; case 0x4F6Fu: goto L_4F6F; case 0x4F75u: goto L_4F75; case 0x4FAAu: goto L_4FAA; case 0x4FBBu: goto L_4FBB; default: break; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    stk[sp++] = 0x0001u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-232)), _w); }
L_4F62: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = (uint16_t)((int)vm->bp + (-192));
    { uint16_t _ca[16] = {0}; int _an = (sp >= 1) ? 1 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x6F98u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = (uint16_t)((int)vm->bp + (-82));
    { st = call_sub_ostk(vm, 0x3B1Au, 0x6F20u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-232)));
    if (_lrsp > 0) { uint16_t _rt = _lret[--_lrsp]; switch (_rt) { case 0x4F01u: goto L_4F01; case 0x4F0Eu: goto L_4F0E; case 0x4F13u: goto L_4F13; case 0x4F6Fu: goto L_4F6F; case 0x4F75u: goto L_4F75; case 0x4FAAu: goto L_4FAA; case 0x4FBBu: goto L_4FBB; default: break; } } else if (!vm->enable_ret_quote) { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    goto L_4FBB;
L_4F6D: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (_lrsp >= 32) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_CALL_DEPTH; } _lret[_lrsp++] = 0x4F6Fu; goto L_4F5A; }
L_4F6F: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ds, 0x9518u);
    { uint16_t _ca[16] = {0}; int _an = (sp >= 1) ? 1 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x4C33u, 0x21E6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { if (_lrsp >= 32) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_CALL_DEPTH; } _lret[_lrsp++] = 0x4F75u; goto L_4EE0; }
L_4F75: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0C04u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-122)));
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4F7C;
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_4F7C: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp >= 3) ? 3 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x6DA2u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-122)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { st = call_sub_ostk(vm, 0x43B3u, 0x4E1Eu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x03E8u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x5C1Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0D12u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)_a; cmp_b = (int32_t)_b; cmp_u = 1; cmp_v = 1; }
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u, _wa = (sp > 0) ? stk[--sp] : 0u; _a = (int32_t)(int16_t)_wa; _b = (int32_t)(int16_t)_wb; } if (_u ? ((uint32_t)_a >= (uint32_t)_b) : (_a >= _b)) goto L_4FAF; }
    stk[sp++] = 0x0000u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0A6Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0064u;
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; cmp_a = (int32_t)_a; cmp_b = (int32_t)_b; cmp_u = 1; cmp_v = 1; }
    { int32_t _a, _b; int _u = 0; if (cmp_v) { _a = cmp_a; _b = cmp_b; _u = cmp_u; cmp_v = 0; } else { uint16_t _wb = (sp > 0) ? stk[--sp] : 0u, _wa = (sp > 0) ? stk[--sp] : 0u; _a = (int32_t)(int16_t)_wa; _b = (int32_t)(int16_t)_wb; } if (_u ? ((uint32_t)_a >= (uint32_t)_b) : (_a >= _b)) goto L_4F9A; }
    if (sp > 0) stk[sp - 1] = (uint16_t)((int)stk[sp - 1] + (1));
L_4F9A: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-232)), (sp > 0) ? stk[sp - 1] : 0u);
    if (((sp > 0) ? stk[--sp] : 0u) == 0u) goto L_4FAF;
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x43B3u, 0x0AF6u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0012u;
    stk[sp++] = 0x938Cu;
    { uint16_t _ca[16] = {0}; int _an = (sp >= 2) ? 2 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x0446u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { if (_lrsp >= 32) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_CALL_DEPTH; } _lret[_lrsp++] = 0x4FAAu; goto L_4EE0; }
L_4FAA: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x0C09u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-22)));
    { uint16_t _ca[16] = {0}; int _an = (sp >= 2) ? 2 : 0; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x6D74u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_4FAF: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (-122)));
    stk[sp++] = 0x0001u;
    stk[sp++] = vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (6)));
    { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; stk[sp++] = (uint16_t)(_a - _b); }
    { st = call_sub_ostk(vm, 0x43B3u, 0x4E92u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    { uint16_t _w = (sp > 0) ? stk[--sp] : 0u; vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (-232)), _w); }
    { if (_lrsp >= 32) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_CALL_DEPTH; } _lret[_lrsp++] = 0x4FBBu; goto L_4F62; }
L_4FBB: if (++_guard > 200000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
    { if (out_ret) *out_ret = (sp >= 2) ? (((uint32_t)stk[sp - 2] << 16) | (uint32_t)stk[sp - 1]) : ((sp == 1) ? (uint32_t)stk[0] : 0u); vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK; }
}

