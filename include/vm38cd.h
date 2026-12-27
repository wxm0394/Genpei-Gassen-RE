#ifndef YPHZ_VM38CD_H
#define YPHZ_VM38CD_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "scenario.h"
#include "input.h"
#include "fmdrv.h"

/* ============================================================================
 * Native 38CD (Microsoft C 7.0 16-bit P-Code) Virtual Machine for Main.exe
 *
 * Unpacks games/yphz/Main.exe directly in C into a 1 MB real-mode address
 * space, maps Sndata.gp / Scenario tables to their exact real-mode segments,
 * discovers all 27 P-Code modules and 2,118 functions, and executes original
 * 38CD primary + 0xE6 extended P-Code with C11 43B3/3B1A data & PC-98 HAL
 * (hal_video / input / fmdrv) thunk bridges.
 * ============================================================================ */

#define VM38CD_RAM_SIZE         0x100000u /* 1 MB flat real-mode address space */
#define VM38CD_BASE_SEG         0x1055u
#define VM38CD_VM_SEG           0x38CDu
#define VM38CD_VM_LIN           (VM38CD_VM_SEG << 4)
#define VM38CD_DGROUP_SEG       0x619Fu
#define VM38CD_DGROUP_LIN       (VM38CD_DGROUP_SEG << 4)

/* Exact Main.exe real-mode segments for Sndata & live battle tables */
#define VM38CD_OFFICER_SEG      0x556Fu   /* 400 x 71B (0x47) at 0x556F0 */
#define VM38CD_CLAN_SEG         0x5C5Eu   /*  16 x 20B (0x14) at 0x5C5E0 */
#define VM38CD_CASTLE_SEG       0x5C72u   /*  39 x 76B (0x4C) at 0x5C720 */
#define VM38CD_UNIT_SEG         0x5F81u   /*  81 x 22B (0x16) at 0x5F810 */

#define VM38CD_OFFICER_STRIDE   0x47u
#define VM38CD_CLAN_STRIDE      0x14u
#define VM38CD_CASTLE_STRIDE    0x4Cu
#define VM38CD_UNIT_STRIDE      0x16u

#define VM38CD_MAX_OFFICERS     400
#define VM38CD_MAX_CLANS        16
#define VM38CD_MAX_CASTLES      39
#define VM38CD_MAX_UNITS        81

/* Key verified DGROUP (DS = 0x619F) global offsets */
#define VM38CD_DS_MONTH         0x3968u
#define VM38CD_DS_YEAR          0x396Au
#define VM38CD_DS_DATE_FLAGS    0x8EFEu
#define VM38CD_DS_AI_CTX        0x9202u
#define VM38CD_DS_AI_CASTLE     0x9212u
#define VM38CD_DS_MAINEVT_FP    0x9348u
#define VM38CD_DS_EVT_FLAGS     0x934Au

#define VM38CD_MAX_MODULES      64
#define VM38CD_MAX_FUNCS        4096
#define VM38CD_MAX_NATIVES      3072
#define VM38CD_MAX_CALL_DEPTH   64
#define VM38CD_OSTK_SIZE        256
#define VM38CD_DEFAULT_STEPS    200000u
#define VM38CD_KEY_QUEUE_CAP    16
#define VM38CD_EVENT_CHOICE_FLAG 0x8000u /* High-bit tag in key_queue for 3B1A:0EFC menu index (0..32766, 0xFFFF=cancel) */
#define VM38CD_UI_OPS_CAP       64
#define VM38CD_MAX_UNHANDLED    128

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
    VM38CD_ERR_MEM_OOB,
    VM38CD_YIELD,
    VM38CD_ERR_INTERP_DISABLED
} Vm38cdStatus;

typedef enum {
    VM38CD_EXEC_NATIVE_ONLY   = 0, /* Default: pure native C execution; bytecode interpreter disabled */
    VM38CD_EXEC_VERIFY_INTERP = 1  /* Standalone verification mode: allow VM38CD P-Code interpreter */
} Vm38cdExecMode;

typedef enum {
    VM38CD_RET_VOID = 0,
    VM38CD_RET_W16  = 1,
    VM38CD_RET_L32  = 2
} Vm38cdRetKind;

