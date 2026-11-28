/**
 * @file measurement_engine.c
 * @brief Tektronix 11801 Executive Processor — Bank 1 Object-Oriented Parameter
 *        Database (47 Classes, AAE8:0009 / AAE8:0040) & 80287 FPU Measurement Core.
 *
 * Physical ROM Region: 0xA0000 .. 0xBFFFF (U612 even / U712 odd, Bank 1)
 *   AAE8:0009 (phys 0xAAE89) : param_db_get() — 47-class GET vtable dispatcher
 *                              (called 107x inside Bank 1 + 569x from Bank 0
 *                               via Common ROM trampoline EEB5:0000!)
 *   AAE8:0040 (phys 0xAAEC0) : param_db_set() — 47-class SET vtable dispatcher
 *   AAE8:03F2 (phys 0xAB272) : 47-entry far-pointer GET vtable (classes 0..46)
 *   AAE8:04AE (phys 0xAB32E) : 47-entry far-pointer SET vtable (classes 0..46)
 *   A006, A196, A1E9, A55E, A6B6, A785, A927, AC25, ADDA:
 *                              Core 80287 FPU measurement, cursor, channel,
 *                              and instrument-state database classes.
 *
 * Architecture: Intel 80286 Real Mode + 80287 FPU, Intel iC-86 large model.
 */

#include <stdint.h>
#include <stddef.h>
#include "../include/hw_regs.h"

/* ============================================================================
 * 1. Central 47-Class Object-Oriented Parameter Database (seg AAE8)
 * ============================================================================
 * Both Bank 0 (UI, GPIB/RS-232 parser, menus, plotter) and Bank 1 (Executive
 * tasks, measurement engine, acquisition/trigger/calibration) access all
 * instrument state through a unified (class_id, obj_id, attr_id, value_ptr)
 * interface dispatched via AAE8:0009 (GET) and AAE8:0040 (SET).
 */
#define PARAM_DB_NUM_CLASSES    47U     /* Class IDs 0 .. 46 */

typedef enum {
    PCLASS_00_TRACE_BASE    =  0,   /* 9B4E:0000 / 9B4E:01A0 */
    PCLASS_01_WFM_ATTR      =  1,   /* 9E98:0000 / 9E98:0186 (186 calls) */
    PCLASS_02_CHANNEL_CFG   =  2,   /* A006:0000 / A006:0255 (133 calls) */
    PCLASS_03_TRIG_SOURCE   =  3,   /* A196:0000 / A196:016E (173 calls) */
    PCLASS_04_WFM_STORE     =  4,   /* A261:0000 / A261:02E0 (101 calls) */
    PCLASS_05_TRACE_DESC    =  5,   /* 9CBA:0023 / 9CBA:0A91 (359 calls!) */
    PCLASS_06_RO_INFO       =  6,   /* A10C:0000 / (read-only) */
    PCLASS_07_RESERVED      =  7,   /* NULL / NULL */
    PCLASS_08_MATH_DEP      =  8,   /* A1E9:0000 / A1E9:0138 (167 calls) */
    PCLASS_09_MATH_EXPR     =  9,   /* A15F:0000 / A15F:00E9 (Signum/Smooth/Filter) */
    PCLASS_10_TRACE_STATE   = 10,   /* 9BE7:0000 / 9BE7:010D (82 calls) */
    PCLASS_11_MEAS_SLOT     = 11,   /* 8112:006E / 8112:00F8 */
    PCLASS_12_MEAS_VAL      = 12,   /* 822B:0070 / 822B:0134 (174 calls) */
    PCLASS_13_MEAS_LIMIT    = 13,   /* 81F6:0078 / 81F6:010E */
    PCLASS_14_MEAS_TYPE     = 14,   /* 8189:0009 / 8189:00B5 */
    PCLASS_15_MEAS_DESC     = 15,   /* 828F:01EE / 828F:0560 (253 calls) */
    PCLASS_16_MEAS_GLOBAL   = 16,   /* 8006:00D1 / 8006:01AB (83 calls) */
    PCLASS_17_HISTOGRAM     = 17,   /* AB45:0DB1 / AB45:0DA8 */
    PCLASS_18_MEAS_AUX1     = 18,   /* 80EF:004E / 80EF:0139 */
    PCLASS_19_MEAS_AUX2     = 19,   /* 814C:00A6 / 814C:01F6 */
    PCLASS_20_MEAS_AUX3     = 20,   /* 8073:0275 / 8073:048B */
    PCLASS_21_ACQ_CTRL      = 21,   /* BB67:0000 / BB67:0077 */
    PCLASS_22_TIMEBASE      = 22,   /* BB96:0000 / BB96:0314 ("seconds") */
    PCLASS_23_ACQ_DISPLAY   = 23,   /* BC66:0000 / BC66:0111 (Avg/Env/Cont/Stop) */
    PCLASS_24_ACQ_EXT       = 24,   /* BCC9:00AB / BCC9:0131 */
    PCLASS_25_SCALE_A       = 25,   /* A9FF:0036 / A9FF:00DE */
    PCLASS_26_SCALE_B       = 26,   /* AA85:0036 / AA85:0110 */
    PCLASS_27_SCALE_C       = 27,   /* AAD3:0035 / AAD3:007F */
    PCLASS_28_INST_MASTER   = 28,   /* A6B6:0000 / A6B6:01D3 (162 calls) */
    PCLASS_29_VERTICAL_CFG  = 29,   /* A785:012B / A785:04E9 (160 calls) */
    PCLASS_30_HORIZ_CFG     = 30,   /* AA3D:0000 / AA3D:00CA */
    PCLASS_31_PROBE_CFG     = 31,   /* A85C:0036 / A85C:00F0 */
    PCLASS_32_HORIZ_EXT     = 32,   /* AA3D:0173 / AA3D:01C1 */
    PCLASS_33_SCALE_ENGINE  = 33,   /* A55E:096B / A55E:0BE9 (127 calls) */
    PCLASS_34_CURSOR_POS    = 34,   /* A9A2:0070 / A9A2:01D8 */
    PCLASS_35_CURSOR_CFG    = 35,   /* A927:00BC / A927:0489 (114 calls) */
    PCLASS_36_TDR_CFG       = 36,   /* AABF:0000 / AABF:005C */
    PCLASS_37_TDR_UNITS     = 37,   /* AAA6:0000 / AAA6:0077 */
    PCLASS_38_TDR_CAL       = 38,   /* AA60:0000 / AA60:00A6 */
    PCLASS_39_GRATICULE     = 39,   /* A8E4:0000 / A8E4:02BD */
    PCLASS_40_STEP_125      = 40,   /* 991E:02C7 / 991E:0336 ("1-2-5 Step") */
    PCLASS_41_CAL_DISPLAY   = 41,   /* CFC9:055A / CFC9:059A */
    PCLASS_42_COMMON_SYS    = 42,   /* EEB5:022E / EEB5:0267 (Common ROM) */
    PCLASS_43_HW_DESC_A     = 43,   /* D194:0031 / AAE8:0000 (read-only) */
    PCLASS_44_HW_DESC_B     = 44,   /* D194:0000 / AAE8:0000 (read-only) */
    PCLASS_45_HW_DESC_C     = 45,   /* D194:0080 / AAE8:0000 (read-only) */
    PCLASS_46_HW_TABLE      = 46    /* D194:00BA / D17A:0056 (136 entries) */
} param_class_id_t;

typedef void (*param_handler_fn_t)(uint16_t attr_id, uint16_t obj_id,
                                   void *value_ptr, uint16_t aux);

/* ROM vtables at AAE8:03F2 (GET) and AAE8:04AE (SET) */
extern const param_handler_fn_t g_param_get_vtable[PARAM_DB_NUM_CLASSES];
extern const param_handler_fn_t g_param_set_vtable[PARAM_DB_NUM_CLASSES];

/* AAE8:0009 (phys 0xAAE89, calls=107 Bank1 + 569 Bank0 via EEB5:0000) */
void param_db_get(uint16_t class_id, uint16_t obj_id, uint16_t attr_id,
                  void *value_out, uint16_t aux)
{
    param_handler_fn_t fn = g_param_get_vtable[class_id];
    if (fn != NULL) {
        /* Note: iC-86 caller passes (class_id, obj_id, attr_id, ...);
         * AAE8:0009 forwards (attr_id, obj_id, value_out, aux) to handler. */
        fn(attr_id, obj_id, value_out, aux);
    }
}

/* AAE8:0040 (phys 0xAAEC0, calls=40) */
void param_db_set(uint16_t class_id, uint16_t obj_id, uint16_t attr_id,
                  const void *value_in, uint16_t aux)
{
    param_handler_fn_t fn = g_param_set_vtable[class_id];
    if (fn != NULL) {
        fn(attr_id, obj_id, (void *)value_in, aux);
    }
}

/* ============================================================================
 * 2. Parameter Database Helper Operations (AAE8:026E & AAE8:0319)
 * ============================================================================ */
extern void     param_class02_set(uint16_t obj, uint16_t attr, const void *in); /* A006:0255 */
extern void     param_class28_set(uint16_t obj, uint16_t attr, const void *in); /* A6B6:01D3 */
extern void     param_class33_set(uint16_t obj, uint16_t attr, const void *in); /* A55E:0BE9 */
extern int16_t  scale_engine_commit(void);                                      /* A55E:1446 */
extern void     meas_db_commit_a(void);                                         /* A317:1260 */
extern int16_t  meas_db_needs_recalc(void);                                     /* A317:1044 */
extern void     meas_db_recalc(void);                                           /* A317:0DD9 */
extern void     ui_notify_change(void);                                         /* 86EC:0000 */
extern void     display_unlock_update(void);                                    /* F1D1:006C (F1D7C) */
extern void     display_sync_state(void);                                       /* 83AA:0211 */
extern int16_t  param_class23_commit(void);                                     /* BC66:0111 */

/* AAE8:026E (phys 0xAB0EE, calls=9) — Multi-class batch commit & query helper */
int16_t param_db_batch_op(uint16_t op_code, int16_t slot_idx, void **entry_out)
{
    switch (op_code) {
    case 0U:
        /* Commit vertical/channel changes across Class 28 (A6B6) & Class 33 (A55E) */
        param_class28_set(0U, 0U, NULL);
        param_class33_set(0U, 0U, NULL);
        return scale_engine_commit();

    case 1U:
        /* Commit measurement database update & notify Display/UI */
        meas_db_commit_a();
        ui_notify_change();
        display_unlock_update();
        if (meas_db_needs_recalc() == 1) {
            meas_db_recalc();
        }
        display_sync_state();
        return param_class23_commit();

    case 3U:
        /* Lookup active measurement slot record (slots 0..8) */
        if (slot_idx >= 0 && slot_idx < 9 && entry_out != NULL) {
            return 1;
        }
        return 0;

    default:
        return 0;
    }
}

/* ============================================================================
 * 3. Active Measurement / Channel Lookup (ADDA:0000) & FPU Scaling (AC25)
 * ============================================================================ */
extern void param_class16_get(uint16_t obj, uint16_t attr, void *out); /* 8006:00D1 */
extern void ipc_send_raw(void);                                        /* F2EB:029D (F314D) */

/* ADDA:0000 (phys 0xADDA0, calls=23) — Get active measurement channel ID */
int16_t meas_get_active_channel(void)
{
    int16_t active_ch = -1;

    param_class16_get(0U, 0U, &active_ch);
    if (active_ch == -1) {
        /* Fallback to default measurement source attribute (0x0D) */
        param_class16_get(0U, 0x0DU, &active_ch);
    }
    return active_ch;
}

/* AC25:0870 (phys 0xACAC0, calls=35) — Transmit measurement IPC notification */
void meas_ipc_notify(void)
{
    ipc_send_raw();
}

/* ============================================================================
 * 4. 80287 FPU Cursor & Scale Calculation Helpers (B592:0BA7, B592:0C70)
 * ============================================================================ */
extern void     param_class28_get(uint16_t obj, uint16_t attr, void *out); /* A6B6:0000 */
extern void     param_class35_get(uint16_t obj, uint16_t attr, void *out); /* A927:00BC */
extern float    wfm_sample_to_volts(uint16_t slot, uint16_t scale_mode,
                                    uint16_t cursor_idx, int16_t *err_out); /* 8B51:292E */
extern void     fpu_check_exception(void);                                  /* F9CA:0011 */
extern void     display_scale_value(double val);                            /* CF28:04C8 */
extern uint16_t cursor_interp_dual(uint16_t ch_a, uint16_t ch_b, double *out); /* B592:0E7D */
extern void     cursor_format_readout(uint16_t dst_a, uint16_t dst_b,
                                      uint16_t unit_id, double val);        /* B592:0FE6 */

/* B592:0BA7 (phys 0xB64C7) & B592:0C70 (phys 0xB6590) — Compute Cursor 1/2 Readout */
void meas_compute_cursor_readout(uint16_t cursor_attr, uint16_t dst_a, uint16_t dst_b,
                                 uint16_t ch_a, uint16_t ch_b)
{
    uint16_t active_slot = 0U;
    int16_t  cursor_mode = 0;
    uint16_t cursor_idx  = 0U;
    int16_t  err_code    = 0;
    double   result      = 0.0;

    param_class28_get(0U, 0x0BU, &active_slot);
    param_class35_get(active_slot, 0x12U, &cursor_mode);

    if (cursor_mode == 2) {
        /* Paired-waveform cursor mode: convert ADC code via 80287 FPU */
        param_class35_get(active_slot, cursor_attr, &cursor_idx);
        result = (double)wfm_sample_to_volts(active_slot, 8U, cursor_idx, &err_code);
        fpu_check_exception();
        display_scale_value(result);
    } else {
        /* Single/delta cursor interpolation */
        cursor_idx = cursor_interp_dual(ch_a, ch_b, &result);
    }

    fpu_check_exception();
    cursor_format_readout(dst_a, dst_b, cursor_idx, result);
}

/* ==================== FULL-COVERAGE BANK 1 DECOMPILATION ==================== */
#include "bank1_internal.h"

/* ============================================================================
 * AAE8:0000 (phys 0xAAE80..0xAAE88, size=9B)
 * No-op Parameter Database handler for read-only classes
 * ============================================================================ */
uint16_t param_db_noop(void)
{
    uint16_t acc = 0U;
    return acc;
}

/* ============================================================================
 * AAE8:0077 (phys 0xAAEF7..0xAB0ED, size=503B)
 * 47-class Parameter Database core: dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t param_db_dispatch(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg, uint16_t aux_arg, uint16_t flags)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U;
    acc = (uint16_t)(attr_id);
    if ((uint16_t)(acc) <= (uint16_t)(0x2EU)) { goto L_0088; }
    goto L_0260;
L_0088:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_00ef;
    case 1U: goto L_017a;
    case 2U: goto L_01a8;
    case 3U: goto L_0164;
    case 4U: goto L_010c;
    case 5U: goto L_0191;
    case 6U: goto L_014e;
    case 7U: goto L_0138;
    case 8U: goto L_0122;
    case 9U: goto L_0260;
    case 10U: goto L_01bf;
    case 11U: goto L_01d6;
    case 12U: goto L_01ed;
    case 13U: goto L_0260;
    case 14U: goto L_0260;
    case 15U: goto L_0260;
    case 16U: goto L_0260;
    case 17U: goto L_0260;
    case 18U: goto L_0260;
    case 19U: goto L_0260;
    case 20U: goto L_0260;
    case 21U: goto L_0204;
    case 22U: goto L_021b;
    case 23U: goto L_0232;
    case 24U: goto L_0260;
    case 25U: goto L_0260;
    case 26U: goto L_0260;
    case 27U: goto L_0260;
    case 28U: goto L_0260;
    case 29U: goto L_0260;
    case 30U: goto L_0260;
    case 31U: goto L_0260;
    case 32U: goto L_0260;
    case 33U: goto L_0260;
    case 34U: goto L_0260;
    case 35U: goto L_0260;
    case 36U: goto L_0260;
    case 37U: goto L_0260;
    case 38U: goto L_0260;
    case 39U: goto L_0260;
    case 40U: goto L_0260;
    case 41U: goto L_0260;
    case 42U: goto L_0260;
    case 43U: goto L_0260;
    case 44U: goto L_0260;
    case 45U: goto L_0260;
    case 46U: goto L_0249;
    default: break;
    }
L_00ef:;
    acc = trace_base_process(obj_id, val_off, val_seg, aux_arg, flags);
L_0103:;
    status = (uint16_t)(acc);
    goto L_0265;
L_010c:;
    acc = wfm_store_process(obj_id, val_off, val_seg, aux_arg, flags);
    goto L_0103;
L_0122:;
    acc = math_dep_find_stream(obj_id, val_off, val_seg, aux_arg, flags);
    goto L_0103;
L_0138:;
    acc = fpu_const_process_2(obj_id, val_off, val_seg, aux_arg, flags);
    goto L_0103;
L_014e:;
    acc = math_fn_info_dispatch(obj_id, val_off, val_seg, aux_arg, flags);
    goto L_0103;
L_0164:;
    acc = trig_src_dispatch(obj_id, val_off, val_seg, aux_arg, flags);
    goto L_0103;
L_017a:;
    acc = wfm_attr_process(obj_id, val_off, val_seg, aux_arg, flags);
    goto L_0103;
L_0191:;
    acc = trace_desc_process_2(obj_id, val_off, val_seg, aux_arg, flags);
    goto L_0103;
L_01a8:;
    acc = channel_cfg_process_2(obj_id, val_off, val_seg, aux_arg, flags);
    goto L_0103;
L_01bf:;
    acc = trace_state_dispatch(obj_id, val_off, val_seg, aux_arg, flags);
    goto L_0103;
L_01d6:;
    acc = meas_slot_process_3(obj_id, val_off, val_seg, aux_arg);
    goto L_0103;
L_01ed:;
    acc = meas_val_process(obj_id, val_off, val_seg, aux_arg, flags);
    goto L_0103;
L_0204:;
    acc = acq_unit_process(obj_id, val_off, val_seg, aux_arg, flags);
    goto L_0103;
L_021b:;
    acc = timebase_process(obj_id, val_off, val_seg, aux_arg, flags);
    goto L_0103;
L_0232:;
    acc = acq_disp_eval_2(obj_id, val_off, val_seg, aux_arg, flags);
    goto L_0103;
L_0249:;
    acc = call_bank1_api(0xD194U, 0x046CU, obj_id, val_off, val_seg, aux_arg); /* hw_desc_find_next_by_mask */
    goto L_0103;
L_0260:;
    status = (uint16_t)(0xFFFDU);
