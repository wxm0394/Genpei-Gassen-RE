/* Main.exe 38CD P-Code 1:1 Pure-C Decompilation — mod26 (39 functions) */
#include "../pcode_decomp_internal.h"

/* 84) 544F:0D28 (0x55218, Mod 26, 3 insns) — return *(u16*)DS:5AEC (V50) */
Vm38cdStatus decomp_544f_0d28(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = vm38cd_rd16(vm, vm->ds, 0x5AECu);
    return VM38CD_OK;
}

/* 85) 544F:0D9E (0x5528E, Mod 26, 3 insns) — return *(u8*)DS:5ABE (V50) */
Vm38cdStatus decomp_544f_0d9e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = vm38cd_rd8(vm, vm->ds, 0x5ABEu);
    return VM38CD_OK;
}

/* 86) 544F:0E5E (0x5534E, Mod 26, 4 insns) — *(u32*)DS:5AF8 = 0 (V50) */
Vm38cdStatus decomp_544f_0e5e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    vm38cd_wr32(vm, vm->ds, 0x5AF8u, 0u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 104) 544F:0082 (0x54572, Mod 26, 2 insns) — return 1 (V51) */
Vm38cdStatus decomp_544f_0082(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

/* 105) 544F:00E0 (0x545D0, Mod 26, 2 insns) — return 0 (V51) */
Vm38cdStatus decomp_544f_00e0(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 106) 544F:0DCE (0x552BE, Mod 26, 3 insns) — return *(u8*)DS:5ABE (V51) */
Vm38cdStatus decomp_544f_0dce(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = vm38cd_rd8(vm, vm->ds, 0x5ABEu);
    return VM38CD_OK;
}

/* 107) 544F:0E4E (0x5533E, Mod 26, 5 insns) — *(u32*)DS:5AF8 = arg1_lo | (arg2_hi<<16) (V51) */
Vm38cdStatus decomp_544f_0e4e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t lo = (nargs > 1) ? args[1] : 0u;
    uint16_t hi = (nargs > 2) ? args[2] : 0u;
    uint32_t v  = (uint32_t)lo | ((uint32_t)hi << 16);
    vm38cd_wr32(vm, vm->ds, 0x5AF8u, v);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 108) 544F:071A (0x54C0A, Mod 26, 6 insns) — return *(u16*)DS:(arg0+2) (V51) */
Vm38cdStatus decomp_544f_071a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t obj = (nargs > 0) ? args[0] : 0u;
    if (out_ret) *out_ret = vm38cd_rd16(vm, vm->ds, (uint16_t)(obj + 2u));
    return VM38CD_OK;
}

/* 109) 544F:0DBE (0x552AE, Mod 26, 6 insns) — return *(u8*)DS:(0x5AC0 + (u8)arg1) (V51) */
Vm38cdStatus decomp_544f_0dbe(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint8_t idx = (nargs > 1) ? (uint8_t)(args[1] & 0xFFu) : 0u;
    if (out_ret) *out_ret = vm38cd_rd8(vm, vm->ds, (uint16_t)(0x5AC0u + idx));
    return VM38CD_OK;
}

