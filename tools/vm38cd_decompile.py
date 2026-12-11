#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""vm38cd_decompile.py — Full Stack-to-C Pseudocode Decompiler for Genpei Gassen (Main.exe).

Builds on tools/vm38cd_disasm.py (Microsoft C 7.0 16-bit P-Code / 38CD VM) to:
  1. Perform Pass-1 signature, return-type, call-graph, and string-xref analysis
     across all 27 P-Code modules (2,118 functions).
  2. Perform Pass-2 symbolic stack-machine simulation with CFG label stack propagation
     to emit readable C pseudocode for every function.
  3. Support single-function inspection (--decompile 0x26FEE) and full-program
     export (--decompile-all docs/decompiled) with per-module .c files + INDEX.md.

Usage:
    python3 tools/vm38cd_decompile.py --decompile 0x26FEE
    python3 tools/vm38cd_decompile.py --decompile-all docs/decompiled
"""
from __future__ import annotations

import argparse
import re
import struct
import sys
from collections import defaultdict
from dataclasses import dataclass, field
from pathlib import Path
from typing import Dict, List, Optional, Set, Tuple

sys.path.insert(0, str(Path(__file__).resolve().parent))
import vm38cd_disasm as dis  # noqa: E402

REPO = Path(__file__).resolve().parent.parent

# ---------------------------------------------------------------------------
# Known Symbols (Verified across V16-V33)
# ---------------------------------------------------------------------------

KNOWN_FUNCS: Dict[int, str] = {
    0x40E4C: "check_event_flag",
    0x40DA2: "roll_percent_chance",
    0x40BD8: "clamp_or_bonus_u16",
    0x40B1E: "sum_two_u16",
    0x1CED8: "evt_kisegawa_check",
    0x1D04C: "evt_return_kyoto_check",
    0x1D150: "evt_kiyomori_death_check",
    0x1D366: "evt_yoshinaka_kyoto_check",
    0x1D4EE: "evt_fujikawa_check",
    0x1D58C: "evt_fire_oxen_check",
    0x1D61C: "evt_ichinotani_check",
    0x1D752: "evt_yashima_fan_check",
    0x1D832: "evt_asari_arrow_check",
    0x26FEE: "kassen_agitate_prob",
    0x27766: "kassen_field_recruit",
    0x27A0A: "kassen_supply_desertion",
    0x330FA: "cmd_yabusame_train",
    0x33BF2: "cmd_shrine_pilgrimage",
    0x35230: "cmd_waka_banquet",
}

KNOWN_GLOBALS: Dict[int, str] = {
    0x9202: "g_ai_ctx",
    0x9212: "g_ai_castle_id",
    0x9348: "g_mainevt_fp",
}


def c_escape(s: str) -> str:
    out = []
    for ch in s:
        if ch == "\\":
            out.append("\\\\")
        elif ch == '"':
            out.append('\\"')
        elif ch == "\n":
            out.append("\\n")
        elif ch == "\r":
            out.append("\\r")
        elif ch == "\t":
            out.append("\\t")
        else:
            out.append(ch)
    return "".join(out)


def fmt_global(ds_off: Optional[int], fallback: str) -> str:
    if ds_off is not None:
        if ds_off in KNOWN_GLOBALS:
            return KNOWN_GLOBALS[ds_off]
        return f"g_ds_{ds_off:04X}"
    return re.sub(r"[^A-Za-z0-9_]", "_", fallback)


def bp_var_name(oper: str) -> Tuple[str, bool, int]:
    """Parse '[bp-24]' / '[bp+6]' / '&[bp-12]' -> (c_name, is_arg, bp_off)."""
    m = re.search(r"\[bp([+-]\d+)\]", oper)
    if not m:
        return ("var_unk", False, 0)
    off = int(m.group(1))
    if off >= 6:
        if (off - 6) % 2 == 0:
            idx = (off - 6) // 2
            return (f"arg{idx}", True, off)
        return (f"arg_bp{off}", True, off)
    elif off >= 0:
        return (f"bp_pos_{off}", True, off)
    else:
        return (f"local_{-off}", False, off)


def parse_int_oper(oper: str) -> str:
    """Extract primary integer literal from operand string like '0x0064 (100)' or '30 (0x1E)'."""
    m = re.match(r"^(-?\d+)", oper.strip())
    if m:
        return m.group(1)
    m = re.match(r"^0x([0-9A-Fa-f]+)\s*\((-?\d+)\)", oper.strip())
    if m:
        val = int(m.group(2))
        if -1000 <= val <= 4096:
            return str(val)
        return f"0x{m.group(1)}"
    m = re.match(r"^0x([0-9A-Fa-f]+)", oper.strip())
    if m:
        return f"0x{m.group(1)}"
    return oper.strip()


def parse_fld_off(oper: str) -> str:
    m = re.search(r"\+0x([0-9A-Fa-f]+)", oper)
    if m:
        return f"0x{m.group(1)}"
    return "0x00"


def decode_native_flags(flags: int) -> Tuple[Optional[int], Optional[str]]:
    """Decode MSC7 38CD export flags word for native 8086 callees.
    hi byte = argument byte count (e.g. 0x04 -> 2 words), lo byte = 0x0E/0x0C (void) or 0x1A (int16_t)."""
    lo = flags & 0xFF
    hi = flags >> 8
    nargs: Optional[int] = None
    ret_t: Optional[str] = None
    if lo in (0x0C, 0x0E):
        ret_t = "void"
        if hi <= 32 and (hi & 1) == 0:
            nargs = hi // 2
    elif lo in (0x1A, 0x18, 0x16):
        ret_t = "int16_t"
        if hi <= 32 and (hi & 1) == 0:
            nargs = hi // 2
    elif lo in (0x1E, 0x26):
        ret_t = "int32_t"
        if hi <= 32 and (hi & 1) == 0:
            nargs = hi // 2
    return (nargs, ret_t)


def resolve_call_target_info(
    ram: bytearray, fn: dis.PCodeFunc, ins: dis.DecodedInsn, all_funcs: Dict[int, dis.PCodeFunc]
) -> Tuple[str, Optional[int], Optional[int], Optional[str]]:
    """Return (callee_c_name, target_lin_or_None, explicit_or_flag_nargs, flag_ret_type)."""
    mnem = ins.mnemonic
    explicit_nargs: Optional[int] = None
    m_args = re.search(r"args=(\d+)", ins.operand)
    if m_args:
        explicit_nargs = int(m_args.group(1))

    if mnem in ("CALLF_S", "CALLF_B", "CALLF_N"):
        m = re.search(r"#(\d+)", ins.operand)
        if m:
            idx = int(m.group(1))
            entry_lin = fn.mod.seg_base + fn.mod.hdr_off + 8 + idx * 4
            code_off, flags = struct.unpack_from("<HH", ram, entry_lin)
            tlin = fn.mod.seg_base + code_off
            fnargs, fret = decode_native_flags(flags)
            return (func_c_name(tlin, all_funcs, fn.mod.seg, code_off), tlin,
                    explicit_nargs if explicit_nargs is not None else fnargs, fret)
    elif mnem in ("CALLN_S", "CALLN_B", "CALLN_N"):
        m = re.search(r"#(\d+)", ins.operand)
        if m:
            slot = int(m.group(1))
            meta_lin = fn.mod.seg_base + fn.mod.meta_off
            w = struct.unpack_from("<H", ram, meta_lin - 2 - slot * 2)[0]
            mod_id = w & 0xFF
            func_id = w >> 8
            tgt_hdr_off, tgt_seg = struct.unpack_from("<HH", ram, dis.VM_LIN + 0x1ECA + mod_id * 4)
            tgt_hdr_lin = tgt_seg * 16 + tgt_hdr_off
            kind = struct.unpack_from("<H", ram, tgt_hdr_lin + 6)[0]
            if kind == 0xFFFF:
                flags, n_ip, n_cs = struct.unpack_from("<HHH", ram, tgt_hdr_lin + 8 + func_id * 6)
                tlin = n_cs * 16 + n_ip
                name = KNOWN_FUNCS.get(tlin, f"native_{n_cs:04X}_{n_ip:04X}")
                fnargs, fret = decode_native_flags(flags)
                return (name, None, explicit_nargs if explicit_nargs is not None else fnargs, fret)
            else:
                code_off, flags = struct.unpack_from("<HH", ram, tgt_hdr_lin + 8 + func_id * 4)
                tlin = tgt_seg * 16 + code_off
                fnargs, fret = decode_native_flags(flags)
                return (func_c_name(tlin, all_funcs, tgt_seg, code_off), tlin,
                        explicit_nargs if explicit_nargs is not None else fnargs, fret)
    elif mnem in ("CALL_LOCAL16", "CALL_BACK", "CALL_BACK1"):
        if ins.target is not None:
            tlin = fn.mod.seg_base + ins.target
            return (func_c_name(tlin, all_funcs, fn.mod.seg, ins.target), tlin, explicit_nargs, None)

    return (f"indirect_{mnem.lower()}", None, explicit_nargs, None)


def func_c_name(
    lin: int, all_funcs: Dict[int, dis.PCodeFunc], seg: Optional[int] = None, off: Optional[int] = None
) -> str:
    if lin in KNOWN_FUNCS:
        return KNOWN_FUNCS[lin]
    fn = all_funcs.get(lin)
    if fn is not None:
        return f"fn_{fn.seg:04X}_{fn.off:04X}"
    if seg is not None and off is not None:
        return f"fn_{seg:04X}_{off:04X}"
    return f"fn_{lin:05X}"


# ---------------------------------------------------------------------------
# Bounded Disassembly (stops cleanly before next function entry)
# ---------------------------------------------------------------------------

def build_func_bounds(mods: List[dis.PCodeModule]) -> Dict[int, int]:
    """Map each func_lin -> exclusive upper linear bound (next func or module tramp)."""
    bounds: Dict[int, int] = {}
    for m in mods:
        entries = sorted(f_lin for f_lin, _ in m.funcs)
        for i, flin in enumerate(entries):
            nxt = entries[i + 1] if i + 1 < len(entries) else m.tramp_lin
            bounds[flin] = nxt
    return bounds


def disassemble_bounded(
    ram: bytearray, fn: dis.PCodeFunc, bound_lin: int, max_insns: int = 800
) -> List[dis.DecodedInsn]:
    seg_base = fn.mod.seg_base
    out: List[dis.DecodedInsn] = []
    ip = fn.code_lin
    max_target_lin = fn.code_lin
    limit = min(bound_lin, fn.code_lin + 0x2000)

    for _ in range(max_insns):
        if ip >= limit:
            break
        ins = dis.decode_one(ram, fn, ip)
        out.append(ins)
        if ins.target is not None:
            tlin = seg_base + ins.target
            if fn.code_lin <= tlin < limit and tlin > max_target_lin:
                max_target_lin = tlin
        ip += len(ins.raw)
        if ins.is_ret and ip > max_target_lin:
            break
    return out


# ---------------------------------------------------------------------------
# Pass 1: Whole-Program Signature & Xref Analysis
# ---------------------------------------------------------------------------

@dataclass
class FuncSig:
    lin: int
    name: str
    nargs: int = 0
    ret_type: str = "int16_t"  # "void", "int16_t", "int32_t"
    callees: Set[str] = field(default_factory=set)
    strings: List[str] = field(default_factory=list)
    insns: List[dis.DecodedInsn] = field(default_factory=list)


def analyze_all_functions(
    ram: bytearray, mods: List[dis.PCodeModule], all_funcs: Dict[int, dis.PCodeFunc]
) -> Tuple[Dict[int, FuncSig], Dict[int, Set[str]]]:
    bounds = build_func_bounds(mods)
    sigs: Dict[int, FuncSig] = {}
    callers: Dict[int, Set[str]] = defaultdict(set)

    for lin, fn in sorted(all_funcs.items()):
        insns = disassemble_bounded(ram, fn, bounds[lin])
        max_arg = -1
        has_ret_l = False
        has_ret_w = False
        has_push_before_ret = False
        strs: List[str] = []
        seen_strs: Set[str] = set()
        callees: Set[str] = set()

        for i, ins in enumerate(insns):
            m = ins.mnemonic
            if "ARG" in m or "[bp+" in ins.operand:
                _, is_arg, bp_off = bp_var_name(ins.operand)
                if is_arg and bp_off >= 6:
                    idx = (bp_off - 6) // 2
                    if "LDL" in m:
                        idx += 1
                    if idx > max_arg:
                        max_arg = idx
            if m == "RET_L":
                has_ret_l = True
            elif m == "RET_W":
                has_ret_w = True
            elif m == "RET" and i > 0:
                prev = insns[i - 1].mnemonic
                if prev.startswith(("PUSH_", "LD", "ADD_", "SUB_", "AND_", "OR_", "XOR_", "CALL")):
                    has_push_before_ret = True
            if ins.comment.startswith('str="'):
                s = ins.comment[5:-1]
                if s not in seen_strs:
                    seen_strs.add(s)
                    strs.append(s)
            if m.startswith("CALL"):
                cname, tlin, _, _ = resolve_call_target_info(ram, fn, ins, all_funcs)
                callees.add(cname)
                if tlin is not None:
                    callers[tlin].add(func_c_name(lin, all_funcs))

        ret_type = "int32_t" if has_ret_l else ("int16_t" if (has_ret_w or has_push_before_ret) else "void")
        sigs[lin] = FuncSig(
            lin=lin,
            name=func_c_name(lin, all_funcs),
            nargs=max(0, max_arg + 1) if max_arg >= 0 else 0,
            ret_type=ret_type,
            callees=callees,
            strings=strs,
            insns=insns,
        )
    return sigs, callers


# ---------------------------------------------------------------------------
# Pass 2: Symbolic Stack-Machine to C Pseudocode Decompiler
# ---------------------------------------------------------------------------

def decompile_function(
    ram: bytearray,
    fn: dis.PCodeFunc,
    sig: FuncSig,
    sigs: Dict[int, FuncSig],
    all_funcs: Dict[int, dis.PCodeFunc],
    callers: Dict[int, Set[str]],
) -> str:
    insns = sig.insns
    if not insns:
        return f"/* empty function 0x{fn.lin:05X} */\n"

    # Collect all branch target offsets within this function
    off_to_insn = {ins.off: ins for ins in insns}
    valid_offs = set(off_to_insn.keys())
    jump_targets: Set[int] = set()
    for ins in insns:
        if ins.target is not None and ins.target in valid_offs:
            if not ins.mnemonic.startswith("CALL"):
                jump_targets.add(ins.target)

    # Track locals referenced
    locals_used: Set[str] = set()
    for ins in insns:
        if "[bp-" in ins.operand:
            v, is_arg, _ = bp_var_name(ins.operand)
            if not is_arg:
                locals_used.add(v)

    lines: List[str] = []
    stack: List[str] = []
    cmp_pair: Optional[Tuple[str, str]] = None
    tmp_expr = "tmp_w"
    label_entry_stack: Dict[int, List[str]] = {}
    t_counter = 0

    def pop() -> str:
        if stack:
            return stack.pop()
        return "/*stk_underflow*/0"

    def peek() -> str:
        if stack:
            return stack[-1]
        return "/*stk_empty*/0"

    def push(expr: str) -> None:
        stack.append(expr)

    def emit(stmt: str) -> None:
        lines.append(f"    {stmt}")

    def flush_expr_if_deep() -> None:
        nonlocal t_counter
        # Prevent runaway nested expressions on huge basic blocks
        if stack and len(stack[-1]) > 140:
            t_counter += 1
            tv = f"t{t_counter}"
            emit(f"int16_t {tv} = {stack[-1]};")
            stack[-1] = tv

    def save_branch_stack(tgt_off: Optional[int], st: List[str]) -> None:
        if tgt_off is not None and tgt_off in jump_targets and tgt_off not in label_entry_stack:
            label_entry_stack[tgt_off] = list(st)

    BINOPS = {
        "ADD_W": "+", "SUB_W": "-", "AND_W": "&", "OR_W": "|", "XOR_W": "^",
        "SHL_W": "<<", "SHR_W": ">>", "SAR_W": ">>",
        "IMUL_W": "*", "IDIV_W": "/", "IMOD_W": "%", "UDIV_W": "/", "UMOD_W": "%",
        "ADD_L": "+", "SUB_L": "-", "MUL_L": "*", "DIV_L": "/",
        "IMUL_WL": "*", "IDIV_LW": "/", "UDIV_L": "/", "UMOD_L": "%", "IMOD_L": "%",
        "AND_L": "&", "OR_L": "|", "XOR_L": "^", "SHL_L": "<<", "SHR_L": ">>", "SAR_L": ">>",
    }

    COND_MAP = {
        "JE": "==", "JE_S3": "==",
        "JNE": "!=", "JNE_S": "!=",
        "JL": "<", "JL_S3": "<",
        "JLE": "<=", "JLE_S3": "<=",
        "JG": ">", "JG_S3": ">",
        "JGE": ">=", "JGE_S3": ">=",
    }

    dead_after_jmp = False

    for ins in insns:
        if ins.off in jump_targets:
            if dead_after_jmp and ins.off in label_entry_stack:
                stack = list(label_entry_stack[ins.off])
            elif not stack and ins.off in label_entry_stack:
                stack = list(label_entry_stack[ins.off])
            lines.append(f"L_{ins.off:04X}:")
            cmp_pair = None
            dead_after_jmp = False

        m = ins.mnemonic
        op = ins.operand

        # --- NOP / Stack checks ---
        if m in ("NOP", "INT3", "CHKSTK"):
            continue
        elif m == "ALLOCA":
            emit(f"/* alloca {op} */")
            continue

        # --- Constants ---
        elif m in ("PUSH_I", "PUSH_B", "PUSH_W", "PUSH_L"):
            if ins.comment.startswith('str="'):
                s = c_escape(ins.comment[5:-1])
                push(f'"{s}"')
            else:
                push(parse_int_oper(op))
        elif m == "PUSH_L0":
            push("0L")
        elif m == "PUSH_SS":
            push("SEG_SS")
        elif m == "PUSH_DS":
            push("SEG_DS")
        elif m == "PUSH_PC_REL":
            push(f"&&L_{ins.target:04X}" if ins.target is not None else "0")

        # --- Loads (Locals / Args / Globals) ---
        elif m in ("LDW_L", "LDW_L16", "LDL_L", "LDB_L", "LDW_ARG", "LDL_ARG"):
            v, _, _ = bp_var_name(op)
            push(v)
        elif m in ("LEA_L", "LEA_L16", "LEA_FAR_L"):
            v, _, _ = bp_var_name(op)
            push(f"&{v}")
        elif m in ("LDW_G", "LDL_G", "LDB_G"):
            g = fmt_global(ins.ds_ref, op)
            push(g)
        elif m == "LEA_G":
            if ins.comment.startswith('str="'):
                s = c_escape(ins.comment[5:-1])
                push(f'"{s}"')
            else:
                g = fmt_global(ins.ds_ref, op.lstrip("&"))
                push(f"&{g}")

        # --- Stores (Locals / Globals) ---
        elif m in ("STW_L", "STW_L16", "STL_L", "STB_L"):
            v, _, _ = bp_var_name(op)
            val = pop()
            emit(f"{v} = {val};")
        elif m in ("DUP_STW_L", "DUP_STL_L", "DUP_STB_L"):
            v, _, _ = bp_var_name(op)
            val = peek()
            emit(f"{v} = {val};")
            if stack:
                stack[-1] = v
        elif m in ("STW_G", "STL_G", "STB_G"):
            g = fmt_global(ins.ds_ref, op)
            val = pop()
            emit(f"{g} = {val};")
        elif m == "INC_L":
            v, _, _ = bp_var_name(op)
            emit(f"{v}++;")
        elif m in ("ADD_L", "ADD_L16") and "+=" in op:
            v, _, _ = bp_var_name(op)
            dm = re.search(r"\+=\s*(-?\d+)", op)
            d = dm.group(1) if dm else "1"
            emit(f"{v} += {d};")
        elif m in ("ADD_G", "ADDB_G", "ADDW_G"):
            g = fmt_global(ins.ds_ref, op.split()[0])
            dm = re.search(r"\+=\s*(-?\d+)", op)
            d = dm.group(1) if dm else "1"
            emit(f"{g} += {d};")
        elif m == "CLR_B_L":
            v, _, _ = bp_var_name(op)
            emit(f"{v} = 0;")
        elif m == "SET1_B_L":
            v, _, _ = bp_var_name(op)
            emit(f"{v} = 1;")

        # --- Temp Register Ops ---
        elif m in ("POP_TMP", "POP_TMP_L"):
            tmp_expr = pop()
        elif m in ("PUSH_TMP", "PUSH_TMP_L", "LDW_TMP", "LDB_TMP", "LDL_TMP"):
            push(tmp_expr)
        elif m in ("STW_TMP", "STB_TMP", "STL_TMP"):
            val = pop()
            emit(f"*(int16_t*)({tmp_expr}) = {val};")
        elif m in ("LDW_TMP_FAR", "LDB_TMP_FAR", "LDL_TMP_FAR"):
            push(f"FAR_READ({tmp_expr})")
        elif m in ("STW_TMP_FAR", "STB_TMP_FAR", "STL_TMP_FAR"):
            val = pop()
            emit(f"FAR_WRITE({tmp_expr}, {val});")
        elif m == "SWAP_LDW":
            a = pop()
            push(f"*(int16_t*)({a})")

        # --- Field / Indexed / Indirect Memory ---
        elif m in ("LDW_FLD", "LDB_FLD", "LDL_FLD", "LDW_FAR_FLD", "LDB_FAR_FLD", "LDL_FAR_FLD"):
            base = pop()
            foff = parse_fld_off(op)
            ty = "uint8_t" if "LDB" in m else ("int32_t" if "LDL" in m else "int16_t")
            if "FAR" in m and stack:
                _seg = pop()
            if foff == "0x00":
                push(f"*({ty}*)({base})")
            else:
                push(f"*({ty}*)((char*)({base}) + {foff})")
        elif m in ("STW_FLD", "STB_FLD", "STL_FLD", "STW_FAR_FLD", "STB_FAR_FLD", "STL_FAR_FLD"):
            base = pop()
            if "FAR" in m and stack:
                _seg = pop()
            val = pop()
            foff = parse_fld_off(op)
            ty = "uint8_t" if "STB" in m else ("int32_t" if "STL" in m else "int16_t")
            if foff == "0x00":
                emit(f"*({ty}*)({base}) = {val};")
            else:
                emit(f"*({ty}*)((char*)({base}) + {foff}) = {val};")
        elif m in ("LDW_IDX", "LDB_IDX", "LDW_FAR_IDX", "LDB_FAR_IDX", "LDL_FAR_IDX"):
            idx = pop()
            base = pop()
            if "FAR" in m and stack:
                _seg = pop()
            push(f"({base})[{idx}]")
        elif m in ("STW_IDX", "STB_IDX", "STW_FAR_IDX", "STB_FAR_IDX", "STL_FAR_IDX"):
            idx = pop()
            base = pop()
            if "FAR" in m and stack:
                _seg = pop()
            val = pop()
            emit(f"({base})[{idx}] = {val};")
        elif m == "IDX_W":
            idx = pop()
            base = pop()
            push(f"&({base})[{idx}]")
        elif m in ("LDL_IND", "LDW_FAR_IND"):
            ptr = pop()
            push(f"*({ptr})")
        elif m in ("STL_IND", "STB_IND"):
            ptr = pop()
            val = pop()
            emit(f"*({ptr}) = {val};")
        elif m == "MEMCPY":
            dst = pop()
            src = pop()
            emit(f"memcpy({dst}, {src}, {op});")
        elif m == "BITF_LD":
            a = pop()
            bm = re.search(r"shift=(\d+),bits=(\d+)", op)
            if bm:
                sh, nb = int(bm.group(1)), int(bm.group(2))
                if nb == 0:
                    push(f"({a})")
                else:
                    mask = (1 << nb) - 1
                    push(f"(({a} >> {sh}) & 0x{mask:X})")
            else:
                push(f"BITF({a})")
        elif m == "BITF_ST":
            val = pop()
            ptr = pop()
            emit(f"BITF_SET({ptr}, {val}, /* {op} */);")
        elif m.startswith("LD_BITF_"):
            a = pop()
            push(f"BITF_{m[-2:]}({a}, {op})")

        # --- Arithmetic / Bitwise ---
        elif m in ("ADD_I", "ADD_I16"):
            a = pop()
            d = int(op.replace("+", ""))
            if d < 0:
                push(f"({a} - {-d})")
            else:
                push(f"({a} + {d})")
        elif m == "SUB_I":
            a = pop()
            d = int(op.lstrip("-"))
            push(f"({a} - {d})")
        elif m == "DEC_W":
            a = pop()
            push(f"({a} - 1)")
        elif m in ("NEG_W", "NEG_L"):
            a = pop()
            push(f"(-{a})")
        elif m in ("NOT_W", "NOT_L"):
            a = pop()
            push(f"(~{a})")
        elif m in ("SHL1_W", "SHL1_L"):
            a = pop()
            push(f"({a} << 1)")
        elif m == "CBW":
            a = pop()
            push(f"(int16_t)(int8_t)({a})")
        elif m == "CWD":
            a = pop()
            push(f"(int32_t)({a})")
        elif m in BINOPS:
            b = pop()
            a = pop()
            push(f"({a} {BINOPS[m]} {b})")

        # --- Stack Manipulation ---
        elif m in ("DUP_W", "DUP_L"):
            push(peek())
        elif m == "SWAP_W":
            if len(stack) >= 2:
                stack[-1], stack[-2] = stack[-2], stack[-1]
        elif m == "POP_W":
            val = pop()
            if "(" in val:
                emit(f"{val};")

        # --- Comparisons ---
        elif m in ("CMP_U16", "CMP_S32", "CMP_U32"):
            b = pop()
            a = pop()
            cmp_pair = (a, b)

        # --- Branches ---
        elif m in ("JMP", "JMP16", "JMP_S", "JMP_BACK"):
            tgt_ins = off_to_insn.get(ins.target) if ins.target is not None else None
            if tgt_ins is not None and tgt_ins.mnemonic in ("RET", "RET_W", "RET_L"):
                # Fold jump-to-epilogue into direct return statement
                if stack:
                    ret_val = pop()
                    while stack:
                        leftover = pop()
                        if "(" in leftover:
                            emit(f"{leftover};")
                    emit(f"return {ret_val};")
                else:
                    emit("return;")
            else:
                save_branch_stack(ins.target, stack)
                if ins.target is not None:
                    emit(f"goto L_{ins.target:04X};")
            dead_after_jmp = True
        elif m == "JMP_IND":
            a = pop()
            emit(f"goto *({a});")
            dead_after_jmp = True
        elif m == "SWITCH":
            a = pop()
            emit(f"/* switch ({a}) {op} */")
        elif m in ("JZ", "JZ_S"):
            cond = pop()
            save_branch_stack(ins.target, stack)
            if ins.target is not None:
                emit(f"if (!({cond})) goto L_{ins.target:04X};")
        elif m in ("JNZ", "JNZ_S"):
            cond = pop()
            save_branch_stack(ins.target, stack)
            if ins.target is not None:
                emit(f"if ({cond}) goto L_{ins.target:04X};")
        elif m in COND_MAP:
            cop = COND_MAP[m]
            if cmp_pair is not None:
                a, b = cmp_pair
                cmp_pair = None
            else:
                b = pop()
                a = pop()
            save_branch_stack(ins.target, stack)
            if ins.target is not None:
                emit(f"if ({a} {cop} {b}) goto L_{ins.target:04X};")

        # --- Calls ---
        elif m.startswith("CALL"):
            cname, tlin, flag_nargs, flag_ret = resolve_call_target_info(ram, fn, ins, all_funcs)
            if tlin is not None and tlin in sigs:
                nargs = flag_nargs if flag_nargs is not None else sigs[tlin].nargs
                ret_t = sigs[tlin].ret_type
            else:
                nargs = flag_nargs if flag_nargs is not None else (min(len(stack), 1) if stack else 0)
                ret_t = flag_ret if flag_ret is not None else "int16_t"

            call_args = [pop() for _ in range(min(nargs, len(stack)))]
            call_expr = f"{cname}({', '.join(call_args)})"
            if ret_t == "void":
                emit(f"{call_expr};")
            else:
                push(call_expr)

        # --- Returns ---
        elif m in ("RET", "RET_W", "RET_L", "RET_LOCAL"):
            if m in ("RET_W", "RET_L") or stack:
                emit(f"return {pop()};")
            else:
                emit("return;")
            dead_after_jmp = True

        else:
            emit(f"/* {m} {op} */")

        flush_expr_if_deep()

    # Build function header & signature
    params = ", ".join(f"int16_t arg{i}" for i in range(sig.nargs)) if sig.nargs > 0 else "void"
    hdr_lines = [
        f"/* ==========================================================================",
        f" * {sig.name}  @ 0x{fn.lin:05X} ({fn.seg:04X}:{fn.off:04X})  Mod {fn.mod.index}  frame={fn.frame_idx}  insns={len(insns)}",
    ]
    if sig.strings:
        sample = ", ".join(f'"{c_escape(s)}"' for s in sig.strings[:5])
        hdr_lines.append(f" * Strings: {sample}")
    fn_callers = sorted(callers.get(fn.lin, set()))
    if fn_callers:
        hdr_lines.append(f" * Callers ({len(fn_callers)}): {', '.join(fn_callers[:6])}")
    hdr_lines.append(" * ========================================================================== */")
    hdr_lines.append(f"{sig.ret_type} {sig.name}({params}) {{")

    if locals_used:
        sorted_locs = sorted(locals_used, key=lambda x: int(x.split("_")[1]) if "_" in x and x.split("_")[1].isdigit() else 999)
        hdr_lines.append(f"    int16_t {', '.join(sorted_locs)};")

    hdr_lines.extend(lines)
    hdr_lines.append("}\n")
    return "\n".join(hdr_lines)


# ---------------------------------------------------------------------------
# Full-Program Export
# ---------------------------------------------------------------------------

def export_all(
    ram: bytearray,
    mods: List[dis.PCodeModule],
    all_funcs: Dict[int, dis.PCodeFunc],
    out_dir: Path,
) -> Tuple[int, int]:
    out_dir.mkdir(parents=True, exist_ok=True)
    sigs, callers = analyze_all_functions(ram, mods, all_funcs)

    total_funcs = 0
    total_insns = 0
    mod_rows: List[str] = []

    for m in mods:
        fname = f"mod{m.index:02d}_seg{m.seg:04X}.c"
        fpath = out_dir / fname
        m_funcs = sorted(f_lin for f_lin, _ in m.funcs)
        m_insns = 0
        m_strs: List[str] = []
        seen_m_strs: Set[str] = set()

        chunks = [
            f"/* ==========================================================================",
            f" * Genpei Gassen (Main.exe) — Auto-Decompiled 38CD P-Code Module #{m.index:02d}",
            f" * Segment: {m.seg:04X} (base 0x{m.seg_base:05X})  Functions: {len(m_funcs)}",
            f" * Generated by tools/vm38cd_decompile.py (zero-dependency 38CD stack->C)",
            f" * ========================================================================== */\n",
            "#include <stdint.h>\n#include <string.h>\n",
        ]

        for flin in m_funcs:
            fn = all_funcs[flin]
            sig = sigs[flin]
            code = decompile_function(ram, fn, sig, sigs, all_funcs, callers)
            chunks.append(code)
            total_funcs += 1
            m_insns += len(sig.insns)
            total_insns += len(sig.insns)
            for s in sig.strings:
                if s not in seen_m_strs and len(m_strs) < 4:
                    seen_m_strs.add(s)
                    m_strs.append(s)

        fpath.write_text("\n".join(chunks), encoding="utf-8")
        sample_str = " / ".join(m_strs[:3]) if m_strs else "—"
        mod_rows.append(
            f"| {m.index:02d} | `{m.seg:04X}` | `{fname}` | {len(m_funcs)} | {m_insns:,} | {sample_str} |"
        )

    # Write INDEX.md
    idx_lines = [
        "# `Main.exe` 全量 38CD P-Code 反编译索引（27 模块 / 2,118 函数）",
        "",
        f"本目录由 `tools/vm38cd_decompile.py` 从 `games/yphz/Main.exe` 自动无损解包并反编译生成，覆盖全部 **{len(mods)} 个 P-Code 模块、{total_funcs:,} 个函数、{total_insns:,} 条 P-Code 指令**。",
        "",
        "## 模块总表",
        "",
        "| Mod | 段地址 | 反编译文件 | 函数数 | 指令数 | 代表性字符串 |",
        "|---:|---|---|---:|---:|---|",
        *mod_rows,
        "",
        "## 已知核心符号速查",
        "",
        "| 函数名 | 线性地址 | 所属模块 | 签名 |",
        "|---|---|---|---|",
    ]
    for lin, name in sorted(KNOWN_FUNCS.items()):
        fn = all_funcs.get(lin)
        sig = sigs.get(lin)
        if fn and sig:
            params = ", ".join(f"int16_t arg{i}" for i in range(sig.nargs)) if sig.nargs else "void"
            idx_lines.append(
                f"| `{name}` | `0x{lin:05X}` ({fn.seg:04X}:{fn.off:04X}) | `mod{fn.mod.index:02d}_seg{fn.mod.seg:04X}.c` | `{sig.ret_type} {name}({params})` |"
            )

    (out_dir / "INDEX.md").write_text("\n".join(idx_lines) + "\n", encoding="utf-8")
    return total_funcs, total_insns


def main() -> int:
    ap = argparse.ArgumentParser(description="38CD P-Code Stack-to-C Decompiler for Genpei Gassen Main.exe")
    ap.add_argument("--exe", type=Path, default=dis.DEFAULT_EXE)
    ap.add_argument("--decompile", type=str, help="Decompile single function at hex linear address (e.g. 0x26FEE)")
    ap.add_argument("--decompile-all", type=Path, help="Batch decompile all 27 modules / 2,118 functions to directory")
    args = ap.parse_args()

    ram = dis.unpack_main_exe(args.exe)
    mods, all_funcs = dis.discover_modules(ram)

    if args.decompile:
        addr = int(args.decompile, 16)
        fn = all_funcs.get(addr)
        if fn is None:
            print(f"ERROR: 0x{addr:05X} is not a recognized P-Code function entry.", file=sys.stderr)
            return 1
        sigs, callers = analyze_all_functions(ram, mods, all_funcs)
        print(decompile_function(ram, fn, sigs[addr], sigs, all_funcs, callers))
        return 0

    if args.decompile_all:
        n_funcs, n_insns = export_all(ram, mods, all_funcs, args.decompile_all)
        print(f"[+] Decompiled {len(mods)} modules, {n_funcs} functions, {n_insns} P-Code instructions -> {args.decompile_all}")
        return 0

    ap.print_help()
    return 0


if __name__ == "__main__":
    sys.exit(main())