L_0265:;
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * AAE8:02C4 (phys 0xAB144..0xAB198, size=85B)
 * 47-class Parameter Database core: dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t param_db_dispatch_2(uint16_t attr_id, uint16_t obj_id)
{
    uint16_t acc = 0U, base_reg = 0U;
    acc = (uint16_t)(attr_id);
    if ((uint16_t)(acc) > (uint16_t)(0x8U)) { goto L_0315; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_02ec;
    case 1U: goto L_0315;
    case 2U: goto L_0315;
    case 3U: goto L_030a;
    case 4U: goto L_02f6;
    case 5U: goto L_0315;
    case 6U: goto L_0315;
    case 7U: goto L_0315;
    case 8U: goto L_0300;
    default: break;
    }
L_02ec:;
    acc = trace_base_eval_2(obj_id);
    goto L_0312;
L_02f6:;
    acc = wfm_store_eval_3(obj_id);
    goto L_0312;
L_0300:;
    acc = math_dep_eval_4(obj_id);
    goto L_0312;
L_030a:;
    acc = trig_src_eval_2(obj_id);
L_0312:;
L_0315:;
    return acc;
}

/* ============================================================================
 * AAE8:0319 (phys 0xAB199..0xAB238, size=160B)
 * 47-class Parameter Database core: coord
 * ============================================================================ */
uint16_t param_db_coord(uint16_t attr_id, uint16_t obj_id, uint16_t val_off)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAAE8U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = (uint16_t)(attr_id);
    base_reg = (uint16_t)(0x333U);
    cnt_reg = (uint16_t)(0x7U);
L_0328:;
    base_reg = (uint16_t)((base_reg) + 1U);
    base_reg = (uint16_t)((base_reg) + 1U);
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(0xAAE8U, (uint16_t)(base_reg)));
    if (--cnt_reg != 0U) { goto L_0328; }
    if ((cmp_lhs) != (cmp_rhs)) { goto L_03b0; }
    mem_wr16(data_seg, (uint16_t)(base_reg + src_reg), (uint16_t)((mem_rd16(data_seg, (uint16_t)(base_reg + src_reg))) + (acc)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) + (mem_rd8(data_seg, (uint16_t)(base_reg + src_reg)))) & 0xFFU));
    acc = (uint16_t)((acc) + (0xA00U));
    mem_wr8(data_seg, (uint16_t)(0x1700), (uint8_t)((mem_rd8(data_seg, (uint16_t)(0x1700))) + ((uint8_t)(data_reg & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg))) + ((uint8_t)(base_reg & 0xFFU))));
    mem_wr8(0x1130U, (uint16_t)(frame_bp + 3), (uint8_t)((mem_rd8(0x1130U, (uint16_t)(frame_bp + 3))) + ((uint8_t)(base_reg & 0xFFU))));
    if (((int16_t)((cmp_lhs) - (cmp_rhs)) < 0)) { goto L_034a; }
    acc = (uint16_t)((uint16_t)((int16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + dst_reg))) * (int16_t)(0x51U)));
L_034a:;
    acc = (uint16_t)((acc) + (mem_rd16(data_seg, (uint16_t)(dst_reg - 0x6dfd))));
    base_reg = (uint16_t)((base_reg) + (mem_rd16(data_seg, (uint16_t)(base_reg - 0xfd))));
    acc = trace_state_eval_2(obj_id, 0U);
    goto L_03aa;
    acc = wfm_attr_process_2(obj_id, val_off);
    goto L_03aa;
    acc = trace_desc_fpu_calc(obj_id, val_off);
    goto L_03aa;
    acc = channel_cfg_query_param(obj_id, val_off);
    goto L_03aa;
    acc = timebase_process_2(obj_id, val_off);
    goto L_03aa;
    acc = acq_disp_process(obj_id, val_off);
    goto L_03aa;
    acc = acq_ext_process_2(obj_id, val_off);
L_03aa:;
    status = (uint16_t)(acc);
L_03b0:;
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * AAE8:03B9 (phys 0xAB239..0xAB270, size=56B)
 * 47-class Parameter Database core: eval
 * ============================================================================ */
uint16_t param_db_eval(void)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U;
    (void)slot_idx;
    status = (uint16_t)(0x0U);
L_03c6:;
    if ((int16_t)(status) >= (int16_t)(0x18U)) { goto L_03eb; }
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0xAAE8U, (uint16_t)(dst_reg + 0x56a)));
    data_reg = (uint16_t)(mem_rd16(0xAAE8U, (uint16_t)(dst_reg + 0x56c)));
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    acc = call_far_rom(0xAAE8U, (uint16_t)(cur_val), acc, 0U);
    status = (uint16_t)((status) + 1U);
    goto L_03c6;
L_03eb:;
    return acc;
}

/* ============================================================================
 * AB45:0000 (phys 0xAB450..0xAB687, size=568B)
 * Executive command opcode 67 handler: Histogram measurement class (Class 17) (coord)
 * ============================================================================ */
uint16_t exec_cmd_067_histogram_coord(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAB45U, ext_seg = 0xAB45U;
    src_reg = (uint16_t)(0x0008U);
    ext_seg = 0x264BU;
    acc = (uint16_t)(mem_rd16(0x264BU, 0x001AU));
    if ((acc) != (mem_rd16(0x264BU, 0x0008U))) { goto L_0026; }
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)));
    goto L_002f;
L_0026:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
L_002f:;
    status = (uint16_t)(acc);
    acc = meas_desc_get_record(status, frame_bp - 0x6a, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x6a);
    data_reg = (uint16_t)(0x1130U);
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (0x1U)) { goto L_0068; }
    goto L_01f4;
L_0068:;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)));
    if ((acc) == (status)) { goto L_0073; }
    goto L_01f4;
L_0073:;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x1EE2U, 0x0002U), 0x1U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(0x1U));
    acc = meas_chan_get_state(msg_off, msg_seg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    if ((acc) == (0x14CU)) { goto L_00af; }
    goto L_019e;
L_00af:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6e) + 2U));
    acc = meas_chan_coord_4(status, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x42)));
    if ((acc) == (0x1U)) { goto L_00ed; }
    acc = meas_chan_process_7(status);
    acc = meas_desc_get_record(status, frame_bp - 0x6a, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x6a);
    data_reg = (uint16_t)(0x1130U);
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    goto L_0141;
L_00ed:;
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) + (0x44U));
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) + (0x46U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6e) + 2U));
    acc = meas_chan_process_14(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x42)), acc, tmp_val, acc, tmp_val);
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) + (0x46U));
    acc = param_meas_desc_set(status, 0x17U, acc, tmp_val);
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) + (0x44U));
    acc = param_meas_desc_set(status, 0x24U, acc, tmp_val);
L_0141:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6e) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38)));
    if ((acc) != (0x1U)) { goto L_0171; }
    acc = meas_core_dispatch(status, 0x16U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6e) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x46)));
    if ((acc) != (0x270FU)) { goto L_0171; }
    acc = exec_trace_cmd_coord_4(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x42)));
L_0171:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6e) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38))) != (0x0U)) { goto L_019e; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x42)));
    if ((acc) == (status)) { goto L_019e; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x46)));
    if ((acc) == (0x1U)) { goto L_018f; }
    if ((acc) != (0x3U)) { goto L_019e; }
L_018f:;
    acc = meas_chan_process_5(status, 0x1U);
L_019e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6e) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38)));
    if ((acc) != (0x1U)) { goto L_01e3; }
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6e)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6e) + 2U));
    dst_reg = (uint16_t)(0x0002U);
    data_seg = 0x2682U;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    mem_wr16(0x2682U, 0x0002U, (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = meas_core_get_state(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    mem_wr16(0x2682U, 0x0004U, (uint16_t)(acc));
    mem_wr16(0x2682U, 0x0000U, (uint16_t)(0x7U));
    acc = call_bank1_api(0xAC25U, 0x0870U, dst_reg, mem_rd16(0xAB45U, (uint16_t)(0xdde)), 0U, 0U); /* meas_ipc_notify */
L_01e3:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1EE2U, 0x0002U));
    goto L_0202;
L_01f4:;
    acc = meas_chan_get_state(msg_off, msg_seg);
L_0202:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    if ((acc) == (0x13EU)) { goto L_0212; }
    if ((acc) != (0x13DU)) { goto L_0232; }
L_0212:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6e) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3c)));
    slot_idx = (uint16_t)(acc);
    slot_idx = (uint16_t)((slot_idx) + 1U);
    acc = param_meas_desc_set(status, 0x13U, frame_bp - 4, 0x1130U);
L_0232:;
    return acc;
}

/* ============================================================================
 * AB45:0238 (phys 0xAB688..0xAB76F, size=232B)
 * Executive command opcode 68 handler: Histogram measurement class (Class 17) (process)
 * ============================================================================ */
uint16_t exec_cmd_068_histogram_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAB45U, ext_seg = 0xAB45U;
    (void)attr_val; (void)cur_val; (void)limit_val; (void)step_cnt;
    attr_val = (uint16_t)(0xFFFFU);
    src_reg = (uint16_t)(0x0008U);
    ext_seg = 0x264BU;
    acc = (uint16_t)(mem_rd16(0x264BU, 0x001AU));
    if ((acc) == (mem_rd16(0x264BU, 0x0008U))) { goto L_0259; }
L_0259:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a))) >= (int16_t)(0x0U)) { goto L_026a; }
L_026a:;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)));
    if ((int16_t)(acc) < (int16_t)(0x8U)) { goto L_0275; }
L_0275:;
    slot_idx = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(slot_idx);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    cur_val = (uint16_t)(acc);
    acc = meas_desc_get_record(slot_idx, frame_bp - 0x6e, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x6e);
    data_reg = (uint16_t)(0x1130U);
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (0x1U)) { goto L_02b4; }
L_02b4:;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)));
    if ((acc) == (slot_idx)) { goto L_02bf; }
L_02bf:;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x1EE2U, 0x0002U), 0x1U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(0x1U));
    acc = meas_chan_coord_5(msg_off, msg_seg);
    status = (uint16_t)(acc);
    if ((status) != (0xFFFFU)) { goto L_031d; }
    acc = rom_report_instrument_error(5U, 0xE9U, acc, 0U, acc, 0xFFFFU);
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1EE2U, 0x0002U));
L_031d:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x72)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x72) + 2U));
    return acc;
}

/* ============================================================================
 * AB77:0000 (phys 0xAB770..0xAB8EC, size=381B)
 * Measurement gating window helper: coord
 * ============================================================================ */
uint16_t meas_gate_coord(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAB77U, ext_seg = 0xAB77U;
    (void)cur_val;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38)));
    if ((acc) != (0x1U)) { goto L_006f; }
    if ((tmp_val) != (0x14CU)) { goto L_0022; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x46)));
    if ((acc) != (0x270FU)) { goto L_0022; }
    acc = meas_core_set_state(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x44)));
L_0022:;
    if ((tmp_val) == (0x13DU)) { goto L_0030; }
    if ((tmp_val) != (0x13EU)) { goto L_0039; }
L_0030:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x72)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x72) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3c))) != (0x0U)) { goto L_009b; }
L_0039:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x72)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x72) + 2U));
    dst_reg = (uint16_t)(0x4045U);
    data_seg = 0x3B26U;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    mem_wr16(0x3B26U, 0x4045U, (uint16_t)(acc));
    acc = meas_core_get_state(tmp_val);
    mem_wr16(0x0374U, 0x4044U, (uint16_t)(acc));
    mem_wr16(0x9B00U, 0xAEE9U, (uint16_t)(0x6U));
    acc = call_bank1_api(0xAC25U, 0x0870U, dst_reg, mem_rd16(0xAB77U, (uint16_t)(0xdea)), 0U, 0U); /* meas_ipc_notify */
    goto L_0098;
L_006f:;
    if ((tmp_val) == (0x14CU)) { goto L_007c; }
    if ((tmp_val) != (0xFFFEU)) { goto L_009b; }
L_007c:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x24)));
    if ((acc) != (0x1U)) { goto L_009b; }
    acc = meas_chan_process_6(slot_idx, 0x1U);
L_0098:;
L_009b:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x72)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x72) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3e)));
    if ((acc) == (tmp_val)) { goto L_00ac; }
    if ((tmp_val) != (0xFFFEU)) { goto L_00cc; }
L_00ac:;
    acc = meas_val_coord_2(0x14DU);
    acc = param_meas_desc_set(slot_idx, 0x14U, frame_bp - 0x74, 0x1130U);
L_00cc:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x830AU, 0x7EC5U));
L_00db:;
    if ((tmp_val) == (0x13DU)) { goto L_00e9; }
    if ((tmp_val) != (0x13EU)) { goto L_010a; }
L_00e9:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x72)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x72) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3c), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3c))) - 1U));
L_00ef:;
    acc = (uint16_t)(step_cnt);
    acc = (uint16_t)((acc) + (0x3CU));
    acc = param_meas_desc_set(slot_idx, 0x13U, acc, limit_val);
    goto L_0177;
L_010a:;
    if ((tmp_val) != (0xFFFEU)) { goto L_0177; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x72)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x72) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3c), (uint16_t)(0x0U));
    goto L_00ef;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    slot_idx = (uint16_t)(acc);
    acc = meas_chan_process_8(acc);
    cur_val = (uint16_t)(acc);
    if ((acc) != (0x1U)) { goto L_013a; }
L_013a:;
    goto L_016f;
    acc = meas_chan_coord_5(meas_id, chan_id);
    status = (uint16_t)(acc);
    if ((status) == (0xFFFFU)) { goto L_0162; }
    goto L_00db;
L_0162:;
L_016f:;
    acc = rom_report_instrument_error(0U);
L_0177:;
    return acc;
}

/* ============================================================================
 * AB45:049D (phys 0xAB8ED..0xABA9E, size=434B)
 * Executive command opcode 338 handler: Histogram measurement class (Class 17) (dispatch)
 * ============================================================================ */
uint16_t exec_cmd_338_histogram_dispatch(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAB45U, ext_seg = 0xAB45U;
    (void)msg_off;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((uint16_t)(acc) <= (uint16_t)(0x2U)) { goto L_04b3; }
    goto L_0649;
L_04b3:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_04c2;
    case 1U: goto L_0511;
    case 2U: goto L_0511;
    default: break;
    }
L_04c2:;
    mem_wr16(0x2682U, 0x000CU, (uint16_t)(0x0U));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(0x001AU);
    data_seg = 0x2682U;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0xc)));
    mem_wr16(0x2682U, 0x001AU, (uint16_t)(acc));
    acc = (uint16_t)((acc) - 1U);
    acc = meas_chan_process_8(acc);
    slot_idx = (uint16_t)(acc);
    if ((slot_idx) == (0x1U)) { goto L_04ef; }
    goto L_0635;
L_04ef:;
    acc = (uint16_t)(mem_rd16(0x2682U, 0x001AU));
    acc = (uint16_t)((acc) - 1U);
    acc = param_meas_desc_get(acc, 0x11U, mem_rd16(0xAB45U, (uint16_t)(0xdf4)), mem_rd16(0xAB45U, (uint16_t)(0xdf6)));
    goto L_0649;
L_0511:;
    acc = (uint16_t)(mem_rd16(0x2682U, 0x001AU));
    acc = (uint16_t)((acc) - 1U);
    if ((int16_t)(acc) >= (int16_t)(0x8U)) { goto L_0549; }
    acc = (uint16_t)(mem_rd16(0x2682U, 0x001AU));
    acc = (uint16_t)((acc) - 1U);
    acc = param_trace_desc_get(acc, 0x1U, frame_bp - 6, 0x1130U);
    if ((cur_val) == (0x0U)) { goto L_0549; }
    goto L_0641;
L_0549:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    acc = (uint16_t)((acc) - (0x13DU));
    if ((uint16_t)(acc) > (uint16_t)(0xFU)) { goto L_0587; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0580;
    case 1U: goto L_0580;
    case 2U: goto L_0587;
    case 3U: goto L_0587;
    case 4U: goto L_0587;
    case 5U: goto L_0587;
    case 6U: goto L_0587;
    case 7U: goto L_0587;
    case 8U: goto L_0580;
    case 9U: goto L_0580;
    case 10U: goto L_0580;
    case 11U: goto L_0580;
    case 12U: goto L_0587;
    case 13U: goto L_0587;
    case 14U: goto L_0587;
    case 15U: goto L_0580;
    default: break;
    }
L_0580:;
    slot_idx = (uint16_t)(0x0U);
    goto L_0596;
L_0587:;
    if ((mem_rd16(0x2682U, 0x001CU)) == (0x0U)) { goto L_0580; }
    slot_idx = (uint16_t)(0xE8U);
L_0596:;
    acc = (uint16_t)(mem_rd16(0x2682U, 0x000CU));
    if ((int16_t)(acc) < (int16_t)(0x6U)) { goto L_05a7; }
    slot_idx = (uint16_t)(0x11EU);
L_05a7:;
    if ((slot_idx) == (0x0U)) { goto L_05b0; }
    goto L_0635;
L_05b0:;
    acc = (uint16_t)(mem_rd16(0x2682U, 0x000CU));
    mem_wr16(0x2682U, 0x000CU, (uint16_t)((mem_rd16(0x2682U, 0x000CU)) + 1U));
    tmp_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(tmp_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xAB45U, (uint16_t)(0xdf8))));
    data_seg = (uint16_t)(mem_rd16(0xAB45U, (uint16_t)(0xdfa)));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 6)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((acc) == (0x1U)) { goto L_0649; }
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0xFFFEU));
    acc = exec_cmd_068_histogram_process(src_reg, msg_seg);
    status = (uint16_t)(0x0U);
L_05f5:;
    dst_reg = (uint16_t)(0x000CU);
    data_seg = 0x2682U;
    acc = (uint16_t)(status);
    if ((int16_t)(acc) >= (int16_t)(mem_rd16(0x2682U, 0x000CU))) { goto L_0649; }
    src_reg = (uint16_t)(0x001AU);
    ext_seg = 0x2682U;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(0x2682U, 0x001AU));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    src_reg = (uint16_t)(status);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    src_reg = (uint16_t)((src_reg) + (mem_rd16(0xAB45U, (uint16_t)(0xdf8))));
    ext_seg = (uint16_t)(mem_rd16(0xAB45U, (uint16_t)(0xdfa)));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    acc = exec_cmd_067_histogram_coord(dst_reg, msg_seg);
    status = (uint16_t)((status) + 1U);
    goto L_05f5;
L_0635:;
L_0641:;
    acc = rom_report_instrument_error(0U);
L_0649:;
    return acc;
}

/* ============================================================================
 * AB45:064F (phys 0xABA9F..0xABBD1, size=307B)
 * Executive command opcode 69 handler: Histogram measurement class (Class 17) (coord)
 * ============================================================================ */
uint16_t exec_cmd_069_histogram_coord(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAB45U, ext_seg = 0xAB45U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)cur_val;
    cur_val = (uint16_t)(0x0U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a))) >= (int16_t)(0x0U)) { goto L_066d; }
    goto L_075c;
L_066d:;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)));
    if ((int16_t)(acc) < (int16_t)(0x8U)) { goto L_0678; }
    goto L_075c;
