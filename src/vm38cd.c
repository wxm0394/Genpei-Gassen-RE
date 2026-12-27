#include "vm38cd.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ============================================================================
 * Internal Little-Endian Helpers
 * ============================================================================ */

static inline uint16_t rd_le16(const uint8_t *p) {
    return (uint16_t)p[0] | ((uint16_t)p[1] << 8);
}

static inline uint32_t rd_le32(const uint8_t *p) {
    return (uint32_t)p[0] |
           ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) |
           ((uint32_t)p[3] << 24);
}

static inline void wr_le16(uint8_t *p, uint16_t v) {
    p[0] = (uint8_t)(v & 0xFFu);
    p[1] = (uint8_t)((v >> 8) & 0xFFu);
}

static inline void wr_le32(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)(v & 0xFFu);
    p[1] = (uint8_t)((v >> 8) & 0xFFu);
    p[2] = (uint8_t)((v >> 16) & 0xFFu);
    p[3] = (uint8_t)((v >> 24) & 0xFFu);
}

static inline uint32_t segoff_to_lin(uint16_t seg, uint16_t off) {
    return (((uint32_t)seg << 4) + (uint32_t)off) & 0xFFFFFu;
}

uint8_t vm38cd_rd8(const Vm38cd *vm, uint16_t seg, uint16_t off) {
    if (!vm || !vm->ram) return 0;
    return vm->ram[segoff_to_lin(seg, off)];
}

uint16_t vm38cd_rd16(const Vm38cd *vm, uint16_t seg, uint16_t off) {
    if (!vm || !vm->ram) return 0;
    uint32_t lin = segoff_to_lin(seg, off);
    if (lin + 1u >= VM38CD_RAM_SIZE) return 0;
    return rd_le16(vm->ram + lin);
}

uint32_t vm38cd_rd32(const Vm38cd *vm, uint16_t seg, uint16_t off) {
    if (!vm || !vm->ram) return 0;
    uint32_t lin = segoff_to_lin(seg, off);
    if (lin + 3u >= VM38CD_RAM_SIZE) return 0;
    return rd_le32(vm->ram + lin);
}

void vm38cd_wr8(Vm38cd *vm, uint16_t seg, uint16_t off, uint8_t v) {
    if (!vm || !vm->ram) return;
    uint32_t lin = segoff_to_lin(seg, off);
    if (seg == 0x3B20u) return;
    vm->ram[lin] = v;
}

void vm38cd_wr16(Vm38cd *vm, uint16_t seg, uint16_t off, uint16_t v) {
    if (!vm || !vm->ram) return;
    uint32_t lin = segoff_to_lin(seg, off);
    if (lin + 1u >= VM38CD_RAM_SIZE) return;
    if (seg == 0x3B20u) return;
    wr_le16(vm->ram + lin, v);
}

void vm38cd_wr32(Vm38cd *vm, uint16_t seg, uint16_t off, uint32_t v) {
    if (!vm || !vm->ram) return;
    uint32_t lin = segoff_to_lin(seg, off);
    if (lin + 3u >= VM38CD_RAM_SIZE) return;
    if (seg == 0x3B20u) return;
    wr_le32(vm->ram + lin, v);
}

/* ============================================================================
 * Lifecycle
 * ============================================================================ */

bool vm38cd_init(Vm38cd *vm) {
    if (!vm) return false;
    memset(vm, 0, sizeof(*vm));
    vm->ram = (uint8_t *)calloc(1, VM38CD_RAM_SIZE);
    if (!vm->ram) return false;
    vm->ds = VM38CD_DGROUP_SEG;
    vm->ss = VM38CD_DGROUP_SEG;
    vm->sp = 0xFE00u;
    vm->bp = 0xFE00u;
    vm->max_steps = VM38CD_DEFAULT_STEPS;
    vm->rng_state = 0x11800901u;
    vm->exec_mode = VM38CD_EXEC_NATIVE_ONLY;
    return true;
}

void vm38cd_set_exec_mode(Vm38cd *vm, Vm38cdExecMode mode) {
    if (!vm) return;
    vm->exec_mode = mode;
}

Vm38cdExecMode vm38cd_get_exec_mode(const Vm38cd *vm) {
    return vm ? vm->exec_mode : VM38CD_EXEC_NATIVE_ONLY;
}

const char *vm38cd_exec_mode_str(Vm38cdExecMode mode) {
    switch (mode) {
        case VM38CD_EXEC_NATIVE_ONLY:   return "NATIVE_ONLY";
        case VM38CD_EXEC_VERIFY_INTERP: return "VERIFY_INTERP";
        default:                        return "UNKNOWN";
    }
}

bool vm38cd_interpreter_compiled_in(void) {
#ifdef VM38CD_DISABLE_INTERPRETER
    return false;
#else
    return true;
#endif
}

void vm38cd_destroy(Vm38cd *vm) {
    if (!vm) return;
    vm38cd_hal_detach_messages(vm);
    free(vm->ram);
    memset(vm, 0, sizeof(*vm));
}

/* ============================================================================
 * 1. Exact Main.exe In-Memory Unpacker (5440:0001 Stub) + Discovery
 * ============================================================================ */

static int cmp_func_by_lin(const void *a, const void *b) {
    const Vm38cdFunc *fa = (const Vm38cdFunc *)a;
    const Vm38cdFunc *fb = (const Vm38cdFunc *)b;
    if (fa->lin < fb->lin) return -1;
    if (fa->lin > fb->lin) return 1;
    return 0;
}

static void vm38cd_discover_modules(Vm38cd *vm) {
    uint8_t *ram = vm->ram;
    vm->module_count = 0;
    vm->func_count = 0;

    /* Find all lcall 38CD:0810 trampolines: 9A 10 08 CD 38 <hdr_off:u16> */
    uint32_t tramp_lin[VM38CD_MAX_MODULES];
    uint16_t tramp_hdr[VM38CD_MAX_MODULES];
    int n_tramps = 0;

    for (uint32_t p = 0x10550u; p < 0x62000u && n_tramps < VM38CD_MAX_MODULES; p++) {
        if (ram[p] == 0x9Au) {
            uint16_t ip = rd_le16(ram + p + 1);
            uint16_t cs = rd_le16(ram + p + 3);
            if (cs == VM38CD_VM_SEG && ip == 0x0810u) {
                tramp_lin[n_tramps] = p;
                tramp_hdr[n_tramps] = rd_le16(ram + p + 5);
                n_tramps++;
            }
        }
    }

    for (int idx = 0; idx < n_tramps; idx++) {
        uint32_t p = tramp_lin[idx];
        uint16_t hdr_off = tramp_hdr[idx];

        /* Locate B8 <hdr_off:u16> 8C CA CB within p..p+32 */
        uint32_t hdr_lin = p + 12u;
        for (uint32_t s = p; s + 6u <= p + 32u && s + 6u <= VM38CD_RAM_SIZE; s++) {
            if (ram[s] == 0xB8u &&
                rd_le16(ram + s + 1) == hdr_off &&
                ram[s + 3] == 0x8Cu &&
                ram[s + 4] == 0xCAu &&
                ram[s + 5] == 0xCBu) {
                hdr_lin = s;
                break;
            }
        }

        uint32_t seg_base = hdr_lin - (uint32_t)hdr_off;
        uint16_t seg = (uint16_t)(seg_base >> 4);
        uint16_t meta_off = rd_le16(ram + hdr_lin + 6);
        uint32_t meta_lin = seg_base + (uint32_t)meta_off;
        uint16_t far_tbl_off = (meta_lin + 4u <= VM38CD_RAM_SIZE) ? rd_le16(ram + meta_lin + 2) : 0;

        /* Collect trampoline targets for this module (0810, optional 0820, 09A3) */
        uint32_t targets[3];
        int n_targets = 0;
        targets[n_targets++] = p;
        if (ram[p + 7] == 0x9Au &&
            rd_le16(ram + p + 8) == 0x0820u &&
            rd_le16(ram + p + 10) == VM38CD_VM_SEG) {
            targets[n_targets++] = p + 7u;
            if (ram[p + 14] == 0x9Au &&
                rd_le16(ram + p + 15) == 0x09A3u &&
                rd_le16(ram + p + 17) == VM38CD_VM_SEG) {
                targets[n_targets++] = p + 14u;
            }
        } else if (ram[p + 7] == 0x9Au &&
                   rd_le16(ram + p + 8) == 0x09A3u &&
                   rd_le16(ram + p + 10) == VM38CD_VM_SEG) {
            targets[n_targets++] = p + 7u;
        }

        Vm38cdModule *mod = &vm->modules[vm->module_count];
        mod->index = idx;
        mod->seg = seg;
        mod->seg_base = seg_base;
        mod->tramp_lin = p;
        mod->hdr_lin = hdr_lin;
        mod->hdr_off = hdr_off;
        mod->meta_off = meta_off;
        mod->far_tbl_off = far_tbl_off;
        mod->func_count = 0;
        vm->module_count++;

        uint32_t lo = (seg_base > 0x10550u) ? seg_base : 0x10550u;
        uint32_t hi = (p < 0x62000u) ? p : 0x62000u;

        for (uint32_t q = lo; q < hi; q++) {
            if (ram[q] == 0xE8u && q + 6u <= VM38CD_RAM_SIZE) {
                int16_t rel = (int16_t)rd_le16(ram + q + 1);
                uint16_t cur_off = (uint16_t)(q - seg_base);
                uint16_t tgt_off = (uint16_t)(cur_off + 3u + (uint16_t)rel);
                uint32_t tgt = seg_base + (uint32_t)tgt_off;

                bool matched = false;
                for (int t = 0; t < n_targets; t++) {
                    if (tgt == targets[t]) {
                        matched = true;
                        break;
                    }
                }
                if (!matched) continue;

                uint8_t frame_idx = ram[q + 3];
                uint16_t bx_init = rd_le16(ram + q + 4);
                if (bx_init < 0xF000u && vm->func_count < VM38CD_MAX_FUNCS) {
                    Vm38cdFunc *fn = &vm->funcs[vm->func_count++];
                    fn->lin = q;
                    fn->code_lin = q + 6u;
                    fn->seg = seg;
                    fn->off = cur_off;
                    fn->frame_idx = frame_idx;
                    fn->bx_init = bx_init;
                    fn->mod_index = idx;
                    mod->func_count++;
                }
            }
        }
    }

    if (vm->func_count > 1) {
        qsort(vm->funcs, (size_t)vm->func_count, sizeof(Vm38cdFunc), cmp_func_by_lin);
        /* Deduplicate identical lin entries if any overlapped across modules */
        int w = 0;
        for (int i = 0; i < vm->func_count; i++) {
            if (w == 0 || vm->funcs[i].lin != vm->funcs[w - 1].lin) {
                vm->funcs[w++] = vm->funcs[i];
            }
        }
        vm->func_count = w;
    }
}

Vm38cdStatus vm38cd_load_main_exe(Vm38cd *vm, const char *exe_path) {
    if (!vm || !vm->ram || !exe_path) return VM38CD_ERR_IO;

    FILE *fp = fopen(exe_path, "rb");
    if (!fp) return VM38CD_ERR_IO;

    if (fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        return VM38CD_ERR_IO;
    }
    long fsz = ftell(fp);
    if (fsz <= 0x200 || fsz > 0x80000) {
        fclose(fp);
        return VM38CD_ERR_BAD_IMAGE;
    }
    rewind(fp);

    uint8_t *raw = (uint8_t *)malloc((size_t)fsz);
    if (!raw) {
        fclose(fp);
        return VM38CD_ERR_IO;
    }
    if (fread(raw, 1, (size_t)fsz, fp) != (size_t)fsz) {
        free(raw);
        fclose(fp);
        return VM38CD_ERR_IO;
    }
    fclose(fp);

    /* Validate MZ signature */
    if (raw[0] != 'M' || raw[1] != 'Z') {
        free(raw);
        return VM38CD_ERR_BAD_IMAGE;
    }

    uint32_t hdr = (uint32_t)rd_le16(raw + 8) * 16u;
    if (hdr >= (uint32_t)fsz) {
        free(raw);
        return VM38CD_ERR_BAD_IMAGE;
    }
    uint32_t img_len = (uint32_t)fsz - hdr;
    uint32_t base_lin = (uint32_t)VM38CD_BASE_SEG * 16u;
    if (base_lin + img_len > VM38CD_RAM_SIZE) {
        free(raw);
        return VM38CD_ERR_BAD_IMAGE;
    }

    memset(vm->ram, 0, VM38CD_RAM_SIZE);
    memcpy(vm->ram + base_lin, raw + hdr, img_len);
    free(raw);

    /* Relocate 5440:0001 unpacker stub */
    uint32_t cs_old = VM38CD_BASE_SEG + 0x5440u;
    uint32_t stub_src = cs_old - 1u;
    uint32_t stub_dst = stub_src + 0x066Au;
    for (uint32_t i = 0; i < 0x2F5Eu; i++) {
        vm->ram[stub_dst * 16u + 0x2F6Eu - i] = vm->ram[stub_src * 16u + 0x2F6Eu - i];
    }
    uint32_t cs_new = stub_dst + 1u;

    /* Descending RLE unpack (0x081F blocks) */
    uint32_t src_lin = stub_src * 16u + 0x0005u;
    uint32_t dst_lin = stub_dst * 16u + 0x000Fu;
    int32_t  tbl_si  = 0x1977;

    for (uint32_t blk = 0; blk < 0x081Fu; blk++) {
        uint8_t b = vm->ram[cs_new * 16u + (uint32_t)tbl_si];
        tbl_si--;
        uint8_t cf1 = b & 1u;
        uint16_t ax = (uint16_t)(b >> 1);

        uint8_t al2 = vm->ram[cs_new * 16u + (uint32_t)tbl_si];
        tbl_si--;
        uint16_t lit_cnt;
        if (cf1) {
            uint8_t ah2 = al2;
            al2 = vm->ram[cs_new * 16u + (uint32_t)tbl_si];
            tbl_si--;
            lit_cnt = (uint16_t)(((uint16_t)ah2 << 8) | al2);
        } else {
            lit_cnt = al2;
        }

        uint8_t cf2 = (uint8_t)(ax & 1u);
        ax >>= 1;
        uint16_t fill_cnt;
        if (cf2) {
            uint8_t al3 = vm->ram[cs_new * 16u + (uint32_t)tbl_si];
            tbl_si--;
            fill_cnt = (uint16_t)((ax << 8) | al3);
        } else {
            fill_cnt = ax;
        }

        uint8_t fill_byte = vm->ram[cs_new * 16u + (uint32_t)tbl_si];
        tbl_si--;

        for (uint16_t k = 0; k < lit_cnt; k++) {
            vm->ram[dst_lin] = vm->ram[src_lin];
            src_lin--;
            dst_lin--;
        }
        for (uint16_t k = 0; k < fill_cnt; k++) {
            vm->ram[dst_lin] = fill_byte;
            dst_lin--;
        }
    }

    /* Apply 0x14EA segment relocations */
    uint16_t rel_seg = VM38CD_BASE_SEG;
    uint32_t rel_di = 0;
    uint32_t rsi = 0x1978u;

    for (uint32_t r = 0; r < 0x14EAu; r++) {
        uint8_t b = vm->ram[cs_new * 16u + rsi++];
        uint16_t val;
        if (b == 1u) {
            uint8_t add_dh = vm->ram[cs_new * 16u + rsi++];
            rel_seg = (uint16_t)(rel_seg + ((uint16_t)add_dh << 8));
            val = rd_le16(vm->ram + cs_new * 16u + rsi);
            rsi += 2u;
        } else if (b == 0u) {
            val = rd_le16(vm->ram + cs_new * 16u + rsi);
            rsi += 2u;
        } else {
            val = b;
        }
        uint32_t new_di = rel_di + (uint32_t)val;
        if (new_di >= 0x10000u) {
            rel_seg = (uint16_t)(rel_seg + 0x1000u);
            new_di &= 0xFFFFu;
        }
        rel_di = new_di;
        if (rel_di == 0xFFFFu) {
            rel_di = 0xFFEFu;
            rel_seg = (uint16_t)(rel_seg + 1u);
        }
        uint32_t addr = (uint32_t)rel_seg * 16u + rel_di;
        if (addr + 1u < VM38CD_RAM_SIZE) {
            uint16_t old_w = rd_le16(vm->ram + addr);
            wr_le16(vm->ram + addr, (uint16_t)(old_w + VM38CD_BASE_SEG));
        }
    }

    vm38cd_discover_modules(vm);
    vm->loaded = (vm->module_count > 0 && vm->func_count > 0);
    return vm->loaded ? VM38CD_OK : VM38CD_ERR_BAD_IMAGE;
}

/* ============================================================================
 * 2. Function & Native Hook Lookup
 * ============================================================================ */

const Vm38cdFunc *vm38cd_find_func(const Vm38cd *vm, uint32_t lin) {
    if (!vm || vm->func_count <= 0) return NULL;
    int lo = 0;
    int hi = vm->func_count - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        uint32_t mlin = vm->funcs[mid].lin;
        if (mlin == lin) return &vm->funcs[mid];
        if (mlin < lin) lo = mid + 1;
        else hi = mid - 1;
    }
    return NULL;
}

const Vm38cdFunc *vm38cd_find_func_segoff(const Vm38cd *vm, uint16_t seg, uint16_t off) {
    return vm38cd_find_func(vm, segoff_to_lin(seg, off));
}

bool vm38cd_register_native(Vm38cd *vm,
                            uint16_t cs,
                            uint16_t ip,
                            Vm38cdNativeFn fn,
                            uint8_t nargs,
                            Vm38cdRetKind ret_kind,
                            const char *name,
                            void *user_data) {
    if (!vm || !fn) return false;
    /* Update existing registration if cs:ip already present */
    for (int i = 0; i < vm->native_count; i++) {
        if (vm->natives[i].cs == cs && vm->natives[i].ip == ip) {
            vm->natives[i].fn = fn;
            vm->natives[i].nargs = nargs;
            vm->natives[i].ret_kind = ret_kind;
            vm->natives[i].user_data = user_data;
            snprintf(vm->natives[i].name, sizeof(vm->natives[i].name), "%s", name ? name : "native");
            return true;
        }
    }
    if (vm->native_count >= VM38CD_MAX_NATIVES) return false;
    Vm38cdNativeHook *h = &vm->natives[vm->native_count++];
    h->cs = cs;
    h->ip = ip;
    h->nargs = nargs;
    h->ret_kind = ret_kind;
    h->fn = fn;
    h->user_data = user_data;
    snprintf(h->name, sizeof(h->name), "%s", name ? name : "native");
    return true;
}

static const Vm38cdNativeHook *vm38cd_find_native(const Vm38cd *vm, uint16_t cs, uint16_t ip) {
    for (int i = 0; i < vm->native_count; i++) {
        if (vm->natives[i].cs == cs && vm->natives[i].ip == ip) {
            return &vm->natives[i];
        }
    }
    return NULL;
}

static const Vm38cdNativeHook *vm38cd_find_native_by_lin(const Vm38cd *vm, uint32_t lin) {
    if (!vm) return NULL;
    const Vm38cdFunc *fn = vm38cd_find_func(vm, lin);
    if (fn) {
        const Vm38cdNativeHook *h = vm38cd_find_native(vm, fn->seg, fn->off);
        if (h) return h;
    }
    for (int i = 0; i < vm->native_count; i++) {
        uint32_t hlin = segoff_to_lin(vm->natives[i].cs, vm->natives[i].ip);
        if (hlin == lin || (lin >= 4u && hlin == lin - 4u)) {
            return &vm->natives[i];
        }
    }
    return NULL;
}

/* ============================================================================
 * Default Verified Native 8086 Math / Utility Thunks (Segment 3B1A)
 * ============================================================================ */

/* 3B1A:597E (0x40B1E): max_u16 / sum_two_u16 verified in Main.exe
 * Actual 8086 bytes at 0x40B1E:
 *   push bp; mov bp,sp; mov ax,[bp+8]; cmp ax,[bp+6]; jae +3; mov ax,[bp+6]; leave; retf */
static Vm38cdStatus native_3b1a_597e_max_u16(Vm38cd *vm,
                                             const uint16_t *args,
                                             uint8_t nargs,
                                             uint32_t *out_ret,
                                             void *user_data) {
    (void)vm;
    (void)user_data;
    uint16_t a = (nargs > 0) ? args[0] : 0;
    uint16_t b = (nargs > 1) ? args[1] : 0;
    *out_ret = (b >= a) ? b : a;
    return VM38CD_OK;
}