typedef struct Vm38cd Vm38cd;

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
    uint32_t lin;
    uint32_t code_lin;
    uint16_t seg;
    uint16_t off;
    uint8_t  frame_idx;
    uint16_t bx_init;
    int      mod_index;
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

typedef struct {
    uint16_t cs;
    uint16_t ip;
    uint32_t count;
    uint8_t  est_nargs;
} Vm38cdUnhandled;

/* Recorded PC-98 3B1A:* native UI display list operation */
typedef enum {
    VM38CD_UI_OP_CLEAR = 0,
    VM38CD_UI_OP_BOX   = 1,
    VM38CD_UI_OP_TEXT  = 2,
    VM38CD_UI_OP_FADE  = 3
} Vm38cdUiOpKind;

typedef struct {
    Vm38cdUiOpKind kind;
    int16_t        x;
    int16_t        y;
    int16_t        w;
    int16_t        h;
    uint8_t        fg;
    uint8_t        bg;
    char           text[96]; /* Raw PC-98 Shift-JIS / ASCII read from Main.exe DS */
} Vm38cdUiOp;

/* PC-98 Host HAL bindings attached to the 38CD VM */
typedef struct {
    Scenario    *scenario;      /* Optional live C Scenario for bidirectional sync */
    InputState  *input;         /* Optional SDL2 InputState for key/mouse thunks   */
    FmdrvPlayer *fmdrv;         /* Optional OPL2 FMDRV player for BGM/SE thunks    */
    bool         video_enabled; /* Forward video thunks to hal_video when true     */
    bool         se_enabled;    /* Forward OPL2 SE triggers to fmdrv_play_se       */
} Vm38cdHal;

struct Vm38cd {
    uint8_t       *ram; /* 1 MB heap-allocated flat real-mode memory */
    bool           loaded;
    bool           sndata_mapped;

    Vm38cdModule   modules[VM38CD_MAX_MODULES];
    int            module_count;

    Vm38cdFunc     funcs[VM38CD_MAX_FUNCS];
    int            func_count;

    Vm38cdNativeHook natives[VM38CD_MAX_NATIVES];
    int              native_count;

    /* Host HAL bindings & headless telemetry */
    Vm38cdHal      hal;
    uint32_t       rng_state;
    uint16_t       event_flags;
    uint16_t       key_queue[VM38CD_KEY_QUEUE_CAP];
    int            key_head;
    int            key_tail;
    uint32_t       hal_video_ops;
    uint32_t       hal_input_ops;
    uint32_t       hal_audio_ops;
    uint32_t       ui_box_draws;
    uint32_t       ui_text_draws;
    uint32_t       ui_fade_ops;
    uint16_t       last_bgm_track;
    uint16_t       last_se_id;
    uint16_t       last_key_code;
    uint16_t       last_menu_choice;
    char           last_ui_text[128];
    Vm38cdUiOp     ui_ops[VM38CD_UI_OPS_CAP];
    int            ui_ops_count;
    uint32_t       ui_ops_total;

    /* CPU / Stack Machine Registers */
    uint16_t       ds;
    uint16_t       ss;
    uint16_t       sp;
    uint16_t       bp;
    uint32_t       tmp;
    uint16_t       tmp_seg;

    /* Comparison state */
    bool           cmp_valid;
    bool           cmp_unsigned;
    int32_t        cmp_a;
    int32_t        cmp_b;