L_0678:;
    status = (uint16_t)(acc);
    acc = param_meas_desc_get(status, 0x14U, frame_bp - 4, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    if ((acc) != (slot_idx)) { goto L_069d; }
    goto L_077c;
L_069d:;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x1EE2U, 0x0002U), 0x1U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(0x1U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    if ((acc) != (0xFFFFU)) { goto L_06db; }
    acc = meas_val_coord_2(0x14DU);
    acc = wfm_hist_fpu_calc_3();
    goto L_0741;
L_06db:;
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x6U));
    acc = meas_slot_process_4(status, 0x1U, acc, msg_seg, frame_bp - 6, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_0723; }
    acc = rom_report_instrument_error(5U, 0xE9U, acc, 0U, acc, 0xFFFFU);
L_0712:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1EE2U, 0x0002U));
    goto L_077c;
L_0723:;
    if ((slot_idx) != (0xFFFFU)) { goto L_0737; }
    acc = meas_val_coord(0x14DU);
    goto L_073c;
L_0737:;
    acc = wfm_hist_fpu_calc_3();
L_073c:;
    acc = wfm_hist_fpu_calc_2();
L_0741:;
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x6U));
    acc = param_meas_desc_set(status, 0x14U, acc, msg_seg);
    goto L_0712;
L_075c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    if ((acc) == (0xFFFFU)) { goto L_077c; }
    acc = rom_report_instrument_error(5U, 0xE9U, acc, 0U, acc, 0xFFFFU);
L_077c:;
    return acc;
}

/* ============================================================================
 * AB45:0782 (phys 0xABBD2..0xABBF3, size=34B)
 * Executive command opcode 309 handler: Histogram measurement class (Class 17) (get_state)
 * ============================================================================ */
uint16_t exec_cmd_309_histogram_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x10U));
    acc = param_meas_global_set(0U, 0x3U, acc, msg_seg);
    return acc;
}

/* ============================================================================
 * AB45:07A4 (phys 0xABBF4..0xABC86, size=147B)
 * Executive command opcode 79 handler: Histogram measurement class (Class 17) (process)
 * ============================================================================ */
uint16_t exec_cmd_079_histogram_process(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAB45U, ext_seg = 0xAB45U;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_081c; }
    acc = param_meas_desc_get(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)), 0x14U, frame_bp - 2, 0x1130U);
    if ((status) == (0xFFFFU)) { goto L_080e; }
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x1EE2U, 0x0002U), 0x1U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(0x1U));
    acc = wfm_hist_fpu_calc_3();
    acc = wfm_hist_fpu_calc_2();
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1EE2U, 0x0002U));
    goto L_0831;
L_080e:;
    acc = (uint16_t)(0xCCU);
    goto L_0828;
L_081c:;
    acc = (uint16_t)(0x116U);
L_0828:;
    acc = rom_report_instrument_error(1U, acc);
L_0831:;
    return acc;
}

/* ============================================================================
 * AB45:0837 (phys 0xABC87..0xABCA8, size=34B)
 * Executive command opcode 70 handler: Histogram measurement class (Class 17) (get_state)
 * ============================================================================ */
uint16_t exec_cmd_070_histogram_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_meas_global_set(0U, 0xBU, acc, msg_seg);
    return acc;
}

/* ============================================================================
 * AB45:0859 (phys 0xABCA9..0xABD1B, size=115B)
 * Executive command opcode 349 handler: Histogram measurement class (Class 17) (process)
 * ============================================================================ */
uint16_t exec_cmd_349_histogram_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAB45U, ext_seg = 0xAB45U;
    acc = param_inst_master_get(0U, 0x2CU, frame_bp - 2, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((acc) == (status)) { goto L_08c6; }
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x1EE2U, 0x0002U), 0x1U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(0x1U));
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_inst_master_set(0U, 0x2CU, acc, msg_seg);
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1EE2U, 0x0002U));
L_08c6:;
    return acc;
}

/* ============================================================================
 * AB45:08CC (phys 0xABD1C..0xABE00, size=229B)
 * Executive command opcode 72 handler: Histogram measurement class (Class 17) (dispatch)
 * ============================================================================ */
uint16_t exec_cmd_072_histogram_dispatch(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAB45U, ext_seg = 0xAB45U;
    (void)slot_idx; (void)src_reg; (void)ext_seg;
    src_reg = (uint16_t)(0x0008U);
    ext_seg = 0x264BU;
    acc = (uint16_t)(mem_rd16(0x264BU, 0x001AU));
    if ((acc) == (mem_rd16(0x264BU, 0x0008U))) { goto L_08e8; }
    goto L_0968;
L_08e8:;
    acc = param_meas_global_get(0U, 0xDU, frame_bp - 2, 0x1130U);
L_08fc:;
    if ((int16_t)(status) < (int16_t)(0x8U)) { goto L_093c; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    acc = (uint16_t)((acc) - (0x13DU));
    if ((uint16_t)(acc) <= (uint16_t)(0xFU)) { goto L_0913; }
    goto L_0996;
L_0913:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_093c;
    case 1U: goto L_093c;
    case 2U: goto L_0996;
    case 3U: goto L_0996;
    case 4U: goto L_0996;
    case 5U: goto L_0996;
    case 6U: goto L_0996;
    case 7U: goto L_0996;
    case 8U: goto L_093c;
    case 9U: goto L_093c;
    case 10U: goto L_093c;
    case 11U: goto L_093c;
    case 12U: goto L_0996;
    case 13U: goto L_0996;
    case 14U: goto L_0996;
    case 15U: goto L_093c;
    default: break;
    }
L_093c:;
    acc = meas_chan_fpu_compare(msg_off, msg_seg);
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x10U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = meas_limit_dispatch_2(status, mem_rd16(data_seg, (uint16_t)(dst_reg + 6)), 0x1U, acc, msg_seg);
    goto L_09a8;
L_0968:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
    acc = meas_chan_process_8(acc);
    slot_idx = (uint16_t)(acc);
    if ((acc) != (0x1U)) { goto L_0988; }
    goto L_08fc;
L_0988:;
    goto L_09a3;
L_0996:;
L_09a3:;
    acc = rom_report_instrument_error(0U);
L_09a8:;
    return acc;
}

/* ============================================================================
 * AB45:09B1 (phys 0xABE01..0xABEAE, size=174B)
 * Executive command opcode 74 handler: Histogram measurement class (Class 17) (coord)
 * ============================================================================ */
uint16_t exec_cmd_074_histogram_coord(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAB45U, ext_seg = 0xAB45U;
    (void)cur_val; (void)tmp_val;
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    ext_seg = mem_rd16(data_seg, (uint16_t)((dst_reg) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1a)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    if ((acc) != (0xFFFEU)) { goto L_0a40; }
    status = (uint16_t)(0x0U);
L_09d7:;
    if ((int16_t)(status) >= (int16_t)(0x6U)) { goto L_0a59; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = meas_slot_copy_buf(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)), status, frame_bp - 6, 0x1130U);
    acc = (uint16_t)(frame_bp - 6);
    data_reg = (uint16_t)(0x1130U);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((acc) == (0xFFFFU)) { goto L_0a3b; }
    acc = meas_val_eval(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), frame_bp - 0xe, 0x1130U);
    acc = (uint16_t)(step_cnt);
    acc = (uint16_t)((acc) + (0x1EU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = meas_limit_dispatch_2(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), 0x1U, acc, limit_val);
L_0a3b:;
    status = (uint16_t)((status) + 1U);
    goto L_09d7;
L_0a40:;
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x6U));
    acc = param_meas_global_set(0U, 0x4U, acc, msg_seg);
L_0a59:;
    return acc;
}

/* ============================================================================
 * AB45:0A5F (phys 0xABEAF..0xABF1A, size=108B)
 * Executive command opcode 76 handler: Histogram measurement class (Class 17) (coord)
 * ============================================================================ */
uint16_t exec_cmd_076_histogram_coord(void)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAB45U;
    (void)cur_val; (void)tmp_val;
    acc = param_meas_global_get(0U, 0xDU, frame_bp - 2, 0x1130U);
    if ((status) == (0xFFFFU)) { goto L_0a8d; }
    acc = meas_chan_fpu_calc_2(status);
L_0a8d:;
    acc = meas_desc_get_record(0x3E7U, frame_bp - 0x8e, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x24);
    data_reg = (uint16_t)(0x1130U);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x28)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x28) + 2U));
    acc = (uint16_t)(limit_val);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0xD7U));
    acc = meas_param_dispatch_2(status, dst_reg, data_reg);
    return acc;
}

/* ============================================================================
 * AB45:0ACB (phys 0xABF1B..0xABF4F, size=53B)
 * Executive command opcode 75 handler: Histogram measurement class (Class 17) (process)
 * ============================================================================ */
uint16_t exec_cmd_075_histogram_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAB45U;
    (void)msg_off;
    acc = param_meas_global_get(0U, 0xDU, frame_bp - 2, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(status);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0xc), (uint16_t)(acc));
    acc = exec_scale_cmd_fpu_scale(dst_reg, msg_seg);
    return acc;
}

/* ============================================================================
 * AB45:0B00 (phys 0xABF50..0xABF58, size=9B)
 * Executive command opcode 77 handler: Histogram measurement class (Class 17) (get_state)
 * ============================================================================ */
uint16_t exec_cmd_077_histogram_get_state(void)
{
    uint16_t acc = 0U;
    return acc;
}

/* ============================================================================
 * AB45:0B09 (phys 0xABF59..0xABF99, size=65B)
 * Executive command opcode 115 handler: Histogram measurement class (Class 17) (process)
 * ============================================================================ */
uint16_t exec_cmd_115_histogram_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAB45U;
    (void)msg_off; (void)msg_seg; (void)status;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((acc) != (0x1U)) { goto L_0b26; }
    status = (uint16_t)(0x1U);
    acc = meas_global_get_state();
    goto L_0b30;
L_0b26:;
    status = (uint16_t)(0x0U);
    acc = meas_global_process_2();
L_0b30:;
    acc = param_meas_global_set(0U, 0x8U, frame_bp - 2, 0x1130U);
    return acc;
}

/* ============================================================================
 * AB45:0B4A (phys 0xABF9A..0xABFA2, size=9B)
 * Executive command opcode 192 handler: Histogram measurement class (Class 17) (get_state)
 * ============================================================================ */
uint16_t exec_cmd_192_histogram_get_state(void)
{
    uint16_t acc = 0U;
    return acc;
}

/* ============================================================================
 * AB45:0B53 (phys 0xABFA3..0xABFFD, size=91B)
 * Executive command opcode 116 handler: Histogram measurement class (Class 17) (process)
 * ============================================================================ */
uint16_t exec_cmd_116_histogram_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAB45U;
    (void)msg_off; (void)msg_seg;
    acc = param_meas_global_get(0U, 0xDU, frame_bp - 2, 0x1130U);
    if ((status) == (0xFFFFU)) { goto L_0ba8; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    if ((acc) != (0x1U)) { goto L_0ba8; }
    acc = param_meas_desc_get(status, 0x16U, frame_bp - 4, 0x1130U);
    acc = param_meas_global_set(0U, 0xEU, frame_bp - 4, 0x1130U);
L_0ba8:;
    return acc;
}

/* ============================================================================
 * AB45:0BAE (phys 0xABFFE..0xAC030, size=51B)
 * Executive command opcode 146 handler: Histogram measurement class (Class 17) (process)
 * ============================================================================ */
uint16_t exec_cmd_146_histogram_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAB45U;
    (void)msg_off; (void)msg_seg; (void)status;
    status = (uint16_t)(0x3E7U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) != (0x0U)) { goto L_0bc7; }
    status = (uint16_t)(0xFFFFU);
L_0bc7:;
    acc = param_meas_global_set(0U, 0xEU, frame_bp - 2, 0x1130U);
    return acc;
}

/* ============================================================================
 * AB45:0BE1 (phys 0xAC031..0xAC07A, size=74B)
 * Histogram measurement class (Class 17): process
 * ============================================================================ */
uint16_t histogram_process(uint16_t meas_id)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAB45U, ext_seg = 0xAB45U;
    (void)meas_id;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_0c13; }
    acc = meas_global_process_2();
    acc = param_meas_global_set(0U, 0xDU, frame_bp + 0xa, 0x1130U);
    acc = meas_global_get_state();
    goto L_0c27;
L_0c13:;
    acc = param_meas_global_set(0U, 0xDU, frame_bp + 0xa, 0x1130U);
L_0c27:;
    return acc;
}

/* ============================================================================
 * AB45:0C2B (phys 0xAC07B..0xAC18C, size=274B)
 * Histogram measurement class (Class 17): coord
 * ============================================================================ */
uint16_t histogram_coord(uint16_t meas_id)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAB45U, ext_seg = 0xAB45U;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(meas_id);
    if ((acc) != (mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)))) { goto L_0c4f; }
    acc = histogram_process(0xFFFFU);
    goto L_0d23;
L_0c4f:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = param_meas_desc_get(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)), 0x16U, frame_bp - 2, 0x1130U);
    acc = param_meas_val_get(0x14CU, 0x1U, frame_bp - 4, 0x1130U);
    if ((int16_t)(slot_idx) > (int16_t)(0x0U)) { goto L_0c89; }
    goto L_0d26;
L_0c89:;
    acc = (uint16_t)(meas_id);
    if ((acc) == (status)) { goto L_0c94; }
    goto L_0d26;
L_0c94:;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x1EE2U, 0x0002U), 0x1U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(0x1U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x24)));
    if ((acc) != (0x1U)) { goto L_0ccb; }
    acc = meas_chan_process_6(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)), 0x1U);
L_0ccb:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = meas_chan_process_7(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = param_meas_desc_get(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)), 0x11U, frame_bp - 6, 0x1130U);
    if ((cur_val) != (0x1U)) { goto L_0d17; }
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = meas_core_dispatch(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)), 0x16U);
L_0d17:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1EE2U, 0x0002U));
L_0d23:;
L_0d26:;
    if ((int16_t)(meas_id) >= (int16_t)(0x8U)) { goto L_0d37; }
    acc = meas_chan_process_12(meas_id);
L_0d37:;
    return acc;
}

/* ============================================================================
 * AB45:0D3D (phys 0xAC18D..0xAC1F7, size=107B)
 * Executive command opcode 71 handler: Histogram measurement class (Class 17) (process)
 * ============================================================================ */
uint16_t exec_cmd_071_histogram_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAB45U, ext_seg = 0xAB45U;
    (void)src_reg; (void)ext_seg;
    src_reg = (uint16_t)(0x0008U);
    ext_seg = 0x264BU;
    acc = (uint16_t)(mem_rd16(0x264BU, 0x001AU));
    if ((acc) != (mem_rd16(0x264BU, 0x0008U))) { goto L_0d71; }
    acc = call_bank1_api(0xADDAU, 0x0000U, 0U, 0U, 0U, 0U); /* meas_get_active_channel */
    status = (uint16_t)(acc);
L_0d5e:;
    acc = meas_param_dispatch_2(status, msg_off, msg_seg);
    goto L_0da2;
L_0d71:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    status = (uint16_t)(acc);
    acc = meas_chan_process_8(acc);
    slot_idx = (uint16_t)(acc);
    if ((acc) == (0x1U)) { goto L_0d5e; }
    acc = rom_report_instrument_error(5U, slot_idx, acc, 0U, acc, 0xFFFFU);
L_0da2:;
    return acc;
}

/* ============================================================================
 * AB45:0DA8 (phys 0xAC1F8..0xAC200, size=9B)
 * Parameter DB Class 17 (histogram) SET handler
 * ============================================================================ */
uint16_t param_histogram_set(void)
{
    uint16_t acc = 0U;
    return acc;
}

/* ============================================================================
 * AB45:0DB1 (phys 0xAC201..0xAC209, size=9B)
 * Parameter DB Class 17 (histogram) GET handler
 * ============================================================================ */
uint16_t param_histogram_get(void)
{
    uint16_t acc = 0U;
    return acc;
}

/* ============================================================================
 * AB77:0A9A (phys 0xAC20A..0xAC212, size=9B)
 * Measurement gating window helper: get_state
 * ============================================================================ */
uint16_t meas_gate_get_state(void)
{
    uint16_t acc = 0U;
    return acc;
}

/* ============================================================================
 * AC25:0000 (phys 0xAC250..0xAC4C1, size=626B)
 * Core 80287 FPU measurement engine: coord
 * ============================================================================ */
uint16_t meas_core_coord(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAC25U, ext_seg = 0xAC25U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)chan_idx; (void)cur_val; (void)mode_val;
    acc = meas_desc_get_record(meas_id, frame_bp - 0x6c, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x6c);
    data_reg = (uint16_t)(0x1130U);
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
    acc = meas_desc_get_record(0x3E7U, frame_bp - 0xd6, 0x1130U);
    acc = (uint16_t)(frame_bp - 0xd6);
    data_reg = (uint16_t)(0x1130U);
    rec_off = (uint16_t)(acc);
    flags = (uint16_t)(data_reg);
    mem_wr16(0x2684U, 0x0000U, (uint16_t)(0x14U));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x70)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x70) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    mem_wr16(0x2684U, 0x0002U, (uint16_t)(acc));
    acc = call_bank1_api(0xAC25U, 0x0870U, dst_reg, mem_rd16(0xAC25U, (uint16_t)(0xa06)), 0U, 0U); /* meas_ipc_notify */
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x70)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x70) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x70)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x70) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x42)));
    if ((acc) == (mem_rd16(ext_seg, (uint16_t)(src_reg)))) { goto L_0091; }
    mem_wr16(0x2684U, 0x0000U, (uint16_t)(0x13U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x44)));
    mem_wr16(0x2684U, 0x0004U, (uint16_t)(acc));
    acc = call_bank1_api(0xAC25U, 0x0870U, dst_reg, mem_rd16(0xAC25U, (uint16_t)(0xa06)), 0U, 0U); /* meas_ipc_notify */
L_0091:;
    mem_wr16(0x2684U, 0x0000U, (uint16_t)(0x9U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x70)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x70) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x40)));
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_00d6; }
    if ((acc) != (0x1U)) { goto L_0101; }
    mem_wr16(0x2684U, 0x0004U, (uint16_t)(0x2U));
L_00b3:;
    acc = call_bank1_api(0xAC25U, 0x0870U, dst_reg, mem_rd16(0xAC25U, (uint16_t)(0xa06)), 0U, 0U); /* meas_ipc_notify */
    acc = meas_core_fpu_compare(step_cnt, limit_val, rec_off, flags);
    goto L_00fe;
L_00d6:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x70)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x70) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a))) != (0x0U)) { goto L_00eb; }
    mem_wr16(0x2684U, 0x0004U, (uint16_t)(0x0U));
    goto L_00b3;
L_00eb:;
    acc = meas_core_process(step_cnt, limit_val, rec_off, flags);
L_00fe:;
L_0101:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xda)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xda) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x70)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x70) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x34)));
    if ((acc) == (mem_rd16(ext_seg, (uint16_t)(src_reg + 0x34)))) { goto L_0120; }
    acc = meas_core_dispatch(meas_id, 0xFU);