/* 3B1A:5A0E (0x40BAE): muldiv_u16(val, num, den) = (val * num) / den */
static Vm38cdStatus native_3b1a_5a0e_muldiv(Vm38cd *vm,
                                            const uint16_t *args,
                                            uint8_t nargs,
                                            uint32_t *out_ret,
                                            void *user_data) {
    (void)vm;
    (void)user_data;
    uint32_t val = (nargs > 0) ? args[0] : 0;
    uint32_t num = (nargs > 1) ? args[1] : 0;
    uint32_t den = (nargs > 2) ? args[2] : 1;
    *out_ret = (den == 0) ? 0u : ((val * num) / den) & 0xFFFFu;
    return VM38CD_OK;
}

/* 3B1A:5A38 (0x40BD8): pct_bonus_u16(base, pct) = (base * pct) / 100 */
static Vm38cdStatus native_3b1a_5a38_pct(Vm38cd *vm,
                                         const uint16_t *args,
                                         uint8_t nargs,
                                         uint32_t *out_ret,
                                         void *user_data) {
    (void)vm;
    (void)user_data;
    uint32_t base = (nargs > 0) ? args[0] : 0;
    uint32_t pct  = (nargs > 1) ? args[1] : 0;
    *out_ret = ((base * pct) / 100u) & 0xFFFFu;
    return VM38CD_OK;
}

void vm38cd_register_default_natives(Vm38cd *vm) {
    if (!vm) return;
    vm38cd_register_native(vm, 0x3B1Au, 0x597Eu, native_3b1a_597e_max_u16, 2, VM38CD_RET_W16, "max_u16", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x5A0Eu, native_3b1a_5a0e_muldiv, 3, VM38CD_RET_W16, "muldiv_u16", NULL);
    vm38cd_register_native(vm, 0x3B1Au, 0x5A38u, native_3b1a_5a38_pct, 2, VM38CD_RET_W16, "pct_u16", NULL);
}

/* ============================================================================
 * 3. Operand Stack & Frame Helpers
 * ============================================================================ */

static inline Vm38cdStatus push_w(Vm38cd *vm, uint16_t v) {
    if (vm->osp >= VM38CD_OSTK_SIZE) return VM38CD_ERR_STACK_OVERFLOW;
    vm->ostk[vm->osp++] = v;
    return VM38CD_OK;
}

#ifndef VM38CD_DISABLE_INTERPRETER
static inline Vm38cdStatus pop_w(Vm38cd *vm, uint16_t *out) {
    if (vm->osp <= 0) return VM38CD_ERR_STACK_UNDERFLOW;
    *out = vm->ostk[--vm->osp];
    return VM38CD_OK;
}

static inline Vm38cdStatus push_l(Vm38cd *vm, uint32_t v) {
    if (vm->osp + 2 > VM38CD_OSTK_SIZE) return VM38CD_ERR_STACK_OVERFLOW;
    vm->ostk[vm->osp++] = (uint16_t)(v & 0xFFFFu);
    vm->ostk[vm->osp++] = (uint16_t)((v >> 16) & 0xFFFFu);
    return VM38CD_OK;
}

static inline Vm38cdStatus pop_l(Vm38cd *vm, uint32_t *out) {
    if (vm->osp < 2) return VM38CD_ERR_STACK_UNDERFLOW;
    uint16_t hi = vm->ostk[--vm->osp];
    uint16_t lo = vm->ostk[--vm->osp];
    *out = ((uint32_t)hi << 16) | (uint32_t)lo;
    return VM38CD_OK;
}

static inline uint16_t resolve_meta_global_off(const Vm38cd *vm, const Vm38cdModule *mod, uint8_t idx) {
    uint32_t lin = mod->seg_base + (uint32_t)mod->meta_off + 4u + (uint32_t)idx * 2u;
    if (lin + 1u >= VM38CD_RAM_SIZE) return 0;
    return rd_le16(vm->ram + lin);
}

static inline uint16_t resolve_bx_global_off(const Vm38cd *vm, const Vm38cdFunc *fn, int disp) {
    const Vm38cdModule *mod = &vm->modules[fn->mod_index];
    uint16_t off = (uint16_t)((int)fn->bx_init + disp);
    uint32_t lin = mod->seg_base + (uint32_t)off;
    if (lin + 1u >= VM38CD_RAM_SIZE) return 0;
    return rd_le16(vm->ram + lin);
}

static void decode_export_flags(uint16_t flags, int *out_nargs, Vm38cdRetKind *out_ret) {
    uint8_t lo = (uint8_t)(flags & 0xFFu);
    uint8_t hi = (uint8_t)(flags >> 8);
    *out_nargs = -1;
    *out_ret = VM38CD_RET_W16;

    if (lo == 0x0Cu || lo == 0x0Eu) {
        *out_ret = VM38CD_RET_VOID;
        if (hi <= 32u && (hi & 1u) == 0u) *out_nargs = (int)(hi >> 1);
    } else if (lo == 0x16u || lo == 0x18u || lo == 0x1Au) {
        *out_ret = VM38CD_RET_W16;
        if (hi <= 32u && (hi & 1u) == 0u) *out_nargs = (int)(hi >> 1);
    } else if (lo == 0x1Eu || lo == 0x26u) {
        *out_ret = VM38CD_RET_L32;
        if (hi <= 32u && (hi & 1u) == 0u) *out_nargs = (int)(hi >> 1);
    }
}

static Vm38cdStatus push_pcode_frame(Vm38cd *vm,
                                     const Vm38cdFunc *callee,
                                     const uint16_t *args,
                                     uint8_t nargs) {
    if (vm->depth >= VM38CD_MAX_CALL_DEPTH) return VM38CD_ERR_CALL_DEPTH;

    uint16_t saved_sp = vm->sp;
    /* Reserve space for arguments at [bp + 6 + 2*i], return header (6B), and locals (256B) */
    uint16_t arg_bytes = (uint16_t)((uint16_t)nargs * 2u);
    uint16_t new_bp = (uint16_t)(vm->sp - arg_bytes - 6u);
    uint16_t local_bytes = (uint16_t)(callee->frame_idx ? ((uint16_t)callee->frame_idx * 2u + 64u) : 128u);
    if (local_bytes < 128u) local_bytes = 128u;
    uint16_t new_sp = (uint16_t)(new_bp - local_bytes);

    for (uint8_t i = 0; i < nargs; i++) {
        vm38cd_wr16(vm, vm->ss, (uint16_t)(new_bp + 6u + (uint16_t)i * 2u), args[i]);
    }
    /* Zero-initialize local frame slots for determinism */
    for (uint16_t off = 0; off < local_bytes; off += 2u) {
        vm38cd_wr16(vm, vm->ss, (uint16_t)(new_sp + off), 0);
    }

    Vm38cdFrame *fr = &vm->frames[vm->depth++];
    fr->fn = callee;
    fr->ip_lin = callee->code_lin;
    fr->bp = new_bp;
    fr->saved_sp = saved_sp;
    fr->saved_osp = vm->osp;
    fr->is_local_call = false;

    vm->bp = new_bp;
    vm->sp = new_sp;
    vm->pcode_calls++;
    return VM38CD_OK;
}

static void vm38cd_record_unhandled(Vm38cd *vm, uint16_t cs, uint16_t ip, uint8_t est_nargs) {
    vm->last_unhandled_cs = cs;
    vm->last_unhandled_ip = ip;
    for (int i = 0; i < vm->unhandled_count; i++) {
        if (vm->unhandled[i].cs == cs && vm->unhandled[i].ip == ip) {
            vm->unhandled[i].count++;
            return;
        }
    }
    if (vm->unhandled_count < VM38CD_MAX_UNHANDLED) {
        Vm38cdUnhandled *u = &vm->unhandled[vm->unhandled_count++];
        u->cs = cs;
        u->ip = ip;
        u->count = 1u;
        u->est_nargs = est_nargs;
    }
}

#endif /* !VM38CD_DISABLE_INTERPRETER */

void vm38cd_clear_unhandled(Vm38cd *vm) {
    if (!vm) return;
    vm->unhandled_count = 0;
}
static int cmp_unhandled_desc(const void *a, const void *b) {
    const Vm38cdUnhandled *ua = (const Vm38cdUnhandled *)a;
    const Vm38cdUnhandled *ub = (const Vm38cdUnhandled *)b;
    if (ub->count > ua->count) return 1;
    if (ub->count < ua->count) return -1;
    if (ua->cs != ub->cs) return (ua->cs < ub->cs) ? -1 : 1;
    return (ua->ip < ub->ip) ? -1 : (ua->ip > ub->ip ? 1 : 0);
}

void vm38cd_print_unhandled(const Vm38cd *vm) {
    if (!vm) return;
    if (vm->unhandled_count == 0) {
        printf("[VM38CD] Unhandled native CS:IP: 0 (all calls resolved)\n");
        return;
    }
    Vm38cdUnhandled sorted[VM38CD_MAX_UNHANDLED];
    int n = vm->unhandled_count;
    if (n > VM38CD_MAX_UNHANDLED) n = VM38CD_MAX_UNHANDLED;
    memcpy(sorted, vm->unhandled, (size_t)n * sizeof(Vm38cdUnhandled));
    qsort(sorted, (size_t)n, sizeof(Vm38cdUnhandled), cmp_unhandled_desc);
    printf("[VM38CD] Unhandled native CS:IP (%d distinct targets):\n", n);
    for (int i = 0; i < n; i++) {
        uint32_t lin = segoff_to_lin(sorted[i].cs, sorted[i].ip);
        printf("  %3dx  %04X:%04X (0x%05X)  est_nargs=%u\n",
               (int)sorted[i].count, sorted[i].cs, sorted[i].ip,
               (unsigned)lin, (unsigned)sorted[i].est_nargs);
    }
}