/* 110) 544F:005C (0x5454C, Mod 26, 7 insns) — crect_4arg(&DS:9560, 16, 280, 376, 216) (V51) */
Vm38cdStatus decomp_544f_005c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t cargs[5] = { 0x9560u, 16u, 280u, 376u, 216u };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x3B1Au, 0x001Au, cargs, 5u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 111) 544F:04F2 (0x549E2, Mod 26, 7 insns) — clear DMA flags DS:5AF6=0, DS:5AF4=0 (V51) */
Vm38cdStatus decomp_544f_04f2(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    vm38cd_wr16(vm, vm->ds, 0x5AF6u, 0u);
    vm38cd_wr16(vm, vm->ds, 0x5AF4u, 0u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_544f_0072(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 202) 544F:007A (0x5456A, Mod 26, 1 insn) — empty void RET (V56) */
Vm38cdStatus decomp_544f_007a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 203) 544F:04EA (0x549DA, Mod 26, 1 insn) — empty void RET (V56) */
Vm38cdStatus decomp_544f_04ea(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 204) 544F:0E6A (0x5535A, Mod 26, 1 insn) — empty void RET (V56) */
Vm38cdStatus decomp_544f_0e6a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 205) 544F:0E72 (0x55362, Mod 26, 1 insn) — empty void RET (V56) */
Vm38cdStatus decomp_544f_0e72(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 206) 544F:0EA6 (0x55396, Mod 26, 1 insn) — empty void RET (V56) */
Vm38cdStatus decomp_544f_0ea6(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 207) 544F:0CFA (0x551EA, Mod 26, 2 insns) — return 0 (V56) */
Vm38cdStatus decomp_544f_0cfa(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 208) 544F:0D04 (0x551F4, Mod 26, 2 insns) — return 0 (V56) */
Vm38cdStatus decomp_544f_0d04(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 209) 544F:0D6C (0x5525C, Mod 26, 2 insns) — forwarder -> 544F:00E0 (*(u16*)DS:5AEA) (V56) */
Vm38cdStatus decomp_544f_0d6c(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = vm38cd_rd16(vm, vm->ds, 0x5AEAu);
    return VM38CD_OK;
}

/* 210) 544F:0D76 (0x55266, Mod 26, 2 insns) — return 1 (V56) */
Vm38cdStatus decomp_544f_0d76(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

/* 211) 544F:0D80 (0x55270, Mod 26, 2 insns) — return 0 (V56) */
Vm38cdStatus decomp_544f_0d80(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 212) 544F:0D8A (0x5527A, Mod 26, 2 insns) — return 1 (V56) */
Vm38cdStatus decomp_544f_0d8a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

/* 213) 544F:0D94 (0x55284, Mod 26, 2 insns) — return 1 (V56) */
Vm38cdStatus decomp_544f_0d94(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)args; (void)nargs; (void)ud;
    if (out_ret) *out_ret = 1u;
    return VM38CD_OK;
}

/* 214) 544F:0EAE (0x5539E, Mod 26, 2 insns) — forwarder -> 544F:005C (crect DS:9560) (V56) */
Vm38cdStatus decomp_544f_0eae(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x5454Cu, NULL, 0u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 215) 544F:08DC (0x54DCC, Mod 26, 7 insns) — dos_close(*(u16*)(self + 4)) via 1055:095E (V56) */
Vm38cdStatus decomp_544f_08dc(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t fd   = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 4u));
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x1055u, 0x095Eu, &fd, 1u, &r);
    if (out_ret) *out_ret = r & 0xFFFFu;
    return st;
}

/* 216) 544F:09EE (0x54EDE, Mod 26, 7 insns) — *(u16*)(self + 13) = 0 (V56) */
Vm38cdStatus decomp_544f_09ee(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 13u), 0u);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 217) 544F:0DAA (0x5529A, Mod 26, 9 insns) — return (*(u16*)DS:5ABA) ? *(u8*)DS:5ABC : 0xFF (V56) */
Vm38cdStatus decomp_544f_0daa(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    uint16_t r = (vm38cd_rd16(vm, vm->ds, 0x5ABAu) != 0u)
                 ? (uint16_t)vm38cd_rd8(vm, vm->ds, 0x5ABCu)
                 : 0x00FFu;
    if (out_ret) *out_ret = r;
    return VM38CD_OK;
}

/* 218) 544F:0996 (0x54E86, Mod 26, 11 insns) — dos_lseek(*(self+4), off32, whence) via 1055:09C7 (V56) */
Vm38cdStatus decomp_544f_0996(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self   = (nargs > 0) ? args[0] : 0u;
    uint16_t whence = (nargs > 1) ? args[1] : 0u;
    uint16_t off_lo = (nargs > 2) ? args[2] : 0u;
    uint16_t off_hi = (nargs > 3) ? args[3] : 0u;
    uint16_t fd     = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 4u));
    uint16_t ca[4]  = { fd, off_lo, off_hi, whence };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x1055u, 0x09C7u, ca, 4u, &r);
    if (out_ret) *out_ret = r;
    return st;
}