L_0120:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xda)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xda) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x70)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x70) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x60)));
    if ((acc) == (mem_rd16(ext_seg, (uint16_t)(src_reg + 0x60)))) { goto L_013f; }
    acc = meas_core_dispatch(meas_id, 0x1FU);
L_013f:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xda)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xda) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x70)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x70) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2c)));
    if ((acc) == (mem_rd16(ext_seg, (uint16_t)(src_reg + 0x2c)))) { goto L_015e; }
    acc = meas_core_dispatch(meas_id, 0xCU);
L_015e:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xda)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xda) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x70)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x70) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x64)));
    if ((acc) == (mem_rd16(ext_seg, (uint16_t)(src_reg + 0x64)))) { goto L_017d; }
    acc = meas_core_dispatch(meas_id, 0x21U);
L_017d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xda)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xda) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x70)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x70) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x36)));
    if ((acc) == (mem_rd16(ext_seg, (uint16_t)(src_reg + 0x36)))) { goto L_019c; }
    acc = meas_core_dispatch(meas_id, 0x10U);
L_019c:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xda)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xda) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x70)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x70) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x62)));
    if ((acc) == (mem_rd16(ext_seg, (uint16_t)(src_reg + 0x62)))) { goto L_01bb; }
    acc = meas_core_dispatch(meas_id, 0x20U);
L_01bb:;
    mem_wr16(0x2684U, 0x0004U, (uint16_t)(0x0U));
    cur_val = (uint16_t)(0x0U);
    if ((chan_id) != (0xFFFEU)) { goto L_023a; }
    status = (uint16_t)(0x0U);
    slot_idx = (uint16_t)(0x0U);
L_01da:;
    if ((int16_t)(slot_idx) >= (int16_t)(0x6U)) { goto L_022a; }
    acc = meas_slot_copy_buf(meas_id, slot_idx, frame_bp - 0xde, 0x1130U);
    acc = (uint16_t)(frame_bp - 0xde);
    data_reg = (uint16_t)(0x1130U);
    mode_val = (uint16_t)(acc);
    chan_idx = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe2)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe2) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((acc) == (0xFFFFU)) { goto L_0225; }
    acc = meas_core_get_state(acc);
    cur_val = (uint16_t)(acc);
    mem_wr16(0x2684U, 0x0004U, (uint16_t)((mem_rd16(0x2684U, 0x0004U)) | (acc)));
    status = (uint16_t)((status) + 1U);
L_0225:;
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_01da;
L_022a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x70)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x70) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3c)));
    if ((acc) != (0x2U)) { goto L_0252; }
    status = (uint16_t)((status) - 1U);
    goto L_0252;
L_023a:;
    status = (uint16_t)(0x1U);
    acc = meas_core_get_state(chan_id);
    mem_wr16(0x2684U, 0x0004U, (uint16_t)(acc));
L_0252:;
    mem_wr16(0x2684U, 0x0000U, (uint16_t)(0x7U));
    acc = call_bank1_api(0xAC25U, 0x0870U, dst_reg, mem_rd16(0xAC25U, (uint16_t)(0xa06)), 0U, 0U); /* meas_ipc_notify */
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * AC25:0272 (phys 0xAC4C2..0xAC53A, size=121B)
 * Core 80287 FPU measurement engine: process
 * ============================================================================ */
uint16_t meas_core_process(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAC25U;
    mem_wr16(0x2684U, 0x0004U, (uint16_t)(0x1U));
    acc = call_bank1_api(0xAC25U, 0x0870U, dst_reg, mem_rd16(0xAC25U, (uint16_t)(0xa06)), 0U, 0U); /* meas_ipc_notify */
    acc = meas_core_fpu_compare(meas_id, chan_id, slot_idx, out_off);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = meas_core_dispatch(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x5U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = meas_core_dispatch(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x1CU);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = meas_core_dispatch(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x6U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = meas_core_dispatch(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x1DU);
    return acc;
}

/* ============================================================================
 * AC25:02EB (phys 0xAC53B..0xAC661, size=295B)
 * Core 80287 FPU measurement engine: fpu_compare (80287 FPU)
 * ============================================================================ */
uint16_t meas_core_fpu_compare(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAC25U, ext_seg = 0xAC25U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)meas_id; (void)chan_id; (void)slot_idx; (void)out_off; (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x40))) == (0x0U)) { goto L_02fc; }
    goto L_03b9;
L_02fc:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x40)));
    if ((acc) == (mem_rd16(ext_seg, (uint16_t)(src_reg + 0x40)))) { goto L_030b; }
    goto L_03b9;
L_030b:;
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20)))) < (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x20))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20)))) > (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x20))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) == (cmp_rhs)) { goto L_032c; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = meas_core_dispatch(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x9U);
L_032c:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5c)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5c)))) < (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x5c))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5c)))) > (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x5c))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0353; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = meas_core_dispatch(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x1EU);
L_0353:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1c)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1c)))) < (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x1c))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1c)))) > (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x1c))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) == (cmp_rhs)) { goto L_037a; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = meas_core_dispatch(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x8U);
L_037a:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x24)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x24)))) < (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x24))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x24)))) > (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x24))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) == (cmp_rhs)) { goto L_03a1; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = meas_core_dispatch(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0xAU);
L_03a1:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x28)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x28)))) < (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x28))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x28)))) > (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x28))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) == (cmp_rhs)) { goto L_040e; }
    goto L_03fd;
L_03b9:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = meas_core_dispatch(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x9U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = meas_core_dispatch(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x1EU);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = meas_core_dispatch(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x8U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = meas_core_dispatch(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0xAU);
L_03fd:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = meas_core_dispatch(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0xBU);
L_040e:;
    return acc;
}

/* ============================================================================
 * AC25:0412 (phys 0xAC662..0xAC769, size=264B)
 * Core 80287 FPU measurement engine: process
 * ============================================================================ */
uint16_t meas_core_process_2(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U;
    acc = meas_core_dispatch(0x3E7U, 0x15U);
    acc = param_meas_desc_get(0x3E7U, 0x15U, frame_bp - 2, 0x1130U);
    if ((status) != (0x0U)) { goto L_0493; }
    acc = meas_core_dispatch(0x3E7U, 0x8U);
    acc = meas_core_dispatch(0x3E7U, 0x9U);
    acc = meas_core_dispatch(0x3E7U, 0x1EU);
    acc = meas_core_dispatch(0x3E7U, 0xAU);
    acc = meas_core_dispatch(0x3E7U, 0xBU);
L_0493:;
    acc = meas_core_dispatch(0x3E7U, 0xCU);
    acc = meas_core_dispatch(0x3E7U, 0x21U);
    acc = meas_core_dispatch(0x3E7U, 0xFU);
    acc = meas_core_dispatch(0x3E7U, 0x1FU);
    acc = meas_core_dispatch(0x3E7U, 0x10U);
    acc = meas_core_dispatch(0x3E7U, 0x20U);
    mem_wr16(0x2684U, 0x0000U, (uint16_t)(0x6U));
    mem_wr16(0x2684U, 0x0002U, (uint16_t)(0xFFFFU));
    mem_wr16(0x2684U, 0x0004U, (uint16_t)(0x3FU));
    acc = call_bank1_api(0xAC25U, 0x0870U, dst_reg, mem_rd16(0xAC25U, (uint16_t)(0xa06)), 0U, 0U); /* meas_ipc_notify */
    return acc;
}

/* ============================================================================
 * AC25:051A (phys 0xAC76A..0xAC965, size=508B)
 * Core 80287 FPU measurement engine: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t meas_core_dispatch(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAC25U, ext_seg = 0xAC25U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)slot_idx; (void)step_cnt; (void)fp_tmp;
    acc = meas_desc_get_record(meas_id, frame_bp - 0x66, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x66);
    data_reg = (uint16_t)(0x1130U);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x16)));
    tmp_val = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x16))));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x12)));
    limit_val = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x12))));
    fp_acc = (double)(int16_t)(limit_val);
    fp_acc = ((double)(int16_t)(limit_val) - (double)(int16_t)(tmp_val));
    step_cnt = (uint16_t)(int16_t)(fp_acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x3E7U)) { goto L_056f; }
    mem_wr16(0x2684U, 0x0002U, (uint16_t)(0xFFFFU));
    goto L_057e;
L_056f:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x2684U;
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    mem_wr16(0x2684U, 0x0002U, (uint16_t)(acc));
L_057e:;
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) - (0x5U));
    if ((uint16_t)(acc) <= (uint16_t)(0x1CU)) { goto L_058c; }
L_058c:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_05cf;
    case 1U: goto L_0612;
    case 3U: goto L_0687;
    case 4U: goto L_06e7;
    case 17U: goto L_0672;
    case 23U: goto L_0624;
    case 24U: goto L_0660;
    default: break;
    }
L_05cf:;
    mem_wr16(0x2684U, 0x0000U, (uint16_t)(0xFU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x12)));
L_05df:;
    acc = rom_fpu_check_exception(0U);
    acc = vertical_cfg_fpu_scale_5(meas_id, 0U, 0U, 0U, 0U);
    acc = rom_fpu_check_exception(0U);
    acc = meas_core_fpu_scale(0U, 0U, 0U, 0U);
    mem_wr16(0x2684U, 0x0004U, (uint16_t)(acc));
    mem_wr16(0x2684U, 0x0006U, (uint16_t)(0x0U));
L_0609:;
L_0612:;
    mem_wr16(0x2684U, 0x0000U, (uint16_t)(0xEU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x16)));
    goto L_05df;
L_0624:;
    mem_wr16(0x2684U, 0x0000U, (uint16_t)(0xFU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x54)));
L_0634:;
    acc = rom_fpu_check_exception(0U);
    acc = vertical_cfg_fpu_scale_5(meas_id, 0U, 0U, 0U, 0U);
    acc = rom_fpu_check_exception(0U);
    acc = meas_core_fpu_scale(0U, 0U, 0U, 0U);
    mem_wr16(0x2684U, 0x0004U, (uint16_t)(acc));
    mem_wr16(0x2684U, 0x0006U, (uint16_t)(0x1U));
    goto L_0609;
L_0660:;
    mem_wr16(0x2684U, 0x0000U, (uint16_t)(0xEU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x58)));
    goto L_0634;
L_0672:;
    mem_wr16(0x2684U, 0x0000U, (uint16_t)(0x13U));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x44)));
    mem_wr16(0x2684U, 0x0004U, (uint16_t)(acc));
    goto L_0609;
L_0687:;
    mem_wr16(0x2684U, 0x0000U, (uint16_t)(0xBU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x40)));
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_06c2; }
    if ((acc) == (0x1U)) { goto L_06a2; }
L_06a2:;
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1c)));
L_06a6:;
    acc = rom_fpu_check_exception(0U);
    acc = vertical_cfg_fpu_scale_5(meas_id, 0U, 0U, 0U, 0U);
    acc = rom_fpu_check_exception(0U);
    acc = meas_core_fpu_scale(0U, 0U, 0U, 0U);
    goto L_06d9;
L_06c2:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1c)));
L_06c9:;
    fp_acc = (fp_acc * mem_fpu_rd64_bits(mem_rd64(0xAC25U, (uint16_t)(0xa08))));
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F7CB_002F(0U);
L_06d9:;
    mem_wr16(0x2684U, 0x0004U, (uint16_t)(acc));
L_06e7:;
    mem_wr16(0x2684U, 0x0000U, (uint16_t)(0xCU));
    mem_wr16(0x2684U, 0x0006U, (uint16_t)(0x0U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x40)));
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_070d; }
    if ((acc) == (0x1U)) { goto L_0707; }
L_0707:;
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20)));
    goto L_06a6;
L_070d:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20)));
    goto L_06c9;
    return acc;
}

/* ============================================================================
 * AC72:0246 (phys 0xAC966..0xAC993, size=46B)
 * Measurement statistical accumulator: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t meas_stat_fpu_calc(void)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAC72U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_acc; (void)fp_tmp;
    mem_wr16(0x0C46U, 0x8B0EU, (uint16_t)(0xCU));
    mem_wr16(0x0C46U, 0x8B14U, (uint16_t)(0x1U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x40)));
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_026d; }
    if ((acc) == (0x1U)) { goto L_0266; }
L_0266:;
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5c)));
L_026d:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5c)));
    return acc;
}

/* ============================================================================
 * AC72:0274 (phys 0xAC994..0xAC995, size=2B)
 * Measurement statistical accumulator: get_state
 * ============================================================================ */
uint16_t meas_stat_get_state(void)
{
    uint16_t acc = 0U;
    return acc;
}

/* ============================================================================
 * AC25:0893 (phys 0xACAE3..0xACB1D, size=59B)
 * Core 80287 FPU measurement engine: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t meas_core_fpu_scale(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off)
{
    double fp_val = 0.0;
    uint16_t acc = 0U, dst_reg = 0U, data_seg = 0xAC25U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)chan_id; (void)slot_idx; (void)out_off; (void)fp_tmp; (void)dst_reg; (void)data_seg;
    fp_acc = (double)(int16_t)(mem_rd16(0xAC25U, (uint16_t)(0xa1c)));
    fp_val = ((double)(int16_t)(mem_rd16(0xAC25U, (uint16_t)(0xa1c))));
    dst_reg = (uint16_t)(0x0010U);
    data_seg = 0x1EE2U;
    fp_acc = (double)(int16_t)(meas_id);
    fp_acc = ((double)(int16_t)(meas_id) - mem_fpu_rd64_bits(mem_rd64(0xAC25U, (uint16_t)(0xa14))));
    fp_acc = (fp_acc * mem_fpu_rd64(0x1EE2U, 0x0010U));
    fp_acc = (fp_acc + fp_val);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F7CB_002F(0U);
    return acc;
}

/* ============================================================================
 * AC25:08CE (phys 0xACB1E..0xACB53, size=54B)
 * Fetch and scale waveform sample onto 80287 FPU stack
 * ============================================================================ */
uint16_t fpu_fetch_scaled_sample_impl(uint16_t wfm_id)
{
    double fp_val = 0.0;
    uint16_t acc = 0U, dst_reg = 0U, data_seg = 0xAC25U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp; (void)dst_reg; (void)data_seg;
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x1F40U));
    acc = rom_fpu_load_i16(1U, acc);
    fp_val = (fp_acc);
    dst_reg = (uint16_t)(0x0010U);
    data_seg = 0x1EE2U;
    fp_acc = 1.0;
    fp_acc = (1.0 / mem_fpu_rd64(0x1EE2U, 0x0010U));
    fp_acc = (fp_acc * fp_val);
    fp_acc = (fp_acc + mem_fpu_rd64_bits(mem_rd64(0xAC25U, (uint16_t)(0xa14))));
    return acc;
}

/* ============================================================================
 * AC25:0904 (phys 0xACB54..0xACBC0, size=109B)
 * Core 80287 FPU measurement engine: get_state
 * ============================================================================ */
uint16_t meas_core_get_state(uint16_t meas_id)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, stack_sp = 0U, data_seg = 0xAC25U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    status = (uint16_t)(0x0U);
    acc = (uint16_t)(meas_id);
    base_reg = (uint16_t)(0x923U);
    cnt_reg = (uint16_t)(0x8U);
L_0918:;
    base_reg = (uint16_t)((base_reg) + 1U);
    base_reg = (uint16_t)((base_reg) + 1U);
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(0xAC25U, (uint16_t)(base_reg)));
    if (--cnt_reg != 0U) { goto L_0918; }
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0968; }
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(0x3E01U);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 1), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 1))) + (acc)));
    src_reg = (uint16_t)((src_reg) + 1U);
    mem_wr16(data_seg, (uint16_t)(base_reg + 1), (uint16_t)((mem_rd16(data_seg, (uint16_t)(base_reg + 1))) + (acc)));
    acc = (uint16_t)((acc) - 1U);
    mem_wr16(data_seg, (uint16_t)(src_reg + 1), (uint16_t)((mem_rd16(data_seg, (uint16_t)(src_reg + 1))) + (cnt_reg)));
    mem_wr16(data_seg, (uint16_t)(src_reg + 9), (uint16_t)((mem_rd16(data_seg, (uint16_t)(src_reg + 9))) | (data_reg)));
    frame_bp = (uint16_t)((frame_bp) + 1U);
    mem_wr16(0x1130U, (uint16_t)(frame_bp + src_reg + 9), (uint16_t)((mem_rd16(0x1130U, (uint16_t)(frame_bp + src_reg + 9))) | (cnt_reg)));
    dst_reg = (uint16_t)((dst_reg) - 1U);
    mem_wr16(data_seg, (uint16_t)(base_reg + dst_reg + 9), (uint16_t)((mem_rd16(data_seg, (uint16_t)(base_reg + dst_reg + 9))) | (base_reg)));
    src_reg = (uint16_t)(stack_sp);
    mem_wr16(data_seg, (uint16_t)(base_reg + src_reg + 1), (uint16_t)((mem_rd16(data_seg, (uint16_t)(base_reg + src_reg + 1))) | (dst_reg)));
    goto L_096b;
    acc = (uint16_t)(0x2U);
    goto L_096b;
    acc = (uint16_t)(0x4U);
    goto L_096b;
    acc = (uint16_t)(0x8U);
    goto L_096b;
    acc = (uint16_t)(0x20U);
    goto L_096b;
    acc = (uint16_t)(0x10U);
    goto L_096b;
    acc = (uint16_t)(0x3FU);
    goto L_096b;
L_0968:;
    acc = (uint16_t)(status);
L_096b:;
    return acc;
}

/* ============================================================================
 * AC25:0971 (phys 0xACBC1..0xACBDD, size=29B)
 * Core 80287 FPU measurement engine: get_state
 * ============================================================================ */
uint16_t meas_core_get_state_2(uint16_t meas_id)
{
    uint16_t acc = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = (uint16_t)(meas_id);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0987; }
    if ((acc) != (0x1U)) { goto L_098a; }
    acc = (uint16_t)(0xFFFFU);
    goto L_098a;
L_0987:;
    acc = (uint16_t)(0x1U);
L_098a:;
    return acc;
}

/* ============================================================================
 * AC25:098E (phys 0xACBDE..0xACC03, size=38B)
 * Core 80287 FPU measurement engine: set_state
 * ============================================================================ */
uint16_t meas_core_set_state(uint16_t meas_id)
{
    uint16_t acc = 0U, dst_reg = 0U;
    mem_wr16(0x2684U, 0x0000U, (uint16_t)(0x1DU));
    acc = (uint16_t)(meas_id);
    mem_wr16(0x2684U, 0x0002U, (uint16_t)(acc));
    acc = call_bank1_api(0xAC25U, 0x0870U, dst_reg, mem_rd16(0xAC25U, (uint16_t)(0xa06)), 0U, 0U); /* meas_ipc_notify */
    return acc;
}

/* ============================================================================
 * AC25:09B4 (phys 0xACC04..0xACC52, size=79B)
 * Core 80287 FPU measurement engine: process
 * ============================================================================ */