#ifndef VM38CD_DISABLE_INTERPRETER
static Vm38cdStatus dispatch_call_target(Vm38cd *vm,
                                         uint16_t tgt_seg,
                                         uint16_t tgt_off,
                                         int explicit_nargs,
                                         uint16_t export_flags) {
    /* 1. Check registered C11 native 8086 thunk first */
    const Vm38cdNativeHook *hook = vm38cd_find_native(vm, tgt_seg, tgt_off);
    if (hook) {
        uint8_t nargs = (explicit_nargs > 0) ? (uint8_t)explicit_nargs : hook->nargs;
        uint16_t args[16] = {0};
        if (nargs > 16u) nargs = 16u;
        if (nargs > (uint8_t)vm->osp) nargs = (uint8_t)vm->osp;
        for (uint8_t i = 0; i < nargs; i++) {
            Vm38cdStatus st = pop_w(vm, &args[i]);
            if (st != VM38CD_OK) return st;
        }
        uint32_t ret_val = 0;
        vm->native_calls++;
        if (vm->trace) {
            printf("  [NAT] %04X:%04X %-15s (", (unsigned)tgt_seg, (unsigned)tgt_off, hook->name);
            for (uint8_t ti = 0; ti < nargs; ti++) {
                printf("%s0x%04X", ti ? "," : "", (unsigned)args[ti]);
            }
            printf(")\n");
        }
        Vm38cdStatus st = hook->fn(vm, args, nargs, &ret_val, hook->user_data);
        if (st != VM38CD_OK) return st;
        if (tgt_seg == 0x3B1Au && tgt_off == 0x12B2u && export_flags == 0x000Cu) {
            if (nargs >= 2 && args[0] == vm->sp && vm->osp >= 2) {
                vm->ostk[vm->osp - 2] = args[1];
                vm->ostk[vm->osp - 1] = args[1];
            }
            return VM38CD_OK;
        }
        if (hook->ret_kind == VM38CD_RET_W16) {
            return push_w(vm, (uint16_t)(ret_val & 0xFFFFu));
        } else if (hook->ret_kind == VM38CD_RET_L32) {
            return push_l(vm, ret_val);
        }
        return VM38CD_OK;
    }

    /* 2. Look up discovered P-Code function (export table points to fn->lin + 4) */
    uint32_t tlin = segoff_to_lin(tgt_seg, tgt_off);
    const Vm38cdFunc *callee = vm38cd_find_func(vm, tlin);
    if (!callee && tlin >= 4u) {
        callee = vm38cd_find_func(vm, tlin - 4u);
    }
    if (!callee) {
        int flag_nargs = -1;
        Vm38cdRetKind flag_ret = VM38CD_RET_W16;
        decode_export_flags(export_flags, &flag_nargs, &flag_ret);
        int est = (explicit_nargs >= 0) ? explicit_nargs : ((flag_nargs >= 0) ? flag_nargs : 0);
        if (est > 16) est = 16;
        vm38cd_record_unhandled(vm, tgt_seg, tgt_off, (uint8_t)est);
        if (vm->trace) {
            printf("  [UNH] %04X:%04X est=%d flg=0x%04X\n", tgt_seg, tgt_off, est, export_flags);
        }
        if (!vm->probe_mode) {
            return VM38CD_ERR_UNHANDLED_NATIVE;
        }
        int pop_cnt = (est > vm->osp) ? vm->osp : est;
        for (int i = 0; i < pop_cnt; i++) {
            uint16_t dummy = 0u;
            (void)pop_w(vm, &dummy);
        }
        if (flag_ret == VM38CD_RET_L32) {
            return push_l(vm, 0u);
        } else if (flag_ret != VM38CD_RET_VOID) {
            return push_w(vm, 0u);
        }
        return VM38CD_OK;
    }

    int flag_nargs = -1;
    Vm38cdRetKind flag_ret = VM38CD_RET_W16;
    decode_export_flags(export_flags, &flag_nargs, &flag_ret);
    (void)flag_ret;

    int nargs = (explicit_nargs >= 0) ? explicit_nargs : ((flag_nargs >= 0) ? flag_nargs : 0);
    if (nargs == 0 && callee->lin == 0x54D1Cu && vm->osp >= 3) nargs = 3;
    else if (nargs == 0 && callee->lin == 0x54DCCu && vm->osp >= 1) nargs = 1;
    else if (vm->enable_switch_w && nargs == 0 && callee->lin == 0x1DE04u && vm->osp >= 1) nargs = 1;
    else if (vm->enable_switch_w && nargs == 0 && callee->lin == 0x54B1Eu && vm->osp >= 4) nargs = 4;
    else if (vm->enable_switch_w && nargs == 0 && callee->lin == 0x54AE2u && vm->osp >= 1) nargs = 1;
    else if (vm->enable_switch_w && nargs == 0 && callee->lin == 0x2CC48u && vm->osp >= 1) nargs = 1;
    else if (vm->enable_switch_w && nargs == 0 && callee->lin == 0x1E9FAu && vm->osp >= 3) nargs = 3;
    else if (nargs == 0 && callee->lin == 0x2C966u && vm->osp >= 1) nargs = 1; /* 28FD:3996 */
    else if (nargs == 0 && callee->lin == 0x2C948u && vm->osp >= 1) nargs = 1; /* 28FD:3978 */
    else if (nargs == 0 && callee->lin == 0x2A6C0u && vm->osp >= 2) nargs = 2; /* 28FD:16F0 */
    else if (nargs == 0 && callee->lin == 0x2EFD6u && vm->osp >= 2) nargs = 2; /* 28FD:6006 */
    else if (vm->enable_switch_w && nargs == 0 && callee->lin == 0x2C988u && vm->osp >= 2) nargs = 2;
    else if (nargs == 0 && callee->lin == 0x2CCC2u && vm->osp >= 1) nargs = 1; /* 28FD:3CF2 */
    else if (nargs == 0 && callee->lin == 0x2B8E0u && vm->osp >= 1) nargs = 1; /* 28FD:2910 */
    else if (nargs == 0 && callee->lin == 0x2A6EEu && vm->osp >= 1) nargs = 1; /* 28FD:171E */
    else if (nargs == 0 && callee->lin == 0x2AD58u && vm->osp >= 1) nargs = 1; /* 28FD:1D88 */
    else if (nargs == 0 && callee->lin == 0x17CACu && vm->osp >= 1) nargs = 1; /* 1055:775C */
    else if (nargs == 0 && callee->lin == 0x2C3D6u && vm->osp >= 2) nargs = 2; /* 28FD:3406 */
    else if (nargs == 0 && callee->lin == 0x2CA8Cu && vm->osp >= 1) nargs = 1; /* 28FD:3ABC */
    else if (nargs == 0 && callee->lin == 0x2C97Au && vm->osp >= 1) nargs = 1; /* 28FD:39AA */
    else if (vm->enable_switch_w && nargs == 0 && callee->lin == 0x2CE64u && vm->osp >= 1) nargs = 1;
    else if (vm->enable_switch_w && nargs == 0 && callee->lin == 0x2C9B4u && vm->osp >= 1) nargs = 1;
    else if (nargs == 0 && callee->lin == 0x292F6u && vm->osp >= 1) nargs = 1; /* 28FD:0326 */
    else if (nargs == 0 && callee->lin == 0x2A7C0u && vm->osp >= 1) nargs = 1; /* 28FD:17F0 */
    else if (nargs == 0 && callee->lin == 0x2A6D0u && vm->osp >= 2) nargs = 2; /* 28FD:1700 */
    else if (nargs == 0 && callee->lin == 0x480EAu && vm->osp >= 1) nargs = 1; /* 43B3:45BA */
    else if (nargs == 0 && callee->lin == 0x481FEu && vm->osp >= 1) nargs = 1; /* 43B3:46CE */
    else if (nargs == 0 && callee->lin == 0x48272u && vm->osp >= 1) nargs = 1; /* 43B3:4742 */
    else if (nargs == 0 && callee->lin == 0x48284u && vm->osp >= 1) nargs = 1; /* 43B3:4754 */
    else if (nargs == 0 && callee->lin == 0x483EEu && vm->osp >= 1) nargs = 1; /* 43B3:48BE */
    else if (nargs == 0 && callee->lin == 0x47FA4u && vm->osp >= 1) nargs = 1; /* 43B3:4474 */
    else if (nargs == 0 && callee->lin == 0x16082u && vm->osp >= 1) nargs = 1; /* 1055:5B32 */
    else if (nargs == 0 && callee->lin == 0x3E3D8u && vm->osp >= 1) nargs = 1; /* 3B1A:3238 */
    else if (nargs == 0 && callee->lin == 0x3E34Cu && vm->osp >= 1) nargs = 1; /* 3B1A:31AC */
    else if (nargs == 0 && callee->lin == 0x3E628u && vm->osp >= 1) nargs = 1; /* 3B1A:3488 */
    else if (nargs == 0 && callee->lin == 0x3E3E4u && vm->osp >= 1) nargs = 1; /* 3B1A:3244 */
    else if (nargs == 0 && callee->lin == 0x3E5F8u && vm->osp >= 1) nargs = 1; /* 3B1A:3458 */
    else if (nargs == 0 && callee->lin == 0x3E6A8u && vm->osp >= 1) nargs = 1; /* 3B1A:350C */
    else if (nargs == 0 && callee->lin == 0x1D9BAu && vm->osp >= 1) nargs = 1; /* 18A6:4F5A */
    else if (nargs == 0 && callee->lin == 0x25274u && vm->osp >= 1) nargs = 1; /* 2078:4AF4 */
    else if (nargs == 0 && callee->lin == 0x47FF4u && vm->osp >= 1) nargs = 1; /* 43B3:44C4 */
    else if (nargs == 0 && callee->lin == 0x480CAu && vm->osp >= 1) nargs = 1; /* 43B3:459A */
    else if (nargs == 0 && callee->lin == 0x3EB94u && vm->osp >= 1) nargs = 1; /* 3B1A:39F8 */
    else if (nargs == 0 && callee->lin == 0x3DFD8u && vm->osp >= 2) nargs = 2; /* 3B1A:2E3C */
    else if (nargs == 0 && callee->lin == 0x42122u && vm->osp >= 4) nargs = 4; /* 3B1A:6F86 */
    else if (nargs == 0 && callee->lin == 0x41B0Eu && vm->osp >= 1) nargs = 1; /* 3B1A:6972 */
    else if (nargs == 0 && callee->lin == 0x3EBAEu && vm->osp >= 1) nargs = 1; /* 3B1A:3A12 */
    else if (nargs == 0 && callee->lin == 0x41B76u && vm->osp >= 2) nargs = 2; /* 3B1A:69DA */
    else if (nargs == 0 && callee->lin == 0x41C8Cu && vm->osp >= 3) nargs = 3; /* 3B1A:6AF0 */
    else if (nargs == 0 && callee->lin == 0x42134u && vm->osp >= 1) nargs = 1; /* 3B1A:6F98 */
    else if (nargs == 0 && callee->lin == 0x4E512u && vm->osp >= 1) nargs = 1; /* 4C33:21E6 */
    else if (nargs == 0 && callee->lin == 0x48534u && vm->osp >= 1) nargs = 1; /* 43B3:4A08 */
    else if (nargs == 0 && callee->lin == 0x3ED1Eu && vm->osp >= 5) nargs = 5; /* 3B1A:3B7E (3B82) */
    else if (nargs == 0 && callee->lin == 0x3EBE0u && vm->osp >= 3) nargs = 3; /* 3B1A:3A40 (3A44) */
    else if (nargs == 0 && callee->lin == 0x3E596u && vm->osp >= 7) nargs = 7; /* 3B1A:33F6 (33FA) */
    else if (nargs == 0 && callee->lin == 0x4E720u && vm->osp >= 1) nargs = 1; /* 4C33:23F0 */
    else if (nargs == 0 && callee->lin == 0x52EE0u && vm->osp >= 1) nargs = 1; /* 4C33:6BB0 */
    else if (nargs == 0 && callee->lin == 0x3E358u && vm->osp >= 1) nargs = 1; /* 3B1A:31B8 */
    else if (nargs == 0 && callee->lin == 0x3E726u && vm->osp >= 1) nargs = 1; /* 3B1A:3586 (358A) */
    else if (nargs == 0 && callee->lin == 0x3EADEu && vm->osp >= 5) nargs = 5; /* 3B1A:393E (3942) */
    else if (nargs == 0 && callee->lin == 0x3F1B6u && vm->osp >= 3) nargs = 3; /* 3B1A:4016 (401A) */
    else if (nargs == 0 && callee->lin == 0x3E668u && vm->osp >= 2) nargs = 2; /* 3B1A:34C8 (34CC) */
    else if (nargs == 0 && callee->lin == 0x3E688u && vm->osp >= 2) nargs = 2; /* 3B1A:34E8 (34EC) */
    else if (nargs == 0 && callee->lin == 0x2CE64u && vm->osp >= 1) nargs = 1; /* 28FD:3E94 (3E98) */
    else if (nargs == 0 && callee->lin == 0x2D196u && vm->osp >= 3) nargs = 3; /* 28FD:41C6 (41CA) */
    else if (nargs == 0 && callee->lin == 0x2CE96u && vm->osp >= 3) nargs = 3; /* 28FD:3EC6 (3ECA) */
    else if (nargs == 0 && callee->lin == 0x2DFDAu && vm->osp >= 4) nargs = 4; /* 28FD:500A (500E) */
    else if (nargs == 0 && callee->lin == 0x17D66u && vm->osp >= 2) nargs = 2; /* 1055:7816 (781A) */
    else if (nargs == 0 && callee->lin == 0x2A40Au && vm->osp >= 1) nargs = 1; /* 28FD:143A (143E) */
    else if (nargs == 0 && callee->lin == 0x2A430u && vm->osp >= 1) nargs = 1; /* 28FD:1460 (1464) */
    else if (nargs == 0 && callee->lin == 0x4E528u && vm->osp >= 1) nargs = 1; /* 4C33:21F8 */
    else if (nargs == 0 && callee->lin == 0x17CF4u && vm->osp >= 1) nargs = 1; /* 1055:77A4 (77A8) */
    else if (nargs == 0 && callee->lin == 0x17CD6u && vm->osp >= 2) nargs = 2; /* 1055:7786 (778A) */
    else if (nargs == 0 && callee->lin == 0x16DBAu && vm->osp >= 7) nargs = 7; /* 1055:686A (686E) */
    else if (nargs == 0 && callee->lin == 0x3EDE0u && vm->osp >= 2) nargs = 2; /* 3B1A:3C40 (3C44) */
    else if (nargs == 0 && callee->lin == 0x47EB8u && vm->osp >= 1) nargs = 1; /* 43B3:4388 (438C) */
    else if (nargs == 0 && callee->lin == 0x47EFCu && vm->osp >= 1) nargs = 1; /* 43B3:43CC (43D0) */
    else if (nargs == 0 && callee->lin == 0x4809Eu && vm->osp >= 1) nargs = 1; /* 43B3:456E (4572) */
    else if (nargs == 0 && callee->lin == 0x480BEu && vm->osp >= 1) nargs = 1; /* 43B3:458E (4592) */
    else if (nargs == 0 && callee->lin == 0x48322u && vm->osp >= 1) nargs = 1; /* 43B3:47F2 (47F6) */
    else if (nargs == 0 && callee->lin == 0x48442u && vm->osp >= 1) nargs = 1; /* 43B3:4912 (4916) */
    else if (nargs == 0 && callee->lin == 0x4815Au && vm->osp >= 1) nargs = 1; /* 43B3:462A (462E) */
    else if (nargs == 0 && callee->lin == 0x481DEu && vm->osp >= 1) nargs = 1; /* 43B3:46AE (46B2) */
    else if (nargs == 0 && callee->lin == 0x48484u && vm->osp >= 1) nargs = 1; /* 43B3:4954 (4958) */
    else if (nargs == 0 && callee->lin == 0x3E608u && vm->osp >= 1) nargs = 1; /* 3B1A:3468 (346C) */
    else if (nargs == 0 && callee->lin == 0x1E1B0u && vm->osp >= 1) nargs = 1; /* 18A6:5750 (5754) */
    else if (nargs == 0 && callee->lin == 0x1F086u && vm->osp >= 1) nargs = 1; /* 18A6:6626 (662A) */
    else if (nargs == 0 && callee->lin == 0x2A816u && vm->osp >= 2) nargs = 2; /* 28FD:1846 (184A) */
    else if (nargs == 0 && callee->lin == 0x25148u && vm->osp >= 3) nargs = 3; /* 2078:49C8 (49CC) */
    else if (nargs == 0 && callee->lin == 0x24DE0u && vm->osp >= 1) nargs = 1; /* 2078:4660 (4664) */
    else if (nargs == 0 && callee->lin == 0x29244u && vm->osp >= 1) nargs = 1; /* 28FD:0274 (0278) */
    else if (nargs == 0 && callee->lin == 0x24FC4u && vm->osp >= 1) nargs = 1; /* 2078:4844 (4848) */
    else if (nargs == 0 && callee->lin == 0x24FE2u && vm->osp >= 1) nargs = 1; /* 2078:4862 (4866) */
    else if (nargs == 0 && callee->lin == 0x2ED3Au && vm->osp >= 1) nargs = 1; /* 28FD:5D6A (5D6E) */
    else if (nargs == 0 && callee->lin == 0x2ED4Au && vm->osp >= 1) nargs = 1; /* 28FD:5D7A (5D7E) */
    else if (nargs == 0 && callee->lin == 0x26E84u && vm->osp >= 2) nargs = 2; /* 2078:6704 (6708) */
    else if (nargs == 0 && callee->lin == 0x26F7Cu && vm->osp >= 2) nargs = 2; /* 2078:67FC (6800) */
    else if (nargs == 0 && callee->lin == 0x24F8Eu && vm->osp >= 2) nargs = 2; /* 2078:480E (4812) */
    else if (nargs == 0 && callee->lin == 0x24FF2u && vm->osp >= 3) nargs = 3; /* 2078:4872 (4876) */
    else if (nargs == 0 && callee->lin == 0x2E800u && vm->osp >= 1) nargs = 1; /* 28FD:5830 (5834) */
    else if (nargs == 0 && callee->lin == 0x21ACEu && vm->osp >= 5) nargs = 5; /* 2078:134E (1352) */
    else if (nargs == 0 && callee->lin == 0x21794u && vm->osp >= 5) nargs = 5; /* 2078:1014 (1018) */
    else if (nargs == 0 && callee->lin == 0x20AF0u && vm->osp >= 4) nargs = 4; /* 2078:0370 (0374) */
    /* V86 Batch 41 P-Code nargs overrides */
    else if (nargs == 0 && callee->lin == 0x1C630u && vm->osp >= 4) nargs = 4; /* 18A6:3BD0 */
    else if (nargs == 0 && callee->lin == 0x32E5Cu && vm->osp >= 3) nargs = 3; /* 31CA:11BC */
    else if (nargs == 0 && callee->lin == 0x1C844u && vm->osp >= 1) nargs = 1; /* 18A6:3DE4 */
    else if (nargs == 0 && callee->lin == 0x1C6ECu && vm->osp >= 2) nargs = 2; /* 18A6:3C8C */
    else if (nargs == 0 && callee->lin == 0x1C798u && vm->osp >= 3) nargs = 3; /* 18A6:3D38 */
    else if (nargs == 0 && callee->lin == 0x1C71Eu && vm->osp >= 2) nargs = 2; /* 18A6:3CBE */
    else if (nargs == 0 && callee->lin == 0x26CACu && vm->osp >= 1) nargs = 1; /* 2078:652C (6530) */
    else if (nargs == 0 && callee->lin == 0x22006u && vm->osp >= 2) nargs = 2; /* 2078:1886 (188A) */
    else if (nargs == 0 && callee->lin == 0x2203Au && vm->osp >= 1) nargs = 1; /* 2078:18BA (18BE) */
    else if (nargs == 0 && callee->lin == 0x2208Au && vm->osp >= 1) nargs = 1; /* 2078:190A (190E) */
    else if (nargs == 0 && callee->lin == 0x27826u && vm->osp >= 1) nargs = 1; /* 2078:70A6 (70AA) */
    else if (nargs == 0 && callee->lin == 0x2754Eu && vm->osp >= 1) nargs = 1; /* 2078:6DCE (6DD2) */
    else if (nargs == 0 && callee->lin == 0x253EAu && vm->osp >= 5) nargs = 5; /* 2078:4C6A (4C6E) */
    else if (nargs == 0 && callee->lin == 0x279EAu && vm->osp >= 1) nargs = 1; /* 2078:726A (726E) */
    else if (nargs == 0 && callee->lin == 0x27992u && vm->osp >= 1) nargs = 1; /* 2078:7212 (7216) */
    else if (nargs == 0 && callee->lin == 0x27952u && vm->osp >= 1) nargs = 1; /* 2078:71D2 (71D6) */
    else if (nargs == 0 && callee->lin == 0x27972u && vm->osp >= 3) nargs = 3; /* 2078:71F2 (71F6) */
    else if (nargs == 0 && callee->lin == 0x279B4u && vm->osp >= 1) nargs = 1; /* 2078:7234 (7238) */
    else if (nargs == 0 && callee->lin == 0x2E738u && vm->osp >= 1) nargs = 1; /* 28FD:5768 (576C) */
    else if (nargs == 0 && callee->lin == 0x21CECu && vm->osp >= 2) nargs = 2; /* 2078:156C (1570) */
    else if (nargs == 0 && callee->lin == 0x250D4u && vm->osp >= 2) nargs = 2; /* 2078:4954 (4958) */
    else if (nargs == 0 && callee->lin == 0x27F4Cu && vm->osp >= 1) nargs = 1; /* 2078:77CC (77D0) */
    else if (nargs == 0 && callee->lin == 0x24F0Eu && vm->osp >= 1) nargs = 1; /* 2078:478E (4792) */
    else if (nargs == 0 && callee->lin == 0x25BDEu && vm->osp >= 1) nargs = 1; /* 2078:545E (5462) */
    /* V68 Batch 23 Wave C callees */
    else if (nargs == 0 && callee->lin == 0x16B68u && vm->osp >= 2) nargs = 2; /* 1055:6618 (661C) */
    else if (nargs == 0 && callee->lin == 0x20A16u && vm->osp >= 3) nargs = 3; /* 2078:0296 (029A) */
    else if (nargs == 0 && callee->lin == 0x20A50u && vm->osp >= 1) nargs = 1; /* 2078:02D0 (02D4) */
    else if (nargs == 0 && callee->lin == 0x20AA8u && vm->osp >= 1) nargs = 1; /* 2078:0328 (032C) */
    else if (nargs == 0 && callee->lin == 0x2504Eu && vm->osp >= 3) nargs = 3; /* 2078:48CE (48D2) */
    else if (nargs == 0 && callee->lin == 0x25096u && vm->osp >= 2) nargs = 2; /* 2078:4916 (491A) */
    else if (nargs == 0 && callee->lin == 0x257BAu && vm->osp >= 2) nargs = 2; /* 2078:503A (503E) */
    else if (nargs == 0 && callee->lin == 0x25C08u && vm->osp >= 1) nargs = 1; /* 2078:5488 (548C) */
    else if (nargs == 0 && callee->lin == 0x25C86u && vm->osp >= 1) nargs = 1; /* 2078:5506 (550A) */
    /* V69 Batch 24 callees (mod20 & mod21) */
    else if (nargs == 0 && callee->lin == 0x12254u && vm->osp >= 1) nargs = 1; /* 1055:1D04 */
    else if (nargs == 0 && callee->lin == 0x1257Au && vm->osp >= 1) nargs = 1; /* 1055:202A */
    else if (nargs == 0 && callee->lin == 0x12750u && vm->osp >= 1) nargs = 1; /* 1055:2200 */
    else if (nargs == 0 && callee->lin == 0x16004u && vm->osp >= 1) nargs = 1; /* 1055:5AB4 */
    else if (nargs == 0 && callee->lin == 0x198C6u && vm->osp >= 1) nargs = 1; /* 18A6:0E66 */
    else if (nargs == 0 && callee->lin == 0x19B5Cu && vm->osp >= 1) nargs = 1; /* 18A6:10FC */
    else if (nargs == 0 && callee->lin == 0x19D24u && vm->osp >= 1) nargs = 1; /* 18A6:12C4 */
    else if (nargs == 0 && callee->lin == 0x36CD2u && vm->osp >= 2) nargs = 2; /* 31CA:5032 */
    else if (nargs == 0 && callee->lin == 0x3B5F6u && vm->osp >= 1) nargs = 1; /* 3B1A:0456 */
    else if (nargs == 0 && callee->lin == 0x3E3CAu && vm->osp >= 1) nargs = 1; /* 3B1A:322A */
    else if (nargs == 0 && callee->lin == 0x3E3F0u && vm->osp >= 1) nargs = 1; /* 3B1A:3250 */
    else if (nargs == 0 && callee->lin == 0x3E47Au && vm->osp >= 1) nargs = 1; /* 3B1A:32DA */
    else if (nargs == 0 && callee->lin == 0x3ED88u && vm->osp >= 1) nargs = 1; /* 3B1A:3BE8 */
    else if (nargs == 0 && callee->lin == 0x3ED94u && vm->osp >= 1) nargs = 1; /* 3B1A:3BF4 */
    else if (nargs == 0 && callee->lin == 0x3EE14u && vm->osp >= 1) nargs = 1; /* 3B1A:3C74 */
    else if (nargs == 0 && callee->lin == 0x3EE20u && vm->osp >= 1) nargs = 1; /* 3B1A:3C80 */
    else if (nargs == 0 && callee->lin == 0x3EEB6u && vm->osp >= 1) nargs = 1; /* 3B1A:3D16 */
    else if (nargs == 0 && callee->lin == 0x487D6u && vm->osp >= 1) nargs = 1; /* 43B3:4CA6 */
    else if (nargs == 0 && callee->lin == 0x3EBC8u && vm->osp >= 1) nargs = 1; /* 3B1A:3A28 */
    else if (nargs == 0 && callee->lin == 0x3EE54u && vm->osp >= 1) nargs = 1; /* 3B1A:3CB4 */
    else if (nargs == 0 && callee->lin == 0x3EEF6u && vm->osp >= 1) nargs = 1; /* 3B1A:3D56 */
    else if (nargs == 0 && callee->lin == 0x3EEEAu && vm->osp >= 1) nargs = 1; /* 3B1A:3D4A */
    else if (nargs == 0 && callee->lin == 0x3E3AAu && vm->osp >= 1) nargs = 1; /* 3B1A:320A */
    /* V70 Batch 25 Wave A callees (mod17..mod19) */
    else if (nargs == 0 && callee->lin == 0x1B4AEu && vm->osp >= 1) nargs = 1; /* 18A6:2A4E */
    else if (nargs == 0 && callee->lin == 0x1B4BCu && vm->osp >= 2) nargs = 2; /* 18A6:2A5C */
    else if (nargs == 0 && callee->lin == 0x1B556u && vm->osp >= 1) nargs = 1; /* 18A6:2AF6 */
    else if (nargs == 0 && callee->lin == 0x2CED4u && vm->osp >= 1) nargs = 1; /* 28FD:3F04 */
    else if (nargs == 0 && callee->lin == 0x306E6u && vm->osp >= 3) nargs = 3; /* 28FD:7716 */
    else if (nargs == 0 && callee->lin == 0x31E62u && vm->osp >= 2) nargs = 2; /* 31CA:01C2 */
    else if (nargs == 0 && callee->lin == 0x32044u && vm->osp >= 3) nargs = 3; /* 31CA:03A4 */
    else if (nargs == 0 && callee->lin == 0x324DEu && vm->osp >= 2) nargs = 2; /* 31CA:083E */
    else if (nargs == 0 && callee->lin == 0x32BCEu && vm->osp >= 4) nargs = 4; /* 31CA:0F2E */
    else if (nargs == 0 && callee->lin == 0x33DB6u && vm->osp >= 1) nargs = 1; /* 31CA:2116 */
    else if (nargs == 0 && callee->lin == 0x33E3Eu && vm->osp >= 4) nargs = 4; /* 31CA:219E */
    else if (nargs == 0 && callee->lin == 0x340D0u && vm->osp >= 2) nargs = 2; /* 31CA:2430 */
    else if (nargs == 0 && callee->lin == 0x34626u && vm->osp >= 3) nargs = 3; /* 31CA:2986 */
    else if (nargs == 0 && callee->lin == 0x34660u && vm->osp >= 4) nargs = 4; /* 31CA:29C0 */
    else if (nargs == 0 && callee->lin == 0x3471Au && vm->osp >= 3) nargs = 3; /* 31CA:2A7A */
    else if (nargs == 0 && callee->lin == 0x34B4Cu && vm->osp >= 4) nargs = 4; /* 31CA:2EAC */
    else if (nargs == 0 && callee->lin == 0x34BC8u && vm->osp >= 5) nargs = 5; /* 31CA:2F28 */
    else if (nargs == 0 && callee->lin == 0x34CF8u && vm->osp >= 2) nargs = 2; /* 31CA:3058 */
    else if (nargs == 0 && callee->lin == 0x34D50u && vm->osp >= 3) nargs = 3; /* 31CA:30B0 */
    else if (nargs == 0 && callee->lin == 0x34EB8u && vm->osp >= 2) nargs = 2; /* 31CA:3218 */
    else if (nargs == 0 && callee->lin == 0x3512Au && vm->osp >= 2) nargs = 2; /* 31CA:348A */
    else if (nargs == 0 && callee->lin == 0x35320u && vm->osp >= 1) nargs = 1; /* 31CA:3680 */
    else if (nargs == 0 && callee->lin == 0x549F2u && vm->osp >= 4) nargs = 4; /* 544F:0502 */
    else if (nargs == 0 && callee->lin == 0x55074u && vm->osp >= 2) nargs = 2; /* 544F:0B84 */
    /* V70 Batch 25 Wave B callees (mod18..mod19) */
    else if (nargs == 0 && callee->lin == 0x32352u && vm->osp >= 2) nargs = 2; /* 31CA:06B2 */
    else if (nargs == 0 && callee->lin == 0x34DFEu && vm->osp >= 2) nargs = 2; /* 31CA:315E */
    else if (nargs == 0 && callee->lin == 0x3B218u && vm->osp >= 3) nargs = 3; /* 3B1A:0078 */
    else if (nargs == 0 && callee->lin == 0x41F3Eu && vm->osp >= 3) nargs = 3; /* 3B1A:6D9E */
    else if (nargs == 0 && callee->lin == 0x41F10u && vm->osp >= 2) nargs = 2; /* 3B1A:6D70 */
    else if (nargs == 0 && callee->lin == 0x361F4u && vm->osp >= 3) nargs = 3; /* 31CA:4554 */
    else if (nargs == 0 && callee->lin == 0x33DF0u && vm->osp >= 2) nargs = 2; /* 31CA:2150 */
    else if (nargs == 0 && callee->lin == 0x34C6Au && vm->osp >= 3) nargs = 3; /* 31CA:2FCA */
    else if (nargs == 0 && callee->lin == 0x34D1Au && vm->osp >= 3) nargs = 3; /* 31CA:307E */
    else if (nargs == 0 && callee->lin == 0x34D34u && vm->osp >= 3) nargs = 3; /* 31CA:3098 */
    else if (nargs == 0 && callee->lin == 0x34DDEu && vm->osp >= 1) nargs = 1; /* 31CA:313E */
    else if (nargs == 0 && callee->lin == 0x35B4Eu && vm->osp >= 2) nargs = 2; /* 31CA:3EAE */
    else if (nargs == 0 && callee->lin == 0x2E2EAu && vm->osp >= 1) nargs = 1; /* 28FD:531A */
    else if (nargs == 0 && callee->lin == 0x2D0F6u && vm->osp >= 1) nargs = 1; /* 28FD:4126 */
    else if (nargs == 0 && callee->lin == 0x2CF76u && vm->osp >= 1) nargs = 1; /* 28FD:3FA6 */
    else if (nargs == 0 && callee->lin == 0x21880u && vm->osp >= 1) nargs = 1; /* 2078:1100 */
    else if (nargs == 0 && callee->lin == 0x32A1Eu && vm->osp >= 1) nargs = 1; /* 31CA:0D7E */
    else if (nargs == 0 && callee->lin == 0x1B53Au && vm->osp >= 1) nargs = 1; /* 18A6:2ADA */
    else if (nargs == 0 && callee->lin == 0x3287Eu && vm->osp >= 4) nargs = 4; /* 31CA:0BDE */
    else if (nargs == 0 && callee->lin == 0x32FEEu && vm->osp >= 3) nargs = 3; /* 31CA:134E */
    else if (nargs == 0 && callee->lin == 0x32E06u && vm->osp >= 1) nargs = 1; /* 31CA:1166 */
    /* V70 Batch 25 Wave C callees (mod17..mod19) */
    else if (nargs == 0 && callee->lin == 0x2ED2Cu && vm->osp >= 1) nargs = 1; /* 28FD:5D5C */
    else if (nargs == 0 && callee->lin == 0x307CCu && vm->osp >= 5) nargs = 5; /* 28FD:77FC */
    else if (nargs == 0 && callee->lin == 0x2ED58u && vm->osp >= 1) nargs = 1; /* 28FD:5D88 */
    else if (nargs == 0 && callee->lin == 0x326C2u && vm->osp >= 3) nargs = 3; /* 31CA:0A22 */
    else if (nargs == 0 && callee->lin == 0x336EEu && vm->osp >= 4) nargs = 4; /* 31CA:1A4E */
    else if (nargs == 0 && callee->lin == 0x34AEAu && vm->osp >= 1) nargs = 1; /* 31CA:2E4A */
    else if (nargs == 0 && callee->lin == 0x34B08u && vm->osp >= 1) nargs = 1; /* 31CA:2E68 */
    else if (nargs == 0 && callee->lin == 0x25F08u && vm->osp >= 3) nargs = 3; /* 2078:5788 (578C) */
    else if (nargs == 0 && callee->lin == 0x27C96u && vm->osp >= 1) nargs = 1; /* 2078:7516 (751A) */
    else if (nargs == 0 && callee->lin == 0x2CD4Eu && vm->osp >= 4) nargs = 4; /* 28FD:3D7E (3D82) */
    else if (nargs == 0 && callee->lin == 0x2CE80u && vm->osp >= 3) nargs = 3; /* 28FD:3EB0 (3EB4) */
    else if (nargs == 0 && callee->lin == 0x3067Au && vm->osp >= 4) nargs = 4; /* 28FD:76AA (76AE) */
    else if (nargs == 0 && callee->lin == 0x3B37Au && vm->osp >= 2) nargs = 2; /* 3B1A:01DA (01DE) */
    else if (nargs == 0 && callee->lin == 0x3B40Au && vm->osp >= 2) nargs = 2; /* 3B1A:026A (026E) */
    else if (nargs == 0 && callee->lin == 0x3B5E2u && vm->osp >= 2) nargs = 2; /* 3B1A:0442 (0446) */
    else if (nargs == 0 && callee->lin == 0x2CA4Cu && vm->osp >= 1) nargs = 1; /* 28FD:3A7C (3A80) */
    else if (nargs == 0 && callee->lin == 0x2C8EEu && vm->osp >= 1) nargs = 1; /* 28FD:391E (3922) */
    else if (nargs == 0 && callee->lin == 0x2C9B0u && vm->osp >= 1) nargs = 1; /* 28FD:39E0 (39E4) */
    else if (nargs == 0 && callee->lin == 0x3E5B4u && vm->osp >= 1) nargs = 1; /* 3B1A:3414 (3418) */
    else if (nargs == 0 && callee->lin == 0x2A67Eu && vm->osp >= 2) nargs = 2; /* 28FD:16AE (16B2) */
    else if (nargs == 0 && callee->lin == 0x2AA88u && vm->osp >= 1) nargs = 1; /* 28FD:1AB8 (1ABC) */
    else if (nargs == 0 && callee->lin == 0x29D04u && vm->osp >= 3) nargs = 3; /* 28FD:0D34 (0D38) */
    else if (nargs == 0 && callee->lin == 0x29D3Cu && vm->osp >= 1) nargs = 1; /* 28FD:0D6C (0D70) */
    else if (nargs == 0 && callee->lin == 0x29908u && vm->osp >= 2) nargs = 2; /* 28FD:0938 (093C) */
    else if (nargs == 0 && callee->lin == 0x29784u && vm->osp >= 2) nargs = 2; /* 28FD:07B4 (07B8) */
    else if (nargs == 0 && callee->lin == 0x29CE6u && vm->osp >= 1) nargs = 1; /* 28FD:0D16 (0D1A) */
    else if (nargs == 0 && callee->lin == 0x29620u && vm->osp >= 1) nargs = 1; /* 28FD:0650 (0654) */
    else if (nargs == 0 && callee->lin == 0x299F4u && vm->osp >= 1) nargs = 1; /* 28FD:0A24 (0A28) */
    else if (nargs == 0 && callee->lin == 0x29B5Eu && vm->osp >= 3) nargs = 3; /* 28FD:0B8E (0B92) */
    else if (nargs == 0 && callee->lin == 0x29BF2u && vm->osp >= 1) nargs = 1; /* 28FD:0C22 (0C26) */
    else if (nargs == 0 && callee->lin == 0x2549Au && vm->osp >= 1) nargs = 1; /* 2078:4D1A (4D1E) */
    else if (nargs == 0 && callee->lin == 0x25816u && vm->osp >= 1) nargs = 1; /* 2078:5096 (509A) */
    else if (nargs == 0 && callee->lin == 0x25AACu && vm->osp >= 1) nargs = 1; /* 2078:532C (5330) */
    else if (nargs == 0 && callee->lin == 0x2B5BAu && vm->osp >= 1) nargs = 1; /* 28FD:25EA (25EE) */
    else if (nargs == 0 && callee->lin == 0x2B7EEu && vm->osp >= 1) nargs = 1; /* 28FD:281E (2822) */
    else if (nargs == 0 && callee->lin == 0x164DAu && vm->osp >= 1) nargs = 1; /* 1055:5F8A (5F8E) */
    else if (nargs == 0 && callee->lin == 0x16F78u && vm->osp >= 1) nargs = 1; /* 1055:6A28 (6A2C) */
    else if (nargs == 0 && callee->lin == 0x12ECEu && vm->osp >= 1) nargs = 1; /* 1055:297E (2982) */
    else if (nargs == 0 && callee->lin == 0x3E99Cu && vm->osp >= 1) nargs = 1; /* 3B1A:37FC (3800) */
    else if (nargs == 0 && callee->lin == 0x3EBD4u && vm->osp >= 1) nargs = 1; /* 3B1A:3A34 (3A38) */
    else if (nargs == 0 && callee->lin == 0x3EDC8u && vm->osp >= 1) nargs = 1; /* 3B1A:3C28 (3C2C) */
    else if (nargs == 0 && callee->lin == 0x3EDD4u && vm->osp >= 1) nargs = 1; /* 3B1A:3C34 (3C38) */
    else if (nargs == 0 && callee->lin == 0x3EE60u && vm->osp >= 1) nargs = 1; /* 3B1A:3CC0 (3CC4) */
    else if (nargs == 0 && callee->lin == 0x129A8u && vm->osp >= 1) nargs = 1; /* 1055:2458 (245C) */
    else if (nargs == 0 && callee->lin == 0x3E486u && vm->osp >= 1) nargs = 1; /* 3B1A:32E6 (32EA) */
    else if (nargs == 0 && callee->lin == 0x3E492u && vm->osp >= 1) nargs = 1; /* 3B1A:32F2 (32F6) */
    else if (nargs == 0 && callee->lin == 0x3E732u && vm->osp >= 1) nargs = 1; /* 3B1A:3592 (3596) */
    else if (nargs == 0 && callee->lin == 0x3E57Eu && vm->osp >= 1) nargs = 1; /* 3B1A:33DE (33E2) */
    else if (nargs == 0 && callee->lin == 0x3EEAAu && vm->osp >= 1) nargs = 1; /* 3B1A:3D0A (3D0E) */
    else if (nargs == 0 && callee->lin == 0x41934u && vm->osp >= 1) nargs = 1; /* 3B1A:6794 (6798) */
    else if (nargs == 0 && callee->lin == 0x19136u && vm->osp >= 1) nargs = 1; /* 18A6:06D6 (06DA) */
    else if (nargs == 0 && callee->lin == 0x192B6u && vm->osp >= 1) nargs = 1; /* 18A6:0856 (085A) */
    else if (nargs == 0 && callee->lin == 0x1956Cu && vm->osp >= 1) nargs = 1; /* 18A6:0B0C (0B10) */
    else if (nargs == 0 && callee->lin == 0x164FEu && vm->osp >= 9) nargs = 9; /* 1055:5FAE (5FB2) */
    else if (callee->lin == 0x1B396u && vm->osp >= 3) nargs = 3; /* 18A6:2936 (293A) */
    else if (nargs == 0 && callee->lin == 0x3E1DEu && vm->depth > 0 && vm->frames[vm->depth - 1].fn->lin == 0x1D954u && vm->osp >= 9) nargs = 9; /* 3B1A:303E (3042) */
    if (nargs > 16) nargs = 16;
    if (nargs > vm->osp) nargs = vm->osp;

    uint16_t args[16];
    for (int i = 0; i < nargs; i++) {
        Vm38cdStatus st = pop_w(vm, &args[i]);
        if (st != VM38CD_OK) return st;
    }
    if (vm->trace) {
        printf("  [PC ] %04X:%04X (0x%05X) exp=%d flg=0x%04X nargs=%d osp=%d top=(",
               (unsigned)callee->seg, (unsigned)callee->off, (unsigned)callee->lin,
               explicit_nargs, (unsigned)export_flags, nargs, vm->osp);
        int show = (vm->osp > 4) ? 4 : vm->osp;
        for (int ti = 0; ti < show; ti++) printf("%s0x%04X", ti ? "," : "", (unsigned)vm->ostk[vm->osp - 1 - ti]);
        printf(")\n");
    }
    return push_pcode_frame(vm, callee, args, (uint8_t)nargs);
}

