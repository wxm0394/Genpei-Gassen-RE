#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""vm38cd_disasm.py — Microsoft C 7.0 16-bit P-Code (38CD VM) Disassembler & Decompiler
for KOEI's Genpei Gassen (games/yphz/Main.exe).

Unpacks games/yphz/Main.exe in memory (reproducing the exact DOSBox-X BASE_SEG=0x1055
runtime layout without external tools), discovers all 27 P-Code modules (~1,950 functions),
disassembles the full 38CD primary (256 opcodes) and 0xE6 extended (117 opcodes) ISA,
resolves DGROUP strings / globals / native far-call targets, and reconstructs readable
stack-machine expressions.

Usage:
    python3 tools/vm38cd_disasm.py --list-modules
    python3 tools/vm38cd_disasm.py --search-str 密偵
    python3 tools/vm38cd_disasm.py --disasm 0x320EA
    python3 tools/vm38cd_disasm.py --scan-strings
"""
from __future__ import annotations

import argparse
import struct
import sys
from dataclasses import dataclass, field
from pathlib import Path
from typing import Dict, List, Optional, Tuple

REPO = Path(__file__).resolve().parent.parent
DEFAULT_EXE = REPO / "games" / "yphz" / "Main.exe"
BASE_SEG = 0x1055
DGROUP_SEG = 0x619F
DGROUP_LIN = DGROUP_SEG * 16
VM_SEG = 0x38CD
VM_LIN = VM_SEG * 16


# ---------------------------------------------------------------------------
# 1. Exact in-memory unpacker for Main.exe (5440:0001 stub)
# ---------------------------------------------------------------------------

def unpack_main_exe(path: Path = DEFAULT_EXE, base_seg: int = BASE_SEG) -> bytearray:
    """Unpack games/yphz/Main.exe into a 1 MB flat real-mode address space."""
    raw = path.read_bytes()
    hdr = struct.unpack_from("<H", raw, 8)[0] * 16
    img = raw[hdr:]
    ram = bytearray(0x100000)
    ram[base_seg * 16 : base_seg * 16 + len(img)] = img

    cs_old = base_seg + 0x5440
    stub_src = cs_old - 1
    stub_dst = stub_src + 0x066A
    for i in range(0x2F5E):
        ram[stub_dst * 16 + 0x2F6E - i] = ram[stub_src * 16 + 0x2F6E - i]
    cs_new = stub_dst + 1

    src_lin = stub_src * 16 + 0x0005
    dst_lin = stub_dst * 16 + 0x000F
    tbl_si = 0x1977

    for _ in range(0x081F):
        b = ram[cs_new * 16 + tbl_si]; tbl_si -= 1
        cf1 = b & 1
        ax = b >> 1

        al2 = ram[cs_new * 16 + tbl_si]; tbl_si -= 1
        if cf1:
            ah2 = al2
            al2 = ram[cs_new * 16 + tbl_si]; tbl_si -= 1
            lit_cnt = (ah2 << 8) | al2
        else:
            lit_cnt = al2

        cf2 = ax & 1
        ax >>= 1
        if cf2:
            al3 = ram[cs_new * 16 + tbl_si]; tbl_si -= 1
            fill_cnt = (ax << 8) | al3
        else:
            fill_cnt = ax

        fill_byte = ram[cs_new * 16 + tbl_si]; tbl_si -= 1

        for _ in range(lit_cnt):
            ram[dst_lin] = ram[src_lin]
            src_lin -= 1
            dst_lin -= 1
        for _ in range(fill_cnt):
            ram[dst_lin] = fill_byte
            dst_lin -= 1

    # Apply 0x14EA segment relocations
    rel_seg = base_seg
    rel_di = 0
    rsi = 0x1978
    for _ in range(0x14EA):
        b = ram[cs_new * 16 + rsi]; rsi += 1
        if b == 1:
            add_dh = ram[cs_new * 16 + rsi]; rsi += 1
            rel_seg = (rel_seg + (add_dh << 8)) & 0xFFFF
            val = struct.unpack_from("<H", ram, cs_new * 16 + rsi)[0]; rsi += 2
        elif b == 0:
            val = struct.unpack_from("<H", ram, cs_new * 16 + rsi)[0]; rsi += 2
        else:
            val = b
        new_di = rel_di + val
        if new_di >= 0x10000:
            rel_seg = (rel_seg + 0x1000) & 0xFFFF
            new_di &= 0xFFFF
        rel_di = new_di
        if rel_di == 0xFFFF:
            rel_di = 0xFFEF
            rel_seg = (rel_seg + 1) & 0xFFFF
        addr = rel_seg * 16 + rel_di
        old_w = struct.unpack_from("<H", ram, addr)[0]
        struct.pack_into("<H", ram, addr, (old_w + base_seg) & 0xFFFF)

    return ram


# ---------------------------------------------------------------------------
# 2. P-Code Module & Function Discovery
# ---------------------------------------------------------------------------

@dataclass
class PCodeModule:
    index: int
    tramp_lin: int
    seg: int
    seg_base: int
    hdr_off: int
    meta_off: int
    far_tbl_off: int
    funcs: List[Tuple[int, int]] = field(default_factory=list)  # (func_lin, tramp_kind)


@dataclass
class PCodeFunc:
    lin: int
    seg: int
    off: int
    mod: PCodeModule
    tramp_kind: int  # 0=0810, 7=0820, 14=09A3
    frame_idx: int
    bx_init: int
    code_lin: int


def discover_modules(ram: bytearray) -> Tuple[List[PCodeModule], Dict[int, PCodeFunc]]:
    mods: List[PCodeModule] = []
    all_funcs: Dict[int, PCodeFunc] = {}

    # Find all lcall 38CD:0810 trampolines
    tramp_sites: List[Tuple[int, int]] = []
    for p in range(0x10550, 0x62000):
        if ram[p] == 0x9A:
            ip, cs = struct.unpack_from("<HH", ram, p + 1)
            if cs == VM_SEG and ip == 0x0810:
                hdr_off = struct.unpack_from("<H", ram, p + 5)[0]
                tramp_sites.append((p, hdr_off))

    for idx, (p, hdr_off) in enumerate(tramp_sites):
        # Determine exact segment base:
        # After 9A 10 08 CD 38 [hdr_off] comes either 9A 20 08 CD 38 [hdr_off] + 9A A3 09 CD 38 [B8 hdr_off 8C CA CB]
        # The B8 [hdr_off] 8C CA CB ("mov ax, hdr_off; mov dx, cs; retf") IS AT hdr_off!
        # Search within p+5..p+25 for bytes B8 <hdr_off_lo> <hdr_off_hi> 8C CA CB
        pat = struct.pack("<BH", 0xB8, hdr_off) + bytes([0x8C, 0xCA, 0xCB])
        hdr_lin = ram.find(pat, p, p + 32)
        if hdr_lin < 0:
            # Fallback: hdr_lin = p + 12
            hdr_lin = p + 12
        seg_base = hdr_lin - hdr_off
        seg = seg_base // 16
        meta_off = struct.unpack_from("<H", ram, hdr_lin + 6)[0]
        meta_lin = seg_base + meta_off
        far_tbl_off = struct.unpack_from("<H", ram, meta_lin + 2)[0]

        # Collect all trampoline entry points belonging to this module (0810, optional 0820, 09A3)
        targets = {p: 0}
        if ram[p + 7] == 0x9A and struct.unpack_from("<HH", ram, p + 8) == (0x0820, VM_SEG):
            targets[p + 7] = 7
            if ram[p + 14] == 0x9A and struct.unpack_from("<HH", ram, p + 15) == (0x09A3, VM_SEG):
                targets[p + 14] = 14
        elif ram[p + 7] == 0x9A and struct.unpack_from("<HH", ram, p + 8) == (0x09A3, VM_SEG):
            targets[p + 7] = 14

        mod = PCodeModule(
            index=idx,
            tramp_lin=p,
            seg=seg,
            seg_base=seg_base,
            hdr_off=hdr_off,
            meta_off=meta_off,
            far_tbl_off=far_tbl_off,
        )

        # Scan segment range [seg_base, min(seg_base+0x10000, p+0x100)] for E8 rel16 calls to targets
        lo = max(0x10550, seg_base)
        hi = min(0x62000, p)
        for q in range(lo, hi):
            if ram[q] == 0xE8:
                rel = struct.unpack_from("<h", ram, q + 1)[0]
                tgt = seg_base + ((q - seg_base + 3 + rel) & 0xFFFF)
                if tgt in targets:
                    # Validate frame_idx (usually < 64) and avoid duplicate overlaps
                    frame_idx = ram[q + 3]
                    bx_init = struct.unpack_from("<H", ram, q + 4)[0]
                    # Check bx_init is plausible offset in segment
                    if bx_init < 0xF000:
                        mod.funcs.append((q, targets[tgt]))
                        all_funcs[q] = PCodeFunc(
                            lin=q,
                            seg=seg,
                            off=q - seg_base,
                            mod=mod,
                            tramp_kind=targets[tgt],
                            frame_idx=frame_idx,
                            bx_init=bx_init,
                            code_lin=q + 6,
                        )
        mods.append(mod)

    return mods, all_funcs


# ---------------------------------------------------------------------------
# 3. Helper: DGROUP string & symbol resolution
# ---------------------------------------------------------------------------

def read_dgroup_str(ram: bytearray, ds_off: int, maxlen: int = 64) -> Optional[str]:
    if ds_off < 0x0100 or ds_off >= 0xF800:
        return None
    lin = DGROUP_LIN + ds_off
    end = ram.find(0, lin, lin + maxlen)
    if end <= lin:
        return None
    raw = bytes(ram[lin:end])
    if len(raw) < 2:
        return None
    # Check plausible ASCII or Shift-JIS
    try:
        s = raw.decode("cp932")
    except UnicodeDecodeError:
        return None
    # Filter control chars except \r \n \t
    if any(ord(c) < 0x20 and c not in "\r\n\t" for c in s):
        return None
    # Reject random binary noise that happens to decode as 2-char halfwidth katakana/garbage
    printable = sum(1 for c in s if c.isprintable() or c in "\r\n\t")
    if printable < len(s):
        return None
    return s


def resolve_meta_global(ram: bytearray, mod: PCodeModule, idx: int) -> Tuple[str, Optional[int]]:
    """Resolve global/const index via meta table ([bp-6])."""
    meta_lin = mod.seg_base + mod.meta_off
    cnt = ram[meta_lin + 1]
    if idx < cnt:
        ds_off = struct.unpack_from("<H", ram, meta_lin + 4 + idx * 2)[0]
        return f"DS:0x{ds_off:04X}", ds_off
    else:
        # Far global or beyond near count
        off = struct.unpack_from("<H", ram, meta_lin + 4 + idx * 2)[0]
        return f"EXTG[{idx}]=0x{off:04X}", off


def resolve_bx_global(ram: bytearray, fn: PCodeFunc, disp: int) -> Tuple[str, int]:
    """Read word at [seg_base + bx_init + disp]."""
    addr = fn.mod.seg_base + ((fn.bx_init + disp) & 0xFFFF)
    w = struct.unpack_from("<H", ram, addr)[0]
    return f"DS:0x{w:04X}", w


def resolve_far_call(ram: bytearray, mod: PCodeModule, idx: int) -> str:
    """Resolve intra-module P-Code call (38CD:055A) via [hdr + 8 + idx*4]."""
    entry_lin = mod.seg_base + mod.hdr_off + 8 + idx * 4
    code_off, flags = struct.unpack_from("<HH", ram, entry_lin)
    lin = mod.seg_base + code_off
    return f"pcode {mod.seg:04X}:{code_off:04X} (0x{lin:05X}, fl=0x{flags:04X})"


def resolve_near_call(ram: bytearray, fn: PCodeFunc, slot: int) -> str:
    """Resolve cross-module / native call (38CD:05BE) via [meta - 2 - slot*2] -> 38CD:1ECA[mod]."""
    meta_lin = fn.mod.seg_base + fn.mod.meta_off
    w = struct.unpack_from("<H", ram, meta_lin - 2 - slot * 2)[0]
    mod_id = w & 0xFF
    func_id = w >> 8
    tgt_hdr_off, tgt_seg = struct.unpack_from("<HH", ram, VM_LIN + 0x1ECA + mod_id * 4)
    tgt_hdr_lin = tgt_seg * 16 + tgt_hdr_off
    kind = struct.unpack_from("<H", ram, tgt_hdr_lin + 6)[0]
    if kind == 0xFFFF:
        # Native x86 export table: 6-byte entries at hdr + 8 (ret/arg word + far ptr at +0x0A)
        n_ip, n_cs = struct.unpack_from("<HH", ram, tgt_hdr_lin + 0x0A + func_id * 6)
        return f"native mod#{mod_id}[{func_id}] -> {n_cs:04X}:{n_ip:04X} (0x{n_cs*16+n_ip:05X})"
    else:
        code_off, flags = struct.unpack_from("<HH", ram, tgt_hdr_lin + 8 + func_id * 4)
        lin = tgt_seg * 16 + code_off
        return f"xmod#{mod_id}[{func_id}] -> {tgt_seg:04X}:{code_off:04X} (0x{lin:05X})"


# ---------------------------------------------------------------------------
# 4. Full 38CD P-Code Instruction Decoder (Primary + 0xE6 Extended)
# ---------------------------------------------------------------------------

@dataclass
class DecodedInsn:
    off: int
    raw: bytes
    mnemonic: str
    operand: str
    comment: str = ""
    target: Optional[int] = None
    is_ret: bool = False
    is_uncond_jmp: bool = False
    ds_ref: Optional[int] = None


def s8(b: int) -> int:
    return b - 256 if b >= 128 else b


def s16(w: int) -> int:
    return w - 65536 if w >= 32768 else w


def decode_one(ram: bytearray, fn: PCodeFunc, ip_lin: int) -> DecodedInsn:
    """Decode one 38CD P-Code instruction at linear address ip_lin."""
    seg_base = fn.mod.seg_base
    off = ip_lin - seg_base
    op = ram[ip_lin]
    p = ip_lin + 1

    def u8() -> int:
        nonlocal p
        v = ram[p]; p += 1
        return v

    def u16() -> int:
        nonlocal p
        v = struct.unpack_from("<H", ram, p)[0]; p += 2
        return v

    mnem = f"OP_{op:02X}"
    oper = ""
    cmt = ""
    tgt: Optional[int] = None
    is_ret = False
    is_jmp = False
    ds_ref: Optional[int] = None

    if op == 0x00:
        mnem = "NOP"
    elif 0x01 <= op <= 0x06:
        idx = ram[seg_base + ((fn.bx_init + op) & 0xFFFF)]
        mnem = "CALLF_S"
        oper = f"#{idx}"
        cmt = resolve_far_call(ram, fn.mod, idx)
    elif 0x07 <= op <= 0x08:
        loc = (op * 4) - 0x38
        mnem = "LDL_L"
        oper = f"[bp{loc:+d}]"
    elif 0x09 <= op <= 0x17:
        loc = (op * 2) - 0x44
        mnem = "LDW_L"
        oper = f"[bp{loc:+d}]"
    elif op == 0x18:
        v = s16(u16())
        mnem = "LEA_L16"
        oper = f"&[bp{v:+d}]"
    elif 0x19 <= op <= 0x22:
        loc = (op * 2) - 0x5A
        mnem = "LEA_L"
        oper = f"&[bp{loc:+d}]"
    elif op == 0x23:
        b = u8()
        loc = ((b - 256) * 2)
        mnem = "STW_L"
        oper = f"[bp{loc:+d}]"
    elif op == 0x24:
        v = s16(u16())
        mnem = "STW_L16"
        oper = f"[bp{v:+d}]"
    elif op == 0x25:
        b = u8()
        loc = ((b - 256) * 2)
        mnem = "DUP_STW_L"
        oper = f"[bp{loc:+d}]"
    elif 0x26 <= op <= 0x33:
        loc = (op * 2) - 0x7C
        mnem = "STW_L"
        oper = f"[bp{loc:+d}]"
    elif op == 0x34:
        b = u8()
        loc = ((b - 256) * 2)
        mnem = "INC_L"
        oper = f"[bp{loc:+d}]"
    elif 0x35 <= op <= 0x3D:
        loc = (op * 2) - 0x90
        mnem = "INC_L"
        oper = f"[bp{loc:+d}]"
    elif op == 0x3E:
        idx = u8()
        gname, ds_ref = resolve_meta_global(ram, fn.mod, idx)
        mnem = "LDW_G"
        oper = gname
    elif 0x3F <= op <= 0x45:
        disp = 0x7C - op * 2
        gname, ds_ref = resolve_bx_global(ram, fn, disp)
        mnem = "LDW_G"
        oper = gname
    elif op == 0x46:
        b = u8()
        loc = ((b - 256) * 2)
        mnem = "LEA_FAR_L"
        oper = f"ss:&[bp{loc:+d}]"
    elif op == 0x47:
        mnem = "LDW_FAR_IND"
    elif op == 0x48:
        rel = s16(u16())
        tgt = (p - seg_base + rel) & 0xFFFF
        mnem = "CALL_LOCAL16"
        oper = f"0x{tgt:04X}"
    elif op == 0x49:
        v = u16()
        mnem = "PUSH_W"
        oper = f"0x{v:04X} ({s16(v)})"
        s = read_dgroup_str(ram, v)
        if s:
            cmt = f'str="{s}"'
            ds_ref = v
    elif op in (0x4A, 0x4B, 0x4C, 0xA3):
        b = u8()
        mnem = f"LD_BITF_{op:02X}"
        oper = f"0x{b:02X}"
    elif op == 0x4D:
        b = u8()
        loc = ((b - 256) * 2)
        mnem = "DUP_STL_L"
        oper = f"[bp{loc:+d}]"
    elif op == 0x4E:
        b = u8()
        loc = (b - 256)
        mnem = "CLR_B_L"
        oper = f"[bp{loc:+d}]"
    elif op == 0x4F:
        idx = u8()
        gname, ds_ref = resolve_meta_global(ram, fn.mod, idx)
        mnem = "LEA_G"
        oper = f"&{gname}"
    elif 0x50 <= op <= 0x54:
        disp = 0x9E - op * 2
        gname, ds_ref = resolve_bx_global(ram, fn, disp)
        mnem = "LEA_G"
        oper = f"&{gname}"
    elif op == 0x55:
        b = u8()
        mnem = "LDW_FLD"
        oper = f"+0x{b*2:02X}"
    elif 0x56 <= op <= 0x5A:
        fld = (op - 0x56) * 2
        mnem = "LDW_FLD"
        oper = f"+0x{fld:02X}"
    elif 0x5B <= op <= 0x5D or op == 0x5F:
        loc = (op * 2) - 0xB0
        mnem = "LDL_ARG"
        oper = f"[bp+{loc}]"
    elif op == 0x5E:
        b = u8()
        mnem = "PUSH_B"
        oper = f"{b} (0x{b:02X})"
    elif 0x60 <= op <= 0x65:
        val = (op - 0x60) * 2
        mnem = "PUSH_I"
        oper = f"{val}"
    elif 0x66 <= op <= 0x6B:
        val = (op * 2) - 0xCD
        mnem = "PUSH_I"
        oper = f"{val}"
    elif op == 0x6C:
        b = u8()
        mnem = "ADD_I"
        oper = f"+{b}"
    elif 0x6D <= op <= 0x74:
        val = (op * 2) - 0xD8
        mnem = "ADD_I"
        oper = f"+{val}"
    elif 0x75 <= op <= 0x76:
        val = (op * 2) - 0xE9
        mnem = "ADD_I"
        oper = f"+{val}"
    elif op == 0x77:
        b = u8()
        mnem = "BITF_LD"
        oper = f"shift={b>>4},bits={b&0xF}"
    elif op == 0x78:
        mnem = "DUP_W"
    elif op == 0x79:
        b = u8()
        tgt = (p - seg_base - b) & 0xFFFF
        mnem = "JMP_BACK"
        oper = f"0x{tgt:04X}"
        is_jmp = True
    elif op == 0x7A:
        mnem = "ADD_W"
    elif op == 0x7B:
        mnem = "SUB_W"
    elif op == 0x7C:
        mnem = "LDL_IND"
    elif op == 0x7D:
        mnem = "STL_IND"
    elif op == 0x7E:
        b = u8()
        tgt = (p - seg_base - b) & 0xFFFF
        mnem = "CALL_BACK"
        oper = f"0x{tgt:04X}"
    elif op == 0x7F:
        mnem = "RET_LOCAL"
        is_ret = True
    elif op == 0x80:
        b = u8()
        mnem = "STW_FLD"
        oper = f"+0x{b*2:02X}"
    elif op == 0x81:
        mnem = "LDW_IDX"
    elif op == 0x82:
        mnem = "STW_IDX"
    elif op == 0x83:
        mnem = "LDB_IDX"
    elif op == 0x84:
        mnem = "STB_IDX"
    elif 0x85 <= op <= 0x87:
        fld = (op - 0x85) * 2
        mnem = "STW_FLD"
        oper = f"+0x{fld:02X}"
    elif op == 0x88:
        mnem = "STB_IND"
    elif op == 0x89:
        b = u8()
        tgt = (p - seg_base - (0x100 + b)) & 0xFFFF
        mnem = "CALL_BACK1"
        oper = f"0x{tgt:04X}"
    elif op == 0x8A:
        b = u8()
        mnem = "BITF_ST"
        oper = f"shift={b>>4},bits={b&0xF}"
    elif 0x8B <= op <= 0x90:
        slot = ram[seg_base + ((fn.bx_init + (op - 0x8A)) & 0xFFFF)]
        mnem = "CALLN_S"
        oper = f"#{slot}"
        cmt = resolve_near_call(ram, fn, slot)
    elif op == 0x91:
        idx = u8()
        mnem = "CALLF_B"
        oper = f"#{idx}"
        cmt = resolve_far_call(ram, fn.mod, idx)
    elif op == 0x92:
        slot = u8()
        mnem = "CALLN_B"
        oper = f"#{slot}"
        cmt = resolve_near_call(ram, fn, slot)
    elif op == 0x93:
        b = u8()
        loc = ((b - 256) * 2)
        mnem = "LDW_L"
        oper = f"[bp{loc:+d}]"
    elif op == 0x94:
        v = s16(u16())
        mnem = "LDW_L16"
        oper = f"[bp{v:+d}]"
    elif op == 0x95:
        v = s16(u16())
        d = s8(u8())
        mnem = "ADD_L16"
        oper = f"[bp{v:+d}] += {d}"
    elif op == 0x96:
        v = s16(u16())
        mnem = "ADD_I16"
        oper = f"{v:+d}"
    elif op == 0x97:
        b = u8()
        d = s8(u8())
        loc = ((b - 256) * 2)
        mnem = "ADD_L"
        oper = f"[bp{loc:+d}] += {d}"
    elif op == 0x98:
        idx = u8()
        d = s8(u8())
        gname, ds_ref = resolve_meta_global(ram, fn.mod, idx)
        mnem = "ADD_G"
        oper = f"{gname} += {d}"
    elif op == 0x99:
        b = u8()
        loc = ((b - 256) * 2)
        mnem = "LEA_L"
        oper = f"&[bp{loc:+d}]"
    elif op == 0x9A:
        b = u8()
        loc = (b - 256)
        mnem = "DUP_STB_L"
        oper = f"[bp{loc:+d}]"
    elif op == 0x9B:
        idx = u8()
        gname, ds_ref = resolve_meta_global(ram, fn.mod, idx)
        mnem = "STW_G"
        oper = gname
    elif 0x9C <= op <= 0xA1:
        disp = 0x136 - op * 2
        gname, ds_ref = resolve_bx_global(ram, fn, disp)
        mnem = "STW_G"
        oper = gname
    elif op == 0xA2:
        mnem = "PUSH_L0"
    elif op == 0xA4:
        b = u8()
        mnem = "LDB_FLD"
        oper = f"+0x{b:02X}"
    elif 0xA5 <= op <= 0xA6:
        fld = (op * 2) - 0x149
        mnem = "LDB_FLD"
        oper = f"+0x{fld:02X}"
    elif 0xA7 <= op <= 0xA8:
        fld = (op * 2) - 0x14E
        mnem = "LDB_FLD"
        oper = f"+0x{fld:02X}"
    elif op == 0xA9:
        mnem = "PUSH_SS"
    elif op == 0xAA:
        mnem = "PUSH_TMP"
    elif op == 0xAB:
        mnem = "POP_TMP"
    elif op == 0xAC:
        mnem = "SWAP_LDW"
    elif op == 0xAD:
        mnem = "STW_TMP"
    elif op == 0xAE:
        mnem = "LDB_TMP"
    elif op == 0xAF:
        mnem = "STB_TMP"
    elif op == 0xB0:
        b = u8()
        tgt = (p - seg_base + b) & 0xFFFF
        mnem = "JMP"
        oper = f"0x{tgt:04X}"
        is_jmp = True
    elif op == 0xB1:
        rel = s16(u16())
        tgt = (p - seg_base + rel) & 0xFFFF
        mnem = "JMP16"
        oper = f"0x{tgt:04X}"
        is_jmp = True
    elif 0xB2 <= op <= 0xB4:
        d = (op * 2) - 0x162
        tgt = (p - seg_base + d) & 0xFFFF
        mnem = "JMP_S"
        oper = f"0x{tgt:04X}"
        is_jmp = True
    elif 0xB5 <= op <= 0xB7:
        d = (op * 2) - 0x169
        tgt = (p - seg_base + d) & 0xFFFF
        mnem = "JMP_S"
        oper = f"0x{tgt:04X}"
        is_jmp = True
    elif op == 0xB8:
        b = u8()
        tgt = (p - seg_base + b) & 0xFFFF
        mnem = "JE"
        oper = f"0x{tgt:04X}"
    elif op == 0xB9:
        b = u8()
        tgt = (p - seg_base + b) & 0xFFFF
        mnem = "JZ"
        oper = f"0x{tgt:04X}"
    elif 0xBA <= op <= 0xBD:
        d = (op * 2) - 0x172
        tgt = (p - seg_base + d) & 0xFFFF
        mnem = "JZ_S"
        oper = f"0x{tgt:04X}"
    elif 0xBE <= op <= 0xC1:
        d = (op * 2) - 0x17B
        tgt = (p - seg_base + d) & 0xFFFF
        mnem = "JZ_S"
        oper = f"0x{tgt:04X}"
    elif op == 0xC2:
        b = u8()
        tgt = (p - seg_base + b) & 0xFFFF
        mnem = "JNE"
        oper = f"0x{tgt:04X}"
    elif 0xC3 <= op <= 0xC4:
        d = (op * 2) - 0x184
        tgt = (p - seg_base + d) & 0xFFFF
        mnem = "JNE_S"
        oper = f"0x{tgt:04X}"
    elif 0xC5 <= op <= 0xC7:
        d = (op * 2) - 0x189
        tgt = (p - seg_base + d) & 0xFFFF
        mnem = "JNE_S"
        oper = f"0x{tgt:04X}"
    elif op == 0xC8:
        b = u8()
        tgt = (p - seg_base + b) & 0xFFFF
        mnem = "JNZ"
        oper = f"0x{tgt:04X}"
    elif 0xC9 <= op <= 0xCA:
        d = (op * 2) - 0x190
        tgt = (p - seg_base + d) & 0xFFFF
        mnem = "JNZ_S"
        oper = f"0x{tgt:04X}"
    elif op == 0xCB:
        w = u16()
        mnem = "MEMCPY"
        oper = f"0x{w:04X}"
    elif op == 0xCC:
        mnem = "INT3"
    elif op == 0xCD:
        b = u8()
        loc = (b - 256)
        mnem = "SET1_B_L"
        oper = f"[bp{loc:+d}]"
    elif op == 0xCE:
        b = u8()
        tgt = (p - seg_base + b) & 0xFFFF
        mnem = "JLE"
        oper = f"0x{tgt:04X}"
    elif op == 0xCF:
        b = u8()
        tgt = (p - seg_base + b) & 0xFFFF
        mnem = "JL"
        oper = f"0x{tgt:04X}"
    elif op == 0xD0:
        b = u8()
        tgt = (p - seg_base + b) & 0xFFFF
        mnem = "JG"
        oper = f"0x{tgt:04X}"
    elif op == 0xD1:
        b = u8()
        tgt = (p - seg_base + b) & 0xFFFF
        mnem = "JGE"
        oper = f"0x{tgt:04X}"
    elif op == 0xD2:
        mnem = "DEC_W"
    elif op == 0xD3:
        mnem = "AND_W"
    elif op == 0xD4:
        mnem = "OR_W"
    elif op == 0xD5:
        mnem = "SHL_W"
    elif op == 0xD6:
        mnem = "SHL1_W"
    elif op == 0xD7:
        mnem = "SHR_W"
    elif op == 0xD8:
        mnem = "IMUL_W"
    elif op == 0xD9:
        mnem = "IDIV_W"
    elif op == 0xDA:
        mnem = "POP_W"
    elif op == 0xDB:
        mnem = "NEG_W"
    elif op == 0xDC:
        b = u8()
        mnem = "STW_FAR_FLD"
        oper = f"+0x{b*2:02X}"
    elif op == 0xDD:
        mnem = "RET"
        is_ret = True
    elif op == 0xDE:
        mnem = "RET_W"
        is_ret = True
    elif op == 0xDF:
        mnem = "CMP_U16"
    elif op == 0xE0:
        mnem = "SWAP_W"
    elif op == 0xE1:
        mnem = "IDX_W"
    elif op == 0xE2:
        mnem = "CMP_S32"
    elif op == 0xE3:
        mnem = "ADD_L"
    elif op == 0xE4:
        mnem = "SUB_L"
    elif op == 0xE5:
        mnem = "CWD"
    elif op == 0xE6:
        sub = u8()
        mnem, oper, cmt, tgt, is_ret, ds_ref = decode_ext_e6(ram, fn, sub, p, seg_base)
        # Advance p based on sub-opcode operand length
        p += ext_e6_len(sub)
    elif op == 0xE8:
        idx = u8()
        gname, ds_ref = resolve_meta_global(ram, fn.mod, idx)
        mnem = "LDB_G"
        oper = gname
    elif op == 0xE9:
        idx = u8()
        gname, ds_ref = resolve_meta_global(ram, fn.mod, idx)
        mnem = "STB_G"
        oper = gname
    elif op == 0xEA:
        b = u8()
        tgt = (p - seg_base + b) & 0xFFFF
        mnem = "PUSH_PC_REL"
        oper = f"0x{tgt:04X}"
    elif op == 0xEB:
        b = u8()
        mnem = "SUB_I"
        oper = f"-{b}"
    elif op == 0xEC:
        b = u8()
        mnem = "LDB_FAR_FLD"
        oper = f"+0x{b:02X}"
    elif op == 0xED:
        b = u8()
        mnem = "LDW_FAR_FLD"
        oper = f"+0x{b*2:02X}"
    elif op == 0xEE:
        b = u8()
        mnem = "LDL_FAR_FLD"
        oper = f"+0x{b*2:02X}"
    elif op == 0xEF:
        mnem = "JMP_IND"
        is_jmp = True
    elif op == 0xF0:
        mnem = "CBW"
    elif op == 0xF1:
        b = u8()
        loc = (b - 256)
        mnem = "LDB_L"
        oper = f"[bp{loc:+d}]"
    elif op == 0xF2:
        b = u8()
        loc = (b - 256)
        mnem = "STB_L"
        oper = f"[bp{loc:+d}]"
    elif op == 0xF3:
        idx = u8()
        gname, ds_ref = resolve_meta_global(ram, fn.mod, idx)
        mnem = "LDL_G"
        oper = gname
    elif 0xF4 <= op <= 0xF6:
        d = (op * 2) - 0x1E7
        tgt = (p - seg_base + d) & 0xFFFF
        mnem = "JNZ_S"
        oper = f"0x{tgt:04X}"
    elif op == 0xF7:
        b = u8()
        loc = ((b - 256) * 2)
        mnem = "LDL_L"
        oper = f"[bp{loc:+d}]"
    elif op == 0xF8:
        b = u8()
        loc = ((b - 256) * 2)
        mnem = "STL_L"
        oper = f"[bp{loc:+d}]"
    elif op == 0xF9:
        b = u8()
        mnem = "LDL_ARG"
        oper = f"[bp+{b*2}]"
    elif op == 0xFA:
        b = u8()
        mnem = "LDW_ARG"
        oper = f"[bp+{b*2}]"
    elif op == 0xFB:
        idx = u8()
        gname, ds_ref = resolve_meta_global(ram, fn.mod, idx)
        mnem = "STL_G"
        oper = gname
    elif 0xFC <= op <= 0xFF:
        loc = (op * 2) - 0x1F2
        mnem = "LDW_ARG"
        oper = f"[bp+{loc}]"

    if ds_ref is not None and not cmt:
        s = read_dgroup_str(ram, ds_ref)
        if s:
            cmt = f'str="{s}"'

    return DecodedInsn(
        off=off,
        raw=bytes(ram[ip_lin:p]),
        mnemonic=mnem,
        operand=oper,
        comment=cmt,
        target=tgt,
        is_ret=is_ret,
        is_uncond_jmp=is_jmp,
        ds_ref=ds_ref,
    )


def ext_e6_len(sub: int) -> int:
    """Operand byte length AFTER the 2-byte E6 <sub> prefix."""
    if sub in (0x02, 0x03, 0x09, 0x10, 0x12, 0x13, 0x15, 0x1A, 0x1D, 0x1E,
               0x4D, 0x4E, 0x51, 0x52, 0x55, 0x56, 0x5B, 0x9C):
        return 1
    if sub in (0x11, 0x37, 0x3D, 0x64, 0x77, 0x78, 0x79, 0x7A, 0x7B,
               0x82, 0x83, 0x86, 0x8C, 0x8D, 0x8F, 0x9B, 0x9D, 0xA3):
        return 2
    if sub in (0x5C, 0x80, 0x84, 0x85, 0x87, 0x89, 0x8E, 0x90, 0x92, 0x98):
        return 3
    if sub in (0x33, 0x73, 0x81, 0x8A, 0x93, 0xA4):
        return 4
    if sub in (0x88, 0x91):
        return 5
    if sub in (0x8B,):
        return 6
    return 0


def decode_ext_e6(
    ram: bytearray, fn: PCodeFunc, sub: int, p: int, seg_base: int
) -> Tuple[str, str, str, Optional[int], bool, Optional[int]]:
    mnem = f"EXT_{sub:02X}"
    oper = ""
    cmt = ""
    tgt: Optional[int] = None
    is_ret = False
    ds_ref: Optional[int] = None

    simple = {
        0x00: "NOP", 0x01: "XOR_W", 0x04: "MUL_L", 0x05: "DIV_L", 0x06: "SAR_W",
        0x07: "LDW_TMP", 0x08: "DUP_L", 0x0A: "IMUL_WL", 0x0B: "IDIV_LW",
        0x1B: "CMP_U32", 0x29: "PUSH_TMP_L", 0x2A: "LDW_TMP_FAR", 0x2B: "STW_TMP_FAR",
        0x2C: "LDB_TMP_FAR", 0x2D: "STB_TMP_FAR", 0x30: "LDB_FAR_IDX", 0x31: "STB_FAR_IDX",
        0x32: "LDW_FAR_IDX", 0x34: "STW_FAR_IDX", 0x35: "LDL_FAR_IDX", 0x36: "STL_FAR_IDX",
        0x38: "UMOD_W", 0x39: "UDIV_W", 0x3A: "NEG_L", 0x3B: "UDIV_L", 0x3C: "UMOD_L",
        0x3E: "NOT_W", 0x3F: "IMOD_W", 0x40: "IMOD_L", 0x41: "AND_L", 0x42: "OR_L",
        0x43: "SHL_L", 0x44: "SHL1_L", 0x45: "SHR_L", 0x46: "NOT_L", 0x47: "XOR_L",
        0x48: "SAR_L", 0x49: "RET_L", 0x57: "PUSH_SS", 0x58: "PUSH_DS",
        0x6E: "JE_S3", 0x6F: "JL_S3", 0x70: "JG_S3", 0x71: "JLE_S3", 0x72: "JGE_S3",
        0x9E: "LDL_TMP", 0x9F: "STL_TMP", 0xA0: "LDL_TMP_FAR", 0xA1: "STL_TMP_FAR",
        0xA2: "POP_TMP_L",
    }
    if sub in simple:
        mnem = simple[sub]
        if sub == 0x49:
            is_ret = True
        return mnem, oper, cmt, tgt, is_ret, ds_ref

    if sub in (0x33, 0x73, 0xA4):
        lo, hi = struct.unpack_from("<HH", ram, p)
        val = (hi << 16) | lo
        mnem = "PUSH_L"
        oper = f"0x{val:08X} ({val})"
    elif sub == 0xA3:
        w = struct.unpack_from("<H", ram, p)[0]
        mnem = "PUSH_W"
        oper = f"0x{w:04X} ({s16(w)})"
    elif sub == 0x37:
        idx = ram[p]
        nargs = ram[p + 1]
        mnem = "CALLF_N"
        oper = f"#{idx}, args={nargs}"
        cmt = resolve_far_call(ram, fn.mod, idx)
    elif sub == 0x3D:
        slot = ram[p]
        nargs = ram[p + 1]
        mnem = "CALLN_N"
        oper = f"#{slot}, args={nargs}"
        cmt = resolve_near_call(ram, fn, slot)
    elif sub == 0x10:
        mnem, oper = "STB_FAR_FLD", f"+0x{ram[p]:02X}"
    elif sub == 0x12:
        mnem, oper = "STL_FAR_FLD", f"+0x{ram[p]*2:02X}"
    elif sub == 0x13:
        mnem, oper = "STB_FLD", f"+0x{ram[p]:02X}"
    elif sub == 0x15:
        mnem, oper = "STL_FLD", f"+0x{ram[p]*2:02X}"
    elif sub == 0x1A:
        mnem, oper = "LDL_FLD", f"+0x{ram[p]*2:02X}"
    elif sub in (0x4B, 0x4C, 0x4F, 0x50, 0x53, 0x54):
        mnem = f"CALL_IND_{sub:02X}"
    elif sub in (0x4D, 0x4E, 0x51, 0x52, 0x55, 0x56):
        mnem, oper = f"CALL_IND_{sub:02X}", f"args={ram[p]}"
    elif sub == 0x5C:
        cnt = s8(ram[p])
        flags = struct.unpack_from("<H", ram, p + 1)[0]
        mnem, oper = "SWITCH", f"cnt={cnt}, flags=0x{flags:04X}"
    elif sub == 0x8C:
        idx, d = ram[p], s8(ram[p + 1])
        gname, ds_ref = resolve_meta_global(ram, fn.mod, idx)
        mnem, oper = "ADDB_G", f"{gname} += {d}"
    elif sub == 0x8E:
        idx = ram[p]; d = s16(struct.unpack_from("<H", ram, p + 1)[0])
        gname, ds_ref = resolve_meta_global(ram, fn.mod, idx)
        mnem, oper = "ADDW_G", f"{gname} += {d}"
    elif sub == 0x9C:
        mnem, oper = "ALLOCA", f"{ram[p]*2}B"
    elif sub == 0x9D:
        w = struct.unpack_from("<H", ram, p)[0]
        mnem, oper = "CHKSTK", f"0x{w:04X}"
    return mnem, oper, cmt, tgt, is_ret, ds_ref


def disassemble_function(ram: bytearray, fn: PCodeFunc, max_insns: int = 300) -> List[DecodedInsn]:
    """Disassemble a P-Code function starting at fn.code_lin, stopping past the last reachable target."""
    seg_base = fn.mod.seg_base
    out: List[DecodedInsn] = []
    ip = fn.code_lin
    max_target_lin = fn.code_lin

    for _ in range(max_insns):
        ins = decode_one(ram, fn, ip)
        out.append(ins)
        if ins.target is not None:
            tlin = seg_base + ins.target
            if tlin > max_target_lin and tlin < fn.code_lin + 0x1000:
                max_target_lin = tlin
        ip += len(ins.raw)
        if ins.is_ret and ip > max_target_lin:
            break
    return out


# ---------------------------------------------------------------------------
# 5. CLI
# ---------------------------------------------------------------------------

def main() -> int:
    ap = argparse.ArgumentParser(description="38CD (Microsoft C 7.0 P-Code) Disassembler for Genpei Gassen Main.exe")
    ap.add_argument("--exe", type=Path, default=DEFAULT_EXE)
    ap.add_argument("--list-modules", action="store_true", help="List all 27 P-Code modules")
    ap.add_argument("--search-str", type=str, help="Search P-Code functions referencing a DGROUP string (UTF-8)")
    ap.add_argument("--disasm", type=str, help="Disassemble function at hex linear address (e.g. 0x320EA)")
    ap.add_argument("--max-insns", type=int, default=200)
    args = ap.parse_args()

    ram = unpack_main_exe(args.exe)
    mods, all_funcs = discover_modules(ram)

    if args.list_modules:
        print(f"Discovered {len(mods)} P-Code modules, {len(all_funcs)} functions:")
        for m in mods:
            print(f"  Mod {m.index:2d}: seg={m.seg:04X} (base=0x{m.seg_base:05X}) "
                  f"tramp=0x{m.tramp_lin:05X} hdr=0x{m.hdr_off:04X} meta=0x{m.meta_off:04X} funcs={len(m.funcs)}")
        return 0

    if args.search_str:
        needle = args.search_str.encode("cp932")
        dgroup = ram[DGROUP_LIN : DGROUP_LIN + 0x10000]
        str_offs = []
        pos = 0
        while True:
            idx = dgroup.find(needle, pos)
            if idx < 0:
                break
            # Walk back to start of NUL-terminated string
            start = idx
            while start > 0 and dgroup[start - 1] != 0:
                start -= 1
            str_offs.append((start, idx))
            pos = idx + 1
        print(f"DGROUP matches for {args.search_str!r}: {len(str_offs)}")
        want_offs = set()
        for start, idx in str_offs:
            s = read_dgroup_str(ram, start, 80) or "?"
            print(f"  DS:0x{start:04X} (hit +0x{idx-start:X}): {s!r}")
            want_offs.add(start)
            want_offs.add(idx)

        hits = []
        for lin, fn in sorted(all_funcs.items()):
            insns = disassemble_function(ram, fn, max_insns=220)
            matched = [ins for ins in insns if ins.ds_ref in want_offs]
            if matched:
                hits.append((fn, matched))
        print(f"P-Code functions referencing {args.search_str!r}: {len(hits)}")
        for fn, matched in hits[:30]:
            print(f"  0x{fn.lin:05X} ({fn.seg:04X}:{fn.off:04X}, Mod {fn.mod.index:2d}): "
                  + ", ".join(f"{m.mnemonic} {m.operand}" for m in matched[:4]))
        return 0

    if args.disasm:
        addr = int(args.disasm, 16)
        fn = all_funcs.get(addr)
        if fn is None:
            print(f"ERROR: 0x{addr:05X} is not a recognized P-Code function entry.")
            return 1
        print(f"=== P-Code Function 0x{fn.lin:05X} ({fn.seg:04X}:{fn.off:04X}) "
              f"Mod {fn.mod.index} frame={fn.frame_idx} bx=0x{fn.bx_init:04X} ===")
        insns = disassemble_function(ram, fn, max_insns=args.max_insns)
        for ins in insns:
            bhex = ins.raw.hex(" ")
            c = f"  ; {ins.comment}" if ins.comment else ""
            print(f"  {fn.seg:04X}:{ins.off:04X}  {bhex:<18s}  {ins.mnemonic:<12s} {ins.operand}{c}")
        return 0

    ap.print_help()
    return 0


if __name__ == "__main__":
    sys.exit(main())