/* 219) 544F:0AEA (0x54FDA, Mod 26, 11 insns) — if (*(self+13) == 0) 544F:08DC(self) (V56) */
Vm38cdStatus decomp_544f_0aea(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    if (vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 13u)) == 0u) {
        uint32_t r = 0u;
        Vm38cdStatus st = vm38cd_call(vm, 0x54DCCu, &self, 1u, &r);
        if (st != VM38CD_OK) return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 220) 544F:0EB8 (0x553A8, Mod 26, 12 insns) — unsigned min16(arg0, arg1) (V56) */
Vm38cdStatus decomp_544f_0eb8(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)vm; (void)ud;
    uint16_t a = (nargs > 0) ? args[0] : 0u;
    uint16_t b = (nargs > 1) ? args[1] : 0u;
    if (out_ret) *out_ret = (a < b) ? a : b;
    return VM38CD_OK;
}

/* 221) 544F:0C46 (0x55136, Mod 26, 13 insns) — invoke DS:5AF8 callback if non-null else 0 (V56) */
Vm38cdStatus decomp_544f_0c46(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t a0 = (nargs > 0) ? args[0] : 0u;
    uint32_t cb = vm38cd_rd32(vm, vm->ds, 0x5AF8u);
    if (cb == 0u) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint16_t seg = (uint16_t)(cb >> 16);
    uint16_t off = (uint16_t)(cb & 0xFFFFu);
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, seg, off, &a0, 1u, &r);
    if (out_ret) *out_ret = r & 0xFFFFu;
    return st;
}

/* 222) 544F:0C2A (0x5511A, Mod 26, 14 insns) — close file & free buffer *(self+6) (V56) */
Vm38cdStatus decomp_544f_0c2a(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call(vm, 0x54DCCu, &self, 1u, &r);
    if (st != VM38CD_OK) return st;
    uint16_t buf = vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 6u));
    st = vm38cd_call_native(vm, 0x1055u, 0x0E06u, &buf, 1u, &r);
    if (out_ret) *out_ret = 0u;
    return st;
}

/* 223) 544F:0D0E (0x551FE, Mod 26, 16 insns) — query timer/status via 31CA:6026 if DS:5AEA != 0 (V56) */
Vm38cdStatus decomp_544f_0d0e(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    if (vm38cd_rd16(vm, vm->ds, 0x5AEAu) == 0u) {
        if (out_ret) *out_ret = 0u;
        return VM38CD_OK;
    }
    uint16_t ca[4] = { 0xC160u, vm->ss, 0xC162u, vm->ss };
    uint32_t r = 0u;
    Vm38cdStatus st = vm38cd_call_native(vm, 0x31CAu, 0x6026u, ca, 4u, &r);
    if (st != VM38CD_OK) return st;
    if (out_ret) *out_ret = ((r & 0xFFFFu) == 0u) ? vm38cd_rd16(vm, vm->ss, 0xC162u) : 0u;
    return VM38CD_OK;
}