static Vm38cdStatus resolve_and_call_far(Vm38cd *vm, const Vm38cdFunc *fn, uint8_t idx, int explicit_nargs) {
    const Vm38cdModule *mod = &vm->modules[fn->mod_index];
    uint32_t entry_lin = mod->seg_base + (uint32_t)mod->hdr_off + 8u + (uint32_t)idx * 4u;
    if (entry_lin + 4u > VM38CD_RAM_SIZE) return VM38CD_ERR_MEM_OOB;
    uint16_t code_off = rd_le16(vm->ram + entry_lin);
    uint16_t flags = rd_le16(vm->ram + entry_lin + 2);
    return dispatch_call_target(vm, mod->seg, code_off, explicit_nargs, flags);
}

static Vm38cdStatus resolve_and_call_near(Vm38cd *vm, const Vm38cdFunc *fn, uint8_t slot, int explicit_nargs) {
    const Vm38cdModule *mod = &vm->modules[fn->mod_index];
    uint32_t meta_lin = mod->seg_base + (uint32_t)mod->meta_off;
    uint32_t slot_lin = meta_lin - 2u - (uint32_t)slot * 2u;
    if (slot_lin + 2u > VM38CD_RAM_SIZE) return VM38CD_ERR_MEM_OOB;

    uint16_t w = rd_le16(vm->ram + slot_lin);
    uint8_t mod_id = (uint8_t)(w & 0xFFu);
    uint8_t func_id = (uint8_t)(w >> 8);

    uint32_t xmod_lin = VM38CD_VM_LIN + 0x1ECAu + (uint32_t)mod_id * 4u;
    if (xmod_lin + 4u > VM38CD_RAM_SIZE) return VM38CD_ERR_MEM_OOB;

    uint16_t tgt_hdr_off = rd_le16(vm->ram + xmod_lin);
    uint16_t tgt_seg = rd_le16(vm->ram + xmod_lin + 2);
    uint32_t tgt_hdr_lin = (uint32_t)tgt_seg * 16u + (uint32_t)tgt_hdr_off;
    if (tgt_hdr_lin + 8u > VM38CD_RAM_SIZE) return VM38CD_ERR_MEM_OOB;

    uint16_t kind = rd_le16(vm->ram + tgt_hdr_lin + 6);
    if (kind == 0xFFFFu) {
        uint32_t ent = tgt_hdr_lin + 8u + (uint32_t)func_id * 6u;
        if (ent + 6u > VM38CD_RAM_SIZE) return VM38CD_ERR_MEM_OOB;
        uint16_t flags = rd_le16(vm->ram + ent);
        uint16_t n_ip = rd_le16(vm->ram + ent + 2);
        uint16_t n_cs = rd_le16(vm->ram + ent + 4);
        return dispatch_call_target(vm, n_cs, n_ip, explicit_nargs, flags);
    } else {
        uint32_t ent = tgt_hdr_lin + 8u + (uint32_t)func_id * 4u;
        if (ent + 4u > VM38CD_RAM_SIZE) return VM38CD_ERR_MEM_OOB;
        uint16_t code_off = rd_le16(vm->ram + ent);
        uint16_t flags = rd_le16(vm->ram + ent + 2);
        return dispatch_call_target(vm, tgt_seg, code_off, explicit_nargs, flags);
    }
}

/* ============================================================================
 * 4. Condition Evaluation Helper
 * ============================================================================ */

typedef enum {
    COND_EQ,
    COND_NE,
    COND_LT,
    COND_LE,
    COND_GT,
    COND_GE
} CondKind;

static Vm38cdStatus eval_cond(Vm38cd *vm, CondKind kind, bool *out_taken) {
    int32_t a, b;
    bool is_unsigned = false;

    if (vm->cmp_valid) {
        a = vm->cmp_a;
        b = vm->cmp_b;
        is_unsigned = vm->cmp_unsigned;
        vm->cmp_valid = false;
    } else {
        uint16_t wb = 0, wa = 0;
        Vm38cdStatus st = pop_w(vm, &wb);
        if (st != VM38CD_OK) return st;
        st = pop_w(vm, &wa);
        if (st != VM38CD_OK) return st;
        a = (int32_t)(int16_t)wa;
        b = (int32_t)(int16_t)wb;
    }

    if (is_unsigned) {
        uint32_t ua = (uint32_t)a;
        uint32_t ub = (uint32_t)b;
        switch (kind) {
            case COND_EQ: *out_taken = (ua == ub); break;
            case COND_NE: *out_taken = (ua != ub); break;
            case COND_LT: *out_taken = (ua <  ub); break;
            case COND_LE: *out_taken = (ua <= ub); break;
            case COND_GT: *out_taken = (ua >  ub); break;
            case COND_GE: *out_taken = (ua >= ub); break;
        }
    } else {
        switch (kind) {
            case COND_EQ: *out_taken = (a == b); break;
            case COND_NE: *out_taken = (a != b); break;
            case COND_LT: *out_taken = (a <  b); break;
            case COND_LE: *out_taken = (a <= b); break;
            case COND_GT: *out_taken = (a >  b); break;
            case COND_GE: *out_taken = (a >= b); break;
        }
    }
    return VM38CD_OK;
}

/* ============================================================================
 * 5. Extended 0xE6 Instruction Executor
 * ============================================================================ */

