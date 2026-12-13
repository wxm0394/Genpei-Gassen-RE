#ifndef YPHZ_VM38CD_H
#define YPHZ_VM38CD_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* ============================================================================
 * Native 38CD (Microsoft C 7.0 16-bit P-Code) Virtual Machine for Main.exe
 *
 * Unpacks games/yphz/Main.exe directly in C into a 1 MB real-mode address
 * space (BASE_SEG=0x1055, DGROUP_SEG=0x619F, VM_SEG=0x38CD), discovers all
 * 27 P-Code modules and 2,118 functions from the live image, and executes
 * original 38CD primary + 0xE6 extended P-Code bytecode with a C11 native
 * 8086 thunk bridge.
 * ============================================================================ */

#define VM38CD_RAM_SIZE         0x100000u /* 1 MB flat real-mode address space */
#define VM38CD_BASE_SEG         0x1055u
#define VM38CD_DGROUP_SEG       0x619Fu
#define VM38CD_DGROUP_LIN       (VM38CD_DGROUP_SEG << 4)
#define VM38CD_VM_SEG           0x38CDu
#define VM38CD_VM_LIN           (VM38CD_VM_SEG << 4)

#define VM38CD_MAX_MODULES      64
#define VM38CD_MAX_FUNCS        4096
#define VM38CD_MAX_NATIVES      256
#define VM38CD_MAX_CALL_DEPTH   64
#define VM38CD_OSTK_SIZE        256
#define VM38CD_DEFAULT_STEPS    200000u

typedef enum {
    VM38CD_OK = 0,
    VM38CD_ERR_IO,
    VM38CD_ERR_BAD_IMAGE,
    VM38CD_ERR_FUNC_NOT_FOUND,
    VM38CD_ERR_UNHANDLED_OP,
    VM38CD_ERR_UNHANDLED_NATIVE,
    VM38CD_ERR_STACK_OVERFLOW,
    VM38CD_ERR_STACK_UNDERFLOW,
    VM38CD_ERR_CALL_DEPTH,
    VM38CD_ERR_STEP_LIMIT,
    VM38CD_ERR_DIV_ZERO,
    VM38CD_ERR_MEM_OOB
} Vm38cdStatus;

typedef enum {
    VM38CD_RET_VOID = 0,
    VM38CD_RET_W16  = 1,
    VM38CD_RET_L32  = 2
} Vm38cdRetKind;

typedef struct Vm38cd Vm38cd;

/* Native 8086 export thunk callback.
 * args[0] = top-of-stack argument ([bp+6]), args[1] = next ([bp+8]), ...
 * Returns VM38CD_OK on success; write 16-bit/32-bit result to *out_ret. */
typedef Vm38cdStatus (*Vm38cdNativeFn)(Vm38cd *vm,
                                       const uint16_t *args,
                                       uint8_t nargs,
                                       uint32_t *out_ret,
                                       void *user_data);

typedef struct {
    int      index;
    uint16_t seg;
    uint32_t seg_base;
    uint32_t tramp_lin;
    uint32_t hdr_lin;
    uint16_t hdr_off;
    uint16_t meta_off;
    uint16_t far_tbl_off;
    int      func_count;
} Vm38cdModule;

typedef struct {
    uint32_t lin;       /* Entry stub linear address (0xE8 rel16) */
    uint32_t code_lin;  /* First P-Code bytecode byte (lin + 6)   */
    uint16_t seg;
    uint16_t off;       /* lin - seg_base                         */
    uint8_t  frame_idx; /* Local frame size index byte            */
    uint16_t bx_init;   /* Per-function BX literal/slot base      */
    int      mod_index; /* Index into vm->modules[]               */
} Vm38cdFunc;

typedef struct {
    uint16_t       cs;
    uint16_t       ip;
    uint8_t        nargs;
    Vm38cdRetKind  ret_kind;
    Vm38cdNativeFn fn;
    void          *user_data;
    char           name[48];
} Vm38cdNativeHook;

typedef struct {
    const Vm38cdFunc *fn;
    uint32_t          ip_lin;
    uint16_t          bp;
    uint16_t          saved_sp;
    int               saved_osp;
    bool              is_local_call;
} Vm38cdFrame;