/* 224) 544F:0B62 (0x55052, Mod 26, 17 insns) — if (*(self+13) != 0) return 544F:05F2(self+6, arg1) else 0 (V56) */
Vm38cdStatus decomp_544f_0b62(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    uint16_t a1   = (nargs > 1) ? args[1] : 0u;
    if (vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 13u)) != 0u) {
        uint16_t ca[2] = { (uint16_t)(self + 6u), a1 };
        uint32_t r = 0u;
        Vm38cdStatus st = vm38cd_call(vm, 0x54AE2u, ca, 2u, &r);
        if (out_ret) *out_ret = r;
        return st;
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 225) 544F:0B02 (0x54FF2, Mod 26, 19 insns) — if (*(self+13) != 0) { 544F:05B2(self+6); *(self+13)=0; } (V56) */
Vm38cdStatus decomp_544f_0b02(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint16_t self = (nargs > 0) ? args[0] : 0u;
    if (vm38cd_rd16(vm, vm->ds, (uint16_t)(self + 13u)) != 0u) {
        uint16_t sub = (uint16_t)(self + 6u);
        uint32_t r = 0u;
        Vm38cdStatus st = vm38cd_call(vm, 0x54AA2u, &sub, 1u, &r);
        if (st != VM38CD_OK) return st;
        vm38cd_wr16(vm, vm->ds, (uint16_t)(self + 13u), 0u);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 226) 544F:00EA (0x545DA, Mod 26, 22 insns) — reset DS:5ABA=0, DS:5ABC=0xFF (V56) */
Vm38cdStatus decomp_544f_00ea(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)args; (void)nargs; (void)ud;
    vm38cd_wr16(vm, vm->ds, 0x5ABAu, 0u);
    vm38cd_wr8(vm, vm->ds, 0x5ABCu, 0xFFu);
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

/* 227) 544F:0D34 (0x55224, Mod 26, 32 insns) — DMA block count calc -> DS:5AF6 (V44/V56) */
Vm38cdStatus decomp_544f_0d34(Vm38cd *vm, const uint16_t *args,
                                     uint8_t nargs, uint32_t *out_ret, void *ud) {
    (void)ud;
    uint32_t sz = ((uint32_t)((nargs > 2) ? args[2] : 0u) << 16) | ((nargs > 1) ? args[1] : 0u);
    if (vm38cd_rd16(vm, vm->ds, 0x5AF4u) != 0u && (int32_t)sz <= 131072) {
        vm38cd_wr16(vm, vm->ds, 0x5AF6u, (uint16_t)((int32_t)sz / 16));
    } else {
        vm38cd_wr16(vm, vm->ds, 0x5AF6u, 0u);
    }
    if (out_ret) *out_ret = 0u;
    return VM38CD_OK;
}

Vm38cdStatus decomp_544f_0c62(Vm38cd *vm, const uint16_t *args, uint8_t nargs, uint32_t *out_ret, void *ud) {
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
    { st = call_sub_ostk(vm, 0x31CAu, 0x5832u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0xFFFFu;
    { int _tk = 0; if (cmp_v) { cmp_v = 0; _tk = cmp_u ? ((uint32_t)cmp_a != (uint32_t)cmp_b) : (cmp_a != cmp_b); } else { uint16_t _b = (sp > 0) ? stk[--sp] : 0u, _a = (sp > 0) ? stk[--sp] : 0u; _tk = ((int16_t)_a != (int16_t)_b); } if (_tk) goto L_0C6F; }
    stk[sp++] = 0x0001u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x1055u, 0x0D53u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
L_0C6F: if (++_guard > 100000 || sp >= 1000) { vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_ERR_STEP_LIMIT; }
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 1) ? sp : 1; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x426Eu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x80E0u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x3026u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x80E0u;
    { st = call_sub_ostk(vm, 0x3B1Au, 0x2D14u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x027Fu;
    stk[sp++] = 0x01DFu;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 6) ? sp : 6; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x57E4u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0028u;
    stk[sp++] = 0x0000u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x31CAu, 0x592Du, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x027Fu;
    stk[sp++] = 0x018Fu;
    stk[sp++] = (uint16_t)((int)vm->bp + (-28));
    { uint16_t _ca[16] = {0}; int _an = (sp < 5) ? sp : 5; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x381Cu, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x80E0u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x3B1Au, 0x4336u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x0000u;
    stk[sp++] = 0x0007u;
    stk[sp++] = 0x0000u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 3) ? sp : 3; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x31CAu, 0x5C29u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x1055u, 0x0AE5u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x544Fu, 0x00D4u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x544Fu, 0x01EAu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x544Fu, 0x04F6u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x544Fu, 0x00EEu, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    { st = call_sub_ostk(vm, 0x544Fu, 0x0076u, NULL, 0u, stk, &sp, 1024, VM38CD_RET_W16); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    stk[sp++] = 0x544Fu; stk[sp++] = 0x0C46u;
    { uint16_t _ca[16] = {0}; int _an = (sp < 2) ? sp : 2; for (int _k = 0; _k < _an; _k++) _ca[_k] = stk[--sp]; st = call_sub_ostk(vm, 0x1055u, 0x0E62u, _ca, (uint8_t)_an, stk, &sp, 1024, VM38CD_RET_VOID); if (st != VM38CD_OK) { vm->sp = _saved_sp; vm->bp = _saved_bp; return st; } }
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
    if (out_ret) { *out_ret = (sp > 0) ? stk[sp - 1] : 0u; } vm->sp = _saved_sp; vm->bp = _saved_bp; return VM38CD_OK;
}