static Vm38cdStatus exec_ext_e6(Vm38cd *vm, Vm38cdFrame *fr, uint8_t sub, uint32_t *ip_io) {
    const Vm38cdFunc *fn = fr->fn;
    const Vm38cdModule *mod = &vm->modules[fn->mod_index];
    uint32_t p = *ip_io;
    Vm38cdStatus st = VM38CD_OK;
    uint16_t w1 = 0, w2 = 0, w3 = 0;
    uint32_t l1 = 0, l2 = 0;

    switch (sub) {
        case 0x00: /* NOP */
            break;
        case 0x01: /* XOR_W */
            if ((st = pop_w(vm, &w2)) != VM38CD_OK || (st = pop_w(vm, &w1)) != VM38CD_OK) return st;
            st = push_w(vm, (uint16_t)(w1 ^ w2));
            break;
        case 0x02: { /* 38CD:0D2E: PUSH_STRUCT_W (pop src, push N words from SS:[src + 2*(N-1)] down to SS:[src]) */
            uint8_t nwords = vm->ram[p++];
            if ((st = pop_w(vm, &w1)) != VM38CD_OK) return st;
            for (int k = (int)nwords - 1; k >= 0; k--) {
                uint16_t v = vm38cd_rd16(vm, vm->ss, (uint16_t)(w1 + (uint16_t)k * 2u));
                if ((st = push_w(vm, v)) != VM38CD_OK) return st;
            }
            break;
        }
        case 0x04: /* MUL_L */
            if ((st = pop_l(vm, &l2)) != VM38CD_OK || (st = pop_l(vm, &l1)) != VM38CD_OK) return st;
            st = push_l(vm, (uint32_t)((int32_t)l1 * (int32_t)l2));
            break;
        case 0x05: /* DIV_L */
            if ((st = pop_l(vm, &l2)) != VM38CD_OK || (st = pop_l(vm, &l1)) != VM38CD_OK) return st;
            if (l2 == 0) return VM38CD_ERR_DIV_ZERO;
            st = push_l(vm, (uint32_t)((int32_t)l1 / (int32_t)l2));
            break;
        case 0x06: /* SAR_W */
            if ((st = pop_w(vm, &w2)) != VM38CD_OK || (st = pop_w(vm, &w1)) != VM38CD_OK) return st;
            st = push_w(vm, (uint16_t)((int16_t)w1 >> (w2 & 15u)));
            break;
        case 0x07: /* LDW_TMP */
            st = push_w(vm, (uint16_t)(vm->tmp & 0xFFFFu));
            break;
            case 0x4E:
        case 0x52: { /* 38CD:064B/0648: INDIRECT_FAR_CALL_VOID (0x4E) / _W16 (0x52) */
            uint8_t arg_bytes = vm->ram[p++];
            uint16_t f_off = 0u, f_seg = 0u;
            if ((st = pop_w(vm, &f_seg)) != VM38CD_OK || (st = pop_w(vm, &f_off)) != VM38CD_OK) return st;
            int nargs = (int)(arg_bytes >> 1);
            uint16_t fl = (sub == 0x52u) ? 0x001Au : 0x000Eu;
            if (f_seg != 0u || f_off != 0u) {
                st = dispatch_call_target(vm, f_seg, f_off, nargs, fl);
            } else {
                for (int k = 0; k < nargs && vm->osp > 0; k++) {
                    uint16_t dummy = 0u;
                    (void)pop_w(vm, &dummy);
                }
                if (sub == 0x52u) st = push_w(vm, 0u);
            }
            break;
        }
        case 0x80: { /* 38CD:1102: ADD_L_I16 (local_w += imm16; tmp = old) */
            int loc = ((int)vm->ram[p++] - 256) * 2;
            uint16_t imm = rd_le16(vm->ram + p);
            p += 2u;
            uint16_t addr = (uint16_t)((int)vm->bp + loc);
            uint16_t old_v = vm38cd_rd16(vm, vm->ss, addr);
            vm->tmp = old_v;
            vm38cd_wr16(vm, vm->ss, addr, (uint16_t)(old_v + imm));
            break;
        }
    case 0x18: /* LDL_NEAR_IDX: pop idx, pop base; push_l(rd32(ds, base + idx*2)) */
            if ((st = pop_w(vm, &w2)) != VM38CD_OK || (st = pop_w(vm, &w1)) != VM38CD_OK) return st;
            st = push_l(vm, vm38cd_rd32(vm, vm->ds, (uint16_t)(w1 + w2 * 2u)));
            break;
        case 0x08: /* DUP_L */
            if (vm->osp < 2) return VM38CD_ERR_STACK_UNDERFLOW;
            l1 = ((uint32_t)vm->ostk[vm->osp - 1] << 16) | vm->ostk[vm->osp - 2];
            st = push_l(vm, l1);
            break;
        case 0x0A: /* IMUL_WL */
            if ((st = pop_w(vm, &w2)) != VM38CD_OK || (st = pop_w(vm, &w1)) != VM38CD_OK) return st;
            st = push_l(vm, (uint32_t)((int32_t)(int16_t)w1 * (int32_t)(int16_t)w2));
            break;
        case 0x0B: /* IDIV_LW */
            if ((st = pop_w(vm, &w2)) != VM38CD_OK || (st = pop_l(vm, &l1)) != VM38CD_OK) return st;
            if (w2 == 0) return VM38CD_ERR_DIV_ZERO;
            st = push_w(vm, (uint16_t)((int32_t)l1 / (int32_t)(int16_t)w2));
            break;
        case 0x10: { /* STB_FAR_FLD +u8 */
            uint8_t fld = vm->ram[p++];
            uint16_t base = 0, seg = 0, val = 0;
            if ((st = pop_w(vm, &base)) != VM38CD_OK || (st = pop_w(vm, &seg)) != VM38CD_OK ||
                (st = pop_w(vm, &val)) != VM38CD_OK) return st;
            vm38cd_wr8(vm, seg, (uint16_t)(base + fld), (uint8_t)(val & 0xFFu));
            break;
        }
        case 0x12: { /* STL_FAR_FLD +(u8*2) */
            uint16_t fld = (uint16_t)vm->ram[p++] * 2u;
            uint16_t base = 0, seg = 0;
            if ((st = pop_w(vm, &base)) != VM38CD_OK || (st = pop_w(vm, &seg)) != VM38CD_OK ||
                (st = pop_l(vm, &l1)) != VM38CD_OK) return st;
            vm38cd_wr32(vm, seg, (uint16_t)(base + fld), l1);
            break;
        }
        case 0x13: { /* STB_FLD +u8 */
            uint8_t fld = vm->ram[p++];
            uint16_t base = 0, val = 0;
            if ((st = pop_w(vm, &base)) != VM38CD_OK || (st = pop_w(vm, &val)) != VM38CD_OK) return st;
            vm38cd_wr8(vm, vm->ds, (uint16_t)(base + fld), (uint8_t)(val & 0xFFu));
            break;
        }
        case 0x15: { /* STL_FLD +(u8*2) */
            uint16_t fld = (uint16_t)vm->ram[p++] * 2u;
            uint16_t base = 0;
            if ((st = pop_w(vm, &base)) != VM38CD_OK || (st = pop_l(vm, &l1)) != VM38CD_OK) return st;
            vm38cd_wr32(vm, vm->ds, (uint16_t)(base + fld), l1);
            break;
        }
        case 0x1A: { /* LDL_FLD +(u8*2) */
            uint16_t fld = (uint16_t)vm->ram[p++] * 2u;
            uint16_t base = 0;
            if ((st = pop_w(vm, &base)) != VM38CD_OK) return st;
            st = push_l(vm, vm38cd_rd32(vm, vm->ds, (uint16_t)(base + fld)));
            break;
        }
        case 0x1B: /* CMP_U32 */
            if ((st = pop_l(vm, &l2)) != VM38CD_OK || (st = pop_l(vm, &l1)) != VM38CD_OK) return st;
            vm->cmp_a = (int32_t)l1;
            vm->cmp_b = (int32_t)l2;
            vm->cmp_unsigned = true;
            vm->cmp_valid = true;
            break;
        case 0x29: /* PUSH_TMP_L */
            st = push_l(vm, vm->tmp);
            break;
        case 0x2A: /* LDW_TMP_FAR */
            st = push_w(vm, vm38cd_rd16(vm, vm->tmp_seg, (uint16_t)(vm->tmp & 0xFFFFu)));
            break;
        case 0x2B: /* STW_TMP_FAR */
            if ((st = pop_w(vm, &w1)) != VM38CD_OK) return st;
            vm38cd_wr16(vm, vm->tmp_seg, (uint16_t)(vm->tmp & 0xFFFFu), w1);
            break;
        case 0x2C: /* LDB_TMP_FAR */
            st = push_w(vm, vm38cd_rd8(vm, vm->tmp_seg, (uint16_t)(vm->tmp & 0xFFFFu)));
            break;
        case 0x2D: /* STB_TMP_FAR */
            if ((st = pop_w(vm, &w1)) != VM38CD_OK) return st;
            vm38cd_wr8(vm, vm->tmp_seg, (uint16_t)(vm->tmp & 0xFFFFu), (uint8_t)(w1 & 0xFFu));
            break;
        case 0x30: /* LDB_FAR_IDX */
            if ((st = pop_w(vm, &w2)) != VM38CD_OK || (st = pop_w(vm, &w1)) != VM38CD_OK ||
                (st = pop_w(vm, &w3)) != VM38CD_OK) return st;
            st = push_w(vm, vm38cd_rd8(vm, w3, (uint16_t)(w1 + w2)));
            break;
        case 0x31: { /* STB_FAR_IDX */
            uint16_t val = 0;
            if ((st = pop_w(vm, &w2)) != VM38CD_OK || (st = pop_w(vm, &w1)) != VM38CD_OK ||
                (st = pop_w(vm, &w3)) != VM38CD_OK || (st = pop_w(vm, &val)) != VM38CD_OK) return st;
            vm38cd_wr8(vm, w3, (uint16_t)(w1 + w2), (uint8_t)(val & 0xFFu));
            break;
        }
        case 0x32: /* LDW_FAR_IDX */
            if ((st = pop_w(vm, &w2)) != VM38CD_OK || (st = pop_w(vm, &w1)) != VM38CD_OK ||
                (st = pop_w(vm, &w3)) != VM38CD_OK) return st;
            st = push_w(vm, vm38cd_rd16(vm, w3, (uint16_t)(w1 + w2 * 2u)));
            break;
        case 0x33:
        case 0x73:
        case 0xA4: /* PUSH_L imm32 */
            l1 = rd_le32(vm->ram + p);
            p += 4u;
            st = push_l(vm, l1);
            break;
        case 0x34: { /* STW_FAR_IDX */
            uint16_t val = 0;
            if ((st = pop_w(vm, &w2)) != VM38CD_OK || (st = pop_w(vm, &w1)) != VM38CD_OK ||
                (st = pop_w(vm, &w3)) != VM38CD_OK || (st = pop_w(vm, &val)) != VM38CD_OK) return st;
            vm38cd_wr16(vm, w3, (uint16_t)(w1 + w2 * 2u), val);
            break;
        }
        case 0x35: /* LDL_FAR_IDX */
            if ((st = pop_w(vm, &w2)) != VM38CD_OK || (st = pop_w(vm, &w1)) != VM38CD_OK ||
                (st = pop_w(vm, &w3)) != VM38CD_OK) return st;
            st = push_l(vm, vm38cd_rd32(vm, w3, (uint16_t)(w1 + w2 * 4u)));
            break;
        case 0x36: /* STL_FAR_IDX */
            if ((st = pop_w(vm, &w2)) != VM38CD_OK || (st = pop_w(vm, &w1)) != VM38CD_OK ||
                (st = pop_w(vm, &w3)) != VM38CD_OK || (st = pop_l(vm, &l1)) != VM38CD_OK) return st;
            vm38cd_wr32(vm, w3, (uint16_t)(w1 + w2 * 4u), l1);
            break;
        case 0x37: { /* CALLF_N idx, arg_bytes */
            uint8_t idx = vm->ram[p++];
            uint8_t arg_bytes = vm->ram[p++];
            *ip_io = p;
            return resolve_and_call_far(vm, fn, idx, (int)(arg_bytes >> 1));
        }
        case 0x38: /* UMOD_W */
            if ((st = pop_w(vm, &w2)) != VM38CD_OK || (st = pop_w(vm, &w1)) != VM38CD_OK) return st;
            if (w2 == 0) return VM38CD_ERR_DIV_ZERO;
            st = push_w(vm, (uint16_t)(w1 % w2));
            break;
        case 0x39: /* UDIV_W */
            if ((st = pop_w(vm, &w2)) != VM38CD_OK || (st = pop_w(vm, &w1)) != VM38CD_OK) return st;
            if (w2 == 0) return VM38CD_ERR_DIV_ZERO;
            st = push_w(vm, (uint16_t)(w1 / w2));
            break;
        case 0x3A: /* NEG_L */
            if ((st = pop_l(vm, &l1)) != VM38CD_OK) return st;
            st = push_l(vm, (uint32_t)(-(int32_t)l1));
            break;
        case 0x3B: /* UDIV_L */
            if ((st = pop_l(vm, &l2)) != VM38CD_OK || (st = pop_l(vm, &l1)) != VM38CD_OK) return st;
            if (l2 == 0) return VM38CD_ERR_DIV_ZERO;
            st = push_l(vm, l1 / l2);
            break;
        case 0x3C: /* UMOD_L */
            if ((st = pop_l(vm, &l2)) != VM38CD_OK || (st = pop_l(vm, &l1)) != VM38CD_OK) return st;
            if (l2 == 0) return VM38CD_ERR_DIV_ZERO;
            st = push_l(vm, l1 % l2);
            break;
        case 0x3D: { /* CALLN_N slot, arg_bytes */
            uint8_t slot = vm->ram[p++];
            uint8_t arg_bytes = vm->ram[p++];
            *ip_io = p;
            return resolve_and_call_near(vm, fn, slot, (int)(arg_bytes >> 1));
        }
        case 0x3E: /* NOT_W */
            if ((st = pop_w(vm, &w1)) != VM38CD_OK) return st;
            st = push_w(vm, (uint16_t)(~w1));
            break;
        case 0x3F: /* IMOD_W */
            if ((st = pop_w(vm, &w2)) != VM38CD_OK || (st = pop_w(vm, &w1)) != VM38CD_OK) return st;
            if (w2 == 0) return VM38CD_ERR_DIV_ZERO;
            st = push_w(vm, (uint16_t)((int16_t)w1 % (int16_t)w2));
            break;
        case 0x40: /* IMOD_L */
            if ((st = pop_l(vm, &l2)) != VM38CD_OK || (st = pop_l(vm, &l1)) != VM38CD_OK) return st;
            if (l2 == 0) return VM38CD_ERR_DIV_ZERO;
            st = push_l(vm, (uint32_t)((int32_t)l1 % (int32_t)l2));
            break;
        case 0x41: /* AND_L */
            if ((st = pop_l(vm, &l2)) != VM38CD_OK || (st = pop_l(vm, &l1)) != VM38CD_OK) return st;
            st = push_l(vm, l1 & l2);
            break;
        case 0x42: /* OR_L */
            if ((st = pop_l(vm, &l2)) != VM38CD_OK || (st = pop_l(vm, &l1)) != VM38CD_OK) return st;
            st = push_l(vm, l1 | l2);
            break;
        case 0x43: /* SHL_L */
            if ((st = pop_w(vm, &w2)) != VM38CD_OK || (st = pop_l(vm, &l1)) != VM38CD_OK) return st;
            st = push_l(vm, l1 << (w2 & 31u));
            break;
        case 0x44: /* SHL1_L */
            if ((st = pop_l(vm, &l1)) != VM38CD_OK) return st;
            st = push_l(vm, l1 << 1);
            break;
        case 0x45: /* SHR_L */
            if ((st = pop_w(vm, &w2)) != VM38CD_OK || (st = pop_l(vm, &l1)) != VM38CD_OK) return st;
            st = push_l(vm, l1 >> (w2 & 31u));
            break;
        case 0x46: /* NOT_L */
            if ((st = pop_l(vm, &l1)) != VM38CD_OK) return st;
            st = push_l(vm, ~l1);
            break;
        case 0x47: /* XOR_L */
            if ((st = pop_l(vm, &l2)) != VM38CD_OK || (st = pop_l(vm, &l1)) != VM38CD_OK) return st;
            st = push_l(vm, l1 ^ l2);
            break;
        case 0x48: /* SAR_L */
            if ((st = pop_w(vm, &w2)) != VM38CD_OK || (st = pop_l(vm, &l1)) != VM38CD_OK) return st;
            st = push_l(vm, (uint32_t)((int32_t)l1 >> (w2 & 31u)));
            break;
        case 0x49: /* RET_L */
            if ((st = pop_l(vm, &l1)) != VM38CD_OK) return st;
            vm->sp = fr->saved_sp;
            vm->depth--;
            if (vm->depth > 0) {
                vm->bp = vm->frames[vm->depth - 1].bp;
            }
            return push_l(vm, l1);
        case 0x57: /* PUSH_SS */
            st = push_w(vm, vm->ss);
            break;
        case 0x58: /* PUSH_DS */
            st = push_w(vm, vm->ds);
            break;
        case 0x8C: { /* ADDB_G idx, s8 */
            uint8_t idx = vm->ram[p++];
            int8_t d = (int8_t)vm->ram[p++];
            uint16_t goff = resolve_meta_global_off(vm, mod, idx);
            uint8_t cur = vm38cd_rd8(vm, vm->ds, goff);
            vm38cd_wr8(vm, vm->ds, goff, (uint8_t)((int)cur + (int)d));
            break;
        }
        case 0x0E: { /* MEMMOVE_NEAR: pop cx, di, src -> memmove(SS:di, SS:src, cx) */
            uint16_t cnt = 0, dst_o = 0, src_o = 0;
            if ((st = pop_w(vm, &cnt)) != VM38CD_OK) return st;
            if ((st = pop_w(vm, &dst_o)) != VM38CD_OK) return st;
            if ((st = pop_w(vm, &src_o)) != VM38CD_OK) return st;
            uint32_t sl = segoff_to_lin(vm->ss, src_o);
            uint32_t dl = segoff_to_lin(vm->ss, dst_o);
            if (sl + cnt <= VM38CD_RAM_SIZE && dl + cnt <= VM38CD_RAM_SIZE && cnt > 0u) {
                memmove(vm->ram + dl, vm->ram + sl, cnt);
            }
            break;
        }
        case 0x11: { /* LEA_LCL_FAR_16: push far ptr SS:(bp + (imm16 << 1)) */
            uint16_t disp = (uint16_t)(rd_le16(vm->ram + p) << 1);
            p += 2u;
            uint16_t off = (uint16_t)(vm->bp + disp);
            st = push_l(vm, ((uint32_t)vm->ds << 16) | (uint32_t)off);
            break;
        }
        case 0x5B: { /* INC_L_B: tmp = (int16_t)(int8_t)SS:[bp + (u8-256)]; SS:[...]++ */
            int loc = (int)vm->ram[p++] - 256;
            uint16_t addr = (uint16_t)((int)vm->bp + loc);
            int8_t old_v = (int8_t)vm38cd_rd8(vm, vm->ds, addr);
            vm->tmp = (uint32_t)(uint16_t)(int16_t)old_v;
            vm38cd_wr8(vm, vm->ds, addr, (uint8_t)(old_v + 1));
            break;
        }
        case 0x83: { /* ADDF_L_8_B (DOS 38CD:1172): far ptr local SS:[bp + (u8-256)*2] post-add s8 */
            int loc = ((int)vm->ram[p++] - 256) * 2;
            int16_t d = (int16_t)(int8_t)vm->ram[p++];
            uint16_t addr = (uint16_t)((int)vm->bp + loc);
            uint16_t lo = vm38cd_rd16(vm, vm->ss, addr);
            uint16_t hi = vm38cd_rd16(vm, vm->ss, (uint16_t)(addr + 2u));
            vm->tmp = (uint32_t)lo;
            vm->tmp_seg = hi;
            vm38cd_wr16(vm, vm->ss, addr, (uint16_t)(lo + (uint16_t)d));
            break;
        }
        case 0x8D: { /* ADDF_G_B: far ptr global post-add s8 -> tmp=lo, tmp_seg=hi, [g] += s8 */
            uint8_t idx = vm->ram[p++];
            int16_t d = (int16_t)(int8_t)vm->ram[p++];
            uint32_t mlin = mod->seg_base + (uint32_t)mod->meta_off;
            uint8_t near_cnt = vm->ram[mlin + 1u];
            uint16_t gseg, goff;
            if (idx < near_cnt) {
                gseg = vm->ds;
                goff = rd_le16(vm->ram + mlin + 4u + (uint32_t)idx * 2u);
            } else {
                uint32_t flin = mlin + 4u + ((uint32_t)idx * 2u - (uint32_t)near_cnt) * 2u;
                goff = rd_le16(vm->ram + flin);
                gseg = rd_le16(vm->ram + flin + 2u);
            }
            uint16_t lo = vm38cd_rd16(vm, gseg, goff);
            uint16_t hi = vm38cd_rd16(vm, gseg, (uint16_t)(goff + 2u));
            vm->tmp = (uint32_t)lo;
            vm->tmp_seg = hi;
            vm38cd_wr16(vm, gseg, goff, (uint16_t)(lo + (uint16_t)d));
            break;
        }
        case 0x92: { /* ADDF_L_16_B: far ptr local (bp + (u16<<1)) post-add s8 */
            uint16_t disp = (uint16_t)(rd_le16(vm->ram + p) << 1);
            p += 2u;
            int16_t d = (int16_t)(int8_t)vm->ram[p++];
            uint16_t addr = (uint16_t)(vm->bp + disp);
            uint16_t lo = vm38cd_rd16(vm, vm->ds, addr);
            uint16_t hi = vm38cd_rd16(vm, vm->ds, (uint16_t)(addr + 2u));
            vm->tmp = (uint32_t)lo;
            vm->tmp_seg = hi;
            vm38cd_wr16(vm, vm->ds, addr, (uint16_t)(lo + (uint16_t)d));
            break;
        }
        case 0x64: { /* POSTINC_LCL_W_16: tmp = SS:[bp + (imm16<<1)]; SS:[bp + (imm16<<1)] = tmp + 1 */
            uint16_t disp = (uint16_t)(rd_le16(vm->ram + p) << 1);
            p += 2u;
            uint16_t addr = (uint16_t)(vm->bp + disp);
            uint16_t cur = vm38cd_rd16(vm, vm->ds, addr);
            vm->tmp = (uint32_t)cur;
            vm38cd_wr16(vm, vm->ds, addr, (uint16_t)(cur + 1u));
            break;
        }
        case 0x78: { /* LD_LCL_U8_16: push (uint16_t)SS:[bp + imm16] */
            uint16_t disp = rd_le16(vm->ram + p);
            p += 2u;
            uint16_t addr = (uint16_t)(vm->bp + disp);
            st = push_w(vm, (uint16_t)vm38cd_rd8(vm, vm->ds, addr));
            break;
        }
        case 0x79: { /* ST_LCL_B_16: pop w -> SS:[bp + imm16] */
            uint16_t disp = rd_le16(vm->ram + p);
            p += 2u;
            if ((st = pop_w(vm, &w1)) != VM38CD_OK) return st;
            vm38cd_wr8(vm, vm->ds, (uint16_t)(vm->bp + disp), (uint8_t)(w1 & 0xFFu));
            break;
        }
        case 0x7A: { /* LD_LCL_L_16: push dword SS:[bp + (imm16 << 1)] */
            uint16_t disp = (uint16_t)(rd_le16(vm->ram + p) << 1);
            p += 2u;
            uint16_t addr = (uint16_t)(vm->bp + disp);
            st = push_l(vm, vm38cd_rd32(vm, vm->ds, addr));
            break;
        }
        case 0x7B: { /* ST_LCL_L_16: pop dword -> SS:[bp + (imm16 << 1)] */
            uint16_t disp = (uint16_t)(rd_le16(vm->ram + p) << 1);
            p += 2u;
            if ((st = pop_l(vm, &l1)) != VM38CD_OK) return st;
            vm38cd_wr32(vm, vm->ds, (uint16_t)(vm->bp + disp), l1);
            break;
        }
        case 0x8E: { /* ADDW_G idx, s16 */
            uint8_t idx = vm->ram[p++];
            int16_t d = (int16_t)rd_le16(vm->ram + p);
            p += 2u;
            uint16_t goff = resolve_meta_global_off(vm, mod, idx);
            uint16_t cur = vm38cd_rd16(vm, vm->ds, goff);
            vm38cd_wr16(vm, vm->ds, goff, (uint16_t)(cur + (uint16_t)d));
            break;
        }
        case 0x9C: { /* ALLOCA u8*2: allocate n words on stack (mirrored on ostk) & push SS-relative ptr */
            uint8_t nwords = vm->ram[p++];
            uint16_t bytes = (uint16_t)nwords * 2u;
            vm->sp = (uint16_t)(vm->sp - bytes);
            for (uint8_t _ai = 0; _ai < nwords; _ai++) {
                vm38cd_wr16(vm, vm->ss, (uint16_t)(vm->sp + (uint16_t)_ai * 2u), 0u);
                if ((st = push_w(vm, 0u)) != VM38CD_OK) return st;
            }
            st = push_w(vm, vm->sp);
            break;
        }
        case 0x9D: /* CHKSTK u16 */
            p += 2u;
            break;
        case 0x9E: /* LDL_TMP */
            st = push_l(vm, vm->tmp);
            break;
        case 0x9F: /* STL_TMP */
            if ((st = pop_l(vm, &l1)) != VM38CD_OK) return st;
            vm38cd_wr32(vm, vm->ds, (uint16_t)(vm->tmp & 0xFFFFu), l1);
            break;
        case 0xA0: /* LDL_TMP_FAR */
            st = push_l(vm, vm38cd_rd32(vm, vm->tmp_seg, (uint16_t)(vm->tmp & 0xFFFFu)));
            break;
        case 0xA1: /* STL_TMP_FAR */
            if ((st = pop_l(vm, &l1)) != VM38CD_OK) return st;
            vm38cd_wr32(vm, vm->tmp_seg, (uint16_t)(vm->tmp & 0xFFFFu), l1);
            break;
        case 0xA2: /* POP_TMP_L */
            st = pop_l(vm, &vm->tmp);
            break;
        case 0xA3: /* PUSH_W imm16 */
            w1 = rd_le16(vm->ram + p);
            p += 2u;
            st = push_w(vm, w1);
            break;
        default:
            vm->last_bad_op = 0xE6u;
            vm->last_bad_ext = sub;
            if (vm->trace) {
                uint16_t h = vm38cd_rd16(vm, VM38CD_VM_SEG, (uint16_t)(0x022Cu + (uint16_t)sub * 2u));
                printf("  [BAD-E6] sub=0x%02X @0x%05X handler=38CD:%04X bytes:", (unsigned)sub, (unsigned)p, (unsigned)h);
                for (uint16_t bi = 0; bi < 16u; bi++) printf(" %02X", (unsigned)vm38cd_rd8(vm, VM38CD_VM_SEG, (uint16_t)(h + bi)));
                printf("\n");
            }
            return VM38CD_ERR_UNHANDLED_OP;
    }

    *ip_io = p;
    return st;
}