uint16_t meas_core_process_3(uint16_t meas_id)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, ext_seg = 0xAC25U;
    (void)cur_val; (void)slot_idx;
    acc = meas_desc_get_record(meas_id, frame_bp - 0x66, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x66);
    data_reg = (uint16_t)(0x1130U);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    mem_wr16(0x2684U, 0x0000U, (uint16_t)(0x6U));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 2)));
    mem_wr16(0x2684U, 0x0002U, (uint16_t)(acc));
    mem_wr16(0x2684U, 0x0004U, (uint16_t)(0x3FU));
    acc = call_bank1_api(0xAC25U, 0x0870U, dst_reg, mem_rd16(0xAC25U, (uint16_t)(0xa06)), 0U, 0U); /* meas_ipc_notify */
    return acc;
}

/* ============================================================================
 * ACC7:0000 (phys 0xACC70..0xACC92, size=35B)
 * Measurement parameter evaluator: set_state
 * ============================================================================ */
uint16_t meas_param_set_state(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xACC7U;
    (void)meas_id;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0xCEU));
    acc = call_bank1_api(0xADDAU, 0x0000U, dst_reg, chan_id, 0U, 0U); /* meas_get_active_channel */
    acc = meas_param_dispatch_2(acc, 0U, 0U);
    return acc;
}

/* ============================================================================
 * ACC7:0023 (phys 0xACC93..0xACCB5, size=35B)
 * Measurement parameter evaluator: set_state
 * ============================================================================ */
uint16_t meas_param_set_state_2(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xACC7U;
    (void)meas_id;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0xCFU));
    acc = call_bank1_api(0xADDAU, 0x0000U, dst_reg, chan_id, 0U, 0U); /* meas_get_active_channel */
    acc = meas_param_dispatch_2(acc, 0U, 0U);
    return acc;
}

/* ============================================================================
 * ACC7:0046 (phys 0xACCB6..0xACCD8, size=35B)
 * Measurement parameter evaluator: set_state
 * ============================================================================ */
uint16_t meas_param_set_state_3(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xACC7U;
    (void)meas_id;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0xCBU));
    acc = call_bank1_api(0xADDAU, 0x0000U, dst_reg, chan_id, 0U, 0U); /* meas_get_active_channel */
    acc = meas_param_dispatch_2(acc, 0U, 0U);
    return acc;
}

/* ============================================================================
 * ACC7:0069 (phys 0xACCD9..0xACCFB, size=35B)
 * Measurement parameter evaluator: set_state
 * ============================================================================ */
uint16_t meas_param_set_state_4(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xACC7U;
    (void)meas_id;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0xCCU));
    acc = call_bank1_api(0xADDAU, 0x0000U, dst_reg, chan_id, 0U, 0U); /* meas_get_active_channel */
    acc = meas_param_dispatch_2(acc, 0U, 0U);
    return acc;
}

/* ============================================================================
 * ACC7:008C (phys 0xACCFC..0xACD11, size=22B)
 * Measurement parameter evaluator: set_state
 * ============================================================================ */
uint16_t meas_param_set_state_5(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xACC7U;
    (void)meas_id;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0xCDU));
    acc = call_bank1_api(0xADDAU, 0x0000U, dst_reg, chan_id, 0U, 0U); /* meas_get_active_channel */
    return acc;
}

/* ============================================================================
 * ACC7:00A2 (phys 0xACD12..0xACD1E, size=13B)
 * Measurement parameter evaluator: get_state
 * ============================================================================ */
uint16_t meas_param_get_state(void)
{
    uint16_t acc = 0U;
    acc = meas_param_dispatch_2(acc, 0U, 0U);
    return acc;
}

/* ============================================================================
 * ACC7:00AF (phys 0xACD1F..0xACD41, size=35B)
 * Measurement parameter evaluator: set_state
 * ============================================================================ */
uint16_t meas_param_set_state_6(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xACC7U;
    (void)meas_id;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0xDBU));
    acc = call_bank1_api(0xADDAU, 0x0000U, dst_reg, chan_id, 0U, 0U); /* meas_get_active_channel */
    acc = meas_param_dispatch_2(acc, 0U, 0U);
    return acc;
}

/* ============================================================================
 * ACC7:00D2 (phys 0xACD42..0xACD64, size=35B)
 * Measurement parameter evaluator: set_state
 * ============================================================================ */
uint16_t meas_param_set_state_7(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xACC7U;
    (void)meas_id;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0xD3U));
    acc = call_bank1_api(0xADDAU, 0x0000U, dst_reg, chan_id, 0U, 0U); /* meas_get_active_channel */
    acc = meas_param_dispatch_2(acc, 0U, 0U);
    return acc;
}

/* ============================================================================
 * ACC7:00F5 (phys 0xACD65..0xACD87, size=35B)
 * Measurement parameter evaluator: set_state
 * ============================================================================ */
uint16_t meas_param_set_state_8(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xACC7U;
    (void)meas_id;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0xD2U));
    acc = call_bank1_api(0xADDAU, 0x0000U, dst_reg, chan_id, 0U, 0U); /* meas_get_active_channel */
    acc = meas_param_dispatch_2(acc, 0U, 0U);
    return acc;
}

/* ============================================================================
 * ACC7:0118 (phys 0xACD88..0xACDAA, size=35B)
 * Measurement parameter evaluator: set_state
 * ============================================================================ */
uint16_t meas_param_set_state_9(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xACC7U;
    (void)meas_id;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0xD0U));
    acc = call_bank1_api(0xADDAU, 0x0000U, dst_reg, chan_id, 0U, 0U); /* meas_get_active_channel */
    acc = meas_param_dispatch_2(acc, 0U, 0U);
    return acc;
}

/* ============================================================================
 * ACC7:013B (phys 0xACDAB..0xACDCD, size=35B)
 * Measurement parameter evaluator: set_state
 * ============================================================================ */
uint16_t meas_param_set_state_10(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xACC7U;
    (void)meas_id;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0xD1U));
    acc = call_bank1_api(0xADDAU, 0x0000U, dst_reg, chan_id, 0U, 0U); /* meas_get_active_channel */
    acc = meas_param_dispatch_2(acc, 0U, 0U);
    return acc;
}

/* ============================================================================
 * ACC7:015E (phys 0xACDCE..0xACDF0, size=35B)
 * Measurement parameter evaluator: set_state
 * ============================================================================ */
uint16_t meas_param_set_state_11(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xACC7U;
    (void)meas_id;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0xD4U));
    acc = call_bank1_api(0xADDAU, 0x0000U, dst_reg, chan_id, 0U, 0U); /* meas_get_active_channel */
    acc = meas_param_dispatch_2(acc, 0U, 0U);
    return acc;
}

/* ============================================================================
 * ACC7:0181 (phys 0xACDF1..0xACE13, size=35B)
 * Executive command opcode 157 handler: Measurement parameter evaluator (set_state)
 * ============================================================================ */
uint16_t exec_cmd_157_meas_param_set_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xACC7U;
    (void)msg_off;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0xC8U));
    acc = call_bank1_api(0xADDAU, 0x0000U, dst_reg, msg_seg, 0U, 0U); /* meas_get_active_channel */
    acc = meas_param_dispatch_2(acc, 0U, 0U);
    return acc;
}

/* ============================================================================
 * ACC7:01A4 (phys 0xACE14..0xACE36, size=35B)
 * Executive command opcode 158 handler: Measurement parameter evaluator (set_state)
 * ============================================================================ */
uint16_t exec_cmd_158_meas_param_set_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xACC7U;
    (void)msg_off;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0xC9U));
    acc = call_bank1_api(0xADDAU, 0x0000U, dst_reg, msg_seg, 0U, 0U); /* meas_get_active_channel */
    acc = meas_param_dispatch_2(acc, 0U, 0U);
    return acc;
}

/* ============================================================================
 * ACC7:01C7 (phys 0xACE37..0xACE59, size=35B)
 * Executive command opcode 297 handler: Measurement parameter evaluator (set_state)
 * ============================================================================ */
uint16_t exec_cmd_297_meas_param_set_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xACC7U;
    (void)msg_off;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0xD6U));
    acc = call_bank1_api(0xADDAU, 0x0000U, dst_reg, msg_seg, 0U, 0U); /* meas_get_active_channel */
    acc = meas_param_dispatch_2(acc, 0U, 0U);
    return acc;
}

/* ============================================================================
 * ACC7:01EA (phys 0xACE5A..0xACE7C, size=35B)
 * Executive command opcode 296 handler: Measurement parameter evaluator (set_state)
 * ============================================================================ */
uint16_t exec_cmd_296_meas_param_set_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xACC7U;
    (void)msg_off;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0xD5U));
    acc = call_bank1_api(0xADDAU, 0x0000U, dst_reg, msg_seg, 0U, 0U); /* meas_get_active_channel */
    acc = meas_param_dispatch_2(acc, 0U, 0U);
    return acc;
}

/* ============================================================================
 * ACC7:020D (phys 0xACE7D..0xACE9F, size=35B)
 * Measurement parameter evaluator: set_state
 * ============================================================================ */
uint16_t meas_param_set_state_12(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xACC7U;
    (void)meas_id;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0xDCU));
    acc = call_bank1_api(0xADDAU, 0x0000U, dst_reg, chan_id, 0U, 0U); /* meas_get_active_channel */
    acc = meas_param_dispatch_2(acc, 0U, 0U);
    return acc;
}

/* ============================================================================
 * ACC7:0230 (phys 0xACEA0..0xACEC2, size=35B)
 * Measurement parameter evaluator: set_state
 * ============================================================================ */
uint16_t meas_param_set_state_13(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xACC7U;
    (void)meas_id;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0xDDU));
    acc = call_bank1_api(0xADDAU, 0x0000U, dst_reg, chan_id, 0U, 0U); /* meas_get_active_channel */
    acc = meas_param_dispatch_2(acc, 0U, 0U);
    return acc;
}

/* ============================================================================
 * ACC7:0253 (phys 0xACEC3..0xACEE5, size=35B)
 * Measurement parameter evaluator: set_state
 * ============================================================================ */
uint16_t meas_param_set_state_14(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xACC7U;
    (void)meas_id;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0xD8U));
    acc = call_bank1_api(0xADDAU, 0x0000U, dst_reg, chan_id, 0U, 0U); /* meas_get_active_channel */
    acc = meas_param_dispatch_2(acc, 0U, 0U);
    return acc;
}

/* ============================================================================
 * ACC7:0276 (phys 0xACEE6..0xACF08, size=35B)
 * Measurement parameter evaluator: set_state
 * ============================================================================ */
uint16_t meas_param_set_state_15(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xACC7U;
    (void)meas_id;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0xD9U));
    acc = call_bank1_api(0xADDAU, 0x0000U, dst_reg, chan_id, 0U, 0U); /* meas_get_active_channel */
    acc = meas_param_dispatch_2(acc, 0U, 0U);
    return acc;
}

/* ============================================================================
 * ACC7:0299 (phys 0xACF09..0xACF2B, size=35B)
 * Measurement parameter evaluator: set_state
 * ============================================================================ */
uint16_t meas_param_set_state_16(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xACC7U;
    (void)meas_id;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0xDEU));
    acc = call_bank1_api(0xADDAU, 0x0000U, dst_reg, chan_id, 0U, 0U); /* meas_get_active_channel */
    acc = meas_param_dispatch_2(acc, 0U, 0U);
    return acc;
}

/* ============================================================================
 * ACC7:02BC (phys 0xACF2C..0xACF4E, size=35B)
 * Measurement parameter evaluator: set_state
 * ============================================================================ */
uint16_t meas_param_set_state_17(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xACC7U;
    (void)meas_id;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0xDFU));
    acc = call_bank1_api(0xADDAU, 0x0000U, dst_reg, chan_id, 0U, 0U); /* meas_get_active_channel */
    acc = meas_param_dispatch_2(acc, 0U, 0U);
    return acc;
}

/* ============================================================================
 * ACC7:02DF (phys 0xACF4F..0xACF70, size=34B)
 * Measurement parameter evaluator: get_state
 * ============================================================================ */
uint16_t meas_param_get_state_2(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t acc = 0U;
    acc = (uint16_t)(meas_id);
    acc = (uint16_t)((acc) + (0x10U));
    acc = param_meas_global_set(0U, 0x3U, acc, chan_id);
    return acc;
}

/* ============================================================================
 * ACC7:0301 (phys 0xACF71..0xACFBB, size=75B)
 * Measurement parameter evaluator: process
 * ============================================================================ */
uint16_t meas_param_process(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0xACC7U, ext_seg = 0xACC7U;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((acc) == (0xFFFFU)) { goto L_0348; }
    acc = meas_chan_fpu_compare(meas_id, chan_id);
    acc = (uint16_t)(meas_id);
    acc = (uint16_t)((acc) + (0x10U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = meas_limit_dispatch_2(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)), mem_rd16(data_seg, (uint16_t)(dst_reg + 8)), 0x1U, acc, chan_id);
L_0348:;
    return acc;
}