    /* Expression operand stack */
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
    /* Unhandled native CS:IP probe log (for incremental thunk discovery) */
    bool             probe_mode;
    bool             enable_switch_w;
    bool             enable_ret_quote; /* 0x7F RetQuote: no-op on fall-through (enabled for 0x1EF7C) */
    uint32_t         switch_dispatches;
    /* Cooperative resident Main.exe coroutine state (3B1A:0EFC yield + 0xDE SWITCH_W) */
    bool             yield_on_event_poll;
    bool             res_active;
    bool             yielded_at_0efc;
    bool             yielded_at_kbd_hit;
    uint16_t         mouse_x;
    uint16_t         mouse_y;
    uint16_t         mouse_btn;
    int16_t          map_scroll_x;
    int16_t          map_scroll_y;
    uint32_t         hal_table_loads;
    uint32_t         hal_list_sorts;
    void            *msg_file;
    const uint8_t   *msg_stream_ptr;
    size_t           msg_stream_len;
    size_t           msg_stream_pos;
    uint16_t         msg_last_id;
    uint32_t         msg_bytes_read;
    uint32_t         msg_decoded_count;
    uint32_t         msg_fmt_subs;
    uint16_t         msg_ctx_castle_id;
    uint16_t         msg_ctx_officer_id;
    uint16_t         msg_ctx_officer2_id;
    uint32_t         msg_ctx_value;
    uint32_t         msg_ctx_value2;
    char             msg_ctx_str1[48];
    char             msg_ctx_str2[48];
    char             msg_last_text[256];
    uint32_t         res_entry_lin;
    int              res_base_depth;
    int              res_base_osp;
    uint32_t         yield_count;
    uint32_t         res_resume_count;
    uint32_t         res_total_steps;
    char             user_savedata_path[128];
    Vm38cdUnhandled  unhandled[VM38CD_MAX_UNHANDLED];
    int              unhandled_count;

    Vm38cdExecMode exec_mode;
    uint64_t       native_dispatch_hits;
    uint64_t       interp_exec_hits;

    bool           trace;
};

/* Lifecycle & execution mode (default: VM38CD_EXEC_NATIVE_ONLY) */
bool           vm38cd_init(Vm38cd *vm);
void           vm38cd_destroy(Vm38cd *vm);
void           vm38cd_set_exec_mode(Vm38cd *vm, Vm38cdExecMode mode);
Vm38cdExecMode vm38cd_get_exec_mode(const Vm38cd *vm);
const char    *vm38cd_exec_mode_str(Vm38cdExecMode mode);
bool           vm38cd_interpreter_compiled_in(void);

/* Unpack games/yphz/Main.exe into 1 MB real-mode RAM and discover all modules/functions. */
Vm38cdStatus vm38cd_load_main_exe(Vm38cd *vm, const char *exe_path);

/* Map Sndata.gp raw scenario block (0..3) directly into 0x556F/0x5C5E/0x5C72 + DGROUP. */
bool vm38cd_map_sndata_file(Vm38cd *vm, const char *sndata_path, int scenario_idx);

/* Bidirectional Scenario <-> Main.exe real-mode RAM synchronization. */
bool vm38cd_map_scenario(Vm38cd *vm, const Scenario *sc);
bool vm38cd_sync_scenario_from_ram(const Vm38cd *vm, Scenario *sc);

/* Populate a battle unit/regiment slot (0..80) in 0x5F81:0000. */
bool vm38cd_set_unit(Vm38cd *vm,
                     int unit_id,
                     uint16_t officer_id,
                     uint16_t faction_id,
                     uint16_t troops,
                     uint16_t morale,
                     uint16_t flags);

/* Direct 0x5C72 Castle setters matching Main.exe 43B3 clamp rules. */
void vm38cd_castle_set_gold(Vm38cd *vm, int castle_id, int value);
void vm38cd_castle_set_troops(Vm38cd *vm, int castle_id, int value);
void vm38cd_castle_set_training(Vm38cd *vm, int castle_id, int value);
void vm38cd_castle_set_morale(Vm38cd *vm, int castle_id, int value);

/* PC-98 Host HAL binding & synthetic headless input queue. */
void vm38cd_attach_hal(Vm38cd *vm, const Vm38cdHal *hal);
bool vm38cd_hal_push_key(Vm38cd *vm, uint16_t key_code);
bool vm38cd_hal_push_menu_choice(Vm38cd *vm, uint16_t choice);
void vm38cd_hal_push_mouse_click(Vm38cd *vm, uint16_t x, uint16_t y, uint16_t btn);
Vm38cdStatus vm38cd_hal_strat_select_castle(Vm38cd *vm, uint16_t castle_id, uint16_t mx, uint16_t my);
bool vm38cd_hal_attach_messages(Vm38cd *vm, const char *message_gp_path);
void vm38cd_hal_detach_messages(Vm38cd *vm);
void vm38cd_hal_set_msg_context(Vm38cd *vm,
                                uint16_t castle_id,
                                uint16_t officer_id,
                                uint16_t officer2_id,
                                uint32_t val1,
                                uint32_t val2,
                                const char *str1,
                                const char *str2);