/* ============================================================================
 * 6. Main 38CD Primary Bytecode Execution Loop
 * ============================================================================ */

static Vm38cdStatus vm38cd_run_loop_ex(Vm38cd *vm,
                                      int start_depth,
                                      int start_osp,
                                      uint32_t *out_ret,
                                      bool preserve_osp) {
    Vm38cdStatus st = VM38CD_OK;
    uint32_t steps = 0;
    uint32_t limit = vm->max_steps ? vm->max_steps : VM38CD_DEFAULT_STEPS;

    while (vm->depth > start_depth) {
        if (++steps > limit) {
            vm->depth = start_depth;
            vm->osp = start_osp;
            if (vm->depth > 0) vm->bp = vm->frames[vm->depth - 1].bp;
            return VM38CD_ERR_STEP_LIMIT;
        }
        vm->steps++;
        if (vm->res_active) vm->res_total_steps++;

        Vm38cdFrame *fr = &vm->frames[vm->depth - 1];
        const Vm38cdFunc *fn = fr->fn;
        const Vm38cdModule *mod = &vm->modules[fn->mod_index];
        uint32_t p = fr->ip_lin;
        if (p >= VM38CD_RAM_SIZE) return VM38CD_ERR_MEM_OOB;

        vm->last_ip_lin = p;
        uint8_t op = vm->ram[p++];

        uint16_t w1 = 0, w2 = 0;
        uint32_t l1 = 0, l2 = 0;

        if (op == 0x00u) {
            /* NOP */
        } else if (op >= 0x01u && op <= 0x06u) {
            /* CALLF_S */
            uint8_t idx = vm->ram[mod->seg_base + ((uint16_t)(fn->bx_init + op))];
            fr->ip_lin = p;
            st = resolve_and_call_far(vm, fn, idx, -1);
            if (st != VM38CD_OK) return st;
            continue;
        } else if (op >= 0x07u && op <= 0x08u) {
            /* LDL_L */
            int loc = (int)op * 4 - 0x38;
            st = push_l(vm, vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + loc)));
        } else if (op >= 0x09u && op <= 0x17u) {
            /* LDW_L */
            int loc = (int)op * 2 - 0x44;
            st = push_w(vm, vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + loc)));
        } else if (op == 0x18u) {
            /* LEA_L16 (38CD:105B): lodsw; shl ax,1; add ax,bp; push ax */
            int16_t v = (int16_t)rd_le16(vm->ram + p);
            p += 2u;
            st = push_w(vm, (uint16_t)((int)vm->bp + (int)v * 2));
        } else if (op >= 0x19u && op <= 0x22u) {
            /* LEA_L */
            int loc = (int)op * 2 - 0x5A;
            st = push_w(vm, (uint16_t)((int)vm->bp + loc));
        } else if (op == 0x23u) {
            /* STW_L [bp + (b-256)*2] */
            int loc = ((int)vm->ram[p++] - 256) * 2;
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) {
                vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + loc), w1);
            }
        } else if (op == 0x24u) {
            /* STW_L16 */
            int16_t v = (int16_t)rd_le16(vm->ram + p);
            p += 2u;
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) {
                vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + (int)v), w1);
            }
        } else if (op == 0x25u) {
            /* DUP_STW_L */
            int loc = ((int)vm->ram[p++] - 256) * 2;
            if (vm->osp <= 0) return VM38CD_ERR_STACK_UNDERFLOW;
            vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + loc), vm->ostk[vm->osp - 1]);
        } else if (op >= 0x26u && op <= 0x33u) {
            /* STW_L */
            int loc = (int)op * 2 - 0x7C;
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) {
                vm38cd_wr16(vm, vm->ss, (uint16_t)((int)vm->bp + loc), w1);
            }
        } else if (op == 0x34u) {
            /* INC_L (saves pre-increment value into vm->tmp for PUSH_TMP) */
            int loc = ((int)vm->ram[p++] - 256) * 2;
            uint16_t a = (uint16_t)((int)vm->bp + loc);
            uint16_t prev = vm38cd_rd16(vm, vm->ss, a);
            vm->tmp = prev;
            vm38cd_wr16(vm, vm->ss, a, (uint16_t)(prev + 1u));
        } else if (op >= 0x35u && op <= 0x3Du) {
            /* INC_L (saves pre-increment value into vm->tmp for PUSH_TMP) */
            int loc = (int)op * 2 - 0x90;
            uint16_t a = (uint16_t)((int)vm->bp + loc);
            uint16_t prev = vm38cd_rd16(vm, vm->ss, a);
            vm->tmp = prev;
            vm38cd_wr16(vm, vm->ss, a, (uint16_t)(prev + 1u));
        } else if (op == 0x3Eu) {
            /* LDW_G meta */
            uint8_t idx = vm->ram[p++];
            uint16_t goff = resolve_meta_global_off(vm, mod, idx);
            st = push_w(vm, vm38cd_rd16(vm, vm->ds, goff));
        } else if (op >= 0x3Fu && op <= 0x45u) {
            /* LDW_G bx */
            int disp = 0x7C - (int)op * 2;
            uint16_t goff = resolve_bx_global_off(vm, fn, disp);
            st = push_w(vm, vm38cd_rd16(vm, vm->ds, goff));
        } else if (op == 0x46u) {
            /* LEA_FAR_L */
            int loc = ((int)vm->ram[p++] - 256) * 2;
            if ((st = push_w(vm, vm->ss)) == VM38CD_OK) {
                st = push_w(vm, (uint16_t)((int)vm->bp + loc));
            }
        } else if (op == 0x47u) {
            /* LDW_FAR_IND */
            if ((st = pop_w(vm, &w1)) == VM38CD_OK && (st = pop_w(vm, &w2)) == VM38CD_OK) {
                st = push_w(vm, vm38cd_rd16(vm, w2, w1));
            }
        } else if (op == 0x48u) {
            /* CALL_LOCAL16 */
            int16_t rel = (int16_t)rd_le16(vm->ram + p);
            p += 2u;
            uint16_t tgt_off = (uint16_t)((p - mod->seg_base) + (uint16_t)rel);
            fr->ip_lin = p;
            if (vm->depth >= VM38CD_MAX_CALL_DEPTH) return VM38CD_ERR_CALL_DEPTH;
            Vm38cdFrame *lfr = &vm->frames[vm->depth++];
            lfr->fn = fn;
            lfr->ip_lin = mod->seg_base + (uint32_t)tgt_off;
            lfr->bp = vm->bp;
            lfr->saved_sp = vm->sp;
            lfr->saved_osp = vm->osp;
            lfr->is_local_call = true;
            continue;
        } else if (op == 0x49u) {
            /* PUSH_W imm16 */
            w1 = rd_le16(vm->ram + p);
            p += 2u;
            st = push_w(vm, w1);
        } else if (op == 0x4Au) {
            /* LD_THIS_W u8: push w from [this + s7] (near SS or far [bp+8]) */
            uint8_t b = vm->ram[p++];
            uint16_t seg = (b & 0x80u) ? vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u)) : vm->ss;
            uint16_t base_off = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
            int8_t disp = (int8_t)((int8_t)(b << 1) >> 1);
            st = push_w(vm, vm38cd_rd16(vm, seg, (uint16_t)((int32_t)base_off + (int32_t)disp)));
        } else if (op == 0x4Bu) {
            /* LD_THIS_L u8: push l32 from [this + s7] (near SS or far [bp+8]) */
            uint8_t b = vm->ram[p++];
            uint16_t seg = (b & 0x80u) ? vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u)) : vm->ss;
            uint16_t base_off = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
            int8_t disp = (int8_t)((int8_t)(b << 1) >> 1);
            st = push_l(vm, vm38cd_rd32(vm, seg, (uint16_t)((int32_t)base_off + (int32_t)disp)));
        } else if (op == 0x4Cu) {
            /* ST_THIS_W u8: pop w -> [this + s7] (near SS or far [bp+8]) */
            uint8_t b = vm->ram[p++];
            uint16_t seg = (b & 0x80u) ? vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u)) : vm->ss;
            uint16_t base_off = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
            int8_t disp = (int8_t)((int8_t)(b << 1) >> 1);
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) {
                vm38cd_wr16(vm, seg, (uint16_t)((int32_t)base_off + (int32_t)disp), w1);
            }
        } else if (op == 0xA3u) {
            /* ST_THIS_L u8: pop l32 -> [this + s7] (near SS or far [bp+8]) */
            uint8_t b = vm->ram[p++];
            uint16_t seg = (b & 0x80u) ? vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 8u)) : vm->ss;
            uint16_t base_off = vm38cd_rd16(vm, vm->ss, (uint16_t)(vm->bp + 6u));
            int8_t disp = (int8_t)((int8_t)(b << 1) >> 1);
            if ((st = pop_l(vm, &l1)) == VM38CD_OK) {
                vm38cd_wr32(vm, seg, (uint16_t)((int32_t)base_off + (int32_t)disp), l1);
            }
        } else if (op == 0x4Du) {
            /* DUP_STL_L */
            int loc = ((int)vm->ram[p++] - 256) * 2;
            if (vm->osp < 2) return VM38CD_ERR_STACK_UNDERFLOW;
            l1 = ((uint32_t)vm->ostk[vm->osp - 1] << 16) | vm->ostk[vm->osp - 2];
            vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + loc), l1);
        } else if (op == 0x4Eu) {
            /* CLR_B_L */
            int loc = (int)vm->ram[p++] - 256;
            vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + loc), 0);
        } else if (op == 0x4Fu) {
            /* LEA_G meta (DOS 38CD:136E): push far [seg, off] if idx >= near_cnt */
            uint8_t idx = vm->ram[p++];
            uint32_t mlin = mod->seg_base + (uint32_t)mod->meta_off;
            uint8_t near_cnt = vm->ram[mlin + 1u];
            if (idx < near_cnt) {
                st = push_w(vm, rd_le16(vm->ram + mlin + 4u + (uint32_t)idx * 2u));
            } else {
                uint32_t flin = mlin + 4u + ((uint32_t)idx * 2u - (uint32_t)near_cnt) * 2u;
                uint16_t foff = rd_le16(vm->ram + flin);
                uint16_t fseg = rd_le16(vm->ram + flin + 2u);
                if ((st = push_w(vm, fseg)) == VM38CD_OK) {
                    st = push_w(vm, foff);
                }
            }
        } else if (op >= 0x50u && op <= 0x54u) {
            /* LEA_G bx */
            int disp = 0x9E - (int)op * 2;
            st = push_w(vm, resolve_bx_global_off(vm, fn, disp));
        } else if (op == 0x55u) {
            /* LDW_FLD +(u8*2) */
            uint16_t fld = (uint16_t)vm->ram[p++] * 2u;
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) {
                st = push_w(vm, vm38cd_rd16(vm, vm->ds, (uint16_t)(w1 + fld)));
            }
        } else if (op >= 0x56u && op <= 0x5Au) {
            /* LDW_FLD short */
            uint16_t fld = (uint16_t)(op - 0x56u) * 2u;
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) {
                st = push_w(vm, vm38cd_rd16(vm, vm->ds, (uint16_t)(w1 + fld)));
            }
        } else if ((op >= 0x5Bu && op <= 0x5Du) || op == 0x5Fu) {
            /* LDL_ARG */
            int loc = (int)op * 2 - 0xB0;
            st = push_l(vm, vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + loc)));
        } else if (op == 0x5Eu) {
            /* PUSH_B */
            st = push_w(vm, vm->ram[p++]);
        } else if (op >= 0x60u && op <= 0x65u) {
            /* PUSH_I even (0, 2, 4, 6, 8, 10) */
            st = push_w(vm, (uint16_t)((op - 0x60u) * 2u));
        } else if (op >= 0x66u && op <= 0x6Bu) {
            /* PUSH_I odd (-1, 1, 3, 5, 7, 9) */
            int val = (int)op * 2 - 0xCD;
            st = push_w(vm, (uint16_t)(int16_t)val);
        } else if (op == 0x6Cu) {
            /* ADD_I +u8 */
            uint8_t b = vm->ram[p++];
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) st = push_w(vm, (uint16_t)(w1 + b));
        } else if (op >= 0x6Du && op <= 0x74u) {
            /* ADD_I short */
            int val = (int)op * 2 - 0xD8;
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) st = push_w(vm, (uint16_t)((int)w1 + val));
        } else if (op >= 0x75u && op <= 0x76u) {
            /* ADD_I short (+1, +3) */
            int val = (int)op * 2 - 0xE9;
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) st = push_w(vm, (uint16_t)((int)w1 + val));
        } else if (op == 0x77u) {
            /* BITF_LD */
            uint8_t b = vm->ram[p++];
            uint8_t sh = b >> 4;
            uint8_t nb = b & 0x0Fu;
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) {
                if (nb == 0u) {
                    st = push_w(vm, w1);
                } else {
                    uint16_t mask = (uint16_t)((1u << nb) - 1u);
                    st = push_w(vm, (uint16_t)((w1 >> sh) & mask));
                }
            }
        } else if (op == 0x78u) {
            /* DUP_W */
            if (vm->osp <= 0) return VM38CD_ERR_STACK_UNDERFLOW;
            st = push_w(vm, vm->ostk[vm->osp - 1]);
        } else if (op == 0x79u) {
            /* JMP_BACK */
            uint8_t b = vm->ram[p++];
            uint16_t tgt_off = (uint16_t)((p - mod->seg_base) - b);
            p = mod->seg_base + (uint32_t)tgt_off;
        } else if (op == 0x7Au) {
            /* ADD_W */
            if ((st = pop_w(vm, &w2)) == VM38CD_OK && (st = pop_w(vm, &w1)) == VM38CD_OK) {
                st = push_w(vm, (uint16_t)(w1 + w2));
            }
        } else if (op == 0x7Bu) {
            /* SUB_W */
            if ((st = pop_w(vm, &w2)) == VM38CD_OK && (st = pop_w(vm, &w1)) == VM38CD_OK) {
                st = push_w(vm, (uint16_t)(w1 - w2));
            }
        } else if (op == 0x7Cu) {
            /* LDL_IND */
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) {
                st = push_l(vm, vm38cd_rd32(vm, vm->ds, w1));
            }
        } else if (op == 0x7Du) {
            /* STL_IND */
            if ((st = pop_w(vm, &w1)) == VM38CD_OK && (st = pop_l(vm, &l1)) == VM38CD_OK) {
                vm38cd_wr32(vm, vm->ds, w1, l1);
            }
        } else if (op == 0x7Eu) {
            /* CALL_BACK */
            uint8_t b = vm->ram[p++];
            uint16_t tgt_off = (uint16_t)((p - mod->seg_base) - b);
            fr->ip_lin = p;
            if (vm->depth >= VM38CD_MAX_CALL_DEPTH) return VM38CD_ERR_CALL_DEPTH;
            Vm38cdFrame *lfr = &vm->frames[vm->depth++];
            lfr->fn = fn;
            lfr->ip_lin = mod->seg_base + (uint32_t)tgt_off;
            lfr->bp = vm->bp;
            lfr->saved_sp = vm->sp;
            lfr->saved_osp = vm->osp;
            lfr->is_local_call = true;
            continue;
        } else if (op == 0x7Fu) {
            /* RET_LOCAL (MSVC P-Code RetQuote):
             * When enable_ret_quote is set (0x1EF7C main-map loop), only pop on is_local_call
             * and fall through otherwise; legacy callers preserve prior pop behavior. */
            if (fr->is_local_call || !vm->enable_ret_quote) {
                vm->depth--;
                continue;
            }
        } else if (op == 0x80u) {
            /* STW_FLD +(u8*2) */
            uint16_t fld = (uint16_t)vm->ram[p++] * 2u;
            if ((st = pop_w(vm, &w1)) == VM38CD_OK && (st = pop_w(vm, &w2)) == VM38CD_OK) {
                vm38cd_wr16(vm, vm->ds, (uint16_t)(w1 + fld), w2);
            }
        } else if (op == 0x81u) {
            /* LDW_IDX: base[idx] (16-bit elements) */
            if ((st = pop_w(vm, &w2)) == VM38CD_OK && (st = pop_w(vm, &w1)) == VM38CD_OK) {
                st = push_w(vm, vm38cd_rd16(vm, vm->ds, (uint16_t)(w1 + w2 * 2u)));
            }
        } else if (op == 0x82u) {
            /* STW_IDX */
            uint16_t val = 0;
            if ((st = pop_w(vm, &w2)) == VM38CD_OK && (st = pop_w(vm, &w1)) == VM38CD_OK &&
                (st = pop_w(vm, &val)) == VM38CD_OK) {
                vm38cd_wr16(vm, vm->ds, (uint16_t)(w1 + w2 * 2u), val);
            }
        } else if (op == 0x83u) {
            /* LDB_IDX */
            if ((st = pop_w(vm, &w2)) == VM38CD_OK && (st = pop_w(vm, &w1)) == VM38CD_OK) {
                st = push_w(vm, vm38cd_rd8(vm, vm->ds, (uint16_t)(w1 + w2)));
            }
        } else if (op == 0x84u) {
            /* STB_IDX */
            uint16_t val = 0;
            if ((st = pop_w(vm, &w2)) == VM38CD_OK && (st = pop_w(vm, &w1)) == VM38CD_OK &&
                (st = pop_w(vm, &val)) == VM38CD_OK) {
                vm38cd_wr8(vm, vm->ds, (uint16_t)(w1 + w2), (uint8_t)(val & 0xFFu));
            }
        } else if (op >= 0x85u && op <= 0x87u) {
            /* STW_FLD short */
            uint16_t fld = (uint16_t)(op - 0x85u) * 2u;
            if ((st = pop_w(vm, &w1)) == VM38CD_OK && (st = pop_w(vm, &w2)) == VM38CD_OK) {
                vm38cd_wr16(vm, vm->ds, (uint16_t)(w1 + fld), w2);
            }
        } else if (op == 0x88u) {
            /* STB_IND */
            if ((st = pop_w(vm, &w1)) == VM38CD_OK && (st = pop_w(vm, &w2)) == VM38CD_OK) {
                vm38cd_wr8(vm, vm->ds, w1, (uint8_t)(w2 & 0xFFu));
            }
        } else if (op == 0x89u) {
            /* CALL_BACK1 */
            uint8_t b = vm->ram[p++];
            uint16_t tgt_off = (uint16_t)((p - mod->seg_base) - (0x100u + b));
            fr->ip_lin = p;
            if (vm->depth >= VM38CD_MAX_CALL_DEPTH) return VM38CD_ERR_CALL_DEPTH;
            Vm38cdFrame *lfr = &vm->frames[vm->depth++];
            lfr->fn = fn;
            lfr->ip_lin = mod->seg_base + (uint32_t)tgt_off;
            lfr->bp = vm->bp;
            lfr->saved_sp = vm->sp;
            lfr->saved_osp = vm->osp;
            lfr->is_local_call = true;
            continue;
        } else if (op == 0x8Au) {
            /* BITF_ST */
            uint8_t b = vm->ram[p++];
            uint8_t sh = b >> 4;
            uint8_t nb = b & 0x0Fu;
            if ((st = pop_w(vm, &w2)) == VM38CD_OK && (st = pop_w(vm, &w1)) == VM38CD_OK) {
                uint16_t mask = (nb == 0u) ? 0xFFFFu : (uint16_t)(((1u << nb) - 1u) << sh);
                uint16_t cur = vm38cd_rd16(vm, vm->ds, w1);
                uint16_t nv = (uint16_t)((cur & ~mask) | (((uint16_t)w2 << sh) & mask));
                vm38cd_wr16(vm, vm->ds, w1, nv);
            }
        } else if (op >= 0x8Bu && op <= 0x90u) {
            /* CALLN_S */
            uint8_t slot = vm->ram[mod->seg_base + ((uint16_t)(fn->bx_init + (op - 0x8Au)))];
            fr->ip_lin = p;
            st = resolve_and_call_near(vm, fn, slot, -1);
            if (st != VM38CD_OK) return st;
            continue;
        } else if (op == 0x91u) {
            /* CALLF_B */
            uint8_t idx = vm->ram[p++];
            fr->ip_lin = p;
            st = resolve_and_call_far(vm, fn, idx, -1);
            if (st != VM38CD_OK) return st;
            continue;
        } else if (op == 0x92u) {
            /* CALLN_B */
            uint8_t slot = vm->ram[p++];
            fr->ip_lin = p;
            st = resolve_and_call_near(vm, fn, slot, -1);
            if (st != VM38CD_OK) return st;
            continue;
        } else if (op == 0x93u) {
            /* LDW_L byte */
            int loc = ((int)vm->ram[p++] - 256) * 2;
            st = push_w(vm, vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + loc)));
        } else if (op == 0x94u) {
            /* LDW_L16 */
            int16_t v = (int16_t)rd_le16(vm->ram + p);
            p += 2u;
            st = push_w(vm, vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + (int)v)));
        } else if (op == 0x95u) {
            /* ADD_L16 */
            int16_t v = (int16_t)rd_le16(vm->ram + p);
            p += 2u;
            int8_t d = (int8_t)vm->ram[p++];
            uint16_t a = (uint16_t)((int)vm->bp + (int)v * 2);
            vm38cd_wr16(vm, vm->ss, a, (uint16_t)((int)vm38cd_rd16(vm, vm->ss, a) + (int)d));
        } else if (op == 0x96u) {
            /* ADD_I16 */
            int16_t v = (int16_t)rd_le16(vm->ram + p);
            p += 2u;
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) st = push_w(vm, (uint16_t)((int)w1 + (int)v));
        } else if (op == 0x97u) {
            /* ADD_L (post-add sets vm->tmp = old value for *p++ = v idioms) */
            int loc = ((int)vm->ram[p++] - 256) * 2;
            int8_t d = (int8_t)vm->ram[p++];
            uint16_t a = (uint16_t)((int)vm->bp + loc);
            uint16_t old_v = vm38cd_rd16(vm, vm->ss, a);
            vm->tmp = (uint32_t)old_v;
            vm38cd_wr16(vm, vm->ss, a, (uint16_t)((int)old_v + (int)d));
        } else if (op == 0x98u) {
            /* ADD_G (post-add sets vm->tmp = old value for *p++ = v idioms) */
            uint8_t idx = vm->ram[p++];
            int8_t d = (int8_t)vm->ram[p++];
            uint16_t goff = resolve_meta_global_off(vm, mod, idx);
            uint16_t old_v = vm38cd_rd16(vm, vm->ds, goff);
            vm->tmp = (uint32_t)old_v;
            vm38cd_wr16(vm, vm->ds, goff, (uint16_t)((int)old_v + (int)d));
        } else if (op == 0x99u) {
            /* LEA_L byte */
            int loc = ((int)vm->ram[p++] - 256) * 2;
            st = push_w(vm, (uint16_t)((int)vm->bp + loc));
        } else if (op == 0x9Au) {
            /* DUP_STB_L */
            int loc = (int)vm->ram[p++] - 256;
            if (vm->osp <= 0) return VM38CD_ERR_STACK_UNDERFLOW;
            vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + loc), (uint8_t)(vm->ostk[vm->osp - 1] & 0xFFu));
        } else if (op == 0x9Bu) {
            /* STW_G meta */
            uint8_t idx = vm->ram[p++];
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) {
                vm38cd_wr16(vm, vm->ds, resolve_meta_global_off(vm, mod, idx), w1);
            }
        } else if (op >= 0x9Cu && op <= 0xA1u) {
            /* STW_G bx */
            int disp = 0x136 - (int)op * 2;
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) {
                vm38cd_wr16(vm, vm->ds, resolve_bx_global_off(vm, fn, disp), w1);
            }
        } else if (op == 0xA2u) {
            /* PUSH_L0 */
            st = push_l(vm, 0u);
        } else if (op == 0xA4u) {
            /* LDB_FLD +u8 */
            uint8_t fld = vm->ram[p++];
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) {
                st = push_w(vm, vm38cd_rd8(vm, vm->ds, (uint16_t)(w1 + fld)));
            }
        } else if (op >= 0xA5u && op <= 0xA6u) {
            int fld = (int)op * 2 - 0x149;
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) {
                st = push_w(vm, vm38cd_rd8(vm, vm->ds, (uint16_t)((int)w1 + fld)));
            }
        } else if (op >= 0xA7u && op <= 0xA8u) {
            int fld = (int)op * 2 - 0x14E;
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) {
                st = push_w(vm, vm38cd_rd8(vm, vm->ds, (uint16_t)((int)w1 + fld)));
            }
        } else if (op == 0xA9u) {
            /* PUSH_SS */
            st = push_w(vm, vm->ss);
        } else if (op == 0xAAu) {
            /* PUSH_TMP */
            st = push_w(vm, (uint16_t)(vm->tmp & 0xFFFFu));
        } else if (op == 0xABu) {
            /* POP_TMP */
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) vm->tmp = w1;
        } else if (op == 0xACu) {
            /* SWAP_LDW */
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) {
                st = push_w(vm, vm38cd_rd16(vm, vm->ds, w1));
            }
        } else if (op == 0xADu) {
            /* STW_TMP */
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) {
                vm38cd_wr16(vm, vm->ds, (uint16_t)(vm->tmp & 0xFFFFu), w1);
            }
        } else if (op == 0xAEu) {
            /* LDB_TMP */
            st = push_w(vm, vm38cd_rd8(vm, vm->ds, (uint16_t)(vm->tmp & 0xFFFFu)));
        } else if (op == 0xAFu) {
            /* STB_TMP */
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) {
                vm38cd_wr8(vm, vm->ds, (uint16_t)(vm->tmp & 0xFFFFu), (uint8_t)(w1 & 0xFFu));
            }
        } else if (op == 0xB0u) {
            /* JMP +u8 */
            uint8_t b = vm->ram[p++];
            uint16_t tgt_off = (uint16_t)((p - mod->seg_base) + b);
            p = mod->seg_base + (uint32_t)tgt_off;
        } else if (op == 0xB1u) {
            /* JMP16 +s16 */
            int16_t rel = (int16_t)rd_le16(vm->ram + p);
            p += 2u;
            uint16_t tgt_off = (uint16_t)((p - mod->seg_base) + (uint16_t)rel);
            p = mod->seg_base + (uint32_t)tgt_off;
        } else if (op >= 0xB2u && op <= 0xB4u) {
            int d = (int)op * 2 - 0x162;
            uint16_t tgt_off = (uint16_t)((int)(p - mod->seg_base) + d);
            p = mod->seg_base + (uint32_t)tgt_off;
        } else if (op >= 0xB5u && op <= 0xB7u) {
            int d = (int)op * 2 - 0x169;
            uint16_t tgt_off = (uint16_t)((int)(p - mod->seg_base) + d);
            p = mod->seg_base + (uint32_t)tgt_off;
        } else if (op == 0xB8u) {
            /* JE */
            uint8_t b = vm->ram[p++];
            bool taken = false;
            if ((st = eval_cond(vm, COND_EQ, &taken)) == VM38CD_OK && taken) {
                uint16_t tgt_off = (uint16_t)((p - mod->seg_base) + b);
                p = mod->seg_base + (uint32_t)tgt_off;
            }
        } else if (op == 0xB9u) {
            /* JZ */
            uint8_t b = vm->ram[p++];
            if ((st = pop_w(vm, &w1)) == VM38CD_OK && w1 == 0u) {
                uint16_t tgt_off = (uint16_t)((p - mod->seg_base) + b);
                p = mod->seg_base + (uint32_t)tgt_off;
            }
        } else if (op >= 0xBAu && op <= 0xBDu) {
            int d = (int)op * 2 - 0x172;
            if ((st = pop_w(vm, &w1)) == VM38CD_OK && w1 == 0u) {
                uint16_t tgt_off = (uint16_t)((int)(p - mod->seg_base) + d);
                p = mod->seg_base + (uint32_t)tgt_off;
            }
        } else if (op >= 0xBEu && op <= 0xC1u) {
            int d = (int)op * 2 - 0x17B;
            if ((st = pop_w(vm, &w1)) == VM38CD_OK && w1 == 0u) {
                uint16_t tgt_off = (uint16_t)((int)(p - mod->seg_base) + d);
                p = mod->seg_base + (uint32_t)tgt_off;
            }
        } else if (op == 0xC2u) {
            /* JNE */
            uint8_t b = vm->ram[p++];
            bool taken = false;
            if ((st = eval_cond(vm, COND_NE, &taken)) == VM38CD_OK && taken) {
                uint16_t tgt_off = (uint16_t)((p - mod->seg_base) + b);
                p = mod->seg_base + (uint32_t)tgt_off;
            }
        } else if (op >= 0xC3u && op <= 0xC4u) {
            int d = (int)op * 2 - 0x184;
            bool taken = false;
            if ((st = eval_cond(vm, COND_NE, &taken)) == VM38CD_OK && taken) {
                uint16_t tgt_off = (uint16_t)((int)(p - mod->seg_base) + d);
                p = mod->seg_base + (uint32_t)tgt_off;
            }
        } else if (op >= 0xC5u && op <= 0xC7u) {
            int d = (int)op * 2 - 0x189;
            bool taken = false;
            if ((st = eval_cond(vm, COND_NE, &taken)) == VM38CD_OK && taken) {
                uint16_t tgt_off = (uint16_t)((int)(p - mod->seg_base) + d);
                p = mod->seg_base + (uint32_t)tgt_off;
            }
        } else if (op == 0xC8u) {
            /* JNZ */
            uint8_t b = vm->ram[p++];
            if ((st = pop_w(vm, &w1)) == VM38CD_OK && w1 != 0u) {
                uint16_t tgt_off = (uint16_t)((p - mod->seg_base) + b);
                p = mod->seg_base + (uint32_t)tgt_off;
            }
        } else if (op >= 0xC9u && op <= 0xCAu) {
            int d = (int)op * 2 - 0x190;
            if ((st = pop_w(vm, &w1)) == VM38CD_OK && w1 != 0u) {
                uint16_t tgt_off = (uint16_t)((int)(p - mod->seg_base) + d);
                p = mod->seg_base + (uint32_t)tgt_off;
            }
        } else if (op == 0xCBu) {
            /* CALL_VIRTUAL (38CD:06B8): C++ vtable call; lo=flags, hi=slot */
            uint8_t lo = vm->ram[p++];
            uint8_t hi = vm->ram[p++];
            (void)hi;
            if (lo & 0x01u) {
                (void)vm->ram[p++];
            }
            if (vm->osp > 0) {
                uint16_t this_ptr = 0u;
                (void)pop_w(vm, &this_ptr);
            }
        } else if (op == 0xCCu) {
            /* INT3 (ignore in runtime) */
        } else if (op == 0xCDu) {
            /* SET1_B_L */
            int loc = (int)vm->ram[p++] - 256;
            vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + loc), 1u);
        } else if (op == 0xCEu) {
            /* JLE */
            uint8_t b = vm->ram[p++];
            bool taken = false;
            if ((st = eval_cond(vm, COND_LE, &taken)) == VM38CD_OK && taken) {
                uint16_t tgt_off = (uint16_t)((p - mod->seg_base) + b);
                p = mod->seg_base + (uint32_t)tgt_off;
            }
        } else if (op == 0xCFu) {
            /* JL */
            uint8_t b = vm->ram[p++];
            bool taken = false;
            if ((st = eval_cond(vm, COND_LT, &taken)) == VM38CD_OK && taken) {
                uint16_t tgt_off = (uint16_t)((p - mod->seg_base) + b);
                p = mod->seg_base + (uint32_t)tgt_off;
            }
        } else if (op == 0xD0u) {
            /* JG */
            uint8_t b = vm->ram[p++];
            bool taken = false;
            if ((st = eval_cond(vm, COND_GT, &taken)) == VM38CD_OK && taken) {
                uint16_t tgt_off = (uint16_t)((p - mod->seg_base) + b);
                p = mod->seg_base + (uint32_t)tgt_off;
            }
        } else if (op == 0xD1u) {
            /* JGE */
            uint8_t b = vm->ram[p++];
            bool taken = false;
            if ((st = eval_cond(vm, COND_GE, &taken)) == VM38CD_OK && taken) {
                uint16_t tgt_off = (uint16_t)((p - mod->seg_base) + b);
                p = mod->seg_base + (uint32_t)tgt_off;
            }
        } else if (op == 0xD2u) {
            /* DEC_W */
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) st = push_w(vm, (uint16_t)(w1 - 1u));
        } else if (op == 0xD3u) {
            /* AND_W */
            if ((st = pop_w(vm, &w2)) == VM38CD_OK && (st = pop_w(vm, &w1)) == VM38CD_OK) {
                st = push_w(vm, (uint16_t)(w1 & w2));
            }
        } else if (op == 0xD4u) {
            /* OR_W */
            if ((st = pop_w(vm, &w2)) == VM38CD_OK && (st = pop_w(vm, &w1)) == VM38CD_OK) {
                st = push_w(vm, (uint16_t)(w1 | w2));
            }
        } else if (op == 0xD5u) {
            /* SHL_W */
            if ((st = pop_w(vm, &w2)) == VM38CD_OK && (st = pop_w(vm, &w1)) == VM38CD_OK) {
                st = push_w(vm, (uint16_t)(w1 << (w2 & 15u)));
            }
        } else if (op == 0xD6u) {
            /* SHL1_W */
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) st = push_w(vm, (uint16_t)(w1 << 1));
        } else if (op == 0xD7u) {
            /* SHR_W */
            if ((st = pop_w(vm, &w2)) == VM38CD_OK && (st = pop_w(vm, &w1)) == VM38CD_OK) {
                st = push_w(vm, (uint16_t)(w1 >> (w2 & 15u)));
            }
        } else if (op == 0xD8u) {
            /* IMUL_W */
            if ((st = pop_w(vm, &w2)) == VM38CD_OK && (st = pop_w(vm, &w1)) == VM38CD_OK) {
                st = push_w(vm, (uint16_t)((int16_t)w1 * (int16_t)w2));
            }
        } else if (op == 0xD9u) {
            /* IDIV_W */
            if ((st = pop_w(vm, &w2)) == VM38CD_OK && (st = pop_w(vm, &w1)) == VM38CD_OK) {
                if (w2 == 0) return VM38CD_ERR_DIV_ZERO;
                st = push_w(vm, (uint16_t)((int16_t)w1 / (int16_t)w2));
            }
        } else if (op == 0xDAu) {
            /* POP_W */
            st = pop_w(vm, &w1);
        } else if (op == 0xDBu) {
            /* NEG_W */
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) st = push_w(vm, (uint16_t)(-(int16_t)w1));
        } else if (op == 0xDCu) {
            /* STW_FAR_FLD +(u8*2) */
            uint16_t fld = (uint16_t)vm->ram[p++] * 2u;
            uint16_t val = 0;
            if ((st = pop_w(vm, &w1)) == VM38CD_OK && (st = pop_w(vm, &w2)) == VM38CD_OK &&
                (st = pop_w(vm, &val)) == VM38CD_OK) {
                vm38cd_wr16(vm, w2, (uint16_t)(w1 + fld), val);
            }
        } else if (op == 0xDEu && vm->enable_switch_w) {
            /* SWITCH_W (38CD:0DE2): compact range-table switch on 16-bit value.
             * Stack on entry: [..., switch_val, break_pc]; break_pc stays on stack. */
            uint16_t brk_pc = 0, sw_val = 0;
            if ((st = pop_w(vm, &brk_pc)) == VM38CD_OK &&
                (st = pop_w(vm, &sw_val)) == VM38CD_OK &&
                (st = push_w(vm, brk_pc)) == VM38CD_OK) {
                uint16_t base_si = (uint16_t)(p - mod->seg_base);
                vm->switch_dispatches++;
                if (vm->trace) {
                    printf("  [SW ] @0x%05X sw_val=0x%04X brk=0x%04X\n",
                           (unsigned)(p - 1u), (unsigned)sw_val, (unsigned)brk_pc);
                }
                for (int blk = 0; blk < 64; blk++) {
                    if (p >= VM38CD_RAM_SIZE) { st = VM38CD_ERR_MEM_OOB; break; }
                    uint8_t hdr = vm->ram[p++];
                    uint16_t cnt_raw = (uint16_t)(hdr & 0x1Fu);
                    if (cnt_raw == 0x1Fu) {
                        if (p >= VM38CD_RAM_SIZE) { st = VM38CD_ERR_MEM_OOB; break; }
                        cnt_raw = vm->ram[p++];
                    }
                    uint16_t max_delta = (uint16_t)(cnt_raw & 0x7Fu);
                    uint16_t base_lo = 0, base_hi = 0;
                    if (cnt_raw & 0x80u) {
                        base_lo = rd_le16(vm->ram + p); p += 2;
                        base_hi = rd_le16(vm->ram + p); p += 2;
                    } else if (hdr & 0x40u) {
                        base_lo = rd_le16(vm->ram + p); p += 2;
                    } else {
                        base_lo = vm->ram[p++];
                    }
                    if (vm->trace) {
                        printf("    [SW-BLK] base=0x%04X..0x%04X (cnt=%u)\n",
                               (unsigned)base_lo, (unsigned)(base_lo + max_delta), (unsigned)(max_delta + 1u));
                    }
                    uint16_t delta = (uint16_t)(sw_val - base_lo);
                    if (base_hi == 0u && sw_val >= base_lo && delta <= max_delta) {
                        uint16_t disp;
                        if (hdr & 0x20u) {
                            disp = rd_le16(vm->ram + p + (uint32_t)delta * 2u);
                        } else {
                            disp = (uint16_t)(0xFF00u | (uint16_t)vm->ram[p + delta]);
                        }
                        uint16_t tgt_off = (uint16_t)(base_si + disp);
                        p = mod->seg_base + (uint32_t)tgt_off;
                        break;
                    }
                    uint32_t skip = (uint32_t)(max_delta + 1u);
                    if (hdr & 0x20u) skip <<= 1;
                    p += skip;
                    if (hdr & 0x80u) break;
                }
            }
        } else if (op == 0xDDu || op == 0xDEu) {
            /* RET / probe-mode early-exit RET_W */
            bool has_ret = (vm->osp > fr->saved_osp);
            uint16_t rv = 0;
            if (op == 0xDEu || has_ret) {
                if ((st = pop_w(vm, &rv)) != VM38CD_OK) return st;
            }
            vm->osp = fr->saved_osp;
            vm->sp = fr->saved_sp;
            vm->depth--;
            if (vm->depth > 0) {
                vm->bp = vm->frames[vm->depth - 1].bp;
            }
            if (op == 0xDEu || has_ret) {
                if ((st = push_w(vm, rv)) != VM38CD_OK) return st;
            }
            continue;
        } else if (op == 0xDFu) {
            /* CMP_U16 / CMP_W (signed comparison flags for JL/JLE/JG/JGE) */
            if ((st = pop_w(vm, &w2)) == VM38CD_OK && (st = pop_w(vm, &w1)) == VM38CD_OK) {
                vm->cmp_a = (int32_t)(int16_t)w1;
                vm->cmp_b = (int32_t)(int16_t)w2;
                vm->cmp_unsigned = false;
                vm->cmp_valid = true;
            }
        } else if (op == 0xE0u) {
            /* SWAP_W */
            if (vm->osp < 2) return VM38CD_ERR_STACK_UNDERFLOW;
            uint16_t t = vm->ostk[vm->osp - 1];
            vm->ostk[vm->osp - 1] = vm->ostk[vm->osp - 2];
            vm->ostk[vm->osp - 2] = t;
        } else if (op == 0xE1u) {
            /* IDX_W: &base[idx] */
            if ((st = pop_w(vm, &w2)) == VM38CD_OK && (st = pop_w(vm, &w1)) == VM38CD_OK) {
                st = push_w(vm, (uint16_t)(w1 + w2 * 2u));
            }
        } else if (op == 0xE2u) {
            /* CMP_S32 */
            if ((st = pop_l(vm, &l2)) == VM38CD_OK && (st = pop_l(vm, &l1)) == VM38CD_OK) {
                vm->cmp_a = (int32_t)l1;
                vm->cmp_b = (int32_t)l2;
                vm->cmp_unsigned = false;
                vm->cmp_valid = true;
            }
        } else if (op == 0xE3u) {
            /* ADD_L */
            if ((st = pop_l(vm, &l2)) == VM38CD_OK && (st = pop_l(vm, &l1)) == VM38CD_OK) {
                st = push_l(vm, l1 + l2);
            }
        } else if (op == 0xE4u) {
            /* SUB_L */
            if ((st = pop_l(vm, &l2)) == VM38CD_OK && (st = pop_l(vm, &l1)) == VM38CD_OK) {
                st = push_l(vm, l1 - l2);
            }
        } else if (op == 0xE5u) {
            /* CWD: int16 -> int32 */
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) {
                st = push_l(vm, (uint32_t)(int32_t)(int16_t)w1);
            }
        } else if (op == 0xE6u) {
            /* Extended 0xE6 prefix */
            uint8_t sub = vm->ram[p++];
            int cur_depth = vm->depth;
            st = exec_ext_e6(vm, fr, sub, &p);
            if (st == VM38CD_YIELD) {
                fr->ip_lin = p;
                return VM38CD_YIELD;
            }
            if (st != VM38CD_OK) return st;
            if (vm->depth != cur_depth) {
                /* Frame pushed (CALLF_N/CALLN_N) or popped (RET_L):
                 * if pushed, update caller's return ip_lin before continuing */
                if (vm->depth > cur_depth) {
                    vm->frames[cur_depth - 1].ip_lin = p;
                }
                continue;
            }
        } else if (op == 0xE8u) {
            /* LDB_G */
            uint8_t idx = vm->ram[p++];
            st = push_w(vm, vm38cd_rd8(vm, vm->ds, resolve_meta_global_off(vm, mod, idx)));
        } else if (op == 0xE9u) {
            /* STB_G */
            uint8_t idx = vm->ram[p++];
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) {
                vm38cd_wr8(vm, vm->ds, resolve_meta_global_off(vm, mod, idx), (uint8_t)(w1 & 0xFFu));
            }
        } else if (op == 0xEAu) {
            /* PUSH_PC_REL */
            uint8_t b = vm->ram[p++];
            uint16_t tgt_off = (uint16_t)((p - mod->seg_base) + b);
            st = push_w(vm, tgt_off);
        } else if (op == 0xEBu) {
            /* SUB_I -u8 */
            uint8_t b = vm->ram[p++];
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) st = push_w(vm, (uint16_t)(w1 - b));
        } else if (op == 0xECu) {
            /* LDB_FAR_FLD +u8 */
            uint8_t fld = vm->ram[p++];
            if ((st = pop_w(vm, &w1)) == VM38CD_OK && (st = pop_w(vm, &w2)) == VM38CD_OK) {
                st = push_w(vm, vm38cd_rd8(vm, w2, (uint16_t)(w1 + fld)));
            }
        } else if (op == 0xEDu) {
            /* LDW_FAR_FLD +(u8*2) */
            uint16_t fld = (uint16_t)vm->ram[p++] * 2u;
            if ((st = pop_w(vm, &w1)) == VM38CD_OK && (st = pop_w(vm, &w2)) == VM38CD_OK) {
                st = push_w(vm, vm38cd_rd16(vm, w2, (uint16_t)(w1 + fld)));
            }
        } else if (op == 0xEEu) {
            /* LDL_FAR_FLD +(u8*2) */
            uint16_t fld = (uint16_t)vm->ram[p++] * 2u;
            if ((st = pop_w(vm, &w1)) == VM38CD_OK && (st = pop_w(vm, &w2)) == VM38CD_OK) {
                st = push_l(vm, vm38cd_rd32(vm, w2, (uint16_t)(w1 + fld)));
            }
        } else if (op == 0xEFu) {
            /* JMP_IND */
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) {
                p = mod->seg_base + (uint32_t)w1;
            }
        } else if (op == 0xF0u) {
            /* CBW */
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) {
                st = push_w(vm, (uint16_t)(int16_t)(int8_t)(w1 & 0xFFu));
            }
        } else if (op == 0xF1u) {
            /* LDB_L */
            int loc = (int)vm->ram[p++] - 256;
            st = push_w(vm, vm38cd_rd8(vm, vm->ss, (uint16_t)((int)vm->bp + loc)));
        } else if (op == 0xF2u) {
            /* STB_L */
            int loc = (int)vm->ram[p++] - 256;
            if ((st = pop_w(vm, &w1)) == VM38CD_OK) {
                vm38cd_wr8(vm, vm->ss, (uint16_t)((int)vm->bp + loc), (uint8_t)(w1 & 0xFFu));
            }
        } else if (op == 0xF3u) {
            /* LDL_G */
            uint8_t idx = vm->ram[p++];
            st = push_l(vm, vm38cd_rd32(vm, vm->ds, resolve_meta_global_off(vm, mod, idx)));
        } else if (op >= 0xF4u && op <= 0xF6u) {
            /* JNZ_S */
            int d = (int)op * 2 - 0x1E7;
            if ((st = pop_w(vm, &w1)) == VM38CD_OK && w1 != 0u) {
                uint16_t tgt_off = (uint16_t)((int)(p - mod->seg_base) + d);
                p = mod->seg_base + (uint32_t)tgt_off;
            }
        } else if (op == 0xF7u) {
            /* LDL_L */
            int loc = ((int)vm->ram[p++] - 256) * 2;
            st = push_l(vm, vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + loc)));
        } else if (op == 0xF8u) {
            /* STL_L */
            int loc = ((int)vm->ram[p++] - 256) * 2;
            if ((st = pop_l(vm, &l1)) == VM38CD_OK) {
                vm38cd_wr32(vm, vm->ss, (uint16_t)((int)vm->bp + loc), l1);
            }
        } else if (op == 0xF9u) {
            /* LDL_ARG */
            int loc = (int)vm->ram[p++] * 2;
            st = push_l(vm, vm38cd_rd32(vm, vm->ss, (uint16_t)((int)vm->bp + loc)));
        } else if (op == 0xFAu) {
            /* LDW_ARG */
            int loc = (int)vm->ram[p++] * 2;
            st = push_w(vm, vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + loc)));
        } else if (op == 0xFBu) {
            /* STL_G */
            uint8_t idx = vm->ram[p++];
            if ((st = pop_l(vm, &l1)) == VM38CD_OK) {
                vm38cd_wr32(vm, vm->ds, resolve_meta_global_off(vm, mod, idx), l1);
            }
        } else if (op >= 0xFCu) {
            /* LDW_ARG short ([bp+6], [bp+8], [bp+10], [bp+12]) */
            int loc = (int)op * 2 - 0x1F2;
            st = push_w(vm, vm38cd_rd16(vm, vm->ss, (uint16_t)((int)vm->bp + loc)));
        } else {
            vm->last_bad_op = op;
            vm->last_bad_ext = 0;
            return VM38CD_ERR_UNHANDLED_OP;
        }

        if (st != VM38CD_OK) return st;
        fr->ip_lin = p;
    }

    if (!preserve_osp) {
        if (out_ret) {
            if (vm->osp >= start_osp + 2) {
                uint32_t rv = 0;
                (void)pop_l(vm, &rv);
                *out_ret = rv;
            } else if (vm->osp == start_osp + 1) {
                uint16_t rv = 0;
                (void)pop_w(vm, &rv);
                *out_ret = rv;
            } else {
                *out_ret = 0;
            }
        }
        vm->osp = start_osp;
    }
    return VM38CD_OK;
}