struct Vm38cd {
    uint8_t       *ram; /* 1 MB heap-allocated flat real-mode memory */
    bool           loaded;

    Vm38cdModule   modules[VM38CD_MAX_MODULES];
    int            module_count;

    Vm38cdFunc     funcs[VM38CD_MAX_FUNCS];
    int            func_count;

    Vm38cdNativeHook natives[VM38CD_MAX_NATIVES];
    int              native_count;

    /* CPU / Stack Machine Registers */
    uint16_t       ds;
    uint16_t       ss;
    uint16_t       sp;
    uint16_t       bp;
    uint32_t       tmp;       /* 16/32-bit temp register */
    uint16_t       tmp_seg;   /* far temp segment */

    /* Comparison state (for CMP_U16 / CMP_S32 / CMP_U32 -> JL/JLE/JG/JGE/JE/JNE) */
    bool           cmp_valid;
    bool           cmp_unsigned;
    int32_t        cmp_a;
    int32_t        cmp_b;

    /* Expression operand stack (16-bit words; 32-bit values stored lo then hi) */
    uint16_t       ostk[VM38CD_OSTK_SIZE];
    int            osp;

    /* Call stack */
    Vm38cdFrame    frames[VM38CD_MAX_CALL_DEPTH];
    int            depth;

    /* Execution stats & diagnostics */
    uint32_t       steps;
    uint32_t       max_steps;
    uint32_t       native_calls;
    uint32_t       pcode_calls;
    uint8_t        last_bad_op;
    uint8_t        last_bad_ext;
    uint16_t       last_unhandled_cs;
    uint16_t       last_unhandled_ip;
    uint32_t       last_ip_lin;
    bool           trace;
};

/* Lifecycle */
bool vm38cd_init(Vm38cd *vm);
void vm38cd_destroy(Vm38cd *vm);

/* Unpack games/yphz/Main.exe into 1 MB real-mode RAM and discover all modules/functions. */
Vm38cdStatus vm38cd_load_main_exe(Vm38cd *vm, const char *exe_path);

/* Lookup discovered P-Code function by linear entry address (e.g. 0x18E42, 0x26FEE). */
const Vm38cdFunc *vm38cd_find_func(const Vm38cd *vm, uint32_t lin);
const Vm38cdFunc *vm38cd_find_func_segoff(const Vm38cd *vm, uint16_t seg, uint16_t off);

/* Native 8086 thunk registration (intercepts CALLN/CALLF to cs:ip). */
bool vm38cd_register_native(Vm38cd *vm,
                            uint16_t cs,
                            uint16_t ip,
                            Vm38cdNativeFn fn,
                            uint8_t nargs,
                            Vm38cdRetKind ret_kind,
                            const char *name,
                            void *user_data);

/* Register verified default 8086 math/utility thunks (3B1A:597E, 3B1A:5A38, etc.). */
void vm38cd_register_default_natives(Vm38cd *vm);

/* Real-mode memory helpers (bounds-checked against 1 MB RAM). */
uint8_t  vm38cd_rd8(const Vm38cd *vm, uint16_t seg, uint16_t off);
uint16_t vm38cd_rd16(const Vm38cd *vm, uint16_t seg, uint16_t off);
uint32_t vm38cd_rd32(const Vm38cd *vm, uint16_t seg, uint16_t off);
void     vm38cd_wr8(Vm38cd *vm, uint16_t seg, uint16_t off, uint8_t v);
void     vm38cd_wr16(Vm38cd *vm, uint16_t seg, uint16_t off, uint16_t v);
void     vm38cd_wr32(Vm38cd *vm, uint16_t seg, uint16_t off, uint32_t v);

/* Execute a discovered P-Code function at linear address `func_lin` with `nargs`
 * 16-bit arguments (args[0] -> [bp+6], args[1] -> [bp+8], ...).
 * Returns VM38CD_OK and writes 16/32-bit return value to *out_ret (if non-NULL). */
Vm38cdStatus vm38cd_call(Vm38cd *vm,
                         uint32_t func_lin,
                         const uint16_t *args,
                         uint8_t nargs,
                         uint32_t *out_ret);

const char *vm38cd_status_str(Vm38cdStatus st);

#endif /* YPHZ_VM38CD_H */
