#ifndef YPHZ_PCODE_DECOMP_H
#define YPHZ_PCODE_DECOMP_H

#include <stdbool.h>
#include <stdint.h>
#include "vm38cd.h"

/* ==========================================================================
 * 1:1 Pure-C Decompilation Registry & VM38CD Bit-Exact Oracle Verifier
 *
 * Each entry corresponds 1:1 to a Main.exe 38CD P-Code function (cs:ip) out of
 * the 2,118 functions across 27 modules (mod00..mod26).
 *
 * Workflow:
 *   1. Translate the exact 38CD P-Code instruction sequence into pure C operating
 *      on the same 16-bit segmented memory image (Vm38cd).
 *   2. Run pcode_decomp_verify_oracle(vm, &report): for every registered function,
 *      snapshot DGROUP (64KB) + Sndata (128KB @ 556F:0000) + rng_state + event_flags,
 *      execute the original Main.exe P-Code via vm38cd_call(), restore the exact
 *      snapshot, execute the pure-C 1:1 function, and assert bit-exact equality on:
 *        - return value (uint16_t)
 *        - post-call DGROUP + Sndata FNV-1a 64-bit hash
 *        - post-call rng_state and event_flags
 *   3. Call pcode_decomp_install_overrides(vm) to register all verified 1:1 C
 *      implementations as native overrides inside the VM dispatch table.
 * ========================================================================== */

#define PCODE_DECOMP_TOTAL_MAIN_FUNCS 2118

typedef struct {
    uint16_t       cs;
    uint16_t       ip;
    uint32_t       lin;
    uint8_t        mod_index;
    uint8_t        nargs;
    Vm38cdRetKind  ret_kind;
    Vm38cdNativeFn fn;
    const char    *name;
    uint16_t       sample_args[4];
    uint8_t        sample_nargs;
} PcodeDecompEntry;

typedef struct {
    int  total_registered;
    int  oracle_passed;
    int  oracle_failed;
    int  first_fail_idx;
    char first_fail_name[64];
    uint32_t first_vm_ret;
    uint32_t first_c_ret;
    uint64_t first_vm_hash;
    uint64_t first_c_hash;
} PcodeDecompOracleReport;

/* Query registry metadata. */
int pcode_decomp_count(void);
const PcodeDecompEntry *pcode_decomp_get(int index);

/* Run bit-exact VM38CD vs Pure-C differential verification across all entries.
 * Must be called before pcode_decomp_install_overrides() (or on a VM whose
 * P-Code entries are not overridden at the top-level target address).
 * Returns true iff oracle_passed == total_registered && oracle_failed == 0. */
bool pcode_decomp_verify_oracle(Vm38cd *vm, PcodeDecompOracleReport *out_report);

/* Register all 1:1 pure-C functions as native overrides on `vm`.
 * Returns number of overrides installed. */
int pcode_decomp_install_overrides(Vm38cd *vm);

#endif /* YPHZ_PCODE_DECOMP_H */