static Vm38cdStatus vm38cd_run_loop(Vm38cd *vm,
                                   int start_depth,
                                   int start_osp,
                                   uint32_t *out_ret) {
    return vm38cd_run_loop_ex(vm, start_depth, start_osp, out_ret, false);
}
#endif /* !VM38CD_DISABLE_INTERPRETER */

Vm38cdStatus vm38cd_call(Vm38cd *vm,
                         uint32_t func_lin,
                         const uint16_t *args,
                         uint8_t nargs,
                         uint32_t *out_ret) {
    if (!vm || !vm->loaded) return VM38CD_ERR_BAD_IMAGE;

    if (vm->exec_mode == VM38CD_EXEC_NATIVE_ONLY) {
        const Vm38cdNativeHook *hook = vm38cd_find_native_by_lin(vm, func_lin);
        if (!hook) return VM38CD_ERR_INTERP_DISABLED;
        uint32_t rv = 0u;
        vm->native_calls++;
        vm->native_dispatch_hits++;
        vm->steps++;
        Vm38cdStatus st = hook->fn(vm, args, nargs, &rv, hook->user_data);
        if (out_ret) *out_ret = rv;
        return st;
    }

#ifdef VM38CD_DISABLE_INTERPRETER
    (void)func_lin; (void)args; (void)nargs; (void)out_ret;
    return VM38CD_ERR_INTERP_DISABLED;
#else
    const Vm38cdFunc *entry = vm38cd_find_func(vm, func_lin);
    if (!entry) return VM38CD_ERR_FUNC_NOT_FOUND;

    int start_depth = vm->depth;
    int start_osp = vm->osp;
    uint16_t start_sp = vm->sp;
    uint16_t start_bp = vm->bp;
    vm->cmp_valid = false;

    Vm38cdStatus st = push_pcode_frame(vm, entry, args, nargs);
    if (st != VM38CD_OK) return st;

    vm->interp_exec_hits++;
    st = vm38cd_run_loop(vm, start_depth, start_osp, out_ret);
    if (st != VM38CD_OK && st != VM38CD_YIELD) {
        vm->depth = start_depth;
        vm->osp = start_osp;
        vm->sp = start_sp;
        vm->bp = start_bp;
    }
    return st;
#endif
}

