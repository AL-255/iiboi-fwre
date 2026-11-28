/**
 * @file waveform_math.c
 * @brief Tektronix 11801 Executive Processor — Bank 1 Waveform Math Engine,
 *        Boxcar Smoothing Filter, LL(1) Expression Parser & Unit Formatters.
 *
 * Physical ROM Regions:
 *   0x822B0 .. 0x83700 (U620/U720): Class 12 (822B) & Class 15 (828F)
 *                                   Waveform Scaling & Measurement Descriptors
 *   0x8A392 .. 0x8A3F5 (U620/U720): Engineering-notation unit format strings
 *                                   (%6EV/div, %6Es/div, %6EHz/div, etc.)
 *   0x8B510 .. 0x8F0DF (U620/U720): 80287 FPU waveform math & cursor helpers
 *   0x951B0 .. 0x95BDD (U620/U720): 1D Boxcar smoothing filter (951B:08C1)
 *   0x9981C            (U620/U720): "1-2-5 Step" vertical/horizontal stepping
 *   0x9BE70 .. 0x9F500 (U620/U720): Class 10 (9BE7), Class 5 (9CBA), Class 1
 *                                   (9E98) Trace / Window / Averaging Labels
 *   0xA14DE .. 0xA195F (U612/U712): Class 9 (A15F) Math Expression Functions
 *                                   ("Signum(", "Smooth(", "Filter(")
 *   0xC1900 .. 0xC389F (U600/U700): LL(1) Stack-Driven Math Expression Parser
 *
 * Architecture: Intel 80286 Real Mode + 80287 FPU, Intel iC-86 large model.
 */

#include <stdint.h>
#include <stddef.h>
#include "../include/hw_regs.h"

/* ============================================================================
 * External Common ROM & Bank 1 Prototypes
 * ============================================================================ */
extern void     memcpy_words(void *dst, const void *src, uint16_t count); /* F7DE:0053 (F7E33) */
extern void     fill_invalid_wfm(int16_t *dst, uint16_t count);           /* F7DE:008B (F7E6B) */
extern void     fpu_check_exception(void);                                /* F9CA:0011 (F9CB1) */
extern int16_t  fpu_round_to_int16(double val);                           /* F9CA:0083 (F9D23) */
extern char    *sprintf_fmt(char *dst, const char *fmt, ...);             /* F8BE:0000 (F8BE0) */

/* Sliding-window boxcar accumulators in segment CDF5 (Bank 1, U600/U700) */
extern int32_t  boxcar_init_edge(const int16_t *src, int16_t *dst,
                                 int16_t half_win, int16_t win_width);    /* CDF5:02C8 */
extern int32_t  boxcar_slide_core(const int16_t *src, int16_t *dst,
                                  int16_t win_width, int32_t running_sum,
                                  int16_t count);                         /* CDF5:0252 */
extern void     boxcar_finish_edge(const int16_t *src, int16_t *dst,
                                   int16_t half_win, int16_t win_width,
                                   int32_t running_sum);                  /* CDF5:034B */

/* ============================================================================
 * 1. ROM Unit Scale & Math Expression String Tables
 * ============================================================================ */

/* Physical 0x8A392 .. 0x8A3EC: Engineering-notation %6E unit format strings */
typedef enum {
    UNIT_GENERIC_U  = 0,    /* "%6EU/div"  @ 0x8A392 */
    UNIT_NEWTONS    = 1,    /* "%6EN/div"  @ 0x8A39C */
    UNIT_VOLTS      = 2,    /* "%6EV/div"  @ 0x8A3A6 */
    UNIT_FEET       = 3,    /* "%6Eft/div" @ 0x8A3BA */
    UNIT_INCHES     = 4,    /* "%6EIn/div" @ 0x8A3C4 */
    UNIT_METERS     = 5,    /* "%6Em/div"  @ 0x8A3CE */
    UNIT_HERTZ      = 6,    /* "%6EHz/div" @ 0x8A3D8 */
    UNIT_SECONDS    = 7,    /* "%6Es/div"  @ 0x8A3E2 */
    UNIT_UNITLESS   = 8     /* "%6E /div"  @ 0x8A3EC */
} wfm_unit_id_t;

static const char *const STR_UNIT_DIV_FMTS[9] = {
    "%6EU/div",
    "%6EN/div",
    "%6EV/div",
    "%6Eft/div",
    "%6EIn/div",
    "%6Em/div",
    "%6EHz/div",
    "%6Es/div",
    "%6E /div"
};

/* Physical 0x9CB6E .. 0x9CB98: Trace / Averaging / Timebase Window Labels */
static const char STR_TRACE_AVG_DLY1[]  = "AVG(DLY1(";  /* 0x9CB6E */
static const char STR_TRACE_AVG_DLY2[]  = "AVG(DLY2(";  /* 0x9CB7B */
static const char STR_TRACE_ON_WIN[]    = " ON WIN";    /* 0x9CB88 */
static const char STR_TRACE_ON_MAIN[]   = " ON MAIN";   /* 0x9CB90 */

/* Physical 0xA14DE .. 0xA156F: Math Waveform Unary Operators */
static const char STR_MATH_SIGNUM[]     = "Signum(";    /* 0xA14DE */
static const char STR_MATH_SMOOTH[]     = "Smooth(";    /* 0xA153A */
static const char STR_MATH_FILTER[]     = "Filter(";    /* 0xA1568 */

/* ============================================================================
 * 2. 1D Moving-Average (Boxcar) Waveform Smoothing Filter (951B:08C1)
 * ============================================================================
 * Sentinel value -32768 (0x8000) in the last sample indicates an invalid /
 * unacquired waveform record. Otherwise applies a symmetric moving average
 * of width (2 * half_win + 1) across `len` signed 16-bit ADC/math samples.
 *
 * @param src       Input 16-bit waveform sample buffer
 * @param dst       Output 16-bit smoothed waveform buffer
 * @param half_win  Half-window radius N (window width = 2N + 1; 0 = passthrough)
 * @param len       Record length in samples (typically 512, 1024, 2048, 4096)
 */
#define WFM_SAMPLE_INVALID      ((int16_t)-32768)   /* 0x8000 sentinel */

void wfm_boxcar_smooth(const int16_t *src, int16_t *dst,
                       int16_t half_win, int16_t len)
{
    int16_t win_width;
    int16_t idx;
    int32_t running_sum;

    if (src[len - 1] == WFM_SAMPLE_INVALID) {
        fill_invalid_wfm(dst, (uint16_t)len);
        return;
    }

    if (half_win == 0) {
        memcpy_words(dst, src, (uint16_t)len);
        return;
    }

    /* Clamp half-window so (2 * half_win + 1) never exceeds record length */
    if ((len >> 1) <= half_win) {
        half_win = (int16_t)((len >> 1) - 1);
    }

    win_width   = (int16_t)(half_win * 2 + 1);
    running_sum = boxcar_init_edge(src, dst, half_win, win_width);
    idx         = (int16_t)(half_win + 1);

    if (idx < len) {
        if (idx < (len - half_win)) {
            running_sum = boxcar_slide_core(&src[(idx - half_win) - 1],
                                            &dst[idx],
                                            win_width,
                                            running_sum,
                                            (int16_t)(len - win_width));
            idx = (int16_t)(len - half_win);
        }
        if (idx < len) {
            boxcar_finish_edge(&src[(idx - half_win) - 1],
                               &dst[idx],
                               half_win,
                               win_width,
                               running_sum);
        }
    }
}

/* ============================================================================
 * 3. LL(1) Stack-Driven Math Waveform Expression Parser (C190:0000)
 * ============================================================================
 * Parses user-defined waveform math expressions (e.g. "AVG(DLY1(M1))",
 * "Smooth(M1 + M2)", "Filter(Signum(M3))") from a linked token stream into
 * an internal executable AST/postfix representation.
 *
 * Parse Table: 2D LL(1) table at offset 0x1BD0 (row stride = 0x40 bytes =
 * 16 token columns x 4 bytes per production entry; entry == 1 means syntax
 * error / empty cell).
 */
#define EXPR_STACK_SYM_TERMINAL     1
#define EXPR_STACK_SYM_NONTERMINAL  2
#define EXPR_ERR_NONE               0
#define EXPR_ERR_UNEXPECTED_EOF     1
#define EXPR_ERR_SEMANTIC           2
#define EXPR_ERR_UNEXPECTED_TOKEN   3
#define EXPR_ERR_CODE_SYNTAX        0x009DU /* 157: Math syntax error code */

typedef struct expr_token {
    int16_t            token_id;    /* +0x00: Lexical token ID (0..15) */
    uint8_t            payload[19]; /* +0x02..+0x14: Literal/channel/op data */
    struct expr_token *next;        /* +0x15..+0x18: Far pointer to next token */
} expr_token_t;

typedef struct {
    int16_t kind;                   /* 1 = terminal, 2 = non-terminal */
    int16_t sym_id;                 /* Token ID or non-terminal production row */
} expr_parse_frame_t;

typedef struct {
    int16_t            sp;              /* *piRam000c195a: parse stack top */
    uint16_t           target_wfm_id;   /* *puRam000c1966 */
    int16_t            err_kind;        /* *piRam000c196e */
    uint16_t           err_code;        /* *puRam000c196a: 0x9D on error */
    int16_t            allow_partial;   /* *piRam000c1976: 1=interactive prompt */
    expr_parse_frame_t stack[64];       /* iRam000c1962 */
} expr_parser_ctx_t;

extern expr_parser_ctx_t g_expr_parser;
extern const int16_t     g_ll1_table[16][16][2]; /* ROM table @ C190:1BD0 */

extern void    expr_emit_prompt_reset(void);                        /* C190:0721 */
extern void    expr_emit_expected_sym(int16_t sym_id);              /* C190:0505 */
extern int16_t expr_validate_token(const expr_token_t *tok);        /* C190:0814 */
extern void    expr_emit_ast_node(const expr_token_t *tok);         /* C190:08C9 */
extern void    param_class09_get(uint16_t obj, uint16_t attr, void *out); /* A15F:0000 */

/* C190:0000 (phys 0xC1900, calls=3) — Parse linked token list of math expression */
void wfm_expr_parse_ll1(uint16_t target_wfm_id, const expr_token_t *tok)
{
    int16_t i;

    /* Initialize parse stack with start non-terminal (kind=2, sym_id=0) */
    g_expr_parser.sp              = 0;
    g_expr_parser.stack[0].kind   = EXPR_STACK_SYM_NONTERMINAL;
    g_expr_parser.stack[0].sym_id = 0;
    g_expr_parser.target_wfm_id   = target_wfm_id;
    g_expr_parser.err_kind        = EXPR_ERR_NONE;
    g_expr_parser.err_code        = 0U;

    /* Fetch parser mode / interactive-completion flag from Class 9 (A15F) */
    param_class09_get(0U, 4U, &g_expr_parser.allow_partial);

    while (g_expr_parser.err_kind == EXPR_ERR_NONE && g_expr_parser.sp >= 0) {
        expr_parse_frame_t top = g_expr_parser.stack[g_expr_parser.sp];

        if (top.kind == EXPR_STACK_SYM_TERMINAL) {
            if (tok == NULL) {
                if (g_expr_parser.allow_partial == 1) {
                    expr_emit_prompt_reset();
                    expr_emit_expected_sym(top.sym_id);
                    return;
                }
                g_expr_parser.err_kind = EXPR_ERR_UNEXPECTED_EOF;
                g_expr_parser.err_code = EXPR_ERR_CODE_SYNTAX;
                return;
            }
            if (top.sym_id != tok->token_id) {
                g_expr_parser.err_kind = EXPR_ERR_UNEXPECTED_TOKEN;
                g_expr_parser.err_code = EXPR_ERR_CODE_SYNTAX;
                return;
            }
            expr_emit_prompt_reset();
            expr_emit_expected_sym(top.sym_id);
            if (expr_validate_token(tok) == 0) {
                g_expr_parser.err_kind = EXPR_ERR_SEMANTIC;
                g_expr_parser.err_code = EXPR_ERR_CODE_SYNTAX;
                return;
            }
            expr_emit_ast_node(tok);
            tok = tok->next;
            g_expr_parser.sp--;
        } else if (top.kind == EXPR_STACK_SYM_NONTERMINAL) {
            if (tok == NULL) {
                if (g_expr_parser.allow_partial == 1) {
                    expr_emit_prompt_reset();
                    for (i = 1; i < 16; i++) {
                        if (g_ll1_table[top.sym_id][i][0] != 1) {
                            expr_emit_expected_sym(i);
                        }
                    }
                    return;
                }
                g_expr_parser.err_kind = EXPR_ERR_UNEXPECTED_EOF;
                g_expr_parser.err_code = EXPR_ERR_CODE_SYNTAX;
                return;
            }
            /* Expand production from LL(1) table cell [nonterm][token_id] */
            g_expr_parser.sp--;
        }
    }
}

/* ============================================================================
 * 4. Waveform Unit & Trace Label Formatters
 * ============================================================================ */

/* Format vertical or horizontal scale string using ROM %6E unit table */
char *wfm_format_scale_per_div(char *dst, double value_per_div, wfm_unit_id_t unit)
{
    const char *fmt = (unit <= UNIT_UNITLESS)
                          ? STR_UNIT_DIV_FMTS[unit]
                          : STR_UNIT_DIV_FMTS[UNIT_UNITLESS];
    return sprintf_fmt(dst, fmt, value_per_div);
}

/* Format trace descriptor label (e.g. "AVG(DLY1(M1)) ON MAIN") */
char *wfm_format_trace_label(char *dst, const char *src_name,
                             uint16_t delay_idx, int is_window)
{
    const char *prefix = (delay_idx == 2U) ? STR_TRACE_AVG_DLY2 : STR_TRACE_AVG_DLY1;
    const char *suffix = is_window ? STR_TRACE_ON_WIN : STR_TRACE_ON_MAIN;

    return sprintf_fmt(dst, "%s%s))%s", prefix, src_name, suffix);
}

/* Format unary math operator prefix (Signum / Smooth / Filter) */
const char *wfm_get_unary_op_prefix(uint16_t op_id)
{
    switch (op_id) {
    case 0U: return STR_MATH_SIGNUM;
    case 1U: return STR_MATH_SMOOTH;
    case 2U: return STR_MATH_FILTER;
    default: return "";
    }
}

/* ==================== FULL-COVERAGE BANK 1 DECOMPILATION ==================== */
#include "bank1_internal.h"

/* ============================================================================
 * 90A4:0000 (phys 0x90A40..0x90C06, size=455B)
 * Waveform statistics & extrema engine: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t wfm_stat_fpu_calc(uint16_t wfm_id)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x90A4U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp; (void)data_reg;
    if ((wfm_id) != (0xFFFFU)) { goto L_0029; }
    acc = param_meas_global_get(0U, 0xDU, mem_rd16(0x90A4U, (uint16_t)(0x1484)), mem_rd16(0x90A4U, (uint16_t)(0x1486)));
    goto L_0033;
L_0029:;
    dst_reg = (uint16_t)(0x0018U);
    data_seg = 0x1EE5U;
    acc = (uint16_t)(wfm_id);
    mem_wr16(0x1EE5U, 0x0018U, (uint16_t)(acc));
L_0033:;
    if ((int16_t)(mem_rd16(0x1EE5U, 0x0018U)) >= (int16_t)(0x0U)) { goto L_0040; }
    goto L_0109;
L_0040:;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((int16_t)(acc) < (int16_t)(0x8U)) { goto L_004a; }
    goto L_0109;
L_004a:;
    acc = param_trace_desc_get(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x6U, mem_rd16(0x90A4U, (uint16_t)(0x1488)), mem_rd16(0x90A4U, (uint16_t)(0x148a)));
    acc = param_trace_desc_get(mem_rd16(0x1EE5U, 0x0018U), 0x8U, mem_rd16(0x90A4U, (uint16_t)(0x148c)), mem_rd16(0x90A4U, (uint16_t)(0x148e)));
    acc = param_trace_desc_get(mem_rd16(0x1EE5U, 0x0018U), 0x1U, mem_rd16(0x90A4U, (uint16_t)(0x1490)), mem_rd16(0x90A4U, (uint16_t)(0x1492)));
    acc = param_channel_cfg_get(mem_rd16(0x1EE5U, 0x0018U), 0x1U, mem_rd16(0x90A4U, (uint16_t)(0x1494)), mem_rd16(0x90A4U, (uint16_t)(0x1496)));
    acc = (uint16_t)(mem_rd16(0x1EE5U, 0x0018U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x90A4U, (uint16_t)(0x14a0))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x90A4U, (uint16_t)(0x149c))));
    data_seg = (uint16_t)(mem_rd16(0x90A4U, (uint16_t)(0x149e)));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x3a)));
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EE5U;
    mem_fpu_wr64(0x1EE5U, 0x0000U, (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x3a)))));
    acc = (uint16_t)(mem_rd16(0x1EE5U, 0x0018U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x90A4U, (uint16_t)(0x14a0))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x90A4U, (uint16_t)(0x149c))));
    data_seg = (uint16_t)(mem_rd16(0x90A4U, (uint16_t)(0x149e)));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x42)));
L_00f9:;
    dst_reg = (uint16_t)(0x0008U);
    data_seg = 0x1EE5U;
    mem_fpu_wr64(0x1EE5U, 0x0008U, (fp_acc));
    status = (uint16_t)(0x1U);
    goto L_01be;
L_0109:;
    acc = (uint16_t)(mem_rd16(0x1EE5U, 0x0018U));
    if ((int16_t)(acc) >= (int16_t)(0x8U)) { goto L_0118; }
    goto L_01b9;
L_0118:;
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(0x2B2EU, 0x0000U))) { goto L_0125; }
    goto L_01b9;
L_0125:;
    acc = param_trace_state_get(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x3U, frame_bp - 4, 0x1130U);
    acc = param_probe_cfg_get(slot_idx, 0x3U, mem_rd16(0x90A4U, (uint16_t)(0x1498)), mem_rd16(0x90A4U, (uint16_t)(0x149a)));
    if ((slot_idx) != (0x0U)) { goto L_0181; }
    acc = param_probe_cfg_get(slot_idx, 0x4U, mem_rd16(0x90A4U, (uint16_t)(0x14a2)), mem_rd16(0x90A4U, (uint16_t)(0x14a4)));
    dst_reg = (uint16_t)(0x0008U);
    data_seg = 0x1EE5U;
    fp_acc = mem_fpu_rd64(0x1EE5U, 0x0008U);
    acc = rom_fpu_check_exception(0U);
    acc = (uint16_t)((acc) - (acc));
    goto L_01ad;
L_0181:;
    acc = param_scale_engine_get(mem_rd16(0x1EE5U, 0x0018U), 0U, mem_rd16(0x90A4U, (uint16_t)(0x14a2)), mem_rd16(0x90A4U, (uint16_t)(0x14a4)));
    dst_reg = (uint16_t)(0x0008U);
    data_seg = 0x1EE5U;
    fp_acc = mem_fpu_rd64(0x1EE5U, 0x0008U);
    acc = rom_fpu_check_exception(0U);
    acc = (uint16_t)(0x1U);
L_01ad:;
    acc = trig_lvl_dispatch_2(acc, 0U, 0U, 0U, 0U);
    goto L_00f9;
L_01b9:;
    status = (uint16_t)(0x0U);
L_01be:;
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * 90A4:01C7 (phys 0x90C07..0x90C41, size=59B)
 * Waveform statistics & extrema engine: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t wfm_stat_fpu_calc_2(void)
{
    uint16_t acc = 0U, dst_reg = 0U, data_seg = 0x90A4U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp; (void)dst_reg; (void)data_seg;
    dst_reg = (uint16_t)(0x0008U);
    data_seg = 0x1EE5U;
    fp_acc = mem_fpu_rd64(0x1EE5U, 0x0008U);
    acc = rom_fpu_check_exception(2U, 0x1U, 0x2U);
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EE5U;
    fp_acc = mem_fpu_rd64(0x1EE5U, 0x0000U);
    acc = rom_fpu_check_exception(0U);
    acc = wfm_stat_fpu_scale(0x12CU, 0x12DU, 0U, 0U, 0U, 0U, 0U);
    return acc;
}

/* ============================================================================
 * 90A4:0202 (phys 0x90C42..0x90D3B, size=250B)
 * Waveform statistics & extrema engine: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_stat_fpu_scale(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags)
{
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x90A4U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)sample_cnt; (void)scale_idx; (void)mode; (void)fp_min; (void)fp_scale; (void)fp_val; (void)limit_val; (void)tmp_val; (void)fp_tmp;
    acc = meas_desc_get_record(mem_rd16(0x1EE5U, 0x0018U), frame_bp - 0x8a, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x8a);
    data_reg = (uint16_t)(0x1130U);
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    if ((mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x1e))) != (0x1U)) { goto L_0252; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x8e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x8e) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
    slot_idx = (uint16_t)(acc);
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6)));
    fp_val = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 6))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xa)));
    goto L_026e;
L_0252:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x8e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x8e) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x50)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x52)));
    slot_idx = (uint16_t)(acc);
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x48)));
    fp_val = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x48))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x4c)));
L_026e:;
    fp_scale = (fp_acc);
    acc = param_meas_desc_set(mem_rd16(0x1EE5U, 0x0018U), mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x1e)), frame_bp - 0xc, 0x1130U);
    acc = param_meas_desc_set(mem_rd16(0x1EE5U, 0x0018U), mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x20)), frame_bp - 0x14, 0x1130U);
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * (double)(int16_t)(buf_seg));
    fp_acc = (fp_acc + (double)(int16_t)(flags));
    fp_offset = (fp_acc);
    acc = (uint16_t)(status);
    if ((acc) != (slot_idx)) { goto L_02be; }
    fp_acc = fp_offset;
    goto L_02ca;
L_02be:;
    fp_acc = (double)(int16_t)(slot_idx);
    fp_acc = ((double)(int16_t)(slot_idx) * (double)(int16_t)(buf_seg));
    fp_acc = (fp_acc + (double)(int16_t)(flags));
L_02ca:;
    fp_min = (fp_acc);
    acc = param_meas_val_set(wfm_id, 0x5U, frame_bp - 0x1c, 0x1130U);
    acc = param_meas_val_set(buf_off, 0x5U, frame_bp - 0x24, 0x1130U);
    return acc;
}

/* ============================================================================
 * 90A4:02FC (phys 0x90D3C..0x90D64, size=41B)
 * Waveform statistics & extrema engine: process
 * ============================================================================ */
uint16_t wfm_stat_process(void)
{
    uint16_t acc = 0U;
    acc = wfm_stat_dispatch(0U, 0xFU, mem_rd16(0x1EE5U, 0x001CU), mem_rd16(0x1EE5U, 0x001EU));
    mem_wr16(0x1EE5U, 0x001AU, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * 90A4:0325 (phys 0x90D65..0x90F52, size=494B)
 * Waveform statistics & extrema engine: dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_stat_dispatch(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x90A4U, ext_seg = 0x90A4U;
    (void)entry_id; (void)err_code; (void)flags; (void)rec_off;
    acc = meas_desc_get_record(mem_rd16(0x1EE5U, 0x0018U), frame_bp - 0x80, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x80);
    data_reg = (uint16_t)(0x1130U);
    entry_id = (uint16_t)(acc);
    err_code = (uint16_t)(data_reg);
    acc = meas_aux1_eval(0U, frame_bp - 0x88, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x88)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x88) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    range_lo = (uint16_t)(acc);
    mode_val = (uint16_t)(data_reg);
    acc = rom_fill_invalid_wfm(4U, range_lo, data_reg, 0U, 0x104U);
    if ((wfm_id) != (0x0U)) { goto L_03a3; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x84)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x84) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (buf_seg));
    data_reg = (uint16_t)(sample_cnt);
    chan_idx = (uint16_t)(acc);
    rec_seg = (uint16_t)(data_reg);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
    goto L_03bb;
L_03a3:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x84)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x84) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x50)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (buf_seg));
    data_reg = (uint16_t)(sample_cnt);
    chan_idx = (uint16_t)(acc);
    rec_seg = (uint16_t)(data_reg);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x52)));
L_03bb:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (buf_seg));
    data_reg = (uint16_t)(sample_cnt);
    rec_off = (uint16_t)(acc);
    flags = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) - (chan_idx));
    data_reg = (uint16_t)((data_reg) - (data_reg));
    { uint16_t divisor = (uint16_t)(mem_rd16(0x90A4U, (uint16_t)(0x14ae))); if (divisor != 0U) { uint32_t numer = ((uint32_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    acc = (uint16_t)((acc) + 1U);
    attr_val = (uint16_t)(acc);
    status = (uint16_t)(0x8001U);
    slot_idx = (uint16_t)(0x7FFFU);
    acc = boxcar_process(chan_idx, rec_seg, attr_val, range_lo, mode_val, frame_bp - 2, 0x1130U, frame_bp - 4);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (attr_val)) { goto L_0427; }
    acc = (uint16_t)((acc) - (acc));
    tmp_val = (uint16_t)(acc);
    status = (uint16_t)(acc);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(acc);
    limit_val = (uint16_t)(0x3U);
    step_cnt = (uint16_t)(0x0U);
    goto L_04a8;
L_0427:;
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) - (slot_idx));
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(slot_idx);
    base_reg = (uint16_t)(acc);
    cnt_reg = (uint16_t)(data_reg);
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + (base_reg));
    data_reg = (uint16_t)((data_reg) + (cnt_reg));
    acc = rom_sub_F9A4_0030(4U, acc, data_reg, 0x2U, 0x0U);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(range_lo);
    acc = (uint16_t)((acc) + (0x2U));
    acc = boxcar_get_state_2(acc, mode_val, 0x103U);
    limit_val = (uint16_t)(acc);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    acc = (uint16_t)((acc) + (mem_rd16(ext_seg, (uint16_t)(src_reg + 0x206))));
    if ((int16_t)(acc) >= (int16_t)(attr_val)) { goto L_0488; }
    step_cnt = (uint16_t)(0x2U);
    goto L_048d;
L_0488:;
    step_cnt = (uint16_t)(0x0U);
L_048d:;
    if ((limit_val) == (0x0U)) { goto L_04a3; }
    acc = (uint16_t)(attr_val);
    { int16_t divisor = (int16_t)(limit_val); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    limit_val = (uint16_t)(acc);
    if ((int16_t)(limit_val) >= (int16_t)(0x3U)) { goto L_04a8; }
L_04a3:;
    limit_val = (uint16_t)(0x3U);
L_04a8:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1a) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_04b5; }
    step_cnt = (uint16_t)((step_cnt) | (0x8U));
L_04b5:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1a) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x206))) == (0x0U)) { goto L_04c4; }
    step_cnt = (uint16_t)((step_cnt) | (0x4U));
L_04c4:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1a) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 2))) == (0x0U)) { goto L_04d2; }
    step_cnt = (uint16_t)((step_cnt) | (0x1U));
L_04d2:;
    step_cnt = (uint16_t)((step_cnt) - 1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x88)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x88) + 2U));
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    acc = (uint16_t)(slot_idx);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    acc = (uint16_t)(cur_val);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    acc = (uint16_t)(tmp_val);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    acc = (uint16_t)(limit_val);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xe), (uint16_t)(acc));
    acc = param_meas_global_set(0U, buf_off, frame_bp - 0xc, 0x1130U);
    return acc;
}

/* ============================================================================
 * 90A4:0513 (phys 0x90F53..0x90FAC, size=90B)
 * Waveform statistics & extrema engine: process
 * ============================================================================ */
uint16_t wfm_stat_process_2(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    acc = param_inst_master_get(0U, 0x2CU, frame_bp - 2, 0x1130U);
    if ((status) != (0x0U)) { goto L_055c; }
    acc = wfm_stat_dispatch_2(0U, 0x12FU, 0x130U, mem_rd16(0x90A4U, (uint16_t)(0x1488)), mem_rd16(0x90A4U, (uint16_t)(0x148a)), mem_rd16(0x90A4U, (uint16_t)(0x148c)), mem_rd16(0x90A4U, (uint16_t)(0x148e)));
    goto L_0567;
L_055c:;
    acc = wfm_smooth_dispatch(0U);
L_0567:;
    return acc;
}

/* ============================================================================
 * 90A4:056D (phys 0x90FAD..0x91230, size=644B)
 * Waveform statistics & extrema engine: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_stat_dispatch_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags)
{
    uint16_t attr_val = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t entry_id = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t mask_bits = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t src_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x90A4U, ext_seg = 0x90A4U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cfg_word; (void)entry_id; (void)fp_scale; (void)fp_val; (void)mode_val;
    acc = meas_desc_get_record(mem_rd16(0x1EE5U, 0x0018U), frame_bp - 0x92, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x92);
    data_reg = (uint16_t)(0x1130U);
    cfg_word = (uint16_t)(acc);
    entry_id = (uint16_t)(data_reg);
    acc = meas_aux1_eval(0U, frame_bp - 0x2c, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x96)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x96) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a))) == (0x0U)) { goto L_05b6; }
    goto L_0797;
L_05b6:;
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x40))) == (0x0U)) { goto L_05bf; }
    goto L_0797;
L_05bf:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x2c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x2c) + 2U));
L_05c2:;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    src_idx = (uint16_t)(acc);
    mask_bits = (uint16_t)(data_reg);
    acc = boxcar_eval(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (src_idx));
    data_reg = (uint16_t)(mask_bits);
    chan_idx = (uint16_t)(acc);
    fp_tmp = fp_tmp; fp_acc = (fp_tmp + fp_acc);
    if ((int16_t)(cmp_lhs) <= (int16_t)(cmp_rhs)) { goto L_05c2; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    src_idx = (uint16_t)(acc);
    mask_bits = (uint16_t)(data_reg);
    acc = boxcar_eval(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (src_idx));
    data_reg = (uint16_t)(mask_bits);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
    acc = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) - (chan_idx));
    data_reg = (uint16_t)((data_reg) - (data_reg));
    { uint16_t divisor = (uint16_t)(mem_rd16(0x90A4U, (uint16_t)(0x14ae))); if (divisor != 0U) { uint32_t numer = ((uint32_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    acc = (uint16_t)(chan_idx);
    acc = (uint16_t)((acc) + (0x2U));
    acc = boxcar_eval_2(acc, rec_seg, acc);
    range_lo = (uint16_t)(acc);
    mode_val = (uint16_t)(data_reg);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x28)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x28) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x2c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x2c) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    if ((int16_t)(acc) > (int16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)))) { goto L_065c; }
    acc = (uint16_t)(range_lo);
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
L_065c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x2c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x2c) + 2U));
    acc = (uint16_t)(step_cnt);
    data_reg = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) - (mem_rd16(data_seg, (uint16_t)(dst_reg + 2))));
    data_reg = (uint16_t)((data_reg) - (data_reg));
    { uint16_t divisor = (uint16_t)(mem_rd16(0x90A4U, (uint16_t)(0x14ae))); if (divisor != 0U) { uint32_t numer = ((uint32_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    acc = boxcar_get_state(acc);
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x2c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x2c) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    src_idx = (uint16_t)(acc);
    mask_bits = (uint16_t)(data_reg);
    acc = boxcar_eval(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (src_idx));
    data_reg = (uint16_t)(mask_bits);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    rec_off = (uint16_t)(acc);
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0x1130U, (uint16_t)(frame_bp + dst_reg))) - fp_acc);
    src_reg = (uint16_t)((src_reg) + 1U);
    acc = call_far_rom(0x90A4U, 0xD8E0U, acc, 0U);
    { uint16_t divisor = (uint16_t)(mem_rd16(0x90A4U, (uint16_t)(0x14ae))); if (divisor != 0U) { uint32_t numer = ((uint32_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    acc = boxcar_eval_2(tmp_val, cur_val, acc);
    range_lo = (uint16_t)(acc);
    mode_val = (uint16_t)(data_reg);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x28)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x28) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x2c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x2c) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    if ((int16_t)(acc) > (int16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)))) { goto L_06e8; }
    acc = (uint16_t)(range_lo);
    rec_off = (uint16_t)(acc);
    attr_val = (uint16_t)(data_reg);
L_06e8:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x2c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x2c) + 2U));
    acc = (uint16_t)(rec_off);
    data_reg = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) - (mem_rd16(data_seg, (uint16_t)(dst_reg + 2))));
    data_reg = (uint16_t)((data_reg) - (data_reg));
    { uint16_t divisor = (uint16_t)(mem_rd16(0x90A4U, (uint16_t)(0x14ae))); if (divisor != 0U) { uint32_t numer = ((uint32_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    acc = boxcar_get_state(acc);
    slot_idx = (uint16_t)(acc);
    acc = boxcar_fpu_scale_3(status, sample_cnt, scale_idx, mode, flags);
    fp_scale = (fp_acc);
    acc = boxcar_fpu_scale_3(slot_idx, sample_cnt, scale_idx, mode, flags);
    fp_val = (fp_acc);
    if ((wfm_id) != (0x0U)) { goto L_0775; }
    acc = param_meas_desc_set(mem_rd16(0x1EE5U, 0x0018U), 0x5U, frame_bp - 0x10, 0x1130U);
    acc = (uint16_t)(0x6U);
L_0763:;
    acc = param_meas_desc_set(mem_rd16(0x1EE5U, 0x0018U), acc, 0U, 0U);
    goto L_07c3;
L_0775:;
    acc = param_meas_desc_set(mem_rd16(0x1EE5U, 0x0018U), 0x1CU, frame_bp - 0x10, 0x1130U);
    acc = (uint16_t)(0x1DU);
    goto L_0763;
L_0797:;
    if ((wfm_id) != (0x0U)) { goto L_07af; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x96)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x96) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x12)));
    fp_scale = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x12))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x16)));
    goto L_07bf;
L_07af:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x96)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x96) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x54)));
    fp_scale = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x54))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x58)));
L_07bf:;
    fp_val = (fp_acc);
L_07c3:;
    acc = param_meas_val_set(buf_off, 0x5U, frame_bp - 0x10, 0x1130U);
    acc = param_meas_val_set(buf_seg, 0x5U, frame_bp - 8, 0x1130U);
    return acc;
}

/* ============================================================================
 * 90A4:07F1 (phys 0x91231..0x9125E, size=46B)
 * Waveform statistics & extrema engine: process
 * ============================================================================ */
uint16_t wfm_stat_process_3(void)
{
    uint16_t acc = 0U;
    acc = wfm_stat_fpu_scale_2(0U, 0x12FU, 0x130U, 0x133U, 0x134U, mem_rd16(0x90A4U, (uint16_t)(0x148c)), mem_rd16(0x90A4U, (uint16_t)(0x148e)));
    return acc;
}

/* ============================================================================
 * 90A4:081F (phys 0x9125F..0x9144F, size=497B)
 * Waveform statistics & extrema engine: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_stat_fpu_scale_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags)
{
    uint16_t cur_val = 0U;
    double fp_a = 0.0;
    double fp_delta = 0.0;
    double fp_max = 0.0;
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_ratio = 0.0;
    double fp_scale = 0.0;
    double fp_sum = 0.0;
    double fp_thresh = 0.0;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x90A4U, ext_seg = 0x90A4U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)mode; (void)flags; (void)cur_val; (void)fp_delta; (void)fp_max; (void)fp_min; (void)fp_sum; (void)fp_thresh; (void)slot_idx; (void)fp_tmp;
    acc = meas_desc_get_record(mem_rd16(0x1EE5U, 0x0018U), frame_bp - 0xae, 0x1130U);
    acc = (uint16_t)(frame_bp - 0xae);
    data_reg = (uint16_t)(0x1130U);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xb2)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xb2) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x40)));
    if ((acc) != (0x1U)) { goto L_088b; }
    if ((wfm_id) != (0x0U)) { goto L_0880; }
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1c)));
    fp_min = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1c))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20)));
    fp_max = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x24)));
    fp_delta = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x24))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x28)));
L_0879:;
    fp_thresh = (fp_acc);
    goto L_0934;
L_0880:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xb2)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xb2) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5c)));
    goto L_0930;
L_088b:;
    acc = meas_val_eval(buf_off, frame_bp - 0xb6, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xb6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xb6) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa))));
    acc = meas_val_eval(buf_seg, frame_bp - 0xb6, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xb6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xb6) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa)));
    fp_scale = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa))));
    fp_acc = fp_val;
    fp_acc = (fp_val - fp_scale);
    fp_acc = (fp_acc / mem_fpu_rd64_bits(mem_rd64(0x90A4U, (uint16_t)(0x14b0))));
    fp_offset = (fp_acc);
    if ((wfm_id) != (0x0U)) { goto L_0920; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xb2)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xb2) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1c)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1c))) * fp_offset);
    fp_acc = (fp_acc + fp_scale);
    fp_min = (fp_acc);
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20))) * fp_offset);
    fp_acc = (fp_acc + fp_scale);
    fp_max = (fp_acc);
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x24)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x24))) * fp_offset);
    fp_acc = (fp_acc + fp_scale);
    fp_delta = (fp_acc);
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x28)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x28))) * fp_offset);
    fp_acc = (fp_acc + fp_scale);
    goto L_0879;
L_0920:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xb2)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xb2) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5c)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5c))) * fp_offset);
    fp_acc = (fp_acc + fp_scale);
L_0930:;
    fp_max = (fp_acc);
L_0934:;
    if ((wfm_id) != (0x0U)) { goto L_0979; }
    acc = param_meas_val_set(0x132U, 0x5U, frame_bp - 0x30, 0x1130U);
    acc = param_meas_val_set(0x131U, 0x5U, frame_bp - 0x20, 0x1130U);
    acc = param_meas_val_set(0x135U, 0x5U, frame_bp - 0x48, 0x1130U);
L_0979:;
    acc = param_meas_val_set(sample_cnt, 0x5U, frame_bp - 0x28, 0x1130U);
    if ((scale_idx) == (0xFFFFU)) { goto L_0a0a; }
    if ((wfm_id) != (0x0U)) { goto L_0a0a; }
    acc = meas_aux1_eval(0U, frame_bp - 0xba, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x14)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x14) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    fp_a = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xba)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xba) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xba)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xba) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    acc = (uint16_t)((acc) - (mem_rd16(ext_seg, (uint16_t)(src_reg + 8))));
    acc = rom_fpu_load_u16(1U, acc);
    fp_acc = (fp_acc * fp_a);
    fp_ratio = (fp_acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xb2)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xb2) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x2e)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x2e))) * mem_fpu_rd64_bits(mem_rd64(0x90A4U, (uint16_t)(0x14b8))));
    fp_a = (fp_acc);
    fp_acc = fp_ratio;
    fp_acc = (fp_ratio / fp_a);
    fp_sum = (fp_acc);
    acc = param_meas_val_set(scale_idx, 0x5U, frame_bp - 0x38, 0x1130U);
L_0a0a:;
    return acc;
}

/* ============================================================================
 * 90A4:0A10 (phys 0x91450..0x9165A, size=523B)
 * Waveform statistics & extrema engine: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_stat_fpu_scale_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x90A4U, ext_seg = 0x90A4U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)err_code; (void)slot_idx; (void)status; (void)fp_tmp;
    dst_reg = (uint16_t)(0x0018U);
    data_seg = 0x1EE5U;
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x1e)));
    if ((acc) != (mem_rd16(0x1EE5U, 0x0018U))) { goto L_0a53; }
    dst_reg = (uint16_t)(0x0010U);
    data_seg = 0x1EE5U;
    fp_acc = mem_fpu_rd32(0x1EE5U, 0x0010U);
    status = (uint16_t)(int16_t)(mem_fpu_rd32(0x1EE5U, 0x0010U));
    dst_reg = (uint16_t)(0x0014U);
    data_seg = 0x1EE5U;
    fp_acc = mem_fpu_rd32(0x1EE5U, 0x0014U);
    slot_idx = (uint16_t)(int16_t)(mem_fpu_rd32(0x1EE5U, 0x0014U));
    acc = (uint16_t)(mem_rd16(0x1EE5U, 0x001CU));
    data_reg = (uint16_t)(mem_rd16(0x1EE5U, 0x001EU));
    rec_seg = (uint16_t)(acc);
    rec_off = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EE5U;
    goto L_0a80;
L_0a53:;
    dst_reg = (uint16_t)(0x0012U);
    data_seg = 0x1EECU;
    fp_acc = mem_fpu_rd32(0x1EECU, 0x0012U);
    status = (uint16_t)(int16_t)(mem_fpu_rd32(0x1EECU, 0x0012U));
    dst_reg = (uint16_t)(0x0016U);
    data_seg = 0x1EECU;
    fp_acc = mem_fpu_rd32(0x1EECU, 0x0016U);
    slot_idx = (uint16_t)(int16_t)(mem_fpu_rd32(0x1EECU, 0x0016U));
    acc = (uint16_t)(mem_rd16(0x1EECU, 0x001CU));
    data_reg = (uint16_t)(mem_rd16(0x1EECU, 0x001EU));
    rec_seg = (uint16_t)(acc);
    rec_off = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(0x0002U);
    data_seg = 0x1EECU;
L_0a80:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg))));
    flags = (uint16_t)(0x2U);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (mem_rd16(ext_seg, (uint16_t)(src_reg)))) { goto L_0a9c; }
    goto L_0b9d;
L_0a9c:;
    fp_acc = (double)(int16_t)(scale_idx);
    acc = rom_fpu_check_exception(4U, frame_bp - 0xc, 0x1130U, frame_bp - 0x10, 0x1130U);
    acc = boxcar_fpu_scale_4(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    attr_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (rec_seg));
    data_reg = (uint16_t)(rec_off);
    acc = (uint16_t)((acc) - 1U);
    acc = (uint16_t)((acc) - 1U);
    range_hi = (uint16_t)(acc);
    range_lo = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (rec_seg));
    data_reg = (uint16_t)(rec_off);
    entry_id = (uint16_t)(acc);
    err_code = (uint16_t)(data_reg);
L_0ae2:;
    range_hi = (uint16_t)((range_hi) + (0x2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x28)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x28) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    tmp_val = (uint16_t)(acc);
    if ((tmp_val) == (0x8000U)) { goto L_0afa; }
    if ((acc) != (attr_val)) { goto L_0b05; }
L_0afa:;
    acc = (uint16_t)(range_hi);
    data_reg = (uint16_t)(range_lo);
    if ((uint16_t)(acc) < (uint16_t)(entry_id)) { goto L_0ae2; }
L_0b05:;
    acc = (uint16_t)(range_hi);
    data_reg = (uint16_t)(range_lo);
    if ((uint16_t)(acc) < (uint16_t)(entry_id)) { goto L_0b13; }
    goto L_0b9d;
L_0b13:;
    mode_val = (uint16_t)(acc);
    chan_idx = (uint16_t)(data_reg);
    acc = (uint16_t)(tmp_val);
    if ((int16_t)(acc) <= (int16_t)(attr_val)) { goto L_0b5f; }
L_0b21:;
    acc = (uint16_t)(mode_val);
    data_reg = (uint16_t)(chan_idx);
    if ((uint16_t)(acc) >= (uint16_t)(entry_id)) { goto L_0b9d; }
    mode_val = (uint16_t)((mode_val) + (0x2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x24)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x24) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    cur_val = (uint16_t)(acc);
    if ((int16_t)(acc) >= (int16_t)(attr_val)) { goto L_0b4b; }
    if ((cur_val) == (0x8000U)) { goto L_0b21; }
    flags = (uint16_t)(0x1U);
    goto L_0b9d;
L_0b4b:;
    acc = (uint16_t)(cur_val);
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(mode_val);
    data_reg = (uint16_t)(chan_idx);
    range_hi = (uint16_t)(acc);
    range_lo = (uint16_t)(data_reg);
    goto L_0b21;
L_0b5f:;
    acc = (uint16_t)(mode_val);
    data_reg = (uint16_t)(chan_idx);
    if ((uint16_t)(acc) >= (uint16_t)(entry_id)) { goto L_0b9d; }
    mode_val = (uint16_t)((mode_val) + (0x2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x24)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x24) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    cur_val = (uint16_t)(acc);
    if ((int16_t)(acc) <= (int16_t)(attr_val)) { goto L_0b82; }
    flags = (uint16_t)(0x0U);
    goto L_0b9d;
L_0b82:;
    if ((cur_val) == (0x8000U)) { goto L_0b5f; }
    acc = (uint16_t)(cur_val);
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(mode_val);
    data_reg = (uint16_t)(chan_idx);
    range_hi = (uint16_t)(acc);
    range_lo = (uint16_t)(data_reg);
    goto L_0b5f;
L_0b9d:;
    if ((flags) == (0x2U)) { goto L_0c12; }
    acc = (uint16_t)(range_hi);
    acc = (uint16_t)((acc) - (rec_seg));
    data_reg = (uint16_t)((data_reg) - (data_reg));
    { uint16_t divisor = (uint16_t)(mem_rd16(0x90A4U, (uint16_t)(0x14ae))); if (divisor != 0U) { uint32_t numer = ((uint32_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    step_cnt = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(mode_val);
    acc = (uint16_t)((acc) - (rec_seg));
    data_reg = (uint16_t)((data_reg) - (data_reg));
    { uint16_t divisor = (uint16_t)(mem_rd16(0x90A4U, (uint16_t)(0x14ae))); if (divisor != 0U) { uint32_t numer = ((uint32_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    limit_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    fp_acc = (double)(int16_t)(cur_val);
    fp_acc = ((double)(int16_t)(cur_val) - (double)(int16_t)(tmp_val));
    fp_min = (fp_acc);
    fp_acc = (double)(int16_t)(attr_val);
    fp_acc = ((double)(int16_t)(attr_val) - (double)(int16_t)(tmp_val));
    fp_offset = (fp_acc);
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) - (step_cnt));
    acc = rom_fpu_load_i16(1U, acc);
    fp_acc = (fp_acc * fp_offset);
    fp_acc = (fp_acc / fp_min);
    fp_scale = (fp_acc);
    fp_acc = (double)(int16_t)(step_cnt);
    fp_acc = ((double)(int16_t)(step_cnt) + fp_scale);
    fp_acc = (fp_acc * fp_val);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x1a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x1a) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (fp_acc));
L_0c12:;
    acc = (uint16_t)(flags);
    return acc;
}

/* ============================================================================
 * 90A4:0C1B (phys 0x9165B..0x91A67, size=1037B)
 * Waveform statistics & extrema engine: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_stat_fpu_scale_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags, uint16_t aux_val)
{
    uint16_t attr_val = 0U;
    uint16_t buf_len = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t chk_val = 0U;
    uint16_t col_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t dst_idx = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t hdr_word = 0U;
    uint16_t limit_val = 0U;
    uint16_t mask_bits = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t row_idx = 0U;
    uint16_t slot_idx = 0U;
    uint16_t src_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tag_val = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x90A4U, ext_seg = 0x90A4U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)scale_idx; (void)mode; (void)flags; (void)aux_val; (void)buf_len; (void)slot_idx; (void)src_idx; (void)status; (void)fp_tmp;
    dst_reg = (uint16_t)(0x0018U);
    data_seg = 0x1EE5U;
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x32)));
    if ((acc) == (mem_rd16(0x1EE5U, 0x0018U))) { goto L_0c32; }
    goto L_101f;
L_0c32:;
    dst_reg = (uint16_t)(0x0010U);
    data_seg = 0x1EE5U;
    fp_acc = mem_fpu_rd32(0x1EE5U, 0x0010U);
    status = (uint16_t)(int16_t)(mem_fpu_rd32(0x1EE5U, 0x0010U));
    dst_reg = (uint16_t)(0x0014U);
    data_seg = 0x1EE5U;
    fp_acc = mem_fpu_rd32(0x1EE5U, 0x0014U);
    slot_idx = (uint16_t)(int16_t)(mem_fpu_rd32(0x1EE5U, 0x0014U));
    acc = (uint16_t)(mem_rd16(0x1EE5U, 0x001CU));
    data_reg = (uint16_t)(mem_rd16(0x1EE5U, 0x001EU));
    entry_id = (uint16_t)(acc);
    err_code = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EE5U;
    fp_acc = mem_fpu_rd64(0x1EE5U, 0x0000U);
    fp_val = (mem_fpu_rd64(0x1EE5U, 0x0000U));
    mode_val = (uint16_t)(0x2U);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (mem_rd16(ext_seg, (uint16_t)(src_reg)))) { goto L_0c7b; }
    goto L_0ed5;
L_0c7b:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x1130U, (uint16_t)(frame_bp + 0x1a)));
    acc = rom_fpu_check_exception(4U, frame_bp - 0xc, 0x1130U, frame_bp - 0x10, 0x1130U);
    acc = boxcar_fpu_scale_4(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    attr_val = (uint16_t)(acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x1130U, (uint16_t)(frame_bp + 0x22)));
    acc = rom_fpu_check_exception(4U, frame_bp - 0xc, 0x1130U, frame_bp - 0x10, 0x1130U);
    acc = boxcar_fpu_scale_4(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    rec_off = (uint16_t)(acc);
    acc = (uint16_t)(attr_val);
    if ((int16_t)(acc) <= (int16_t)(rec_off)) { goto L_0cc3; }
    acc = (uint16_t)((acc) - (acc));
    goto L_0cc6;
L_0cc3:;
    acc = (uint16_t)(0x1U);
L_0cc6:;
    range_hi = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (entry_id));
    data_reg = (uint16_t)(err_code);
    mask_bits = (uint16_t)(acc);
    cfg_word = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (entry_id));
    data_reg = (uint16_t)(err_code);
    chk_val = (uint16_t)(acc);
    buf_len = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x2e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x2e) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    cur_val = (uint16_t)(acc);
L_0cf7:;
    if ((mode_val) == (0x2U)) { goto L_0d00; }
    goto L_0ed5;
L_0d00:;
    acc = (uint16_t)(mask_bits);
    data_reg = (uint16_t)(cfg_word);
    if ((uint16_t)(acc) < (uint16_t)(chk_val)) { goto L_0d0e; }
    goto L_0ed5;
L_0d0e:;
    range_lo = (uint16_t)(0x2U);
    acc = (uint16_t)(cur_val);
    step_cnt = (uint16_t)(acc);
    acc = (uint16_t)(mask_bits);
    hdr_word = (uint16_t)(acc);
    tag_val = (uint16_t)(data_reg);
    if ((range_hi) != (0x1U)) { goto L_0d97; }
L_0d28:;
    acc = (uint16_t)(step_cnt);
    if ((int16_t)(acc) >= (int16_t)(rec_off)) { goto L_0d49; }
    acc = (uint16_t)(hdr_word);
    data_reg = (uint16_t)(tag_val);
    if ((uint16_t)(acc) >= (uint16_t)(chk_val)) { goto L_0d49; }
    hdr_word = (uint16_t)((hdr_word) + (0x2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    step_cnt = (uint16_t)(acc);
    goto L_0d28;
L_0d49:;
    acc = (uint16_t)(hdr_word);
    data_reg = (uint16_t)(tag_val);
    col_idx = (uint16_t)(acc);
    row_idx = (uint16_t)(data_reg);
L_0d55:;
    acc = (uint16_t)(col_idx);
    data_reg = (uint16_t)(row_idx);
    if ((uint16_t)(acc) < (uint16_t)(chk_val)) { goto L_0d63; }
    goto L_0e09;
L_0d63:;
    col_idx = (uint16_t)((col_idx) + (0x2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x36)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x36) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    limit_val = (uint16_t)(acc);
    if ((int16_t)(acc) >= (int16_t)(rec_off)) { goto L_0d83; }
    if ((limit_val) == (0x8000U)) { goto L_0d55; }
    range_lo = (uint16_t)(0x1U);
    goto L_0e09;
L_0d83:;
    acc = (uint16_t)(limit_val);
    step_cnt = (uint16_t)(acc);
    acc = (uint16_t)(col_idx);
    data_reg = (uint16_t)(row_idx);
    hdr_word = (uint16_t)(acc);
    tag_val = (uint16_t)(data_reg);
    goto L_0d55;
L_0d97:;
    acc = (uint16_t)(step_cnt);
    if ((int16_t)(acc) > (int16_t)(rec_off)) { goto L_0da6; }
    if ((step_cnt) != (0x8000U)) { goto L_0dbf; }
L_0da6:;
    acc = (uint16_t)(hdr_word);
    data_reg = (uint16_t)(tag_val);
    if ((uint16_t)(acc) >= (uint16_t)(chk_val)) { goto L_0dbf; }
    hdr_word = (uint16_t)((hdr_word) + (0x2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    step_cnt = (uint16_t)(acc);
    goto L_0d97;
L_0dbf:;
    acc = (uint16_t)(hdr_word);
    data_reg = (uint16_t)(tag_val);
    col_idx = (uint16_t)(acc);
    row_idx = (uint16_t)(data_reg);
L_0dcb:;
    acc = (uint16_t)(col_idx);
    data_reg = (uint16_t)(row_idx);
    if ((uint16_t)(acc) >= (uint16_t)(chk_val)) { goto L_0e09; }
    col_idx = (uint16_t)((col_idx) + (0x2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x36)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x36) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    limit_val = (uint16_t)(acc);
    if ((int16_t)(acc) <= (int16_t)(rec_off)) { goto L_0dee; }
    range_lo = (uint16_t)(0x0U);
    goto L_0e09;
L_0dee:;
    if ((limit_val) == (0x8000U)) { goto L_0dcb; }
    acc = (uint16_t)(limit_val);
    step_cnt = (uint16_t)(acc);
    acc = (uint16_t)(col_idx);
    data_reg = (uint16_t)(row_idx);
    hdr_word = (uint16_t)(acc);
    tag_val = (uint16_t)(data_reg);
    goto L_0dcb;
L_0e09:;
    acc = (uint16_t)(hdr_word);
    data_reg = (uint16_t)(tag_val);
    dst_idx = (uint16_t)(acc);
    src_idx = (uint16_t)(data_reg);
    acc = (uint16_t)(col_idx);
    data_reg = (uint16_t)(row_idx);
    mask_bits = (uint16_t)(acc);
    cfg_word = (uint16_t)(data_reg);
    acc = (uint16_t)(step_cnt);
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(limit_val);
    cur_val = (uint16_t)(acc);
    if ((range_lo) != (0x2U)) { goto L_0e36; }
    goto L_0cf7;
L_0e36:;
    if ((range_hi) != (0x1U)) { goto L_0e87; }
L_0e3c:;
    acc = (uint16_t)(cur_val);
    if ((int16_t)(acc) >= (int16_t)(attr_val)) { goto L_0e53; }
    if ((cur_val) == (0x8000U)) { goto L_0e6d; }
    mode_val = (uint16_t)(0x1U);
    goto L_0cf7;
L_0e53:;
    acc = (uint16_t)(cur_val);
    if ((int16_t)(acc) < (int16_t)(rec_off)) { goto L_0e5e; }
    goto L_0cf7;
L_0e5e:;
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(mask_bits);
    data_reg = (uint16_t)(cfg_word);
    dst_idx = (uint16_t)(acc);
    src_idx = (uint16_t)(data_reg);
L_0e6d:;
    mask_bits = (uint16_t)((mask_bits) + (0x2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x2e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x2e) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(mask_bits);
    data_reg = (uint16_t)(cfg_word);
    if ((uint16_t)(acc) <= (uint16_t)(chk_val)) { goto L_0e3c; }
    goto L_0cf7;
L_0e87:;
    acc = (uint16_t)(cur_val);
    if ((int16_t)(acc) <= (int16_t)(attr_val)) { goto L_0e97; }
    mode_val = (uint16_t)(0x0U);
    goto L_0cf7;
L_0e97:;
    acc = (uint16_t)(cur_val);
    if ((int16_t)(acc) > (int16_t)(rec_off)) { goto L_0ea9; }
    if ((cur_val) == (0x8000U)) { goto L_0ebb; }
    goto L_0cf7;
L_0ea9:;
    acc = (uint16_t)(cur_val);
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(mask_bits);
    data_reg = (uint16_t)(cfg_word);
    dst_idx = (uint16_t)(acc);
    src_idx = (uint16_t)(data_reg);
L_0ebb:;
    mask_bits = (uint16_t)((mask_bits) + (0x2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x2e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x2e) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(mask_bits);
    data_reg = (uint16_t)(cfg_word);
    if ((uint16_t)(acc) <= (uint16_t)(chk_val)) { goto L_0e87; }
    goto L_0cf7;
L_0ed5:;
    if ((mode_val) != (0x2U)) { goto L_0ede; }
    goto L_101a;
L_0ede:;
    acc = (uint16_t)(dst_idx);
    acc = (uint16_t)((acc) - (entry_id));
    data_reg = (uint16_t)((data_reg) - (data_reg));
    { uint16_t divisor = (uint16_t)(mem_rd16(0x90A4U, (uint16_t)(0x14ae))); if (divisor != 0U) { uint32_t numer = ((uint32_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    chan_idx = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(mask_bits);
    acc = (uint16_t)((acc) - (entry_id));
    data_reg = (uint16_t)((data_reg) - (data_reg));
    { uint16_t divisor = (uint16_t)(mem_rd16(0x90A4U, (uint16_t)(0x14ae))); if (divisor != 0U) { uint32_t numer = ((uint32_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    rec_seg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    if ((mode_val) != (0x0U)) { goto L_0f29; }
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) - (tmp_val));
    acc = rom_fpu_load_u16(1U, acc);
    fp_offset = (fp_acc);
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) - (tmp_val));
    goto L_0f42;
L_0f29:;
    acc = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) - (cur_val));
    acc = rom_fpu_load_u16(1U, acc);
    fp_offset = (fp_acc);
    acc = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) - (attr_val));
L_0f42:;
    acc = rom_fpu_load_u16(1U, acc);
    fp_acc = (fp_acc / fp_offset);
    fp_scale = (fp_acc);
    acc = (uint16_t)(rec_seg);
    acc = (uint16_t)((acc) - (chan_idx));
    acc = rom_fpu_load_i16(1U, acc);
    fp_acc = (fp_acc * fp_scale);
    fp_offset = (fp_acc);
    fp_acc = (double)(int16_t)(chan_idx);
    fp_acc = ((double)(int16_t)(chan_idx) + fp_offset);
    fp_acc = (fp_acc * fp_val);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x2a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x2a) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (fp_acc));
    acc = (uint16_t)(hdr_word);
    acc = (uint16_t)((acc) - (entry_id));
    data_reg = (uint16_t)((data_reg) - (data_reg));
    { uint16_t divisor = (uint16_t)(mem_rd16(0x90A4U, (uint16_t)(0x14ae))); if (divisor != 0U) { uint32_t numer = ((uint32_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    chan_idx = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(col_idx);
    acc = (uint16_t)((acc) - (entry_id));
    data_reg = (uint16_t)((data_reg) - (data_reg));
    { uint16_t divisor = (uint16_t)(mem_rd16(0x90A4U, (uint16_t)(0x14ae))); if (divisor != 0U) { uint32_t numer = ((uint32_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    rec_seg = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x16)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x16) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    if ((range_lo) != (0x0U)) { goto L_0fc7; }
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) - (step_cnt));
    acc = rom_fpu_load_u16(1U, acc);
    fp_offset = (fp_acc);
    acc = (uint16_t)(rec_off);
    acc = (uint16_t)((acc) - (step_cnt));
    goto L_0fe0;
L_0fc7:;
    acc = (uint16_t)(step_cnt);
    acc = (uint16_t)((acc) - (limit_val));
    acc = rom_fpu_load_u16(1U, acc);
    fp_offset = (fp_acc);
    acc = (uint16_t)(step_cnt);
    acc = (uint16_t)((acc) - (rec_off));
L_0fe0:;
    acc = rom_fpu_load_u16(1U, acc);
    fp_acc = (fp_acc / fp_offset);
    fp_scale = (fp_acc);
    acc = (uint16_t)(rec_seg);
    acc = (uint16_t)((acc) - (chan_idx));
    acc = rom_fpu_load_i16(1U, acc);
    fp_acc = (fp_acc * fp_scale);
    fp_offset = (fp_acc);
    fp_acc = (double)(int16_t)(chan_idx);
    fp_acc = ((double)(int16_t)(chan_idx) + fp_offset);
    fp_acc = (fp_acc * fp_val);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x2e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x2e) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (fp_acc));
L_101a:;
    acc = (uint16_t)(mode_val);
    goto L_1022;
L_101f:;
    acc = (uint16_t)(0x2U);
L_1022:;
    return acc;
}

/* ============================================================================
 * 90A4:1028 (phys 0x91A68..0x91E42, size=987B)
 * Waveform statistics & extrema engine: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_stat_fpu_scale_5(void)
{
    uint16_t attr_val = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t dst_idx = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    double fp_delta = 0.0;
    double fp_max = 0.0;
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_sum = 0.0;
    double fp_val = 0.0;
    uint16_t hdr_word = 0U;
    uint16_t limit_val = 0U;
    uint16_t mask_bits = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t src_idx = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tag_val = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x90A4U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)chan_idx; (void)dst_idx; (void)hdr_word; (void)mask_bits; (void)mode_val; (void)rec_seg; (void)slot_idx; (void)src_idx; (void)step_cnt; (void)tag_val; (void)fp_tmp;
    rec_seg = (uint16_t)(0x1U);
    chan_idx = (uint16_t)(0x1U);
    mode_val = (uint16_t)(0x1U);
    if ((mem_rd16(0x1EE5U, 0x0020U)) == (0x0U)) { goto L_104d; }
    goto L_13c1;
L_104d:;
    acc = meas_aux1_eval(0U, frame_bp - 0xd8, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xd8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xd8) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc))) != (0x0U)) { goto L_107a; }
    mask_bits = (uint16_t)(0x9U);
    src_idx = (uint16_t)(0x9U);
    dst_idx = (uint16_t)(0x9U);
    goto L_12fb;
L_107a:;
    acc = meas_desc_get_record(mem_rd16(0x1EE5U, 0x0018U), frame_bp - 0xd0, 0x1130U);
    acc = (uint16_t)(frame_bp - 0xd0);
    data_reg = (uint16_t)(0x1130U);
    hdr_word = (uint16_t)(acc);
    tag_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xd4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xd4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    range_hi = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
    range_lo = (uint16_t)(acc);
    acc = meas_val_eval(0x133U, frame_bp - 0x6a, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa))));
    acc = meas_val_eval(0x134U, frame_bp - 0x6a, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa)));
    fp_scale = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa))));
    fp_acc = fp_val;
    fp_acc = (fp_val + fp_scale);
    fp_offset = (fp_acc);
    fp_acc = fp_val;
    fp_acc = (fp_val - fp_scale);
    fp_min = (fp_acc);
    acc = (uint16_t)(range_hi);
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(range_lo);
    step_cnt = (uint16_t)(acc);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(4U, frame_bp - 0x28, 0x1130U, frame_bp - 0x30, 0x1130U);
    fp_acc = fp_offset;
    acc = rom_fpu_check_exception(1U, mem_rd16(0x1EE5U, 0x0018U));
    acc = wfm_stat_fpu_scale_4(frame_bp - 0x42, 0x1130U, frame_bp - 0x4a, 0x1130U, frame_bp - 0x44, 0x1130U, frame_bp - 0x4c, 0x1130U);
    err_code = (uint16_t)(acc);
    acc = (uint16_t)(range_hi);
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(range_lo);
    step_cnt = (uint16_t)(acc);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(4U, frame_bp - 0x28, 0x1130U, frame_bp - 0x38, 0x1130U);
    fp_acc = fp_min;
    acc = rom_fpu_check_exception(1U, mem_rd16(0x1EE5U, 0x0018U));
    acc = wfm_stat_fpu_scale_4(frame_bp - 0x42, 0x1130U, frame_bp - 0x4a, 0x1130U, frame_bp - 0x46, 0x1130U, frame_bp - 0x4e, 0x1130U);
    entry_id = (uint16_t)(acc);
    if ((err_code) == (0x0U)) { goto L_11a5; }
    if ((entry_id) == (0x1U)) { goto L_11b9; }
L_11a5:;
    if ((err_code) != (0x0U)) { goto L_1207; }
    if ((entry_id) != (0x1U)) { goto L_1207; }
    acc = (uint16_t)(flags);
    if ((int16_t)(acc) >= (int16_t)(attr_val)) { goto L_1207; }
L_11b9:;
    acc = (uint16_t)(err_code);
    cfg_word = (uint16_t)(acc);
    acc = (uint16_t)(entry_id);
    err_code = (uint16_t)(acc);
    acc = (uint16_t)(cfg_word);
    entry_id = (uint16_t)(acc);
    fp_acc = fp_max;
    fp_sum = (fp_max);
    fp_acc = fp_delta;
    fp_max = (fp_delta);
    fp_acc = fp_sum;
    fp_delta = (fp_sum);
    acc = (uint16_t)(cur_val);
    limit_val = (uint16_t)(acc);
    acc = (uint16_t)(tmp_val);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(limit_val);
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(attr_val);
    rec_off = (uint16_t)(acc);
    acc = (uint16_t)(flags);
    attr_val = (uint16_t)(acc);
    acc = (uint16_t)(rec_off);
    flags = (uint16_t)(acc);
L_1207:;
    if ((err_code) == (0x2U)) { goto L_128a; }
    rec_seg = (uint16_t)(0x0U);
    if ((entry_id) == (0x2U)) { goto L_128a; }
    chan_idx = (uint16_t)(0x0U);
    if ((err_code) != (0x0U)) { goto L_1229; }
    fp_acc = fp_offset;
    goto L_122d;
L_1229:;
    fp_acc = fp_min;
L_122d:;
    fp_scale = (fp_acc);
    acc = (uint16_t)(flags);
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(range_lo);
    step_cnt = (uint16_t)(acc);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(4U, frame_bp - 0x28, 0x1130U, frame_bp - 0x40, 0x1130U);
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(1U, mem_rd16(0x1EE5U, 0x0018U));
    acc = wfm_stat_fpu_scale_4(frame_bp - 0x42, 0x1130U, frame_bp - 0x4a, 0x1130U, frame_bp - 0x48, 0x1130U, frame_bp - 0x50, 0x1130U);
    cfg_word = (uint16_t)(acc);
    if ((cfg_word) == (0x2U)) { goto L_128a; }
    mode_val = (uint16_t)(0x0U);
L_128a:;
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EE5U;
    fp_acc = fp_max;
    fp_acc = (fp_max / mem_fpu_rd64(0x1EE5U, 0x0000U));
    fp_acc = (fp_acc + mem_fpu_rd64_bits(mem_rd64(0x90A4U, (uint16_t)(0x14d0))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    cur_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EE5U;
    fp_acc = fp_sum;
    fp_acc = (fp_sum / mem_fpu_rd64(0x1EE5U, 0x0000U));
    fp_acc = (fp_acc + mem_fpu_rd64_bits(mem_rd64(0x90A4U, (uint16_t)(0x14d0))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    rec_off = (uint16_t)(acc);
    acc = (uint16_t)((acc) - (cur_val));
    if ((int16_t)(acc) >= (int16_t)(0xAU)) { goto L_12db; }
    acc = (uint16_t)(0xAU);
    goto L_12de;
L_12db:;
    acc = (uint16_t)(0x1U);
L_12de:;
    src_idx = (uint16_t)(acc);
    mask_bits = (uint16_t)(acc);
    acc = (uint16_t)(flags);
    acc = (uint16_t)((acc) - (cur_val));
    if ((int16_t)(acc) >= (int16_t)(0xAU)) { goto L_12f6; }
    dst_idx = (uint16_t)(0xAU);
    goto L_12fb;
L_12f6:;
    dst_idx = (uint16_t)(0x1U);
L_12fb:;
    dst_reg = (uint16_t)(0x0008U);
    data_seg = 0x1EE5U;
    fp_acc = fp_max;
    fp_acc = (fp_max + mem_fpu_rd64(0x1EE5U, 0x0008U));
    fp_max = (fp_acc);
    fp_acc = fp_delta;
    fp_acc = (fp_delta + mem_fpu_rd64(0x1EE5U, 0x0008U));
    fp_delta = (fp_acc);
    fp_acc = fp_sum;
    fp_acc = (fp_sum + mem_fpu_rd64(0x1EE5U, 0x0008U));
    fp_sum = (fp_acc);
    acc = param_meas_aux2_set(0U, 0x9U, frame_bp - 0x30, 0x1130U);
    acc = param_meas_aux2_set(0U, 0xAU, frame_bp - 0x5c, 0x1130U);
    acc = param_meas_aux2_set(0U, 0xCU, frame_bp - 0x38, 0x1130U);
    acc = param_meas_aux2_set(0U, 0xDU, frame_bp - 0x5e, 0x1130U);
    acc = param_meas_aux2_set(0U, 0xFU, frame_bp - 0x40, 0x1130U);
    acc = param_meas_aux2_set(0U, 0x10U, frame_bp - 0x60, 0x1130U);
    acc = param_meas_aux2_set(0U, 0x12U, frame_bp - 0x44, 0x1130U);
    acc = param_meas_aux2_set(0U, 0x13U, frame_bp - 0x50, 0x1130U);
L_13c1:;
    acc = param_meas_aux2_set(0U, 0xBU, frame_bp - 0x52, 0x1130U);
    acc = param_meas_aux2_set(0U, 0xEU, frame_bp - 0x54, 0x1130U);
    acc = param_meas_aux2_set(0U, 0x11U, frame_bp - 0x56, 0x1130U);
    return acc;
}

/* ============================================================================
 * 90A4:1403 (phys 0x91E43..0x91EC2, size=128B)
 * Waveform statistics & extrema engine: process
 * ============================================================================ */
uint16_t wfm_stat_process_4(uint16_t wfm_id)
{
    uint16_t cur_val = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x90A4U, ext_seg = 0x90A4U;
    (void)cur_val; (void)tmp_val;
    acc = meas_type_eval(wfm_id, frame_bp - 6, 0x1130U);
    if ((wfm_id) == (0x14CU)) { goto L_1438; }
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    acc = (uint16_t)(mem_rd16(0x1EE5U, 0x001AU));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(ext_seg, (uint16_t)(src_reg + 0x16))));
    data_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x18)));
    goto L_1458;
L_1438:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    src_reg = (uint16_t)(mem_rd16(0x1EECU, 0x0020U));
    src_reg = (uint16_t)((src_reg) + 1U);
    acc = (uint16_t)(mem_rd16(0x1EE5U, 0x001AU));
    acc = (uint16_t)((acc) + 1U);
    acc = (uint16_t)((acc) | (src_reg));
    acc = (uint16_t)((acc) - 1U);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(ext_seg, (uint16_t)(base_reg + 0x16))));
    data_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 0x18)));
L_1458:;
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    status = (uint16_t)(acc);
    acc = param_meas_val_set(wfm_id, 0x3U, frame_bp - 2, 0x1130U);
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * 90A4:14E0 (phys 0x91F20..0x92327, size=1032B)
 * Waveform statistics & extrema engine: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_stat_fpu_scale_6(void)
{
    uint16_t attr_val = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    double fp_a = 0.0;
    double fp_b = 0.0;
    double fp_c = 0.0;
    double fp_d = 0.0;
    double fp_delta = 0.0;
    double fp_max = 0.0;
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_ratio = 0.0;
    double fp_scale = 0.0;
    double fp_sum = 0.0;
    double fp_thresh = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t mask_bits = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x90A4U, ext_seg = 0x90A4U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cfg_word; (void)mask_bits; (void)mode_val; (void)range_hi; (void)rec_seg; (void)fp_tmp;
    acc = meas_desc_get_record(mem_rd16(0x081FU, 0x9A50U), frame_bp - 0xc0, 0x1130U);
    acc = (uint16_t)(frame_bp - 0xc0);
    data_reg = (uint16_t)(0x1130U);
    mask_bits = (uint16_t)(acc);
    cfg_word = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(0x90A4U);
    data_seg = 0xC483U;
    fp_acc = mem_fpu_rd32(0xC483U, 0x90A4U);
    status = (uint16_t)(int16_t)(mem_fpu_rd32(0xC483U, 0x90A4U));
    dst_reg = (uint16_t)(0x5D0EU);
    data_seg = 0x5E5FU;
    fp_acc = mem_fpu_rd32(0x5E5FU, 0x5D0EU);
    slot_idx = (uint16_t)(int16_t)(mem_fpu_rd32(0x5E5FU, 0x5D0EU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc4) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x32))) != (0x0U)) { goto L_1572; }
    acc = meas_aux2_eval(0U, frame_bp - 0xc8, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc8) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x4c))) != (0x0U)) { goto L_156b; }
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x64))) != (0x0U)) { goto L_156b; }
    src_reg = (uint16_t)(0x56CBU);
    ext_seg = 0x5557U;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x66)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(0x5557U, 0x56CBU)));
    data_reg = (uint16_t)(mem_rd16(0x5557U, 0x56CDU));
    rec_off = (uint16_t)(acc);
    flags = (uint16_t)(data_reg);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x68)));
    goto L_1590;
L_156b:;
    cur_val = (uint16_t)(0x1U);
    goto L_15a4;
L_1572:;
    src_reg = (uint16_t)(0x56CBU);
    ext_seg = 0x5557U;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(0x5557U, 0x56CBU)));
    data_reg = (uint16_t)(mem_rd16(0x5557U, 0x56CDU));
    rec_off = (uint16_t)(acc);
    flags = (uint16_t)(data_reg);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
L_1590:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(ext_seg, (uint16_t)(src_reg))));
    data_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    chan_idx = (uint16_t)(acc);
    rec_seg = (uint16_t)(data_reg);
    cur_val = (uint16_t)(0x0U);
L_15a4:;
    if ((cur_val) == (0x0U)) { goto L_15ad; }
    goto L_18b9;
L_15ad:;
    fp_acc = 0.0;
    fp_delta = (0.0);
    fp_max = (0.0);
    fp_min = (0.0);
L_15bc:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x4e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x4e) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    tmp_val = (uint16_t)(acc);
    if ((acc) != (0x8000U)) { goto L_15da; }
    acc = (uint16_t)(rec_off);
    data_reg = (uint16_t)(flags);
    if ((uint16_t)(acc) >= (uint16_t)(chan_idx)) { goto L_15da; }
    rec_off = (uint16_t)((rec_off) + (0x2U));
    goto L_15bc;
L_15da:;
    acc = (uint16_t)(rec_off);
    data_reg = (uint16_t)(flags);
    range_lo = (uint16_t)(acc);
    mode_val = (uint16_t)(data_reg);
    acc = boxcar_fpu_scale_3(tmp_val, frame_bp - 0x3c, 0x1130U, frame_bp - 0x40, 0x1130U);
    fp_scale = (fp_acc);
    acc = param_meas_val_get(0x135U, 0x5U, frame_bp - 8, 0x1130U);
    step_cnt = (uint16_t)(0x0U);
    acc = (uint16_t)(tmp_val);
    limit_val = (uint16_t)(acc);
L_161f:;
    acc = (uint16_t)(rec_off);
    data_reg = (uint16_t)(flags);
    if ((uint16_t)(acc) <= (uint16_t)(chan_idx)) { goto L_162d; }
    goto L_1736;
L_162d:;
    if ((tmp_val) != (0x8000U)) { goto L_1637; }
    goto L_1724;
L_1637:;
    if ((int16_t)(step_cnt) <= (int16_t)(0x0U)) { goto L_16b7; }
    acc = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) + (limit_val));
    acc = rom_fpu_load_i16(1U, acc);
    fp_acc = (fp_acc / mem_fpu_rd64_bits(mem_rd64(0x90A4U, (uint16_t)(0x822))));
    fp_sum = (fp_acc);
    fp_acc = (double)(int16_t)(step_cnt);
    fp_acc = ((double)(int16_t)(step_cnt) * fp_sum);
    fp_acc = (fp_acc + fp_min);
    fp_min = (fp_acc);
    fp_acc = fp_sum;
    fp_acc = (fp_sum * fp_sum);
    fp_ratio = (fp_acc);
    fp_acc = (double)(int16_t)(step_cnt);
    fp_acc = ((double)(int16_t)(step_cnt) * fp_ratio);
    fp_acc = (fp_acc + fp_max);
    fp_max = (fp_acc);
    fp_acc = (double)(int16_t)(slot_idx);
    fp_acc = ((double)(int16_t)(slot_idx) * fp_sum);
    fp_acc = (fp_acc + (double)(int16_t)(status));
    fp_acc = (fp_acc - fp_val);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F8B7_0000(0U);
    fp_ratio = (fp_acc);
    fp_acc = (double)(int16_t)(step_cnt);
    fp_acc = ((double)(int16_t)(step_cnt) * fp_ratio);
    fp_acc = (fp_acc + fp_delta);
    fp_delta = (fp_acc);
L_16b7:;
    fp_acc = (double)(int16_t)(tmp_val);
    fp_acc = ((double)(int16_t)(tmp_val) + fp_min);
    fp_min = (fp_acc);
    acc = (uint16_t)(tmp_val);
    acc = rom_sub_F9A4_0040(4U, acc, data_reg, acc, data_reg);
    acc = rom_fpu_load_i32(2U, acc, data_reg);
    fp_acc = (fp_acc + fp_max);
    fp_max = (fp_acc);
    fp_acc = (double)(int16_t)(tmp_val);
    fp_acc = ((double)(int16_t)(tmp_val) * (double)(int16_t)(slot_idx));
    fp_acc = (fp_acc + (double)(int16_t)(status));
    fp_acc = (fp_acc - fp_val);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F8B7_0000(0U);
    fp_acc = (fp_acc + fp_delta);
    fp_delta = (fp_acc);
    step_cnt = (uint16_t)(0x0U);
    acc = (uint16_t)(tmp_val);
    limit_val = (uint16_t)(acc);
    acc = (uint16_t)(rec_off);
    data_reg = (uint16_t)(flags);
    err_code = (uint16_t)(acc);
    range_hi = (uint16_t)(data_reg);
    goto L_1727;
L_1724:;
    step_cnt = (uint16_t)((step_cnt) + 1U);
L_1727:;
    rec_off = (uint16_t)((rec_off) + (0x2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x4e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x4e) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    tmp_val = (uint16_t)(acc);
    goto L_161f;
L_1736:;
    acc = (uint16_t)(err_code);
    acc = (uint16_t)((acc) - (range_lo));
    data_reg = (uint16_t)((data_reg) - (data_reg));
    { uint16_t divisor = (uint16_t)(mem_rd16(0x90A4U, (uint16_t)(0x82a))); if (divisor != 0U) { uint32_t numer = ((uint32_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    attr_val = (uint16_t)(acc);
    acc = boxcar_fpu_scale_3(limit_val, frame_bp - 0x3c, 0x1130U, frame_bp - 0x40, 0x1130U);
    fp_offset = (fp_acc);
    fp_acc = fp_offset;
    fp_acc = (fp_offset - fp_val);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F8B7_0000(0U);
    fp_thresh = (fp_acc);
    fp_acc = fp_scale;
    fp_acc = (fp_scale - fp_val);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F8B7_0000(0U);
    fp_ratio = (fp_acc);
    fp_acc = (double)(int16_t)(mem_rd16(0x90A4U, (uint16_t)(0x82a)));
    fp_acc = ((double)(int16_t)(mem_rd16(0x90A4U, (uint16_t)(0x82a))) * fp_delta);
    fp_acc = (fp_acc - fp_ratio);
    fp_acc = (fp_acc - fp_thresh);
    dst_reg = (uint16_t)(0x50FFU);
    data_seg = 0xC52EU;
    mem_fpu_wr64(0xC52EU, 0x50FFU, (fp_acc));
    fp_acc = (double)(int16_t)(mem_rd16(0x90A4U, (uint16_t)(0x82a)));
    fp_acc = ((double)(int16_t)(mem_rd16(0x90A4U, (uint16_t)(0x82a))) * fp_min);
    fp_acc = (fp_acc * (double)(int16_t)(slot_idx));
    fp_acc = (fp_acc * (double)(int16_t)(status));
    fp_d = (fp_acc);
    fp_acc = (double)(int16_t)(slot_idx);
    fp_acc = ((double)(int16_t)(slot_idx) * (double)(int16_t)(slot_idx));
    fp_acc = (fp_acc * fp_max);
    fp_c = (fp_acc);
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) + 1U);
    acc = rom_fpu_load_i16(1U, acc);
    fp_b = (fp_acc);
    fp_acc = fp_offset;
    fp_acc = (fp_offset * fp_offset);
    fp_a = (fp_acc);
    fp_acc = fp_scale;
    fp_acc = (fp_scale * fp_scale);
    fp_thresh = (fp_acc);
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * (double)(int16_t)(status));
    fp_acc = (fp_acc * fp_b);
    fp_acc = (fp_acc + fp_c);
    fp_acc = (fp_acc + fp_d);
    fp_ratio = (fp_acc);
    fp_acc = (double)(int16_t)(mem_rd16(0x90A4U, (uint16_t)(0x82a)));
    fp_acc = ((double)(int16_t)(mem_rd16(0x90A4U, (uint16_t)(0x82a))) * fp_ratio);
    fp_acc = (fp_acc - fp_thresh);
    fp_acc = (fp_acc - fp_a);
    dst_reg = (uint16_t)(0x843EU);
    data_seg = 0xFF14U;
    mem_fpu_wr64(0xFF14U, 0x843EU, (fp_acc));
    fp_acc = (double)(int16_t)(slot_idx);
    fp_acc = ((double)(int16_t)(slot_idx) * fp_min);
    fp_a = (fp_acc);
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) + 1U);
    acc = rom_fpu_load_i16(1U, acc);
    fp_thresh = (fp_acc);
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * fp_thresh);
    fp_acc = (fp_acc + fp_a);
    fp_ratio = (fp_acc);
    fp_acc = (double)(int16_t)(mem_rd16(0x90A4U, (uint16_t)(0x82a)));
    fp_acc = ((double)(int16_t)(mem_rd16(0x90A4U, (uint16_t)(0x82a))) * fp_ratio);
    fp_acc = (fp_acc - fp_scale);
    fp_acc = (fp_acc - fp_offset);
    dst_reg = (uint16_t)(0x9A35U);
    data_seg = 0x09DAU;
    mem_fpu_wr64(0x09DAU, 0x9A35U, (fp_acc));
    dst_reg = (uint16_t)(0x828FU);
    data_seg = 0xC483U;
    acc = (uint16_t)(attr_val);
    mem_wr16(0xC483U, 0x828FU, (uint16_t)(acc));
    fp_acc = fp_scale;
    dst_reg = (uint16_t)(0x8D06U);
    data_seg = 0x5286U;
    mem_fpu_wr64(0x5286U, 0x8D06U, (fp_scale));
    fp_acc = fp_offset;
    dst_reg = (uint16_t)(0x16FFU);
    data_seg = 0x895AU;
    mem_fpu_wr64(0x895AU, 0x16FFU, (fp_offset));
    fp_acc = fp_val;
    dst_reg = (uint16_t)(0x4E86U);
    data_seg = 0x89FFU;
    mem_fpu_wr64(0x89FFU, 0x4E86U, (fp_val));
    goto L_18d8;
L_18b9:;
    fp_acc = 0.0;
    dst_reg = (uint16_t)(0x8D06U);
    data_seg = 0x5286U;
    mem_fpu_wr64(0x5286U, 0x8D06U, (0.0));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    mem_wr16(0xC483U, 0x828FU, (uint16_t)(acc));
L_18d8:;
    dst_reg = (uint16_t)(0x5096U);
    data_seg = 0xC5FFU;
    acc = (uint16_t)(cur_val);
    mem_wr16(0xC5FFU, 0x5096U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * 90A4:18E8 (phys 0x92328..0x923ED, size=198B)
 * Waveform statistics & extrema engine: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_stat_fpu_scale_7(void)
{
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x90A4U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_val; (void)status; (void)fp_tmp; (void)base_reg;
    status = (uint16_t)(0x1U);
    fp_acc = 0.0;
    fp_val = (0.0);
    if ((mem_rd16(0x8BFFU, 0x4EBEU)) != (0x0U)) { goto L_197e; }
    acc = wfm_stat_process_4(0x143U);
    acc = (uint16_t)((acc) - 1U);
    if ((uint16_t)(acc) > (uint16_t)(0x9U)) { goto L_197e; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) + (0x55U)) & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) + (0x55U)) & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) + (0x9EU)) & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) + (0x9EU)) & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) + (0x9EU)) & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) + (0x9EU)) & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) + (0x9EU)) & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) + (0x9EU)) & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) + (0x55U)) & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) + (0x2EU)) & 0xFFU));
    dst_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(0x848)));
    data_seg = mem_rd16(data_seg, (uint16_t)((0x848) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_197e; }
    if ((mem_rd16(0xC483U, 0x828FU)) != (0x0U)) { goto L_1953; }
    dst_reg = (uint16_t)(0x8D06U);
    data_seg = 0x5286U;
    fp_acc = mem_fpu_rd64(0x5286U, 0x8D06U);
    goto L_1975;
L_1953:;
    acc = (uint16_t)(mem_rd16(0xC483U, 0x828FU));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = rom_fpu_load_i16(1U, acc);
    fp_scale = (fp_acc);
    dst_reg = (uint16_t)(0x9A35U);
    data_seg = 0x09DAU;
    fp_acc = mem_fpu_rd64(0x09DAU, 0x9A35U);
    fp_acc = (mem_fpu_rd64(0x09DAU, 0x9A35U) / fp_scale);
L_1975:;
    fp_val = (fp_acc);
    status = (uint16_t)(0x0U);
L_197e:;
    acc = param_meas_val_set(0x143U, 0x2U, frame_bp - 0xa, 0x1130U);
    acc = param_meas_val_set(0x143U, 0x5U, frame_bp - 8, 0x1130U);
    return acc;
}

/* ============================================================================
 * 90A4:19AE (phys 0x923EE..0x924CD, size=224B)
 * Waveform statistics & extrema engine: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_stat_fpu_scale_8(void)
{
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x90A4U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_val; (void)status; (void)fp_tmp; (void)base_reg; (void)data_seg;
    status = (uint16_t)(0x1U);
    fp_acc = 0.0;
    fp_val = (0.0);
    if ((mem_rd16(0x8BFFU, 0x4EBEU)) == (0x0U)) { goto L_19cf; }
    goto L_1a5e;
L_19cf:;
    acc = wfm_stat_process_4(0x144U);
    acc = (uint16_t)((acc) - 1U);
    if ((uint16_t)(acc) > (uint16_t)(0x9U)) { goto L_1a5e; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc) + (0x51EU));
    acc = (uint16_t)((acc) + (0x57EU));
    if ((int16_t)(cmp_lhs) <= (int16_t)(cmp_rhs)) { goto L_19fd; }
L_19fd:;
    acc = (uint16_t)((acc) + (0xC52EU));
    acc = (uint16_t)((acc) - 1U);
    mem_wr8(0x1130U, (uint16_t)(frame_bp + dst_reg + 0x3d), (uint8_t)((mem_rd8(0x1130U, (uint16_t)(frame_bp + dst_reg + 0x3d))) | ((uint8_t)(acc & 0xFFU))));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_1a5e; }
    if ((mem_rd16(0xC483U, 0x828FU)) != (0x0U)) { goto L_1a26; }
    dst_reg = (uint16_t)(0x8D06U);
    data_seg = 0x5286U;
    fp_acc = mem_fpu_rd64(0x5286U, 0x8D06U);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F8B7_0000(0U);
    goto L_1a52;
L_1a26:;
    acc = (uint16_t)(mem_rd16(0xC483U, 0x828FU));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = rom_fpu_load_i16(1U, acc);
    fp_scale = (fp_acc);
    dst_reg = (uint16_t)(0x843EU);
    data_seg = 0xFF14U;
    fp_acc = mem_fpu_rd64(0xFF14U, 0x843EU);
    fp_acc = (mem_fpu_rd64(0xFF14U, 0x843EU) / fp_scale);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9E6_00D4(0U);
L_1a52:;
    fp_val = (fp_acc);
    status = (uint16_t)(0x0U);
L_1a5e:;
    acc = param_meas_val_set(0x144U, 0x2U, frame_bp - 0xa, 0x1130U);
    acc = param_meas_val_set(0x144U, 0x5U, frame_bp - 8, 0x1130U);
    return acc;
}

/* ============================================================================
 * 90A4:1A8E (phys 0x924CE..0x92589, size=188B)
 * Waveform statistics & extrema engine: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_stat_fpu_scale_9(void)
{
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x90A4U, ext_seg = 0x90A4U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_val; (void)status; (void)fp_tmp; (void)base_reg; (void)src_reg; (void)ext_seg;
    status = (uint16_t)(0x1U);
    fp_acc = 0.0;
    fp_val = (0.0);
    if ((mem_rd16(0x8BFFU, 0x4EBEU)) != (0x0U)) { goto L_1b1a; }
    acc = wfm_stat_process_4(0x149U);
    acc = (uint16_t)((acc) - 1U);
    if ((uint16_t)(acc) > (uint16_t)(0x8U)) { goto L_1b1a; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc) + (0x63AU));
    acc = (uint16_t)((acc) + (0x63AU));
    cmp_lhs = (uint16_t)((uint8_t)(acc & 0xFFU)); cmp_rhs = (uint16_t)(mem_rd8(data_seg, (uint16_t)(0x63a)));
    cmp_lhs = (uint16_t)((uint8_t)(acc & 0xFFU)); cmp_rhs = (uint16_t)(mem_rd8(data_seg, (uint16_t)(0x63a)));
    cmp_lhs = (uint16_t)((uint8_t)(acc & 0xFFU)); cmp_rhs = (uint16_t)(mem_rd8(data_seg, (uint16_t)(0xc52e)));
    acc = (uint16_t)((acc) - 1U);
    mem_wr8(0x1130U, (uint16_t)(frame_bp + dst_reg + 0x3d), (uint8_t)((mem_rd8(0x1130U, (uint16_t)(frame_bp + dst_reg + 0x3d))) | ((uint8_t)(acc & 0xFFU))));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_1b1a; }
    if ((mem_rd16(0xC483U, 0x828FU)) != (0x0U)) { goto L_1af2; }
    fp_acc = 0.0;
    goto L_1b11;
L_1af2:;
    fp_acc = (double)(int16_t)(mem_rd16(0x90A4U, (uint16_t)(0x82a)));
    fp_scale = ((double)(int16_t)(mem_rd16(0x90A4U, (uint16_t)(0x82a))));
    src_reg = (uint16_t)(0x50FFU);
    ext_seg = 0xC52EU;
    dst_reg = (uint16_t)(0x4045U);
    data_seg = 0x013DU;
    fp_acc = mem_fpu_rd64(0x013DU, 0x4045U);
    fp_acc = (mem_fpu_rd64(0x013DU, 0x4045U) / fp_scale);
    fp_acc = (fp_acc * mem_fpu_rd64(0xC52EU, 0x50FFU));
L_1b11:;
    fp_val = (fp_acc);
    status = (uint16_t)(0x0U);
L_1b1a:;
    acc = param_meas_val_set(0x149U, 0x2U, frame_bp - 0xa, 0x1130U);
    acc = param_meas_val_set(0x149U, 0x5U, frame_bp - 8, 0x1130U);
    return acc;
}

/* ============================================================================
 * 90A4:1B4A (phys 0x9258A..0x92673, size=234B)
 * Waveform statistics & extrema engine: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_stat_fpu_scale_10(void)
{
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x90A4U, ext_seg = 0x90A4U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_val; (void)status; (void)fp_tmp; (void)base_reg; (void)src_reg;
    status = (uint16_t)(0x1U);
    fp_acc = 0.0;
    fp_val = (0.0);
    if ((mem_rd16(0x8BFFU, 0x4EBEU)) == (0x0U)) { goto L_1b6b; }
    goto L_1c04;
L_1b6b:;
    acc = wfm_stat_process_4(0x14AU);
    acc = (uint16_t)((acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(0x9U)) { goto L_1b80; }
    goto L_1c04;
L_1b80:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    frame_bp = (uint16_t)(0xBD06U);
    frame_bp = (uint16_t)(0x2406U);
    ext_seg = (uint16_t)(ext_seg);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) & (0x7U)) & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) & (0x7U)) & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) & (0x7U)) & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) & (0x7U)) & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) & (0x7U)) & 0xFFU));
    frame_bp = (uint16_t)(0x2E06U);
    dst_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(0x848)));
    data_seg = mem_rd16(data_seg, (uint16_t)((0x848) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_1c04; }
    if ((mem_rd16(0xC483U, 0x828FU)) != (0x0U)) { goto L_1bb6; }
    fp_acc = 0.0;
    goto L_1bfb;
L_1bb6:;
    fp_acc = (double)(int16_t)(mem_rd16(0x90A4U, (uint16_t)(0x82a)));
    fp_min = ((double)(int16_t)(mem_rd16(0x90A4U, (uint16_t)(0x82a))));
    dst_reg = (uint16_t)(0x4045U);
    data_seg = 0x013DU;
    fp_acc = mem_fpu_rd64(0x013DU, 0x4045U);
    fp_acc = (mem_fpu_rd64(0x013DU, 0x4045U) / fp_min);
    fp_offset = (fp_acc);
    src_reg = (uint16_t)(0x828FU);
    ext_seg = 0xC483U;
    dst_reg = (uint16_t)(0x4E86U);
    data_seg = 0x89FFU;
    fp_acc = (double)(int16_t)(mem_rd16(0x90A4U, (uint16_t)(0x82a)));
    fp_acc = ((double)(int16_t)(mem_rd16(0x90A4U, (uint16_t)(0x82a))) * mem_fpu_rd64(0x89FFU, 0x4E86U));
    fp_acc = (fp_acc * (double)(int16_t)mem_rd16(0xC483U, 0x828FU));
    fp_scale = (fp_acc);
    dst_reg = (uint16_t)(0x9A35U);
    data_seg = 0x09DAU;
    fp_acc = mem_fpu_rd64(0x09DAU, 0x9A35U);
    fp_acc = (mem_fpu_rd64(0x09DAU, 0x9A35U) - fp_scale);
    fp_acc = (fp_acc * fp_offset);
L_1bfb:;
    fp_val = (fp_acc);
    status = (uint16_t)(0x0U);
L_1c04:;
    acc = param_meas_val_set(0x14AU, 0x2U, frame_bp - 0xa, 0x1130U);
    acc = param_meas_val_set(0x14AU, 0x5U, frame_bp - 8, 0x1130U);
    return acc;
}

/* ============================================================================
 * 90A4:1C34 (phys 0x92674..0x92731, size=190B)
 * Waveform statistics & extrema engine: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_stat_fpu_scale_11(void)
{
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x90A4U, ext_seg = 0x90A4U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_val; (void)status; (void)fp_tmp; (void)base_reg; (void)src_reg; (void)ext_seg;
    status = (uint16_t)(0x1U);
    fp_acc = 0.0;
    fp_val = (0.0);
    if ((mem_rd16(0x8BFFU, 0x4EBEU)) != (0x0U)) { goto L_1cc2; }
    acc = wfm_stat_process_4(0x14BU);
    acc = (uint16_t)((acc) - 1U);
    if ((uint16_t)(acc) > (uint16_t)(0x9U)) { goto L_1cc2; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(0xa107)));
    ext_seg = (uint16_t)(0U);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(0xe207)));
    ext_seg = (uint16_t)(0U);
    if (--cnt_reg != 0U) { goto L_1c82; }
    if (--cnt_reg != 0U) { goto L_1c86; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(0x2e07)));
L_1c82:;
    dst_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(0x848)));
    data_seg = mem_rd16(data_seg, (uint16_t)((0x848) + 2U));
L_1c86:;
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) != (0x0U)) { goto L_1cc2; }
    if ((mem_rd16(0xC483U, 0x828FU)) != (0x0U)) { goto L_1c9a; }
    fp_acc = 0.0;
    goto L_1cb9;
L_1c9a:;
    fp_acc = (double)(int16_t)(mem_rd16(0x90A4U, (uint16_t)(0x82a)));
    fp_scale = ((double)(int16_t)(mem_rd16(0x90A4U, (uint16_t)(0x82a))));
    src_reg = (uint16_t)(0x843EU);
    ext_seg = 0xFF14U;
    dst_reg = (uint16_t)(0x4045U);
    data_seg = 0x013DU;
    fp_acc = mem_fpu_rd64(0x013DU, 0x4045U);
    fp_acc = (mem_fpu_rd64(0x013DU, 0x4045U) / fp_scale);
    fp_acc = (fp_acc * mem_fpu_rd64(0xFF14U, 0x843EU));
L_1cb9:;
    fp_val = (fp_acc);
    status = (uint16_t)(0x0U);
L_1cc2:;
    acc = param_meas_val_set(0x14BU, 0x2U, frame_bp - 0xa, 0x1130U);
    acc = param_meas_val_set(0x14BU, 0x5U, frame_bp - 8, 0x1130U);
    return acc;
}

/* ============================================================================
 * 9278:0000 (phys 0x92780..0x92837, size=184B)
 * Waveform edge & transition detector: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_edge_dispatch(void)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9278U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_val; (void)status; (void)fp_tmp;
    status = (uint16_t)(0x1U);
    fp_acc = 0.0;
    fp_val = (0.0);
    if ((mem_rd16(0x1EE5U, 0x0020U)) != (0x0U)) { goto L_0088; }
    acc = wfm_stat_process_4(0x13FU);
    acc = (uint16_t)((acc) - 1U);
    if ((uint16_t)(acc) > (uint16_t)(0x9U)) { goto L_0088; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_004d;
    case 1U: goto L_004d;
    case 2U: goto L_004d;
    case 3U: goto L_0088;
    case 4U: goto L_0088;
    case 5U: goto L_0088;
    case 6U: goto L_0088;
    case 7U: goto L_0088;
    case 8U: goto L_0088;
    case 9U: goto L_004d;
    default: break;
    }
L_004d:;
    acc = meas_aux1_eval(0U, frame_bp - 0xe, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = boxcar_fpu_scale_3(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)), mem_rd16(0x9278U, (uint16_t)(0xc20)), mem_rd16(0x9278U, (uint16_t)(0xc22)), mem_rd16(0x9278U, (uint16_t)(0xc24)), mem_rd16(0x9278U, (uint16_t)(0xc26)));
    fp_val = (fp_acc);
    status = (uint16_t)(0x0U);
L_0088:;
    acc = param_meas_val_set(0x13FU, 0x2U, frame_bp - 0xa, 0x1130U);
    acc = param_meas_val_set(0x13FU, 0x5U, frame_bp - 8, 0x1130U);
    return acc;
}

/* ============================================================================
 * 9278:00B8 (phys 0x92838..0x928EF, size=184B)
 * Waveform edge & transition detector: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_edge_dispatch_2(void)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9278U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_val; (void)status; (void)fp_tmp;
    status = (uint16_t)(0x1U);
    fp_acc = 0.0;
    fp_val = (0.0);
    if ((mem_rd16(0x1EE5U, 0x0020U)) != (0x0U)) { goto L_0140; }
    acc = wfm_stat_process_4(0x140U);
    acc = (uint16_t)((acc) - 1U);
    if ((uint16_t)(acc) > (uint16_t)(0x9U)) { goto L_0140; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0105;
    case 1U: goto L_0105;
    case 2U: goto L_0105;
    case 3U: goto L_0140;
    case 4U: goto L_0140;
    case 5U: goto L_0140;
    case 6U: goto L_0140;
    case 7U: goto L_0140;
    case 8U: goto L_0140;
    case 9U: goto L_0105;
    default: break;
    }
L_0105:;
    acc = meas_aux1_eval(0U, frame_bp - 0xe, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = boxcar_fpu_scale_3(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)), mem_rd16(0x9278U, (uint16_t)(0xc20)), mem_rd16(0x9278U, (uint16_t)(0xc22)), mem_rd16(0x9278U, (uint16_t)(0xc24)), mem_rd16(0x9278U, (uint16_t)(0xc26)));
    fp_val = (fp_acc);
    status = (uint16_t)(0x0U);
L_0140:;
    acc = param_meas_val_set(0x140U, 0x2U, frame_bp - 0xa, 0x1130U);
    acc = param_meas_val_set(0x140U, 0x5U, frame_bp - 8, 0x1130U);
    return acc;
}

/* ============================================================================
 * 9278:0170 (phys 0x928F0..0x929A7, size=184B)
 * Waveform edge & transition detector: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_edge_dispatch_3(void)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9278U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_val; (void)status; (void)fp_tmp;
    status = (uint16_t)(0x1U);
    fp_acc = 0.0;
    fp_val = (0.0);
    if ((mem_rd16(0x1EE5U, 0x0020U)) != (0x0U)) { goto L_01f8; }
    acc = wfm_stat_process_4(0x142U);
    acc = (uint16_t)((acc) - 1U);
    if ((uint16_t)(acc) > (uint16_t)(0x9U)) { goto L_01f8; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_01bd;
    case 1U: goto L_01bd;
    case 2U: goto L_01bd;
    case 3U: goto L_01f8;
    case 4U: goto L_01f8;
    case 5U: goto L_01f8;
    case 6U: goto L_01f8;
    case 7U: goto L_01f8;
    case 8U: goto L_01f8;
    case 9U: goto L_01bd;
    default: break;
    }
L_01bd:;
    acc = meas_aux1_eval(0U, frame_bp - 0xe, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = boxcar_fpu_scale_3(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)), mem_rd16(0x9278U, (uint16_t)(0xc20)), mem_rd16(0x9278U, (uint16_t)(0xc22)), mem_rd16(0x9278U, (uint16_t)(0xc24)), mem_rd16(0x9278U, (uint16_t)(0xc26)));
    fp_val = (fp_acc);
    status = (uint16_t)(0x0U);
L_01f8:;
    acc = param_meas_val_set(0x142U, 0x2U, frame_bp - 0xa, 0x1130U);
    acc = param_meas_val_set(0x142U, 0x5U, frame_bp - 8, 0x1130U);
    return acc;
}

/* ============================================================================
 * 9278:0228 (phys 0x929A8..0x92A63, size=188B)
 * Waveform edge & transition detector: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_edge_dispatch_4(void)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9278U, ext_seg = 0x9278U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_val; (void)status; (void)fp_tmp;
    status = (uint16_t)(0x1U);
    fp_acc = 0.0;
    fp_val = (0.0);
    if ((mem_rd16(0x1EE5U, 0x0020U)) != (0x0U)) { goto L_02b4; }
    acc = wfm_stat_process_4(0x141U);
    acc = (uint16_t)((acc) - 1U);
    if ((uint16_t)(acc) > (uint16_t)(0x9U)) { goto L_02b4; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0275;
    case 1U: goto L_02b4;
    case 2U: goto L_0275;
    case 3U: goto L_02b4;
    case 4U: goto L_02b4;
    case 5U: goto L_02b4;
    case 6U: goto L_02b4;
    case 7U: goto L_02b4;
    case 8U: goto L_02b4;
    case 9U: goto L_0275;
    default: break;
    }
L_0275:;
    acc = meas_aux1_eval(0U, frame_bp - 0xe, 0x1130U);
    dst_reg = (uint16_t)(0x0014U);
    data_seg = 0x1EE5U;
    fp_acc = mem_fpu_rd32(0x1EE5U, 0x0014U);
    cur_val = (uint16_t)(int16_t)(mem_fpu_rd32(0x1EE5U, 0x0014U));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    acc = (uint16_t)((acc) - (mem_rd16(ext_seg, (uint16_t)(src_reg + 8))));
    acc = rom_fpu_load_u16(1U, acc);
    fp_acc = (fp_acc * (double)(int16_t)(cur_val));
    fp_val = (fp_acc);
    status = (uint16_t)(0x0U);
L_02b4:;
    acc = param_meas_val_set(0x141U, 0x2U, frame_bp - 0xa, 0x1130U);
    acc = param_meas_val_set(0x141U, 0x5U, frame_bp - 8, 0x1130U);
    return acc;
}

/* ============================================================================
 * 9278:02E4 (phys 0x92A64..0x92B14, size=177B)
 * Waveform edge & transition detector: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_edge_dispatch_5(void)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9278U, ext_seg = 0x9278U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_val; (void)status; (void)fp_tmp;
    status = (uint16_t)(0x1U);
    fp_acc = 0.0;
    fp_val = (0.0);
    if ((mem_rd16(0x1EE5U, 0x0020U)) != (0x0U)) { goto L_0365; }
    acc = wfm_stat_process_4(0x13DU);
    acc = (uint16_t)((acc) - 1U);
    if ((uint16_t)(acc) > (uint16_t)(0x9U)) { goto L_0365; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0331;
    case 1U: goto L_0365;
    case 2U: goto L_0365;
    case 3U: goto L_0365;
    case 4U: goto L_0365;
    case 5U: goto L_0365;
    case 6U: goto L_0365;
    case 7U: goto L_0365;
    case 8U: goto L_0365;
    case 9U: goto L_0331;
    default: break;
    }
L_0331:;
    acc = meas_aux2_eval(0U, frame_bp - 0xe, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x4c))) != (0x0U)) { goto L_0365; }
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x64))) != (0x0U)) { goto L_0365; }
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x5a)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x5a))) - mem_fpu_rd64_bits(mem_rd64(ext_seg, (uint16_t)(src_reg + 0x32))));
    fp_val = (fp_acc);
    status = (uint16_t)(0x0U);
L_0365:;
    acc = param_meas_val_set(0x13DU, 0x2U, frame_bp - 0xa, 0x1130U);
    acc = param_meas_val_set(0x13DU, 0x5U, frame_bp - 8, 0x1130U);
    return acc;
}

/* ============================================================================
 * 9278:0395 (phys 0x92B15..0x92BD3, size=191B)
 * Waveform edge & transition detector: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_edge_dispatch_6(void)
{
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9278U, ext_seg = 0x9278U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_val; (void)status; (void)fp_tmp;
    status = (uint16_t)(0x1U);
    fp_acc = 0.0;
    fp_val = (0.0);
    if ((mem_rd16(0x1EE5U, 0x0020U)) != (0x0U)) { goto L_0424; }
    acc = wfm_stat_process_4(0x13EU);
    acc = (uint16_t)((acc) - 1U);
    if ((uint16_t)(acc) > (uint16_t)(0x9U)) { goto L_0424; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_03e2;
    case 1U: goto L_0424;
    case 2U: goto L_0424;
    case 3U: goto L_0424;
    case 4U: goto L_0424;
    case 5U: goto L_0424;
    case 6U: goto L_0424;
    case 7U: goto L_0424;
    case 8U: goto L_0424;
    case 9U: goto L_03e2;
    default: break;
    }
L_03e2:;
    acc = meas_aux2_eval(0U, frame_bp - 0xe, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x4c))) != (0x0U)) { goto L_0424; }
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x64))) != (0x0U)) { goto L_0424; }
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x5a)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x5a))) - mem_fpu_rd64_bits(mem_rd64(ext_seg, (uint16_t)(src_reg + 0x32))));
    fp_scale = (fp_acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x9278U, (uint16_t)(0xc28)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0x9278U, (uint16_t)(0xc28))) / fp_scale);
    fp_val = (fp_acc);
    status = (uint16_t)(0x0U);
L_0424:;
    acc = param_meas_val_set(0x13EU, 0x2U, frame_bp - 0xa, 0x1130U);
    acc = param_meas_val_set(0x13EU, 0x5U, frame_bp - 8, 0x1130U);
    return acc;
}

/* ============================================================================
 * 9278:0454 (phys 0x92BD4..0x92C84, size=177B)
 * Waveform edge & transition detector: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_edge_dispatch_7(void)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9278U, ext_seg = 0x9278U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_val; (void)status; (void)fp_tmp;
    status = (uint16_t)(0x1U);
    fp_acc = 0.0;
    fp_val = (0.0);
    if ((mem_rd16(0x1EE5U, 0x0020U)) != (0x0U)) { goto L_04d5; }
    acc = wfm_stat_process_4(0x147U);
    acc = (uint16_t)((acc) - 1U);
    if ((uint16_t)(acc) > (uint16_t)(0x9U)) { goto L_04d5; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_04a1;
    case 1U: goto L_04d5;
    case 2U: goto L_04d5;
    case 3U: goto L_04d5;
    case 4U: goto L_04d5;
    case 5U: goto L_04d5;
    case 6U: goto L_04d5;
    case 7U: goto L_04d5;
    case 8U: goto L_04d5;
    case 9U: goto L_04a1;
    default: break;
    }
L_04a1:;
    acc = meas_aux2_eval(0U, frame_bp - 0xe, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x4c))) != (0x0U)) { goto L_04d5; }
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x58))) != (0x0U)) { goto L_04d5; }
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x4e)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x4e))) - mem_fpu_rd64_bits(mem_rd64(ext_seg, (uint16_t)(src_reg + 0x32))));
    fp_val = (fp_acc);
    status = (uint16_t)(0x0U);
L_04d5:;
    acc = param_meas_val_set(0x147U, 0x2U, frame_bp - 0xa, 0x1130U);
    acc = param_meas_val_set(0x147U, 0x5U, frame_bp - 8, 0x1130U);
    return acc;
}

/* ============================================================================
 * 9278:0505 (phys 0x92C85..0x92DC8, size=324B)
 * Waveform edge & transition detector: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_edge_dispatch_8(void)
{
    uint16_t attr_val = 0U;
    uint16_t flags = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9278U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)attr_val; (void)limit_val; (void)status; (void)step_cnt; (void)fp_tmp;
    status = (uint16_t)(0x1U);
    fp_acc = 0.0;
    fp_val = (0.0);
    if ((mem_rd16(0x1EE5U, 0x0020U)) == (0x0U)) { goto L_0527; }
    goto L_0619;
L_0527:;
    acc = wfm_stat_process_4(0x148U);
    acc = (uint16_t)((acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(0x9U)) { goto L_053c; }
    goto L_0619;
L_053c:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0559;
    case 1U: goto L_0619;
    case 2U: goto L_0619;
    case 3U: goto L_0619;
    case 4U: goto L_0619;
    case 5U: goto L_0619;
    case 6U: goto L_0619;
    case 7U: goto L_0619;
    case 8U: goto L_0619;
    case 9U: goto L_0559;
    default: break;
    }
L_0559:;
    acc = meas_val_eval(0x135U, frame_bp - 0x18, 0x1130U);
    acc = meas_desc_get_record(mem_rd16(0x1EE5U, 0x0018U), frame_bp - 0x7e, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x7e);
    data_reg = (uint16_t)(0x1130U);
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x82)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x82) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    attr_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
    flags = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x18)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x18) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa)));
    fp_scale = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa))));
L_05a7:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x82)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x82) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
    flags = (uint16_t)(acc);
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(3U, frame_bp - 8, 0x1130U, mem_rd16(0x1EE5U, 0x0018U));
    acc = wfm_stat_fpu_scale_3(frame_bp - 0x84, 0x1130U, frame_bp - 0x86, 0x1130U, 0U);
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(flags);
    attr_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x82)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x82) + 2U));
    acc = (uint16_t)(slot_idx);
    if ((acc) == (mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2c)))) { goto L_05f8; }
    if ((slot_idx) != (0x2U)) { goto L_05a7; }
L_05f8:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x82)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x82) + 2U));
    acc = (uint16_t)(slot_idx);
    if ((acc) != (mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2c)))) { goto L_0619; }
    dst_reg = (uint16_t)(0x0008U);
    data_seg = 0x1EE5U;
    fp_acc = fp_val;
    fp_acc = (fp_val + mem_fpu_rd64(0x1EE5U, 0x0008U));
    fp_val = (fp_acc);
    status = (uint16_t)(0x0U);
L_0619:;
    acc = param_meas_val_set(0x148U, 0x2U, frame_bp - 0x12, 0x1130U);
    acc = param_meas_val_set(0x148U, 0x5U, frame_bp - 8, 0x1130U);
    return acc;
}

/* ============================================================================
 * 9278:0649 (phys 0x92DC9..0x92F52, size=394B)
 * Waveform edge & transition detector: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_edge_dispatch_9(void)
{
    uint16_t attr_val = 0U;
    uint16_t flags = 0U;
    double fp_max = 0.0;
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9278U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)attr_val; (void)flags; (void)fp_max; (void)limit_val; (void)status; (void)tmp_val; (void)fp_tmp;
    status = (uint16_t)(0x1U);
    fp_acc = 0.0;
    fp_max = (0.0);
    if ((mem_rd16(0x1EE5U, 0x0020U)) == (0x0U)) { goto L_066b; }
    goto L_07a3;
L_066b:;
    acc = wfm_stat_process_4(0x145U);
    acc = (uint16_t)((acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(0x9U)) { goto L_0680; }
    goto L_07a3;
L_0680:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_069d;
    case 1U: goto L_07a3;
    case 2U: goto L_069d;
    case 3U: goto L_07a3;
    case 4U: goto L_07a3;
    case 5U: goto L_07a3;
    case 6U: goto L_07a3;
    case 7U: goto L_07a3;
    case 8U: goto L_07a3;
    case 9U: goto L_069d;
    default: break;
    }
L_069d:;
    acc = meas_val_eval(0x131U, frame_bp - 0xa0, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa0)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa0) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa))));
    acc = meas_val_eval(0x132U, frame_bp - 0xa0, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa0)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa0) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa)));
    fp_scale = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa))));
    acc = meas_desc_get_record(mem_rd16(0x1EE5U, 0x0018U), frame_bp - 0x98, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x98);
    data_reg = (uint16_t)(0x1130U);
    flags = (uint16_t)(acc);
    attr_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x9c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x9c) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
    limit_val = (uint16_t)(acc);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(4U, frame_bp - 0x20, 0x1130U, frame_bp - 0x18, 0x1130U);
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(1U, mem_rd16(0x1EE5U, 0x0018U));
    acc = wfm_stat_fpu_scale_4(frame_bp - 0x30, 0x1130U, frame_bp - 0x32, 0x1130U, frame_bp - 0x2c, 0x1130U, frame_bp - 0x2e, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_07a3; }
    fp_acc = fp_min;
    fp_acc = (fp_min - fp_offset);
    fp_max = (fp_acc);
    dst_reg = (uint16_t)(0x0008U);
    data_seg = 0x1EE5U;
    fp_acc = mem_fpu_rd64(0x1EE5U, 0x0008U);
    fp_acc = (mem_fpu_rd64(0x1EE5U, 0x0008U) + fp_min);
    fp_min = (fp_acc);
    fp_acc = mem_fpu_rd64(0x1EE5U, 0x0008U);
    fp_acc = (mem_fpu_rd64(0x1EE5U, 0x0008U) + fp_offset);
    fp_offset = (fp_acc);
    acc = param_meas_aux2_set(0U, 0x2U, frame_bp - 0x18, 0x1130U);
    acc = param_meas_aux2_set(0U, 0x3U, frame_bp - 0x20, 0x1130U);
    status = (uint16_t)(0x0U);
L_07a3:;
    acc = param_meas_val_set(0x145U, 0x2U, frame_bp - 0x2a, 0x1130U);
    acc = param_meas_val_set(0x145U, 0x5U, frame_bp - 0x28, 0x1130U);
    return acc;
}

/* ============================================================================
 * 9278:07D3 (phys 0x92F53..0x930DD, size=395B)
 * Waveform edge & transition detector: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_edge_dispatch_10(void)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    double fp_max = 0.0;
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9278U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)attr_val; (void)cur_val; (void)flags; (void)fp_max; (void)slot_idx; (void)status; (void)fp_tmp;
    status = (uint16_t)(0x1U);
    fp_acc = 0.0;
    fp_max = (0.0);
    if ((mem_rd16(0x1EE5U, 0x0020U)) == (0x0U)) { goto L_07f5; }
    goto L_092e;
L_07f5:;
    acc = wfm_stat_process_4(0x146U);
    acc = (uint16_t)((acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(0x9U)) { goto L_080a; }
    goto L_092e;
L_080a:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0827;
    case 1U: goto L_092e;
    case 2U: goto L_0827;
    case 3U: goto L_092e;
    case 4U: goto L_092e;
    case 5U: goto L_092e;
    case 6U: goto L_092e;
    case 7U: goto L_092e;
    case 8U: goto L_092e;
    case 9U: goto L_0827;
    default: break;
    }
L_0827:;
    acc = meas_val_eval(0x131U, frame_bp - 0xa0, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa0)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa0) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa))));
    acc = meas_val_eval(0x132U, frame_bp - 0xa0, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa0)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa0) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa)));
    fp_scale = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0xa))));
    acc = meas_desc_get_record(mem_rd16(0x1EE5U, 0x0018U), frame_bp - 0x98, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x98);
    data_reg = (uint16_t)(0x1130U);
    flags = (uint16_t)(acc);
    attr_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x9c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x9c) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10)));
    cur_val = (uint16_t)(acc);
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(4U, frame_bp - 0x18, 0x1130U, frame_bp - 0x20, 0x1130U);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(1U, mem_rd16(0x1EE5U, 0x0018U));
    acc = wfm_stat_fpu_scale_4(frame_bp - 0x2c, 0x1130U, frame_bp - 0x2e, 0x1130U, frame_bp - 0x30, 0x1130U, frame_bp - 0x32, 0x1130U);
    if ((acc) != (0x1U)) { goto L_092e; }
    fp_acc = fp_offset;
    fp_acc = (fp_offset - fp_min);
    fp_max = (fp_acc);
    dst_reg = (uint16_t)(0x0008U);
    data_seg = 0x1EE5U;
    fp_acc = mem_fpu_rd64(0x1EE5U, 0x0008U);
    fp_acc = (mem_fpu_rd64(0x1EE5U, 0x0008U) + fp_offset);
    fp_offset = (fp_acc);
    fp_acc = mem_fpu_rd64(0x1EE5U, 0x0008U);
    fp_acc = (mem_fpu_rd64(0x1EE5U, 0x0008U) + fp_min);
    fp_min = (fp_acc);
    acc = param_meas_aux2_set(0U, 0x6U, frame_bp - 0x20, 0x1130U);
    acc = param_meas_aux2_set(0U, 0x5U, frame_bp - 0x18, 0x1130U);
    status = (uint16_t)(0x0U);
L_092e:;
    acc = param_meas_val_set(0x146U, 0x2U, frame_bp - 0x2a, 0x1130U);
    acc = param_meas_val_set(0x146U, 0x5U, frame_bp - 0x28, 0x1130U);
    return acc;
}

/* ============================================================================
 * 9278:095E (phys 0x930DE..0x9339B, size=702B)
 * Waveform edge & transition detector: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t wfm_edge_fpu_calc(void)
{
    uint16_t cur_val = 0U;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9278U, ext_seg = 0x9278U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)fp_scale; (void)fp_tmp; (void)data_reg;
    cur_val = (uint16_t)(0x1U);
    fp_acc = 0.0;
    fp_scale = (0.0);
    if ((mem_rd16(0x1EE5U, 0x0020U)) == (0x0U)) { goto L_097f; }
    goto L_0bec;
L_097f:;
    acc = param_meas_desc_get(mem_rd16(0x1EE5U, 0x0018U), 0x16U, mem_rd16(0x9278U, (uint16_t)(0xc38)), mem_rd16(0x9278U, (uint16_t)(0xc3a)));
    acc = (uint16_t)(mem_rd16(0x1EECU, 0x0000U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9278U, (uint16_t)(0xc44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9278U, (uint16_t)(0xc40))));
    data_seg = (uint16_t)(mem_rd16(0x9278U, (uint16_t)(0xc42)));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x42)));
    dst_reg = (uint16_t)(0x000AU);
    data_seg = 0x1EECU;
    mem_fpu_wr64(0x1EECU, 0x000AU, (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x42)))));
    acc = (uint16_t)(mem_rd16(0x1EECU, 0x0000U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x9278U, (uint16_t)(0xc44))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9278U, (uint16_t)(0xc40))));
    data_seg = (uint16_t)(mem_rd16(0x9278U, (uint16_t)(0xc42)));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x3a)));
    dst_reg = (uint16_t)(0x0002U);
    data_seg = 0x1EECU;
    mem_fpu_wr64(0x1EECU, 0x0002U, (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x3a)))));
    acc = param_trace_desc_get(mem_rd16(0x1EECU, 0x0000U), 0x6U, mem_rd16(0x9278U, (uint16_t)(0xc4a)), mem_rd16(0x9278U, (uint16_t)(0xc4c)));
    acc = param_trace_desc_get(mem_rd16(0x1EECU, 0x0000U), 0x8U, mem_rd16(0x9278U, (uint16_t)(0xc4e)), mem_rd16(0x9278U, (uint16_t)(0xc50)));
    acc = param_channel_cfg_get(mem_rd16(0x1EECU, 0x0000U), 0x1U, mem_rd16(0x9278U, (uint16_t)(0xc52)), mem_rd16(0x9278U, (uint16_t)(0xc54)));
    acc = param_trace_desc_get(mem_rd16(0x1EECU, 0x0000U), 0x20U, mem_rd16(0x9278U, (uint16_t)(0xc56)), mem_rd16(0x9278U, (uint16_t)(0xc58)));
    dst_reg = (uint16_t)(0x000AU);
    data_seg = 0x1EECU;
    fp_acc = mem_fpu_rd64(0x1EECU, 0x000AU);
    acc = rom_fpu_check_exception(2U, 0x18U, 0x19U);
    dst_reg = (uint16_t)(0x0002U);
    data_seg = 0x1EECU;
    fp_acc = mem_fpu_rd64(0x1EECU, 0x0002U);
    acc = rom_fpu_check_exception(0U);
    acc = wfm_stat_fpu_scale(0x13AU, 0x13BU, 0U, 0U, 0U, 0U, 0U);
    acc = wfm_stat_dispatch(0x1U, 0x10U, mem_rd16(0x1EECU, 0x001CU), mem_rd16(0x1EECU, 0x001EU));
    mem_wr16(0x1EECU, 0x0020U, (uint16_t)(acc));
    acc = param_inst_master_get(0U, 0x2CU, frame_bp - 0x18, 0x1130U);
    if ((tmp_val) != (0x0U)) { goto L_0aef; }
    acc = wfm_stat_dispatch_2(0x1U, 0x138U, 0x139U, mem_rd16(0x9278U, (uint16_t)(0xc4a)), mem_rd16(0x9278U, (uint16_t)(0xc4c)), mem_rd16(0x9278U, (uint16_t)(0xc4e)), mem_rd16(0x9278U, (uint16_t)(0xc50)));
    goto L_0afb;
L_0aef:;
    acc = wfm_smooth_dispatch(0x1U);
L_0afb:;
    acc = wfm_stat_fpu_scale_2(0x1U, 0x138U, 0x139U, 0x13CU, 0x134U, mem_rd16(0x9278U, (uint16_t)(0xc4e)), mem_rd16(0x9278U, (uint16_t)(0xc50)));
    acc = wfm_stat_process_4(0x14CU);
    acc = param_meas_val_get(0x13CU, 0x5U, frame_bp - 0xc, 0x1130U);
    acc = meas_aux2_eval(0U, frame_bp - 0x24, 0x1130U);
    acc = param_meas_desc_get(mem_rd16(0x1EE5U, 0x0018U), 0x1AU, frame_bp - 2, 0x1130U);
    acc = param_meas_desc_get(mem_rd16(0x1EE5U, 0x0018U), 0x1BU, frame_bp - 4, 0x1130U);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(3U, frame_bp - 0x20, 0x1130U, mem_rd16(0x1EECU, 0x0000U));
    acc = wfm_stat_fpu_scale_3(frame_bp - 2, 0x1130U, frame_bp - 4, 0x1130U, 0U);
    if ((acc) == (0x2U)) { goto L_0be4; }
    src_reg = (uint16_t)(0x000AU);
    ext_seg = 0x1EECU;
    fp_acc = fp_offset;
    fp_acc = (fp_offset + mem_fpu_rd64(0x1EECU, 0x000AU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x24)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x24) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x6a), (fp_acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x72), (uint16_t)(0x0U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x4c))) != (0x0U)) { goto L_0bec; }
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x24)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x24) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x6a)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x6a))) - mem_fpu_rd64_bits(mem_rd64(ext_seg, (uint16_t)(src_reg + 0x32))));
    fp_scale = (fp_acc);
    cur_val = (uint16_t)(0x0U);
    goto L_0bec;
L_0be4:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x24)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x24) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x72), (uint16_t)(0x1U));
L_0bec:;
    acc = param_meas_val_set(0x14CU, 0x2U, frame_bp - 0x16, 0x1130U);
    acc = param_meas_val_set(0x14CU, 0x5U, frame_bp - 0x14, 0x1130U);
    return acc;
}

/* ============================================================================
 * 933E:0000 (phys 0x933E0..0x934F8, size=281B)
 * Waveform pulse & timing measurement: coord
 * ============================================================================ */
uint16_t wfm_pulse_coord(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x933EU, ext_seg = 0x933EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    status = (uint16_t)(0x0U);
    if ((buf_seg) != (0x1U)) { goto L_004e; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = param_meas_desc_get(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), 0x14U, frame_bp - 6, 0x1130U);
    if ((cur_val) == (0xFFFFU)) { goto L_004e; }
    acc = meas_core_get_state(cur_val);
    slot_idx = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) != (slot_idx)) { goto L_004e; }
    status = (uint16_t)(0x1U);
L_004e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    if ((int16_t)(acc) <= (int16_t)(0xFFFFU)) { goto L_0061; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((int16_t)(acc) > (int16_t)(0xFFFFU)) { goto L_0072; }
L_0061:;
    acc = wfm_pulse_fpu_calc_2(wfm_id, buf_off);
L_006c:;
    goto L_0110;
L_0072:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    base_reg = (uint16_t)(0x8CU);
    cnt_reg = (uint16_t)(0x6U);
L_007e:;
    base_reg = (uint16_t)((base_reg) + 1U);
    base_reg = (uint16_t)((base_reg) + 1U);
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(0x933EU, (uint16_t)(base_reg)));
    if (--cnt_reg != 0U) { goto L_007e; }
    if ((cmp_lhs) == (cmp_rhs)) { goto L_008a; }
    goto L_010b;
L_008a:;
    mem_wr16(data_seg, (uint16_t)(base_reg + src_reg), (uint16_t)((mem_rd16(data_seg, (uint16_t)(base_reg + src_reg))) + (acc)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) + (mem_rd8(data_seg, (uint16_t)(base_reg + src_reg)))) & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) + (0x0U)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) | ((uint8_t)(acc & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) + ((uint8_t)(acc & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) & ((uint8_t)(acc & 0xFFU))));
    mem_block_op(ext_seg, dst_reg, data_seg, src_reg, cnt_reg); /* cmpsb */
    mem_wr8(0x1130U, (uint16_t)(frame_bp + dst_reg - 0x4000), (uint8_t)((mem_rd8(0x1130U, (uint16_t)(frame_bp + dst_reg - 0x4000))) + ((uint8_t)((data_reg >> 8) & 0xFFU))));
    cnt_reg = (uint16_t)((cnt_reg & 0x00FFU) | (((uint16_t)(((uint8_t)((cnt_reg >> 8) & 0xFFU)) + ((uint8_t)(cnt_reg & 0xFFU))) & 0xFFU) << 8));
    cnt_reg = (uint16_t)((cnt_reg & 0x00FFU) | (((uint16_t)(((uint8_t)((cnt_reg >> 8) & 0xFFU)) + ((uint8_t)((base_reg >> 8) & 0xFFU))) & 0xFFU) << 8));
    base_reg = (uint16_t)((base_reg & 0x00FFU) | (((uint16_t)(((uint8_t)((base_reg >> 8) & 0xFFU)) + ((uint8_t)((cnt_reg >> 8) & 0xFFU))) & 0xFFU) << 8));
    base_reg = (uint16_t)((base_reg & 0x00FFU) | (((uint16_t)(((uint8_t)((base_reg >> 8) & 0xFFU)) + ((uint8_t)((base_reg >> 8) & 0xFFU))) & 0xFFU) << 8));
    acc = wfm_pulse_fpu_scale(wfm_id, 0U);
    goto L_006c;
    acc = wfm_pulse_fpu_scale_2(wfm_id, buf_off);
    goto L_006c;
    acc = wfm_pulse_fpu_scale_3(wfm_id, buf_off);
    goto L_006c;
    acc = wfm_pulse_fpu_scale_4(wfm_id, buf_off);
    if ((buf_seg) != (0x1U)) { goto L_0110; }
    if ((cur_val) != (0x13EU)) { goto L_0110; }
    status = (uint16_t)(0x1U);
    goto L_0110;
    acc = wfm_pulse_fpu_calc(wfm_id, buf_off);
    goto L_006c;
    acc = wfm_pulse_fpu_scale_5(wfm_id, buf_off);
    goto L_006c;
L_010b:;
    acc = rom_fatal_trap(0U);
L_0110:;
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * 933E:0119 (phys 0x934F9..0x935C9, size=209B)
 * Waveform pulse & timing measurement: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_pulse_fpu_scale(uint16_t wfm_id, uint16_t buf_off)
{
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x933EU, ext_seg = 0x933EU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)fp_offset; (void)fp_scale; (void)fp_val; (void)slot_idx; (void)status; (void)fp_tmp;
    src_reg = (uint16_t)(0x0000U);
    ext_seg = 0x1EE5U;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6))) * mem_fpu_rd64(0x1EE5U, 0x0000U));
    fp_val = (fp_acc);
    acc = param_meas_aux2_set(0U, 0x2U, frame_bp - 8, 0x1130U);
    src_reg = (uint16_t)(0x0000U);
    ext_seg = 0x1EE5U;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) * mem_fpu_rd64(0x1EE5U, 0x0000U));
    fp_scale = (fp_acc);
    acc = param_meas_aux2_set(0U, 0x3U, frame_bp - 0x10, 0x1130U);
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EE5U;
    fp_acc = mem_fpu_rd64(0x1EE5U, 0x0000U);
    fp_min = (mem_fpu_rd64(0x1EE5U, 0x0000U));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    acc = (uint16_t)((acc) - (mem_rd16(ext_seg, (uint16_t)(src_reg + 6))));
    acc = rom_fpu_load_i16(1U, acc);
    fp_acc = (fp_acc * fp_min);
    fp_offset = (fp_acc);
    status = (uint16_t)(0x1U);
    slot_idx = (uint16_t)(0x0U);
    acc = param_meas_val_set(0x145U, 0x5U, frame_bp - 0x18, 0x1130U);
    acc = param_meas_val_set(0x145U, 0x3U, frame_bp - 0x1a, 0x1130U);
    acc = param_meas_val_set(0x145U, 0x2U, frame_bp - 0x1c, 0x1130U);
    return acc;
}

/* ============================================================================
 * 933E:01EA (phys 0x935CA..0x9369A, size=209B)
 * Waveform pulse & timing measurement: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_pulse_fpu_scale_2(uint16_t wfm_id, uint16_t buf_off)
{
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x933EU, ext_seg = 0x933EU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)fp_offset; (void)fp_scale; (void)fp_val; (void)slot_idx; (void)status; (void)fp_tmp;
    src_reg = (uint16_t)(0x0000U);
    ext_seg = 0x1EE5U;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6))) * mem_fpu_rd64(0x1EE5U, 0x0000U));
    fp_scale = (fp_acc);
    acc = param_meas_aux2_set(0U, 0x6U, frame_bp - 0x10, 0x1130U);
    src_reg = (uint16_t)(0x0000U);
    ext_seg = 0x1EE5U;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) * mem_fpu_rd64(0x1EE5U, 0x0000U));
    fp_val = (fp_acc);
    acc = param_meas_aux2_set(0U, 0x5U, frame_bp - 8, 0x1130U);
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EE5U;
    fp_acc = mem_fpu_rd64(0x1EE5U, 0x0000U);
    fp_min = (mem_fpu_rd64(0x1EE5U, 0x0000U));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    acc = (uint16_t)((acc) - (mem_rd16(ext_seg, (uint16_t)(src_reg + 6))));
    acc = rom_fpu_load_i16(1U, acc);
    fp_acc = (fp_acc * fp_min);
    fp_offset = (fp_acc);
    status = (uint16_t)(0x1U);
    slot_idx = (uint16_t)(0x0U);
    acc = param_meas_val_set(0x146U, 0x5U, frame_bp - 0x18, 0x1130U);
    acc = param_meas_val_set(0x146U, 0x3U, frame_bp - 0x1a, 0x1130U);
    acc = param_meas_val_set(0x146U, 0x2U, frame_bp - 0x1c, 0x1130U);
    return acc;
}

/* ============================================================================
 * 933E:02BB (phys 0x9369B..0x9376B, size=209B)
 * Waveform pulse & timing measurement: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_pulse_fpu_scale_3(uint16_t wfm_id, uint16_t buf_off)
{
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x933EU, ext_seg = 0x933EU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)fp_offset; (void)fp_scale; (void)fp_val; (void)slot_idx; (void)status; (void)fp_tmp;
    src_reg = (uint16_t)(0x0000U);
    ext_seg = 0x1EE5U;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6))) * mem_fpu_rd64(0x1EE5U, 0x0000U));
    fp_val = (fp_acc);
    acc = param_meas_aux2_set(0U, 0x9U, frame_bp - 8, 0x1130U);
    src_reg = (uint16_t)(0x0000U);
    ext_seg = 0x1EE5U;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) * mem_fpu_rd64(0x1EE5U, 0x0000U));
    fp_scale = (fp_acc);
    acc = param_meas_aux2_set(0U, 0xCU, frame_bp - 0x10, 0x1130U);
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EE5U;
    fp_acc = mem_fpu_rd64(0x1EE5U, 0x0000U);
    fp_min = (mem_fpu_rd64(0x1EE5U, 0x0000U));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    acc = (uint16_t)((acc) - (mem_rd16(ext_seg, (uint16_t)(src_reg + 6))));
    acc = rom_fpu_load_i16(1U, acc);
    fp_acc = (fp_acc * fp_min);
    fp_offset = (fp_acc);
    status = (uint16_t)(0x1U);
    slot_idx = (uint16_t)(0x0U);
    acc = param_meas_val_set(0x147U, 0x5U, frame_bp - 0x18, 0x1130U);
    acc = param_meas_val_set(0x147U, 0x3U, frame_bp - 0x1a, 0x1130U);
    acc = param_meas_val_set(0x147U, 0x2U, frame_bp - 0x1c, 0x1130U);
    return acc;
}

/* ============================================================================
 * 933E:038C (phys 0x9376C..0x938AC, size=321B)
 * Waveform pulse & timing measurement: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_pulse_fpu_scale_4(uint16_t wfm_id, uint16_t buf_off)
{
    double fp_max = 0.0;
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x933EU, ext_seg = 0x933EU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)fp_min; (void)fp_scale; (void)fp_val; (void)slot_idx; (void)status; (void)fp_tmp;
    src_reg = (uint16_t)(0x0000U);
    ext_seg = 0x1EE5U;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6))) * mem_fpu_rd64(0x1EE5U, 0x0000U));
    fp_val = (fp_acc);
    acc = param_meas_aux2_set(0U, 0x9U, frame_bp - 8, 0x1130U);
    src_reg = (uint16_t)(0x0000U);
    ext_seg = 0x1EE5U;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) * mem_fpu_rd64(0x1EE5U, 0x0000U));
    fp_scale = (fp_acc);
    acc = param_meas_aux2_set(0U, 0xFU, frame_bp - 0x10, 0x1130U);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    if ((acc) != (mem_rd16(ext_seg, (uint16_t)(src_reg + 8)))) { goto L_040a; }
    fp_acc = 0.0;
    fp_min = (0.0);
    fp_offset = (0.0);
    status = (uint16_t)(0x14U);
    slot_idx = (uint16_t)(0x1U);
    goto L_0449;
L_040a:;
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EE5U;
    fp_acc = mem_fpu_rd64(0x1EE5U, 0x0000U);
    fp_max = (mem_fpu_rd64(0x1EE5U, 0x0000U));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    acc = (uint16_t)((acc) - (mem_rd16(ext_seg, (uint16_t)(src_reg + 6))));
    acc = rom_fpu_load_i16(1U, acc);
    fp_acc = (fp_acc * fp_max);
    fp_offset = (fp_acc);
    fp_acc = 1.0;
    fp_acc = (1.0 / fp_offset);
    fp_min = (fp_acc);
    status = (uint16_t)(0x1U);
    slot_idx = (uint16_t)(0x0U);
L_0449:;
    acc = param_meas_val_set(0x13DU, 0x5U, frame_bp - 0x18, 0x1130U);
    acc = param_meas_val_set(0x13DU, 0x3U, frame_bp - 0x22, 0x1130U);
    acc = param_meas_val_set(0x13DU, 0x2U, frame_bp - 0x24, 0x1130U);
    acc = param_meas_val_set(0x13EU, 0x5U, frame_bp - 0x20, 0x1130U);
    acc = param_meas_val_set(0x13EU, 0x3U, frame_bp - 0x22, 0x1130U);
    acc = param_meas_val_set(0x13EU, 0x2U, frame_bp - 0x24, 0x1130U);
    return acc;
}

/* ============================================================================
 * 933E:04CD (phys 0x938AD..0x9399B, size=239B)
 * Waveform pulse & timing measurement: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t wfm_pulse_fpu_calc(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t cur_val = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x933EU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)fp_val; (void)slot_idx; (void)status; (void)fp_tmp;
    acc = param_probe_cfg_get(0U, 0x4U, mem_rd16(0x933EU, (uint16_t)(0xeb4)), mem_rd16(0x933EU, (uint16_t)(0xeb6)));
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EEFU;
    fp_acc = mem_fpu_rd64(0x1EEFU, 0x0000U);
    acc = rom_fpu_check_exception(0U);
    acc = trig_lvl_dispatch_2(0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EEFU;
    mem_fpu_wr64(0x1EEFU, 0x0000U, (mem_fpu_rd64(0x1EEFU, 0x0000U)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = param_trace_state_get(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), 0x3U, frame_bp - 0xe, 0x1130U);
    if ((cur_val) != (0x1U)) { goto L_0542; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = param_scale_engine_get(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), 0x2U, frame_bp - 0x10, 0x1130U);
L_0542:;
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EEFU;
    fp_acc = mem_fpu_rd64(0x1EEFU, 0x0000U);
    fp_scale = (mem_fpu_rd64(0x1EEFU, 0x0000U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = wfm_pulse_fpu_scale_6(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)), cur_val, tmp_val);
    fp_acc = (fp_acc + fp_scale);
    fp_val = (fp_acc);
    status = (uint16_t)(0x1U);
    slot_idx = (uint16_t)(0x0U);
    acc = param_meas_val_set(0x148U, 0x5U, frame_bp - 8, 0x1130U);
    acc = param_meas_val_set(0x148U, 0x3U, frame_bp - 0xa, 0x1130U);
    acc = param_meas_val_set(0x148U, 0x2U, frame_bp - 0xc, 0x1130U);
    return acc;
}

/* ============================================================================
 * 933E:05BC (phys 0x9399C..0x93CF8, size=861B)
 * Waveform pulse & timing measurement: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_pulse_fpu_scale_5(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    double fp_delta = 0.0;
    double fp_max = 0.0;
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_sum = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x933EU, ext_seg = 0x933EU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)fp_offset; (void)status; (void)fp_tmp; (void)data_reg;
    status = (uint16_t)(0x1U);
    attr_val = (uint16_t)(0x0U);
    acc = param_probe_cfg_get(0U, 0x4U, mem_rd16(0x933EU, (uint16_t)(0xeb4)), mem_rd16(0x933EU, (uint16_t)(0xeb6)));
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EEFU;
    fp_acc = mem_fpu_rd64(0x1EEFU, 0x0000U);
    acc = rom_fpu_check_exception(0U);
    acc = trig_lvl_dispatch_2(0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EEFU;
    mem_fpu_wr64(0x1EEFU, 0x0000U, (mem_fpu_rd64(0x1EEFU, 0x0000U)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = param_trace_state_get(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), 0x3U, frame_bp - 0x34, 0x1130U);
    if ((slot_idx) != (0x1U)) { goto L_063b; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = param_scale_engine_get(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), 0x2U, frame_bp - 0x38, 0x1130U);
L_063b:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = wfm_pulse_fpu_scale_6(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)), slot_idx, tmp_val);
    fp_val = (fp_acc);
    dst_reg = (uint16_t)(0x0008U);
    data_seg = 0x1EE5U;
    fp_acc = mem_fpu_rd64(0x1EE5U, 0x0008U);
    fp_min = (mem_fpu_rd64(0x1EE5U, 0x0008U));
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EE5U;
    fp_acc = mem_fpu_rd64(0x1EE5U, 0x0000U);
    fp_max = (mem_fpu_rd64(0x1EE5U, 0x0000U));
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EEFU;
    fp_acc = mem_fpu_rd64(0x1EEFU, 0x0000U);
    fp_delta = (mem_fpu_rd64(0x1EEFU, 0x0000U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = param_meas_desc_get(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), 0x16U, mem_rd16(0x933EU, (uint16_t)(0xebc)), mem_rd16(0x933EU, (uint16_t)(0xebe)));
    acc = param_trace_state_get(mem_rd16(0x1EECU, 0x0000U), 0x3U, frame_bp - 0x36, 0x1130U);
    if ((cur_val) != (0x1U)) { goto L_06cc; }
    acc = param_scale_engine_get(mem_rd16(0x1EECU, 0x0000U), 0x2U, frame_bp - 0x3a, 0x1130U);
L_06cc:;
    acc = (uint16_t)(mem_rd16(0x1EECU, 0x0000U));
    if ((int16_t)(acc) >= (int16_t)(0x8U)) { goto L_0719; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x933EU, (uint16_t)(0xec4))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x933EU, (uint16_t)(0xec0))));
    data_seg = (uint16_t)(mem_rd16(0x933EU, (uint16_t)(0xec2)));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x42)));
    dst_reg = (uint16_t)(0x0008U);
    data_seg = 0x1EE5U;
    mem_fpu_wr64(0x1EE5U, 0x0008U, (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x42)))));
    acc = (uint16_t)(mem_rd16(0x1EECU, 0x0000U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x933EU, (uint16_t)(0xec4))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x933EU, (uint16_t)(0xec0))));
    data_seg = (uint16_t)(mem_rd16(0x933EU, (uint16_t)(0xec2)));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x3a)));
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EE5U;
    goto L_079e;
L_0719:;
    if ((cur_val) != (0x0U)) { goto L_074a; }
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EEFU;
    fp_acc = mem_fpu_rd64(0x1EEFU, 0x0000U);
    dst_reg = (uint16_t)(0x0008U);
    data_seg = 0x1EE5U;
    mem_fpu_wr64(0x1EE5U, 0x0008U, (mem_fpu_rd64(0x1EEFU, 0x0000U)));
    acc = param_probe_cfg_get(0U, 0x3U, mem_rd16(0x933EU, (uint16_t)(0xeb0)), mem_rd16(0x933EU, (uint16_t)(0xeb2)));
    goto L_07a1;
L_074a:;
    acc = param_probe_cfg_get(0x1U, 0x3U, mem_rd16(0x933EU, (uint16_t)(0xeb0)), mem_rd16(0x933EU, (uint16_t)(0xeb2)));
    acc = param_scale_engine_get(mem_rd16(0x1EECU, 0x0000U), 0U, mem_rd16(0x933EU, (uint16_t)(0xeb8)), mem_rd16(0x933EU, (uint16_t)(0xeba)));
    dst_reg = (uint16_t)(0x0008U);
    data_seg = 0x1EE5U;
    fp_acc = mem_fpu_rd64(0x1EE5U, 0x0008U);
    acc = rom_fpu_check_exception(0U);
    acc = trig_lvl_dispatch_2(0x1U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(0x0008U);
    data_seg = 0x1EE5U;
L_079e:;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (fp_acc));
L_07a1:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = wfm_pulse_fpu_scale_6(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)), cur_val, limit_val);
    fp_scale = (fp_acc);
    dst_reg = (uint16_t)(0x0008U);
    data_seg = 0x1EE5U;
    fp_acc = mem_fpu_rd64(0x1EE5U, 0x0008U);
    dst_reg = (uint16_t)(0x000AU);
    data_seg = 0x1EECU;
    mem_fpu_wr64(0x1EECU, 0x000AU, (mem_fpu_rd64(0x1EE5U, 0x0008U)));
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EE5U;
    fp_acc = mem_fpu_rd64(0x1EE5U, 0x0000U);
    dst_reg = (uint16_t)(0x0002U);
    data_seg = 0x1EECU;
    mem_fpu_wr64(0x1EECU, 0x0002U, (mem_fpu_rd64(0x1EE5U, 0x0000U)));
    fp_acc = fp_min;
    dst_reg = (uint16_t)(0x0008U);
    data_seg = 0x1EE5U;
    mem_fpu_wr64(0x1EE5U, 0x0008U, (fp_min));
    fp_acc = fp_max;
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EE5U;
    mem_fpu_wr64(0x1EE5U, 0x0000U, (fp_max));
    fp_acc = fp_delta;
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EEFU;
    mem_fpu_wr64(0x1EEFU, 0x0000U, (fp_delta));
    acc = param_trace_desc_get(mem_rd16(0x1EECU, 0x0000U), 0x6U, mem_rd16(0x933EU, (uint16_t)(0xece)), mem_rd16(0x933EU, (uint16_t)(0xed0)));
    acc = param_trace_desc_get(mem_rd16(0x1EECU, 0x0000U), 0x8U, mem_rd16(0x933EU, (uint16_t)(0xed2)), mem_rd16(0x933EU, (uint16_t)(0xed4)));
    src_reg = (uint16_t)(0x0000U);
    ext_seg = 0x1EECU;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((acc) == (mem_rd16(0x1EECU, 0x0000U))) { goto L_0856; }
    if ((slot_idx) != (0x0U)) { goto L_087e; }
    if ((cur_val) != (0x0U)) { goto L_087e; }
L_0856:;
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EE5U;
    fp_acc = mem_fpu_rd64(0x1EE5U, 0x0000U);
    fp_sum = (mem_fpu_rd64(0x1EE5U, 0x0000U));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    acc = (uint16_t)((acc) - (mem_rd16(ext_seg, (uint16_t)(src_reg + 6))));
    acc = rom_fpu_load_i16(1U, acc);
    fp_acc = (fp_acc * fp_sum);
    goto L_0886;
L_087e:;
    fp_acc = fp_scale;
    fp_acc = (fp_scale - fp_val);
L_0886:;
    fp_offset = (fp_acc);
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EEFU;
    fp_acc = mem_fpu_rd64(0x1EEFU, 0x0000U);
    fp_acc = (mem_fpu_rd64(0x1EEFU, 0x0000U) + fp_val);
    fp_val = (fp_acc);
    fp_acc = mem_fpu_rd64(0x1EEFU, 0x0000U);
    fp_acc = (mem_fpu_rd64(0x1EEFU, 0x0000U) + fp_scale);
    fp_scale = (fp_acc);
    acc = meas_aux2_eval(0U, frame_bp - 0x3e, 0x1130U);
    fp_acc = fp_val;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x3e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x3e) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x32), (fp_val));
    fp_acc = fp_scale;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x6a), (fp_scale));
    acc = (uint16_t)(attr_val);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x4c), (uint16_t)(acc));
    acc = (uint16_t)(attr_val);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x72), (uint16_t)(acc));
    acc = param_meas_val_set(0x14CU, 0x5U, frame_bp - 0x18, 0x1130U);
    acc = param_meas_val_set(0x14CU, 0x3U, frame_bp - 0x32, 0x1130U);
    acc = param_meas_val_set(0x14CU, 0x2U, frame_bp - 0x40, 0x1130U);
    return acc;
}

/* ============================================================================
 * 933E:0919 (phys 0x93CF9..0x93D68, size=112B)
 * Waveform pulse & timing measurement: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_pulse_fpu_scale_6(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x933EU, ext_seg = 0x933EU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp; (void)src_reg; (void)dst_reg; (void)data_seg; (void)ext_seg;
    if ((buf_seg) != (0x0U)) { goto L_092c; }
    fp_acc = 0.0;
    goto L_0967;
L_092c:;
    if ((sample_cnt) == (0x1U)) { goto L_0938; }
    if ((buf_off) != (0xFFFFU)) { goto L_094b; }
L_0938:;
    src_reg = (uint16_t)(0x0000U);
    ext_seg = 0x1EEFU;
    dst_reg = (uint16_t)(0x0008U);
    data_seg = 0x1EE5U;
    fp_acc = mem_fpu_rd64(0x1EE5U, 0x0008U);
    fp_acc = (mem_fpu_rd64(0x1EE5U, 0x0008U) - mem_fpu_rd64(0x1EEFU, 0x0000U));
    goto L_0967;
L_094b:;
    acc = param_probe_cfg_get(0U, 0x3U, frame_bp - 0x18, 0x1130U);
    fp_acc = (double)(int16_t)(buf_off);
    fp_acc = ((double)(int16_t)(buf_off) * fp_offset);
L_0967:;
    fp_scale = (fp_acc);
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EE5U;
    fp_acc = (double)(int16_t)(wfm_id);
    fp_acc = ((double)(int16_t)(wfm_id) * mem_fpu_rd64(0x1EE5U, 0x0000U));
    fp_acc = (fp_acc + fp_scale);
    fp_val = (fp_acc);
    fp_acc = fp_val;
    return acc;
}

/* ============================================================================
 * 933E:0989 (phys 0x93D69..0x93EBE, size=342B)
 * Waveform pulse & timing measurement: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t wfm_pulse_fpu_calc_2(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x933EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)fp_val; (void)status; (void)tmp_val; (void)fp_acc; (void)fp_tmp;
    tmp_val = (uint16_t)(0x1U);
    fp_acc = 0.0;
    fp_val = (0.0);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    if ((acc) == (0xFFFFU)) { goto L_09c4; }
    if ((acc) != (0xFFFEU)) { goto L_09b4; }
L_09ad:;
    status = (uint16_t)(0x15U);
    goto L_09c9;
L_09b4:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((acc) == (0xFFFFU)) { goto L_09c4; }
    if ((acc) == (0xFFFEU)) { goto L_09ad; }
L_09c4:;
    status = (uint16_t)(0x14U);
L_09c9:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    base_reg = (uint16_t)(0x9E3U);
    cnt_reg = (uint16_t)(0x6U);
L_09d5:;
    base_reg = (uint16_t)((base_reg) + 1U);
    base_reg = (uint16_t)((base_reg) + 1U);
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(0x933EU, (uint16_t)(base_reg)));
    if (--cnt_reg != 0U) { goto L_09d5; }
    if ((cmp_lhs) == (cmp_rhs)) { goto L_09e1; }
    goto L_0a9d;
L_09e1:;
    mem_wr16(data_seg, (uint16_t)(base_reg + src_reg), (uint16_t)((mem_rd16(data_seg, (uint16_t)(base_reg + src_reg))) + (acc)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) + (mem_rd8(data_seg, (uint16_t)(base_reg + src_reg)))) & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) + (0x0U)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) | ((uint8_t)(acc & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) + ((uint8_t)(acc & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) & ((uint8_t)(acc & 0xFFU))));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg))) | (acc)));
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(((uint8_t)(cnt_reg & 0xFFU)) | (mem_rd8(data_seg, (uint16_t)(dst_reg)))) & 0xFFU));
    data_reg = (uint16_t)((data_reg & 0xFF00U) | ((uint16_t)(((uint8_t)(data_reg & 0xFFU)) | (mem_rd8(data_seg, (uint16_t)(dst_reg)))) & 0xFFU));
    acc = (uint16_t)((acc & 0x00FFU) | (((uint16_t)(((uint8_t)((acc >> 8) & 0xFFU)) | (mem_rd8(0x1130U, (uint16_t)(frame_bp + src_reg + 0xa)))) & 0xFFU) << 8));
    base_reg = (uint16_t)(0U);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) | ((uint8_t)((base_reg >> 8) & 0xFFU))) & 0xFFU));
    src_reg = (uint16_t)((src_reg) + 1U);
    frame_bp = (uint16_t)((frame_bp) + 1U);
    cnt_reg = (uint16_t)((cnt_reg) + (frame_bp));
    base_reg = (uint16_t)((base_reg & 0x00FFU) | (((uint16_t)(((uint8_t)((base_reg >> 8) & 0xFFU)) + ((uint8_t)(acc & 0xFFU))) & 0xFFU) << 8));
    src_reg = (uint16_t)((src_reg) + 1U);
    src_reg = (uint16_t)((src_reg) + 1U);
    cnt_reg = (uint16_t)((cnt_reg) + (frame_bp));
    base_reg = (uint16_t)((base_reg & 0x00FFU) | (((uint16_t)(((uint8_t)((base_reg >> 8) & 0xFFU)) + ((uint8_t)(acc & 0xFFU))) & 0xFFU) << 8));
    src_reg = (uint16_t)((src_reg) + 1U);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    cnt_reg = (uint16_t)((cnt_reg) + (frame_bp));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
    cur_val = (uint16_t)(0x13DU);
    acc = param_meas_val_set(0x13EU, 0x5U, frame_bp - 0x12, 0x1130U);
    acc = param_meas_val_set(0x13EU, 0x3U, frame_bp - 2, 0x1130U);
    acc = param_meas_val_set(0x13EU, 0x2U, frame_bp - 0xa, 0x1130U);
    goto L_0a9d;
    cur_val = (uint16_t)(0x148U);
    goto L_0a9d;
    cur_val = (uint16_t)(0x14CU);
    acc = meas_aux2_eval(0U, frame_bp - 6, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    if ((acc) != (0xFFFFU)) { goto L_0a8a; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x4c), (uint16_t)(0x1U));
L_0a8a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((acc) != (0xFFFFU)) { goto L_0a9d; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x72), (uint16_t)(0x1U));
L_0a9d:;
    acc = param_meas_val_set(cur_val, 0x5U, frame_bp - 0x12, 0x1130U);
    acc = param_meas_val_set(cur_val, 0x3U, frame_bp - 2, 0x1130U);
    acc = param_meas_val_set(cur_val, 0x2U, frame_bp - 0xa, 0x1130U);
    return acc;
}

/* ============================================================================
 * 933E:0ADF (phys 0x93EBF..0x93F3C, size=126B)
 * Waveform pulse & timing measurement: process
 * ============================================================================ */
uint16_t wfm_pulse_process(uint16_t wfm_id)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)cur_val; (void)slot_idx; (void)status;
    acc = rom_ipc_recv(5U, mem_rd16(0x1EE2U, 0x000EU), frame_bp - 0x14, 0x1130U, acc, 0U);
    acc = param_meas_desc_get(wfm_id, 0x22U, frame_bp - 0x16, 0x1130U);
    cur_val = (uint16_t)(0x5FU);
    acc = (uint16_t)(mem_rd16(0x1EE2U, 0x000EU));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(limit_val);
    status = (uint16_t)(acc);
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x2822U, 0x0000U), 0x1U);
    acc = call_bank1_api(0xAC25U, 0x0870U, frame_bp - 6, 0x1130U, 0U, 0U); /* meas_ipc_notify */
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x2822U, 0x0000U));
    return acc;
}

/* ============================================================================
 * 933E:0B5D (phys 0x93F3D..0x941F4, size=696B)
 * Waveform pulse & timing measurement: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_pulse_fpu_scale_7(uint16_t wfm_id)
{
    uint16_t cur_val = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x933EU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_min; (void)fp_offset; (void)fp_scale; (void)fp_val; (void)mode_val; (void)range_lo; (void)rec_off; (void)fp_tmp;
    rec_off = (uint16_t)(0x1U);
    acc = param_meas_val_get(0x14CU, 0x1U, frame_bp - 0x34, 0x1130U);
    if ((int16_t)(flags) <= (int16_t)(0x0U)) { goto L_0b8b; }
    rec_seg = (uint16_t)(0x1U);
L_0b8b:;
    acc = meas_desc_get_record(wfm_id, frame_bp - 0x9e, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x9e);
    data_reg = (uint16_t)(0x1130U);
    range_lo = (uint16_t)(acc);
    mode_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa2)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa2) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x40))) == (0x0U)) { goto L_0bb7; }
    goto L_0dc8;
L_0bb7:;
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a))) == (0x0U)) { goto L_0bc0; }
    goto L_0cf1;
L_0bc0:;
    acc = rom_ipc_recv(5U, mem_rd16(0x1EE2U, 0x000EU), frame_bp - 0xe, 0x1130U, 0xEU, 0x1U);
    if ((limit_val) == (0x1U)) { goto L_0bf8; }
    fp_acc = 0.0;
    fp_min = (0.0);
    fp_offset = (0.0);
    fp_scale = (0.0);
    fp_val = (0.0);
    goto L_0c99;
L_0bf8:;
    acc = vertical_cfg_fpu_calc(wfm_id, frame_bp - 0xa6, 0x1130U, frame_bp - 0xaa, 0x1130U);
    rec_off = (uint16_t)(0x0U);
    acc = fpu_fetch_scaled_sample_impl(cur_val);
    fp_acc = (fp_acc * (double)(int16_t)(range_hi));
    fp_acc = (fp_acc + (double)(int16_t)(err_code));
    fp_val = (fp_acc);
    acc = fpu_fetch_scaled_sample_impl(tmp_val);
    fp_acc = (fp_acc * (double)(int16_t)(range_hi));
    fp_acc = (fp_acc + (double)(int16_t)(err_code));
    fp_scale = (fp_acc);
    if ((rec_seg) != (0x1U)) { goto L_0c99; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa2)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa2) + 2U));
    acc = vertical_cfg_fpu_calc(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x42)), frame_bp - 0xa6, 0x1130U, frame_bp - 0xaa, 0x1130U);
    acc = fpu_fetch_scaled_sample_impl(status);
    fp_acc = (fp_acc * (double)(int16_t)(range_hi));
    fp_acc = (fp_acc + (double)(int16_t)(err_code));
    fp_offset = (fp_acc);
    acc = fpu_fetch_scaled_sample_impl(slot_idx);
    fp_acc = (fp_acc * (double)(int16_t)(range_hi));
    fp_acc = (fp_acc + (double)(int16_t)(err_code));
    fp_min = (fp_acc);
L_0c99:;
    acc = param_meas_desc_set(wfm_id, 0x5U, frame_bp - 0x16, 0x1130U);
    acc = param_meas_desc_set(wfm_id, 0x6U, frame_bp - 0x1e, 0x1130U);
    if ((rec_seg) != (0x1U)) { goto L_0d1a; }
    acc = param_meas_desc_set(wfm_id, 0x1CU, frame_bp - 0x26, 0x1130U);
    acc = param_meas_desc_set(wfm_id, 0x1DU, frame_bp - 0x2e, 0x1130U);
    goto L_0d1a;
L_0cf1:;
    rec_off = (uint16_t)(0x0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa2)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa2) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x12)));
    fp_val = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x12))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x16)));
    fp_scale = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x16))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x54)));
    fp_offset = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x54))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x58)));
    fp_min = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x58))));
L_0d1a:;
    acc = param_meas_val_set(0x12FU, 0x5U, frame_bp - 0x16, 0x1130U);
    acc = param_meas_val_set(0x130U, 0x5U, frame_bp - 0x1e, 0x1130U);
    acc = param_meas_val_set(0x12FU, 0x2U, frame_bp - 0x36, 0x1130U);
    acc = param_meas_val_set(0x130U, 0x2U, frame_bp - 0x36, 0x1130U);
    if ((rec_seg) != (0x1U)) { goto L_0dc8; }
    acc = param_meas_val_set(0x138U, 0x5U, frame_bp - 0x26, 0x1130U);
    acc = param_meas_val_set(0x139U, 0x5U, frame_bp - 0x2e, 0x1130U);
    acc = param_meas_val_set(0x138U, 0x2U, frame_bp - 0x36, 0x1130U);
    acc = param_meas_val_set(0x139U, 0x2U, frame_bp - 0x36, 0x1130U);
L_0dc8:;
    acc = wfm_stat_fpu_scale_2(0U, 0x12FU, 0x130U, 0x133U, 0xFFFFU, frame_bp - 0x32, 0x1130U);
    if ((rec_seg) != (0x1U)) { goto L_0e0f; }
    acc = wfm_stat_fpu_scale_2(0x1U, 0x138U, 0x139U, 0x13CU, 0xFFFFU, frame_bp - 0x32, 0x1130U);
L_0e0f:;
    return acc;
}

/* ============================================================================
 * 933E:0E15 (phys 0x941F5..0x941FF, size=11B)
 * Waveform pulse & timing measurement: get_state
 * ============================================================================ */
uint16_t wfm_pulse_get_state(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t acc = 0U;
    (void)wfm_id; (void)buf_off;
    acc = (uint16_t)(0xC8U);
    return acc;
}

/* ============================================================================
 * 9420:0000 (phys 0x94200..0x9428E, size=143B)
 * Waveform measurement fault helper: process
 * ============================================================================ */
uint16_t wfm_fault_a_process(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)cur_val; (void)slot_idx; (void)status; (void)tmp_val;
    acc = rom_sub_F2EB_014F(5U, mem_rd16(0x1F52U, 0x0000U), wfm_id, buf_off, 0xEU, acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0087; }
    mem_wr16(0x1F52U, 0x0002U, (uint16_t)((mem_rd16(0x1F52U, 0x0002U)) + 1U));
    acc = (uint16_t)(mem_rd16(0x1F52U, 0x0002U));
    if ((int16_t)(acc) < (int16_t)(0x12U)) { goto L_0082; }
    tmp_val = (uint16_t)(0x5EU);
    acc = (uint16_t)(mem_rd16(0x1F52U, 0x0000U));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x1F52U, 0x0002U));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(0x1U);
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x1EE5U, 0x0018U), 0x1U);
    acc = call_bank1_api(0xAC25U, 0x0870U, frame_bp - 8, 0x1130U, 0U, 0U); /* meas_ipc_notify */
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1EE5U, 0x0018U));
    mem_wr16(0x1F52U, 0x0002U, (uint16_t)(0x0U));
L_0082:;
    acc = (uint16_t)(0x1U);
    goto L_0089;
L_0087:;
    acc = (uint16_t)((acc) - (acc));
L_0089:;
    return acc;
}

/* ============================================================================
 * 942D:0000 (phys 0x942D0..0x94322, size=83B)
 * Waveform histogram & level analyzer: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t wfm_hist_fpu_calc(void)
{
    uint16_t acc = 0U, dst_reg = 0U, data_seg = 0x942DU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp; (void)dst_reg; (void)data_seg;
    acc = (uint16_t)((acc) - (acc));
    mem_wr16(0x1EF0U, 0x060EU, (uint16_t)(acc));
    mem_wr16(0x1EF0U, 0x060AU, (uint16_t)(acc));
    mem_wr16(0x1EF0U, 0x0608U, (uint16_t)(acc));
    acc = (uint16_t)((acc) - (acc));
    mem_wr16(0x1EF0U, 0x060CU, (uint16_t)(acc));
    acc = rom_fpu_load_i16(1U, acc);
    dst_reg = (uint16_t)(0x0600U);
    data_seg = 0x1EF0U;
    mem_fpu_wr64(0x1EF0U, 0x0600U, (fp_acc));
    acc = (uint16_t)((acc) - (acc));
    mem_wr16(0x1EF0U, 0x0612U, (uint16_t)(acc));
    mem_wr16(0x1EF0U, 0x0610U, (uint16_t)(acc));
    mem_wr16(0x1EF0U, 0x0614U, (uint16_t)(0x0U));
    return acc;
}

/* ============================================================================
 * 942D:0053 (phys 0x94323..0x943EC, size=202B)
 * Waveform histogram & level analyzer: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t wfm_hist_fpu_calc_2(void)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)fp_val; (void)slot_idx; (void)status; (void)fp_acc; (void)fp_tmp;
    acc = wfm_hist_fpu_calc();
    status = (uint16_t)(0x0U);
    fp_acc = 0.0;
    fp_val = (0.0);
    acc = param_meas_val_set(0x150U, 0x5U, frame_bp - 0xa, 0x1130U);
    acc = param_meas_val_set(0x14EU, 0x5U, frame_bp - 0xa, 0x1130U);
    acc = param_meas_val_set(0x14FU, 0x5U, frame_bp - 0xa, 0x1130U);
    slot_idx = (uint16_t)(0x1U);
    acc = param_meas_val_set(0x14EU, 0x2U, frame_bp - 0xc, 0x1130U);
    acc = param_meas_val_set(0x14FU, 0x2U, frame_bp - 0xc, 0x1130U);
    slot_idx = (uint16_t)(0x0U);
    acc = param_meas_val_set(0x150U, 0x2U, frame_bp - 0xc, 0x1130U);
    cur_val = (uint16_t)(0x1U);
    acc = param_meas_val_set(0x150U, 0x3U, frame_bp - 0xe, 0x1130U);
    mem_wr16(0x1EF0U, 0x0614U, (uint16_t)(0x1U));
    return acc;
}

/* ============================================================================
 * 942D:011D (phys 0x943ED..0x944B1, size=197B)
 * Waveform histogram & level analyzer: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t wfm_hist_fpu_calc_3(void)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)fp_val; (void)slot_idx; (void)status; (void)fp_acc; (void)fp_tmp;
    status = (uint16_t)(0x0U);
    fp_acc = 0.0;
    fp_val = (0.0);
    acc = param_meas_val_set(0x150U, 0x5U, frame_bp - 0xa, 0x1130U);
    acc = param_meas_val_set(0x14EU, 0x5U, frame_bp - 0xa, 0x1130U);
    acc = param_meas_val_set(0x14FU, 0x5U, frame_bp - 0xa, 0x1130U);
    slot_idx = (uint16_t)(0x1U);
    acc = param_meas_val_set(0x14EU, 0x2U, frame_bp - 0xc, 0x1130U);
    acc = param_meas_val_set(0x14FU, 0x2U, frame_bp - 0xc, 0x1130U);
    slot_idx = (uint16_t)(0x0U);
    acc = param_meas_val_set(0x150U, 0x2U, frame_bp - 0xc, 0x1130U);
    cur_val = (uint16_t)(0x1U);
    acc = param_meas_val_set(0x150U, 0x3U, frame_bp - 0xe, 0x1130U);
    mem_wr16(0x1EF0U, 0x0614U, (uint16_t)(0x0U));
    return acc;
}

/* ============================================================================
 * 942D:01E2 (phys 0x944B2..0x944E7, size=54B)
 * Waveform histogram & level analyzer: process
 * ============================================================================ */
uint16_t wfm_hist_process(void)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0x942DU, ext_seg = 0x942DU;
    if ((mem_rd16(0x1EF0U, 0x0614U)) == (0x0U)) { goto L_0214; }
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    ext_seg = mem_rd16(data_seg, (uint16_t)((dst_reg) + 2U));
    acc = (uint16_t)(mem_rd16(0x1EF0U, 0x060EU));
    if ((int16_t)(acc) < (int16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 6)))) { goto L_020a; }
    acc = wfm_hist_fpu_scale_2();
L_020a:;
    acc = wfm_hist_fpu_scale();
    acc = wfm_hist_fpu_scale_3();
L_0214:;
    return acc;
}

/* ============================================================================
 * 942D:0218 (phys 0x944E8..0x9452D, size=70B)
 * Waveform histogram & level analyzer: process
 * ============================================================================ */
uint16_t wfm_hist_process_2(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0x942DU, ext_seg = 0x942DU;
    if ((mem_rd16(0x1EF0U, 0x0614U)) == (0x0U)) { goto L_0258; }
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x1EF0U, 0x060EU));
    if ((int16_t)(acc) <= (int16_t)(status)) { goto L_0258; }
L_0242:;
    acc = wfm_hist_fpu_scale_2();
    acc = (uint16_t)(mem_rd16(0x1EF0U, 0x060EU));
    if ((int16_t)(acc) > (int16_t)(status)) { goto L_0242; }
    acc = wfm_hist_fpu_scale_3();
L_0258:;
    return acc;
}

/* ============================================================================
 * 942D:025E (phys 0x9452E..0x94674, size=327B)
 * Waveform histogram & level analyzer: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_hist_fpu_scale(void)
{
    uint16_t cur_val = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x942DU, ext_seg = 0x942DU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_scale; (void)fp_tmp; (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = param_meas_desc_get(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)), 0x14U, frame_bp - 0x16, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x16)));
    if ((acc) != (0x1U)) { goto L_029c; }
    acc = (uint16_t)(0x6U);
    goto L_02a4;
L_029c:;
    acc = (uint16_t)(0x5U);
L_02a4:;
    acc = param_meas_val_get(cur_val, acc, 0U, 0U);
    acc = param_meas_val_get(cur_val, 0x3U, frame_bp - 0x14, 0x1130U);
    acc = param_meas_val_get(cur_val, 0x2U, frame_bp - 0x12, 0x1130U);
    acc = (uint16_t)(mem_rd16(0x1EF0U, 0x0608U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x942DU, (uint16_t)(0x672))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x942DU, (uint16_t)(0x66e))));
    data_seg = (uint16_t)(mem_rd16(0x942DU, (uint16_t)(0x670)));
    fp_acc = fp_val;
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), (fp_val));
    acc = (uint16_t)(mem_rd16(0x1EF0U, 0x0608U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x942DU, (uint16_t)(0x672))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x942DU, (uint16_t)(0x66e))));
    data_seg = (uint16_t)(mem_rd16(0x942DU, (uint16_t)(0x670)));
    acc = (uint16_t)(slot_idx);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x1EF0U, 0x0608U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x942DU, (uint16_t)(0x672))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x942DU, (uint16_t)(0x66e))));
    data_seg = (uint16_t)(mem_rd16(0x942DU, (uint16_t)(0x670)));
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    mem_wr16(0x1EF0U, 0x060EU, (uint16_t)((mem_rd16(0x1EF0U, 0x060EU)) + 1U));
    mem_wr16(0x1EF0U, 0x0608U, (uint16_t)((mem_rd16(0x1EF0U, 0x0608U)) + 1U));
    acc = (uint16_t)(mem_rd16(0x1EF0U, 0x0608U));
    if ((int16_t)(acc) <= (int16_t)(0x7FU)) { goto L_034c; }
    mem_wr16(0x1EF0U, 0x0608U, (uint16_t)(0x0U));
L_034c:;
    if ((status) != (0x0U)) { goto L_0398; }
    if ((int16_t)(mem_rd16(0x1EF0U, 0x060CU)) <= (int16_t)(0x0U)) { goto L_036f; }
    src_reg = (uint16_t)(0x060CU);
    ext_seg = 0x1EF0U;
    dst_reg = (uint16_t)(0x0600U);
    data_seg = 0x1EF0U;
    fp_acc = mem_fpu_rd64(0x1EF0U, 0x0600U);
    fp_acc = (mem_fpu_rd64(0x1EF0U, 0x0600U) / (double)(int16_t)mem_rd16(0x1EF0U, 0x060CU));
    goto L_0372;
L_036f:;
    fp_acc = 0.0;
L_0372:;
    fp_scale = (fp_acc);
    mem_wr16(0x1EF0U, 0x060CU, (uint16_t)((mem_rd16(0x1EF0U, 0x060CU)) + 1U));
    fp_acc = fp_val;
    dst_reg = (uint16_t)(0x0600U);
    data_seg = 0x1EF0U;
    fp_acc = (fp_val + mem_fpu_rd64(0x1EF0U, 0x0600U));
    mem_fpu_wr64(0x1EF0U, 0x0600U, (fp_acc));
    acc = (uint16_t)(slot_idx);
    mem_wr16(0x1EF0U, 0x0610U, (uint16_t)((mem_rd16(0x1EF0U, 0x0610U)) + (acc)));
    goto L_039f;
L_0398:;
    mem_wr16(0x1EF0U, 0x0612U, (uint16_t)((mem_rd16(0x1EF0U, 0x0612U)) + 1U));
L_039f:;
    return acc;
}

/* ============================================================================
 * 942D:03A5 (phys 0x94675..0x9472D, size=185B)
 * Waveform histogram & level analyzer: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_hist_fpu_scale_2(void)
{
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0x942DU, ext_seg = 0x942DU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_scale; (void)fp_tmp; (void)data_reg; (void)src_reg; (void)ext_seg;
    acc = (uint16_t)(mem_rd16(0x1EF0U, 0x060AU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x942DU, (uint16_t)(0x672))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x942DU, (uint16_t)(0x66e))));
    data_seg = (uint16_t)(mem_rd16(0x942DU, (uint16_t)(0x670)));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg))));
    acc = (uint16_t)(mem_rd16(0x1EF0U, 0x060AU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x942DU, (uint16_t)(0x672))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x942DU, (uint16_t)(0x66e))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x1EF0U, 0x060AU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x942DU, (uint16_t)(0x672))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x942DU, (uint16_t)(0x66e))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    slot_idx = (uint16_t)(acc);
    mem_wr16(0x1EF0U, 0x060EU, (uint16_t)((mem_rd16(0x1EF0U, 0x060EU)) - 1U));
    mem_wr16(0x1EF0U, 0x060AU, (uint16_t)((mem_rd16(0x1EF0U, 0x060AU)) + 1U));
    acc = (uint16_t)(mem_rd16(0x1EF0U, 0x060AU));
    if ((int16_t)(acc) <= (int16_t)(0x7FU)) { goto L_0414; }
    mem_wr16(0x1EF0U, 0x060AU, (uint16_t)(0x0U));
L_0414:;
    if ((slot_idx) != (0x0U)) { goto L_0451; }
    src_reg = (uint16_t)(0x060CU);
    ext_seg = 0x1EF0U;
    dst_reg = (uint16_t)(0x0600U);
    data_seg = 0x1EF0U;
    fp_acc = mem_fpu_rd64(0x1EF0U, 0x0600U);
    fp_acc = (mem_fpu_rd64(0x1EF0U, 0x0600U) / (double)(int16_t)mem_rd16(0x1EF0U, 0x060CU));
    fp_scale = (fp_acc);
    mem_wr16(0x1EF0U, 0x060CU, (uint16_t)((mem_rd16(0x1EF0U, 0x060CU)) - 1U));
    fp_acc = fp_val;
    dst_reg = (uint16_t)(0x0600U);
    data_seg = 0x1EF0U;
    fp_acc = (mem_fpu_rd64(0x1EF0U, 0x0600U) - fp_val);
    mem_fpu_wr64(0x1EF0U, 0x0600U, (fp_acc));
    acc = (uint16_t)(status);
    mem_wr16(0x1EF0U, 0x0610U, (uint16_t)((mem_rd16(0x1EF0U, 0x0610U)) - (acc)));
    goto L_0458;
L_0451:;
    mem_wr16(0x1EF0U, 0x0612U, (uint16_t)((mem_rd16(0x1EF0U, 0x0612U)) - 1U));
L_0458:;
    return acc;
}

/* ============================================================================
 * 942D:045E (phys 0x9472E..0x94918, size=491B)
 * Waveform histogram & level analyzer: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_hist_fpu_scale_3(void)
{
    uint16_t cur_val = 0U;
    double fp_min = 0.0;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x942DU, ext_seg = 0x942DU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_offset; (void)slot_idx; (void)status; (void)fp_tmp; (void)data_reg; (void)src_reg; (void)ext_seg;
    dst_reg = (uint16_t)(0x060CU);
    data_seg = 0x1EF0U;
    fp_acc = (double)(int16_t)mem_rd16(0x1EF0U, 0x060CU);
    fp_offset = ((double)(int16_t)mem_rd16(0x1EF0U, 0x060CU));
    acc = param_meas_val_set(0x150U, 0x5U, frame_bp - 0x1e, 0x1130U);
    if ((mem_rd16(0x1EF0U, 0x060CU)) != (0x0U)) { goto L_049f; }
    fp_acc = 0.0;
    fp_val = (0.0);
    slot_idx = (uint16_t)(0x1U);
    goto L_04b9;
L_049f:;
    src_reg = (uint16_t)(0x060CU);
    ext_seg = 0x1EF0U;
    dst_reg = (uint16_t)(0x0600U);
    data_seg = 0x1EF0U;
    fp_acc = mem_fpu_rd64(0x1EF0U, 0x0600U);
    fp_acc = (mem_fpu_rd64(0x1EF0U, 0x0600U) / (double)(int16_t)mem_rd16(0x1EF0U, 0x060CU));
    fp_val = (fp_acc);
    slot_idx = (uint16_t)(0x0U);
L_04b9:;
    acc = param_meas_val_set(0x14EU, 0x5U, frame_bp - 0xe, 0x1130U);
    acc = param_meas_val_set(0x14EU, 0x2U, frame_bp - 4, 0x1130U);
    acc = (uint16_t)(mem_rd16(0x1EF0U, 0x060CU));
    if ((int16_t)(acc) >= (int16_t)(0x2U)) { goto L_04fe; }
    fp_acc = 0.0;
    fp_scale = (0.0);
    slot_idx = (uint16_t)(0x1U);
    goto L_05c8;
L_04fe:;
    fp_acc = 0.0;
    fp_scale = (0.0);
    src_reg = (uint16_t)(0x060CU);
    ext_seg = 0x1EF0U;
    dst_reg = (uint16_t)(0x0600U);
    data_seg = 0x1EF0U;
    fp_acc = mem_fpu_rd64(0x1EF0U, 0x0600U);
    fp_acc = (mem_fpu_rd64(0x1EF0U, 0x0600U) / (double)(int16_t)mem_rd16(0x1EF0U, 0x060CU));
    fp_val = (fp_acc);
    acc = (uint16_t)(mem_rd16(0x1EF0U, 0x060AU));
    cur_val = (uint16_t)(acc);
L_0524:;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x942DU, (uint16_t)(0x672))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x942DU, (uint16_t)(0x66e))));
    data_seg = (uint16_t)(mem_rd16(0x942DU, (uint16_t)(0x670)));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa))) != (0x0U)) { goto L_0579; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x942DU, (uint16_t)(0x674)));
    acc = rom_fpu_check_exception(0U);
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x942DU, (uint16_t)(0x672))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x942DU, (uint16_t)(0x66e))));
    data_seg = (uint16_t)(mem_rd16(0x942DU, (uint16_t)(0x670)));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg))) - fp_val);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9E6_00B4(0U);
    fp_acc = (fp_acc + fp_scale);
    fp_scale = (fp_acc);
L_0579:;
    cur_val = (uint16_t)((cur_val) + 1U);
    acc = (uint16_t)(cur_val);
    if ((int16_t)(acc) <= (int16_t)(0x7FU)) { goto L_0589; }
    cur_val = (uint16_t)(0x0U);
L_0589:;
    dst_reg = (uint16_t)(0x0608U);
    data_seg = 0x1EF0U;
    acc = (uint16_t)(cur_val);
    if ((acc) != (mem_rd16(0x1EF0U, 0x0608U))) { goto L_0524; }
    acc = (uint16_t)(mem_rd16(0x1EF0U, 0x060CU));
    acc = (uint16_t)((acc) - 1U);
    acc = rom_fpu_load_i16(1U, acc);
    fp_min = (fp_acc);
    fp_acc = fp_scale;
    fp_acc = (fp_scale / fp_min);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9E6_00D4(0U);
    fp_scale = (fp_acc);
    slot_idx = (uint16_t)(0x0U);
L_05c8:;
    acc = param_meas_val_set(0x14FU, 0x5U, frame_bp - 0x16, 0x1130U);
    acc = param_meas_val_set(0x14FU, 0x2U, frame_bp - 4, 0x1130U);
    src_reg = (uint16_t)(0x060CU);
    ext_seg = 0x1EF0U;
    acc = (uint16_t)(mem_rd16(0x1EF0U, 0x0610U));
    if ((acc) != (mem_rd16(0x1EF0U, 0x060CU))) { goto L_0614; }
    if ((mem_rd16(0x1EF0U, 0x0612U)) != (0x0U)) { goto L_0614; }
    status = (uint16_t)(0x1U);
    goto L_0619;
L_0614:;
    status = (uint16_t)(0xAU);
L_0619:;
    acc = param_meas_val_set(0x14EU, 0x3U, frame_bp - 2, 0x1130U);
    acc = param_meas_val_set(0x14FU, 0x3U, frame_bp - 2, 0x1130U);
    return acc;
}

/* ============================================================================
 * 9495:0000 (phys 0x94950..0x950D4, size=1925B)
 * Waveform readout fault string formatter: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_fault_str_dispatch(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x9495U, ext_seg = 0x9495U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)chan_idx; (void)cur_val; (void)err_code; (void)range_hi; (void)rec_off; (void)fp_acc; (void)fp_tmp;
    flags = (uint16_t)(0x0U);
    attr_val = (uint16_t)(0x0U);
    acc = meas_val_eval(wfm_id, frame_bp - 0xc, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) != (0x1U)) { goto L_0038; }
    flags = (uint16_t)(0x7B2U);
    attr_val = (uint16_t)(0x9495U);
    goto L_00f1;
L_0038:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x16)));
    if ((acc) != (0x1U)) { goto L_0060; }
    if ((int16_t)(wfm_id) < (int16_t)(0x13DU)) { goto L_0060; }
    if ((int16_t)(wfm_id) > (int16_t)(0x14CU)) { goto L_0060; }
    acc = (uint16_t)(0xAU);
    goto L_0068;
L_0060:;
    acc = (uint16_t)(0x9U);
L_0068:;
    acc = param_meas_val_get(wfm_id, acc, 0U, 0U);
    rec_seg = (uint16_t)(0x0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    if ((uint16_t)(acc) > (uint16_t)(0x15U)) { goto L_00ed; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_00b8;
    case 1U: goto L_00bf;
    case 2U: goto L_00c5;
    case 3U: goto L_00cb;
    case 4U: goto L_00c5;
    case 5U: goto L_00cb;
    case 6U: goto L_00c5;
    case 7U: goto L_00cb;
    case 8U: goto L_00cb;
    case 9U: goto L_00d7;
    case 10U: goto L_00d1;
    case 11U: goto L_00d1;
    case 12U: goto L_00d1;
    case 13U: goto L_00d1;
    case 14U: goto L_00d1;
    case 15U: goto L_00d1;
    case 16U: goto L_00d1;
    case 17U: goto L_00d7;
    case 18U: goto L_00d7;
    case 19U: goto L_00d7;
    case 20U: goto L_00de;
    case 21U: goto L_00e5;
    default: break;
    }
L_00b8:;
    flags = (uint16_t)(0x7BEU);
    goto L_00ea;
L_00bf:;
    rec_seg = (uint16_t)(0x20U);
    goto L_00ed;
L_00c5:;
    rec_seg = (uint16_t)(0xEBU);
    goto L_00ed;
L_00cb:;
    rec_seg = (uint16_t)(0xECU);
    goto L_00ed;
L_00d1:;
    rec_seg = (uint16_t)(0x3FU);
    goto L_00ed;
L_00d7:;
    flags = (uint16_t)(0x7CAU);
    goto L_00ea;
L_00de:;
    flags = (uint16_t)(0x7A6U);
    goto L_00ea;
L_00e5:;
    flags = (uint16_t)(0x79AU);
L_00ea:;
    attr_val = (uint16_t)(0x9495U);
L_00ed:;
    rec_off = (uint16_t)(0x0U);
L_00f1:;
    acc = (uint16_t)(flags);
    acc = (uint16_t)((acc) | (attr_val));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0151; }
    acc = rom_str_copy(4U, buf_off, buf_seg, flags, attr_val);
    if ((wfm_id) == (0x14EU)) { goto L_011e; }
    if ((wfm_id) == (0x14FU)) { goto L_011e; }
    goto L_077f;
L_011e:;
    acc = param_meas_desc_get(mem_rd16(0x1EE5U, 0x0018U), 0x14U, frame_bp - 0x14, 0x1130U);
L_0136:;
    if ((limit_val) != (0x14CU)) { goto L_0147; }
L_013d:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0x14), (uint8_t)(0x0U));
    goto L_077f;
L_0147:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0xe), (uint8_t)(0x0U));
    goto L_077f;
L_0151:;
    if ((rec_seg) != (0x0U)) { goto L_015a; }
    goto L_0779;
L_015a:;
    chan_idx = (uint16_t)(0x0U);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) - (0x12CU));
    if ((uint16_t)(acc) <= (uint16_t)(0x23U)) { goto L_016c; }
    goto L_0386;
L_016c:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_01fb;
    case 1U: goto L_01fb;
    case 2U: goto L_0386;
    case 3U: goto L_01bd;
    case 4U: goto L_01bd;
    case 5U: goto L_01bd;
    case 6U: goto L_01bd;
    case 7U: goto L_01bd;
    case 8U: goto L_0386;
    case 9U: goto L_01bd;
    case 10U: goto L_0386;
    case 11U: goto L_0386;
    case 12U: goto L_01bd;
    case 13U: goto L_01bd;
    case 14U: goto L_01fb;
    case 15U: goto L_01fb;
    case 16U: goto L_01bd;
    case 17U: goto L_01fb;
    case 18U: goto L_01ec;
    case 19U: goto L_01bd;
    case 20U: goto L_01bd;
    case 21U: goto L_01bd;
    case 22U: goto L_01bd;
    case 23U: goto L_01bd;
    case 24U: goto L_01bd;
    case 25U: goto L_01fb;
    case 26U: goto L_01fb;
    case 27U: goto L_01fb;
    case 28U: goto L_01fb;
    case 29U: goto L_0212;
    case 30U: goto L_0212;
    case 31U: goto L_0212;
    case 32U: goto L_01fb;
    case 33U: goto L_0386;
    case 34U: goto L_02a6;
    case 35U: goto L_02a6;
    default: break;
    }
L_01bd:;
    acc = param_trace_desc_get(mem_rd16(0x1EE5U, 0x0018U), 0x1CU, frame_bp - 0xe, 0x1130U);
L_01d2:;
L_01e1:;
    acc = param_acq_ctrl_get(0U, 0U, 0U, 0U);
    goto L_0386;
L_01ec:;
    goto L_01e1;
L_01fb:;
    acc = param_cursor_cfg_get(mem_rd16(0x1EE5U, 0x0018U), 0x2DU, frame_bp - 0xe, 0x1130U);
    goto L_01d2;
L_0212:;
    acc = param_trace_desc_get(mem_rd16(0x1EE5U, 0x0018U), 0x1BU, frame_bp - 0xe, 0x1130U);
    acc = param_acq_ctrl_get(slot_idx, 0x3U, frame_bp - 0x66, 0x1130U);
    acc = param_cursor_cfg_get(mem_rd16(0x1EE5U, 0x0018U), 0x1CU, frame_bp - 0xe, 0x1130U);
    acc = param_acq_ctrl_get(slot_idx, 0x3U, frame_bp - 0x30, 0x1130U);
    if ((wfm_id) != (0x14BU)) { goto L_0295; }
    acc = (uint16_t)(0x7E2U);
L_0284:;
    acc = rom_sprintf_len(3U, frame_bp - 0x26, 0x1130U, acc);
    goto L_0386;
L_0295:;
    acc = (uint16_t)(0x7E9U);
    goto L_0378;
L_02a6:;
    acc = param_meas_desc_get(mem_rd16(0x1EE5U, 0x0018U), 0x14U, frame_bp - 0x14, 0x1130U);
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) - (0x13DU));
    if ((uint16_t)(acc) <= (uint16_t)(0xFU)) { goto L_02cc; }
    goto L_0386;
L_02cc:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_01fb;
    case 1U: goto L_01ec;
    case 2U: goto L_01bd;
    case 3U: goto L_01bd;
    case 4U: goto L_01bd;
    case 5U: goto L_01bd;
    case 6U: goto L_01bd;
    case 7U: goto L_01bd;
    case 8U: goto L_01fb;
    case 9U: goto L_01fb;
    case 10U: goto L_01fb;
    case 11U: goto L_01fb;
    case 12U: goto L_02f5;
    case 13U: goto L_02f5;
    case 14U: goto L_02f5;
    case 15U: goto L_01fb;
    default: break;
    }
L_02f5:;
    acc = param_trace_desc_get(mem_rd16(0x1EE5U, 0x0018U), 0x1BU, frame_bp - 0xe, 0x1130U);
    acc = param_acq_ctrl_get(slot_idx, 0x3U, frame_bp - 0x66, 0x1130U);
    acc = param_cursor_cfg_get(mem_rd16(0x1EE5U, 0x0018U), 0x1CU, frame_bp - 0xe, 0x1130U);
    acc = param_acq_ctrl_get(slot_idx, 0x3U, frame_bp - 0x30, 0x1130U);
    if ((limit_val) != (0x14BU)) { goto L_036a; }
    acc = (uint16_t)(0x7EEU);
    goto L_0284;
L_036a:;
    acc = (uint16_t)(0x7F5U);
L_0378:;
    acc = rom_sprintf_len(3U, frame_bp - 0x26, 0x1130U, acc);
L_0386:;
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) - (0x12CU));
    if ((uint16_t)(acc) <= (uint16_t)(0x24U)) { goto L_0394; }
    goto L_05d5;
L_0394:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_03e7;
    case 1U: goto L_03e7;
    case 2U: goto L_05d5;
    case 3U: goto L_03e7;
    case 4U: goto L_03e7;
    case 5U: goto L_03e7;
    case 6U: goto L_03e7;
    case 7U: goto L_03e7;
    case 8U: goto L_05d5;
    case 9U: goto L_03e7;
    case 10U: goto L_05d5;
    case 11U: goto L_05d5;
    case 12U: goto L_05d5;
    case 13U: goto L_05d5;
    case 14U: goto L_05d5;
    case 15U: goto L_05d5;
    case 16U: goto L_05d5;
    case 17U: goto L_0533;
    case 18U: goto L_03e7;
    case 19U: goto L_03e7;
    case 20U: goto L_03e7;
    case 21U: goto L_03e7;
    case 22U: goto L_03e7;
    case 23U: goto L_03e7;
    case 24U: goto L_03e7;
    case 25U: goto L_0533;
    case 26U: goto L_0533;
    case 27U: goto L_0533;
    case 28U: goto L_0533;
    case 29U: goto L_05d5;
    case 30U: goto L_05d5;
    case 31U: goto L_05d5;
    case 32U: goto L_0533;
    case 33U: goto L_05d5;
    case 34U: goto L_03f7;
    case 35U: goto L_03f7;
    case 36U: goto L_0509;
    default: break;
    }
L_03e7:;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = (uint16_t)(0x7FAU);
    goto L_05e2;
L_03f7:;
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) - (0x13DU));
    if ((uint16_t)(acc) <= (uint16_t)(0xFU)) { goto L_0405; }
    goto L_04f9;
L_0405:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0454;
    case 1U: goto L_04f9;
    case 2U: goto L_04f9;
    case 3U: goto L_04f9;
    case 4U: goto L_04f9;
    case 5U: goto L_04f9;
    case 6U: goto L_04f9;
    case 7U: goto L_04f9;
    case 8U: goto L_0454;
    case 9U: goto L_0454;
    case 10U: goto L_0454;
    case 11U: goto L_0454;
    case 12U: goto L_04f9;
    case 13U: goto L_04f9;
    case 14U: goto L_042e;
    case 15U: goto L_0454;
    default: break;
    }
L_042e:;
    if ((rec_seg) != (0x3FU)) { goto L_0444; }
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = (uint16_t)(0x7FFU);
    goto L_05e2;
L_0444:;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = (uint16_t)(0x804U);
    goto L_05e2;
L_0454:;
    acc = param_cursor_cfg_get(mem_rd16(0x1EE5U, 0x0018U), 0x2DU, frame_bp - 0xe, 0x1130U);
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) - (0x4U));
    if ((uint16_t)(acc) > (uint16_t)(0x5U)) { goto L_0497; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_048c;
    case 1U: goto L_048c;
    case 2U: goto L_0497;
    case 3U: goto L_0497;
    case 4U: goto L_0497;
    case 5U: goto L_048c;
    default: break;
    }
L_048c:;
    mem_wr16(0x1F52U, 0x0000U, (uint16_t)(0xFFFAU));
    goto L_04a0;
L_0497:;
    mem_wr16(0x1F52U, 0x0000U, (uint16_t)(0xFFF3U));
L_04a0:;
    if ((limit_val) != (0x14CU)) { goto L_04b2; }
    mem_wr16(0x1F52U, 0x0002U, (uint16_t)(0x10U));
    goto L_04cd;
L_04b2:;
    if ((limit_val) != (0x148U)) { goto L_04c4; }
    mem_wr16(0x1F52U, 0x0002U, (uint16_t)(0xAU));
    goto L_04cd;
L_04c4:;
    mem_wr16(0x1F52U, 0x0002U, (uint16_t)(0x8U));
L_04cd:;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = (uint16_t)(0x809U);
L_04e8:;
    acc = rom_sprintf_len(3U, frame_bp - 0x46, 0x1130U, acc);
    goto L_05f0;
L_04f9:;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = (uint16_t)(0x810U);
    goto L_05e2;
L_0509:;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    cur_val = (uint16_t)(acc);
    acc = rom_sprintf_len(5U, frame_bp - 0x46, 0x1130U, 0x815U, 0x9495U, acc);
    goto L_05f0;
L_0533:;
    acc = param_cursor_cfg_get(mem_rd16(0x1EE5U, 0x0018U), 0x2DU, frame_bp - 0xe, 0x1130U);
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) - (0x4U));
    if ((uint16_t)(acc) > (uint16_t)(0x5U)) { goto L_058c; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0576;
    case 1U: goto L_056b;
    case 2U: goto L_058c;
    case 3U: goto L_058c;
    case 4U: goto L_058c;
    case 5U: goto L_0581;
    default: break;
    }
L_056b:;
    mem_wr16(0x1F52U, 0x0000U, (uint16_t)(0xFFFBU));
    goto L_0595;
L_0576:;
    mem_wr16(0x1F52U, 0x0000U, (uint16_t)(0xFFFCU));
    goto L_0595;
L_0581:;
    mem_wr16(0x1F52U, 0x0000U, (uint16_t)(0xFFFDU));
    goto L_0595;
L_058c:;
    mem_wr16(0x1F52U, 0x0000U, (uint16_t)(0xFFF4U));
L_0595:;
    if ((wfm_id) == (0x14CU)) { goto L_05a3; }
    if ((wfm_id) != (0x148U)) { goto L_05ae; }
L_05a3:;
    mem_wr16(0x1F52U, 0x0002U, (uint16_t)(0x8U));
    goto L_05b7;
L_05ae:;
    mem_wr16(0x1F52U, 0x0002U, (uint16_t)(0x6U));
L_05b7:;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = (uint16_t)(0x81AU);
    goto L_04e8;
L_05d5:;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = (uint16_t)(0x821U);
L_05e2:;
    acc = rom_sprintf_len(3U, frame_bp - 0x46, 0x1130U, acc);
L_05f0:;
    acc = rom_str_len(2U, frame_bp - 0x46, 0x1130U);
    acc = (uint16_t)((acc) - 1U);
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) - (0x12CU));
    if ((uint16_t)(acc) <= (uint16_t)(0x24U)) { goto L_060f; }
    goto L_06de;
L_060f:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0662;
    case 1U: goto L_0662;
    case 2U: goto L_06de;
    case 3U: goto L_0662;
    case 4U: goto L_0662;
    case 5U: goto L_0662;
    case 6U: goto L_0662;
    case 7U: goto L_0662;
    case 8U: goto L_06de;
    case 9U: goto L_0662;
    case 10U: goto L_06de;
    case 11U: goto L_06de;
    case 12U: goto L_0662;
    case 13U: goto L_0662;
    case 14U: goto L_0662;
    case 15U: goto L_0662;
    case 16U: goto L_0662;
    case 17U: goto L_06de;
    case 18U: goto L_06de;
    case 19U: goto L_06de;
    case 20U: goto L_06de;
    case 21U: goto L_06de;
    case 22U: goto L_06de;
    case 23U: goto L_06de;
    case 24U: goto L_06de;
    case 25U: goto L_06de;
    case 26U: goto L_06de;
    case 27U: goto L_06de;
    case 28U: goto L_06de;
    case 29U: goto L_06de;
    case 30U: goto L_06de;
    case 31U: goto L_06de;
    case 32U: goto L_06de;
    case 33U: goto L_06de;
    case 34U: goto L_06a1;
    case 35U: goto L_06a1;
    case 36U: goto L_0662;
    default: break;
    }
L_0662:;
    dst_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    dst_reg = (uint16_t)((dst_reg) + (tmp_val));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg - 0x46))) != (0x20U)) { goto L_067a; }
    dst_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    dst_reg = (uint16_t)((dst_reg) + (tmp_val));
    mem_wr8(data_seg, (uint16_t)(dst_reg - 0x46), (uint8_t)(0x0U));
L_067a:;
    acc = rom_sprintf_len(8U, buf_off, buf_seg, 0x826U, 0x9495U, frame_bp - 0x46, 0x1130U, frame_bp - 0x26, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0xa), (uint8_t)(0x0U));
    goto L_077f;
L_06a1:;
    dst_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    dst_reg = (uint16_t)((dst_reg) + (tmp_val));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg - 0x46))) != (0x20U)) { goto L_06b9; }
    dst_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    dst_reg = (uint16_t)((dst_reg) + (tmp_val));
    mem_wr8(data_seg, (uint16_t)(dst_reg - 0x46), (uint8_t)(0x0U));
L_06b9:;
    acc = rom_sprintf_len(10U, buf_off, buf_seg, 0x830U, 0x9495U, frame_bp - 0x46, 0x1130U, frame_bp - 0x26, 0x1130U, frame_bp - 0x1c, 0x1130U);
    goto L_0136;
L_06de:;
    if ((int16_t)(tmp_val) <= (int16_t)(0x0U)) { goto L_06e9; }
    acc = (uint16_t)(tmp_val);
    goto L_06ec;
L_06e9:;
    acc = (uint16_t)(0x1U);
L_06ec:;
    step_cnt = (uint16_t)(acc);
    src_reg = (uint16_t)(frame_bp);
    ext_seg = (uint16_t)(0x1130U);
    src_reg = (uint16_t)((src_reg) + (acc));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(ext_seg, (uint16_t)(src_reg - 0x46))) & 0xFFU));
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x9495U, (uint16_t)(0x796))));
    data_seg = (uint16_t)(mem_rd16(0x9495U, (uint16_t)(0x798)));
    if (((mem_rd8(data_seg, (uint16_t)(dst_reg))) & (0x8U)) != (0U)) { goto L_072a; }
    dst_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    dst_reg = (uint16_t)((dst_reg) + (step_cnt));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg - 0x46))) & 0xFFU));
    err_code = (uint16_t)((uint8_t)(acc & 0xFFU));
    range_hi = (uint16_t)(0x0U);
    dst_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    dst_reg = (uint16_t)((dst_reg) + (step_cnt));
    mem_wr8(data_seg, (uint16_t)(dst_reg - 0x46), (uint8_t)(0x0U));
    goto L_072e;
L_072a:;
    err_code = (uint16_t)(0x0U);
L_072e:;
    if ((rec_seg) != (0x20U)) { goto L_0738; }
    rec_seg = (uint16_t)(0x0U);
L_0738:;
    acc = rom_sprintf_len(10U, frame_bp - 0x52, 0x1130U, 0x83EU, 0x9495U, frame_bp - 0x1c, 0x1130U, frame_bp - 0x48, 0x1130U, frame_bp - 0x26, 0x1130U);
    acc = rom_sprintf_len(8U, buf_off, buf_seg, 0x847U, 0x9495U, frame_bp - 0x46, 0x1130U, frame_bp - 0x52, 0x1130U);
    goto L_013d;
L_0779:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
L_077f:;
    return acc;
}

/* ============================================================================
 * 951B:0000 (phys 0x951B0..0x95820, size=1649B)
 * 1D boxcar smoothing & filter engine: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_smooth_dispatch(uint16_t wfm_id)
{
    uint16_t attr_val = 0U;
    uint16_t aux_word = 0U;
    uint16_t buf_len = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t chk_val = 0U;
    uint16_t col_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t delta_val = 0U;
    uint16_t dst_idx = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    uint16_t field_a = 0U;
    uint16_t field_b = 0U;
    uint16_t field_c = 0U;
    uint16_t field_d = 0U;
    uint16_t flags = 0U;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t hdr_word = 0U;
    uint16_t limit_val = 0U;
    uint16_t mask_bits = 0U;
    uint16_t mode_val = 0U;
    uint16_t offset_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t row_idx = 0U;
    uint16_t scale_word = 0U;
    uint16_t slot_idx = 0U;
    uint16_t slot_w42 = 0U;
    uint16_t slot_w43 = 0U;
    uint16_t slot_w44 = 0U;
    uint16_t slot_w45 = 0U;
    uint16_t slot_w46 = 0U;
    uint16_t slot_w47 = 0U;
    uint16_t slot_w48 = 0U;
    uint16_t slot_w49 = 0U;
    uint16_t slot_w50 = 0U;
    uint16_t src_idx = 0U;
    uint16_t state_a = 0U;
    uint16_t state_b = 0U;
    uint16_t state_d = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tag_val = 0U;
    uint16_t tmp_val = 0U;
    uint16_t work_a = 0U;
    uint16_t work_b = 0U;
    uint16_t work_c = 0U;
    uint16_t work_d = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x951BU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_len; (void)chk_val; (void)dst_idx; (void)fp_scale; (void)fp_val; (void)row_idx; (void)src_idx; (void)fp_tmp;
    status = (uint16_t)(0x0U);
    slot_idx = (uint16_t)(0x0U);
    cur_val = (uint16_t)(0x0U);
    tmp_val = (uint16_t)(0x0U);
    limit_val = (uint16_t)(0x0U);
    attr_val = (uint16_t)(0x0U);
    step_cnt = (uint16_t)(0x0U);
    rec_off = (uint16_t)(0x0U);
    flags = (uint16_t)(0x0U);
    chan_idx = (uint16_t)(0x0U);
    rec_seg = (uint16_t)(0x0U);
    range_lo = (uint16_t)(0x0U);
    mode_val = (uint16_t)(0x0U);
    if ((wfm_id) != (0x0U)) { goto L_006a; }
    slot_w48 = (uint16_t)(0x12FU);
    slot_w49 = (uint16_t)(0x130U);
    slot_w46 = (uint16_t)(0x5U);
    slot_w47 = (uint16_t)(0x6U);
    goto L_0088;
L_006a:;
    if ((wfm_id) != (0x1U)) { goto L_0088; }
    slot_w48 = (uint16_t)(0x138U);
    slot_w49 = (uint16_t)(0x139U);
    slot_w46 = (uint16_t)(0x1CU);
    slot_w47 = (uint16_t)(0x1DU);
L_0088:;
    acc = meas_desc_get_record(mem_rd16(0x1EE5U, 0x0018U), frame_bp - 0xaa, 0x1130U);
    if ((aux_word) != (0x0U)) { goto L_00aa; }
    if ((scale_word) != (0x1U)) { goto L_00da; }
L_00aa:;
    acc = param_meas_desc_get(mem_rd16(0x1EE5U, 0x0018U), slot_w46, frame_bp - 0x3c, 0x1130U);
    acc = param_meas_desc_get(mem_rd16(0x1EE5U, 0x0018U), slot_w47, frame_bp - 0x44, 0x1130U);
    goto L_063e;
L_00da:;
    if ((wfm_id) != (0x0U)) { goto L_0133; }
    acc = (uint16_t)(mem_rd16(0x1EE5U, 0x0018U));
    state_d = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x1EE5U, 0x001CU));
    data_reg = (uint16_t)(mem_rd16(0x1EE5U, 0x001EU));
    field_b = (uint16_t)(acc);
    field_a = (uint16_t)(data_reg);
    acc = (uint16_t)(state_b);
    slot_w44 = (uint16_t)(acc);
    acc = (uint16_t)(state_a);
    slot_w45 = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x951BU, (uint16_t)(0x9f0)));
    data_reg = (uint16_t)(mem_rd16(0x951BU, (uint16_t)(0x9f2)));
    work_d = (uint16_t)(acc);
    work_c = (uint16_t)(data_reg);
    acc = (uint16_t)(mem_rd16(0x951BU, (uint16_t)(0x9f4)));
    data_reg = (uint16_t)(mem_rd16(0x951BU, (uint16_t)(0x9f6)));
L_0129:;
    slot_w43 = (uint16_t)(acc);
    slot_w42 = (uint16_t)(data_reg);
    goto L_0187;
L_0133:;
    if ((wfm_id) != (0x1U)) { goto L_0182; }
    acc = (uint16_t)(mem_rd16(0x1EECU, 0x0000U));
    state_d = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x1EECU, 0x001CU));
    data_reg = (uint16_t)(mem_rd16(0x1EECU, 0x001EU));
    field_b = (uint16_t)(acc);
    field_a = (uint16_t)(data_reg);
    acc = (uint16_t)(offset_val);
    slot_w44 = (uint16_t)(acc);
    acc = (uint16_t)(delta_val);
    slot_w45 = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x951BU, (uint16_t)(0xa00)));
    data_reg = (uint16_t)(mem_rd16(0x951BU, (uint16_t)(0xa02)));
    work_d = (uint16_t)(acc);
    work_c = (uint16_t)(data_reg);
    acc = (uint16_t)(mem_rd16(0x951BU, (uint16_t)(0xa04)));
    data_reg = (uint16_t)(mem_rd16(0x951BU, (uint16_t)(0xa06)));
    goto L_0129;
L_0182:;
    acc = rom_fatal_trap(0U);
L_0187:;
    acc = param_trace_state_get(state_d, 0x3U, frame_bp - 0xce, 0x1130U);
    acc = param_probe_cfg_get(slot_w50, 0U, frame_bp - 0x1c, 0x1130U);
    acc = (uint16_t)(range_hi);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x8U) & 0xFFU));
    acc = (uint16_t)((uint16_t)((int16_t)(acc) >> (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    row_idx = (uint16_t)(acc);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    dst_idx = (uint16_t)(acc);
    acc = (uint16_t)(slot_w44);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    field_b = (uint16_t)((field_b) + (acc));
    acc = (uint16_t)(slot_w45);
    acc = (uint16_t)((acc) - (slot_w44));
    acc = (uint16_t)((acc) + 1U);
    range_hi = (uint16_t)(acc);
    acc = rom_sub_F117_05CB(1U, mem_rd16(0x2658U, 0x0002U));
    field_d = (uint16_t)(acc);
    field_c = (uint16_t)(data_reg);
    acc = rom_sub_F117_05CB(1U, mem_rd16(0x2658U, 0x0004U));
    work_b = (uint16_t)(acc);
    work_a = (uint16_t)(data_reg);
    acc = call_bank1_api(0x951BU, 0x08C1U, field_b, field_a, field_d, field_c); /* wfm_boxcar_smooth */
    acc = wfm_smooth_eval(field_d, field_c, work_b, work_a, range_hi);
    acc = call_bank1_api(0x951BU, 0x08C1U, work_b, work_a, field_d, field_c); /* wfm_boxcar_smooth */
    acc = wfm_smooth_eval_2(field_d, field_c, range_hi, frame_bp - 0x1e, 0x1130U, frame_bp - 0x20, 0x1130U);
    acc = (uint16_t)(err_code);
    acc = (uint16_t)((acc) - (entry_id));
    cfg_word = (uint16_t)(acc);
    fp_acc = (double)(int16_t)(cfg_word);
    fp_acc = ((double)(int16_t)(cfg_word) * mem_fpu_rd64_bits(mem_rd64(0x951BU, (uint16_t)(0xa10))));
    fp_offset = (fp_acc);
    fp_acc = (double)(int16_t)(err_code);
    cmp_lhs = (((double)(int16_t)(err_code)) < (fp_offset)) ? 0U : ((((double)(int16_t)(err_code)) > (fp_offset)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_02a5; }
    err_code = (uint16_t)(0x0U);
L_02a5:;
    fp_acc = (double)(int16_t)(cfg_word);
    fp_acc = ((double)(int16_t)(cfg_word) * mem_fpu_rd64_bits(mem_rd64(0x951BU, (uint16_t)(0xa18))));
    fp_offset = (fp_acc);
    fp_acc = (double)(int16_t)(entry_id);
    cmp_lhs = (((double)(int16_t)(entry_id)) < (fp_offset)) ? 0U : ((((double)(int16_t)(entry_id)) > (fp_offset)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_02c9; }
    entry_id = (uint16_t)(0x0U);
L_02c9:;
    fp_acc = (double)(int16_t)(err_code);
    fp_acc = ((double)(int16_t)(err_code) * mem_fpu_rd64_bits(mem_rd64(0x951BU, (uint16_t)(0xa10))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    mask_bits = (uint16_t)(acc);
    fp_acc = (double)(int16_t)(entry_id);
    fp_acc = ((double)(int16_t)(entry_id) * mem_fpu_rd64_bits(mem_rd64(0x951BU, (uint16_t)(0xa10))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    src_idx = (uint16_t)(acc);
    acc = wfm_smooth_init_fields(field_d, field_c, range_hi, mask_bits, acc);
    tag_val = (uint16_t)(0x0U);
    dst_reg = (uint16_t)((dst_reg) - (dst_reg));
    hdr_word = (uint16_t)(dst_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x951BU, (uint16_t)(0xa20))));
    data_seg = (uint16_t)(mem_rd16(0x951BU, (uint16_t)(0xa22)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((uint16_t)(acc) > (uint16_t)(0x3U)) { goto L_0369; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0345;
    case 1U: goto L_0370;
    case 2U: goto L_0369;
    case 3U: goto L_034c;
    default: break;
    }
L_0345:;
    col_idx = (uint16_t)(0x0U);
    goto L_038b;
L_034c:;
    dst_reg = (uint16_t)(hdr_word);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x951BU, (uint16_t)(0xa20))));
    data_seg = (uint16_t)(mem_rd16(0x951BU, (uint16_t)(0xa22)));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_0369; }
    col_idx = (uint16_t)(0x4U);
    goto L_038b;
L_0369:;
    status = (uint16_t)(0x1U);
    goto L_038b;
L_0370:;
    dst_reg = (uint16_t)(hdr_word);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x951BU, (uint16_t)(0xa20))));
    data_seg = (uint16_t)(mem_rd16(0x951BU, (uint16_t)(0xa22)));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_0369; }
    col_idx = (uint16_t)(0x5U);
L_038b:;
    if ((status) == (0x0U)) { goto L_03bf; }
L_0391:;
    dst_reg = (uint16_t)(hdr_word);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x951BU, (uint16_t)(0xa20))));
    data_seg = (uint16_t)(mem_rd16(0x951BU, (uint16_t)(0xa22)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    tag_val = (uint16_t)(acc);
    acc = (uint16_t)(hdr_word);
    hdr_word = (uint16_t)((hdr_word) + 1U);
    acc = wfm_smooth_dispatch_2(acc);
    col_idx = (uint16_t)(acc);
    if ((col_idx) == (0x3U)) { goto L_0391; }
L_03bf:;
    if ((col_idx) != (0x0U)) { goto L_03c8; }
    goto L_054f;
L_03c8:;
    acc = (uint16_t)(col_idx);
    acc = (uint16_t)((acc) - 1U);
    if ((uint16_t)(acc) > (uint16_t)(0x4U)) { goto L_044e; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_03ff;
    case 1U: goto L_03e4;
    case 2U: goto L_044e;
    case 3U: goto L_0435;
    case 4U: goto L_041a;
    default: break;
    }
L_03e4:;
    dst_reg = (uint16_t)(tag_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (field_b));
    data_seg = (uint16_t)(field_a);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    rec_off = (uint16_t)((rec_off) + (acc));
    flags = (uint16_t)((flags) + (data_reg));
    cur_val = (uint16_t)((cur_val) + 1U);
    goto L_044e;
L_03ff:;
    dst_reg = (uint16_t)(tag_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (field_b));
    data_seg = (uint16_t)(field_a);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    attr_val = (uint16_t)((attr_val) + (acc));
    step_cnt = (uint16_t)((step_cnt) + (data_reg));
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_044e;
L_041a:;
    dst_reg = (uint16_t)(tag_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (field_b));
    data_seg = (uint16_t)(field_a);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    range_lo = (uint16_t)((range_lo) + (acc));
    mode_val = (uint16_t)((mode_val) + (data_reg));
    limit_val = (uint16_t)((limit_val) + 1U);
    goto L_044e;
L_0435:;
    dst_reg = (uint16_t)(tag_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (field_b));
    data_seg = (uint16_t)(field_a);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    chan_idx = (uint16_t)((chan_idx) + (acc));
    rec_seg = (uint16_t)((rec_seg) + (data_reg));
    tmp_val = (uint16_t)((tmp_val) + 1U);
L_044e:;
    dst_reg = (uint16_t)(hdr_word);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x951BU, (uint16_t)(0xa20))));
    data_seg = (uint16_t)(mem_rd16(0x951BU, (uint16_t)(0xa22)));
    tag_val = (uint16_t)((tag_val) + 1U);
    acc = (uint16_t)(tag_val);
    if ((acc) == (mem_rd16(data_seg, (uint16_t)(dst_reg)))) { goto L_046c; }
    goto L_03bf;
L_046c:;
    acc = (uint16_t)(col_idx);
    acc = (uint16_t)((acc) - 1U);
    if ((uint16_t)(acc) > (uint16_t)(0x4U)) { goto L_04f2; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_04a3;
    case 1U: goto L_0488;
    case 2U: goto L_04f2;
    case 3U: goto L_04d9;
    case 4U: goto L_04be;
    default: break;
    }
L_0488:;
    dst_reg = (uint16_t)(tag_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (field_b));
    data_seg = (uint16_t)(field_a);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    rec_off = (uint16_t)((rec_off) + (acc));
    flags = (uint16_t)((flags) + (data_reg));
    cur_val = (uint16_t)((cur_val) + 1U);
    goto L_04f2;
L_04a3:;
    dst_reg = (uint16_t)(tag_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (field_b));
    data_seg = (uint16_t)(field_a);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    attr_val = (uint16_t)((attr_val) + (acc));
    step_cnt = (uint16_t)((step_cnt) + (data_reg));
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_04f2;
L_04be:;
    dst_reg = (uint16_t)(tag_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (field_b));
    data_seg = (uint16_t)(field_a);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    range_lo = (uint16_t)((range_lo) + (acc));
    mode_val = (uint16_t)((mode_val) + (data_reg));
    limit_val = (uint16_t)((limit_val) + 1U);
    goto L_04f2;
L_04d9:;
    dst_reg = (uint16_t)(tag_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (field_b));
    data_seg = (uint16_t)(field_a);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    chan_idx = (uint16_t)((chan_idx) + (acc));
    rec_seg = (uint16_t)((rec_seg) + (data_reg));
    tmp_val = (uint16_t)((tmp_val) + 1U);
L_04f2:;
    acc = (uint16_t)(hdr_word);
    hdr_word = (uint16_t)((hdr_word) + 1U);
    acc = wfm_smooth_dispatch_2(acc);
    col_idx = (uint16_t)(acc);
    if ((acc) != (0x3U)) { goto L_0521; }
    dst_reg = (uint16_t)(hdr_word);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x951BU, (uint16_t)(0xa20))));
    data_seg = (uint16_t)(mem_rd16(0x951BU, (uint16_t)(0xa22)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    tag_val = (uint16_t)(acc);
    goto L_04f2;
L_0521:;
    if ((col_idx) != (0x6U)) { goto L_0535; }
    if ((slot_idx) != (0x0U)) { goto L_0535; }
    col_idx = (uint16_t)(0x1U);
    goto L_03bf;
L_0535:;
    if ((col_idx) == (0x7U)) { goto L_053e; }
    goto L_03bf;
L_053e:;
    if ((cur_val) == (0x0U)) { goto L_0547; }
    goto L_03bf;
L_0547:;
    col_idx = (uint16_t)(0x2U);
    goto L_03bf;
L_054f:;
    if ((slot_idx) != (0x0U)) { goto L_056d; }
    if ((int16_t)(tmp_val) <= (int16_t)(0x0U)) { goto L_056d; }
    acc = (uint16_t)(tmp_val);
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(chan_idx);
    data_reg = (uint16_t)(rec_seg);
    attr_val = (uint16_t)(acc);
    step_cnt = (uint16_t)(data_reg);
L_056d:;
    if ((cur_val) != (0x0U)) { goto L_058b; }
    if ((int16_t)(limit_val) <= (int16_t)(0x0U)) { goto L_058b; }
    acc = (uint16_t)(limit_val);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(range_lo);
    data_reg = (uint16_t)(mode_val);
    rec_off = (uint16_t)(acc);
    flags = (uint16_t)(data_reg);
L_058b:;
    if ((int16_t)(slot_idx) <= (int16_t)(0x0U)) { goto L_05a7; }
    acc = (uint16_t)(slot_idx);
    acc = rom_sub_F9A4_0030(4U, attr_val, step_cnt, acc, data_reg);
    goto L_05ae;
L_05a7:;
    acc = (uint16_t)(mem_rd16(0x1E3EU, 0x020EU));
L_05ae:;
    buf_len = (uint16_t)(acc);
    acc = boxcar_fpu_scale_3(acc, work_d, work_c, slot_w43, slot_w42);
    fp_val = (fp_acc);
    if ((int16_t)(cur_val) <= (int16_t)(0x0U)) { goto L_05ea; }
    acc = (uint16_t)(cur_val);
    acc = rom_sub_F9A4_0030(4U, rec_off, flags, acc, data_reg);
    goto L_05f1;
L_05ea:;
    acc = (uint16_t)(mem_rd16(0x1E3EU, 0x0210U));
L_05f1:;
    chk_val = (uint16_t)(acc);
    acc = boxcar_fpu_scale_3(acc, work_d, work_c, slot_w43, slot_w42);
    fp_scale = (fp_acc);
    acc = param_meas_desc_set(mem_rd16(0x1EE5U, 0x0018U), slot_w46, frame_bp - 0x3c, 0x1130U);
    acc = param_meas_desc_set(mem_rd16(0x1EE5U, 0x0018U), slot_w47, frame_bp - 0x44, 0x1130U);
L_063e:;
    acc = param_meas_val_set(slot_w48, 0x5U, frame_bp - 0x3c, 0x1130U);
    acc = param_meas_val_set(slot_w49, 0x5U, frame_bp - 0x44, 0x1130U);
    return acc;
}

/* ============================================================================
 * 951B:0671 (phys 0x95821..0x958AE, size=142B)
 * 1D boxcar smoothing & filter engine: dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_smooth_dispatch_2(uint16_t wfm_id)
{
    uint16_t acc = 0U, base_reg = 0U, dst_reg = 0U, data_seg = 0x951BU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    dst_reg = (uint16_t)(wfm_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x951BU, (uint16_t)(0xa20))));
    data_seg = (uint16_t)(mem_rd16(0x951BU, (uint16_t)(0xa22)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((uint16_t)(acc) > (uint16_t)(0x4U)) { goto L_06c4; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_06a2;
    case 1U: goto L_06c4;
    case 2U: goto L_06c9;
    case 3U: goto L_06c4;
    case 4U: goto L_06a6;
    default: break;
    }
L_06a2:;
    acc = (uint16_t)((acc) - (acc));
    goto L_06fb;
L_06a6:;
    dst_reg = (uint16_t)(wfm_id);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x951BU, (uint16_t)(0xa20))));
    data_seg = (uint16_t)(mem_rd16(0x951BU, (uint16_t)(0xa22)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_06ee; }
    if ((acc) == (0x3U)) { goto L_06e9; }
L_06c4:;
    acc = (uint16_t)(0x3U);
    goto L_06fb;
L_06c9:;
    dst_reg = (uint16_t)(wfm_id);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x951BU, (uint16_t)(0xa20))));
    data_seg = (uint16_t)(mem_rd16(0x951BU, (uint16_t)(0xa22)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_06f8; }
    if ((acc) == (0x1U)) { goto L_06f3; }
    goto L_06c4;
L_06e9:;
    acc = (uint16_t)(0x1U);
    goto L_06fb;
L_06ee:;
    acc = (uint16_t)(0x6U);
    goto L_06fb;
L_06f3:;
    acc = (uint16_t)(0x2U);
    goto L_06fb;
L_06f8:;
    acc = (uint16_t)(0x7U);
L_06fb:;
    return acc;
}

/* ============================================================================
 * 951B:06FF (phys 0x958AF..0x9591E, size=112B)
 * 1D boxcar smoothing & filter engine: eval
 * ============================================================================ */
uint16_t wfm_smooth_eval(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x951BU, ext_seg = 0x951BU;
    (void)buf_off; (void)sample_cnt;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    buf_seg = (uint16_t)((buf_seg) + (0x2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((uint16_t)((int16_t)(acc) >> ((0x1U) & 15U)));
    acc = (uint16_t)((uint16_t)((int16_t)(acc) >> ((0x1U) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    acc = (uint16_t)((uint16_t)((int16_t)(acc) >> ((0x1U) & 15U)));
    acc = (uint16_t)((uint16_t)((int16_t)(acc) >> ((0x1U) & 15U)));
    acc = (uint16_t)((acc) - (cnt_reg));
    mem_wr16(ext_seg, (uint16_t)(base_reg), (uint16_t)(acc));
    src_reg = (uint16_t)(0x2U);
L_0725:;
    if ((int16_t)(src_reg) >= (int16_t)(scale_idx)) { goto L_0751; }
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    buf_seg = (uint16_t)((buf_seg) + (0x2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((uint16_t)((int16_t)(acc) >> ((0x1U) & 15U)));
    acc = (uint16_t)((uint16_t)((int16_t)(acc) >> ((0x1U) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    acc = (uint16_t)((uint16_t)((int16_t)(acc) >> ((0x1U) & 15U)));
    acc = (uint16_t)((uint16_t)((int16_t)(acc) >> ((0x1U) & 15U)));
    acc = (uint16_t)((acc) - (cnt_reg));
    mem_wr16(ext_seg, (uint16_t)(base_reg), (uint16_t)(acc));
    wfm_id = (uint16_t)((wfm_id) + (0x2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0725;
L_0751:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg - 2)));
    acc = (uint16_t)((uint16_t)((int16_t)(acc) >> ((0x1U) & 15U)));
    acc = (uint16_t)((uint16_t)((int16_t)(acc) >> ((0x1U) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    acc = (uint16_t)((uint16_t)((int16_t)(acc) >> ((0x1U) & 15U)));
    acc = (uint16_t)((uint16_t)((int16_t)(acc) >> ((0x1U) & 15U)));
    acc = (uint16_t)((acc) - (cnt_reg));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * 951B:076F (phys 0x9591F..0x95971, size=83B)
 * 1D boxcar smoothing & filter engine: eval
 * ============================================================================ */
uint16_t wfm_smooth_eval_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x951BU;
    (void)buf_off; (void)sample_cnt; (void)scale_idx; (void)mode; (void)flags;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    src_reg = (uint16_t)(acc);
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(buf_seg);
    acc = (uint16_t)((acc) - 1U);
    status = (uint16_t)(acc);
L_0788:;
    if ((int16_t)(status) <= (int16_t)(0x0U)) { goto L_07af; }
    wfm_id = (uint16_t)((wfm_id) + (0x2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((int16_t)(src_reg) <= (int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)))) { goto L_079d; }
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    goto L_07aa;
L_079d:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((int16_t)(acc) <= (int16_t)(slot_idx)) { goto L_07aa; }
    slot_idx = (uint16_t)(acc);
L_07aa:;
    status = (uint16_t)((status) - 1U);
    goto L_0788;
L_07af:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x14)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x14) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(src_reg));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    acc = (uint16_t)(slot_idx);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * 951B:07C2 (phys 0x95972..0x95A70, size=255B)
 * 1D boxcar smoothing & filter engine: init_fields
 * ============================================================================ */
uint16_t wfm_smooth_init_fields(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x951BU;
    (void)buf_off; (void)status;
    cur_val = (uint16_t)(0x0U);
    acc = (uint16_t)(mem_rd16(0x951BU, (uint16_t)(0xa20)));
    data_reg = (uint16_t)(mem_rd16(0x951BU, (uint16_t)(0xa22)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    buf_seg = (uint16_t)((buf_seg) - 1U);
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_07e4:;
    if ((int16_t)(src_reg) < (int16_t)(buf_seg)) { goto L_07ec; }
    goto L_08ae;
L_07ec:;
    if ((sample_cnt) == (0x0U)) { goto L_085a; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((int16_t)(acc) >= (int16_t)(sample_cnt)) { goto L_082a; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((int16_t)(acc) < (int16_t)(sample_cnt)) { goto L_085a; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x1U));
L_080c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(src_reg));
    slot_idx = (uint16_t)((slot_idx) + (0x4U));
    cur_val = (uint16_t)((cur_val) + 1U);
    acc = (uint16_t)(cur_val);
    if ((acc) != (0x31U)) { goto L_0823; }
    goto L_08ae;
L_0823:;
    src_reg = (uint16_t)((src_reg) + 1U);
    wfm_id = (uint16_t)((wfm_id) + (0x2U));
    goto L_07e4;
L_082a:;
    if ((scale_idx) == (0x0U)) { goto L_0845; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((int16_t)(acc) > (int16_t)(scale_idx)) { goto L_0845; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x5U));
    goto L_080c;
L_0845:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((int16_t)(acc) >= (int16_t)(sample_cnt)) { goto L_085a; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x4U));
    goto L_080c;
L_085a:;
    if ((scale_idx) == (0x0U)) { goto L_0823; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((int16_t)(acc) <= (int16_t)(scale_idx)) { goto L_087c; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((int16_t)(acc) > (int16_t)(scale_idx)) { goto L_0823; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x3U));
    goto L_080c;
L_087c:;
    if ((sample_cnt) == (0x0U)) { goto L_0898; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((int16_t)(acc) < (int16_t)(sample_cnt)) { goto L_0898; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x6U));
    goto L_080c;
L_0898:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((int16_t)(acc) <= (int16_t)(scale_idx)) { goto L_0823; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x2U));
    goto L_080c;
L_08ae:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    acc = (uint16_t)(buf_seg);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * 95BE:0000 (phys 0x95BE0..0x95C2B, size=76B)
 * Executive command opcode 208 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_208_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU, ext_seg = 0x95BEU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    status = (uint16_t)(acc);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    acc = (uint16_t)((acc) + (mem_rd16(ext_seg, (uint16_t)(src_reg + 0xc))));
    slot_idx = (uint16_t)(acc);
    acc = wfm_alu_process(0xAU, acc, status);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0046; }
    acc = param_vertical_cfg_set(slot_idx, 0xAU, frame_bp - 2, 0x1130U);
L_0046:;
    return acc;
}

/* ============================================================================
 * 95BE:004C (phys 0x95C2C..0x95D04, size=217B)
 * Executive command opcode 207 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_207_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = step125_dispatch(acc, status);
    cur_val = (uint16_t)(acc);
    if ((cur_val) != (0xC8U)) { goto L_007c; }
    goto L_011f;
L_007c:;
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_00ce; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_00c2; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x8U)) == (0U)) { goto L_00c2; }
    acc = (uint16_t)(0x1U);
    goto L_00c4;
L_00c2:;
    acc = (uint16_t)((acc) - (acc));
L_00c4:;
    if ((acc) != (0x0U)) { goto L_00ce; }
    acc = (uint16_t)(0x1U);
    goto L_00d0;
L_00ce:;
    acc = (uint16_t)((acc) - (acc));
L_00d0:;
    if ((acc) != (0x0U)) { goto L_00ed; }
    acc = rom_report_instrument_error(5U, 0x110U, acc, 0U, slot_idx, status);
    goto L_011f;
L_00ed:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = wfm_alu_process(0xAU, cur_val, mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_011f; }
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_vertical_cfg_set(cur_val, 0xAU, acc, msg_seg);
L_011f:;
    return acc;
}

/* ============================================================================
 * 95BE:0125 (phys 0x95D05..0x95D4C, size=72B)
 * Executive command opcode 364 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_364_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU, ext_seg = 0x95BEU;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    status = (uint16_t)(acc);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    acc = (uint16_t)((acc) + (mem_rd16(ext_seg, (uint16_t)(src_reg + 0xc))));
    slot_idx = (uint16_t)(acc);
    acc = wfm_alu_process(0x23U, acc, status);
    acc = param_vertical_cfg_set(slot_idx, 0x23U, frame_bp - 2, 0x1130U);
    return acc;
}

/* ============================================================================
 * 95BE:016D (phys 0x95D4D..0x95DFD, size=177B)
 * Executive command opcode 363 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_363_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = step125_dispatch(acc, status);
    cur_val = (uint16_t)(acc);
    if ((cur_val) == (0xC8U)) { goto L_0218; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_01cb; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x10U)) == (0U)) { goto L_01cb; }
    acc = (uint16_t)(0x1U);
    goto L_01cd;
L_01cb:;
    acc = (uint16_t)((acc) - (acc));
L_01cd:;
    if ((acc) != (0x0U)) { goto L_01ea; }
    acc = rom_report_instrument_error(5U, 0x110U, acc, 0U, slot_idx, status);
    goto L_0218;
L_01ea:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = wfm_alu_process(0x23U, cur_val, mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_vertical_cfg_set(cur_val, 0x23U, acc, msg_seg);
L_0218:;
    return acc;
}

/* ============================================================================
 * 95BE:021E (phys 0x95DFE..0x95EF0, size=243B)
 * Waveform vector arithmetic & 80287 ALU: process
 * ============================================================================ */
uint16_t wfm_alu_process(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    (void)data_reg;
    acc = (uint16_t)(buf_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_02b0; }
    acc = (uint16_t)(buf_off);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x10U)) == (0U)) { goto L_02b0; }
    if ((wfm_id) != (0x23U)) { goto L_02b5; }
    if ((buf_seg) != (0x0U)) { goto L_02b0; }
    acc = (uint16_t)(buf_off);
    acc = (uint16_t)((acc) & (0xFFFEU));
    acc = param_vertical_cfg_get(acc, 0xAU, frame_bp - 2, 0x1130U);
    if ((status) != (0x0U)) { goto L_02b0; }
    acc = rom_report_instrument_error(5U, 0x23DU, acc, acc, acc, 0U);
    status = (uint16_t)(0x1U);
    acc = (uint16_t)(buf_off);
    acc = (uint16_t)((acc) & (0xFFFEU));
    acc = param_vertical_cfg_set(acc, 0xAU, frame_bp - 2, 0x1130U);
    goto L_0309;
L_02b0:;
    acc = (uint16_t)(0x1U);
    goto L_030b;
L_02b5:;
    if ((buf_seg) != (0x0U)) { goto L_02b0; }
    acc = (uint16_t)(buf_off);
    acc = (uint16_t)((acc) & (0xFFFEU));
    acc = param_vertical_cfg_get(acc, 0x23U, frame_bp - 4, 0x1130U);
    if ((slot_idx) != (0x1U)) { goto L_02f1; }
    acc = (uint16_t)(buf_off);
    acc = (uint16_t)((acc) | (0x1U));
    acc = param_vertical_cfg_get(acc, 0x23U, frame_bp - 4, 0x1130U);
L_02f1:;
    if ((slot_idx) != (0x0U)) { goto L_02b0; }
    acc = rom_report_instrument_error(5U, 0x102U, acc, acc, acc, 0U);
L_0309:;
    acc = (uint16_t)((acc) - (acc));
L_030b:;
    return acc;
}

/* ============================================================================
 * 95BE:0311 (phys 0x95EF1..0x95F28, size=56B)
 * Executive command opcode 204 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_204_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU, ext_seg = 0x95BEU;
    (void)msg_off; (void)msg_seg; (void)status;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    status = (uint16_t)(acc);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    acc = (uint16_t)((acc) + (mem_rd16(ext_seg, (uint16_t)(src_reg + 0xc))));
    slot_idx = (uint16_t)(acc);
    acc = param_vertical_cfg_set(slot_idx, 0x8U, frame_bp - 2, 0x1130U);
    return acc;
}

/* ============================================================================
 * 95BE:0349 (phys 0x95F29..0x95FC8, size=160B)
 * Executive command opcode 203 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_203_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = step125_dispatch(acc, status);
    cur_val = (uint16_t)(acc);
    if ((cur_val) == (0xC8U)) { goto L_03e3; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) & (0xC00U));
    if ((acc) == (0x400U)) { goto L_03ab; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0xC00U)) == (0U)) { goto L_03ab; }
    acc = (uint16_t)(0x1U);
    goto L_03ad;
L_03ab:;
    acc = (uint16_t)((acc) - (acc));
L_03ad:;
    if ((acc) != (0x0U)) { goto L_03ca; }
    acc = rom_report_instrument_error(5U, 0x110U, acc, 0U, slot_idx, status);
    goto L_03e3;
L_03ca:;
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_vertical_cfg_set(cur_val, 0x8U, acc, msg_seg);
L_03e3:;
    return acc;
}

/* ============================================================================
 * 95BE:03E9 (phys 0x95FC9..0x96000, size=56B)
 * Executive command opcode 202 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_202_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU, ext_seg = 0x95BEU;
    (void)msg_off; (void)msg_seg; (void)slot_idx;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    acc = (uint16_t)((acc) + (mem_rd16(ext_seg, (uint16_t)(src_reg + 0xc))));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    slot_idx = (uint16_t)(acc);
    acc = param_vertical_cfg_set(status, 0x7U, frame_bp - 4, 0x1130U);
    return acc;
}

/* ============================================================================
 * 95BE:0421 (phys 0x96001..0x96087, size=135B)
 * Executive command opcode 201 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_201_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = step125_dispatch(acc, status);
    cur_val = (uint16_t)(acc);
    if ((cur_val) == (0xC8U)) { goto L_04a2; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0xC00U)) == (0U)) { goto L_046a; }
    acc = (uint16_t)(0x1U);
    goto L_046c;
L_046a:;
    acc = (uint16_t)((acc) - (acc));
L_046c:;
    if ((acc) != (0x0U)) { goto L_0489; }
    acc = rom_report_instrument_error(5U, 0x110U, acc, 0U, slot_idx, status);
    goto L_04a2;
L_0489:;
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_vertical_cfg_set(cur_val, 0x7U, acc, msg_seg);
L_04a2:;
    return acc;
}

/* ============================================================================
 * 95BE:04A8 (phys 0x96088..0x96189, size=258B)
 * Waveform vector arithmetic & 80287 ALU: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_alu_fpu_scale(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)status; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    cur_val = (uint16_t)(acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    acc = (uint16_t)((acc) + (slot_idx));
    tmp_val = (uint16_t)(acc);
    acc = param_hw_table_get(tmp_val, 0x18U, frame_bp - 0x18, 0x1130U);
    acc = param_hw_table_get(tmp_val, 0x19U, frame_bp - 0x1c, 0x1130U);
    fp_acc = (double)(int16_t)(step_cnt);
    cmp_lhs = (((double)(int16_t)(step_cnt)) < (fp_val)) ? 0U : ((((double)(int16_t)(step_cnt)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0520; }
    acc = rom_report_instrument_error(5U, 0x138EU, acc, 0U, slot_idx, cur_val);
    fp_acc = (double)(int16_t)(step_cnt);
    goto L_0549;
L_0520:;
    fp_acc = (double)(int16_t)(attr_val);
    cmp_lhs = (((double)(int16_t)(attr_val)) < (fp_val)) ? 0U : ((((double)(int16_t)(attr_val)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_054d; }
    acc = rom_report_instrument_error(5U, 0x138EU, acc, 0U, slot_idx, cur_val);
    fp_acc = (double)(int16_t)(attr_val);
L_0549:;
    fp_val = (fp_acc);
L_054d:;
    fp_acc = (double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c8)));
    fp_scale = ((double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c8))));
    fp_acc = (double)(int16_t)(attr_val);
    fp_acc = ((double)(int16_t)(attr_val) - (double)(int16_t)(step_cnt));
    fp_acc = (fp_acc / fp_scale);
    limit_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(limit_val);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(step_cnt);
    acc = rom_fpu_check_exception(1U, 0U);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = step125_fpu_scale(0U, 0U, 0U, 0U, 0U);
    status = (uint16_t)(acc);
    acc = param_vertical_cfg_set(tmp_val, 0x9U, frame_bp - 0xa, 0x1130U);
    return acc;
}

/* ============================================================================
 * 95BE:05AA (phys 0x9618A..0x96239, size=176B)
 * Executive command opcode 205 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_205_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = step125_dispatch(acc, status);
    cur_val = (uint16_t)(acc);
    if ((cur_val) == (0xC8U)) { goto L_0654; }
    acc = (uint16_t)((acc) & (0xFFFEU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x1000U)) == (0U)) { goto L_0627; }
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) & (0xFFFEU));
    acc = (uint16_t)((acc) + 1U);
    { uint32_t prod = (uint32_t)acc * (uint32_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)(prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x1000U)) == (0U)) { goto L_0627; }
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) & (0xFFFEU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0xC00U)) == (0U)) { goto L_0627; }
    acc = (uint16_t)(0x1U);
    goto L_0629;
L_0627:;
    acc = (uint16_t)((acc) - (acc));
L_0629:;
    if ((acc) != (0x0U)) { goto L_0646; }
    acc = rom_report_instrument_error(5U, 0x110U, acc, 0U, slot_idx, status);
    goto L_0654;
L_0646:;
    acc = wfm_alu_fpu_scale(msg_off, msg_seg);
L_0654:;
    return acc;
}

/* ============================================================================
 * 95BE:065A (phys 0x9623A..0x962D1, size=152B)
 * Executive command opcode 357 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_357_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = step125_dispatch(acc, status);
    cur_val = (uint16_t)(acc);
    if ((cur_val) == (0xC8U)) { goto L_06ec; }
    acc = (uint16_t)((acc) & (0xFFFEU));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x1000U)) == (0U)) { goto L_06bf; }
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) & (0xFFFEU));
    acc = (uint16_t)((acc) + 1U);
    { uint32_t prod = (uint32_t)acc * (uint32_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)(prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x1000U)) != (0U)) { goto L_06bf; }
    acc = (uint16_t)(0x1U);
    goto L_06c1;
L_06bf:;
    acc = (uint16_t)((acc) - (acc));
L_06c1:;
    if ((acc) != (0x0U)) { goto L_06de; }
    acc = rom_report_instrument_error(5U, 0x110U, acc, 0U, slot_idx, status);
    goto L_06ec;
L_06de:;
    acc = wfm_alu_fpu_scale(msg_off, msg_seg);
L_06ec:;
    return acc;
}

/* ============================================================================
 * 95BE:06F2 (phys 0x962D2..0x963FD, size=300B)
 * Executive command opcode 235 handler: Waveform vector arithmetic & 80287 ALU (ipc_send)
 * ============================================================================ */
uint16_t exec_cmd_235_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)attr_val; (void)flags; (void)rec_off; (void)rec_seg; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + (slot_idx));
    cur_val = (uint16_t)(acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    acc = param_hw_table_get(cur_val, 0xAU, frame_bp - 0x16, 0x1130U);
    acc = param_hw_table_get(cur_val, 0xBU, frame_bp - 0x1a, 0x1130U);
    fp_acc = (double)(int16_t)(limit_val);
    cmp_lhs = (((double)(int16_t)(limit_val)) < (fp_val)) ? 0U : ((((double)(int16_t)(limit_val)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_076d; }
    acc = rom_report_instrument_error(5U, 0x13AEU, acc, 0U, slot_idx, status);
    fp_acc = (double)(int16_t)(limit_val);
    goto L_0796;
L_076d:;
    fp_acc = (double)(int16_t)(step_cnt);
    cmp_lhs = (((double)(int16_t)(step_cnt)) < (fp_val)) ? 0U : ((((double)(int16_t)(step_cnt)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_079a; }
    acc = rom_report_instrument_error(5U, 0x13AEU, acc, 0U, slot_idx, status);
    fp_acc = (double)(int16_t)(step_cnt);
L_0796:;
    fp_val = (fp_acc);
L_079a:;
    rec_seg = (uint16_t)(0x29U);
    acc = (uint16_t)(cur_val);
    rec_off = (uint16_t)(acc);
    fp_acc = (double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c8)));
    fp_scale = ((double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c8))));
    fp_acc = (double)(int16_t)(step_cnt);
    fp_acc = ((double)(int16_t)(step_cnt) - (double)(int16_t)(limit_val));
    fp_acc = (fp_acc / fp_scale);
    tmp_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(tmp_val);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(limit_val);
    acc = rom_fpu_check_exception(1U, 0U);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = step125_fpu_scale(0U, 0U, 0U, 0U, 0U);
    attr_val = (uint16_t)(acc);
    flags = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x22, 0x1130U, 0x6U, 0x1U);
    acc = param_hw_table_set(cur_val, 0x3U, frame_bp - 0x1c, 0x1130U);
    return acc;
}

/* ============================================================================
 * 95BE:081E (phys 0x963FE..0x964AF, size=178B)
 * Executive command opcode 233 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_233_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = step125_dispatch(acc, status);
    cur_val = (uint16_t)(acc);
    if ((cur_val) == (0xC8U)) { goto L_08ca; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_089d; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_0891; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x8U)) == (0U)) { goto L_0891; }
    acc = (uint16_t)(0x1U);
    goto L_0893;
L_0891:;
    acc = (uint16_t)((acc) - (acc));
L_0893:;
    if ((acc) != (0x0U)) { goto L_089d; }
    acc = (uint16_t)(0x1U);
    goto L_089f;
L_089d:;
    acc = (uint16_t)((acc) - (acc));
L_089f:;
    if ((acc) != (0x0U)) { goto L_08bc; }
    acc = rom_report_instrument_error(5U, 0x110U, acc, 0U, slot_idx, status);
    goto L_08ca;
L_08bc:;
    acc = exec_cmd_235_wfm_alu_ipc_send(msg_off, msg_seg);
L_08ca:;
    return acc;
}

/* ============================================================================
 * 95BE:08D0 (phys 0x964B0..0x96648, size=409B)
 * Executive command opcode 236 handler: Waveform vector arithmetic & 80287 ALU (ipc_send)
 * ============================================================================ */
uint16_t exec_cmd_236_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)chan_idx; (void)mode_val; (void)rec_off; (void)rec_seg; (void)fp_tmp; (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + (slot_idx));
    cur_val = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_0942; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_0936; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x8U)) == (0U)) { goto L_0936; }
    acc = (uint16_t)(0x1U);
    goto L_0938;
L_0936:;
    acc = (uint16_t)((acc) - (acc));
L_0938:;
    if ((acc) != (0x0U)) { goto L_0942; }
    acc = (uint16_t)(0x1U);
    goto L_0944;
L_0942:;
    acc = (uint16_t)((acc) - (acc));
L_0944:;
    if ((acc) != (0x0U)) { goto L_094f; }
    acc = (uint16_t)(0x1U);
    goto L_0a63;
L_094f:;
    acc = param_hw_table_get(cur_val, 0xAU, frame_bp - 0xe, 0x1130U);
    acc = param_hw_table_get(cur_val, 0xBU, frame_bp - 0x12, 0x1130U);
    acc = param_hw_table_get(cur_val, 0x3U, frame_bp - 0xa, 0x1130U);
    mode_val = (uint16_t)(0x2AU);
    acc = (uint16_t)(mem_rd16(0x264BU, 0x0010U));
    chan_idx = (uint16_t)(acc);
    acc = (uint16_t)(cur_val);
    rec_seg = (uint16_t)(acc);
    fp_acc = (double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c8)));
    fp_val = ((double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c8))));
    fp_acc = (double)(int16_t)(step_cnt);
    fp_acc = ((double)(int16_t)(step_cnt) - (double)(int16_t)(limit_val));
    fp_acc = (fp_acc / fp_val);
    attr_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(attr_val);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(limit_val);
    acc = rom_fpu_check_exception(1U, 0U);
    fp_acc = (double)(int16_t)(tmp_val);
    acc = rom_fpu_check_exception(0U);
    acc = step125_fpu_scale(0U, 0U, 0U, 0U, 0U);
    rec_off = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x20, 0x1130U, 0x8U, 0x1U);
    acc = rom_ipc_recv(5U, mem_rd16(0x264BU, 0x0010U), frame_bp - 0x28, 0x1130U, 0x8U, 0x1U);
    acc = (uint16_t)(range_hi);
    flags = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0a4a; }
    acc = param_hw_table_set(cur_val, 0x3U, frame_bp - 0x22, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa))) == (0x0U)) { goto L_0a60; }
    acc = (uint16_t)(0x1BCU);
    goto L_0a57;
L_0a4a:;
    acc = (uint16_t)(0x239U);
L_0a57:;
    acc = rom_report_instrument_error(1U, acc);
L_0a60:;
    acc = (uint16_t)(flags);
L_0a63:;
    return acc;
}

/* ============================================================================
 * 95BE:0A69 (phys 0x96649..0x96703, size=187B)
 * Executive command opcode 237 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_237_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    (void)msg_off; (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = step125_dispatch(acc, status);
    cur_val = (uint16_t)(acc);
    if ((cur_val) != (0xC8U)) { goto L_0a99; }
    goto L_0b1e;
L_0a99:;
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_0aeb; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_0adf; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x8U)) == (0U)) { goto L_0adf; }
    acc = (uint16_t)(0x1U);
    goto L_0ae1;
L_0adf:;
    acc = (uint16_t)((acc) - (acc));
L_0ae1:;
    if ((acc) != (0x0U)) { goto L_0aeb; }
    acc = (uint16_t)(0x1U);
    goto L_0aed;
L_0aeb:;
    acc = (uint16_t)((acc) - (acc));
L_0aed:;
    if ((acc) != (0x0U)) { goto L_0b0a; }
    acc = rom_report_instrument_error(5U, 0x110U, acc, 0U, slot_idx, status);
    goto L_0b1e;
L_0b0a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(0x1U));
    acc = exec_cmd_236_wfm_alu_ipc_send(dst_reg, msg_seg);
L_0b1e:;
    return acc;
}

/* ============================================================================
 * 95BE:0B24 (phys 0x96704..0x96850, size=333B)
 * Executive command opcode 240 handler: Waveform vector arithmetic & 80287 ALU (ipc_send)
 * ============================================================================ */
uint16_t exec_cmd_240_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)chan_idx; (void)rec_off; (void)rec_seg; (void)status; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((acc) + (slot_idx));
    flags = (uint16_t)(acc);
    acc = param_vertical_cfg_get(flags, 0xAU, frame_bp - 0x10, 0x1130U);
    acc = param_hw_table_get(flags, 0xCU, frame_bp - 0x18, 0x1130U);
    acc = param_hw_table_get(flags, 0xDU, frame_bp - 0x1c, 0x1130U);
    fp_acc = (double)(int16_t)(step_cnt);
    cmp_lhs = (((double)(int16_t)(step_cnt)) < (fp_val)) ? 0U : ((((double)(int16_t)(step_cnt)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0bb0; }
    acc = rom_report_instrument_error(5U, 0x138BU, acc, 0U, slot_idx, cur_val);
    fp_acc = (double)(int16_t)(step_cnt);
    goto L_0bd9;
L_0bb0:;
    fp_acc = (double)(int16_t)(attr_val);
    cmp_lhs = (((double)(int16_t)(attr_val)) < (fp_val)) ? 0U : ((((double)(int16_t)(attr_val)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0bdd; }
    acc = rom_report_instrument_error(5U, 0x138BU, acc, 0U, slot_idx, cur_val);
    fp_acc = (double)(int16_t)(attr_val);
L_0bd9:;
    fp_val = (fp_acc);
L_0bdd:;
    chan_idx = (uint16_t)(0x25U);
    acc = (uint16_t)(flags);
    rec_seg = (uint16_t)(acc);
    fp_acc = (double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35ce)));
    fp_scale = ((double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35ce))));
    fp_acc = (double)(int16_t)(attr_val);
    fp_acc = ((double)(int16_t)(attr_val) - (double)(int16_t)(step_cnt));
    fp_acc = (fp_acc / fp_scale);
    limit_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(limit_val);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(step_cnt);
    acc = rom_fpu_check_exception(1U, 0U);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = step125_fpu_scale(0U, 0U, 0U, 0U, 0U);
    status = (uint16_t)(acc);
    rec_off = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x24, 0x1130U, 0x6U, 0x1U);
    if ((tmp_val) != (0x0U)) { goto L_0c57; }
    acc = (uint16_t)(0x4U);
    goto L_0c5f;
L_0c57:;
    acc = (uint16_t)(0x5U);
L_0c5f:;
    acc = param_hw_table_set(flags, acc, 0U, 0U);
    return acc;
}

/* ============================================================================
 * 95BE:0C71 (phys 0x96851..0x96902, size=178B)
 * Executive command opcode 238 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_238_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = step125_dispatch(acc, status);
    cur_val = (uint16_t)(acc);
    if ((cur_val) == (0xC8U)) { goto L_0d1d; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_0cf0; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_0ce4; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x20U)) == (0U)) { goto L_0ce4; }
    acc = (uint16_t)(0x1U);
    goto L_0ce6;
L_0ce4:;
    acc = (uint16_t)((acc) - (acc));
L_0ce6:;
    if ((acc) != (0x0U)) { goto L_0cf0; }
    acc = (uint16_t)(0x1U);
    goto L_0cf2;
L_0cf0:;
    acc = (uint16_t)((acc) - (acc));
L_0cf2:;
    if ((acc) != (0x0U)) { goto L_0d0f; }
    acc = rom_report_instrument_error(5U, 0x110U, acc, 0U, slot_idx, status);
    goto L_0d1d;
L_0d0f:;
    acc = exec_cmd_240_wfm_alu_ipc_send(msg_off, msg_seg);
L_0d1d:;
    return acc;
}

/* ============================================================================
 * 95BE:0D23 (phys 0x96903..0x96AEC, size=490B)
 * Executive command opcode 241 handler: Waveform vector arithmetic & 80287 ALU (ipc_send)
 * ============================================================================ */
uint16_t exec_cmd_241_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)chan_idx; (void)mode_val; (void)range_hi; (void)range_lo; (void)rec_seg; (void)fp_tmp; (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + (slot_idx));
    cur_val = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_0d95; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_0d89; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x20U)) == (0U)) { goto L_0d89; }
    acc = (uint16_t)(0x1U);
    goto L_0d8b;
L_0d89:;
    acc = (uint16_t)((acc) - (acc));
L_0d8b:;
    if ((acc) != (0x0U)) { goto L_0d95; }
    acc = (uint16_t)(0x1U);
    goto L_0d97;
L_0d95:;
    acc = (uint16_t)((acc) - (acc));
L_0d97:;
    if ((acc) != (0x0U)) { goto L_0da2; }
    acc = (uint16_t)(0x1U);
    goto L_0f07;
L_0da2:;
    acc = param_hw_table_get(cur_val, 0xCU, frame_bp - 0x16, 0x1130U);
    acc = param_hw_table_get(cur_val, 0xDU, frame_bp - 0x1a, 0x1130U);
    acc = param_hw_table_get(cur_val, 0x4U, frame_bp - 0xa, 0x1130U);
    acc = param_hw_table_get(cur_val, 0x5U, frame_bp - 0xe, 0x1130U);
    fp_acc = (double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35ce)));
    fp_val = ((double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35ce))));
    fp_acc = (double)(int16_t)(flags);
    fp_acc = ((double)(int16_t)(flags) - (double)(int16_t)(attr_val));
    fp_acc = (fp_acc / fp_val);
    step_cnt = (uint16_t)(int16_t)(fp_acc);
    range_hi = (uint16_t)(0x26U);
    acc = (uint16_t)(mem_rd16(0x264BU, 0x0010U));
    range_lo = (uint16_t)(acc);
    acc = (uint16_t)(cur_val);
    mode_val = (uint16_t)(acc);
    fp_acc = (double)(int16_t)(step_cnt);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(attr_val);
    acc = rom_fpu_check_exception(1U, 0U);
    fp_acc = (double)(int16_t)(tmp_val);
    acc = rom_fpu_check_exception(0U);
    acc = step125_fpu_scale(0U, 0U, 0U, 0U, 0U);
    rec_seg = (uint16_t)(acc);
    fp_acc = (double)(int16_t)(step_cnt);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(attr_val);
    acc = rom_fpu_check_exception(1U, 0U);
    fp_acc = (double)(int16_t)(limit_val);
    acc = rom_fpu_check_exception(0U);
    acc = step125_fpu_scale(0U, 0U, 0U, 0U, 0U);
    chan_idx = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x26, 0x1130U, 0xAU, 0x1U);
    acc = rom_ipc_recv(5U, mem_rd16(0x264BU, 0x0010U), frame_bp - 0x30, 0x1130U, 0xAU, 0x1U);
    acc = (uint16_t)(cfg_word);
    rec_off = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0eee; }
    acc = param_hw_table_set(cur_val, 0x4U, frame_bp - 0x28, 0x1130U);
    acc = param_hw_table_set(cur_val, 0x5U, frame_bp - 0x2a, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa))) == (0x0U)) { goto L_0f04; }
    acc = (uint16_t)(0x1BFU);
    goto L_0efb;
L_0eee:;
    acc = (uint16_t)(0x231U);
L_0efb:;
    acc = rom_report_instrument_error(1U, acc);
L_0f04:;
    acc = (uint16_t)(rec_off);
L_0f07:;
    return acc;
}

/* ============================================================================
 * 95BE:0F0D (phys 0x96AED..0x96BA7, size=187B)
 * Executive command opcode 242 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_242_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    (void)msg_off; (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = step125_dispatch(acc, status);
    cur_val = (uint16_t)(acc);
    if ((cur_val) != (0xC8U)) { goto L_0f3d; }
    goto L_0fc2;
L_0f3d:;
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_0f8f; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_0f83; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x20U)) == (0U)) { goto L_0f83; }
    acc = (uint16_t)(0x1U);
    goto L_0f85;
L_0f83:;
    acc = (uint16_t)((acc) - (acc));
L_0f85:;
    if ((acc) != (0x0U)) { goto L_0f8f; }
    acc = (uint16_t)(0x1U);
    goto L_0f91;
L_0f8f:;
    acc = (uint16_t)((acc) - (acc));
L_0f91:;
    if ((acc) != (0x0U)) { goto L_0fae; }
    acc = rom_report_instrument_error(5U, 0x110U, acc, 0U, slot_idx, status);
    goto L_0fc2;
L_0fae:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(0x1U));
    acc = exec_cmd_241_wfm_alu_ipc_send(dst_reg, msg_seg);
L_0fc2:;
    return acc;
}

/* ============================================================================
 * 95BE:0FC8 (phys 0x96BA8..0x96C8C, size=229B)
 * Executive command opcode 358 handler: Waveform vector arithmetic & 80287 ALU (ipc_send)
 * ============================================================================ */
uint16_t exec_cmd_358_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg; (void)attr_val; (void)limit_val; (void)step_cnt; (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + (slot_idx));
    cur_val = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_1019; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x20U)) == (0U)) { goto L_1019; }
    acc = (uint16_t)(0x1U);
    goto L_101b;
L_1019:;
    acc = (uint16_t)((acc) - (acc));
L_101b:;
    if ((acc) != (0x0U)) { goto L_1026; }
    acc = (uint16_t)(0x1U);
    goto L_10a7;
L_1026:;
    attr_val = (uint16_t)(0x26U);
    acc = (uint16_t)(mem_rd16(0x264BU, 0x0010U));
    step_cnt = (uint16_t)(acc);
    acc = (uint16_t)(cur_val);
    limit_val = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x12, 0x1130U, 0xAU, 0x1U);
    acc = rom_ipc_recv(5U, mem_rd16(0x264BU, 0x0010U), frame_bp - 0x1c, 0x1130U, 0xAU, 0x1U);
    acc = (uint16_t)(flags);
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_108e; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa))) == (0x0U)) { goto L_10a4; }
    acc = (uint16_t)(0x1D2U);
    goto L_109b;
L_108e:;
    acc = (uint16_t)(0x231U);
L_109b:;
    acc = rom_report_instrument_error(1U, acc);
L_10a4:;
    acc = (uint16_t)(tmp_val);
L_10a7:;
    return acc;
}

/* ============================================================================
 * 95BE:10AD (phys 0x96C8D..0x96D23, size=151B)
 * Executive command opcode 359 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_359_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    (void)msg_off; (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = step125_dispatch(acc, status);
    cur_val = (uint16_t)(acc);
    if ((cur_val) == (0xC8U)) { goto L_113e; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_110b; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x20U)) == (0U)) { goto L_110b; }
    acc = (uint16_t)(0x1U);
    goto L_110d;
L_110b:;
    acc = (uint16_t)((acc) - (acc));
L_110d:;
    if ((acc) != (0x0U)) { goto L_112a; }
    acc = rom_report_instrument_error(5U, 0x110U, acc, 0U, slot_idx, status);
    goto L_113e;
L_112a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(0x1U));
    acc = exec_cmd_358_wfm_alu_ipc_send(dst_reg, msg_seg);
L_113e:;
    return acc;
}

/* ============================================================================
 * 95BE:1144 (phys 0x96D24..0x96E4F, size=300B)
 * Executive command opcode 230 handler: Waveform vector arithmetic & 80287 ALU (ipc_send)
 * ============================================================================ */
uint16_t exec_cmd_230_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)flags; (void)rec_off; (void)rec_seg; (void)tmp_val; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + (slot_idx));
    cur_val = (uint16_t)(acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    acc = param_hw_table_get(cur_val, 0x8U, frame_bp - 0x10, 0x1130U);
    acc = param_hw_table_get(cur_val, 0x9U, frame_bp - 0x14, 0x1130U);
    fp_acc = (double)(int16_t)(step_cnt);
    cmp_lhs = (((double)(int16_t)(step_cnt)) < (fp_val)) ? 0U : ((((double)(int16_t)(step_cnt)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_11bf; }
    acc = rom_report_instrument_error(5U, 0x138AU, acc, 0U, slot_idx, status);
    fp_acc = (double)(int16_t)(step_cnt);
    goto L_11e8;
L_11bf:;
    fp_acc = (double)(int16_t)(attr_val);
    cmp_lhs = (((double)(int16_t)(attr_val)) < (fp_val)) ? 0U : ((((double)(int16_t)(attr_val)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_11ec; }
    acc = rom_report_instrument_error(5U, 0x138AU, acc, 0U, slot_idx, status);
    fp_acc = (double)(int16_t)(attr_val);
L_11e8:;
    fp_val = (fp_acc);
L_11ec:;
    rec_seg = (uint16_t)(0x23U);
    acc = (uint16_t)(cur_val);
    rec_off = (uint16_t)(acc);
    fp_acc = (double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c8)));
    fp_scale = ((double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c8))));
    fp_acc = (double)(int16_t)(attr_val);
    fp_acc = ((double)(int16_t)(attr_val) - (double)(int16_t)(step_cnt));
    fp_acc = (fp_acc / fp_scale);
    limit_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(limit_val);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(step_cnt);
    acc = rom_fpu_check_exception(1U, 0U);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = step125_fpu_scale(0U, 0U, 0U, 0U, 0U);
    tmp_val = (uint16_t)(acc);
    flags = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x1a, 0x1130U, 0x6U, 0x1U);
    acc = param_hw_table_set(cur_val, 0x2U, frame_bp - 8, 0x1130U);
    return acc;
}

/* ============================================================================
 * 95BE:1270 (phys 0x96E50..0x96ECB, size=124B)
 * Executive command opcode 228 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_228_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = step125_dispatch(acc, status);
    cur_val = (uint16_t)(acc);
    if ((cur_val) == (0xC8U)) { goto L_12e6; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x200U)) == (0U)) { goto L_12b9; }
    acc = (uint16_t)(0x1U);
    goto L_12bb;
L_12b9:;
    acc = (uint16_t)((acc) - (acc));
L_12bb:;
    if ((acc) != (0x0U)) { goto L_12d8; }
    acc = rom_report_instrument_error(5U, 0x110U, acc, 0U, slot_idx, status);
    goto L_12e6;
L_12d8:;
    acc = exec_cmd_230_wfm_alu_ipc_send(msg_off, msg_seg);
L_12e6:;
    return acc;
}

/* ============================================================================
 * 95BE:12EC (phys 0x96ECC..0x97005, size=314B)
 * Executive command opcode 231 handler: Waveform vector arithmetic & 80287 ALU (ipc_send)
 * ============================================================================ */
uint16_t exec_cmd_231_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)chan_idx; (void)mode_val; (void)rec_off; (void)rec_seg; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + (slot_idx));
    cur_val = (uint16_t)(acc);
    acc = param_hw_table_get(cur_val, 0x8U, frame_bp - 0xe, 0x1130U);
    acc = param_hw_table_get(cur_val, 0x9U, frame_bp - 0x12, 0x1130U);
    acc = param_hw_table_get(cur_val, 0x2U, frame_bp - 0xa, 0x1130U);
    mode_val = (uint16_t)(0x24U);
    acc = (uint16_t)(mem_rd16(0x264BU, 0x0010U));
    chan_idx = (uint16_t)(acc);
    acc = (uint16_t)(cur_val);
    rec_seg = (uint16_t)(acc);
    fp_acc = (double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c8)));
    fp_val = ((double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c8))));
    fp_acc = (double)(int16_t)(step_cnt);
    fp_acc = ((double)(int16_t)(step_cnt) - (double)(int16_t)(limit_val));
    fp_acc = (fp_acc / fp_val);
    attr_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(attr_val);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(limit_val);
    acc = rom_fpu_check_exception(1U, 0U);
    fp_acc = (double)(int16_t)(tmp_val);
    acc = rom_fpu_check_exception(0U);
    acc = step125_fpu_scale(0U, 0U, 0U, 0U, 0U);
    rec_off = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x20, 0x1130U, 0x8U, 0x1U);
    acc = rom_ipc_recv(5U, mem_rd16(0x264BU, 0x0010U), frame_bp - 0x28, 0x1130U, 0x8U, 0x1U);
    acc = (uint16_t)(range_hi);
    flags = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_1407; }
    acc = param_hw_table_set(cur_val, 0x2U, frame_bp - 0x22, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa))) == (0x0U)) { goto L_141d; }
    acc = (uint16_t)(0x1BBU);
    goto L_1414;
L_1407:;
    acc = (uint16_t)(0x22EU);
L_1414:;
    acc = rom_report_instrument_error(1U, acc);
L_141d:;
    acc = (uint16_t)(flags);
    return acc;
}

/* ============================================================================
 * 95BE:1426 (phys 0x97006..0x97087, size=130B)
 * Executive command opcode 232 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_232_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    (void)msg_off; (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = step125_dispatch(acc, status);
    cur_val = (uint16_t)(acc);
    if ((cur_val) == (0xC8U)) { goto L_14a2; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x200U)) == (0U)) { goto L_146f; }
    acc = (uint16_t)(0x1U);
    goto L_1471;
L_146f:;
    acc = (uint16_t)((acc) - (acc));
L_1471:;
    if ((acc) != (0x0U)) { goto L_148e; }
    acc = rom_report_instrument_error(5U, 0x110U, acc, 0U, slot_idx, status);
    goto L_14a2;
L_148e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(0x1U));
    acc = exec_cmd_231_wfm_alu_ipc_send(dst_reg, msg_seg);
L_14a2:;
    return acc;
}

/* ============================================================================
 * 95BE:14A8 (phys 0x97088..0x971F9, size=370B)
 * Executive command opcode 245 handler: Waveform vector arithmetic & 80287 ALU (ipc_send)
 * ============================================================================ */
uint16_t exec_cmd_245_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)attr_val; (void)chan_idx; (void)flags; (void)rec_off; (void)rec_seg; (void)tmp_val; (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + (slot_idx));
    cur_val = (uint16_t)(acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    step_cnt = (uint16_t)(int16_t)(mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    fp_acc = 0.0;
    tmp_val = (uint16_t)(int16_t)(0.0);
    if ((limit_val) != (0xFFFFU)) { goto L_14f8; }
    if ((step_cnt) != (0xFFF1U)) { goto L_14f8; }
    flags = (uint16_t)(0x0U);
L_14f0:;
    attr_val = (uint16_t)(0x0U);
    goto L_158d;
L_14f8:;
    if ((limit_val) != (0xFFFFU)) { goto L_1510; }
    if ((step_cnt) != (0xFFFFU)) { goto L_1510; }
    flags = (uint16_t)(0xFFFFU);
    attr_val = (uint16_t)(0xFFFFU);
    goto L_158d;
L_1510:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x12))) != (0xFFFFU)) { goto L_1526; }
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x10))) != (0xFFFAU)) { goto L_1526; }
    flags = (uint16_t)(0x1U);
    goto L_14f0;
L_1526:;
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0x95BEU, (uint16_t)(0x35d0))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0x95BEU, (uint16_t)(0x35d0))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_1559; }
    flags = (uint16_t)(0xC6C0U);
    attr_val = (uint16_t)(0x2DU);
L_1541:;
    acc = rom_report_instrument_error(5U, 0x13B8U, acc, 0U, slot_idx, status);
    goto L_158d;
L_1559:;
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0x95BEU, (uint16_t)(0x35d8))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0x95BEU, (uint16_t)(0x35d8))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_1576; }
    flags = (uint16_t)(0x5D40U);
    attr_val = (uint16_t)(0xC6U);
    goto L_1541;
L_1576:;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = step125_fpu_scale_3(0U, 0U, 0U, 0U);
    flags = (uint16_t)(acc);
    attr_val = (uint16_t)(data_reg);
L_158d:;
    chan_idx = (uint16_t)(0x2FU);
    acc = (uint16_t)(mem_rd16(0x264BU, 0x0010U));
    rec_seg = (uint16_t)(acc);
    acc = (uint16_t)(cur_val);
    rec_off = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x20, 0x1130U, 0xAU, 0x1U);
    acc = rom_ipc_recv(5U, mem_rd16(0x264BU, 0x0010U), frame_bp - 0x2e, 0x1130U, 0xEU, 0x1U);
    acc = (uint16_t)(range_lo);
    acc = (uint16_t)((acc) | (mode_val));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_15f3; }
    acc = param_vertical_cfg_set(cur_val, 0x5U, frame_bp - 0x28, 0x1130U);
L_15f3:;
    if ((range_hi) != (0x0U)) { goto L_1614; }
    acc = rom_sub_E29D_0000(7U, 0x22FU, acc, acc, slot_idx, status, 0U, 0xF000U);
L_1614:;
    return acc;
}

/* ============================================================================
 * 95BE:161A (phys 0x971FA..0x9722E, size=53B)
 * Executive command opcode 243 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_243_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = step125_dispatch(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    if ((status) == (0xC8U)) { goto L_1649; }
    acc = exec_cmd_245_wfm_alu_ipc_send(msg_off, msg_seg);
L_1649:;
    return acc;
}

/* ============================================================================
 * 95BE:164F (phys 0x9722F..0x9738D, size=351B)
 * Executive command opcode 246 handler: Waveform vector arithmetic & 80287 ALU (ipc_send)
 * ============================================================================ */
uint16_t exec_cmd_246_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t err_code = 0U;
    uint16_t limit_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg; (void)attr_val; (void)chan_idx; (void)rec_off; (void)rec_seg; (void)tmp_val;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + (slot_idx));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    limit_val = (uint16_t)(acc);
    acc = param_vertical_cfg_get(cur_val, 0x6U, frame_bp - 0x12, 0x1130U);
    chan_idx = (uint16_t)(0x30U);
    acc = (uint16_t)(mem_rd16(0x264BU, 0x0010U));
    rec_seg = (uint16_t)(acc);
    acc = (uint16_t)(cur_val);
    rec_off = (uint16_t)(acc);
    acc = (uint16_t)(limit_val);
    attr_val = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_16bc; }
    acc = param_inst_master_get(0U, 0x1CU, frame_bp - 0xe, 0x1130U);
L_16bc:;
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x18, 0x1130U, 0xEU, 0x1U);
    acc = rom_ipc_recv(5U, mem_rd16(0x264BU, 0x0010U), frame_bp - 0x26, 0x1130U, 0xEU, 0x1U);
    if ((err_code) == (0x0U)) { goto L_173f; }
    if ((limit_val) == (0x0U)) { goto L_172b; }
    acc = param_inst_master_set(0U, 0x1CU, frame_bp - 0x1c, 0x1130U);
    acc = (uint16_t)(cur_val);
    tmp_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa))) == (0x0U)) { goto L_176f; }
    acc = (uint16_t)(0x1BEU);
    goto L_1766;
L_172b:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa))) == (0x0U)) { goto L_176f; }
    acc = (uint16_t)(0x1BDU);
    goto L_1766;
L_173f:;
    if ((limit_val) == (0x0U)) { goto L_1759; }
    tmp_val = (uint16_t)(0xC8U);
    acc = (uint16_t)(0x23AU);
    goto L_1766;
L_1759:;
    acc = (uint16_t)(0x232U);
L_1766:;
    acc = rom_report_instrument_error(1U, acc);
L_176f:;
    if ((limit_val) == (0x0U)) { goto L_1789; }
    acc = param_inst_master_set(0U, 0x1DU, frame_bp - 8, 0x1130U);
L_1789:;
    acc = (uint16_t)(range_hi);
    acc = (uint16_t)((acc) | (range_lo));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_17a5; }
    acc = param_vertical_cfg_set(cur_val, 0x5U, frame_bp - 0x20, 0x1130U);
L_17a5:;
    acc = (uint16_t)(limit_val);
    return acc;
}

/* ============================================================================
 * 95BE:17AE (phys 0x9738E..0x973AB, size=30B)
 * Executive command opcode 312 handler: Waveform vector arithmetic & 80287 ALU (get_state)
 * ============================================================================ */
uint16_t exec_cmd_312_wfm_alu_get_state(void)
{
    uint16_t acc = 0U;
    acc = rom_report_instrument_error(5U, 0x9DU, acc, 0U, acc, 0xFFFFU);
    return acc;
}

/* ============================================================================
 * 95BE:17CC (phys 0x973AC..0x9741E, size=115B)
 * Executive command opcode 247 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_247_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    (void)msg_off;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = step125_dispatch(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    if ((status) == (0xC8U)) { goto L_1839; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) != (0x0U)) { goto L_1825; }
    acc = param_inst_master_get(0U, 0x1DU, frame_bp - 2, 0x1130U);
    if ((status) != (0xC8U)) { goto L_1825; }
    acc = rom_report_instrument_error(5U, 0xECU, acc, acc, acc, 0U);
    goto L_1839;
L_1825:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(0x1U));
    acc = exec_cmd_246_wfm_alu_ipc_send(dst_reg, msg_seg);
L_1839:;
    return acc;
}

/* ============================================================================
 * 95BE:183F (phys 0x9741F..0x97523, size=261B)
 * Waveform vector arithmetic & 80287 ALU: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_alu_fpu_scale_2(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)attr_val; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + (slot_idx));
    cur_val = (uint16_t)(acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    acc = param_hw_table_get(cur_val, 0x1CU, frame_bp - 0xe, 0x1130U);
    acc = param_hw_table_get(cur_val, 0x1DU, frame_bp - 0x12, 0x1130U);
    fp_acc = (double)(int16_t)(limit_val);
    cmp_lhs = (((double)(int16_t)(limit_val)) < (fp_val)) ? 0U : ((((double)(int16_t)(limit_val)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_18ba; }
    acc = rom_report_instrument_error(5U, 0x138FU, acc, 0U, slot_idx, status);
    fp_acc = (double)(int16_t)(limit_val);
    goto L_18e3;
L_18ba:;
    fp_acc = (double)(int16_t)(step_cnt);
    cmp_lhs = (((double)(int16_t)(step_cnt)) < (fp_val)) ? 0U : ((((double)(int16_t)(step_cnt)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_18e7; }
    acc = rom_report_instrument_error(5U, 0x138FU, acc, 0U, slot_idx, status);
    fp_acc = (double)(int16_t)(step_cnt);
L_18e3:;
    fp_val = (fp_acc);
L_18e7:;
    fp_acc = (double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c8)));
    fp_scale = ((double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c8))));
    fp_acc = (double)(int16_t)(step_cnt);
    fp_acc = ((double)(int16_t)(step_cnt) - (double)(int16_t)(limit_val));
    fp_acc = (fp_acc / fp_scale);
    tmp_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(tmp_val);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(limit_val);
    acc = rom_fpu_check_exception(1U, 0U);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = step125_fpu_scale(0U, 0U, 0U, 0U, 0U);
    attr_val = (uint16_t)(acc);
    acc = param_vertical_cfg_set(cur_val, 0xBU, frame_bp - 0x1c, 0x1130U);
    return acc;
}

/* ============================================================================
 * 95BE:1944 (phys 0x97524..0x9759F, size=124B)
 * Executive command opcode 209 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_209_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = step125_dispatch(acc, status);
    cur_val = (uint16_t)(acc);
    if ((cur_val) == (0xC8U)) { goto L_19ba; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x2000U)) == (0U)) { goto L_198d; }
    acc = (uint16_t)(0x1U);
    goto L_198f;
L_198d:;
    acc = (uint16_t)((acc) - (acc));
L_198f:;
    if ((acc) != (0x0U)) { goto L_19ac; }
    acc = rom_report_instrument_error(5U, 0x110U, acc, 0U, slot_idx, status);
    goto L_19ba;
L_19ac:;
    acc = wfm_alu_fpu_scale_2(msg_off, msg_seg);
L_19ba:;
    return acc;
}

/* ============================================================================
 * 95BE:19C0 (phys 0x975A0..0x976A4, size=261B)
 * Waveform vector arithmetic & 80287 ALU: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_alu_fpu_scale_3(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)attr_val; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + (slot_idx));
    cur_val = (uint16_t)(acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    acc = param_hw_table_get(cur_val, 0x16U, frame_bp - 0xe, 0x1130U);
    acc = param_hw_table_get(cur_val, 0x17U, frame_bp - 0x12, 0x1130U);
    fp_acc = (double)(int16_t)(limit_val);
    cmp_lhs = (((double)(int16_t)(limit_val)) < (fp_val)) ? 0U : ((((double)(int16_t)(limit_val)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_1a3b; }
    acc = rom_report_instrument_error(5U, 0x13B6U, acc, 0U, slot_idx, status);
    fp_acc = (double)(int16_t)(limit_val);
    goto L_1a64;
L_1a3b:;
    fp_acc = (double)(int16_t)(step_cnt);
    cmp_lhs = (((double)(int16_t)(step_cnt)) < (fp_val)) ? 0U : ((((double)(int16_t)(step_cnt)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_1a68; }
    acc = rom_report_instrument_error(5U, 0x13B6U, acc, 0U, slot_idx, status);
    fp_acc = (double)(int16_t)(step_cnt);
L_1a64:;
    fp_val = (fp_acc);
L_1a68:;
    fp_acc = (double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c8)));
    fp_scale = ((double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c8))));
    fp_acc = (double)(int16_t)(step_cnt);
    fp_acc = ((double)(int16_t)(step_cnt) - (double)(int16_t)(limit_val));
    fp_acc = (fp_acc / fp_scale);
    tmp_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(tmp_val);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(limit_val);
    acc = rom_fpu_check_exception(1U, 0U);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = step125_fpu_scale(0U, 0U, 0U, 0U, 0U);
    attr_val = (uint16_t)(acc);
    acc = param_vertical_cfg_set(cur_val, 0x10U, frame_bp - 0x1c, 0x1130U);
    return acc;
}

/* ============================================================================
 * 95BE:1AC5 (phys 0x976A5..0x97746, size=162B)
 * Executive command opcode 211 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_211_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = step125_dispatch(acc, status);
    cur_val = (uint16_t)(acc);
    if ((cur_val) == (0xC8U)) { goto L_1b61; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_1b0e; }
    acc = (uint16_t)(0x1U);
    goto L_1b10;
L_1b0e:;
    acc = (uint16_t)((acc) - (acc));
L_1b10:;
    if ((acc) != (0x0U)) { goto L_1b34; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x4U)) == (0U)) { goto L_1b34; }
    acc = (uint16_t)(0x1U);
    goto L_1b36;
L_1b34:;
    acc = (uint16_t)((acc) - (acc));
L_1b36:;
    if ((acc) != (0x0U)) { goto L_1b53; }
    acc = rom_report_instrument_error(5U, 0x110U, acc, 0U, slot_idx, status);
    goto L_1b61;
L_1b53:;
    acc = wfm_alu_fpu_scale_3(msg_off, msg_seg);
L_1b61:;
    return acc;
}

/* ============================================================================
 * 95BE:1B67 (phys 0x97747..0x9784B, size=261B)
 * Waveform vector arithmetic & 80287 ALU: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_alu_fpu_scale_4(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)attr_val; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + (slot_idx));
    cur_val = (uint16_t)(acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    acc = param_hw_table_get(cur_val, 0x12U, frame_bp - 0xe, 0x1130U);
    acc = param_hw_table_get(cur_val, 0x13U, frame_bp - 0x12, 0x1130U);
    fp_acc = (double)(int16_t)(limit_val);
    cmp_lhs = (((double)(int16_t)(limit_val)) < (fp_val)) ? 0U : ((((double)(int16_t)(limit_val)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_1be2; }
    acc = rom_report_instrument_error(5U, 0x13B4U, acc, 0U, slot_idx, status);
    fp_acc = (double)(int16_t)(limit_val);
    goto L_1c0b;
L_1be2:;
    fp_acc = (double)(int16_t)(step_cnt);
    cmp_lhs = (((double)(int16_t)(step_cnt)) < (fp_val)) ? 0U : ((((double)(int16_t)(step_cnt)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_1c0f; }
    acc = rom_report_instrument_error(5U, 0x13B4U, acc, 0U, slot_idx, status);
    fp_acc = (double)(int16_t)(step_cnt);
L_1c0b:;
    fp_val = (fp_acc);
L_1c0f:;
    fp_acc = (double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c8)));
    fp_scale = ((double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c8))));
    fp_acc = (double)(int16_t)(step_cnt);
    fp_acc = ((double)(int16_t)(step_cnt) - (double)(int16_t)(limit_val));
    fp_acc = (fp_acc / fp_scale);
    tmp_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(tmp_val);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(limit_val);
    acc = rom_fpu_check_exception(1U, 0U);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = step125_fpu_scale(0U, 0U, 0U, 0U, 0U);
    attr_val = (uint16_t)(acc);
    acc = param_vertical_cfg_set(cur_val, 0x11U, frame_bp - 0x1c, 0x1130U);
    return acc;
}

/* ============================================================================
 * 95BE:1C6C (phys 0x9784C..0x978ED, size=162B)
 * Executive command opcode 213 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_213_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = step125_dispatch(acc, status);
    cur_val = (uint16_t)(acc);
    if ((cur_val) == (0xC8U)) { goto L_1d08; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_1cb5; }
    acc = (uint16_t)(0x1U);
    goto L_1cb7;
L_1cb5:;
    acc = (uint16_t)((acc) - (acc));
L_1cb7:;
    if ((acc) != (0x0U)) { goto L_1cdb; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x4U)) == (0U)) { goto L_1cdb; }
    acc = (uint16_t)(0x1U);
    goto L_1cdd;
L_1cdb:;
    acc = (uint16_t)((acc) - (acc));
L_1cdd:;
    if ((acc) != (0x0U)) { goto L_1cfa; }
    acc = rom_report_instrument_error(5U, 0x110U, acc, 0U, slot_idx, status);
    goto L_1d08;
L_1cfa:;
    acc = wfm_alu_fpu_scale_4(msg_off, msg_seg);
L_1d08:;
    return acc;
}

/* ============================================================================
 * 95BE:1D0E (phys 0x978EE..0x9797F, size=146B)
 * Executive command opcode 250 handler: Waveform vector arithmetic & 80287 ALU (fpu_calc)
 * ============================================================================ */
uint16_t exec_cmd_250_wfm_alu_fpu_calc(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + (slot_idx));
    cur_val = (uint16_t)(acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    tmp_val = (uint16_t)(acc);
    if ((int16_t)(tmp_val) >= (int16_t)(0x1U)) { goto L_1d65; }
    acc = rom_report_instrument_error(5U, 0x13AFU, acc, 0U, slot_idx, status);
    tmp_val = (uint16_t)(0x1U);
    goto L_1d86;
L_1d65:;
    if ((int16_t)(tmp_val) <= (int16_t)(0x7U)) { goto L_1d86; }
    acc = rom_report_instrument_error(5U, 0x13AFU, acc, 0U, slot_idx, status);
    tmp_val = (uint16_t)(0x7U);
L_1d86:;
    acc = param_vertical_cfg_set(cur_val, 0x6U, frame_bp - 8, 0x1130U);
    return acc;
}

/* ============================================================================
 * 95BE:1DA0 (phys 0x97980..0x979B4, size=53B)
 * Executive command opcode 248 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_248_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = step125_dispatch(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    if ((status) == (0xC8U)) { goto L_1dcf; }
    acc = exec_cmd_250_wfm_alu_fpu_calc(msg_off, msg_seg);
L_1dcf:;
    return acc;
}

/* ============================================================================
 * 95BE:1DD5 (phys 0x979B5..0x97C2F, size=635B)
 * Waveform vector arithmetic & 80287 ALU: dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_alu_dispatch(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)wfm_id; (void)buf_off; (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = step125_dispatch(acc, status);
    cur_val = (uint16_t)(acc);
    if ((cur_val) != (0xC8U)) { goto L_1e08; }
L_1e02:;
    acc = (uint16_t)(0x1U);
    goto L_204a;
L_1e08:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((uint16_t)(acc) <= (uint16_t)(0x5U)) { goto L_1e16; }
    goto L_1ffd;
L_1e16:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_1e5c;
    case 1U: goto L_1e7a;
    case 2U: goto L_1ec6;
    case 3U: goto L_1e2b;
    case 4U: goto L_1f57;
    case 5U: goto L_1f0e;
    default: break;
    }
L_1e2b:;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) & (0xC00U));
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(0xC00U);
L_1e47:;
    if ((cmp_lhs) != (cmp_rhs)) { goto L_1e76; }
L_1e49:;
    acc = (uint16_t)(0x1U);
L_1e4c:;
    if ((acc) == (0x0U)) { goto L_1e54; }
    goto L_2002;
L_1e54:;
    cur_val = (uint16_t)(0xC8U);
    goto L_2002;
L_1e5c:;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x200U)) != (0U)) { goto L_1e49; }
L_1e76:;
    acc = (uint16_t)((acc) - (acc));
    goto L_1e4c;
L_1e7a:;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_1e76; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_1f0a; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x20U)) == (0U)) { goto L_1f0a; }
L_1ebe:;
    acc = (uint16_t)(0x1U);
L_1ec1:;
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(0x0U);
    goto L_1e47;
L_1ec6:;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_1e76; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_1f0a; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x8U)) != (0U)) { goto L_1ebe; }
L_1f0a:;
    acc = (uint16_t)((acc) - (acc));
    goto L_1ec1;
L_1f0e:;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_1f42; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x20U)) == (0U)) { goto L_1f42; }
    acc = (uint16_t)(0x1U);
    goto L_1f44;
L_1f42:;
    acc = (uint16_t)((acc) - (acc));
L_1f44:;
    if ((acc) != (0x0U)) { goto L_1f4c; }
    goto L_1e54;
L_1f4c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(0x1U));
    goto L_2002;
L_1f57:;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) != (0U)) { goto L_1f74; }
    goto L_2002;
L_1f74:;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x20U)) == (0U)) { goto L_2002; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_1fdc; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_1fcd; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x8U)) == (0U)) { goto L_1fcd; }
    acc = (uint16_t)(0x1U);
    goto L_1fcf;
L_1fcd:;
    acc = (uint16_t)((acc) - (acc));
L_1fcf:;
    if ((acc) != (0x0U)) { goto L_1fdc; }
L_1fd4:;
    acc = rom_fatal_trap(0U);
    goto L_1f4c;
L_1fdc:;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) & (0xC00U));
    if ((acc) == (0xC00U)) { goto L_1fd4; }
    goto L_1f4c;
L_1ffd:;
    acc = rom_fatal_trap(0U);
L_2002:;
    if ((cur_val) == (0xC8U)) { goto L_202f; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_2028; }
    acc = (uint16_t)(0x1U);
    goto L_202a;
L_2028:;
    acc = (uint16_t)((acc) - (acc));
L_202a:;
    if ((acc) != (0x0U)) { goto L_2048; }
L_202f:;
    acc = rom_report_instrument_error(5U, 0x110U, acc, 0U, slot_idx, status);
    goto L_1e02;
L_2048:;
    acc = (uint16_t)((acc) - (acc));
L_204a:;
    return acc;
}

/* ============================================================================
 * 95BE:2050 (phys 0x97C30..0x97C94, size=101B)
 * Executive command opcode 257 handler: Waveform vector arithmetic & 80287 ALU (ipc_send)
 * ============================================================================ */
uint16_t exec_cmd_257_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU, ext_seg = 0x95BEU;
    (void)msg_off; (void)msg_seg; (void)cur_val; (void)slot_idx; (void)status;
    cur_val = (uint16_t)(0x2BU);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    acc = (uint16_t)((acc) + (mem_rd16(ext_seg, (uint16_t)(src_reg + 0xc))));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    status = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 6, 0x1130U, 0x6U, 0x1U);
    src_reg = (uint16_t)(0x0008U);
    ext_seg = 0x264BU;
    acc = (uint16_t)(mem_rd16(0x264BU, 0x001AU));
    if ((acc) != (mem_rd16(0x264BU, 0x0008U))) { goto L_20af; }
    acc = rom_report_instrument_error(5U, 0x1B9U, acc, acc, acc, 0U);
L_20af:;
    return acc;
}

/* ============================================================================
 * 95BE:20B5 (phys 0x97C95..0x97CBD, size=41B)
 * Executive command opcode 258 handler: Waveform vector arithmetic & 80287 ALU (get_state)
 * ============================================================================ */
uint16_t exec_cmd_258_wfm_alu_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = wfm_alu_dispatch(msg_off, msg_seg);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_20da; }
    acc = exec_cmd_257_wfm_alu_ipc_send(msg_off, msg_seg);
L_20da:;
    return acc;
}

/* ============================================================================
 * 95BE:20DE (phys 0x97CBE..0x97E99, size=476B)
 * Waveform vector arithmetic & 80287 ALU: dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_alu_dispatch_2(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    cur_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(0x1U);
L_20fd:;
    acc = (uint16_t)(status);
    if ((uint16_t)(acc) <= (uint16_t)(0x4U)) { goto L_2108; }
    goto L_229c;
L_2108:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_211b;
    case 1U: goto L_215a;
    case 2U: goto L_21df;
    case 3U: goto L_2248;
    case 4U: goto L_2295;
    default: break;
    }
L_211b:;
    if ((tmp_val) != (0x0U)) { goto L_213e; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x200U)) != (0U)) { goto L_213e; }
    goto L_22a1;
L_213e:;
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x6U));
    acc = (uint16_t)(0x2U);
L_214b:;
    acc = param_hw_table_set(cur_val, acc, 0U, 0U);
    goto L_22a1;
L_215a:;
    if ((tmp_val) != (0x0U)) { goto L_21b6; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) != (0U)) { goto L_217d; }
    goto L_22a1;
L_217d:;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_21ac; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x20U)) == (0U)) { goto L_21ac; }
    acc = (uint16_t)(0x1U);
    goto L_21ae;
L_21ac:;
    acc = (uint16_t)((acc) - (acc));
L_21ae:;
    if ((acc) == (0x0U)) { goto L_21b6; }
    goto L_22a1;
L_21b6:;
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0xCU));
    acc = param_hw_table_set(cur_val, 0x4U, acc, buf_off);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0xAU));
    acc = (uint16_t)(0x5U);
    goto L_214b;
L_21df:;
    if ((tmp_val) != (0x0U)) { goto L_2238; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) != (0U)) { goto L_2202; }
    goto L_22a1;
L_2202:;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_2231; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x8U)) == (0U)) { goto L_2231; }
    acc = (uint16_t)(0x1U);
    goto L_2233;
L_2231:;
    acc = (uint16_t)((acc) - (acc));
L_2233:;
    if ((acc) != (0x0U)) { goto L_22a1; }
L_2238:;
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x8U));
    acc = (uint16_t)(0x3U);
    goto L_214b;
L_2248:;
    if ((tmp_val) != (0x0U)) { goto L_226c; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) & (0xC00U));
    if ((acc) != (0xC00U)) { goto L_22a1; }
L_226c:;
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0xEU));
    acc = param_hw_table_set(cur_val, 0x7U, acc, buf_off);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x10U));
    acc = (uint16_t)(0x6U);
    goto L_214b;
L_2295:;
    tmp_val = (uint16_t)(0x0U);
    goto L_22a1;
L_229c:;
    acc = rom_fatal_trap(0U);
L_22a1:;
    if ((slot_idx) != (0x4U)) { goto L_22b4; }
    acc = (uint16_t)(status);
    status = (uint16_t)((status) - 1U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_22b4; }
    goto L_20fd;
L_22b4:;
    return acc;
}

/* ============================================================================
 * 95BE:22BA (phys 0x97E9A..0x97F2B, size=146B)
 * Executive command opcode 259 handler: Waveform vector arithmetic & 80287 ALU (ipc_send)
 * ============================================================================ */
uint16_t exec_cmd_259_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU, ext_seg = 0x95BEU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg; (void)cur_val; (void)limit_val; (void)slot_idx; (void)tmp_val;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_22d8; }
    if ((acc) == (0x1U)) { goto L_22df; }
    acc = rom_fatal_trap(0U);
    goto L_231d;
L_22d8:;
    limit_val = (uint16_t)(0x2CU);
    goto L_22e4;
L_22df:;
    limit_val = (uint16_t)(0x2DU);
L_22e4:;
    acc = (uint16_t)(mem_rd16(0x264BU, 0x0010U));
    tmp_val = (uint16_t)(acc);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    acc = (uint16_t)((acc) + (mem_rd16(ext_seg, (uint16_t)(src_reg + 0xc))));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    slot_idx = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x1a, 0x1130U, 0x8U, 0x1U);
L_231d:;
    acc = rom_ipc_recv(5U, mem_rd16(0x264BU, 0x0010U), frame_bp - 0x12, 0x1130U, 0x12U, 0x1U);
    acc = wfm_alu_dispatch_2(frame_bp - 0x12, 0x1130U);
    return acc;
}

/* ============================================================================
 * 95BE:234C (phys 0x97F2C..0x97F54, size=41B)
 * Executive command opcode 260 handler: Waveform vector arithmetic & 80287 ALU (get_state)
 * ============================================================================ */
uint16_t exec_cmd_260_wfm_alu_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = wfm_alu_dispatch(msg_off, msg_seg);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_2371; }
    acc = exec_cmd_259_wfm_alu_ipc_send(msg_off, msg_seg);
L_2371:;
    return acc;
}

/* ============================================================================
 * 95BE:2375 (phys 0x97F55..0x97FBD, size=105B)
 * Executive command opcode 226 handler: Waveform vector arithmetic & 80287 ALU (ipc_send)
 * ============================================================================ */
uint16_t exec_cmd_226_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    (void)msg_off; (void)msg_seg; (void)slot_idx; (void)status;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(0x22U);
    status = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 4, 0x1130U, 0x4U, 0x1U);
    acc = param_inst_master_set(0U, 0x1BU, frame_bp - 6, 0x1130U);
    if ((cur_val) != (0x3U)) { goto L_23d8; }
    tbc_wait_stop_ack();
    acc = rom_report_instrument_error(5U, 0x1BAU, acc, acc, acc, 0U);
L_23d8:;
    return acc;
}

/* ============================================================================
 * 95BE:23DE (phys 0x97FBE..0x98013, size=86B)
 * Executive command opcode 227 handler: Waveform vector arithmetic & 80287 ALU (ipc_send)
 * ============================================================================ */
uint16_t exec_cmd_227_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    (void)msg_off; (void)msg_seg; (void)status;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    slot_idx = (uint16_t)(acc);
    if ((slot_idx) != (0x0U)) { goto L_23fc; }
    status = (uint16_t)(0x32U);
    goto L_2401;
L_23fc:;
    status = (uint16_t)(0x31U);
L_2401:;
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 2, 0x1130U, 0x2U, 0x1U);
    acc = param_inst_master_set(0U, 0x1EU, frame_bp - 4, 0x1130U);
    return acc;
}

/* ============================================================================
 * 95BE:2434 (phys 0x98014..0x9818D, size=378B)
 * Executive command opcode 253 handler: Waveform vector arithmetic & 80287 ALU (ipc_send)
 * ============================================================================ */
uint16_t exec_cmd_253_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)attr_val; (void)chan_idx; (void)mode_val; (void)rec_off; (void)rec_seg; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + (slot_idx));
    cur_val = (uint16_t)(acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    acc = param_vertical_cfg_get(cur_val, 0x8U, frame_bp - 0x1e, 0x1130U);
    acc = param_hw_table_get(cur_val, 0x1AU, frame_bp - 0xe, 0x1130U);
    acc = param_hw_table_get(cur_val, 0x1BU, frame_bp - 0x12, 0x1130U);
    fp_acc = (double)(int16_t)(limit_val);
    cmp_lhs = (((double)(int16_t)(limit_val)) < (fp_val)) ? 0U : ((((double)(int16_t)(limit_val)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_24c3; }
    acc = rom_report_instrument_error(5U, 0x138CU, acc, 0U, slot_idx, status);
    fp_acc = (double)(int16_t)(limit_val);
    goto L_24ec;
L_24c3:;
    fp_acc = (double)(int16_t)(step_cnt);
    cmp_lhs = (((double)(int16_t)(step_cnt)) < (fp_val)) ? 0U : ((((double)(int16_t)(step_cnt)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_24f0; }
    acc = rom_report_instrument_error(5U, 0x138CU, acc, 0U, slot_idx, status);
    fp_acc = (double)(int16_t)(step_cnt);
L_24ec:;
    fp_val = (fp_acc);
L_24f0:;
    mode_val = (uint16_t)(0x3CU);
    acc = (uint16_t)(cur_val);
    chan_idx = (uint16_t)(acc);
    if ((flags) != (0x0U)) { goto L_2512; }
    rec_off = (uint16_t)(0x1U);
    range_lo = (uint16_t)(0x80U);
    range_hi = (uint16_t)(0xFFU);
    goto L_2521;
L_2512:;
    rec_off = (uint16_t)(0xFFFFU);
    range_lo = (uint16_t)(0x7FU);
    range_hi = (uint16_t)(0x0U);
L_2521:;
    acc = (uint16_t)(range_hi);
    acc = (uint16_t)((acc) - (range_lo));
    acc = rom_fpu_load_i16(1U, acc);
    fp_scale = (fp_acc);
    fp_acc = (double)(int16_t)(step_cnt);
    fp_acc = ((double)(int16_t)(step_cnt) - (double)(int16_t)(limit_val));
    fp_acc = (fp_acc / fp_scale);
    tmp_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(tmp_val);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(limit_val);
    acc = rom_fpu_check_exception(1U, range_lo);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = step125_fpu_scale(0U, 0U, 0U, 0U, 0U);
    attr_val = (uint16_t)(acc);
    rec_seg = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x26, 0x1130U, 0x8U, 0x1U);
    if ((flags) != (0x0U)) { goto L_2599; }
    acc = (uint16_t)(0x7U);
    goto L_259c;
L_2599:;
    acc = (uint16_t)(0x6U);
L_259c:;
    acc = param_hw_table_set(cur_val, acc, 0U, 0U);
    return acc;
}

/* ============================================================================
 * 95BE:25AE (phys 0x9818E..0x9820D, size=128B)
 * Executive command opcode 251 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_251_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = step125_dispatch(acc, status);
    cur_val = (uint16_t)(acc);
    if ((cur_val) == (0xC8U)) { goto L_2628; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) & (0xC00U));
    if ((acc) != (0xC00U)) { goto L_25fb; }
    acc = (uint16_t)(0x1U);
    goto L_25fd;
L_25fb:;
    acc = (uint16_t)((acc) - (acc));
L_25fd:;
    if ((acc) != (0x0U)) { goto L_261a; }
    acc = rom_report_instrument_error(5U, 0x110U, acc, 0U, slot_idx, status);
    goto L_2628;
L_261a:;
    acc = exec_cmd_253_wfm_alu_ipc_send(msg_off, msg_seg);
L_2628:;
    return acc;
}

/* ============================================================================
 * 95BE:262E (phys 0x9820E..0x983AD, size=416B)
 * Executive command opcode 254 handler: Waveform vector arithmetic & 80287 ALU (ipc_send)
 * ============================================================================ */
uint16_t exec_cmd_254_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)chan_idx; (void)flags; (void)mode_val; (void)rec_off; (void)rec_seg; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + (slot_idx));
    cur_val = (uint16_t)(acc);
    acc = param_hw_table_get(cur_val, 0x1AU, frame_bp - 0xe, 0x1130U);
    acc = param_hw_table_get(cur_val, 0x1BU, frame_bp - 0x12, 0x1130U);
    fp_acc = (double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35e8)));
    fp_val = ((double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35e8))));
    fp_acc = (double)(int16_t)(step_cnt);
    fp_acc = ((double)(int16_t)(step_cnt) - (double)(int16_t)(limit_val));
    fp_acc = (fp_acc / fp_val);
    attr_val = (uint16_t)(int16_t)(fp_acc);
    acc = param_hw_table_get(cur_val, 0x7U, frame_bp - 0xa, 0x1130U);
    fp_acc = (double)(int16_t)(attr_val);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(limit_val);
    acc = rom_fpu_check_exception(1U, 0x80U);
    fp_acc = (double)(int16_t)(tmp_val);
    acc = rom_fpu_check_exception(0U);
    acc = step125_fpu_scale(0U, 0U, 0U, 0U, 0U);
    rec_off = (uint16_t)(acc);
    fp_acc = (double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35ea)));
    fp_val = ((double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35ea))));
    fp_acc = (double)(int16_t)(step_cnt);
    fp_acc = ((double)(int16_t)(step_cnt) - (double)(int16_t)(limit_val));
    fp_acc = (fp_acc / fp_val);
    attr_val = (uint16_t)(int16_t)(fp_acc);
    acc = param_hw_table_get(cur_val, 0x6U, frame_bp - 0xa, 0x1130U);
    fp_acc = (double)(int16_t)(attr_val);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(limit_val);
    acc = rom_fpu_check_exception(1U, 0x7FU);
    fp_acc = (double)(int16_t)(tmp_val);
    acc = rom_fpu_check_exception(0U);
    acc = step125_fpu_scale(0U, 0U, 0U, 0U, 0U);
    flags = (uint16_t)(acc);
    mode_val = (uint16_t)(0x3DU);
    acc = (uint16_t)(mem_rd16(0x264BU, 0x0010U));
    chan_idx = (uint16_t)(acc);
    acc = (uint16_t)(cur_val);
    rec_seg = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x20, 0x1130U, 0xAU, 0x1U);
    acc = rom_ipc_recv(5U, mem_rd16(0x264BU, 0x0010U), frame_bp - 0x2a, 0x1130U, 0xAU, 0x1U);
    if ((err_code) == (0x0U)) { goto L_27b2; }
    acc = param_hw_table_set(cur_val, 0x7U, frame_bp - 0x24, 0x1130U);
    acc = param_hw_table_set(cur_val, 0x6U, frame_bp - 0x22, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa))) == (0x0U)) { goto L_27c8; }
    acc = (uint16_t)(0x1C0U);
    goto L_27bf;
L_27b2:;
    acc = (uint16_t)(0x233U);
L_27bf:;
    acc = rom_report_instrument_error(1U, acc);
L_27c8:;
    return acc;
}

/* ============================================================================
 * 95BE:27CE (phys 0x983AE..0x98433, size=134B)
 * Executive command opcode 255 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_255_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    (void)msg_off; (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = step125_dispatch(acc, status);
    cur_val = (uint16_t)(acc);
    if ((cur_val) == (0xC8U)) { goto L_284e; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) & (0xC00U));
    if ((acc) != (0xC00U)) { goto L_281b; }
    acc = (uint16_t)(0x1U);
    goto L_281d;
L_281b:;
    acc = (uint16_t)((acc) - (acc));
L_281d:;
    if ((acc) != (0x0U)) { goto L_283a; }
    acc = rom_report_instrument_error(5U, 0x110U, acc, 0U, slot_idx, status);
    goto L_284e;
L_283a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(0x1U));
    acc = exec_cmd_254_wfm_alu_ipc_send(dst_reg, msg_seg);
L_284e:;
    return acc;
}

/* ============================================================================
 * 95BE:2854 (phys 0x98434..0x984F8, size=197B)
 * Executive command opcode 256 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_256_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU, ext_seg = 0x95BEU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)data_reg;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    acc = (uint16_t)((acc) + (mem_rd16(ext_seg, (uint16_t)(src_reg + 0xc))));
    status = (uint16_t)(acc);
    slot_idx = (uint16_t)(0x1U);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x200U)) == (0U)) { goto L_2897; }
    acc = exec_cmd_231_wfm_alu_ipc_send(src_reg, msg_seg);
    slot_idx = (uint16_t)(acc);
L_2897:;
    if ((slot_idx) == (0x0U)) { goto L_2913; }
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_2913; }
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_28e6; }
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x8U)) == (0U)) { goto L_28e6; }
    acc = (uint16_t)(0x1U);
    goto L_28e8;
L_28e6:;
    acc = (uint16_t)((acc) - (acc));
L_28e8:;
    if ((acc) != (0x0U)) { goto L_2913; }
    acc = exec_cmd_236_wfm_alu_ipc_send(msg_off, msg_seg);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_2913; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(0x0U));
    acc = exec_cmd_246_wfm_alu_ipc_send(dst_reg, msg_seg);
L_2913:;
    return acc;
}

/* ============================================================================
 * 95BE:2919 (phys 0x984F9..0x985FD, size=261B)
 * Waveform vector arithmetic & 80287 ALU: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_alu_fpu_scale_5(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)tmp_val; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + (slot_idx));
    cur_val = (uint16_t)(acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    acc = param_hw_table_get(cur_val, 0x10U, frame_bp - 0x10, 0x1130U);
    acc = param_hw_table_get(cur_val, 0x11U, frame_bp - 0x14, 0x1130U);
    fp_acc = (double)(int16_t)(step_cnt);
    cmp_lhs = (((double)(int16_t)(step_cnt)) < (fp_val)) ? 0U : ((((double)(int16_t)(step_cnt)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_2994; }
    acc = rom_report_instrument_error(5U, 0x13B3U, acc, 0U, slot_idx, status);
    fp_acc = (double)(int16_t)(step_cnt);
    goto L_29bd;
L_2994:;
    fp_acc = (double)(int16_t)(attr_val);
    cmp_lhs = (((double)(int16_t)(attr_val)) < (fp_val)) ? 0U : ((((double)(int16_t)(attr_val)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_29c1; }
    acc = rom_report_instrument_error(5U, 0x13B3U, acc, 0U, slot_idx, status);
    fp_acc = (double)(int16_t)(attr_val);
L_29bd:;
    fp_val = (fp_acc);
L_29c1:;
    fp_acc = (double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c8)));
    fp_scale = ((double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c8))));
    fp_acc = (double)(int16_t)(attr_val);
    fp_acc = ((double)(int16_t)(attr_val) - (double)(int16_t)(step_cnt));
    fp_acc = (fp_acc / fp_scale);
    limit_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(limit_val);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(step_cnt);
    acc = rom_fpu_check_exception(1U, 0U);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = step125_fpu_scale(0U, 0U, 0U, 0U, 0U);
    tmp_val = (uint16_t)(acc);
    acc = param_vertical_cfg_set(cur_val, 0xFU, frame_bp - 8, 0x1130U);
    return acc;
}

/* ============================================================================
 * 95BE:2A1E (phys 0x985FE..0x986A3, size=166B)
 * Executive command opcode 215 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_215_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = step125_dispatch(acc, status);
    cur_val = (uint16_t)(acc);
    if ((cur_val) == (0xC8U)) { goto L_2abe; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_2a67; }
    acc = (uint16_t)(0x1U);
    goto L_2a69;
L_2a67:;
    acc = (uint16_t)((acc) - (acc));
L_2a69:;
    if ((acc) != (0x0U)) { goto L_2a91; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) & (0x1002U));
    if ((acc) != (0x1002U)) { goto L_2a91; }
    acc = (uint16_t)(0x1U);
    goto L_2a93;
L_2a91:;
    acc = (uint16_t)((acc) - (acc));
L_2a93:;
    if ((acc) != (0x0U)) { goto L_2ab0; }
    acc = rom_report_instrument_error(5U, 0x110U, acc, 0U, slot_idx, status);
    goto L_2abe;
L_2ab0:;
    acc = wfm_alu_fpu_scale_5(msg_off, msg_seg);
L_2abe:;
    return acc;
}

/* ============================================================================
 * 95BE:2AC4 (phys 0x986A4..0x987A8, size=261B)
 * Waveform vector arithmetic & 80287 ALU: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_alu_fpu_scale_6(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)tmp_val; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + (slot_idx));
    cur_val = (uint16_t)(acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    acc = param_hw_table_get(cur_val, 0xEU, frame_bp - 0x10, 0x1130U);
    acc = param_hw_table_get(cur_val, 0xFU, frame_bp - 0x14, 0x1130U);
    fp_acc = (double)(int16_t)(step_cnt);
    cmp_lhs = (((double)(int16_t)(step_cnt)) < (fp_val)) ? 0U : ((((double)(int16_t)(step_cnt)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_2b3f; }
    acc = rom_report_instrument_error(5U, 0x13B2U, acc, 0U, slot_idx, status);
    fp_acc = (double)(int16_t)(step_cnt);
    goto L_2b68;
L_2b3f:;
    fp_acc = (double)(int16_t)(attr_val);
    cmp_lhs = (((double)(int16_t)(attr_val)) < (fp_val)) ? 0U : ((((double)(int16_t)(attr_val)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_2b6c; }
    acc = rom_report_instrument_error(5U, 0x13B2U, acc, 0U, slot_idx, status);
    fp_acc = (double)(int16_t)(attr_val);
L_2b68:;
    fp_val = (fp_acc);
L_2b6c:;
    fp_acc = (double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c8)));
    fp_scale = ((double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c8))));
    fp_acc = (double)(int16_t)(attr_val);
    fp_acc = ((double)(int16_t)(attr_val) - (double)(int16_t)(step_cnt));
    fp_acc = (fp_acc / fp_scale);
    limit_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(limit_val);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(step_cnt);
    acc = rom_fpu_check_exception(1U, 0U);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = step125_fpu_scale(0U, 0U, 0U, 0U, 0U);
    tmp_val = (uint16_t)(acc);
    acc = param_vertical_cfg_set(cur_val, 0xEU, frame_bp - 8, 0x1130U);
    return acc;
}

/* ============================================================================
 * 95BE:2BC9 (phys 0x987A9..0x9884A, size=162B)
 * Executive command opcode 217 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_217_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = step125_dispatch(acc, status);
    cur_val = (uint16_t)(acc);
    if ((cur_val) == (0xC8U)) { goto L_2c65; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_2c12; }
    acc = (uint16_t)(0x1U);
    goto L_2c14;
L_2c12:;
    acc = (uint16_t)((acc) - (acc));
L_2c14:;
    if ((acc) != (0x0U)) { goto L_2c38; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x2U)) == (0U)) { goto L_2c38; }
    acc = (uint16_t)(0x1U);
    goto L_2c3a;
L_2c38:;
    acc = (uint16_t)((acc) - (acc));
L_2c3a:;
    if ((acc) != (0x0U)) { goto L_2c57; }
    acc = rom_report_instrument_error(5U, 0x110U, acc, 0U, slot_idx, status);
    goto L_2c65;
L_2c57:;
    acc = wfm_alu_fpu_scale_6(msg_off, msg_seg);
L_2c65:;
    return acc;
}

/* ============================================================================
 * 95BE:2C6B (phys 0x9884B..0x9894F, size=261B)
 * Waveform vector arithmetic & 80287 ALU: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_alu_fpu_scale_7(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)buf_off; (void)tmp_val; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + (slot_idx));
    cur_val = (uint16_t)(acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    acc = param_hw_table_get(cur_val, 0x14U, frame_bp - 0x10, 0x1130U);
    acc = param_hw_table_get(cur_val, 0x15U, frame_bp - 0x14, 0x1130U);
    fp_acc = (double)(int16_t)(step_cnt);
    cmp_lhs = (((double)(int16_t)(step_cnt)) < (fp_val)) ? 0U : ((((double)(int16_t)(step_cnt)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_2ce6; }
    acc = rom_report_instrument_error(5U, 0x13B5U, acc, 0U, slot_idx, status);
    fp_acc = (double)(int16_t)(step_cnt);
    goto L_2d0f;
L_2ce6:;
    fp_acc = (double)(int16_t)(attr_val);
    cmp_lhs = (((double)(int16_t)(attr_val)) < (fp_val)) ? 0U : ((((double)(int16_t)(attr_val)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_2d13; }
    acc = rom_report_instrument_error(5U, 0x13B5U, acc, 0U, slot_idx, status);
    fp_acc = (double)(int16_t)(attr_val);
L_2d0f:;
    fp_val = (fp_acc);
L_2d13:;
    fp_acc = (double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35ce)));
    fp_scale = ((double)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35ce))));
    fp_acc = (double)(int16_t)(attr_val);
    fp_acc = ((double)(int16_t)(attr_val) - (double)(int16_t)(step_cnt));
    fp_acc = (fp_acc / fp_scale);
    limit_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(limit_val);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(step_cnt);
    acc = rom_fpu_check_exception(1U, 0U);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = step125_fpu_scale(0U, 0U, 0U, 0U, 0U);
    tmp_val = (uint16_t)(acc);
    acc = param_vertical_cfg_set(cur_val, 0xDU, frame_bp - 8, 0x1130U);
    return acc;
}

/* ============================================================================
 * 95BE:2D70 (phys 0x98950..0x989F1, size=162B)
 * Executive command opcode 219 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_219_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = step125_dispatch(acc, status);
    cur_val = (uint16_t)(acc);
    if ((cur_val) == (0xC8U)) { goto L_2e0c; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_2db9; }
    acc = (uint16_t)(0x1U);
    goto L_2dbb;
L_2db9:;
    acc = (uint16_t)((acc) - (acc));
L_2dbb:;
    if ((acc) != (0x0U)) { goto L_2ddf; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x2U)) == (0U)) { goto L_2ddf; }
    acc = (uint16_t)(0x1U);
    goto L_2de1;
L_2ddf:;
    acc = (uint16_t)((acc) - (acc));
L_2de1:;
    if ((acc) != (0x0U)) { goto L_2dfe; }
    acc = rom_report_instrument_error(5U, 0x110U, acc, 0U, slot_idx, status);
    goto L_2e0c;
L_2dfe:;
    acc = wfm_alu_fpu_scale_7(msg_off, msg_seg);
L_2e0c:;
    return acc;
}

/* ============================================================================
 * 95BE:2E12 (phys 0x989F2..0x98A29, size=56B)
 * Executive command opcode 225 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_225_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU, ext_seg = 0x95BEU;
    (void)msg_off; (void)msg_seg; (void)slot_idx;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    acc = (uint16_t)((acc) + (mem_rd16(ext_seg, (uint16_t)(src_reg + 0xc))));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    slot_idx = (uint16_t)(acc);
    acc = param_vertical_cfg_set(status, 0xDU, frame_bp - 4, 0x1130U);
    return acc;
}

/* ============================================================================
 * 95BE:2E4A (phys 0x98A2A..0x98ACB, size=162B)
 * Executive command opcode 224 handler: Waveform vector arithmetic & 80287 ALU (process)
 * ============================================================================ */
uint16_t exec_cmd_224_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = step125_dispatch(acc, status);
    cur_val = (uint16_t)(acc);
    if ((cur_val) == (0xC8U)) { goto L_2ee6; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_2e93; }
    acc = (uint16_t)(0x1U);
    goto L_2e95;
L_2e93:;
    acc = (uint16_t)((acc) - (acc));
L_2e95:;
    if ((acc) != (0x0U)) { goto L_2eb9; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x2U)) == (0U)) { goto L_2eb9; }
    acc = (uint16_t)(0x1U);
    goto L_2ebb;
L_2eb9:;
    acc = (uint16_t)((acc) - (acc));
L_2ebb:;
    if ((acc) != (0x0U)) { goto L_2ed8; }
    acc = rom_report_instrument_error(5U, 0x110U, acc, 0U, slot_idx, status);
    goto L_2ee6;
L_2ed8:;
    acc = exec_cmd_225_wfm_alu_process(msg_off, msg_seg);
L_2ee6:;
    return acc;
}

/* ============================================================================
 * 95BE:2EEC (phys 0x98ACC..0x98AE9, size=30B)
 * Executive command opcode 332 handler: Waveform vector arithmetic & 80287 ALU (get_state)
 * ============================================================================ */
uint16_t exec_cmd_332_wfm_alu_get_state(void)
{
    uint16_t acc = 0U;
    acc = rom_report_instrument_error(5U, 0x9DU, acc, 0U, acc, 0xFFFFU);
    return acc;
}

/* ============================================================================
 * 95BE:2F0A (phys 0x98AEA..0x98B3A, size=81B)
 * Wait for timebase controller acquisition stop acknowledgement
 * ============================================================================ */
void tbc_wait_stop_ack(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)slot_idx; (void)status;
    slot_idx = (uint16_t)(0x61U);
    acc = (uint16_t)(mem_rd16(0x264BU, 0x0010U));
    status = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 4, 0x1130U, 0x4U, 0x1U);
    acc = rom_ipc_recv(5U, mem_rd16(0x264BU, 0x0010U), frame_bp - 4, 0x1130U, 0U, 0x1U);
    return;
}

/* ============================================================================
 * 95BE:2F5B (phys 0x98B3B..0x98BB0, size=118B)
 * Executive command opcode 189 handler: Waveform vector arithmetic & 80287 ALU (fpu_calc)
 * ============================================================================ */
uint16_t exec_cmd_189_wfm_alu_fpu_calc(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)slot_idx; (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    tmp_val = (uint16_t)(acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9CA_00C9(0U);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    acc = param_hw_table_get(tmp_val, 0U, frame_bp - 4, 0x1130U);
    acc = param_hw_table_set(tmp_val, 0U, frame_bp - 8, 0x1130U);
    fp_acc = (double)(int16_t)(cur_val);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(status);
    acc = rom_fpu_check_exception(0U);
    acc = wfm_alu_fpu_scale_8(tmp_val, 0U, 0U, 0U, 0U, 0U);
    acc = rom_sub_FAD2_0085(0U);
    return acc;
}

/* ============================================================================
 * 95BE:2FD1 (phys 0x98BB1..0x98CB4, size=260B)
 * Executive command opcode 190 handler: Waveform vector arithmetic & 80287 ALU (fpu_compare)
 * ============================================================================ */
uint16_t exec_cmd_190_wfm_alu_fpu_compare(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)tmp_val; (void)fp_tmp; (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = step125_dispatch(slot_idx, acc);
    cur_val = (uint16_t)(acc);
    if ((cur_val) != (0xC8U)) { goto L_3001; }
    goto L_30cf;
L_3001:;
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x95BEU, (uint16_t)(0x35c2))));
    data_seg = (uint16_t)(mem_rd16(0x95BEU, (uint16_t)(0x35c4)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_301d; }
    acc = (uint16_t)(0x1U);
    goto L_301f;
L_301d:;
    acc = (uint16_t)((acc) - (acc));
L_301f:;
    if ((acc) != (0x0U)) { goto L_303d; }
    acc = rom_report_instrument_error(5U, 0x110U, acc, 0U, slot_idx, status);
    goto L_30cf;
L_303d:;
    acc = param_vertical_cfg_get(cur_val, 0x1EU, frame_bp - 0xe, 0x1130U);
    acc = param_vertical_cfg_get(cur_val, 0x1FU, frame_bp - 0x12, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(limit_val);
    cmp_lhs = (((double)(int16_t)(limit_val)) < (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))))) ? 0U : ((((double)(int16_t)(limit_val)) > (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_307d; }
    fp_acc = (double)(int16_t)(limit_val);
    goto L_3093;
L_307d:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(step_cnt);
    cmp_lhs = (((double)(int16_t)(step_cnt)) < (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))))) ? 0U : ((((double)(int16_t)(step_cnt)) > (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_30b0; }
    fp_acc = (double)(int16_t)(step_cnt);
L_3093:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x10), (fp_acc));
    acc = rom_report_instrument_error(5U, 0x13CDU, acc, 0U, slot_idx, status);
L_30b0:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    tmp_val = (uint16_t)(int16_t)(mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    acc = param_vertical_cfg_set(cur_val, 0x1CU, frame_bp - 0xa, 0x1130U);
L_30cf:;
    return acc;
}

/* ============================================================================
 * 95BE:30D5 (phys 0x98CB5..0x990D8, size=1060B)
 * Waveform vector arithmetic & 80287 ALU: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t wfm_alu_fpu_scale_8(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode)
{
    uint16_t attr_val = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    double fp_val = 0.0;
    uint16_t mask_bits = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_seg; (void)sample_cnt; (void)scale_idx; (void)cur_val; (void)fp_val; (void)slot_idx; (void)tmp_val; (void)fp_tmp;
    fp_acc = (double)(int16_t)(mode);
    fp_acc = ((double)(int16_t)(mode) / (double)(int16_t)(buf_off));
    entry_id = (uint16_t)(int16_t)(fp_acc);
    acc = param_vertical_cfg_get(wfm_id, 0x1U, frame_bp - 0x3e, 0x1130U);
    fp_acc = (double)(int16_t)(mode);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(cfg_word);
    fp_acc = ((double)(int16_t)(cfg_word) * (double)(int16_t)(entry_id));
    acc = rom_fpu_check_exception(0U);
    acc = readout_pos_copy_buf(0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    cfg_word = (uint16_t)(int16_t)(fp_acc);
    acc = param_vertical_cfg_set(wfm_id, 0x1U, frame_bp - 0x3e, 0x1130U);
    range_lo = (uint16_t)(0x0U);
    acc = param_meas_global_get(acc, 0U, frame_bp - 0x24, 0x1130U);
    if ((step_cnt) != (0x1U)) { goto L_3197; }
    if ((int16_t)(mem_rd16(0x3C00U, 0x2B76U)) < (int16_t)(0x0U)) { goto L_3197; }
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x2B76U));
    if ((int16_t)(acc) >= (int16_t)(0x8U)) { goto L_3197; }
    acc = param_meas_desc_get(mem_rd16(0x3C00U, 0x2B76U), 0x11U, frame_bp - 0x26, 0x1130U);
    if ((attr_val) != (0x1U)) { goto L_3197; }
    acc = vertical_cfg_process(mem_rd16(0x3C00U, 0x2B76U));
    if ((acc) != (wfm_id)) { goto L_3197; }
    acc = meas_global_process_2();
    range_lo = (uint16_t)(0x1U);
L_3197:;
    acc = param_vertical_cfg_get(wfm_id, 0U, frame_bp - 0x42, 0x1130U);
    fp_acc = (double)(int16_t)(mask_bits);
    fp_val = ((double)(int16_t)(mask_bits));
    acc = step125_eval(wfm_id, frame_bp - 0xa, 0x1130U, frame_bp - 0x16, 0x1130U);
    tmp_val = (uint16_t)(0x21U);
    acc = exec_cmd_033_readout_volt_copy_buf(frame_bp - 0x22, 0x1130U);
    flags = (uint16_t)(0x0U);
L_31de:;
    if ((int16_t)(flags) < (int16_t)(0x8U)) { goto L_31e7; }
    goto L_34e8;
L_31e7:;
    acc = param_wfm_attr_get(flags, 0x1U, frame_bp - 0x2a, 0x1130U);
    if ((rec_off) == (0x0U)) { goto L_3204; }
    goto L_34e2;
L_3204:;
    range_hi = (uint16_t)(0xFFFFU);
    acc = param_trace_state_get(flags, 0x3U, frame_bp - 0x2c, 0x1130U);
    if ((rec_seg) == (0x1U)) { goto L_3226; }
    goto L_32f6;
L_3226:;
    acc = param_scale_engine_get(flags, 0x2U, frame_bp - 0x2e, 0x1130U);
    if ((chan_idx) == (0x0U)) { goto L_3243; }
    goto L_32f6;
L_3243:;
    acc = vertical_cfg_process(flags);
    range_hi = (uint16_t)(acc);
    if ((acc) == (wfm_id)) { goto L_3259; }
    goto L_32f6;
L_3259:;
    acc = param_scale_engine_get(flags, 0x6U, frame_bp - 0x30, 0x1130U);
    acc = (uint16_t)(flags);
    acc = (uint16_t)((acc) + 1U);
    slot_idx = (uint16_t)(acc);
    if ((mode_val) != (0x1U)) { goto L_329a; }
    acc = param_scale_engine_get(flags, 0x15U, frame_bp - 0x12, 0x1130U);
    acc = exec_cmd_275_wfm_scale_fpu_fpu_compare(frame_bp - 0x22, 0x1130U);
    goto L_32f3;
L_329a:;
    acc = param_scale_engine_get(flags, 0x7U, frame_bp - 0x36, 0x1130U);
    if ((err_code) != (0x1U)) { goto L_32f6; }
    acc = param_scale_engine_get(flags, 0x16U, frame_bp - 0x12, 0x1130U);
    acc = exec_cmd_283_wfm_scale_fpu_fpu_compare(frame_bp - 0x22, 0x1130U);
    acc = param_scale_engine_get(flags, 0x17U, frame_bp - 0x12, 0x1130U);
    acc = exec_cmd_284_wfm_scale_fpu_fpu_compare(frame_bp - 0x22, 0x1130U);
L_32f3:;
L_32f6:;
    acc = param_meas_desc_get(flags, 0x11U, frame_bp - 0x26, 0x1130U);
    if ((attr_val) == (0x1U)) { goto L_3313; }
    goto L_34e2;
L_3313:;
    fp_acc = (double)(int16_t)(mode);
    cmp_lhs = (((double)(int16_t)(mode)) < ((double)(int16_t)(buf_off))) ? 0U : ((((double)(int16_t)(mode)) > ((double)(int16_t)(buf_off))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) < (uint16_t)(cmp_rhs)) { goto L_3325; }
    goto L_34e2;
L_3325:;
    if ((range_hi) != (0xFFFFU)) { goto L_3339; }
    acc = vertical_cfg_process(flags);
    range_hi = (uint16_t)(acc);
L_3339:;
    acc = (uint16_t)(range_hi);
    if ((acc) == (wfm_id)) { goto L_3344; }
    goto L_34e2;
L_3344:;
    acc = param_meas_desc_get(flags, 0x15U, frame_bp - 0x30, 0x1130U);
    if ((mode_val) == (0x1U)) { goto L_3361; }
    goto L_3421;
L_3361:;
    acc = param_meas_desc_get(flags, 0x27U, frame_bp - 0x12, 0x1130U);
    cur_val = (uint16_t)(0xCBU);
    acc = meas_param_dispatch_2(flags, frame_bp - 0x22, 0x1130U);
    acc = param_meas_desc_get(flags, 0x28U, frame_bp - 0x12, 0x1130U);
    cur_val = (uint16_t)(0xCDU);
    acc = meas_param_dispatch_2(flags, frame_bp - 0x22, 0x1130U);
    acc = param_meas_desc_get(flags, 0x2DU, frame_bp - 0x12, 0x1130U);
    cur_val = (uint16_t)(0xDBU);
    acc = meas_param_dispatch_2(flags, frame_bp - 0x22, 0x1130U);
    acc = param_meas_desc_get(flags, 0x29U, frame_bp - 0x12, 0x1130U);
    cur_val = (uint16_t)(0xCCU);
    acc = meas_param_dispatch_2(flags, frame_bp - 0x22, 0x1130U);
    acc = param_meas_desc_get(flags, 0x2AU, frame_bp - 0x12, 0x1130U);
    cur_val = (uint16_t)(0xD2U);
    goto L_34d2;
L_3421:;
    acc = param_meas_desc_get(flags, 0x7U, frame_bp - 0x36, 0x1130U);
    if ((err_code) == (0x1U)) { goto L_343e; }
    goto L_34e2;
L_343e:;
    acc = param_meas_desc_get(flags, 0x26U, frame_bp - 0x12, 0x1130U);
    cur_val = (uint16_t)(0xD1U);
    acc = meas_param_dispatch_2(flags, frame_bp - 0x22, 0x1130U);
    acc = param_meas_desc_get(flags, 0x25U, frame_bp - 0x12, 0x1130U);
    cur_val = (uint16_t)(0xD0U);
    acc = meas_param_dispatch_2(flags, frame_bp - 0x22, 0x1130U);
    acc = param_meas_desc_get(flags, 0x2CU, frame_bp - 0x12, 0x1130U);
    cur_val = (uint16_t)(0xDDU);
    acc = meas_param_dispatch_2(flags, frame_bp - 0x22, 0x1130U);
    acc = param_meas_desc_get(flags, 0x2BU, frame_bp - 0x12, 0x1130U);
    cur_val = (uint16_t)(0xDCU);
L_34d2:;
    acc = meas_param_dispatch_2(flags, frame_bp - 0x22, 0x1130U);
L_34e2:;
    flags = (uint16_t)((flags) + 1U);
    goto L_31de;
L_34e8:;
    if ((range_lo) == (0x0U)) { goto L_34f3; }
    acc = meas_global_get_state();
L_34f3:;
    return acc;
}

/* ============================================================================
 * 95BE:34F9 (phys 0x990D9..0x9910D, size=53B)
 * Executive command opcode 362 handler: Waveform vector arithmetic & 80287 ALU (fpu_calc)
 * ============================================================================ */
uint16_t exec_cmd_362_wfm_alu_fpu_calc(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)slot_idx; (void)fp_acc; (void)fp_tmp;
    acc = vertical_cfg_get_state();
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    slot_idx = (uint16_t)(int16_t)(mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    acc = wfm_alu_fpu_compare(status, 0x1U, frame_bp - 6, 0x1130U);
    return acc;
}

/* ============================================================================
 * 95BE:352E (phys 0x9910E..0x991A1, size=148B)
 * Waveform vector arithmetic & 80287 ALU: fpu_compare (80287 FPU)
 * ============================================================================ */
uint16_t wfm_alu_fpu_compare(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x95BEU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_seg; (void)sample_cnt; (void)slot_idx; (void)fp_tmp;
    status = (uint16_t)(0x0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))) < (mem_fpu_rd64_bits(mem_rd64(0x95BEU, (uint16_t)(0x35f0))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))) > (mem_fpu_rd64_bits(mem_rd64(0x95BEU, (uint16_t)(0x35f0))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_3556; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x95BEU, (uint16_t)(0x35f0)));
    goto L_356f;
L_3556:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))) < (mem_fpu_rd64_bits(mem_rd64(0x95BEU, (uint16_t)(0x35f8))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))) > (mem_fpu_rd64_bits(mem_rd64(0x95BEU, (uint16_t)(0x35f8))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_3591; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x95BEU, (uint16_t)(0x35f8)));
L_356f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
    if ((buf_off) == (0x0U)) { goto L_3591; }
    acc = rom_report_instrument_error(5U, 0x13CDU, acc, 0U, wfm_id, status);
L_3591:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(0U);
    acc = step125_fpu_scale_5(0U, 0U, 0U, 0U);
    slot_idx = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg))));
    acc = param_vertical_cfg_set(wfm_id, 0x1CU, frame_bp - 6, 0x1130U);
    return acc;
}

/* ============================================================================
 * 991E:0000 (phys 0x991E0..0x992F5, size=278B)
 * 1-2-5 vertical/horizontal step engine (Class 40): dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t step125_dispatch(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x991EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    status = (uint16_t)(0x0U);
    acc = (uint16_t)(buf_off);
    base_reg = (uint16_t)(0x21U);
    cnt_reg = (uint16_t)(0x5U);
L_0016:;
    base_reg = (uint16_t)((base_reg) + 1U);
    base_reg = (uint16_t)((base_reg) + 1U);
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(0x991EU, (uint16_t)(base_reg)));
    if (--cnt_reg != 0U) { goto L_0016; }
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0096; }
    switch (base_reg >> 1) {
    case 0U: goto L_00fe;
    default: break;
    }
    mem_wr16(data_seg, (uint16_t)(base_reg), (uint16_t)((mem_rd16(data_seg, (uint16_t)(base_reg))) + 1U));
    mem_wr8(data_seg, (uint16_t)(base_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg))) + ((uint8_t)((acc >> 8) & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg))) + ((uint8_t)(acc & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(acc + acc + 0x4e0037), (uint8_t)((mem_rd8(data_seg, (uint16_t)(acc + acc + 0x4e0037))) + ((uint8_t)(acc & 0xFFU))));
    mem_wr8(0x1130U, (uint16_t)(frame_bp + src_reg), (uint8_t)((mem_rd8(0x1130U, (uint16_t)(frame_bp + src_reg))) + ((uint8_t)((data_reg >> 8) & 0xFFU))));
    if ((uint16_t)(wfm_id) <= (uint16_t)(0x20U)) { goto L_0042; }
    status = (uint16_t)(0xC8U);
L_0042:;
    dst_reg = (uint16_t)(0x000DU);
    data_seg = 0x1897U;
L_0047:;
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    cur_val = (uint16_t)((uint8_t)(acc & 0xFFU));
    goto L_009f;
    if ((uint16_t)(wfm_id) <= (uint16_t)(0x20U)) { goto L_0059; }
    status = (uint16_t)(0xC8U);
L_0059:;
    dst_reg = (uint16_t)(0x000EU);
    data_seg = 0x1897U;
    goto L_0047;
    if ((uint16_t)(wfm_id) <= (uint16_t)(0x20U)) { goto L_006b; }
    status = (uint16_t)(0xC8U);
L_006b:;
    dst_reg = (uint16_t)(0x000FU);
    data_seg = 0x1897U;
    goto L_0047;
    if ((uint16_t)(wfm_id) <= (uint16_t)(0x20U)) { goto L_007d; }
    status = (uint16_t)(0xC8U);
L_007d:;
    dst_reg = (uint16_t)(0x0010U);
    data_seg = 0x1897U;
    goto L_0047;
    if ((uint16_t)(wfm_id) <= (uint16_t)(0x8U)) { goto L_008f; }
    status = (uint16_t)(0xC8U);
L_008f:;
    dst_reg = (uint16_t)(0x000CU);
    data_seg = 0x1897U;
    goto L_0047;
L_0096:;
    acc = rom_fatal_trap(0U);
    cur_val = (uint16_t)(0x4EU);
L_009f:;
    if ((cur_val) != (0x4EU)) { goto L_00be; }
    acc = (uint16_t)(0x113U);
L_00b0:;
    acc = rom_report_instrument_error(1U, acc);
    acc = (uint16_t)(0xC8U);
    goto L_0110;
L_00be:;
    if ((status) == (0xC8U)) { goto L_00fe; }
    acc = (uint16_t)(buf_off);
    acc = (uint16_t)((acc) + (wfm_id));
    slot_idx = (uint16_t)(acc);
    if ((uint16_t)(acc) >= (uint16_t)(0x88U)) { goto L_00f7; }
    acc = (uint16_t)(buf_off);
    acc = (uint16_t)((acc) + (wfm_id));
    slot_idx = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x991EU, (uint16_t)(0x5e6))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x991EU, (uint16_t)(0x5e2))));
    data_seg = (uint16_t)(mem_rd16(0x991EU, (uint16_t)(0x5e4)));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_00f7; }
    acc = (uint16_t)(0x1U);
    goto L_00f9;
L_00f7:;
    acc = (uint16_t)((acc) - (acc));
L_00f9:;
    if ((acc) != (0x0U)) { goto L_010d; }
L_00fe:;
    acc = (uint16_t)(0x107U);
    goto L_00b0;
L_010d:;
    acc = (uint16_t)(slot_idx);
L_0110:;
    return acc;
}

/* ============================================================================
 * 991E:0116 (phys 0x992F6..0x99353, size=94B)
 * 1-2-5 vertical/horizontal step engine (Class 40): get_state
 * ============================================================================ */
uint16_t step125_get_state(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, dst_reg = 0U, stack_sp = 0U, data_seg = 0x991EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    status = (uint16_t)(0xC8U);
    if ((int16_t)(wfm_id) <= (int16_t)(0x0U)) { goto L_015a; }
    acc = (uint16_t)(buf_off);
    base_reg = (uint16_t)(0x13BU);
    cnt_reg = (uint16_t)(0x5U);
L_0130:;
    base_reg = (uint16_t)((base_reg) + 1U);
    base_reg = (uint16_t)((base_reg) + 1U);
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(0x991EU, (uint16_t)(base_reg)));
    if (--cnt_reg != 0U) { goto L_0130; }
    if ((cmp_lhs) != (cmp_rhs)) { goto L_016b; }
    mem_wr16(data_seg, (uint16_t)(base_reg), (uint16_t)((mem_rd16(data_seg, (uint16_t)(base_reg))) + 1U));
    mem_wr8(data_seg, (uint16_t)(base_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg))) + ((uint8_t)((acc >> 8) & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg))) + ((uint8_t)(acc & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 1), (uint8_t)((mem_rd8(data_seg, (uint16_t)(dst_reg + 1))) + ((uint8_t)(base_reg & 0xFFU))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 1), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 1))) + (stack_sp)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 1), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 1))) + (stack_sp)));
L_0151:;
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (buf_off));
    status = (uint16_t)(acc);
L_015a:;
    acc = (uint16_t)(status);
    goto L_016e;
    cmp_lhs = (uint16_t)(wfm_id); cmp_rhs = (uint16_t)(0x8U);
    goto L_0169;
    cmp_lhs = (uint16_t)(wfm_id); cmp_rhs = (uint16_t)(0x20U);
L_0169:;
    if ((int16_t)(cmp_lhs) <= (int16_t)(cmp_rhs)) { goto L_0151; }
L_016b:;
    acc = (uint16_t)(0xC8U);
L_016e:;
    return acc;
}

/* ============================================================================
 * 991E:0174 (phys 0x99354..0x99395, size=66B)
 * 1-2-5 vertical/horizontal step engine (Class 40): eval
 * ============================================================================ */
uint16_t step125_eval(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x991EU, ext_seg = 0x991EU;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)scale_idx;
    status = (uint16_t)(0x0U);
L_017f:;
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(wfm_id);
    if ((int16_t)(acc) > (int16_t)(mem_rd16(0x991EU, (uint16_t)(dst_reg + 0x616)))) { goto L_0193; }
    status = (uint16_t)((status) + 1U);
    goto L_017f;
L_0193:;
    src_reg = (uint16_t)(status);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(0x991EU, (uint16_t)(src_reg + 0x616)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) - (mem_rd16(ext_seg, (uint16_t)(src_reg))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * 991E:01B6 (phys 0x99396..0x993C8, size=51B)
 * 1-2-5 vertical/horizontal step engine (Class 40): fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t step125_fpu_scale(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)fp_tmp;
    fp_acc = (double)(int16_t)(wfm_id);
    fp_acc = ((double)(int16_t)(wfm_id) - (double)(int16_t)(scale_idx));
    fp_acc = (fp_acc / mem_fpu_rd64_bits(mem_rd64(0x1130U, (uint16_t)(frame_bp + 0x1c))));
    fp_acc = (fp_acc + (double)(int16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x1a))));
    status = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(status);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F7CB_002F(0U);
    return acc;
}

/* ============================================================================
 * 991E:01E9 (phys 0x993C9..0x993F5, size=45B)
 * 1-2-5 vertical/horizontal step engine (Class 40): fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t step125_fpu_scale_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags)
{
    uint16_t status = 0U;
    uint16_t acc = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_seg; (void)sample_cnt; (void)scale_idx; (void)fp_tmp;
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) - (mode));
    acc = rom_fpu_load_i16(1U, acc);
    fp_acc = (fp_acc * (double)(int16_t)(flags));
    fp_acc = (fp_acc + (double)(int16_t)(buf_off));
    status = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(status);
    return acc;
}

/* ============================================================================
 * 991E:0216 (phys 0x993F6..0x99452, size=93B)
 * 1-2-5 vertical/horizontal step engine (Class 40): fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t step125_fpu_scale_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)fp_tmp;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x991EU, (uint16_t)(0x5ec)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0x991EU, (uint16_t)(0x5ec))) - mem_fpu_rd64_bits(mem_rd64(0x991EU, (uint16_t)(0x5f4))));
    fp_val = (fp_acc);
    fp_acc = mem_fpu_rd32_bits(mem_rd32(0x991EU, (uint16_t)(0x5e8)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(0x991EU, (uint16_t)(0x5e8))) / fp_val);
    slot_idx = (uint16_t)(int16_t)(fp_acc);
    fp_acc = mem_fpu_rd32_bits(mem_rd32(0x991EU, (uint16_t)(0x5fc)));
    fp_val = (mem_fpu_rd32_bits(mem_rd32(0x991EU, (uint16_t)(0x5fc))));
    fp_acc = (double)(int16_t)(wfm_id);
    fp_acc = ((double)(int16_t)(wfm_id) - mem_fpu_rd64_bits(mem_rd64(0x991EU, (uint16_t)(0x5f4))));
    fp_acc = (fp_acc * (double)(int16_t)(slot_idx));
    fp_acc = (fp_acc + fp_val);
    status = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(status);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F7CB_0019(0U);
    return acc;
}

/* ============================================================================
 * 991E:0273 (phys 0x99453..0x994A6, size=84B)
 * 1-2-5 vertical/horizontal step engine (Class 40): fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t step125_fpu_scale_4(uint16_t wfm_id, uint16_t buf_off)
{
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x991EU, (uint16_t)(0x5ec)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0x991EU, (uint16_t)(0x5ec))) - mem_fpu_rd64_bits(mem_rd64(0x991EU, (uint16_t)(0x5f4))));
    fp_val = (fp_acc);
    fp_acc = mem_fpu_rd32_bits(mem_rd32(0x991EU, (uint16_t)(0x5e8)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(0x991EU, (uint16_t)(0x5e8))) / fp_val);
    slot_idx = (uint16_t)(int16_t)(fp_acc);
    acc = (uint16_t)(wfm_id);
    data_reg = (uint16_t)(buf_off);
    acc = (uint16_t)((acc) - (0xC6C0U));
    data_reg = (uint16_t)((data_reg) - (0x2DU));
    acc = rom_fpu_load_i32(2U, acc, data_reg);
    fp_acc = (fp_acc / (double)(int16_t)(slot_idx));
    fp_acc = (fp_acc + mem_fpu_rd64_bits(mem_rd64(0x991EU, (uint16_t)(0x5f4))));
    status = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(status);
    return acc;
}

/* ============================================================================
 * 991E:02C7 (phys 0x994A7..0x99515, size=111B)
 * Parameter DB Class 40 (step125) GET handler
 * ============================================================================ */
uint16_t param_step125_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x991EU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)val_off; (void)val_seg; (void)slot_idx; (void)status; (void)fp_tmp;
    acc = (uint16_t)(attr_id);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(0x991EU, (uint16_t)(0x600))));
    data_reg = (uint16_t)(mem_rd16(0x991EU, (uint16_t)(0x602)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    if ((obj_id) != (0x0U)) { goto L_0308; }
    if ((attr_id) != (0x0U)) { goto L_0300; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
L_02f8:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
    goto L_0330;
L_0300:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    goto L_031e;
L_0308:;
    if ((attr_id) != (0x0U)) { goto L_0317; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4)));
    goto L_02f8;
L_0317:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 4)));
L_031e:;
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
L_0330:;
    return acc;
}

/* ============================================================================
 * 991E:0336 (phys 0x99516..0x9955B, size=70B)
 * Parameter DB Class 40 (step125) SET handler
 * ============================================================================ */
uint16_t param_step125_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x991EU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)val_off; (void)val_seg; (void)slot_idx; (void)status; (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)(attr_id);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    acc = (uint16_t)(((uint16_t)(acc) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(0x991EU, (uint16_t)(0x600))));
    data_reg = (uint16_t)(mem_rd16(0x991EU, (uint16_t)(0x602)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    if ((obj_id) != (0x0U)) { goto L_0369; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    goto L_0376;
L_0369:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 4), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
L_0376:;
    return acc;
}

/* ============================================================================
 * 991E:037C (phys 0x9955C..0x9958A, size=47B)
 * 1-2-5 vertical/horizontal step engine (Class 40): eval
 * ============================================================================ */
uint16_t step125_eval_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x991EU;
    if ((buf_seg) != (0x0U)) { goto L_039f; }
    acc = rom_str_copy(4U, wfm_id, buf_off, 0x620U, 0x991EU);
    acc = (uint16_t)(0x1U);
    goto L_03a7;
L_039f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    acc = (uint16_t)((acc) - (acc));
L_03a7:;
    return acc;
}

/* ============================================================================
 * 991E:03AB (phys 0x9958B..0x995D3, size=73B)
 * 1-2-5 vertical/horizontal step engine (Class 40): format_str (80287 FPU)
 * ============================================================================ */
uint16_t step125_format_str(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x991EU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    if ((buf_seg) != (0x1U)) { goto L_03c0; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    acc = (uint16_t)((acc) - (acc));
    goto L_03f0;
L_03c0:;
    dst_reg = (uint16_t)(buf_seg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x991EU, (uint16_t)(0x604))));
    data_seg = (uint16_t)(mem_rd16(0x991EU, (uint16_t)(0x606)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_fmt(4U, wfm_id, buf_off, 0x624U, 0x991EU);
    acc = (uint16_t)(0x1U);
L_03f0:;
    return acc;
}

/* ============================================================================
 * 991E:03F4 (phys 0x995D4..0x9961B, size=72B)
 * 1-2-5 vertical/horizontal step engine (Class 40): format_str (80287 FPU)
 * ============================================================================ */
uint16_t step125_format_str_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x991EU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    if ((buf_seg) != (0x1U)) { goto L_0409; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    acc = (uint16_t)((acc) - (acc));
    goto L_0438;
L_0409:;
    dst_reg = (uint16_t)(buf_seg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x991EU, (uint16_t)(0x604))));
    data_seg = (uint16_t)(mem_rd16(0x991EU, (uint16_t)(0x606)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_fmt(4U, wfm_id, buf_off, 0x62AU, 0x991EU);
    acc = (uint16_t)(0x1U);
L_0438:;
    return acc;
}

/* ============================================================================
 * 991E:043C (phys 0x9961C..0x99653, size=56B)
 * 1-2-5 vertical/horizontal step engine (Class 40): format_str (80287 FPU)
 * ============================================================================ */
uint16_t step125_format_str_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, data_seg = 0x991EU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(buf_seg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x991EU, (uint16_t)(0x604))));
    data_seg = (uint16_t)(mem_rd16(0x991EU, (uint16_t)(0x606)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_fmt(4U, wfm_id, buf_off, 0x630U, 0x991EU);
    acc = (uint16_t)(0x1U);
    return acc;
}

/* ============================================================================
 * 991E:0474 (phys 0x99654..0x9968B, size=56B)
 * 1-2-5 vertical/horizontal step engine (Class 40): format_str (80287 FPU)
 * ============================================================================ */
uint16_t step125_format_str_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, data_seg = 0x991EU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(buf_seg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x991EU, (uint16_t)(0x604))));
    data_seg = (uint16_t)(mem_rd16(0x991EU, (uint16_t)(0x606)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_fmt(4U, wfm_id, buf_off, 0x636U, 0x991EU);
    acc = (uint16_t)(0x1U);
    return acc;
}

/* ============================================================================
 * 991E:04AC (phys 0x9968C..0x996EF, size=100B)
 * 1-2-5 vertical/horizontal step engine (Class 40): dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t step125_dispatch_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x991EU;
    acc = (uint16_t)(buf_seg);
    if ((uint16_t)(acc) > (uint16_t)(0x2U)) { goto L_0507; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_04c9;
    case 1U: goto L_04de;
    case 2U: goto L_04eb;
    default: break;
    }
L_04c9:;
    acc = rom_str_copy(4U, wfm_id, buf_off, 0x63CU, 0x991EU);
    goto L_0502;
L_04de:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    status = (uint16_t)(0x0U);
    goto L_0507;
L_04eb:;
    acc = rom_sprintf_endptr(5U, wfm_id, buf_off, 0x647U, 0x991EU, 0x1U);
L_0502:;
    status = (uint16_t)(0x1U);
L_0507:;
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * 991E:0510 (phys 0x996F0..0x99737, size=72B)
 * 1-2-5 vertical/horizontal step engine (Class 40): fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t step125_fpu_calc(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x991EU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    if ((buf_seg) != (0x1U)) { goto L_0525; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    acc = (uint16_t)((acc) - (acc));
    goto L_0554;
L_0525:;
    dst_reg = (uint16_t)(buf_seg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x991EU, (uint16_t)(0x608))));
    data_seg = (uint16_t)(mem_rd16(0x991EU, (uint16_t)(0x60a)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_endptr(4U, wfm_id, buf_off, 0x64BU, 0x991EU);
    acc = (uint16_t)(0x1U);
L_0554:;
    return acc;
}

/* ============================================================================
 * 991E:0558 (phys 0x99738..0x99777, size=64B)
 * 1-2-5 vertical/horizontal step engine (Class 40): fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t step125_fpu_scale_5(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)fp_acc; (void)fp_tmp;
    fp_acc = (double)(int16_t)(mem_rd16(0x991EU, (uint16_t)(0x614)));
    fp_val = ((double)(int16_t)(mem_rd16(0x991EU, (uint16_t)(0x614))));
    fp_acc = (double)(int16_t)(wfm_id);
    fp_acc = ((double)(int16_t)(wfm_id) / fp_val);
    acc = rom_fpu_check_exception(0U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x991EU, (uint16_t)(0x60c)));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9E6_00B4(0U);
    status = (uint16_t)(int16_t)(mem_fpu_rd64_bits(mem_rd64(0x991EU, (uint16_t)(0x60c))));
    fp_acc = (double)(int16_t)(status);
    return acc;
}

/* ============================================================================
 * 991E:0598 (phys 0x99778..0x997AC, size=53B)
 * 1-2-5 vertical/horizontal step engine (Class 40): fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t step125_fpu_scale_6(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_off; (void)buf_seg; (void)sample_cnt; (void)fp_tmp;
    fp_acc = (double)(int16_t)(wfm_id);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9E6_0078(0U);
    fp_val = ((double)(int16_t)(wfm_id));
    fp_acc = (double)(int16_t)(mem_rd16(0x991EU, (uint16_t)(0x614)));
    fp_acc = ((double)(int16_t)(mem_rd16(0x991EU, (uint16_t)(0x614))) * fp_val);
    status = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(status);
    return acc;
}

/* ============================================================================
 * C190:040C (phys 0xC1D0C..0xC1D3E, size=51B)
 * LL(1) stack-driven math expression parser: process
 * ============================================================================ */
uint16_t ll1_parser_process(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t acc = 0U;
    mem_wr16(0x2793U, 0x056AU, (uint16_t)(0x1U));
    mem_wr16(0x2793U, 0x056CU, (uint16_t)(0x0U));
    acc = call_bank1_api(0xC190U, 0x0000U, wfm_id, buf_off, buf_seg, 0U); /* wfm_expr_parse_ll1 */
    acc = (uint16_t)(mem_rd16(0x2793U, 0x055EU));
    return acc;
}

/* ============================================================================
 * C190:043F (phys 0xC1D3F..0xC1DA1, size=99B)
 * LL(1) stack-driven math expression parser: process
 * ============================================================================ */
uint16_t ll1_parser_process_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t acc = 0U;
    mem_wr16(0x2793U, 0x056AU, (uint16_t)(0x0U));
    mem_wr16(0x2793U, 0x056CU, (uint16_t)(0x0U));
    acc = call_bank1_api(0xC190U, 0x0000U, wfm_id, buf_off, buf_seg, 0U); /* wfm_expr_parse_ll1 */
    if ((mem_rd16(0x2793U, 0x055EU)) == (0x0U)) { goto L_0497; }
    acc = ll1_parser_coord_5(wfm_id);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(0xC190U, (uint16_t)(0x1980))));
    acc = ll1_parser_set_state(acc, mem_rd16(0xC190U, (uint16_t)(0x1982)));
L_0497:;
    acc = (uint16_t)(mem_rd16(0x2793U, 0x0560U));
    return acc;
}

/* ============================================================================
 * C190:04A2 (phys 0xC1DA2..0xC1E04, size=99B)
 * LL(1) stack-driven math expression parser: process
 * ============================================================================ */
uint16_t ll1_parser_process_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg)
{
    uint16_t acc = 0U;
    mem_wr16(0x2793U, 0x056AU, (uint16_t)(0x0U));
    mem_wr16(0x2793U, 0x056CU, (uint16_t)(0x1U));
    acc = call_bank1_api(0xC190U, 0x0000U, wfm_id, buf_off, buf_seg, 0U); /* wfm_expr_parse_ll1 */
    if ((mem_rd16(0x2793U, 0x055EU)) == (0x0U)) { goto L_04fa; }
    acc = ll1_parser_coord_5(wfm_id);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (mem_rd16(0xC190U, (uint16_t)(0x1980))));
    acc = ll1_parser_set_state(acc, mem_rd16(0xC190U, (uint16_t)(0x1982)));
L_04fa:;
    acc = (uint16_t)(mem_rd16(0x2793U, 0x0560U));
    return acc;
}

/* ============================================================================
 * C190:0505 (phys 0xC1E05..0xC2020, size=540B)
 * LL(1) stack-driven math expression parser: dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t ll1_parser_dispatch(uint16_t wfm_id)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC190U, ext_seg = 0xC190U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)slot_idx;
    acc = (uint16_t)(mem_rd16(0x2793U, 0x0562U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC190U, (uint16_t)(0x1984))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xC190U, (uint16_t)(0x195e))));
    data_reg = (uint16_t)(mem_rd16(0xC190U, (uint16_t)(0x1960)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) - 1U);
    if ((uint16_t)(acc) <= (uint16_t)(0xEU)) { goto L_0535; }
    goto L_071b;
L_0535:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0595;
    case 1U: goto L_05c4;
    case 2U: goto L_05c4;
    case 3U: goto L_05f5;
    case 4U: goto L_071b;
    case 5U: goto L_0612;
    case 6U: goto L_06ca;
    case 7U: goto L_06d3;
    case 8U: goto L_058d;
    case 9U: goto L_055c;
    case 10U: goto L_06ea;
    case 11U: goto L_05aa;
    case 12U: goto L_05f5;
    case 13U: goto L_05f5;
    case 14U: goto L_05f5;
    default: break;
    }
L_055c:;
    if ((mem_rd16(0x2793U, 0x0562U)) != (0x0U)) { goto L_0569; }
    goto L_071b;
L_0569:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 2)))) { goto L_057b; }
    goto L_071b;
L_057b:;
    acc = (uint16_t)(0xAU);
L_0581:;
L_0582:;
    acc = ll1_parser_process_5(0U, 0U);
    goto L_071b;
L_058d:;
    acc = (uint16_t)(0x9U);
    goto L_0581;
L_0595:;
    if ((mem_rd16(0x2793U, 0x0562U)) == (0x0U)) { goto L_05a2; }
    goto L_071b;
L_05a2:;
    acc = (uint16_t)(0x1U);
    goto L_0581;
L_05aa:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((int16_t)(acc) < (int16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 4)))) { goto L_05bc; }
    goto L_071b;
L_05bc:;
    acc = (uint16_t)(0xCU);
    goto L_0581;
L_05c4:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 2)));
    dst_reg = (uint16_t)((dst_reg) - 1U);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (base_reg));
    data_seg = (uint16_t)(status);
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg + 6))) & (0x60U)) != (0U)) { goto L_05dd; }
    goto L_071b;
L_05dd:;
    acc = ll1_parser_process_5(wfm_id, 0x1U);
    acc = (uint16_t)(0x2U);
L_05ef:;
    goto L_0582;
L_05f5:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 2)));
    dst_reg = (uint16_t)((dst_reg) - 1U);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (base_reg));
    data_seg = (uint16_t)(status);
    cmp_lhs = (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 6))) & (0x60U)); cmp_rhs = 0U;
L_0609:;
    if ((cmp_lhs) != (cmp_rhs)) { goto L_060e; }
    goto L_071b;
L_060e:;
    acc = (uint16_t)((acc) - (acc));
    goto L_05ef;
L_0612:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 2)));
    dst_reg = (uint16_t)((dst_reg) - 1U);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (base_reg));
    data_seg = (uint16_t)(status);
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg + 6))) & (0x30U)) == (0U)) { goto L_0638; }
    acc = ll1_parser_process_5(0x6U, 0xFFFFU);
L_0638:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 2)));
    dst_reg = (uint16_t)((dst_reg) - 1U);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (base_reg));
    data_seg = (uint16_t)(status);
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg + 6))) & (0x31U)) == (0U)) { goto L_065e; }
    acc = ll1_parser_process_5(0x6U, 0x7U);
L_065e:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 2)));
    dst_reg = (uint16_t)((dst_reg) - 1U);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (base_reg));
    data_seg = (uint16_t)(status);
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg + 6))) & (0x32U)) == (0U)) { goto L_0684; }
    acc = ll1_parser_process_5(0x6U, 0x27U);
L_0684:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 2)));
    dst_reg = (uint16_t)((dst_reg) - 1U);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (base_reg));
    data_seg = (uint16_t)(status);
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg + 6))) & (0x34U)) == (0U)) { goto L_06aa; }
    acc = ll1_parser_process_5(0x6U, 0x47U);
L_06aa:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 2)));
    dst_reg = (uint16_t)((dst_reg) - 1U);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (base_reg));
    data_seg = (uint16_t)(status);
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg + 6))) & (0x38U)) == (0U)) { goto L_071b; }
    acc = (uint16_t)(0x6U);
    goto L_0581;
L_06ca:;
    acc = (uint16_t)(0x7U);
    goto L_0581;
L_06d3:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 2)));
    dst_reg = (uint16_t)((dst_reg) - 1U);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (base_reg));
    data_seg = (uint16_t)(status);
    cmp_lhs = (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 6))) & (0xA0U)); cmp_rhs = 0U;
    goto L_0609;
L_06ea:;
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 2)));
    dst_reg = (uint16_t)((dst_reg) - 1U);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (base_reg));
    data_seg = (uint16_t)(status);
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg + 6))) & (0x20U)) == (0U)) { goto L_071b; }
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0702:;
    if ((int16_t)(src_reg) >= (int16_t)(mem_rd16(0x2793U, 0x056EU))) { goto L_071b; }
    acc = ll1_parser_process_5(0xBU, src_reg);
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0702;
L_071b:;
    return acc;
}

/* ============================================================================
 * C190:0721 (phys 0xC2021..0xC2069, size=73B)
 * LL(1) stack-driven math expression parser: process
 * ============================================================================ */
uint16_t ll1_parser_process_4(void)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0xC190U;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0728:;
    if ((int16_t)(src_reg) >= (int16_t)(0x10U)) { goto L_0766; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC190U, (uint16_t)(0x1986))));
    data_seg = (uint16_t)(mem_rd16(0xC190U, (uint16_t)(0x1988)));
    acc = ll1_parser_eval_3(mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC190U, (uint16_t)(0x1986))));
    data_seg = (uint16_t)(mem_rd16(0xC190U, (uint16_t)(0x1988)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0728;
L_0766:;
    return acc;
}

/* ============================================================================
 * C190:076A (phys 0xC206A..0xC20E3, size=122B)
 * LL(1) stack-driven math expression parser: process
 * ============================================================================ */
uint16_t ll1_parser_process_5(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC190U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = ll1_parser_get_state_2();
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) | (data_reg));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0795; }
    mem_wr16(0x2793U, 0x055EU, (uint16_t)(0x9U));
    mem_wr16(0x2793U, 0x0560U, (uint16_t)(0xA0U));
    goto L_07de;
L_0795:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(wfm_id);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(buf_off);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    dst_reg = (uint16_t)(wfm_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC190U, (uint16_t)(0x1986))));
    data_seg = (uint16_t)(mem_rd16(0xC190U, (uint16_t)(0x1988)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x15), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x17), (uint16_t)(data_reg));
    dst_reg = (uint16_t)(wfm_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC190U, (uint16_t)(0x1986))));
    data_seg = (uint16_t)(mem_rd16(0xC190U, (uint16_t)(0x1988)));
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
L_07de:;
    return acc;
}

/* ============================================================================
 * C190:07E4 (phys 0xC20E4..0xC20EC, size=9B)
 * LL(1) stack-driven math expression parser: get_state
 * ============================================================================ */
uint16_t ll1_parser_get_state(void)
{
    uint16_t acc = 0U;
    return acc;
}

/* ============================================================================
 * C190:07ED (phys 0xC20ED..0xC2113, size=39B)
 * LL(1) stack-driven math expression parser: process
 * ============================================================================ */
uint16_t ll1_parser_process_6(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)slot_idx; (void)status;
    acc = (uint16_t)(wfm_id);
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(buf_off);
    status = (uint16_t)(acc);
    acc = ll1_parser_dispatch_2(frame_bp - 0x19, 0x1130U);
    return acc;
}

/* ============================================================================
 * C190:0814 (phys 0xC2114..0xC21C8, size=181B)
 * LL(1) stack-driven math expression parser: dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t ll1_parser_dispatch_2(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC190U, ext_seg = 0xC190U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)wfm_id; (void)buf_off;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC190U, (uint16_t)(0x1986))));
    data_seg = (uint16_t)(mem_rd16(0xC190U, (uint16_t)(0x1988)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) - (0x4U));
    if ((uint16_t)(acc) > (uint16_t)(0xBU)) { goto L_0898; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0868;
    case 1U: goto L_0898;
    case 2U: goto L_0898;
    case 3U: goto L_0868;
    case 4U: goto L_0874;
    case 5U: goto L_0898;
    case 6U: goto L_0898;
    case 7U: goto L_0898;
    case 8U: goto L_0898;
    case 9U: goto L_0868;
    case 10U: goto L_0868;
    case 11U: goto L_0868;
    default: break;
    }
L_0868:;
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) | (slot_idx));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_08c0; }
L_0870:;
    acc = (uint16_t)((acc) - (acc));
    goto L_08c3;
L_0874:;
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) | (slot_idx));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0870; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = param_wfm_store_get(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), 0xDU, frame_bp - 2, 0x1130U);
    acc = (uint16_t)(status);
    goto L_08c3;
L_0898:;
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) | (slot_idx));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0870; }
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((acc) == (mem_rd16(ext_seg, (uint16_t)(src_reg + 2)))) { goto L_08c0; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 6)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 6) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x15)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x17)));
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    goto L_0898;
L_08c0:;
    acc = (uint16_t)(0x1U);
L_08c3:;
    return acc;
}

/* ============================================================================
 * C190:08C9 (phys 0xC21C9..0xC2390, size=456B)
 * LL(1) stack-driven math expression parser: dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t ll1_parser_dispatch_3(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC190U, ext_seg = 0xC190U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = (uint16_t)(mem_rd16(0x2793U, 0x0562U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC190U, (uint16_t)(0x1984))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xC190U, (uint16_t)(0x195e))));
    data_reg = (uint16_t)(mem_rd16(0xC190U, (uint16_t)(0x1960)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) - (0x2U));
    if ((uint16_t)(acc) <= (uint16_t)(0xDU)) { goto L_08fd; }
    goto L_0a8b;
L_08fd:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0a35;
    case 1U: goto L_0a35;
    case 2U: goto L_0a35;
    case 3U: goto L_0a8b;
    case 4U: goto L_0a57;
    case 5U: goto L_0a35;
    case 6U: goto L_0a35;
    case 7U: goto L_0922;
    case 8U: goto L_0a84;
    case 9U: goto L_097d;
    case 10U: goto L_0a4f;
    case 11U: goto L_0a35;
    case 12U: goto L_0a35;
    case 13U: goto L_0a35;
    default: break;
    }
L_0922:;
    acc = ll1_parser_eval();
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_092e; }
    goto L_0a8b;
L_092e:;
    acc = (uint16_t)(mem_rd16(0x2793U, 0x0562U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC190U, (uint16_t)(0x1984))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xC190U, (uint16_t)(0x195e))));
    data_reg = (uint16_t)(mem_rd16(0xC190U, (uint16_t)(0x1960)));
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    acc = (uint16_t)(0x1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xa)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    src_reg = (uint16_t)((src_reg) - 1U);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (dst_reg));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 6)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    goto L_0a8b;
L_097d:;
    acc = ll1_parser_eval();
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0989; }
    goto L_0a8b;
L_0989:;
    acc = (uint16_t)(mem_rd16(0x2793U, 0x0562U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC190U, (uint16_t)(0x1984))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xC190U, (uint16_t)(0x195e))));
    data_reg = (uint16_t)(mem_rd16(0xC190U, (uint16_t)(0x1960)));
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) + (0x4U));
    acc = param_ro_info_get(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x3U, acc, data_reg);
    acc = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) + (0x6U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = param_ro_info_get(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0xAU, acc, cur_val);
    acc = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) + (0x8U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = param_ro_info_get(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0xBU, acc, cur_val);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    if ((acc) != (0x1U)) { goto L_0a12; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xa), (uint16_t)(0x1U));
    goto L_0a2d;
L_0a12:;
    acc = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) + (0xAU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = param_ro_info_get(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x10U, acc, cur_val);
L_0a2d:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x1U));
L_0a35:;
    if ((mem_rd16(0x2793U, 0x056AU)) != (0x0U)) { goto L_0a8b; }
    acc = ll1_parser_copy_buf_2(wfm_id, buf_off);
    goto L_0a8b;
L_0a4f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 2))) + 1U));
    goto L_0a8b;
L_0a57:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    dst_reg = (uint16_t)((dst_reg) - 1U);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (src_reg));
    data_seg = (uint16_t)(status);
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg + 6))) & (0x30U)) != (0U)) { goto L_0a35; }
    base_reg = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(base_reg + 2)));
    dst_reg = (uint16_t)((dst_reg) - 1U);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (base_reg));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    goto L_0a35;
L_0a84:;
    mem_wr16(0x2793U, 0x0562U, (uint16_t)((mem_rd16(0x2793U, 0x0562U)) - 1U));
L_0a8b:;
    return acc;
}

/* ============================================================================
 * C190:0A91 (phys 0xC2391..0xC23C2, size=50B)
 * LL(1) stack-driven math expression parser: eval
 * ============================================================================ */
uint16_t ll1_parser_eval(void)
{
    uint16_t acc = 0U;
    mem_wr16(0x2793U, 0x0562U, (uint16_t)((mem_rd16(0x2793U, 0x0562U)) + 1U));
    acc = (uint16_t)(mem_rd16(0x2793U, 0x0562U));
    if ((int16_t)(acc) < (int16_t)(0x14U)) { goto L_0abc; }
    mem_wr16(0x2793U, 0x0562U, (uint16_t)((mem_rd16(0x2793U, 0x0562U)) - 1U));
    mem_wr16(0x2793U, 0x055EU, (uint16_t)(0x9U));
    mem_wr16(0x2793U, 0x0560U, (uint16_t)(0xA0U));
    acc = (uint16_t)((acc) - (acc));
    goto L_0abf;
L_0abc:;
    acc = (uint16_t)(0x1U);
L_0abf:;
    return acc;
}

/* ============================================================================
 * C190:0AC3 (phys 0xC23C3..0xC242A, size=104B)
 * LL(1) stack-driven math expression parser: init_fields
 * ============================================================================ */
uint16_t ll1_parser_init_fields(void)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0xC190U;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0aca:;
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_0b04; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC190U, (uint16_t)(0x1980))));
    data_seg = (uint16_t)(mem_rd16(0xC190U, (uint16_t)(0x1982)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC190U, (uint16_t)(0x198a))));
    data_seg = (uint16_t)(mem_rd16(0xC190U, (uint16_t)(0x198c)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0aca;
L_0b04:;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0b06:;
    if ((int16_t)(src_reg) >= (int16_t)(0x10U)) { goto L_0b27; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC190U, (uint16_t)(0x1986))));
    data_seg = (uint16_t)(mem_rd16(0xC190U, (uint16_t)(0x1988)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0b06;
L_0b27:;
    return acc;
}

/* ============================================================================
 * C190:0B2B (phys 0xC242B..0xC246B, size=65B)
 * LL(1) stack-driven math expression parser: eval
 * ============================================================================ */
uint16_t ll1_parser_eval_2(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC190U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) | (buf_off));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0b41; }
    acc = (uint16_t)((acc) - (acc));
    data_reg = (uint16_t)(acc);
    goto L_0b66;
L_0b41:;
    acc = (uint16_t)(wfm_id);
    data_reg = (uint16_t)(buf_off);
L_0b47:;
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x15)));
    acc = (uint16_t)((acc) | (mem_rd16(data_seg, (uint16_t)(dst_reg + 0x17))));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0b60; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x15)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x17)));
    goto L_0b47;
L_0b60:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
L_0b66:;
    return acc;
}

/* ============================================================================
 * C190:0B6C (phys 0xC246C..0xC2543, size=216B)
 * LL(1) stack-driven math expression parser: copy_buf
 * ============================================================================ */
uint16_t ll1_parser_copy_buf(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC190U, ext_seg = 0xC190U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)scale_idx; (void)mode; (void)cur_val; (void)tmp_val;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    acc = ll1_parser_get_state_2();
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) | (data_reg));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0ba6; }
    mem_wr16(0x2793U, 0x055EU, (uint16_t)(0x9U));
    mem_wr16(0x2793U, 0x0560U, (uint16_t)(0xA0U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x12) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1U));
    goto L_0c38;
L_0ba6:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(buf_seg);
    acc = (uint16_t)((acc) + (0x2U));
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) + (0x2U));
    acc = rom_memcpy_ds(5U, acc, status, acc, sample_cnt, 0x8U);
    acc = (uint16_t)(buf_seg);
    acc = (uint16_t)((acc) + (0xAU));
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) + (0xAU));
    acc = rom_str_copy(4U, acc, status, acc, sample_cnt);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x15), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x17), (uint16_t)(0x0U));
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) | (buf_off));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0c0a; }
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    goto L_0c3e;
L_0c0a:;
    acc = (uint16_t)(wfm_id);
    data_reg = (uint16_t)(buf_off);
L_0c10:;
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x15)));
    acc = (uint16_t)((acc) | (mem_rd16(data_seg, (uint16_t)(dst_reg + 0x17))));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0c29; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x15)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x17)));
    goto L_0c10;
L_0c29:;
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x15), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x17), (uint16_t)(data_reg));
L_0c38:;
    acc = (uint16_t)(wfm_id);
    data_reg = (uint16_t)(buf_off);
L_0c3e:;
    return acc;
}

/* ============================================================================
 * C190:0C44 (phys 0xC2544..0xC25DD, size=154B)
 * LL(1) stack-driven math expression parser: process
 * ============================================================================ */
uint16_t ll1_parser_process_7(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC190U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) | (buf_off));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0cc0; }
    acc = (uint16_t)(wfm_id);
    data_reg = (uint16_t)(buf_off);
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    tmp_val = (uint16_t)(0x0U);
    cur_val = (uint16_t)(0x0U);
L_0c6a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x15)));
    acc = (uint16_t)((acc) | (mem_rd16(data_seg, (uint16_t)(dst_reg + 0x17))));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0c8f; }
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x15)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x17)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    goto L_0c6a;
L_0c8f:;
    acc = (uint16_t)(tmp_val);
    acc = (uint16_t)((acc) | (cur_val));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0ca6; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x15), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x17), (uint16_t)(0x0U));
    goto L_0cb0;
L_0ca6:;
    wfm_id = (uint16_t)(0x0U);
    buf_off = (uint16_t)(0x0U);
L_0cb0:;
    acc = ll1_parser_eval_3(slot_idx, status);
    goto L_0cd2;
L_0cc0:;
    mem_wr16(0x2793U, 0x055EU, (uint16_t)(0x7U));
    mem_wr16(0x2793U, 0x0560U, (uint16_t)(0x293U));
L_0cd2:;
    acc = (uint16_t)(wfm_id);
    data_reg = (uint16_t)(buf_off);
    return acc;
}

/* ============================================================================
 * C190:0CDE (phys 0xC25DE..0xC25F9, size=28B)
 * LL(1) stack-driven math expression parser: get_state
 * ============================================================================ */
uint16_t ll1_parser_get_state_2(void)
{
    uint16_t acc = 0U;
    acc = rom_sub_F0BB_01A7(2U, mem_rd16(0x2887U, 0x0000U), 0x19U);
    return acc;
}

/* ============================================================================
 * C190:0CFA (phys 0xC25FA..0xC2638, size=63B)
 * LL(1) stack-driven math expression parser: eval
 * ============================================================================ */
uint16_t ll1_parser_eval_3(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC190U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
L_0d02:;
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) | (buf_off));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0d33; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x15)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x17)));
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = rom_sub_F0BB_032A(2U, dst_reg, buf_off);
    acc = (uint16_t)(slot_idx);
    data_reg = (uint16_t)(status);
    wfm_id = (uint16_t)(acc);
    buf_off = (uint16_t)(data_reg);
    goto L_0d02;
L_0d33:;
    return acc;
}

/* ============================================================================
 * C190:0D39 (phys 0xC2639..0xC2697, size=95B)
 * LL(1) stack-driven math expression parser: process
 * ============================================================================ */
uint16_t ll1_parser_process_8(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC190U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)wfm_id; (void)buf_off; (void)slot_idx; (void)status;
    acc = (uint16_t)(buf_seg);
    data_reg = (uint16_t)(sample_cnt);
L_0d47:;
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) | (data_reg));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0d8f; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (0x1U)) { goto L_0d84; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = ll1_parser_copy_buf(mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), dst_reg, data_reg, frame_bp - 6, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    if ((cur_val) == (0x0U)) { goto L_0d84; }
    acc = (uint16_t)((acc) - (acc));
    goto L_0d92;
L_0d84:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x15)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x17)));
    goto L_0d47;
L_0d8f:;
    acc = (uint16_t)(0x1U);
L_0d92:;
    return acc;
}

/* ============================================================================
 * C190:0D98 (phys 0xC2698..0xC26F9, size=98B)
 * LL(1) stack-driven math expression parser: eval
 * ============================================================================ */
uint16_t ll1_parser_eval_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC190U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    src_reg = (uint16_t)((src_reg) - (src_reg));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    acc = (uint16_t)(wfm_id);
    data_reg = (uint16_t)(buf_off);
L_0dae:;
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) | (data_reg));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0df4; }
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) + (0xAU));
    acc = rom_str_len(2U, acc, data_reg);
    dst_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) + (dst_reg));
    if ((int16_t)(src_reg) >= (int16_t)(scale_idx)) { goto L_0df4; }
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) + (0xAU));
    acc = rom_sub_F98B_0000(4U, buf_seg, sample_cnt, acc, status);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x15)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x17)));
    goto L_0dae;
L_0df4:;
    return acc;
}

/* ============================================================================
 * C190:0DFA (phys 0xC26FA..0xC271E, size=37B)
 * LL(1) stack-driven math expression parser: set_state
 * ============================================================================ */
uint16_t ll1_parser_set_state(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC190U;
    (void)wfm_id; (void)buf_off;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = ll1_parser_eval_3(mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    return acc;
}

/* ============================================================================
 * C190:0E1F (phys 0xC271F..0xC27C7, size=169B)
 * LL(1) stack-driven math expression parser: copy_buf
 * ============================================================================ */
uint16_t ll1_parser_copy_buf_2(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC190U, ext_seg = 0xC190U;
    acc = (uint16_t)(mem_rd16(0x2793U, 0x0568U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC190U, (uint16_t)(0x1996))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC190U, (uint16_t)(0x1992))));
    data_seg = (uint16_t)(mem_rd16(0xC190U, (uint16_t)(0x1994)));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x2U));
    acc = (uint16_t)(mem_rd16(0x2793U, 0x0568U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC190U, (uint16_t)(0x1996))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xC190U, (uint16_t)(0x1992))));
    data_reg = (uint16_t)(mem_rd16(0xC190U, (uint16_t)(0x1994)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0x2U));
    acc = rom_memcpy_ds(5U, acc, data_reg, acc, buf_off, 0x8U);
    acc = (uint16_t)(mem_rd16(0x2793U, 0x0568U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC190U, (uint16_t)(0x1996))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC190U, (uint16_t)(0x1992))));
    data_seg = (uint16_t)(mem_rd16(0xC190U, (uint16_t)(0x1994)));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(ext_seg, (uint16_t)(src_reg + 0xa))) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0xa), (uint8_t)((uint8_t)(acc & 0xFFU)));
    mem_wr16(0x2793U, 0x0568U, (uint16_t)((mem_rd16(0x2793U, 0x0568U)) + 1U));
    acc = (uint16_t)(mem_rd16(0x2793U, 0x0568U));
    if ((acc) != (0x14U)) { goto L_0ec4; }
    mem_wr16(0x2793U, 0x055EU, (uint16_t)(0x9U));
    mem_wr16(0x2793U, 0x0560U, (uint16_t)(0xA0U));
    mem_wr16(0x2793U, 0x0568U, (uint16_t)((mem_rd16(0x2793U, 0x0568U)) - 1U));
L_0ec4:;
    return acc;
}

/* ============================================================================
 * C190:0EC8 (phys 0xC27C8..0xC2857, size=144B)
 * LL(1) stack-driven math expression parser: copy_buf
 * ============================================================================ */
uint16_t ll1_parser_copy_buf_3(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC190U, ext_seg = 0xC190U;
    if ((int16_t)(mem_rd16(0x2793U, 0x0568U)) <= (int16_t)(0x0U)) { goto L_0f52; }
    mem_wr16(0x2793U, 0x0568U, (uint16_t)((mem_rd16(0x2793U, 0x0568U)) - 1U));
    acc = (uint16_t)(mem_rd16(0x2793U, 0x0568U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC190U, (uint16_t)(0x1996))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0xC190U, (uint16_t)(0x1992))));
    ext_seg = (uint16_t)(mem_rd16(0xC190U, (uint16_t)(0x1994)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x2793U, 0x0568U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC190U, (uint16_t)(0x1996))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xC190U, (uint16_t)(0x1992))));
    data_reg = (uint16_t)(mem_rd16(0xC190U, (uint16_t)(0x1994)));
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)(base_reg);
    acc = (uint16_t)((acc) + (0x2U));
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x2U));
    acc = rom_memcpy_ds(5U, acc, buf_off, acc, data_reg, 0x8U);
    acc = (uint16_t)(mem_rd16(0x2793U, 0x0568U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC190U, (uint16_t)(0x1996))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0xC190U, (uint16_t)(0x1992))));
    ext_seg = (uint16_t)(mem_rd16(0xC190U, (uint16_t)(0x1994)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(ext_seg, (uint16_t)(src_reg + 0xa))) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 0xa), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = (uint16_t)(0x1U);
    goto L_0f54;
L_0f52:;
    acc = (uint16_t)((acc) - (acc));
L_0f54:;
    return acc;
}

/* ============================================================================
 * C190:0F58 (phys 0xC2858..0xC28BC, size=101B)
 * LL(1) stack-driven math expression parser: eval
 * ============================================================================ */
uint16_t ll1_parser_eval_5(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t acc = 0U, dst_reg = 0U, data_seg = 0xC190U;
    dst_reg = (uint16_t)(mem_rd16(0x2793U, 0x0564U));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC190U, (uint16_t)(0x1998))));
    data_seg = (uint16_t)(mem_rd16(0xC190U, (uint16_t)(0x199a)));
    acc = (uint16_t)(buf_off);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    data_seg = (uint16_t)(mem_rd16(0xC190U, (uint16_t)(0x1950)));
    dst_reg = (uint16_t)(mem_rd16(0x2793U, 0x0564U));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC190U, (uint16_t)(0x1998))));
    data_seg = (uint16_t)(mem_rd16(0xC190U, (uint16_t)(0x199a)));
    acc = (uint16_t)(wfm_id);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(0x2793U, 0x0564U, (uint16_t)((mem_rd16(0x2793U, 0x0564U)) + 1U));
    acc = (uint16_t)(mem_rd16(0x2793U, 0x0564U));
    if ((acc) != (0x14U)) { goto L_0fb9; }
    mem_wr16(0x2793U, 0x055EU, (uint16_t)(0x9U));
    mem_wr16(0x2793U, 0x0560U, (uint16_t)(0xA0U));
    mem_wr16(0x2793U, 0x0564U, (uint16_t)((mem_rd16(0x2793U, 0x0564U)) - 1U));
L_0fb9:;
    return acc;
}

/* ============================================================================
 * C190:0FBD (phys 0xC28BD..0xC28FE, size=66B)
 * LL(1) stack-driven math expression parser: eval
 * ============================================================================ */
uint16_t ll1_parser_eval_6(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC190U, ext_seg = 0xC190U;
    (void)wfm_id; (void)buf_off;
    mem_wr16(0x2793U, 0x0564U, (uint16_t)((mem_rd16(0x2793U, 0x0564U)) - 1U));
    src_reg = (uint16_t)(mem_rd16(0x2793U, 0x0564U));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0xC190U, (uint16_t)(0x1998))));
    ext_seg = (uint16_t)(mem_rd16(0xC190U, (uint16_t)(0x199a)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(acc));
    src_reg = (uint16_t)(mem_rd16(0x2793U, 0x0564U));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0xC190U, (uint16_t)(0x1998))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * C190:0FFF (phys 0xC28FF..0xC294C, size=78B)
 * LL(1) stack-driven math expression parser: process
 * ============================================================================ */
uint16_t ll1_parser_process_9(uint16_t wfm_id)
{
    uint16_t acc = 0U, dst_reg = 0U, data_seg = 0xC190U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    dst_reg = (uint16_t)(wfm_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC190U, (uint16_t)(0x1980))));
    data_seg = (uint16_t)(mem_rd16(0xC190U, (uint16_t)(0x1982)));
    acc = ll1_parser_dispatch_4(mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_102b; }
    acc = (uint16_t)(0x1U);
    goto L_1049;
L_102b:;
    dst_reg = (uint16_t)(wfm_id);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC190U, (uint16_t)(0x198a))));
    data_seg = (uint16_t)(mem_rd16(0xC190U, (uint16_t)(0x198c)));
    acc = ll1_parser_dispatch_4(mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
L_1049:;
    return acc;
}

/* ============================================================================
 * C190:104D (phys 0xC294D..0xC29D9, size=141B)
 * LL(1) stack-driven math expression parser: dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t ll1_parser_dispatch_4(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC190U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
L_1055:;
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) | (buf_off));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_109c; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    acc = (uint16_t)((acc) - 1U);
    if ((uint16_t)(acc) > (uint16_t)(0xCU)) { goto L_108b; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_109c;
    case 1U: goto L_108b;
    case 2U: goto L_10d1;
    case 3U: goto L_10d1;
    case 4U: goto L_108b;
    case 5U: goto L_108b;
    case 6U: goto L_108b;
    case 7U: goto L_10d1;
    case 8U: goto L_108b;
    case 9U: goto L_108b;
    case 10U: goto L_10a0;
    case 11U: goto L_108b;
    case 12U: goto L_10d1;
    default: break;
    }
L_108b:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x15)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x17)));
    wfm_id = (uint16_t)(acc);
    buf_off = (uint16_t)(data_reg);
    goto L_1055;
L_109c:;
    acc = (uint16_t)((acc) - (acc));
    goto L_10d4;
L_10a0:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = param_ro_info_get(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), 0xEU, frame_bp - 2, 0x1130U);
    acc = param_ro_info_get(status, 0x7U, frame_bp - 4, 0x1130U);
    if ((slot_idx) != (0x1U)) { goto L_108b; }
L_10d1:;
    acc = (uint16_t)(0x1U);
L_10d4:;
    return acc;
}

/* ============================================================================
 * C190:10DA (phys 0xC29DA..0xC2A5F, size=134B)
 * LL(1) stack-driven math expression parser: process
 * ============================================================================ */
uint16_t ll1_parser_process_10(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0xC190U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    src_reg = (uint16_t)(wfm_id);
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC190U, (uint16_t)(0x198a))));
    data_seg = (uint16_t)(mem_rd16(0xC190U, (uint16_t)(0x198c)));
    acc = ll1_parser_dispatch_4(mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_1110; }
    if ((buf_off) != (0x3U)) { goto L_1115; }
    if ((sample_cnt) == (0x0U)) { goto L_1115; }
L_1110:;
    acc = (uint16_t)(0x1U);
    goto L_1117;
L_1115:;
    acc = (uint16_t)((acc) - (acc));
L_1117:;
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC190U, (uint16_t)(0x1980))));
    data_seg = (uint16_t)(mem_rd16(0xC190U, (uint16_t)(0x1982)));
    acc = ll1_parser_dispatch_4(mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_1147; }
    if ((buf_seg) != (0x3U)) { goto L_114c; }
    if ((sample_cnt) == (0x0U)) { goto L_114c; }
L_1147:;
    acc = (uint16_t)(0x1U);
    goto L_114e;
L_114c:;
    acc = (uint16_t)((acc) - (acc));
L_114e:;
    if ((acc) != (status)) { goto L_1158; }
    acc = (uint16_t)(0x1U);
    goto L_115a;
L_1158:;
    acc = (uint16_t)((acc) - (acc));
L_115a:;
    return acc;
}

/* ============================================================================
 * C190:1160 (phys 0xC2A60..0xC2AF1, size=146B)
 * LL(1) stack-driven math expression parser: coord
 * ============================================================================ */
uint16_t ll1_parser_coord(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = call_bank1_api(0xAAE8U, 0x026EU, 0x3U, 0U, 0U, 0U); /* param_db_batch_op */
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_118c; }
    mem_wr16(0x2793U, 0x055EU, (uint16_t)(0x5U));
    mem_wr16(0x2793U, 0x0560U, (uint16_t)(0xA0U));
    goto L_11ec;
L_118c:;
    acc = ll1_parser_copy_buf_3(mem_rd16(0xC190U, (uint16_t)(0x199c)), mem_rd16(0xC190U, (uint16_t)(0x199e)));
    acc = param_trig_source_set(src_reg, 0x2U, mem_rd16(0xC190U, (uint16_t)(0x19a0)), mem_rd16(0xC190U, (uint16_t)(0x19a2)));
    acc = param_ro_info_get(mem_rd16(0x2793U, 0x0236U), 0x3U, frame_bp - 2, 0x1130U);
    if ((status) != (0x2U)) { goto L_11df; }
    acc = ll1_parser_process_16(src_reg, 0x9U);
    goto L_11e9;
L_11df:;
    acc = ll1_parser_process_15(src_reg, 0x9U);
L_11e9:;
L_11ec:;
    return acc;
}

/* ============================================================================
 * C190:11F2 (phys 0xC2AF2..0xC2B4A, size=89B)
 * LL(1) stack-driven math expression parser: process
 * ============================================================================ */
uint16_t ll1_parser_process_11(void)
{
    uint16_t acc = 0U, src_reg = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = ll1_parser_copy_buf_3(mem_rd16(0xC190U, (uint16_t)(0x199c)), mem_rd16(0xC190U, (uint16_t)(0x199e)));
    acc = (uint16_t)(mem_rd16(0x2793U, 0x0236U));
    if ((acc) != (0x2U)) { goto L_1247; }
    acc = call_bank1_api(0xAAE8U, 0x026EU, 0x3U, 0U, 0U, 0U); /* param_db_batch_op */
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_123b; }
    mem_wr16(0x2793U, 0x055EU, (uint16_t)(0x5U));
    mem_wr16(0x2793U, 0x0560U, (uint16_t)(0xA0U));
    goto L_1247;
L_123b:;
    acc = ll1_parser_process_15(src_reg, 0U);
L_1247:;
    return acc;
}

/* ============================================================================
 * C190:124B (phys 0xC2B4B..0xC2BA9, size=95B)
 * LL(1) stack-driven math expression parser: process
 * ============================================================================ */
uint16_t ll1_parser_process_12(void)
{
    uint16_t acc = 0U, src_reg = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = call_bank1_api(0xAAE8U, 0x026EU, 0x3U, 0U, 0U, 0U); /* param_db_batch_op */
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_1276; }
    mem_wr16(0x2793U, 0x055EU, (uint16_t)(0x5U));
    mem_wr16(0x2793U, 0x0560U, (uint16_t)(0xA0U));
    goto L_12a6;
L_1276:;
    acc = ll1_parser_copy_buf_3(mem_rd16(0xC190U, (uint16_t)(0x199c)), mem_rd16(0xC190U, (uint16_t)(0x199e)));
    acc = (uint16_t)(mem_rd16(0x2793U, 0x0236U));
    if ((acc) != (0x1U)) { goto L_1299; }
    acc = (uint16_t)(0x3U);
    goto L_129c;
L_1299:;
    acc = (uint16_t)(0x2U);
L_129c:;
    acc = ll1_parser_process_16(src_reg, acc);
L_12a6:;
    return acc;
}

/* ============================================================================
 * C190:12AA (phys 0xC2BAA..0xC2C08, size=95B)
 * LL(1) stack-driven math expression parser: process
 * ============================================================================ */
uint16_t ll1_parser_process_13(void)
{
    uint16_t acc = 0U, src_reg = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = call_bank1_api(0xAAE8U, 0x026EU, 0x3U, 0U, 0U, 0U); /* param_db_batch_op */
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_12d5; }
    mem_wr16(0x2793U, 0x055EU, (uint16_t)(0x5U));
    mem_wr16(0x2793U, 0x0560U, (uint16_t)(0xA0U));
    goto L_1305;
L_12d5:;
    acc = ll1_parser_copy_buf_3(mem_rd16(0xC190U, (uint16_t)(0x199c)), mem_rd16(0xC190U, (uint16_t)(0x199e)));
    acc = (uint16_t)(mem_rd16(0x2793U, 0x0236U));
    if ((acc) != (0x1U)) { goto L_12f8; }
    acc = (uint16_t)(0x4U);
    goto L_12fb;
L_12f8:;
    acc = (uint16_t)(0x5U);
L_12fb:;
    acc = ll1_parser_process_16(src_reg, acc);
L_1305:;
    return acc;
}

/* ============================================================================
 * C190:1309 (phys 0xC2C09..0xC2C67, size=95B)
 * LL(1) stack-driven math expression parser: process
 * ============================================================================ */
uint16_t ll1_parser_process_14(void)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U;
    acc = ll1_parser_eval_6(frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x2793U, 0x056CU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = param_trace_desc_set(mem_rd16(0x2793U, 0x0570U), mem_rd16(0xC190U, (uint16_t)(dst_reg + 0x1f94)), frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x2793U, 0x056CU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = param_trace_desc_set(mem_rd16(0x2793U, 0x0570U), mem_rd16(0xC190U, (uint16_t)(dst_reg + 0x1f98)), frame_bp - 2, 0x1130U);
    return acc;
}

/* ============================================================================
 * C190:1368 (phys 0xC2C68..0xC2CE5, size=126B)
 * LL(1) stack-driven math expression parser: coord
 * ============================================================================ */
uint16_t ll1_parser_coord_2(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = call_bank1_api(0xAAE8U, 0x026EU, 0x8U, 0U, 0U, 0U); /* param_db_batch_op */
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_1396; }
    mem_wr16(0x2793U, 0x055EU, (uint16_t)(0x6U));
    mem_wr16(0x2793U, 0x0560U, (uint16_t)(0xA0U));
    goto L_13e0;
L_1396:;
    acc = ll1_parser_copy_buf_3(mem_rd16(0xC190U, (uint16_t)(0x199c)), mem_rd16(0xC190U, (uint16_t)(0x199e)));
    acc = fpu_const_process(mem_rd16(0x2793U, 0x0236U), 0x2U, frame_bp - 4, 0x1130U);
    acc = param_math_dep_set(src_reg, 0x4U, slot_idx, status);
    acc = ll1_parser_process_17(src_reg, 0x4U);
L_13e0:;
    return acc;
}

/* ============================================================================
 * C190:13E6 (phys 0xC2CE6..0xC2DD7, size=242B)
 * LL(1) stack-driven math expression parser: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t ll1_parser_fpu_calc(void)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC190U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)attr_val; (void)limit_val; (void)fp_tmp;
    acc = call_bank1_api(0xAAE8U, 0x026EU, 0x8U, 0U, 0U, 0U); /* param_db_batch_op */
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_1415; }
    mem_wr16(0x2793U, 0x055EU, (uint16_t)(0x6U));
    mem_wr16(0x2793U, 0x0560U, (uint16_t)(0xA0U));
    goto L_14d2;
L_1415:;
    step_cnt = (uint16_t)(0x37U);
    limit_val = (uint16_t)(0x0U);
    acc = ll1_parser_copy_buf_3(frame_bp - 0x1b, 0x1130U);
L_142b:;
    if ((cur_val) != (0x2U)) { goto L_1478; }
    acc = ll1_parser_copy_buf_3(frame_bp - 0x34, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_148a; }
    acc = ll1_parser_copy_buf_2(frame_bp - 0x34, 0x1130U);
    if ((tmp_val) != (0xFU)) { goto L_148a; }
L_1455:;
    step_cnt = (uint16_t)((step_cnt) - 1U);
    dst_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    dst_reg = (uint16_t)((dst_reg) + (step_cnt));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(slot_idx) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg - 0x6c), (uint8_t)((uint8_t)(acc & 0xFFU)));
    acc = ll1_parser_copy_buf_3(frame_bp - 0x1b, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_142b; }
    goto L_1497;
L_1478:;
    if ((cur_val) == (0xDU)) { goto L_1455; }
    if ((cur_val) == (0xEU)) { goto L_1455; }
    if ((cur_val) == (0xFU)) { goto L_1455; }
L_148a:;
    acc = ll1_parser_copy_buf_2(frame_bp - 0x1b, 0x1130U);
L_1497:;
    status = (uint16_t)(0x2U);
    acc = (uint16_t)(frame_bp);
    data_reg = (uint16_t)(0x1130U);
    acc = (uint16_t)((acc) + (step_cnt));
    acc = (uint16_t)((acc) - (0x6CU));
    acc = rom_sub_F800_0000(2U, acc, data_reg);
    attr_val = (uint16_t)(int16_t)(fp_acc);
    acc = param_math_dep_set(src_reg, 0x4U, frame_bp - 0x72, 0x1130U);
    acc = ll1_parser_process_17(src_reg, status);
L_14d2:;
    return acc;
}

/* ============================================================================
 * C190:14D8 (phys 0xC2DD8..0xC2E3C, size=101B)
 * LL(1) stack-driven math expression parser: coord
 * ============================================================================ */
uint16_t ll1_parser_coord_3(void)
{
    uint16_t acc = 0U, src_reg = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = call_bank1_api(0xAAE8U, 0x026EU, 0x8U, 0U, 0U, 0U); /* param_db_batch_op */
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_1503; }
    mem_wr16(0x2793U, 0x055EU, (uint16_t)(0x6U));
    mem_wr16(0x2793U, 0x0560U, (uint16_t)(0xA0U));
    goto L_1539;
L_1503:;
    acc = ll1_parser_copy_buf_3(mem_rd16(0xC190U, (uint16_t)(0x199c)), mem_rd16(0xC190U, (uint16_t)(0x199e)));
    acc = param_math_dep_set(src_reg, 0x2U, mem_rd16(0xC190U, (uint16_t)(0x19a0)), mem_rd16(0xC190U, (uint16_t)(0x19a2)));
    acc = ll1_parser_process_17(src_reg, 0x1U);
L_1539:;
    return acc;
}

/* ============================================================================
 * C190:153D (phys 0xC2E3D..0xC2F61, size=293B)
 * LL(1) stack-driven math expression parser: coord
 * ============================================================================ */
uint16_t ll1_parser_coord_4(void)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC190U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)cur_val; (void)limit_val; (void)data_reg;
    acc = ll1_parser_copy_buf_3(mem_rd16(0xC190U, (uint16_t)(0x199c)), mem_rd16(0xC190U, (uint16_t)(0x199e)));
    acc = (uint16_t)(mem_rd16(0x2793U, 0x0238U));
    slot_idx = (uint16_t)(acc);
    acc = ll1_parser_copy_buf_3(mem_rd16(0xC190U, (uint16_t)(0x199c)), mem_rd16(0xC190U, (uint16_t)(0x199e)));
    acc = (uint16_t)(mem_rd16(0x2793U, 0x0236U));
    status = (uint16_t)(acc);
    acc = param_trace_state_get(mem_rd16(0x2793U, 0x0570U), 0x4U, frame_bp - 8, 0x1130U);
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) + (status));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x2793U, 0x0562U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC190U, (uint16_t)(0x1984))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    base_reg = (uint16_t)((base_reg) + (mem_rd16(0xC190U, (uint16_t)(0x195e))));
    data_seg = (uint16_t)(mem_rd16(0xC190U, (uint16_t)(0x1960)));
    acc = trace_base_copy_buf(status, slot_idx, tmp_val, mem_rd16(0x2793U, 0x0570U), mem_rd16(data_seg, (uint16_t)(base_reg + 0xa)));
    src_reg = (uint16_t)(acc);
    if ((src_reg) != (0xFFFFU)) { goto L_15e4; }
    mem_wr16(0x2793U, 0x0560U, (uint16_t)(0xF1U));
    goto L_15f2;
L_15e4:;
    if ((src_reg) != (0xFFFEU)) { goto L_15fb; }
    mem_wr16(0x2793U, 0x0560U, (uint16_t)(0xFFU));
L_15f2:;
    mem_wr16(0x2793U, 0x055EU, (uint16_t)(0x8U));
L_15fb:;
    acc = math_dep_process_4(mem_rd16(0x2793U, 0x0570U), 0U, src_reg);
    dst_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_1628; }
    mem_wr16(0x2793U, 0x055EU, (uint16_t)(0x6U));
    mem_wr16(0x2793U, 0x0560U, (uint16_t)(0xA0U));
    goto L_165c;
L_1628:;
    limit_val = (uint16_t)(0x1U);
    acc = (uint16_t)(mem_rd16(0x2793U, 0x056CU));
    step_cnt = (uint16_t)(acc);
    base_reg = (uint16_t)(step_cnt);
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    acc = param_math_dep_set(dst_reg, mem_rd16(0xC190U, (uint16_t)(base_reg + 0x1f90)), frame_bp - 0xa, 0x1130U);
    acc = ll1_parser_eval_5(dst_reg, 0x1U);
L_165c:;
    return acc;
}

/* ============================================================================
 * C190:1662 (phys 0xC2F62..0xC309F, size=318B)
 * LL(1) stack-driven math expression parser: coord
 * ============================================================================ */
uint16_t ll1_parser_coord_5(uint16_t wfm_id)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xC190U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)cur_val; (void)data_reg;
    cur_val = (uint16_t)(0x0U);
L_166f:;
    acc = math_dep_find_stream(0x7U, frame_bp + 0xa, 0x1130U, frame_bp - 6, 0x1130U);
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_168e; }
    goto L_176a;
L_168e:;
    acc = param_math_dep_get(src_reg, 0x1U, frame_bp - 0xa, 0x1130U);
    if ((limit_val) == (0x0U)) { goto L_16a9; }
    goto L_175a;
L_16a9:;
    acc = param_math_dep_get(src_reg, 0x2U, frame_bp - 2, 0x1130U);
    acc = param_trace_base_get(status, 0xBU, frame_bp - 4, 0x1130U);
    acc = param_trace_base_get(status, 0x11U, frame_bp - 8, 0x1130U);
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) - (tmp_val));
    slot_idx = (uint16_t)(acc);
    acc = param_trace_base_set(status, 0xBU, frame_bp - 4, 0x1130U);
    acc = (uint16_t)(status);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    cnt_reg = (uint16_t)(acc);
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xC190U, (uint16_t)(0x19a8))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xC190U, (uint16_t)(0x19a4))));
    data_seg = (uint16_t)(mem_rd16(0xC190U, (uint16_t)(0x19a6)));
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
    if ((slot_idx) != (0x0U)) { goto L_175a; }
    acc = param_trace_base_get(status, 0x7U, frame_bp - 4, 0x1130U);
    if ((int16_t)(slot_idx) < (int16_t)(0x0U)) { goto L_174c; }
    acc = rom_sub_F117_04C8(1U, slot_idx);
L_174c:;
    acc = param_db_dispatch_2(0U, status);
L_175a:;
    acc = param_db_dispatch_2(0x8U, src_reg);
    goto L_166f;
L_176a:;
    cur_val = (uint16_t)(0x0U);
L_176f:;
    acc = trig_src_dispatch(0xAU, frame_bp + 0xa, 0x1130U, frame_bp - 6, 0x1130U);
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_179a; }
    acc = param_db_dispatch_2(0x3U, src_reg);
    goto L_176f;
L_179a:;
    return acc;
}

/* ============================================================================
 * C190:17A0 (phys 0xC30A0..0xC313F, size=160B)
 * LL(1) stack-driven math expression parser: process
 * ============================================================================ */
uint16_t ll1_parser_process_15(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    (void)buf_off; (void)status;
    src_reg = (uint16_t)(wfm_id);
    acc = param_trig_source_set(src_reg, 0x1U, frame_bp + 0xc, 0x1130U);
    acc = param_trig_source_set(src_reg, 0xAU, mem_rd16(0xC190U, (uint16_t)(0x1966)), mem_rd16(0xC190U, (uint16_t)(0x1968)));
    acc = ll1_parser_eval_6(frame_bp - 4, 0x1130U);
    acc = param_trig_source_set(src_reg, 0x6U, frame_bp - 4, 0x1130U);
    acc = param_trig_source_set(src_reg, 0x7U, frame_bp - 2, 0x1130U);
    status = (uint16_t)(0x2U);
    acc = param_trig_source_set(src_reg, 0x8U, frame_bp - 4, 0x1130U);
    acc = param_trig_source_set(src_reg, 0x9U, frame_bp - 2, 0x1130U);
    acc = ll1_parser_eval_5(src_reg, 0U);
    return acc;
}

/* ============================================================================
 * C190:1840 (phys 0xC3140..0xC31E7, size=168B)
 * LL(1) stack-driven math expression parser: process
 * ============================================================================ */
uint16_t ll1_parser_process_16(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    (void)buf_off;
    src_reg = (uint16_t)(wfm_id);
    acc = param_trig_source_set(src_reg, 0x1U, frame_bp + 0xc, 0x1130U);
    acc = param_trig_source_set(src_reg, 0xAU, mem_rd16(0xC190U, (uint16_t)(0x1966)), mem_rd16(0xC190U, (uint16_t)(0x1968)));
    acc = ll1_parser_eval_6(frame_bp - 4, 0x1130U);
    acc = param_trig_source_set(src_reg, 0x8U, frame_bp - 4, 0x1130U);
    acc = param_trig_source_set(src_reg, 0x9U, frame_bp - 2, 0x1130U);
    acc = ll1_parser_eval_6(frame_bp - 4, 0x1130U);
    acc = param_trig_source_set(src_reg, 0x6U, frame_bp - 4, 0x1130U);
    acc = param_trig_source_set(src_reg, 0x7U, frame_bp - 2, 0x1130U);
    acc = ll1_parser_eval_5(src_reg, 0U);
    return acc;
}

/* ============================================================================
 * C190:18E8 (phys 0xC31E8..0xC324D, size=102B)
 * LL(1) stack-driven math expression parser: process
 * ============================================================================ */
uint16_t ll1_parser_process_17(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U;
    (void)buf_off; (void)status;
    src_reg = (uint16_t)(wfm_id);
    acc = param_math_dep_set(src_reg, 0x1U, frame_bp + 0xc, 0x1130U);
    acc = param_math_dep_set(src_reg, 0x7U, mem_rd16(0xC190U, (uint16_t)(0x1966)), mem_rd16(0xC190U, (uint16_t)(0x1968)));
    status = (uint16_t)(0x1U);
    dst_reg = (uint16_t)(mem_rd16(0x2793U, 0x056CU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = param_math_dep_set(src_reg, mem_rd16(0xC190U, (uint16_t)(dst_reg + 0x1f90)), frame_bp - 2, 0x1130U);
    acc = ll1_parser_eval_5(src_reg, 0x1U);
    return acc;
}