/* ============================================================================
 * ACC7:034C (phys 0xACFBC..0xAD062, size=167B)
 * Measurement parameter evaluator: dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t meas_param_dispatch(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xACC7U, ext_seg = 0xACC7U;
    if ((meas_id) != (0x3E7U)) { goto L_03c4; }
    acc = (uint16_t)(slot_idx);
    acc = (uint16_t)((acc) - (0x5U));
    if ((uint16_t)(acc) > (uint16_t)(0x19U)) { goto L_03bc; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_03ed;
    case 1U: goto L_03ed;
    case 2U: goto L_03bc;
    case 3U: goto L_03a1;
    case 4U: goto L_03a1;
    case 5U: goto L_03a1;
    case 6U: goto L_03a1;
    case 7U: goto L_03bc;
    case 8U: goto L_03bc;
    case 9U: goto L_03bc;
    case 10U: goto L_03bc;
    case 11U: goto L_03bc;
    case 12U: goto L_03bc;
    case 13U: goto L_03bc;
    case 14U: goto L_03bc;
    case 15U: goto L_03bc;
    case 16U: goto L_03bc;
    case 17U: goto L_03bc;
    case 18U: goto L_03bc;
    case 19U: goto L_03bc;
    case 20U: goto L_03bc;
    case 21U: goto L_03bc;
    case 22U: goto L_03bc;
    case 23U: goto L_03ed;
    case 24U: goto L_03ed;
    case 25U: goto L_03a1;
    default: break;
    }
L_03a1:;
    acc = param_meas_desc_get(0x3E7U, 0x15U, frame_bp - 2, 0x1130U);
    if ((status) != (0x0U)) { goto L_03ed; }
L_03bc:;
    goto L_03e5;
L_03c4:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_03ed; }
    if ((chan_id) != (0x1U)) { goto L_03ed; }
    acc = (uint16_t)(meas_id);
    if ((acc) != (mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)))) { goto L_03ed; }
L_03e5:;
    acc = meas_core_dispatch(0U, 0U);
L_03ed:;
    return acc;
}

/* ============================================================================
 * ACC7:03F3 (phys 0xAD063..0xADC8F, size=3117B)
 * Measurement parameter evaluator: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t meas_param_dispatch_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xACC7U, ext_seg = 0xACC7U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)flags; (void)range_hi; (void)range_lo; (void)tmp_val; (void)fp_acc; (void)fp_tmp;
    chan_idx = (uint16_t)(0x1U);
    if ((meas_id) != (0xFFFFU)) { goto L_041e; }
    acc = (uint16_t)(0xFAU);
L_0412:;
    acc = rom_report_instrument_error(1U, acc);
L_041e:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    if ((acc) != (0x1U)) { goto L_043b; }
    if ((meas_id) != (0x3E7U)) { goto L_043b; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)));
    meas_id = (uint16_t)(acc);
L_043b:;
    acc = meas_desc_get_record(meas_id, frame_bp - 0x7a, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x7a);
    data_reg = (uint16_t)(0x1130U);
    range_hi = (uint16_t)(acc);
    range_lo = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    acc = (uint16_t)((acc) - (0xC8U));
    if ((uint16_t)(acc) <= (uint16_t)(0x18U)) { goto L_0467; }
L_0467:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_04a2;
    case 1U: goto L_04ce;
    case 2U: goto L_057e;
    case 3U: goto L_05bc;
    case 4U: goto L_0628;
    case 5U: goto L_068a;
    case 6U: goto L_0746;
    case 7U: goto L_07ea;
    case 8U: goto L_08fd;
    case 9U: goto L_0949;
    case 10U: goto L_0873;
    case 11U: goto L_08cc;
    case 12U: goto L_0995;
    case 13U: goto L_0b86;
    case 14U: goto L_0bb6;
    case 15U: goto L_0be6;
    case 16U: goto L_0fbf;
    case 17U: goto L_0fe9;
    case 18U: goto L_059d;
    case 19U: goto L_06ed;
    case 20U: goto L_1013;
    case 24U: goto L_0d73;
    default: break;
    }
L_04a2:;
    if ((int16_t)(meas_id) < (int16_t)(0x8U)) { goto L_04b2; }
    if ((meas_id) == (0x3E7U)) { goto L_04b2; }
L_04b2:;
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x8U));
    acc = (uint16_t)(0xEU);
L_04bf:;
    acc = param_meas_desc_set(meas_id, acc, 0U, 0U);
L_04c8:;
L_04ce:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(meas_id);
    if ((acc) != (mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)))) { goto L_0549; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_0549; }
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x1EE2U, 0x0002U), 0x1U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(0x1U));
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_meas_desc_set(meas_id, 0x7U, acc, slot_idx);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x7e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x7e) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38)));
    if ((acc) != (0x1U)) { goto L_0538; }
    acc = meas_core_dispatch(meas_id, 0x7U);
L_0538:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1EE2U, 0x0002U));
    goto L_0562;
L_0549:;
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_meas_desc_set(meas_id, 0x7U, acc, slot_idx);
L_0562:;
    if ((meas_id) == (0x3E7U)) { goto L_056c; }
L_056c:;
    acc = meas_core_dispatch(meas_id, 0x7U);
L_0578:;
L_057e:;
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_meas_desc_set(meas_id, 0xCU, acc, slot_idx);
    acc = (uint16_t)(0xCU);
L_059d:;
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_meas_desc_set(meas_id, 0x21U, acc, slot_idx);
    acc = (uint16_t)(0x21U);
L_05bc:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x7e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x7e) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x40)));
    if ((acc) != (0x1U)) { goto L_05e5; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(1U, meas_id);
    acc = cal_scale_fpu_scale_9(0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x10), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)))));
L_05e5:;
    acc = meas_chan_dispatch(meas_id, chan_id, slot_idx);
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x10U));
    acc = param_meas_desc_set(meas_id, 0x8U, acc, slot_idx);
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x10U));
    acc = (uint16_t)(0x8U);
L_061c:;
    acc = meas_chan_dispatch_2(meas_id, acc, 0U, 0U);
    goto L_04c8;
L_0628:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x7e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x7e) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x40)));
    if ((acc) != (0x1U)) { goto L_0651; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(1U, meas_id);
    acc = cal_scale_fpu_scale_9(0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x10), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)))));
L_0651:;
    acc = meas_chan_dispatch(meas_id, chan_id, slot_idx);
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x10U));
    acc = param_meas_desc_set(meas_id, 0xAU, acc, slot_idx);
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x10U));
    acc = (uint16_t)(0xAU);
    goto L_061c;
L_068a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x7e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x7e) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x40)));
    if ((acc) != (0x1U)) { goto L_06b3; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(1U, meas_id);
    acc = cal_scale_fpu_scale_9(0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x10), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)))));
L_06b3:;
    acc = meas_chan_dispatch(meas_id, chan_id, slot_idx);
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x10U));
    acc = param_meas_desc_set(meas_id, 0x9U, acc, slot_idx);
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x10U));
    acc = (uint16_t)(0x9U);
    goto L_061c;
L_06ed:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x7e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x7e) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x40)));
    if ((acc) != (0x1U)) { goto L_0716; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(1U, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x42)));
    acc = cal_scale_fpu_scale_9(0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x10), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)))));
L_0716:;
    acc = meas_chan_dispatch(meas_id, chan_id, slot_idx);
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x10U));
    acc = param_meas_desc_set(meas_id, 0x1EU, acc, slot_idx);
    acc = (uint16_t)(0x1EU);
L_0746:;
    if ((int16_t)(meas_id) < (int16_t)(0x8U)) { goto L_0756; }
    if ((meas_id) == (0x3E7U)) { goto L_0756; }
L_0756:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(meas_id);
    if ((acc) != (mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)))) { goto L_07c9; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_07c9; }
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x1EE2U, 0x0002U), 0x1U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(0x1U));
    acc = meas_chan_dispatch(meas_id, chan_id, slot_idx);
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x10U));
    acc = (uint16_t)(0x1U);
L_07ab:;
    acc = param_meas_desc_set(meas_id, acc, 0U, 0U);
L_07b7:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1EE2U, 0x0002U));
L_07c3:;
L_07c9:;
    acc = meas_chan_dispatch(meas_id, chan_id, slot_idx);
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x10U));
    acc = (uint16_t)(0x1U);
    goto L_04bf;
L_07ea:;
    if ((int16_t)(meas_id) < (int16_t)(0x8U)) { goto L_07fa; }
    if ((meas_id) == (0x3E7U)) { goto L_07fa; }
L_07fa:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(meas_id);
    if ((acc) != (mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)))) { goto L_0852; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_0852; }
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x1EE2U, 0x0002U), 0x1U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(0x1U));
    acc = meas_chan_dispatch(meas_id, chan_id, slot_idx);
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x10U));
    acc = (uint16_t)(0x2U);
    goto L_07ab;
L_0852:;
    acc = meas_chan_dispatch(meas_id, chan_id, slot_idx);
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x10U));
    acc = (uint16_t)(0x2U);
    goto L_04bf;
L_0873:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x7e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x7e) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x40)));
    if ((acc) != (0x1U)) { goto L_089c; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(1U, meas_id);
    acc = cal_scale_fpu_scale_9(0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x10), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)))));
L_089c:;
    acc = meas_chan_dispatch(meas_id, chan_id, slot_idx);
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x10U));
    acc = param_meas_desc_set(meas_id, 0xBU, acc, slot_idx);
    acc = (uint16_t)(0xBU);
L_08cc:;
    if ((int16_t)(meas_id) < (int16_t)(0x8U)) { goto L_08dc; }
    if ((meas_id) == (0x3E7U)) { goto L_08dc; }
L_08dc:;
    acc = meas_chan_dispatch(meas_id, chan_id, slot_idx);
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x10U));
    acc = (uint16_t)(0xDU);
    goto L_04bf;
L_08fd:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(1U, meas_id);
    acc = cal_scale_fpu_scale_9(0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x10), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)))));
    acc = meas_chan_dispatch(meas_id, dst_reg, slot_idx);
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x10U));
    acc = param_meas_desc_set(meas_id, 0x5U, acc, slot_idx);
    acc = (uint16_t)(0x5U);
L_0949:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(1U, meas_id);
    acc = cal_scale_fpu_scale_9(0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x10), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)))));
    acc = meas_chan_dispatch(meas_id, dst_reg, slot_idx);
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x10U));
    acc = param_meas_desc_set(meas_id, 0x6U, acc, slot_idx);
    acc = (uint16_t)(0x6U);
L_0995:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    acc = (uint16_t)((acc) + (0xFFFFU));
    cur_val = (uint16_t)(acc);
    acc = param_meas_val_get(0x14CU, 0x1U, frame_bp - 8, 0x1130U);
    if ((int16_t)(limit_val) > (int16_t)(0x0U)) { goto L_09bf; }
    goto L_0b5a;
L_09bf:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(meas_id);
    if ((acc) == (mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)))) { goto L_09d2; }
    goto L_0b5a;
L_09d2:;
    acc = meas_chan_coord_4(acc, cur_val);
    step_cnt = (uint16_t)(acc);
    if ((acc) == (0x1U)) { goto L_09f9; }
    acc = rom_report_instrument_error(4U, step_cnt, acc, 0U, 0xFFFEU);
    goto L_04c8;
L_09f9:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x7e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x7e) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x46)));
    rec_off = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x44)));
    rec_seg = (uint16_t)(acc);
    if ((int16_t)(cur_val) >= (int16_t)(0x8U)) { goto L_0a45; }
    acc = param_wfm_attr_get(cur_val, 0x8U, frame_bp - 2, 0x1130U);
    if ((status) == (0x1U)) { goto L_0a38; }
    acc = trig_hw_process_3(cur_val);
    if ((acc) != (0x1U)) { goto L_0a5e; }
L_0a38:;
    acc = wfm_router_process_2(cur_val);
    goto L_0a5b;
L_0a45:;
    status = (uint16_t)(0x270FU);
    if ((chan_idx) == (0x0U)) { goto L_0a58; }
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) + (0x4U));
    goto L_0a5b;
L_0a58:;
    acc = (uint16_t)(cur_val);
L_0a5b:;
    tmp_val = (uint16_t)(acc);
L_0a5e:;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x1EE2U, 0x0002U), 0x1U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(0x1U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x7e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x7e) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38))) != (0x0U)) { goto L_0aa1; }
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x24)));
    if ((acc) != (0x1U)) { goto L_0aa1; }
    acc = meas_chan_process_6(meas_id, 0x1U);
L_0aa1:;
    acc = param_meas_desc_set(meas_id, 0x16U, frame_bp - 4, 0x1130U);
    acc = param_meas_desc_set(meas_id, 0x17U, frame_bp - 2, 0x1130U);
    acc = param_meas_desc_set(meas_id, 0x24U, frame_bp - 6, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x7e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x7e) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38))) != (0x0U)) { goto L_0b12; }
    acc = (uint16_t)(cur_val);
    if ((acc) != (meas_id)) { goto L_0af1; }
    goto L_07b7;
L_0af1:;
    if ((status) == (0x1U)) { goto L_0b00; }
    if ((status) == (0x3U)) { goto L_0b00; }
    goto L_07b7;
L_0b00:;
    acc = meas_chan_process_5(meas_id, 0x1U);
    goto L_07b7;
L_0b12:;
    if ((status) != (0x270FU)) { goto L_0b24; }
    acc = exec_trace_cmd_coord_4(cur_val);
L_0b24:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_0b42; }
    acc = meas_core_dispatch(meas_id, 0x16U);
L_0b42:;
    if ((rec_off) == (0x270FU)) { goto L_0b4c; }
    goto L_07b7;
L_0b4c:;
    acc = meas_core_set_state(rec_seg);
    goto L_07b7;
L_0b5a:;
    if ((int16_t)(cur_val) < (int16_t)(0x0U)) { goto L_0b6c; }
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x2B2EU;
    acc = (uint16_t)(cur_val);
    if ((int16_t)(acc) < (int16_t)(mem_rd16(0x2B2EU, 0x0000U))) { goto L_0b7b; }
L_0b6c:;
    acc = (uint16_t)(0x238U);
    goto L_0412;
L_0b7b:;
    acc = (uint16_t)(0x16U);
    goto L_04bf;
L_0b86:;
    acc = meas_chan_dispatch(meas_id, chan_id, slot_idx);
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x10U));
    acc = param_meas_desc_set(meas_id, 0x10U, acc, slot_idx);
    acc = (uint16_t)(0x10U);
L_0bb6:;
    acc = meas_chan_dispatch(meas_id, chan_id, slot_idx);
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x10U));
    acc = param_meas_desc_set(meas_id, 0xFU, acc, slot_idx);
    acc = (uint16_t)(0xFU);
L_0be6:;
    if ((meas_id) != (0x3E7U)) { goto L_0c38; }
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_meas_desc_set(meas_id, 0x11U, acc, slot_idx);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((acc) != (0x1U)) { goto L_0c20; }
    acc = meas_chan_process(meas_id, dst_reg, slot_idx);
L_0c20:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x7e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x7e) + 2U));
    acc = meas_aux3_fpu_scale(0x3E7U, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x40)), mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
L_0c38:;
    if ((int16_t)(meas_id) < (int16_t)(0x8U)) { goto L_0c56; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) != (0x0U)) { goto L_0c56; }
    acc = (uint16_t)(0xEBU);
    goto L_0412;
L_0c56:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((acc) != (0x1U)) { goto L_0c7f; }
    acc = trig_hw_process_3(meas_id);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0c7f; }
    acc = (uint16_t)(0xEAU);
    goto L_0412;
L_0c7f:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(meas_id);
    if ((acc) == (mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)))) { goto L_0c92; }
    goto L_0d3d;
L_0c92:;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (0x1U)) { goto L_0c9c; }
    goto L_0d3d;
L_0c9c:;
    acc = meas_global_process_2();
    acc = param_meas_val_get(0x14CU, 0x1U, frame_bp - 8, 0x1130U);
    if ((int16_t)(limit_val) <= (int16_t)(0x0U)) { goto L_0ceb; }
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(meas_id);
    if ((acc) != (mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)))) { goto L_0ceb; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x7e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x7e) + 2U));
    acc = meas_chan_coord_4(acc, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x42)));
    if ((acc) == (0x1U)) { goto L_0ceb; }
    acc = meas_chan_process_7(meas_id);
L_0ceb:;
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_meas_desc_set(meas_id, 0x11U, acc, slot_idx);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((acc) != (0x1U)) { goto L_0d1e; }
    acc = meas_chan_process(meas_id, dst_reg, slot_idx);
L_0d1e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x7e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x7e) + 2U));
    acc = meas_aux3_fpu_scale(meas_id, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x40)), mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    acc = meas_global_get_state();
L_0d3d:;
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_meas_desc_set(meas_id, 0x11U, acc, slot_idx);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((acc) == (0x1U)) { goto L_0d64; }
L_0d64:;
    acc = meas_chan_process(meas_id, dst_reg, slot_idx);
L_0d73:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x7e)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x7e) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((acc) != (mem_rd16(ext_seg, (uint16_t)(src_reg + 0x40)))) { goto L_0d85; }
L_0d85:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x7e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x7e) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x40)));
    attr_val = (uint16_t)(acc);
    if ((meas_id) == (0x3E7U)) { goto L_0d98; }
    goto L_0e45;
L_0d98:;
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_meas_desc_set(meas_id, 0x15U, acc, slot_idx);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = meas_chan_fpu_calc(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    acc = meas_core_dispatch(0x3E7U, 0x15U);
    acc = meas_core_dispatch(0x3E7U, 0x8U);
    acc = meas_core_dispatch(0x3E7U, 0x9U);
    acc = meas_core_dispatch(0x3E7U, 0xAU);
    acc = meas_core_dispatch(0x3E7U, 0x1EU);
    acc = meas_core_dispatch(0x3E7U, 0xBU);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x7e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x7e) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = meas_aux3_fpu_scale(0x3E7U, mem_rd16(data_seg, (uint16_t)(dst_reg + 8)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38)));
    acc = meas_chan_process_13(chan_id, slot_idx);
    goto L_0578;
L_0e45:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(meas_id);
    if ((acc) == (mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)))) { goto L_0e58; }
    goto L_0f85;
L_0e58:;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (0x1U)) { goto L_0e62; }
    goto L_0f85;
L_0e62:;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x1EE2U, 0x0002U), 0x1U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(0x1U));
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_meas_desc_set(meas_id, 0x15U, acc, slot_idx);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((acc) != (0x1U)) { goto L_0eb3; }
    acc = meas_chan_fpu_scale(meas_id);
L_0eae:;
    goto L_0ecb;
L_0eb3:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) != (0x0U)) { goto L_0ec6; }
    acc = meas_chan_fpu_scale_2(meas_id);
    goto L_0eae;
L_0ec6:;
    acc = rom_fatal_trap(0U);
L_0ecb:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x7e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x7e) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38)));
    if ((acc) != (0x1U)) { goto L_0f30; }
    acc = meas_core_dispatch(meas_id, 0x15U);
    acc = meas_core_dispatch(meas_id, 0x8U);
    acc = meas_core_dispatch(meas_id, 0x9U);
    acc = meas_core_dispatch(meas_id, 0xAU);
    acc = meas_core_dispatch(meas_id, 0x1EU);
    acc = meas_core_dispatch(meas_id, 0xBU);
L_0f30:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x7e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x7e) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = meas_aux3_fpu_scale(meas_id, mem_rd16(data_seg, (uint16_t)(dst_reg + 8)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38)));
    acc = meas_chan_process_13(chan_id, slot_idx);
    flags = (uint16_t)(0x0U);
    acc = meas_global_coord(frame_bp - 0xe, 0x1130U, attr_val);
    flags = (uint16_t)(0x1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = meas_global_coord(frame_bp - 0xe, 0x1130U, mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    goto L_07b7;
L_0f85:;
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_meas_desc_set(meas_id, 0x15U, acc, slot_idx);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((acc) != (0x1U)) { goto L_0fb4; }
    acc = meas_chan_fpu_scale(meas_id);
    goto L_07c3;
L_0fb4:;
    acc = meas_chan_fpu_scale_2(meas_id);
    goto L_07c3;
L_0fbf:;
    if ((int16_t)(meas_id) < (int16_t)(0x8U)) { goto L_0fc8; }
L_0fc8:;
    acc = meas_chan_dispatch(meas_id, chan_id, slot_idx);
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x10U));
    acc = (uint16_t)(0x18U);
    goto L_04bf;
L_0fe9:;
    if ((int16_t)(meas_id) < (int16_t)(0x8U)) { goto L_0ff2; }
L_0ff2:;
    acc = meas_chan_dispatch(meas_id, chan_id, slot_idx);
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x10U));
    acc = (uint16_t)(0x19U);
    goto L_04bf;
L_1013:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x7e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x7e) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    return acc;
}

/* ============================================================================
 * AD67:0620 (phys 0xADC90..0xADD93, size=260B)
 * Measurement value formatter: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t meas_fmt_fpu_calc(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xAD67U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp;
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_scale_9(0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x10), (fp_acc));
    acc = meas_chan_dispatch(meas_id, dst_reg, slot_idx);
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x10U));
    acc = param_meas_desc_set(meas_id, 0x1CU, acc, slot_idx);
    acc = (uint16_t)(0x1CU);
    goto L_070c;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x7e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x7e) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    acc = rom_fpu_check_exception(1U, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x42)));
    acc = cal_scale_fpu_scale_9(0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x10), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)))));
    acc = meas_chan_dispatch(meas_id, dst_reg, slot_idx);
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x10U));
    acc = param_meas_desc_set(meas_id, 0x1DU, acc, slot_idx);
    acc = (uint16_t)(0x1DU);
    goto L_070c;
    acc = meas_chan_dispatch(meas_id, chan_id, slot_idx);
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x10U));
    acc = param_meas_desc_set(meas_id, 0x1FU, acc, slot_idx);
    acc = (uint16_t)(0x1FU);
    goto L_070c;
    acc = meas_chan_dispatch(meas_id, chan_id, slot_idx);
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x10U));
    acc = param_meas_desc_set(meas_id, 0x20U, acc, slot_idx);
    acc = (uint16_t)(0x20U);
L_070c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x7e)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x7e) + 2U));
    acc = meas_param_dispatch(meas_id, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38)), acc);
    return acc;
}

/* ============================================================================
 * ADDA:003D (phys 0xADDDD..0xAE007, size=555B)
 * Measurement channel & tag resolver: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t meas_chan_dispatch(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    uint16_t cur_val = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xADDAU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)chan_id; (void)slot_idx; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    acc = (uint16_t)((acc) - (0xCBU));
    if ((uint16_t)(acc) <= (uint16_t)(0x14U)) { goto L_0056; }
    goto L_0180;
L_0056:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0089;
    case 1U: goto L_0089;
    case 2U: goto L_0089;
    case 3U: goto L_0107;
    case 4U: goto L_0107;
    case 5U: goto L_0116;
    case 6U: goto L_0116;
    case 7U: goto L_0089;
    case 8U: goto L_014e;
    case 9U: goto L_0180;
    case 10U: goto L_0160;
    case 11U: goto L_016f;
    case 12U: goto L_0180;
    case 13U: goto L_0107;
    case 14U: goto L_0107;
    case 15U: goto L_0180;
    case 16U: goto L_0089;
    case 17U: goto L_0116;
    case 18U: goto L_0116;
    case 19U: goto L_016f;
    case 20U: goto L_0160;
    default: break;
    }
L_0089:;
    acc = param_meas_desc_get(meas_id, 0x15U, frame_bp - 6, 0x1130U);
    acc = param_meas_desc_get(meas_id, 0x11U, frame_bp - 4, 0x1130U);
    if ((tmp_val) != (0x1U)) { goto L_0107; }
    if ((cur_val) == (0x1U)) { goto L_00d0; }
L_00bd:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x19f8)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x19f8))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a00)));
    goto L_017c;
L_00d0:;
    if ((meas_id) != (0x3E7U)) { goto L_0137; }
L_00d7:;
    fp_acc = 1.0;
    limit_val = (uint16_t)(int16_t)(1.0);
    fp_acc = 0.0;
    step_cnt = (uint16_t)(int16_t)(0.0);
L_00e5:;
    fp_acc = (double)(int16_t)(limit_val);
    fp_acc = ((double)(int16_t)(limit_val) * mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a08))));
    fp_acc = (fp_acc + (double)(int16_t)(step_cnt));
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(limit_val);
    fp_acc = ((double)(int16_t)(limit_val) * mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a10))));
    fp_acc = (fp_acc + (double)(int16_t)(step_cnt));
    goto L_017c;
L_0107:;
    fp_acc = 0.0;
    fp_val = (0.0);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a18)));
    goto L_017c;
L_0116:;
    acc = param_meas_desc_get(meas_id, 0x11U, frame_bp - 4, 0x1130U);
    if ((cur_val) != (0x1U)) { goto L_00bd; }
    if ((meas_id) == (0x3E7U)) { goto L_00d7; }
L_0137:;
    acc = vertical_cfg_fpu_calc(meas_id, frame_bp - 0x1a, 0x1130U, frame_bp - 0x1e, 0x1130U);
    goto L_00e5;
L_014e:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a20)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a20))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a28)));
    goto L_017c;
L_0160:;
    fp_acc = 1.0;
    fp_val = (1.0);
    fp_acc = (double)(int16_t)(mem_rd16(0xADDAU, (uint16_t)(0x1a30)));
    goto L_017c;
L_016f:;
    fp_acc = 1.0;
    fp_val = (1.0);
    fp_acc = (double)(int16_t)(mem_rd16(0xADDAU, (uint16_t)(0x1a32)));
L_017c:;
    fp_scale = (fp_acc);
L_0180:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    cmp_lhs = ((mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)))) < (fp_val)) ? 0U : (((mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)))) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) < (uint16_t)(cmp_rhs)) { goto L_0195; }
    goto L_0249;
L_0195:;
    fp_acc = fp_val;
L_0199:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x10), (fp_acc));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    acc = (uint16_t)((acc) - (0xCBU));
    if ((uint16_t)(acc) <= (uint16_t)(0x14U)) { goto L_01ae; }
    goto L_0233;
L_01ae:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_01fd;
    case 1U: goto L_0204;
    case 2U: goto L_01f6;
    case 3U: goto L_0212;
    case 4U: goto L_0219;
    case 5U: goto L_01e1;
    case 6U: goto L_01e8;
    case 7U: goto L_01ef;
    case 8U: goto L_0220;
    case 9U: goto L_0233;
    case 10U: goto L_0227;
    case 11U: goto L_022e;
    case 12U: goto L_0233;
    case 13U: goto L_0212;
    case 14U: goto L_0219;
    case 15U: goto L_0233;
    case 16U: goto L_020b;
    case 17U: goto L_01e1;
    case 18U: goto L_01e8;
    case 19U: goto L_022e;
    case 20U: goto L_0227;
    default: break;
    }
L_01e1:;
    status = (uint16_t)(0x13BEU);
    goto L_0233;
L_01e8:;
    status = (uint16_t)(0x13BDU);
    goto L_0233;
L_01ef:;
    status = (uint16_t)(0x13C7U);
    goto L_0233;
L_01f6:;
    status = (uint16_t)(0x1388U);
    goto L_0233;
L_01fd:;
    status = (uint16_t)(0x139BU);
    goto L_0233;
L_0204:;
    status = (uint16_t)(0x139CU);
    goto L_0233;
L_020b:;
    status = (uint16_t)(0x13B1U);
    goto L_0233;
L_0212:;
    status = (uint16_t)(0x139EU);
    goto L_0233;
L_0219:;
    status = (uint16_t)(0x139FU);
    goto L_0233;
L_0220:;
    status = (uint16_t)(0x139DU);
    goto L_0233;
L_0227:;
    status = (uint16_t)(0x13AFU);
    goto L_0233;
L_022e:;
    status = (uint16_t)(0x13B0U);
L_0233:;
    acc = rom_report_instrument_error(5U, status, acc, 0U, acc, 0xFFFFU);
    goto L_0262;
L_0249:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    cmp_lhs = ((mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)))) < (fp_scale)) ? 0U : (((mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)))) > (fp_scale)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0262; }
    fp_acc = fp_scale;
    goto L_0199;
L_0262:;
    return acc;
}

/* ============================================================================
 * ADDA:0268 (phys 0xAE008..0xAE07C, size=117B)
 * Measurement channel & tag resolver: fpu_compare (80287 FPU)
 * ============================================================================ */