Vm38cdStatus vm38cd_call_pcode_ostk(Vm38cd *vm,
                                    uint32_t func_lin,
                                    const uint16_t *args,
                                    uint8_t nargs) {
    if (!vm || !vm->loaded) return VM38CD_ERR_BAD_IMAGE;

    if (vm->exec_mode == VM38CD_EXEC_NATIVE_ONLY) {
        const Vm38cdNativeHook *hook = vm38cd_find_native_by_lin(vm, func_lin);
        if (!hook) return VM38CD_ERR_INTERP_DISABLED;
        uint32_t rv = 0u;
        vm->native_calls++;
        vm->native_dispatch_hits++;
        vm->steps++;
        Vm38cdStatus st = hook->fn(vm, args, nargs, &rv, hook->user_data);
        if (st == VM38CD_OK) {
            if (hook->ret_kind == VM38CD_RET_W16) {
                st = push_w(vm, (uint16_t)(rv & 0xFFFFu));
            } else if (hook->ret_kind == VM38CD_RET_L32) {
                st = push_w(vm, (uint16_t)(rv & 0xFFFFu));
                if (st == VM38CD_OK) st = push_w(vm, (uint16_t)((rv >> 16) & 0xFFFFu));
            }
        }
        return st;
    }

#ifdef VM38CD_DISABLE_INTERPRETER
    (void)func_lin; (void)args; (void)nargs;
    return VM38CD_ERR_INTERP_DISABLED;
#else
    const Vm38cdFunc *entry = vm38cd_find_func(vm, func_lin);
    if (!entry) return VM38CD_ERR_FUNC_NOT_FOUND;

    int start_depth = vm->depth;
    int start_osp = vm->osp;
    uint16_t start_sp = vm->sp;
    uint16_t start_bp = vm->bp;
    vm->cmp_valid = false;

    Vm38cdStatus st = push_pcode_frame(vm, entry, args, nargs);
    if (st != VM38CD_OK) return st;

    vm->interp_exec_hits++;
    st = vm38cd_run_loop_ex(vm, start_depth, start_osp, NULL, true);
    if (st != VM38CD_OK && st != VM38CD_YIELD) {
        vm->depth = start_depth;
        vm->osp = start_osp;
        vm->sp = start_sp;
        vm->bp = start_bp;
    }
    return st;
#endif
}

Vm38cdStatus vm38cd_start_resident(Vm38cd *vm,
                                   uint32_t func_lin,
                                   const uint16_t *args,
                                   uint8_t nargs,
                                   uint32_t *out_ret) {
    if (!vm || !vm->loaded) return VM38CD_ERR_BAD_IMAGE;
    if (vm->exec_mode != VM38CD_EXEC_VERIFY_INTERP) return VM38CD_ERR_INTERP_DISABLED;
#ifdef VM38CD_DISABLE_INTERPRETER
    (void)func_lin; (void)args; (void)nargs; (void)out_ret;
    return VM38CD_ERR_INTERP_DISABLED;
#else
    if (vm->res_active) vm38cd_abort_resident(vm);

    const Vm38cdFunc *entry = vm38cd_find_func(vm, func_lin);
    if (!entry) return VM38CD_ERR_FUNC_NOT_FOUND;

    if (vm->depth == 0) {
        vm->sp = 0xFE00u;
        vm->bp = 0xFE00u;
    }
    vm->res_entry_lin = func_lin;
    vm->res_base_depth = vm->depth;
    vm->res_base_osp = vm->osp;
    vm->res_active = true;
    vm->yielded_at_0efc = false;
    vm->yielded_at_kbd_hit = false;
    vm->yield_on_event_poll = true;
    vm->enable_switch_w = true;
    vm->enable_ret_quote = (func_lin == 0x1EF7Cu);
    vm->yield_count = 0u;
    vm->res_resume_count = 0u;
    vm->res_total_steps = 0u;
    vm->cmp_valid = false;

    Vm38cdStatus st = push_pcode_frame(vm, entry, args, nargs);
    if (st != VM38CD_OK) {
        vm->res_active = false;
        vm->yield_on_event_poll = false;
        vm->enable_switch_w = false;
        return st;
    }

    vm->interp_exec_hits++;
    st = vm38cd_run_loop(vm, vm->res_base_depth, vm->res_base_osp, out_ret);
    if (st != VM38CD_YIELD) {
        vm->res_active = false;
        vm->yielded_at_0efc = false;
    vm->yielded_at_kbd_hit = false;
        vm->yield_on_event_poll = false;
        vm->enable_switch_w = false;
    }
    return st;
#endif
}

Vm38cdStatus vm38cd_resume_resident(Vm38cd *vm, uint32_t *out_ret) {
    if (!vm || !vm->loaded) return VM38CD_ERR_BAD_IMAGE;
    if (vm->exec_mode != VM38CD_EXEC_VERIFY_INTERP) return VM38CD_ERR_INTERP_DISABLED;
#ifdef VM38CD_DISABLE_INTERPRETER
    (void)out_ret;
    return VM38CD_ERR_INTERP_DISABLED;
#else
    if (!vm->res_active || vm->depth <= vm->res_base_depth) {
        if (vm) vm->res_active = false;
        return VM38CD_OK;
    }
    if (vm->yielded_at_0efc) {
        if (!vm38cd_hal_try_consume_0efc_input(vm)) {
            return VM38CD_YIELD;
        }
        vm->yielded_at_0efc = false;
    vm->yielded_at_kbd_hit = false;
        vm->res_resume_count++;
    }
    if (vm->yielded_at_kbd_hit) {
        if (vm->key_head == vm->key_tail && vm->mouse_btn == 0u) {
            return VM38CD_YIELD;
        }
        vm->yielded_at_kbd_hit = false;
        vm->res_resume_count++;
        uint16_t kret = (vm->key_head != vm->key_tail) ? 1u : 0u;
        Vm38cdStatus pst = push_w(vm, kret);
        if (pst != VM38CD_OK) return pst;
    }
    vm->interp_exec_hits++;
    Vm38cdStatus st = vm38cd_run_loop(vm, vm->res_base_depth, vm->res_base_osp, out_ret);
    if (st != VM38CD_YIELD) {
        vm->res_active = false;
        vm->yielded_at_0efc = false;
    vm->yielded_at_kbd_hit = false;
        vm->yield_on_event_poll = false;
        vm->enable_switch_w = false;
    }
    return st;
#endif
}

void vm38cd_abort_resident(Vm38cd *vm) {
    if (!vm) return;
    if (vm->res_active) {
        vm->depth = vm->res_base_depth;
        vm->osp = vm->res_base_osp;
        if (vm->depth > 0) vm->bp = vm->frames[vm->depth - 1].bp;
        else { vm->sp = 0xFE00u; vm->bp = 0xFE00u; }
    }
    vm->res_active = false;
    vm->yielded_at_0efc = false;
    vm->yielded_at_kbd_hit = false;
    vm->yield_on_event_poll = false;
    vm->enable_switch_w = false;
}

bool vm38cd_is_resident_active(const Vm38cd *vm) {
    return (vm && vm->res_active && vm->depth > vm->res_base_depth);
}

Vm38cdStatus vm38cd_call_native(Vm38cd *vm,
                                uint16_t cs,
                                uint16_t ip,
                                const uint16_t *args,
                                uint8_t nargs,
                                uint32_t *out_ret) {
    if (!vm) return VM38CD_ERR_BAD_IMAGE;
    const Vm38cdNativeHook *hook = vm38cd_find_native(vm, cs, ip);
    if (!hook) {
        vm->last_unhandled_cs = cs;
        vm->last_unhandled_ip = ip;
        return VM38CD_ERR_UNHANDLED_NATIVE;
    }
    uint32_t rv = 0u;
    vm->native_calls++;
    Vm38cdStatus st = hook->fn(vm, args, nargs, &rv, hook->user_data);
    if (out_ret) *out_ret = rv;
    return st;
}

const char *vm38cd_status_str(Vm38cdStatus st) {
    switch (st) {
        case VM38CD_OK:                   return "OK";
        case VM38CD_ERR_IO:               return "IO_ERROR";
        case VM38CD_ERR_BAD_IMAGE:        return "BAD_IMAGE";
        case VM38CD_ERR_FUNC_NOT_FOUND:   return "FUNC_NOT_FOUND";
        case VM38CD_ERR_UNHANDLED_OP:     return "UNHANDLED_OP";
        case VM38CD_ERR_UNHANDLED_NATIVE: return "UNHANDLED_NATIVE";
        case VM38CD_ERR_STACK_OVERFLOW:   return "STACK_OVERFLOW";
        case VM38CD_ERR_STACK_UNDERFLOW:  return "STACK_UNDERFLOW";
        case VM38CD_ERR_CALL_DEPTH:       return "CALL_DEPTH";
        case VM38CD_ERR_STEP_LIMIT:       return "STEP_LIMIT";
        case VM38CD_ERR_DIV_ZERO:         return "DIV_ZERO";
        case VM38CD_ERR_MEM_OOB:          return "MEM_OOB";
        case VM38CD_YIELD:                return "YIELD";
        case VM38CD_ERR_INTERP_DISABLED:  return "INTERP_DISABLED";
        default:                          return "UNKNOWN";
    }
}