size_t vm38cd_hal_format_msg_buf(Vm38cd *vm, const char *in, char *out, size_t out_cap);
void vm38cd_ui_clear_ops(Vm38cd *vm);
int  vm38cd_ui_replay_to_hal_video(const Vm38cd *vm, int vx, int vy, int vw, int vh);

/* Function lookup */
const Vm38cdFunc *vm38cd_find_func(const Vm38cd *vm, uint32_t lin);
const Vm38cdFunc *vm38cd_find_func_segoff(const Vm38cd *vm, uint16_t seg, uint16_t off);

/* Native 8086 thunk registration */
bool vm38cd_register_native(Vm38cd *vm,
                            uint16_t cs,
                            uint16_t ip,
                            Vm38cdNativeFn fn,
                            uint8_t nargs,
                            Vm38cdRetKind ret_kind,
                            const char *name,
                            void *user_data);

void vm38cd_register_default_natives(Vm38cd *vm);
void vm38cd_register_data_thunks(Vm38cd *vm);
void vm38cd_register_hal_thunks(Vm38cd *vm);

/* Real-mode memory helpers */
uint8_t  vm38cd_rd8(const Vm38cd *vm, uint16_t seg, uint16_t off);
uint16_t vm38cd_rd16(const Vm38cd *vm, uint16_t seg, uint16_t off);
uint32_t vm38cd_rd32(const Vm38cd *vm, uint16_t seg, uint16_t off);
void     vm38cd_wr8(Vm38cd *vm, uint16_t seg, uint16_t off, uint8_t v);
void     vm38cd_wr16(Vm38cd *vm, uint16_t seg, uint16_t off, uint16_t v);
void     vm38cd_wr32(Vm38cd *vm, uint16_t seg, uint16_t off, uint32_t v);

/* Execute a discovered P-Code function */
Vm38cdStatus vm38cd_call(Vm38cd *vm,
                         uint32_t func_lin,
                         const uint16_t *args,
                         uint8_t nargs,
                         uint32_t *out_ret);

/* Execute a P-Code sub-function sharing the caller's operand stack (vm->ostk/vm->osp) */
Vm38cdStatus vm38cd_call_pcode_ostk(Vm38cd *vm,
                                    uint32_t func_lin,
                                    const uint16_t *args,
                                    uint8_t nargs);

/* Cooperative resident Main.exe main loop (3B1A:0EFC yield + 0xDE SWITCH_W) */
Vm38cdStatus vm38cd_start_resident(Vm38cd *vm,
                                   uint32_t func_lin,
                                   const uint16_t *args,
                                   uint8_t nargs,
                                   uint32_t *out_ret);
Vm38cdStatus vm38cd_resume_resident(Vm38cd *vm, uint32_t *out_ret);
void         vm38cd_abort_resident(Vm38cd *vm);
bool         vm38cd_is_resident_active(const Vm38cd *vm);
bool         vm38cd_hal_try_consume_0efc_input(Vm38cd *vm);

Vm38cdStatus vm38cd_call_native(Vm38cd *vm,
                                uint16_t cs,
                                uint16_t ip,
                                const uint16_t *args,
                                uint8_t nargs,
                                uint32_t *out_ret);

void vm38cd_clear_unhandled(Vm38cd *vm);
void vm38cd_print_unhandled(const Vm38cd *vm);


/* Top-level Main.exe 38CD Campaign Main Loop state */
typedef struct {
    Vm38cd   *vm;
    Scenario *sc;
    int       scenario_idx;
    uint16_t  year;
    uint16_t  month;
    uint32_t  turns_completed;
    uint32_t  total_pcode_calls;
    uint32_t  total_pcode_ok;
    uint32_t  total_battles;
    uint16_t  active_clans;
    uint16_t  minamoto_castles;
    uint16_t  taira_castles;
    uint32_t  total_troops;
    bool      victory;
    uint16_t  winner_clan;
    char      last_headline[128];
} Vm38cdCampaign;

bool vm38cd_campaign_init(Vm38cdCampaign *camp, Vm38cd *vm, Scenario *sc, int scenario_idx);
bool vm38cd_campaign_step_month(Vm38cdCampaign *camp);

const char *vm38cd_status_str(Vm38cdStatus st);

#endif /* YPHZ_VM38CD_H */