uint16_t meas_chan_fpu_compare(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xADDAU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)meas_id; (void)chan_id; (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    cmp_lhs = ((mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)))) < (mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a34))))) ? 0U : (((mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)))) > (mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a34))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_02a3; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a34)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x10), (mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a34)))));
    acc = rom_report_instrument_error(5U, 0x13C6U, acc, 0U, acc, 0xFFFFU);
L_02a3:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    cmp_lhs = ((mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)))) < (mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a3c))))) ? 0U : (((mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)))) > (mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a3c))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_02d9; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a3c)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg + 0x10), (mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a3c)))));
    acc = rom_report_instrument_error(5U, 0x13C6U, acc, 0U, acc, 0xFFFFU);
L_02d9:;
    return acc;
}

/* ============================================================================
 * ADDA:02DD (phys 0xAE07D..0xAE29F, size=547B)
 * Measurement channel & tag resolver: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t meas_chan_dispatch_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off)
{
    uint16_t cur_val = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xADDAU, ext_seg = 0xADDAU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)tmp_val; (void)fp_acc; (void)fp_tmp;
    acc = meas_desc_get_record(meas_id, frame_bp - 0x66, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x66);
    data_reg = (uint16_t)(0x1130U);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) - (0x8U));
    if ((uint16_t)(acc) <= (uint16_t)(0x2U)) { goto L_030e; }
    goto L_04fa;
L_030e:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_031d;
    case 1U: goto L_0451;
    case 2U: goto L_03b7;
    default: break;
    }
L_031d:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20)))) < (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x1c))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20)))) > (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x1c))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_03b1; }
    acc = param_meas_desc_set(meas_id, 0x9U, slot_idx, out_off);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x20), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    acc = meas_param_dispatch(meas_id, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38)), 0x9U);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20)))) < (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x24))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20)))) > (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x24))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_03b1; }
    acc = param_meas_desc_set(meas_id, 0xAU, slot_idx, out_off);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x24), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    acc = meas_param_dispatch(meas_id, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38)), 0xAU);
L_03b1:;
    acc = (uint16_t)(0x8U);
    goto L_04e8;
L_03b7:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x24)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x24)))) < (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x20))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x24)))) > (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x20))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_044b; }
    acc = param_meas_desc_set(meas_id, 0x9U, slot_idx, out_off);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x20), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    acc = meas_param_dispatch(meas_id, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38)), 0x9U);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20)))) < (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x1c))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20)))) > (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x1c))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_044b; }
    acc = param_meas_desc_set(meas_id, 0x8U, slot_idx, out_off);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x1c), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    acc = meas_param_dispatch(meas_id, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38)), 0x8U);
L_044b:;
    acc = (uint16_t)(0xAU);
    goto L_04e8;
L_0451:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x24)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x24)))) < (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x20))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x24)))) > (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x20))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_049b; }
    acc = param_meas_desc_set(meas_id, 0xAU, slot_idx, out_off);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x24), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    acc = meas_param_dispatch(meas_id, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38)), 0x9U);
L_049b:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1c)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1c)))) < (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x20))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1c)))) > (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x20))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_04e5; }
    acc = param_meas_desc_set(meas_id, 0x8U, slot_idx, out_off);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x1c), (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)))));
    acc = meas_param_dispatch(meas_id, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38)), 0x9U);
L_04e5:;
    acc = (uint16_t)(0x9U);
L_04e8:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = meas_param_dispatch(meas_id, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38)), acc);
L_04fa:;
    return acc;
}

/* ============================================================================
 * ADDA:0500 (phys 0xAE2A0..0xAE421, size=386B)
 * Measurement channel & tag resolver: process
 * ============================================================================ */
uint16_t meas_chan_process(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xADDAU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)chan_idx; (void)limit_val; (void)rec_seg; (void)step_cnt;
    rec_seg = (uint16_t)(0x0U);
    chan_idx = (uint16_t)(0xFFFFU);
    acc = meas_desc_get_record(meas_id, frame_bp - 0x72, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x72);
    data_reg = (uint16_t)(0x1130U);
    rec_off = (uint16_t)(acc);
    flags = (uint16_t)(data_reg);
    if ((meas_id) != (0x3E7U)) { goto L_0537; }
    goto L_0604;
L_0537:;
    status = (uint16_t)(0x0U);
L_053c:;
    if ((int16_t)(status) < (int16_t)(0x6U)) { goto L_0545; }
    goto L_0604;
L_0545:;
    acc = meas_slot_copy_buf(meas_id, status, frame_bp - 8, 0x1130U);
    acc = (uint16_t)(frame_bp - 8);
    data_reg = (uint16_t)(0x1130U);
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    base_reg = (uint16_t)(0x57AU);
    cnt_reg = (uint16_t)(0x8U);
L_056f:;
    base_reg = (uint16_t)((base_reg) + 1U);
    base_reg = (uint16_t)((base_reg) + 1U);
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(0xADDAU, (uint16_t)(base_reg)));
    if (--cnt_reg != 0U) { goto L_056f; }
    if ((cmp_lhs) != (cmp_rhs)) { goto L_059c; }
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(0x3E01U);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 1), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 1))) + (acc)));
    src_reg = (uint16_t)((src_reg) + 1U);
    mem_wr16(data_seg, (uint16_t)(base_reg + 1), (uint16_t)((mem_rd16(data_seg, (uint16_t)(base_reg + 1))) + (acc)));
    acc = (uint16_t)((acc) - 1U);
    mem_wr16(data_seg, (uint16_t)(src_reg + 1), (uint16_t)((mem_rd16(data_seg, (uint16_t)(src_reg + 1))) + (cnt_reg)));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(dst_reg))) + 1U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(dst_reg))) + 1U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(dst_reg))) + 1U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(dst_reg))) + 1U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(dst_reg))) + 1U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(dst_reg))) + 1U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(dst_reg))) + 1U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(dst_reg))) + 1U));
L_059c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    acc = param_meas_val_set(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), 0x4U, frame_bp - 0x78, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x76)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x76) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x3a), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3a))) - 1U));
    acc = (uint16_t)(rec_off);
    acc = (uint16_t)((acc) + (0x3AU));
    acc = param_meas_desc_set(meas_id, 0x12U, acc, flags);
    acc = meas_slot_process_2(meas_id, status, 0x1U, frame_bp - 0x7a, 0x1130U);
    acc = rom_report_instrument_error(5U, 0xE8U, acc, 0U, acc, 0xFFFFU);
    status = (uint16_t)((status) + 1U);
    goto L_053c;
L_0604:;
    cur_val = (uint16_t)(0x0U);
L_0609:;
    dst_reg = (uint16_t)(cur_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0xADDAU, (uint16_t)(dst_reg + 0x1a8c)));
    if ((acc) == (0xFFFFU)) { goto L_067c; }
    src_reg = (uint16_t)(cur_val);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(0xADDAU, (uint16_t)(src_reg + 0x1a8c)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(acc));
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x10U));
    dst_reg = (uint16_t)(cur_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = param_meas_desc_get(meas_id, mem_rd16(0xADDAU, (uint16_t)(dst_reg + 0x1aa0)), acc, slot_idx);
    acc = meas_chan_dispatch(meas_id, chan_id, slot_idx);
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) + (0x10U));
    dst_reg = (uint16_t)(cur_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = param_meas_desc_set(meas_id, mem_rd16(0xADDAU, (uint16_t)(dst_reg + 0x1aa0)), acc, slot_idx);
    cur_val = (uint16_t)((cur_val) + 1U);
    goto L_0609;
L_067c:;
    return acc;
}

/* ============================================================================
 * ADDA:0682 (phys 0xAE422..0xAE649, size=552B)
 * Measurement channel & tag resolver: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t meas_chan_fpu_scale(uint16_t meas_id)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t slot_idx = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xADDAU, ext_seg = 0xADDAU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)slot_idx; (void)fp_tmp;
    acc = meas_desc_get_record(meas_id, frame_bp - 0x66, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x66);
    data_reg = (uint16_t)(0x1130U);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x12)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x12))) - mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x16))));
    tmp_val = (uint16_t)(int16_t)(fp_acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38)));
    if ((acc) != (0x1U)) { goto L_06fb; }
    acc = vertical_cfg_fpu_calc(meas_id, frame_bp - 0x7e, 0x1130U, frame_bp - 0x82, 0x1130U);
    fp_acc = (double)(int16_t)(flags);
    fp_acc = ((double)(int16_t)(flags) * mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a08))));
    fp_acc = (fp_acc + (double)(int16_t)(rec_off));
    step_cnt = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(flags);
    fp_acc = ((double)(int16_t)(flags) * mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a10))));
    fp_acc = (fp_acc + (double)(int16_t)(rec_off));
    goto L_070b;
L_06fb:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x19f8)));
    step_cnt = (uint16_t)(int16_t)(mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x19f8))));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a00)));
L_070b:;
    attr_val = (uint16_t)(int16_t)(fp_acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1c)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1c))) * mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a44))));
    fp_acc = (fp_acc * (double)(int16_t)(tmp_val));
    fp_val = (fp_acc);
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x16)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x16))) + fp_val);
    limit_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(attr_val);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(step_cnt);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(limit_val);
    acc = rom_fpu_check_exception(0U);
    acc = meas_chan_fpu_compare_2(0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x1c), ((double)(int16_t)(limit_val)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x24)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x24))) * mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a44))));
    fp_acc = (fp_acc * (double)(int16_t)(tmp_val));
    fp_val = (fp_acc);
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x16)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x16))) + fp_val);
    limit_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(attr_val);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(step_cnt);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(limit_val);
    acc = rom_fpu_check_exception(0U);
    acc = meas_chan_fpu_compare_2(0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x24), ((double)(int16_t)(limit_val)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20))) * mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a44))));
    fp_acc = (fp_acc * (double)(int16_t)(tmp_val));
    fp_val = (fp_acc);
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x16)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x16))) + fp_val);
    limit_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(attr_val);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(step_cnt);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(limit_val);
    acc = rom_fpu_check_exception(0U);
    acc = meas_chan_fpu_compare_2(0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x20), ((double)(int16_t)(limit_val)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x28)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x28))) * mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a44))));
    fp_acc = (fp_acc * (double)(int16_t)(tmp_val));
    fp_val = (fp_acc);
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x16)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x16))) + fp_val);
    limit_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(attr_val);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(step_cnt);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(limit_val);
    acc = rom_fpu_check_exception(0U);
    acc = meas_chan_fpu_compare_2(0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x28), ((double)(int16_t)(limit_val)));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x54)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x54))) - mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x58))));
    tmp_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5c)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5c))) * mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a44))));
    fp_acc = (fp_acc * (double)(int16_t)(tmp_val));
    fp_val = (fp_acc);
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x58)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x58))) + fp_val);
    limit_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(attr_val);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(step_cnt);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(limit_val);
    acc = rom_fpu_check_exception(0U);
    acc = meas_chan_fpu_compare_2(0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x5c), ((double)(int16_t)(limit_val)));
    acc = meas_desc_copy_buf(meas_id, frame_bp - 0x66, 0x1130U);
    return acc;
}

/* ============================================================================
 * ADDA:08AA (phys 0xAE64A..0xAE84E, size=517B)
 * Measurement channel & tag resolver: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t meas_chan_fpu_scale_2(uint16_t meas_id)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xADDAU, ext_seg = 0xADDAU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)slot_idx; (void)fp_tmp;
    fp_acc = 0.0;
    step_cnt = (uint16_t)(int16_t)(0.0);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a18)));
    attr_val = (uint16_t)(int16_t)(mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a18))));
    acc = meas_desc_get_record(meas_id, frame_bp - 0x66, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x66);
    data_reg = (uint16_t)(0x1130U);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x12)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x12)))) < (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x16))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x12)))) > (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x16))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) != (cmp_rhs)) { goto L_08fd; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x12)));
    goto L_090c;
L_08fd:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x12)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x12))) - mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x16))));
L_090c:;
    tmp_val = (uint16_t)(int16_t)(fp_acc);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1c)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1c))) - mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x16))));
    fp_acc = (fp_acc / (double)(int16_t)(tmp_val));
    fp_acc = (fp_acc * mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a18))));
    limit_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(attr_val);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(step_cnt);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(limit_val);
    acc = rom_fpu_check_exception(0U);
    acc = meas_chan_fpu_compare_2(0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x1c), ((double)(int16_t)(limit_val)));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x24)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x24))) - mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x16))));
    fp_acc = (fp_acc / (double)(int16_t)(tmp_val));
    fp_acc = (fp_acc * mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a18))));
    limit_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(attr_val);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(step_cnt);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(limit_val);
    acc = rom_fpu_check_exception(0U);
    acc = meas_chan_fpu_compare_2(0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x24), ((double)(int16_t)(limit_val)));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20))) - mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x16))));
    fp_acc = (fp_acc / (double)(int16_t)(tmp_val));
    fp_acc = (fp_acc * mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a18))));
    limit_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(attr_val);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(step_cnt);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(limit_val);
    acc = rom_fpu_check_exception(0U);
    acc = meas_chan_fpu_compare_2(0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x20), ((double)(int16_t)(limit_val)));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x28)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x28))) - mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x16))));
    fp_acc = (fp_acc / (double)(int16_t)(tmp_val));
    fp_acc = (fp_acc * mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a18))));
    limit_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(attr_val);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(step_cnt);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(limit_val);
    acc = rom_fpu_check_exception(0U);
    acc = meas_chan_fpu_compare_2(0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x28), ((double)(int16_t)(limit_val)));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x54)));
    cmp_lhs = ((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x54)))) < (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x58))))) ? 0U : (((mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x54)))) > (mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x58))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0a3f; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x54)));
    goto L_0a4e;
L_0a3f:;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x54)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x54))) - mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x58))));
L_0a4e:;
    tmp_val = (uint16_t)(int16_t)(fp_acc);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5c)));
    fp_acc = (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5c))) - mem_fpu_rd32_bits(mem_rd32(ext_seg, (uint16_t)(src_reg + 0x58))));
    fp_acc = (fp_acc / (double)(int16_t)(tmp_val));
    fp_acc = (fp_acc * mem_fpu_rd64_bits(mem_rd64(0xADDAU, (uint16_t)(0x1a18))));
    limit_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(attr_val);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(step_cnt);
    acc = rom_fpu_check_exception(0U);
    fp_acc = (double)(int16_t)(limit_val);
    acc = rom_fpu_check_exception(0U);
    acc = meas_chan_fpu_compare_2(0U, 0U, 0U, 0U, 0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x5c), ((double)(int16_t)(limit_val)));
    acc = meas_desc_copy_buf(meas_id, frame_bp - 0x66, 0x1130U);
    return acc;
}

/* ============================================================================
 * ADDA:0AAF (phys 0xAE84F..0xAE887, size=57B)
 * Measurement channel & tag resolver: fpu_compare (80287 FPU)
 * ============================================================================ */
uint16_t meas_chan_fpu_compare_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg)
{
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)chan_id; (void)slot_idx; (void)out_off; (void)fp_tmp;
    fp_acc = (double)(int16_t)(meas_id);
    cmp_lhs = (((double)(int16_t)(meas_id)) < ((double)(int16_t)(out_seg))) ? 0U : ((((double)(int16_t)(meas_id)) > ((double)(int16_t)(out_seg))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0ac9; }
    fp_acc = (double)(int16_t)(out_seg);
    goto L_0adc;
L_0ac9:;
    fp_acc = (double)(int16_t)(meas_id);
    cmp_lhs = (((double)(int16_t)(meas_id)) < (mem_fpu_rd64_bits(mem_rd64(0x1130U, (uint16_t)(frame_bp + 0x1a))))) ? 0U : ((((double)(int16_t)(meas_id)) > (mem_fpu_rd64_bits(mem_rd64(0x1130U, (uint16_t)(frame_bp + 0x1a))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0ae0; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x1130U, (uint16_t)(frame_bp + 0x1a)));
L_0adc:;
    meas_id = (uint16_t)(int16_t)(fp_acc);
L_0ae0:;
    fp_acc = (double)(int16_t)(meas_id);
    return acc;
}

/* ============================================================================
 * ADDA:0AE8 (phys 0xAE888..0xAE9EF, size=360B)
 * Measurement channel & tag resolver: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t meas_chan_fpu_calc(uint16_t meas_id)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xADDAU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)slot_idx; (void)fp_acc; (void)fp_tmp;
    acc = meas_desc_get_record(0x3E7U, frame_bp - 0x6a, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x6a);
    data_reg = (uint16_t)(0x1130U);
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    if ((meas_id) == (0x1U)) { goto L_0b15; }
    goto L_0ba4;
L_0b15:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20)));
    dst_reg = (uint16_t)(0x0014U);
    data_seg = 0x1EC2U;
    mem_fpu_wr32(0x1EC2U, 0x0014U, (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1c)));
    dst_reg = (uint16_t)(0x0018U);
    data_seg = 0x1EC2U;
    mem_fpu_wr32(0x1EC2U, 0x0018U, (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1c)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x24)));
    dst_reg = (uint16_t)(0x001CU);
    data_seg = 0x1EC2U;
    mem_fpu_wr32(0x1EC2U, 0x001CU, (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x24)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x28)));
    dst_reg = (uint16_t)(0x0020U);
    data_seg = 0x1EC2U;
    mem_fpu_wr32(0x1EC2U, 0x0020U, (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x28)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5c)));
    dst_reg = (uint16_t)(0x0024U);
    data_seg = 0x1EC2U;
    mem_fpu_wr32(0x1EC2U, 0x0024U, (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5c)))));
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EC2U;
    fp_acc = mem_fpu_rd32(0x1EC2U, 0x0000U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x20), (mem_fpu_rd32(0x1EC2U, 0x0000U)));
    dst_reg = (uint16_t)(0x0004U);
    data_seg = 0x1EC2U;
    fp_acc = mem_fpu_rd32(0x1EC2U, 0x0004U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x1c), (mem_fpu_rd32(0x1EC2U, 0x0004U)));
    dst_reg = (uint16_t)(0x0008U);
    data_seg = 0x1EC2U;
    fp_acc = mem_fpu_rd32(0x1EC2U, 0x0008U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x24), (mem_fpu_rd32(0x1EC2U, 0x0008U)));
    dst_reg = (uint16_t)(0x000CU);
    data_seg = 0x1EC2U;
    fp_acc = mem_fpu_rd32(0x1EC2U, 0x000CU);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x28), (mem_fpu_rd32(0x1EC2U, 0x000CU)));
    dst_reg = (uint16_t)(0x0010U);
    data_seg = 0x1EC2U;
    goto L_0c30;
L_0ba4:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20)));
    dst_reg = (uint16_t)(0x0000U);
    data_seg = 0x1EC2U;
    mem_fpu_wr32(0x1EC2U, 0x0000U, (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x20)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1c)));
    dst_reg = (uint16_t)(0x0004U);
    data_seg = 0x1EC2U;
    mem_fpu_wr32(0x1EC2U, 0x0004U, (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x1c)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x24)));
    dst_reg = (uint16_t)(0x0008U);
    data_seg = 0x1EC2U;
    mem_fpu_wr32(0x1EC2U, 0x0008U, (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x24)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x28)));
    dst_reg = (uint16_t)(0x000CU);
    data_seg = 0x1EC2U;
    mem_fpu_wr32(0x1EC2U, 0x000CU, (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x28)))));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5c)));
    dst_reg = (uint16_t)(0x0010U);
    data_seg = 0x1EC2U;
    mem_fpu_wr32(0x1EC2U, 0x0010U, (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x5c)))));
    dst_reg = (uint16_t)(0x0014U);
    data_seg = 0x1EC2U;
    fp_acc = mem_fpu_rd32(0x1EC2U, 0x0014U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x20), (mem_fpu_rd32(0x1EC2U, 0x0014U)));
    dst_reg = (uint16_t)(0x0018U);
    data_seg = 0x1EC2U;
    fp_acc = mem_fpu_rd32(0x1EC2U, 0x0018U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x1c), (mem_fpu_rd32(0x1EC2U, 0x0018U)));
    dst_reg = (uint16_t)(0x001CU);
    data_seg = 0x1EC2U;
    fp_acc = mem_fpu_rd32(0x1EC2U, 0x001CU);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x24), (mem_fpu_rd32(0x1EC2U, 0x001CU)));
    dst_reg = (uint16_t)(0x0020U);
    data_seg = 0x1EC2U;
    fp_acc = mem_fpu_rd32(0x1EC2U, 0x0020U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x28), (mem_fpu_rd32(0x1EC2U, 0x0020U)));
    dst_reg = (uint16_t)(0x0024U);
    data_seg = 0x1EC2U;
L_0c30:;
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 0x5c), (mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg)))));
    acc = meas_desc_copy_buf(0x3E7U, dst_reg, status);
    return acc;
}

/* ============================================================================
 * ADDA:0C50 (phys 0xAE9F0..0xAEA88, size=153B)
 * Measurement channel & tag resolver: coord
 * ============================================================================ */
uint16_t meas_chan_coord(uint16_t meas_id)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xADDAU, ext_seg = 0xADDAU;
    (void)cur_val; (void)slot_idx;
    acc = meas_chan_process_9();
    acc = meas_desc_get_record(meas_id, frame_bp - 0x66, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x66);
    data_reg = (uint16_t)(0x1130U);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38)));
    if ((acc) != (0x1U)) { goto L_0ca6; }
    acc = meas_core_process_3(meas_id);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x6a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x6a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x46)));
    if ((acc) != (0x270FU)) { goto L_0ce3; }
    acc = meas_core_set_state(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x44)));
    goto L_0ce3;
L_0ca6:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x22)));
    if ((acc) != (0x1U)) { goto L_0cc4; }
    acc = meas_chan_process_6(meas_id, 0U);
L_0cc4:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x24)));
    if ((acc) != (0x1U)) { goto L_0ce3; }
    acc = meas_chan_process_6(meas_id, 0x1U);
L_0ce3:;
    return acc;
}

/* ============================================================================
 * ADDA:0CE9 (phys 0xAEA89..0xAED11, size=649B)
 * Measurement channel & tag resolver: coord
 * ============================================================================ */
uint16_t meas_chan_coord_2(uint16_t meas_id)
{
    uint16_t attr_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xADDAU;
    acc = param_trace_desc_get(meas_id, 0x1U, frame_bp - 4, 0x1130U);
    if ((slot_idx) == (0x0U)) { goto L_0d32; }
    acc = rom_report_instrument_error(4U, 0x11DU, acc, 0U, 0xFFFEU);
    acc = meas_chan_coord_3();
    acc = meas_chan_process_12(meas_id);
    goto L_0f6c;
L_0d32:;
    acc = param_wfm_attr_get(meas_id, 0x8U, frame_bp - 6, 0x1130U);
    acc = param_meas_desc_set(meas_id, 0x23U, frame_bp - 6, 0x1130U);
    acc = meas_desc_get_record(meas_id, frame_bp - 0x6e, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x6e);
    data_reg = (uint16_t)(0x1130U);
    attr_val = (uint16_t)(acc);
    step_cnt = (uint16_t)(data_reg);
    acc = trig_hw_process_3(meas_id);
    tmp_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x72)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x72) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38)));
    if ((acc) != (0x1U)) { goto L_0dc0; }
    if ((tmp_val) != (0x0U)) { goto L_0dc0; }
    acc = rom_report_instrument_error(5U, 0xEAU, acc, 0U, acc, 0xFFFFU);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x72)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x72) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x38), (uint16_t)(0x0U));
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) + (0x38U));
    acc = (uint16_t)(0x11U);
    goto L_0e05;
L_0dc0:;
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) + (0x2U));
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) + (0x4U));
    acc = meas_chan_process_14(meas_id, acc, step_cnt, acc, step_cnt);
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) + (0x4U));
    acc = param_meas_desc_set(meas_id, 0x23U, acc, step_cnt);
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) + (0x2U));
    acc = (uint16_t)(0x22U);
L_0e05:;
    acc = param_meas_desc_set(meas_id, acc, 0U, 0U);
    acc = param_meas_val_get(0x14CU, 0x1U, frame_bp - 2, 0x1130U);
    if ((int16_t)(status) > (int16_t)(0x0U)) { goto L_0e2f; }
    goto L_0f05;
L_0e2f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x72)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x72) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x42)));
    if ((acc) != (meas_id)) { goto L_0e3d; }
    goto L_0f05;
L_0e3d:;
    acc = meas_chan_coord_4(meas_id, acc);
    if ((acc) == (0x1U)) { goto L_0e76; }
    acc = meas_chan_process_7(meas_id);
    acc = meas_desc_get_record(meas_id, frame_bp - 0x6e, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x6e);
    data_reg = (uint16_t)(0x1130U);
    attr_val = (uint16_t)(acc);
    step_cnt = (uint16_t)(data_reg);
    goto L_0eca;
L_0e76:;
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) + (0x44U));
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) + (0x46U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x72)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x72) + 2U));
    acc = meas_chan_process_14(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x42)), acc, step_cnt, acc, step_cnt);
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) + (0x46U));
    acc = param_meas_desc_set(meas_id, 0x17U, acc, step_cnt);
    acc = (uint16_t)(attr_val);
    acc = (uint16_t)((acc) + (0x44U));
    acc = param_meas_desc_set(meas_id, 0x24U, acc, step_cnt);
L_0eca:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x72)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x72) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38))) != (0x0U)) { goto L_0eef; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x46)));
    if ((acc) == (0x1U)) { goto L_0ee0; }
    if ((acc) != (0x3U)) { goto L_0eef; }
L_0ee0:;
    acc = meas_chan_process_5(meas_id, 0x1U);
L_0eef:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x72)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x72) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x46)));
    if ((acc) != (0x270FU)) { goto L_0f05; }
    acc = exec_trace_cmd_coord_4(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x42)));
L_0f05:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x72)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x72) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38)));
    if ((acc) != (0x1U)) { goto L_0f1e; }
    acc = meas_core_coord(meas_id, 0xFFFEU);
    goto L_0f39;
L_0f1e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x72)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x72) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) == (0x1U)) { goto L_0f2e; }
    if ((acc) != (0x3U)) { goto L_0f3c; }
L_0f2e:;
    acc = meas_chan_process_5(meas_id, 0U);
L_0f39:;
L_0f3c:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x72)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x72) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3e)));
    if ((acc) == (0xFFFFU)) { goto L_0f58; }
    acc = meas_val_coord(0x14DU);
    acc = wfm_hist_fpu_calc_2();
L_0f58:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x72)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x72) + 2U));
    acc = meas_aux3_fpu_scale(meas_id, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x40)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38)));
L_0f6c:;
    return acc;
}

/* ============================================================================
 * ADDA:0F72 (phys 0xAED12..0xAED71, size=96B)
 * Measurement channel & tag resolver: process
 * ============================================================================ */
uint16_t meas_chan_process_2(uint16_t meas_id)
{
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xADDAU;
    (void)limit_val; (void)slot_idx; (void)tmp_val;
    slot_idx = (uint16_t)(0x1U);
    status = (uint16_t)(0x0U);
L_0f84:;
    if ((int16_t)(status) >= (int16_t)(0x6U)) { goto L_0fcc; }
    acc = meas_slot_copy_buf(meas_id, status, frame_bp - 8, 0x1130U);
    acc = (uint16_t)(frame_bp - 8);
    data_reg = (uint16_t)(0x1130U);
    limit_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xc) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((acc) == (0xFFFFU)) { goto L_0fc7; }
    acc = param_meas_val_set(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), 0x4U, frame_bp - 4, 0x1130U);
L_0fc7:;
    status = (uint16_t)((status) + 1U);
    goto L_0f84;
L_0fcc:;
    return acc;
}

/* ============================================================================
 * ADDA:0FD2 (phys 0xAED72..0xAEE4A, size=217B)
 * Measurement channel & tag resolver: coord
 * ============================================================================ */
uint16_t meas_chan_coord_3(void)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xADDAU, ext_seg = 0xADDAU;
    (void)limit_val; (void)tmp_val;
    tmp_val = (uint16_t)(0x0U);
    limit_val = (uint16_t)(0x0U);
    status = (uint16_t)(0x12CU);
L_0fe9:;
    if ((int16_t)(status) >= (int16_t)(0x150U)) { goto L_1009; }
    acc = param_meas_val_set(status, 0x4U, frame_bp - 8, 0x1130U);
    status = (uint16_t)((status) + 1U);
    goto L_0fe9;
L_1009:;
    acc = param_meas_global_get(0U, 0x7U, frame_bp - 6, 0x1130U);
    if ((cur_val) == (0x0U)) { goto L_1084; }
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = param_meas_desc_get(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)), 0x14U, frame_bp - 4, 0x1130U);
    acc = meas_type_eval(slot_idx, frame_bp - 0xe, 0x1130U);
    tmp_val = (uint16_t)(0x1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xe) + 2U));
    acc = param_acq_display_set(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)), 0x3U, frame_bp - 8, 0x1130U);
    tmp_val = (uint16_t)(0x0U);
    acc = param_meas_global_set(0U, 0x7U, frame_bp - 8, 0x1130U);
L_1084:;
    slot_idx = (uint16_t)(0xFFFFU);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = param_meas_desc_set(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)), 0x14U, frame_bp - 4, 0x1130U);
    return acc;
}

/* ============================================================================
 * ADDA:10AB (phys 0xAEE4B..0xAEE82, size=56B)
 * Measurement channel & tag resolver: process
 * ============================================================================ */
uint16_t meas_chan_process_3(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)slot_idx;
    slot_idx = (uint16_t)(0x0U);
    status = (uint16_t)(0x12CU);
L_10bd:;
    if ((int16_t)(status) >= (int16_t)(0x150U)) { goto L_10dd; }
    acc = param_meas_val_set(status, 0x1U, frame_bp - 4, 0x1130U);
    status = (uint16_t)((status) + 1U);
    goto L_10bd;
L_10dd:;
    return acc;
}

/* ============================================================================
 * ADDA:10E3 (phys 0xAEE83..0xAEED2, size=80B)
 * Measurement channel & tag resolver: process
 * ============================================================================ */
uint16_t meas_chan_process_4(uint16_t meas_id)
{
    uint16_t cur_val = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xADDAU;
    (void)cur_val; (void)tmp_val;
    status = (uint16_t)(0x0U);
L_10f0:;
    if ((int16_t)(status) >= (int16_t)(0x6U)) { goto L_112d; }
    acc = meas_slot_copy_buf(meas_id, status, frame_bp - 6, 0x1130U);
    acc = (uint16_t)(frame_bp - 6);
    data_reg = (uint16_t)(0x1130U);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((acc) == (0xFFFFU)) { goto L_1128; }
    acc = meas_val_coord(acc);
L_1128:;
    status = (uint16_t)((status) + 1U);
    goto L_10f0;
L_112d:;
    return acc;
}

/* ============================================================================
 * ADDA:1133 (phys 0xAEED3..0xAEF68, size=150B)
 * Measurement channel & tag resolver: process
 * ============================================================================ */
uint16_t meas_chan_process_5(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)status;
    acc = meas_lookup_channel_tag_impl(meas_id, chan_id, frame_bp - 8, 0x1130U, frame_bp - 0xa, 0x1130U);
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_1161; }
    if ((acc) == (0x1U)) { goto L_1172; }
    goto L_1181;
L_1161:;
    acc = (uint16_t)(mem_rd16(0x1EE2U, 0x0006U));
    slot_idx = (uint16_t)(acc);
    cur_val = (uint16_t)(0x11U);
    goto L_1181;
L_1172:;
    acc = (uint16_t)(mem_rd16(0x1EE2U, 0x0008U));
    slot_idx = (uint16_t)(acc);
    cur_val = (uint16_t)(0x12U);
L_1181:;
    acc = rom_ipc_recv(5U, slot_idx, attr_val, step_cnt, acc, 0U);
    acc = wfm_router_subscribe_impl(tmp_val, slot_idx, 0x1U, limit_val);
    status = (uint16_t)(0x1U);
    acc = param_meas_global_set(0U, cur_val, frame_bp - 2, 0x1130U);
    return acc;
}

/* ============================================================================
 * ADDA:11C9 (phys 0xAEF69..0xAF02F, size=199B)
 * Measurement channel & tag resolver: process
 * ============================================================================ */
uint16_t meas_chan_process_6(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, frame_bp = 0U, stack_sp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)status; (void)stack_sp;
    acc = meas_lookup_channel_tag_impl(meas_id, chan_id, frame_bp - 6, 0x1130U, frame_bp - 8, 0x1130U);
    acc = (uint16_t)(chan_id);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_11f7; }
    if ((acc) == (0x1U)) { goto L_1217; }
    goto L_123b;
L_11f7:;
    acc = (uint16_t)(mem_rd16(0x1EE2U, 0x0006U));
    slot_idx = (uint16_t)(acc);
    limit_val = (uint16_t)(0x11U);
    step_cnt = (uint16_t)(0x1U);
    acc = (uint16_t)(mem_rd16(0xADDAU, (uint16_t)(0x1a80)));
    data_reg = (uint16_t)(mem_rd16(0xADDAU, (uint16_t)(0x1a82)));
    goto L_1235;
L_1217:;
    acc = (uint16_t)(mem_rd16(0x1EE2U, 0x0008U));
    slot_idx = (uint16_t)(acc);
    limit_val = (uint16_t)(0x12U);
    step_cnt = (uint16_t)(0x2U);
    acc = (uint16_t)(mem_rd16(0xADDAU, (uint16_t)(0x1a84)));
    data_reg = (uint16_t)(mem_rd16(0xADDAU, (uint16_t)(0x1a86)));
L_1235:;
    flags = (uint16_t)(acc);
    attr_val = (uint16_t)(data_reg);
L_123b:;
    acc = wfm_router_subscribe_impl(cur_val, slot_idx, 0U, tmp_val);
    acc = rom_ipc_recv(5U, slot_idx, flags, attr_val, acc, 0U);
    status = (uint16_t)(0x0U);
    acc = param_meas_global_set(0U, limit_val, frame_bp - 2, 0x1130U);
    acc = param_meas_global_set(0U, step_cnt, frame_bp - 2, 0x1130U);
    stack_sp = (uint16_t)(frame_bp);
    return acc;
}
