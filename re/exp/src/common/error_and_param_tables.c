/**
 * @file error_and_param_tables.c
 * @brief Tektronix 11801 Executive Processor — Instrument Error Message & Parameter
 *        Label Tables (0xE2F51..0xE50CF) and Error/Event/Task05 Routines (E50D..E64C).
 */

#include "../include/hw_regs.h"
#include "common_internal.h"

typedef struct {
    uint32_t phys_addr;
    const char *text;
} exp_msg_entry_t;

/* Parameter Labels & Instrument Error Messages (267 entries, 0xE315F..0xE50CF) */
const exp_msg_entry_t g_exp_error_and_param_strings[267] = {
    { 0xE315FUL, "#/1==>>SSDDEEFFGGHHIIJJTTUWVXYZ[[\\\\]]Mesial" },
    { 0xE318BUL, "Pulse amplitude" },
    { 0xE319BUL, "Pulse delay" },
    { 0xE31A7UL, "Pulse fall" },
    { 0xE31B2UL, "Pulse offset" },
    { 0xE31BFUL, "Sensitivity" },
    { 0xE31CBUL, "Offset" },
    { 0xE31D2UL, "Main Pos" },
    { 0xE31DBUL, "TDR Delay" },
    { 0xE31E5UL, "Termination Offset" },
    { 0xE31F8UL, "Record Len" },
    { 0xE3203UL, "Pulse rise" },
    { 0xE320EUL, "Main Size" },
    { 0xE3218UL, "Tb time" },
    { 0xE3220UL, "Delay adjust" },
    { 0xE322DUL, "Window filtering" },
    { 0xE323EUL, "Wfiltering" },
    { 0xE3249UL, "XZERO" },
    { 0xE324FUL, "Window level" },
    { 0xE325CUL, "Wlevel" },
    { 0xE3263UL, "YMULT" },
    { 0xE3269UL, "Trig Level" },
    { 0xE3274UL, "Window Pos" },
    { 0xE327FUL, "Baud" },
    { 0xE3284UL, "YZERO" },
    { 0xE328AUL, "XINCR" },
    { 0xE3290UL, "RS232 baud" },
    { 0xE329BUL, "Stopbits" },
    { 0xE32A4UL, "RS232 Delay" },
    { 0xE32B0UL, "Cursor positioning" },
    { 0xE32C3UL, "Proximal" },
    { 0xE32CCUL, "Distal" },
    { 0xE32D3UL, "Snratio" },
    { 0xE32DBUL, "Lmzone" },
    { 0xE32E2UL, "Rmzone" },
    { 0xE32E9UL, "Wpos" },
    { 0xE32EEUL, "S/N Ratio" },
    { 0xE32F8UL, "Left Limit" },
    { 0xE3303UL, "Right Limit" },
    { 0xE330FUL, "Dsy Intensity" },
    { 0xE331DUL, "Intensity" },
    { 0xE3327UL, "NR.PT" },
    { 0xE332DUL, "Text X" },
    { 0xE3334UL, "Text Y" },
    { 0xE333BUL, "Abstouch" },
    { 0xE3344UL, "Mainpos" },
    { 0xE334CUL, "Toffset" },
    { 0xE3354UL, "Window transition" },
    { 0xE3366UL, "Tbase length" },
    { 0xE3373UL, "Wtrans" },
    { 0xE337AUL, "Delay" },
    { 0xE3380UL, "Vertical Mag" },
    { 0xE338DUL, "Vsize" },
    { 0xE3393UL, "Vertical Pos" },
    { 0xE33A0UL, "Vposition" },
    { 0xE33AAUL, "Horz Mag" },
    { 0xE33B3UL, "Hmag" },
    { 0xE33B8UL, "Horz Pos Gr" },
    { 0xE33C4UL, "Hposition" },
    { 0xE33CEUL, "Trace Sep" },
    { 0xE33D8UL, "Trsep" },
    { 0xE33DEUL, "Baseline" },
    { 0xE33E7UL, "Topline" },
    { 0xE33EFUL, "Avg" },
    { 0xE33F3UL, "Navg" },
    { 0xE33F8UL, "Env" },
    { 0xE33FCUL, "Nenv" },
    { 0xE3401UL, "GPIB Address" },
    { 0xE340EUL, "Window Size" },
    { 0xE341AUL, "Delay Line Length" },
    { 0xE342CUL, "Propagation Velocity" },
    { 0xE3441UL, "Reference Amplitude" },
    { 0xE3455UL, "Reference Position" },
    { 0xE3468UL, "Set N" },
    { 0xE346EUL, "Reference Value" },
    { 0xE347EUL, "Countdown sync" },
    { 0xE348DUL, "Blowby" },
    { 0xE3494UL, "Offset Null" },
    { 0xE34A0UL, "TDR amplitude" },
    { 0xE34AEUL, "Loopgain" },
    { 0xE34B7UL, "Filtering" },
    { 0xE34C1UL, "Transition" },
    { 0xE34CCUL, "Reference Mesial" },
    { 0xE34DDUL, "Word offset" },
    { 0xE34E9UL, "Reference Level" },
    { 0xE34F9UL, "Horz Size XY" },
    { 0xE3506UL, "Horz Pos XY" },
    { 0xE3512UL, "Hvsize" },
    { 0xE3519UL, "Hvposition" },
    { 0xE3524UL, "Hardcopy Color Map value" },
    { 0xE353DUL, "Copy color index" },
    { 0xE354EUL, "RHOFACT" },
    { 0xE3556UL, "RHOPOS" },
    { 0xE355DUL, "External Attenuation" },
    { 0xE3834UL, "Checksum error in binary block transfer" },
    { 0xE385CUL, "Insufficient data to satisfy binary block byte count" },
    { 0xE3891UL, "Invalid number input" },
    { 0xE38A6UL, "Invalid string input" },
    { 0xE38BBUL, "Symbol not found" },
    { 0xE38CCUL, "Syntax error" },
    { 0xE38D9UL, "Expression too complex" },
    { 0xE38F0UL, "Excessive number of points in binary CURVE data input" },
    { 0xE3926UL, "Excessive number of points in ASCII CURVE data input" },
    { 0xE395BUL, "No input terminator seen" },
    { 0xE3974UL, "Binary block input not allowed with ECHO ON" },
    { 0xE39A0UL, "I/O buffers full" },
    { 0xE39B1UL, "%A out of range - limit set" },
    { 0xE39CDUL, "No traces defined" },
    { 0xE39DFUL, "Illegal trace number" },
    { 0xE39F4UL, "Illegal stored settings number" },
    { 0xE3A13UL, "No reference channel selected" },
    { 0xE3A31UL, "Out of memory" },
    { 0xE3A3FUL, "Illegal stored waveform number" },
    { 0xE3A5EUL, "Illegal byte count value on a binary block transfer" },
    { 0xE3A92UL, "Calibration failed - unable to achieve requested value on channel %b%a" },
    { 0xE3AD9UL, "Blowby Calibration failed - can't find reference step" },
    { 0xE3B0FUL, "Offset null calibration failed - peak-to-peak amplitude outside range" },
    { 0xE3B55UL, "Illegal channel number" },
    { 0xE3B6CUL, "No further XY waveforms may be defined" },
    { 0xE3B93UL, "Illegal DATE/TIME" },
    { 0xE3BA5UL, "DEF expansion overflow" },
    { 0xE3BBCUL, "Illegal DEF string" },
    { 0xE3BCFUL, "Illegal DEF recursion" },
    { 0xE3BE5UL, "No such trace" },
    { 0xE3BF3UL, "No such stored waveform" },
    { 0xE3C0BUL, "No such DEF" },
    { 0xE3C17UL, "That function is not supported by this plugin" },
    { 0xE3C45UL, "%B not installed" },
    { 0xE3C56UL, "Test completed and failed" },
    { 0xE3C70UL, "System function normal" },
    { 0xE3C87UL, "Power on" },
    { 0xE3C90UL, "Front panel RQS icon selected" },
    { 0xE3CAEUL, "Conditional acquire complete" },
    { 0xE3CCBUL, "That function is disabled by a hardware strap" },
    { 0xE3CF9UL, "Probe %a ID button pressed on %B" },
    { 0xE3D1AUL, "Test completed and passed" },
    { 0xE3D34UL, "Calibration completed and passed" },
    { 0xE3D55UL, "Hardcopy complete" },
    { 0xE3D67UL, "Measurements complete" },
    { 0xE3D7DUL, "Autoset complete" },
    { 0xE3D8EUL, "Delay adjust calibration failed - can't find transition" },
    { 0xE3DC6UL, "TDR amplitude calibration failed - can't find TDR pulse" },
    { 0xE3DFEUL, "Channel %b%a is not capable of this function" },
    { 0xE3E2BUL, "Internal table search failed" },
    { 0xE3E48UL, "No such FPS" },
    { 0xE3E54UL, "Amplitude or area measurement not allowed in hardware mode" },
    { 0xE3E8FUL, "Measurement not found in measurement list" },
    { 0xE3EB9UL, "Calculated or stored traces cannot be measured in hardware mode" },
    { 0xE3EF9UL, "RS-232 input buffer overrun" },
    { 0xE3F15UL, "Waveform cannot be measured in software mode" },
    { 0xE3F42UL, "Can't delete active stored waveform" },
    { 0xE3F66UL, "Can't store trace" },
    { 0xE3F78UL, "Can't clear nonacquired waveform" },
    { 0xE3F99UL, "RS-232 input parity error" },
    { 0xE3FB3UL, "RS-232 input framing error" },
    { 0xE3FCEUL, "RQS is ON...status byte pending" },
    { 0xE3FEEUL, "Illegal window number" },
    { 0xE4004UL, "No such window" },
    { 0xE4013UL, "Too many measurements specified" },
    { 0xE4033UL, "Hardcopy absent or off line" },
    { 0xE404FUL, "Inappropriate trigger level units" },
    { 0xE4071UL, "Split cursors not permitted on XY trace" },
    { 0xE4099UL, "Current reference measurement failed" },
    { 0xE40BEUL, "Trace is not a window" },
    { 0xE40D4UL, "TEXT not permitted when acquired XY trace is active" },
    { 0xE4108UL, "Waveform is not a non-tracking autowindow" },
    { 0xE4132UL, "Window trigger source set equal to main trigger source" },
    { 0xE4169UL, "Locate complete" },
    { 0xE4179UL, "Front panel locked out" },
    { 0xE4190UL, "Window is not an autowindow" },
    { 0xE41ACUL, "Nonvolatile RAM completely reset, probable battery failure" },
    { 0xE41E7UL, "Nonvolatile RAM front panel settings lost; instrument ID data retained" },
    { 0xE422EUL, "%A out of range - value ignored" },
    { 0xE424EUL, "No trace defined - Autoset terminated" },
    { 0xE4274UL, "Dual graticules not permitted with XY trace" },
    { 0xE42A0UL, "Record length too long for Point Accumulate waveform" },
    { 0xE42D5UL, "Point Accumulate and XY waveforms are mutually exclusive" },
    { 0xE430EUL, "Panzoom may not be enabled" },
    { 0xE4329UL, "Panzoom may not be disabled" },
    { 0xE4345UL, "CONDACQ function not available" },
    { 0xE4364UL, "Illegal use of trace positioning function" },
    { 0xE438EUL, "Binary curve odd data byte discarded" },
    { 0xE43B3UL, "No windows are defined" },
    { 0xE43CAUL, "No settings defined" },
    { 0xE43DEUL, "Can't sequence settings" },
    { 0xE43F6UL, "Misuse of AVG/ENV function" },
    { 0xE4411UL, "That function is disabled by a hardware strap" },
    { 0xE443FUL, "No active acquisitions -- acquisition remains stopped" },
    { 0xE4475UL, "No sampling heads are installed in %B" },
    { 0xE449BUL, "No sampling heads are installed" },
    { 0xE44BBUL, "Can't change setting for a tracking/autowindow" },
    { 0xE44EAUL, "Hardcopy aborted" },
    { 0xE44FBUL, "No selected measurement" },
    { 0xE4513UL, "Time base system error: %t" },
    { 0xE452EUL, "Time base processor interrupt: %t" },
    { 0xE4550UL, "Time base calibration error: %a" },
    { 0xE4570UL, "Acquisition memory fault: %a" },
    { 0xE458DUL, "Error detected in acquisition system #%a: %t" },
    { 0xE45BAUL, "DC coupling not allowed" },
    { 0xE45D2UL, "Waveform expression too long" },
    { 0xE45EFUL, "Cannot report unknown error code (%?)" },
    { 0xE4615UL, "Request for external service ignored" },
    { 0xE463AUL, "Bad level 2 probe checksum on channel %b%a" },
    { 0xE4665UL, "Trigger source incomplete - no changes made" },
    { 0xE4691UL, "Autoset failed, bad trigger level" },
    { 0xE46B3UL, "Autoset vertical failed" },
    { 0xE46CBUL, "Autoset horizontal failed" },
    { 0xE46E5UL, "Operation not allowed on a saved trace description" },
    { 0xE4718UL, "No more waveforms permitted" },
    { 0xE4734UL, "Unsupported constant" },
    { 0xE4749UL, "Unsupported function" },
    { 0xE475EUL, "Too many acquisitions" },
    { 0xE4774UL, "Improper version number" },
    { 0xE478CUL, "Minor time base calibration problem: %a" },
    { 0xE47B4UL, "Invalid smoothing argument" },
    { 0xE47CFUL, "AUTOSET failed" },
    { 0xE47DEUL, "Can't accumulate nonacquired waveform" },
    { 0xE4804UL, "Channel %b%a powered up during mainframe operation - Cycle power to utilize" },
    { 0xE4850UL, "Channel %b%a powered down during mainframe operation - Cycle power to continue" },
    { 0xE489FUL, "Change in channel %b%a configuration" },
    { 0xE48C4UL, "Time base calibration failed: %a" },
    { 0xE48E5UL, "Channel %b%a was not maintained at desired calibration delay value" },
    { 0xE4928UL, "Time base calibration failed at powerup: %a" },
    { 0xE4954UL, "Reftrace defaulted to selected trace" },
    { 0xE4979UL, "Reference trace invalid" },
    { 0xE4991UL, "Rho scaling failed to find -1 rho point - Can not calibrate rho scales" },
    { 0xE49D8UL, "Automatic window mode not allowed for calculated traces" },
    { 0xE4A10UL, "Baseline correction failed to find -1 rho point" },
    { 0xE4A40UL, "Stored setting does not exist" },
    { 0xE4A5EUL, "Bad trace description" },
    { 0xE4A74UL, "Selecting volts - baseline correction disabled" },
    { 0xE4AA3UL, "Can not select Rho units" },
    { 0xE4ABCUL, "Front panel setting recall complete" },
    { 0xE4AE0UL, "That XY waveform has incompatible components" },
    { 0xE4B0DUL, "Initialization complete" },
    { 0xE4B25UL, "Front panel setting incomplete: Out of memory or change in configuration" },
    { 0xE4B6EUL, "Can not perform measurements on XY or point accumulate waveforms" },
    { 0xE4BAFUL, "Measurement system not active" },
    { 0xE4BCDUL, "Loop gain calibration failed - Can't find reference step" },
    { 0xE4C06UL, "Delay adjust measurement on reference channel failed - Can't find transition" },
    { 0xE4C53UL, "Blowby calibration complete" },
    { 0xE4C6FUL, "Loop gain calibration complete" },
    { 0xE4C8EUL, "Delay adjust calibration complete" },
    { 0xE4CB0UL, "Delay adjust measurement on reference channel complete" },
    { 0xE4CE7UL, "Offset null calibration complete" },
    { 0xE4D08UL, "TDR amplitude calibration complete" },
    { 0xE4D2BUL, "All calibration complete on selected channel" },
    { 0xE4D58UL, "WFMPRE links not allowed with multiple trace output" },
    { 0xE4D8CUL, "Current printer port requires GPIB Talk Only Mode" },
    { 0xE4DBEUL, "Logical name not defined" },
    { 0xE4DD7UL, "No logical names defined" },
    { 0xE4DF0UL, "Not enough memory for alternate topline-baseline calculations" },
    { 0xE4E2EUL, "Nothing to abort" },
    { 0xE4E3FUL, "Unsupported printer function" },
    { 0xE4E5CUL, "Illegal color number" },
    { 0xE4E71UL, "Invalid filter argument" },
    { 0xE4E89UL, "Set zero Rho allowed only with Rho units" },
    { 0xE4EB2UL, "Calibrate ONCE complete" },
    { 0xE4ECAUL, "Store constants complete on selected channel" },
    { 0xE4EF7UL, "Waveform not scaled in Rho units" },
    { 0xE4F18UL, "Setting cursor 1 to zero not permitted on XY trace" },
    { 0xE4F4BUL, "Teksecure Erase Memory Status: Erased; Instrument ID, on-time, and number of power-ups retained" },
    { 0xE4FABUL, "Smoothing is not permitted when either channel in a head is in Random Data mode" },
    { 0xE4FFBUL, "Smoothing has been turned off for both channels in the head; Smoothing is incompatible with Random Data mode" },
    { 0xE5068UL, "Incompatible firmware versions" },
    { 0xE5087UL, "Offset calibration complete" },
    { 0xE50A3UL, "Set zero Rho not allowed with split cursors" },
};

/* ============================================================================
 * Decompiled Common ROM Functions (21 functions)
 * Reconstructed from firmware/exp_bank0_80286.bin (0xE0000..0xFFFFF).
 * ============================================================================ */

/**
 * @brief gpib_isr_push_event_status @ E50D:0000 (phys 0xE50D0, 192 B, 59 insns)
 *        Push GPIB/instrument event status entry from ISR context
 */
uint16_t gpib_isr_push_event_status(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    memcpy_far_ds(mem_read16(0xE50DU, 0x9CU), mem_read16(0xE50DU, 0x9EU), mem_read16(0xE50DU, 0xA0U));
    dst = (uint16_t)(mem_read16(0xE50DU, 0xA0U));
    seg_ds = mem_read16(0xE50DU, (uint16_t)(0xA0U + 2U));
    src = (uint16_t)(mem_read16(seg_ds, dst));
    dst = (uint16_t)(mem_read16(0xE50DU, 0xA4U));
    seg_ds = mem_read16(0xE50DU, (uint16_t)(0xA4U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    dst = (uint16_t)(mem_read16(0xE50DU, 0xA8U));
    seg_ds = mem_read16(0xE50DU, (uint16_t)(0xA8U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0044; }
    acc = (uint16_t)dsy_ipc_rx_ring_drain();
L_0044:
    acc = (uint16_t)event_queue_append_entry();
    dst = (uint16_t)(mem_read16(0xE50DU, 0xACU));
    seg_ds = mem_read16(0xE50DU, (uint16_t)(0xACU + 2U));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    outb(IO_GPIB_SPMR, (uint8_t)(acc));
    dst = (uint16_t)(mem_read16(0xE50DU, 0xA0U));
    seg_ds = mem_read16(0xE50DU, (uint16_t)(0xA0U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) == (uint16_t)(0x0190U)) { goto L_007A; }
    outb(IO_GPIB_AUXCR, (uint8_t)(0x0098U));
L_007A:
    if ((uint16_t)(src) != (uint16_t)(0x0193U)) { goto L_0089; }
    dst = (uint16_t)(mem_read16(0xE50DU, 0xB0U));
    seg_ds = mem_read16(0xE50DU, (uint16_t)(0xB0U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
L_0089:
    dst = (uint16_t)(mem_read16(0xE50DU, 0xA8U));
    seg_ds = mem_read16(0xE50DU, (uint16_t)(0xA8U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0098; }
    acc = (uint16_t)dsy_ipc_tx_ring_flush();
L_0098:
    return acc;
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | 0U));
    acc = (uint16_t)(mem_read16(seg_ds, 0x26U));
    mem_write8(seg_ds, (uint16_t)(base + dst + 0xA26U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst + 0xA26U)) + hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst + 0x26U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst + 0x26U)) + hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src + 0x1BU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src + 0x1BU)) + hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) | lo8(acc)));
    acc = (uint16_t)(mem_read16(seg_ds, 0x26U));
    mem_write8(seg_ds, (uint16_t)(src - 0xDAU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src - 0xDAU)) + hi8(base)));
    return acc;
}

/**
 * @brief gpib_event_queue_dequeue @ E519:0000 (phys 0xE5190, 105 B, 32 insns)
 *        Dequeue next pending GPIB/RS-232 event code under VRTX lock
 */
uint16_t gpib_event_queue_dequeue(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    vrtx_lock();
    acc = (uint16_t)gpib_proto_lock_channel();
    base = (uint16_t)(mem_read16(0xE519U, 0x1B6U));
    seg_ds = mem_read16(0xE519U, (uint16_t)(0x1B6U + 2U));
    mem_write16(seg_ds, base, (uint16_t)(2U));
    acc = (uint16_t)gpib_event_ring_advance_tail();
    src = (uint16_t)(acc);
    acc = (uint16_t)gpib_proto_start_tx();
    acc = (uint16_t)gpib_event_ring_advance_head();
    dst = (uint16_t)(acc);
    vrtx_unlock();
    if ((src) != 0U) { goto L_0046; }
    acc = (uint16_t)event_queue_process_and_flush(mem_read16(0xE519U, 0x1E8U), mem_read16(0xE519U, 0x1EAU));
L_0046:
    if ((dst) != 0U) { goto L_005C; }
    acc = (uint16_t)event_queue_push_and_notify(mem_read16(0xE519U, 0x1E8U), mem_read16(0xE519U, 0x1EAU));
L_005C:
    base = (uint16_t)(mem_read16(0xE519U, 0x1BAU));
    seg_ds = mem_read16(0xE519U, (uint16_t)(0x1BAU + 2U));
    mem_write16(seg_ds, base, (uint16_t)(1U));
    return acc;
}

/**
 * @brief gpib_event_queue_peek_and_ack @ E519:0069 (phys 0xE51F9, 142 B, 47 insns)
 *        Peek and acknowledge GPIB event queue entry for Task 11
 */
uint16_t gpib_event_queue_peek_and_ack(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    dst = (uint16_t)(mem_read16(0xE519U, 0x1BEU));
    seg_ds = mem_read16(0xE519U, (uint16_t)(0x1BEU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U)));
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_0027; }
    dst = (uint16_t)(mem_read16(0xE519U, 0x1C2U));
    seg_ds = mem_read16(0xE519U, (uint16_t)(0x1C2U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U)));
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_0027; }
    src = (uint16_t)(3U);
    goto L_007C;
L_0027:
    vrtx_lock();
    acc = (uint16_t)gpib_proto_lock_channel();
    acc = (uint16_t)gpib_event_ring_advance_tail();
    slot_a = (uint16_t)(acc);
    acc = (uint16_t)gpib_proto_start_tx();
    acc = (uint16_t)gpib_event_ring_advance_head();
    slot_b = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xE519U, 0x1BEU));
    seg_ds = mem_read16(0xE519U, (uint16_t)(0x1BEU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U))) != (uint16_t)(0U)) { goto L_0073; }
    dst = (uint16_t)(mem_read16(0xE519U, 0x1C2U));
    seg_ds = mem_read16(0xE519U, (uint16_t)(0x1C2U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U))) != (uint16_t)(0U)) { goto L_006D; }
    if ((uint16_t)(slot_a) == (uint16_t)(0U)) { goto L_0079; }
L_0066:
    if (true) { goto L_0079; }
L_0068:
    src = (uint16_t)(2U);
    goto L_007C;
L_006D:
    goto L_0066;
L_0073:
    if ((uint16_t)(slot_b) != (uint16_t)(0U)) { goto L_0068; }
L_0079:
    src = (uint16_t)(1U);
L_007C:
    dst = (uint16_t)(mem_read16(0xE519U, 0x1B6U));
    seg_ds = mem_read16(0xE519U, (uint16_t)(0x1B6U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(src));
    vrtx_unlock();
    return acc;
}

/**
 * @brief gpib_event_ring_advance_head @ E519:00F7 (phys 0xE5287, 77 B, 32 insns)
 *        Advance GPIB event ring buffer head pointer
 */
uint16_t gpib_event_ring_advance_head(void)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    (void)slot_a;
    dst = (uint16_t)(mem_read16(0xE519U, 0x1C6U));
    seg_ds = mem_read16(0xE519U, (uint16_t)(0x1C6U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0x0193U)) { goto L_0019; }
L_0014:
    acc = (uint16_t)(1U);
    goto L_0047;
L_0019:
    acc = (uint16_t)(mem_read16(0xE519U, 0x1CAU));
    data = (uint16_t)(mem_read16(0xE519U, 0x1CCU));
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    src = (uint16_t)(src - src);
L_002B:
    dst = (uint16_t)(mem_read16(0xE519U, 0x1CEU));
    seg_ds = mem_read16(0xE519U, (uint16_t)(0x1CEU + 2U));
    if ((int16_t)(src) >= (int16_t)(mem_read16(seg_ds, dst))) { goto L_0045; }
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) == (uint16_t)(0x0193U)) { goto L_0014; }
    slot_b = (uint16_t)(slot_b + 0x000AU);
    src = (uint16_t)(src + 1U);
    goto L_002B;
L_0045:
    acc = (uint16_t)(acc - acc);
L_0047:
    return acc;
}

/**
 * @brief gpib_event_ring_advance_tail @ E519:0144 (phys 0xE52D4, 82 B, 32 insns)
 *        Advance GPIB event ring buffer tail pointer
 */
uint16_t gpib_event_ring_advance_tail(void)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    (void)slot_a;
    src = (uint16_t)(0x0193U);
    dst = (uint16_t)(mem_read16(0xE519U, 0x1D2U));
    seg_ds = mem_read16(0xE519U, (uint16_t)(0x1D2U + 2U));
    if ((uint16_t)(src) != (uint16_t)(mem_read16(seg_ds, dst))) { goto L_0019; }
L_0014:
    acc = (uint16_t)(1U);
    goto L_004C;
L_0019:
    acc = (uint16_t)(mem_read16(0xE519U, 0x1D6U));
    data = (uint16_t)(mem_read16(0xE519U, 0x1D8U));
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    slot_c = (uint16_t)(0U);
L_002E:
    dst = (uint16_t)(mem_read16(0xE519U, 0x1DAU));
    seg_ds = mem_read16(0xE519U, (uint16_t)(0x1DAU + 2U));
    acc = (uint16_t)(slot_c);
    if ((int16_t)(acc) >= (int16_t)(mem_read16(seg_ds, dst))) { goto L_004A; }
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    if ((uint16_t)(src) == (uint16_t)(mem_read16(seg_ds, dst))) { goto L_0014; }
    slot_b = (uint16_t)(slot_b + 0x000AU);
    slot_c = (uint16_t)(slot_c + 1U);
    goto L_002E;
L_004A:
    acc = (uint16_t)(acc - acc);
L_004C:
    return acc;
}

/**
 * @brief gpib_event_notify_waiters @ E519:0196 (phys 0xE5326, 106 B, 14 insns)
 *        Notify waiting tasks of newly queued instrument event
 */
uint16_t gpib_event_notify_waiters(void)
{
    uint16_t acc = 0U;
    acc = (uint16_t)event_queue_dispatch_report(mem_read16(0xE519U, 0x1F6U), mem_read16(0xE519U, 0x1F8U), 0xF000U);
    return acc;
}

/**
 * @brief gpib_srq_copy_status_block @ E539:0000 (phys 0xE5390, 65 B, 25 insns)
 *        Copy GPIB SRQ/STB status block from shared memory
 */
uint16_t gpib_srq_copy_status_block(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)(acc - acc);
    dst = (uint16_t)(mem_read16(0xE539U, 0x222U));
    seg_ds = mem_read16(0xE539U, (uint16_t)(0x222U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xE539U, 0x21EU));
    seg_ds = mem_read16(0xE539U, (uint16_t)(0x21EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xE539U, 0x226U));
    seg_ds = mem_read16(0xE539U, (uint16_t)(0x226U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) == (uint16_t)(0x0191U)) { goto L_003D; }
    memcpy_far_ds(dst, mem_read16(0xE539U, 0x228U), mem_read16(0xE539U, 0x22AU));
L_003D:
    return acc;
}

/**
 * @brief gpib_srq_write_status_byte @ E539:0041 (phys 0xE53D1, 102 B, 39 insns)
 *        Update GPIB status byte and write TMS9914A serial poll register
 */
uint16_t gpib_srq_write_status_byte(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)(acc - acc);
    dst = (uint16_t)(mem_read16(0xE539U, 0x232U));
    seg_ds = mem_read16(0xE539U, (uint16_t)(0x232U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xE539U, 0x22EU));
    seg_ds = mem_read16(0xE539U, (uint16_t)(0x22EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xE539U, 0x236U));
    seg_ds = mem_read16(0xE539U, (uint16_t)(0x236U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) == (uint16_t)(0x0191U)) { goto L_0062; }
    memcpy_far_ds(dst, mem_read16(0xE539U, 0x238U), mem_read16(0xE539U, 0x22AU));
    dst = (uint16_t)(mem_read16(0xE539U, 0x23AU));
    seg_ds = mem_read16(0xE539U, (uint16_t)(0x23AU + 2U));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    outb(IO_GPIB_SPMR, (uint8_t)(acc));
    outb(IO_GPIB_AUXCR, (uint8_t)(0x0018U));
L_0062:
    return acc;
}

/**
 * @brief gpib_srq_assert_service_req @ E539:00A7 (phys 0xE5437, 138 B, 46 insns)
 *        Atomically assert GPIB service request (SRQ) via DSY/TMS9914A
 */
uint16_t gpib_srq_assert_service_req(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)int_disable();
    dst = (uint16_t)(mem_read16(0xE539U, 0x23EU));
    seg_ds = mem_read16(0xE539U, (uint16_t)(0x23EU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0019; }
    acc = (uint16_t)dsy_ipc_rx_ring_drain();
L_0019:
    acc = (uint16_t)(acc - acc);
    dst = (uint16_t)(mem_read16(0xE539U, 0x232U));
    seg_ds = mem_read16(0xE539U, (uint16_t)(0x232U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xE539U, 0x22EU));
    seg_ds = mem_read16(0xE539U, (uint16_t)(0x22EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xE539U, 0x236U));
    seg_ds = mem_read16(0xE539U, (uint16_t)(0x236U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0x0191U));
    dst = (uint16_t)(mem_read16(0xE539U, 0x242U));
    seg_ds = mem_read16(0xE539U, (uint16_t)(0x242U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0x0024U));
    dst = (uint16_t)(mem_read16(0xE539U, 0x23AU));
    seg_ds = mem_read16(0xE539U, (uint16_t)(0x23AU + 2U));
    mem_write8(seg_ds, dst, (uint8_t)(1U));
    outb(IO_GPIB_SPMR, (uint8_t)(1U));
    dst = (uint16_t)(mem_read16(0xE539U, 0x246U));
    seg_ds = mem_read16(0xE539U, (uint16_t)(0x246U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_0062; }
    acc = (uint16_t)(0x0098U);
    goto L_0065;
L_0062:
    acc = (uint16_t)(0x0018U);
L_0065:
    outb(IO_GPIB_AUXCR, (uint8_t)(acc));
    dst = (uint16_t)(mem_read16(0xE539U, 0x23EU));
    seg_ds = mem_read16(0xE539U, (uint16_t)(0x23EU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0081; }
    acc = (uint16_t)dsy_ipc_tx_ring_flush();
L_0081:
    int_enable();
    return acc;
}

/**
 * @brief gpib_srq_update_event_mask @ E539:0131 (phys 0xE54C1, 303 B, 104 insns)
 *        Update GPIB service request event mask and assert SRQ if armed
 */
uint16_t gpib_srq_update_event_mask(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_cs = 0xE539U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    acc = (uint16_t)int_disable();
    acc = (uint16_t)gpib_srq_copy_status_block();
    dst = (uint16_t)(mem_read16(0xE539U, 0x23EU));
    seg_ds = mem_read16(0xE539U, (uint16_t)(0x23EU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0021; }
    acc = (uint16_t)dsy_ipc_rx_ring_drain();
L_0021:
    acc = (uint16_t)gpib_srq_write_status_byte();
    dst = (uint16_t)(mem_read16(0xE539U, 0x246U));
    seg_ds = mem_read16(0xE539U, (uint16_t)(0x246U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0050; }
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xE539U, 0x236U));
    seg_ds = mem_read16(0xE539U, (uint16_t)(0x236U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) == (uint16_t)(0x0190U)) { goto L_0050; }
    outb(IO_GPIB_AUXCR, (uint8_t)(0x0098U));
L_0050:
    dst = (uint16_t)(mem_read16(0xE539U, 0x23EU));
    seg_ds = mem_read16(0xE539U, (uint16_t)(0x23EU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_005F; }
    acc = (uint16_t)dsy_ipc_tx_ring_flush();
L_005F:
    int_enable();
    dst = (uint16_t)(mem_read16(0xE539U, 0x24AU));
    seg_ds = mem_read16(0xE539U, (uint16_t)(0x24AU + 2U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x10U), (uint16_t)(1U));
    dst = (uint16_t)(mem_read16(0xE539U, 0x24EU));
    seg_ds = mem_read16(0xE539U, (uint16_t)(0x24EU + 2U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x10U), (uint16_t)(1U));
    dst = (uint16_t)(mem_read16(0xE539U, 0x252U));
    seg_ds = mem_read16(0xE539U, (uint16_t)(0x252U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    dst = (uint16_t)(mem_read16(0xE539U, 0x256U));
    seg_ds = mem_read16(0xE539U, (uint16_t)(0x256U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_0096; }
    acc = (uint16_t)(1U);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(acc);
    goto L_00BE;
L_0096:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)banked_svc_helper_t(acc, 3U, slot_b, seg_ss);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)banked_svc_helper_u(acc, 8U, slot_a, seg_ss);
L_00BE:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)banked_svc_helper_v(acc, 8U, slot_a, seg_ss);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)banked_svc_helper_w(acc, 3U, slot_b, seg_ss);
    return acc;
    acc = indirect_far_call(seg_cs, mem_read16(seg_ds, (uint16_t)(src - 0x78FFU)), 0U, 0U);
    acc = (uint16_t)banked_svc_helper_x();
    mem_write8(seg_ds, (uint16_t)(base + 0x6426U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0x6426U)) + lo8(acc)));
    mem_write16(seg_ds, (uint16_t)(src - 0x571EU), (uint16_t)(mem_read16(seg_ds, (uint16_t)(src - 0x571EU)) + frame_bp));
    mem_write16(seg_ds, (uint16_t)(base + dst - 0x59DAU), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + dst - 0x59DAU)) + stk_sp));
    mem_write16(seg_ds, (uint16_t)(base + dst + 0x26U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + dst + 0x26U)) + stk_sp));
    mem_write8(seg_ds, (uint16_t)(base + dst + 0x826U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst + 0x826U)) + hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst + 0x26U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst + 0x26U)) + hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src + 0x1BU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src + 0x1BU)) + hi8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + mem_read8(seg_ds, (uint16_t)(base + src))));
    acc = (uint16_t)(mem_read16(seg_ds, 0xC426U));
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(base + src)));
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(base + src)));
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(base + src)));
    mem_write8(seg_ds, (uint16_t)(src + 0x2E26U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src + 0x2E26U)) + hi8(base)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0x26U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0x26U)) + lo8(cnt)));
    return acc;
}

/**
 * @brief err_table_binary_search @ E55F:0000 (phys 0xE55F0, 245 B, 98 insns)
 *        Search instrument error/parameter string table by code
 */
uint16_t err_table_binary_search(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    src = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(src) < (int16_t)(0x0064U)) { goto L_001C; }
    if ((int16_t)(src) > (int16_t)(0x00C7U)) { goto L_001C; }
    mem_write8(seg_ds, (uint16_t)(dst + 8U), (uint8_t)(0x21U));
    goto L_00F1;
L_001C:
    if ((int16_t)(src) < (int16_t)(0x01F4U)) { goto L_0032; }
    if ((int16_t)(src) > (int16_t)(0x0257U)) { goto L_0032; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write8(seg_ds, (uint16_t)(dst + 8U), (uint8_t)(0x25U));
    goto L_00F1;
L_0032:
    if ((int16_t)(src) < (int16_t)(0x00C8U)) { goto L_0048; }
    if ((int16_t)(src) > (int16_t)(0x012BU)) { goto L_0048; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write8(seg_ds, (uint16_t)(dst + 8U), (uint8_t)(0x22U));
    goto L_00F1;
L_0048:
    if ((int16_t)(src) < (int16_t)(0x012CU)) { goto L_005E; }
    if ((int16_t)(src) > (int16_t)(0x018FU)) { goto L_005E; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write8(seg_ds, (uint16_t)(dst + 8U), (uint8_t)(0x23U));
    goto L_00F1;
L_005E:
    if ((int16_t)(src) < (int16_t)(0x0258U)) { goto L_0073; }
    if ((int16_t)(src) > (int16_t)(0x02BBU)) { goto L_0073; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write8(seg_ds, (uint16_t)(dst + 8U), (uint8_t)(0x26U));
    goto L_00F1;
L_0073:
    acc = (uint16_t)(src);
    base = (uint16_t)(0x0086U);
    cnt = (uint16_t)(0x0014U);
L_007B:
    base = (uint16_t)(base + 1U);
    base = (uint16_t)(base + 1U);
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_007B; }
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(0xE55FU, base))) { goto L_00F1; }
    return acc;
    { uint16_t swap_tmp = cnt; cnt = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    mem_write16(seg_ss, (uint16_t)(frame_bp + dst - 0x45FFU), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + dst - 0x45FFU)) + data));
    mem_write16(seg_ss, (uint16_t)(frame_bp + dst - 0x43FFU), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + dst - 0x43FFU)) + dst));
    mem_write16(seg_ds, (uint16_t)(dst - 0x41FFU), (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst - 0x41FFU)) + dst));
    mem_write16(seg_ds, (uint16_t)(base - 0x3FFFU), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base - 0x3FFFU)) + dst));
    cnt = (uint16_t)(cnt + acc);
    data = (uint16_t)(data + acc);
    base = (uint16_t)(base + acc);
    stk_sp = (uint16_t)(stk_sp + acc);
    cnt = (uint16_t)(cnt + cnt);
    stk_sp = (uint16_t)(stk_sp + cnt);
    frame_bp = (uint16_t)(frame_bp + cnt);
    src = (uint16_t)(src + cnt);
    dst = (uint16_t)(dst + cnt);
    acc = (uint16_t)(acc + data);
    cnt = (uint16_t)(cnt + data);
    acc = (uint16_t)(acc + base);
    data = set_lo8(data, (uint8_t)(lo8(data) + hi8(cnt)));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) + hi8(acc)));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) + hi8(acc)));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) + hi8(acc)));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) + hi8(acc)));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) + hi8(acc)));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) + hi8(acc)));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) + hi8(acc)));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) + hi8(acc)));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) + hi8(acc)));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) + hi8(acc)));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) + hi8(acc)));
    data = set_lo8(data, (uint8_t)(lo8(data) + hi8(cnt)));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) + hi8(acc)));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) + hi8(acc)));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) + hi8(acc)));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) + hi8(acc)));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) + hi8(acc)));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) + hi8(acc)));
    cnt = set_hi8(cnt, (uint8_t)(hi8(cnt) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(dst + 8U), (uint8_t)(1U));
    goto L_00F1;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write8(seg_ds, (uint16_t)(dst + 8U), (uint8_t)(2U));
    goto L_00F1;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write8(seg_ds, (uint16_t)(dst + 8U), (uint8_t)(3U));
L_00F1:
    return acc;
}

/**
 * @brief err_format_code_and_text @ E55F:00F5 (phys 0xE56E5, 1708 B, 683 insns)
 *        Format instrument error code and descriptive text into buffer
 */
uint16_t err_format_code_and_text(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    bool carry_flag = false;
    double fpu_st[8] = { 0.0 };
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    base = (uint16_t)(0x0114U);
    cnt = (uint16_t)(0x00AAU);
L_0010:
    base = (uint16_t)(base + 1U);
    base = (uint16_t)(base + 1U);
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_0010; }
    if ((uint16_t)(acc) == (uint16_t)(mem_read16(0xE55FU, base))) { goto L_001C; }
    goto L_069F;
L_001C:
    return acc;
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) ^ mem_read8(seg_ds, (uint16_t)(base + src))));
    mem_write8(seg_ss, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(base + src)) + hi8(base)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + hi8(base)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + hi8(base)));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + hi8(cnt)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src - 0x6500U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src - 0x6500U)) + lo8(base)));
    mem_write8(seg_ds, (uint16_t)(src - 0x6300U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src - 0x6300U)) + lo8(base)));
    mem_write8(seg_ds, (uint16_t)(base + src - 0x5F00U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src - 0x5F00U)) + hi8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src - 0x5D00U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src - 0x5D00U)) + hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(src - 0x5900U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src - 0x5900U)) + hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src - 0x5700U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src - 0x5700U)) + hi8(cnt)));
    data = set_lo8(data, (uint8_t)(lo8(data) + lo8(cnt)));
    base = set_lo8(base, (uint8_t)(lo8(base) + lo8(cnt)));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) + lo8(cnt)));
    cnt = set_hi8(cnt, (uint8_t)(hi8(cnt) + lo8(cnt)));
    base = set_lo8(base, (uint8_t)(lo8(base) + lo8(data)));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) + lo8(data)));
    cnt = set_hi8(cnt, (uint8_t)(hi8(cnt) + lo8(data)));
    data = set_hi8(data, (uint8_t)(hi8(data) + lo8(data)));
    base = set_hi8(base, (uint8_t)(hi8(base) + lo8(data)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + lo8(base)));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) + lo8(base)));
    data = set_lo8(data, (uint8_t)(lo8(data) + lo8(base)));
    base = set_lo8(base, (uint8_t)(lo8(base) + lo8(base)));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) + lo8(base)));
    cnt = set_hi8(cnt, (uint8_t)(hi8(cnt) + lo8(base)));
    base = set_hi8(base, (uint8_t)(hi8(base) + lo8(base)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + hi8(acc)));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) + hi8(acc)));
    data = set_lo8(data, (uint8_t)(lo8(data) + hi8(acc)));
    base = set_lo8(base, (uint8_t)(lo8(base) + hi8(acc)));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) + hi8(acc)));
    cnt = set_hi8(cnt, (uint8_t)(hi8(cnt) + hi8(acc)));
    data = set_hi8(data, (uint8_t)(hi8(data) + hi8(acc)));
    base = set_hi8(base, (uint8_t)(hi8(base) + hi8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + hi8(cnt)));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) + hi8(cnt)));
    data = set_lo8(data, (uint8_t)(lo8(data) + hi8(cnt)));
    base = set_lo8(base, (uint8_t)(lo8(base) + hi8(cnt)));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) + hi8(cnt)));
    cnt = set_hi8(cnt, (uint8_t)(hi8(cnt) + hi8(cnt)));
    data = set_hi8(data, (uint8_t)(hi8(data) + hi8(cnt)));
    base = set_hi8(base, (uint8_t)(hi8(base) + hi8(cnt)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + hi8(data)));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) + hi8(data)));
    base = set_lo8(base, (uint8_t)(lo8(base) + hi8(data)));
    data = set_hi8(data, (uint8_t)(hi8(data) + hi8(data)));
    base = set_hi8(base, (uint8_t)(hi8(base) + hi8(data)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + hi8(base)));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) + hi8(base)));
    data = set_lo8(data, (uint8_t)(lo8(data) + hi8(base)));
    base = set_lo8(base, (uint8_t)(lo8(base) + hi8(base)));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) + hi8(base)));
    cnt = set_hi8(cnt, (uint8_t)(hi8(cnt) + hi8(base)));
    base = set_hi8(base, (uint8_t)(hi8(base) + hi8(base)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write16(seg_ds, (uint16_t)(base + dst), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + dst)) + acc));
    mem_write16(seg_ss, (uint16_t)(frame_bp + src), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + src)) + acc));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + acc));
    mem_write16(seg_ds, base, (uint16_t)(mem_read16(seg_ds, base) + acc));
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) + cnt));
    mem_write16(seg_ds, (uint16_t)(base + dst), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + dst)) + cnt));
    mem_write16(seg_ss, (uint16_t)(frame_bp + src), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + src)) + cnt));
    mem_write16(seg_ss, (uint16_t)(frame_bp + dst), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + dst)) + cnt));
    mem_write16(seg_ds, src, (uint16_t)(mem_read16(seg_ds, src) + cnt));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + cnt));
    mem_write16(seg_ds, 0xF01U, (uint16_t)(mem_read16(seg_ds, 0xF01U) + cnt));
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) + data));
    mem_write16(seg_ds, (uint16_t)(base + dst), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + dst)) + data));
    mem_write16(seg_ss, (uint16_t)(frame_bp + src), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + src)) + data));
    mem_write16(seg_ss, (uint16_t)(frame_bp + dst), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + dst)) + data));
    mem_write16(seg_ds, 0x1701U, (uint16_t)(mem_read16(seg_ds, 0x1701U) + data));
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) + base));
    mem_write16(seg_ds, (uint16_t)(base + dst), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + dst)) + base));
    mem_write16(seg_ss, (uint16_t)(frame_bp + src), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + src)) + base));
    mem_write16(seg_ss, (uint16_t)(frame_bp + dst), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + dst)) + base));
    mem_write16(seg_ds, src, (uint16_t)(mem_read16(seg_ds, src) + base));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + base));
    mem_write16(seg_ds, 0x1F01U, (uint16_t)(mem_read16(seg_ds, 0x1F01U) + base));
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) + stk_sp));
    mem_write16(seg_ds, (uint16_t)(base + dst), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + dst)) + stk_sp));
    mem_write16(seg_ss, (uint16_t)(frame_bp + src), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + src)) + stk_sp));
    mem_write16(seg_ss, (uint16_t)(frame_bp + dst), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + dst)) + stk_sp));
    mem_write16(seg_ds, src, (uint16_t)(mem_read16(seg_ds, src) + stk_sp));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + stk_sp));
    mem_write16(seg_ds, 0x2701U, (uint16_t)(mem_read16(seg_ds, 0x2701U) + stk_sp));
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) + frame_bp));
    mem_write16(seg_ds, (uint16_t)(base + dst), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + dst)) + frame_bp));
    mem_write16(seg_ss, (uint16_t)(frame_bp + src), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + src)) + frame_bp));
    mem_write16(seg_ss, (uint16_t)(frame_bp + dst), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + dst)) + frame_bp));
    mem_write16(seg_ds, src, (uint16_t)(mem_read16(seg_ds, src) + src));
    mem_write16(seg_ss, (uint16_t)(frame_bp + src - 0x7CFFU), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + src - 0x7CFFU)) + acc));
    mem_write16(seg_ds, (uint16_t)(src - 0x79FFU), (uint16_t)(mem_read16(seg_ds, (uint16_t)(src - 0x79FFU)) + acc));
    mem_write16(seg_ds, (uint16_t)(base - 0x76FFU), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base - 0x76FFU)) + acc));
    mem_write16(seg_ss, (uint16_t)(frame_bp + src - 0x74FFU), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + src - 0x74FFU)) + cnt));
    mem_write16(seg_ds, (uint16_t)(base + src - 0x6EFFU), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src - 0x6EFFU)) + data));
    mem_write16(seg_ss, (uint16_t)(frame_bp + dst - 0x46FFU), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + dst - 0x46FFU)) + data));
    mem_write16(seg_ss, (uint16_t)(frame_bp + src - 0x44FFU), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + src - 0x44FFU)) + dst));
    mem_write16(seg_ds, (uint16_t)(src - 0x42FFU), (uint16_t)(mem_read16(seg_ds, (uint16_t)(src - 0x42FFU)) + dst));
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0x40FFU), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp - 0x40FFU)) + dst));
    acc = (uint16_t)(acc + acc);
    cnt = (uint16_t)(cnt + acc);
    data = (uint16_t)(data + acc);
    base = (uint16_t)(base + acc);
    stk_sp = (uint16_t)(stk_sp + acc);
    cnt = (uint16_t)(cnt + cnt);
    stk_sp = (uint16_t)(stk_sp + cnt);
    frame_bp = (uint16_t)(frame_bp + cnt);
    src = (uint16_t)(src + cnt);
    dst = (uint16_t)(dst + cnt);
    acc = (uint16_t)(acc + data);
    cnt = (uint16_t)(cnt + data);
    data = (uint16_t)(data + data);
    mem_write16(seg_ds, 0x2702U, (uint16_t)(mem_read16(seg_ds, 0x2702U) + stk_sp));
    cnt = set_hi8(cnt, (uint8_t)(hi8(cnt) + mem_read8(seg_ds, (uint16_t)(base + src))));
    cnt = set_hi8(cnt, (uint8_t)(hi8(cnt) + mem_read8(seg_ds, (uint16_t)(base + dst))));
    cnt = set_hi8(cnt, (uint8_t)(hi8(cnt) + mem_read8(seg_ss, (uint16_t)(frame_bp + src))));
    cnt = set_hi8(cnt, (uint8_t)(hi8(cnt) + mem_read8(seg_ss, (uint16_t)(frame_bp + dst))));
    cnt = set_hi8(cnt, (uint8_t)(hi8(cnt) + mem_read8(seg_ds, src)));
    cnt = set_hi8(cnt, (uint8_t)(hi8(cnt) + mem_read8(seg_ds, dst)));
    cnt = set_hi8(cnt, (uint8_t)(hi8(cnt) + mem_read8(seg_ds, 0x2F02U)));
    data = set_hi8(data, (uint8_t)(hi8(data) + mem_read8(seg_ds, (uint16_t)(base + src))));
    data = set_hi8(data, (uint8_t)(hi8(data) + mem_read8(seg_ds, (uint16_t)(base + dst))));
    data = set_hi8(data, (uint8_t)(hi8(data) + mem_read8(seg_ss, (uint16_t)(frame_bp + src))));
    data = set_hi8(data, (uint8_t)(hi8(data) + mem_read8(seg_ss, (uint16_t)(frame_bp + dst))));
    data = set_hi8(data, (uint8_t)(hi8(data) + mem_read8(seg_ds, src)));
    data = set_hi8(data, (uint8_t)(hi8(data) + mem_read8(seg_ds, dst)));
    data = set_hi8(data, (uint8_t)(hi8(data) + mem_read8(seg_ds, 0x3702U)));
    base = set_hi8(base, (uint8_t)(hi8(base) + mem_read8(seg_ds, (uint16_t)(base + src))));
    base = set_hi8(base, (uint8_t)(hi8(base) + mem_read8(seg_ds, (uint16_t)(base + dst))));
    base = set_hi8(base, (uint8_t)(hi8(base) + mem_read8(seg_ss, (uint16_t)(frame_bp + src))));
    base = set_hi8(base, (uint8_t)(hi8(base) + mem_read8(seg_ss, (uint16_t)(frame_bp + dst))));
    base = set_hi8(base, (uint8_t)(hi8(base) + mem_read8(seg_ds, src)));
    base = set_hi8(base, (uint8_t)(hi8(base) + mem_read8(seg_ds, dst)));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) + mem_read8(seg_ds, (uint16_t)(dst - 0x71FEU))));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) + mem_read8(seg_ds, (uint16_t)(base - 0x6FFEU))));
    data = set_lo8(data, (uint8_t)(lo8(data) + mem_read8(seg_ds, (uint16_t)(base + dst - 0x6DFEU))));
    data = set_lo8(data, (uint8_t)(lo8(data) + mem_read8(seg_ds, (uint16_t)(dst - 0x69FEU))));
    data = set_lo8(data, (uint8_t)(lo8(data) + mem_read8(seg_ds, (uint16_t)(base - 0x67FEU))));
    base = set_lo8(base, (uint8_t)(lo8(base) + mem_read8(seg_ds, (uint16_t)(base + dst - 0x3AFEU))));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x13U));
    acc = (uint16_t)(acc + 0x056DU);
    if ((int16_t)(acc) >= 0) { goto L_0182; }
    if ((int16_t)(acc) > 0) { goto L_0184; }
    acc = (uint16_t)(acc ^ 0xBE07U);
L_0182:
    frame_bp = (uint16_t)(frame_bp + mem_read16(seg_ds, base));
L_0184:
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0xC9U));
    cnt = (uint16_t)(cnt + dst);
    data = (uint16_t)(data + frame_bp);
    base = (uint16_t)(base + base);
    stk_sp = (uint16_t)(stk_sp + cnt);
    stk_sp = (uint16_t)(stk_sp + dst);
    frame_bp = (uint16_t)(frame_bp + frame_bp);
    src = (uint16_t)(src + base);
    dst = (uint16_t)(dst + cnt);
    acc = (uint16_t)(acc + base);
    acc = (uint16_t)(acc + mem_read16(seg_ds, (uint16_t)(dst - 0x74FBU)));
    acc = (uint16_t)(acc + 0x0669U);
    mem_write16(seg_ss, (uint16_t)(frame_bp + dst), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + dst)) + 1U));
    base = (uint16_t)(base - 1U);
    acc = (uint16_t)(acc + 0x7104U);
    src = (uint16_t)(src - 1U);
    stk_sp = (uint16_t)(stk_sp + 1U);
    mem_write8(seg_ds, base, (uint8_t)(mem_read8(seg_ds, base) ^ lo8(acc)));
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_01C1; }
    return acc;
    rep_stosw_far(seg_es, &dst, acc, &cnt, false);
L_01C1:
    rep_movsw_far(seg_es, &dst, seg_ds, &src, &cnt, false);
    mem_write16(seg_ds, 0x627U, (uint16_t)(mem_read16(seg_ds, 0x627U) + 0x0603U));
    mem_write16(seg_ds, 0x5EBU, (uint16_t)(mem_read16(seg_ds, 0x5EBU) | acc));
    acc = (uint16_t)(acc + 0x05F7U);
    acc = (uint16_t)(acc + 0x05BBU);
    acc = (uint16_t)(acc + 0x2106U + (uint16_t)carry_flag);
    mem_write16(seg_ds, 0x9D05U, (uint16_t)(acc));
    acc = (uint16_t)(acc + 0x0591U);
    acc = (uint16_t)(acc - 0x5B06U);
    acc = (uint16_t)(acc + 0x0555U);
    dst = (uint16_t)(dst - 1U);
    acc = (uint16_t)(acc + 0x0543U);
    mem_write16(seg_ds, src, (uint16_t)(mem_read16(seg_ds, src) + acc + (uint16_t)carry_flag));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x1DU));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0xBDU));
    acc = (uint16_t)(acc & mem_read16(seg_ds, src));
    mem_write16(seg_ds, src, (uint16_t)(mem_read16(seg_ds, src) - acc));
    acc = (uint16_t)(acc ^ 0x3B04U);
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x41U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x47U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x4DU));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x53U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x59U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x5FU));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x65U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0xE5U));
    acc = (uint16_t)(acc + 0x04ADU);
    base = set_hi8(base, (uint8_t)(6U));
    fpu_push(fpu_st, (double)(int16_t)mem_read16(seg_ds, dst));
    return acc;
    { uint16_t swap_tmp = dst; dst = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    acc = (uint16_t)(acc + 0x04CBU);
    mem_write16(seg_ds, src, (uint16_t)(rotl16(mem_read16(seg_ds, src), (uint8_t)(1U))));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x45U));
    acc = (uint16_t)(inw(data));
    fpu_push(fpu_st, mem_read_f64(seg_ds, src));
    return acc;
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0xF5U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0xFBU));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x39U));
    acc = (uint16_t)(acc + 0x0525U);
    acc = (uint16_t)(acc - mem_read16(seg_ds, dst));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) ^ acc));
    acc = (uint16_t)(acc + 0x053DU);
    if (!carry_flag) { goto L_024A; }
    { uint16_t swap_tmp = mem_read16(seg_ds, 0x68DU); mem_write16(seg_ds, 0x68DU, (uint16_t)(acc)); acc = (uint16_t)(swap_tmp); }
    { uint16_t swap_tmp = base; base = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
L_024A:
    acc = (uint16_t)((int16_t)(mem_read16(seg_ds, src)) * (int16_t)(0x0063U));
    if (true) { goto L_025D; }
    if (true) { goto L_025F; }
L_025D:
L_025F:
    acc = (uint16_t)(acc | mem_read16(seg_ds, base));
    mem_write16(seg_ds, base, (uint16_t)(mem_read16(seg_ds, base) + acc + (uint16_t)carry_flag));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - 7U - (uint16_t)carry_flag));
    mem_write16(seg_ds, base, (uint16_t)(mem_read16(seg_ds, base) & acc));
    acc = (uint16_t)(acc - mem_read16(seg_ds, base));
    mem_write16(seg_ds, src, (uint16_t)(mem_read16(seg_ds, src) + 0xFFDBU));
    acc = (uint16_t)(acc + 0x8907U);
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x8FU));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x95U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x9BU));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0xA1U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0xA7U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x1BU));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, base)));
    acc = (uint16_t)(acc | mem_read16(seg_ds, src));
    return acc;
    dst = (uint16_t)(dst + mem_read16(seg_ss, (uint16_t)(frame_bp + 0x103U)));
    acc = (uint16_t)(acc + 0x0519U);
    cnt = (uint16_t)(cnt - 1U);
    acc = (uint16_t)(acc + 0x0633U);
    acc = (uint16_t)(acc + 0x05C7U);
    mem_write16(seg_ds, dst, (uint16_t)(rotl16(mem_read16(seg_ds, dst), (uint8_t)(0xE7U))));
    acc = sw_interrupt(0x05U, acc, base, cnt, data);
    mem_write16(seg_ds, dst, (uint16_t)(rotl16(mem_read16(seg_ds, dst), (uint8_t)(lo8(cnt)))));
    fpu_push(fpu_st, (double)mem_read_f32(seg_ds, dst));
    if ((mem_read16(seg_ds, dst)) != 0U) { goto L_02A9; }
L_02A9:
    carry_flag = true;
    mem_write16(seg_ds, 0x749U, (uint16_t)(mem_read16(seg_ds, 0x749U) + 1U));
    mem_write8(seg_ds, base, (uint8_t)(mem_read8(seg_ds, base) + 0xB9U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0xBFU));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0xB3U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x67U));
    acc = (uint16_t)(acc + 0x050DU);
    acc = (uint16_t)(acc + 0x05A9U);
    acc = (uint16_t)(acc + 0x05B5U);
    cnt = set_lo8(cnt, (uint8_t)(6U));
    src = (uint16_t)(src - src);
    goto L_06A2;
    src = (uint16_t)(1U);
    goto L_06A2;
    src = (uint16_t)(2U);
    goto L_06A2;
    src = (uint16_t)(3U);
    goto L_06A2;
    src = (uint16_t)(4U);
    goto L_06A2;
    src = (uint16_t)(5U);
    goto L_06A2;
    src = (uint16_t)(6U);
    goto L_06A2;
    src = (uint16_t)(7U);
    goto L_06A2;
    src = (uint16_t)(8U);
    goto L_06A2;
    src = (uint16_t)(9U);
    goto L_06A2;
    src = (uint16_t)(0x000AU);
    goto L_06A2;
    src = (uint16_t)(0x000BU);
    goto L_06A2;
    src = (uint16_t)(0x004EU);
    goto L_06A2;
    src = (uint16_t)(0x000CU);
    goto L_06A2;
    src = (uint16_t)(0x000DU);
    goto L_06A2;
    src = (uint16_t)(0x000EU);
    goto L_06A2;
    src = (uint16_t)(0x000FU);
    goto L_06A2;
    src = (uint16_t)(0x0011U);
    goto L_06A2;
    src = (uint16_t)(0x0012U);
    goto L_06A2;
    src = (uint16_t)(0x0013U);
    goto L_06A2;
    src = (uint16_t)(0x0017U);
    goto L_06A2;
    src = (uint16_t)(0x0018U);
    goto L_06A2;
    src = (uint16_t)(0x0019U);
    goto L_06A2;
    src = (uint16_t)(0x001AU);
    goto L_06A2;
    src = (uint16_t)(0x001BU);
    goto L_06A2;
    src = (uint16_t)(0x001CU);
    goto L_06A2;
    src = (uint16_t)(0x001DU);
    goto L_06A2;
    src = (uint16_t)(0x001EU);
    goto L_06A2;
    src = (uint16_t)(0x001FU);
    goto L_06A2;
    src = (uint16_t)(0x0022U);
    goto L_06A2;
    src = (uint16_t)(0x0023U);
    goto L_06A2;
    src = (uint16_t)(0x0024U);
    goto L_06A2;
    src = (uint16_t)(0x0025U);
    goto L_06A2;
    src = (uint16_t)(0x0026U);
    goto L_06A2;
    src = (uint16_t)(0x0028U);
    goto L_06A2;
    src = (uint16_t)(0x0029U);
    goto L_06A2;
    src = (uint16_t)(0x002AU);
    goto L_06A2;
    src = (uint16_t)(0x002BU);
    goto L_06A2;
    src = (uint16_t)(0x002CU);
    goto L_06A2;
    src = (uint16_t)(0x002DU);
    goto L_06A2;
    src = (uint16_t)(0x0032U);
    goto L_06A2;
    src = (uint16_t)(0x0036U);
    goto L_06A2;
    src = (uint16_t)(0x003BU);
    goto L_06A2;
    src = (uint16_t)(0x003CU);
    goto L_06A2;
    src = (uint16_t)(0x003DU);
    goto L_06A2;
    src = (uint16_t)(0x0038U);
    goto L_06A2;
    src = (uint16_t)(0x0039U);
    goto L_06A2;
    src = (uint16_t)(0x003AU);
    goto L_06A2;
    src = (uint16_t)(0x0040U);
    goto L_06A2;
    src = (uint16_t)(0x0041U);
    goto L_06A2;
    src = (uint16_t)(0x0042U);
    goto L_06A2;
    src = (uint16_t)(0x0043U);
    goto L_06A2;
    src = (uint16_t)(0x0044U);
    goto L_06A2;
    src = (uint16_t)(0x0046U);
    goto L_06A2;
    src = (uint16_t)(0x0048U);
    goto L_06A2;
    src = (uint16_t)(0x004DU);
    goto L_06A2;
    src = (uint16_t)(0x004CU);
    goto L_06A2;
    src = (uint16_t)(0x004AU);
    goto L_06A2;
    src = (uint16_t)(0x004FU);
    goto L_06A2;
    src = (uint16_t)(0x0050U);
    goto L_06A2;
    src = (uint16_t)(0x0051U);
    goto L_06A2;
    src = (uint16_t)(0x0052U);
    goto L_06A2;
    src = (uint16_t)(0x0053U);
    goto L_06A2;
    src = (uint16_t)(0x0054U);
    goto L_06A2;
    src = (uint16_t)(0x0055U);
    goto L_06A2;
    src = (uint16_t)(0x0056U);
    goto L_06A2;
    src = (uint16_t)(0x0057U);
    goto L_06A2;
    src = (uint16_t)(0x005BU);
    goto L_06A2;
    src = (uint16_t)(0x0059U);
    goto L_06A2;
    src = (uint16_t)(0x005AU);
    goto L_06A2;
    src = (uint16_t)(0x0061U);
    goto L_06A2;
    src = (uint16_t)(0x0031U);
    goto L_06A2;
    src = (uint16_t)(0x006BU);
    goto L_06A2;
    src = (uint16_t)(0x006CU);
    goto L_06A2;
    src = (uint16_t)(0x006DU);
    goto L_06A2;
    src = (uint16_t)(0x0072U);
    goto L_06A2;
    src = (uint16_t)(0x0073U);
    goto L_06A2;
    src = (uint16_t)(0x0074U);
    goto L_06A2;
    src = (uint16_t)(0x0075U);
    goto L_06A2;
    src = (uint16_t)(0x0078U);
    goto L_06A2;
    src = (uint16_t)(0x007AU);
    goto L_06A2;
    src = (uint16_t)(0x0076U);
    goto L_06A2;
    src = (uint16_t)(0x007BU);
    goto L_06A2;
    src = (uint16_t)(0x007CU);
    goto L_06A2;
    src = (uint16_t)(0x007DU);
    goto L_06A2;
    src = (uint16_t)(0x0010U);
    goto L_06A2;
    src = (uint16_t)(0x0014U);
    goto L_06A2;
    src = (uint16_t)(0x0015U);
    goto L_06A2;
    src = (uint16_t)(0x0016U);
    goto L_06A2;
    src = (uint16_t)(0x002EU);
    goto L_06A2;
    src = (uint16_t)(0x002FU);
    goto L_06A2;
    src = (uint16_t)(0x0021U);
    goto L_06A2;
    src = (uint16_t)(0x0030U);
    goto L_06A2;
    src = (uint16_t)(0x0033U);
    goto L_06A2;
    src = (uint16_t)(0x0034U);
    goto L_06A2;
    src = (uint16_t)(0x0035U);
    goto L_06A2;
    src = (uint16_t)(0x0037U);
    goto L_06A2;
    src = (uint16_t)(0x003EU);
    goto L_06A2;
    src = (uint16_t)(0x003FU);
    goto L_06A2;
    src = (uint16_t)(0x0045U);
    goto L_06A2;
    src = (uint16_t)(0x0047U);
    goto L_06A2;
    src = (uint16_t)(0x0049U);
    goto L_06A2;
    src = (uint16_t)(0x004BU);
    goto L_06A2;
    src = (uint16_t)(0x0058U);
    goto L_06A2;
    src = (uint16_t)(0x005CU);
    goto L_06A2;
    src = (uint16_t)(0x005DU);
    goto L_06A2;
    src = (uint16_t)(0x005EU);
    goto L_06A2;
    src = (uint16_t)(0x005FU);
    goto L_06A2;
    src = (uint16_t)(0x0060U);
    goto L_06A2;
    src = (uint16_t)(0x0062U);
    goto L_06A2;
    src = (uint16_t)(0x0063U);
    goto L_06A2;
    src = (uint16_t)(0x0064U);
    goto L_06A2;
    src = (uint16_t)(0x0066U);
    goto L_06A2;
    src = (uint16_t)(0x0067U);
    goto L_06A2;
    src = (uint16_t)(0x0068U);
    goto L_06A2;
    src = (uint16_t)(0x006EU);
    goto L_06A2;
    src = (uint16_t)(0x006FU);
    goto L_06A2;
    src = (uint16_t)(0x0070U);
    goto L_06A2;
    src = (uint16_t)(0x0069U);
    goto L_06A2;
    src = (uint16_t)(0x0077U);
    goto L_06A2;
    src = (uint16_t)(0x007EU);
    goto L_06A2;
    src = (uint16_t)(0x0080U);
    goto L_06A2;
    src = (uint16_t)(0x0081U);
    goto L_06A2;
    src = (uint16_t)(0x0082U);
    goto L_06A2;
    src = (uint16_t)(0x0083U);
    goto L_06A2;
    src = (uint16_t)(0x0085U);
    goto L_06A2;
    src = (uint16_t)(0x007FU);
    goto L_06A2;
    src = (uint16_t)(0x0084U);
    goto L_06A2;
    src = (uint16_t)(0x0086U);
    goto L_06A2;
    src = (uint16_t)(0x0087U);
    goto L_06A2;
    src = (uint16_t)(0x0071U);
    goto L_06A2;
    src = (uint16_t)(0x0088U);
    goto L_06A2;
    src = (uint16_t)(0x0089U);
    goto L_06A2;
    src = (uint16_t)(0x008AU);
    goto L_06A2;
    src = (uint16_t)(0x008BU);
    goto L_06A2;
    src = (uint16_t)(0x008DU);
    goto L_06A2;
    src = (uint16_t)(0x008EU);
    goto L_06A2;
    src = (uint16_t)(0x008FU);
    goto L_06A2;
    src = (uint16_t)(0x0090U);
    goto L_06A2;
    src = (uint16_t)(0x0091U);
    goto L_06A2;
    src = (uint16_t)(0x008CU);
    goto L_06A2;
    src = (uint16_t)(0x0092U);
    goto L_06A2;
    src = (uint16_t)(0x0093U);
    goto L_06A2;
    src = (uint16_t)(0x0094U);
    goto L_06A2;
    src = (uint16_t)(0x0095U);
    goto L_06A2;
    src = (uint16_t)(0x0096U);
    goto L_06A2;
    src = (uint16_t)(0x0097U);
    goto L_06A2;
    src = (uint16_t)(0x0098U);
    goto L_06A2;
    src = (uint16_t)(0x0099U);
    goto L_06A2;
    src = (uint16_t)(0x009AU);
    goto L_06A2;
    src = (uint16_t)(0x009BU);
    goto L_06A2;
    src = (uint16_t)(0x009CU);
    goto L_06A2;
    src = (uint16_t)(0x009DU);
    goto L_06A2;
    src = (uint16_t)(0x009EU);
    goto L_06A2;
    src = (uint16_t)(0x009FU);
    goto L_06A2;
    src = (uint16_t)(0x00A0U);
    goto L_06A2;
    src = (uint16_t)(0x00A1U);
    goto L_06A2;
    src = (uint16_t)(0x00A2U);
    goto L_06A2;
    src = (uint16_t)(0x00A3U);
    goto L_06A2;
    src = (uint16_t)(0x00A4U);
    goto L_06A2;
    src = (uint16_t)(0x00A5U);
    goto L_06A2;
    src = (uint16_t)(0x00A6U);
    goto L_06A2;
    src = (uint16_t)(0x00A7U);
    goto L_06A2;
    src = (uint16_t)(0x00A8U);
    goto L_06A2;
    src = (uint16_t)(0x00A9U);
    goto L_06A2;
    src = (uint16_t)(0x00AAU);
    goto L_06A2;
    src = (uint16_t)(0x00ABU);
    goto L_06A2;
    src = (uint16_t)(0x00ACU);
    goto L_06A2;
L_069F:
    src = (uint16_t)(0x006AU);
L_06A2:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(src));
    return acc;
}

/**
 * @brief err_build_event_report @ E55F:07A1 (phys 0xE5D91, 978 B, 138 insns)
 *        Build complete Tektronix 11801 event/error report string
 */
uint16_t err_build_event_report(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e, uint16_t arg_f)
{
    (void)arg_c;
    (void)arg_e;
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_cs = 0xE55FU;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    (void)slot_a;
    (void)slot_c;
    (void)slot_d;
    (void)slot_e;
    (void)slot_f;
    dst = (uint16_t)(arg_d);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U))) != (uint16_t)(0U)) { goto L_001E; }
    acc = (uint16_t)err_format_code_and_text(dst);
L_001E:
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    slot_f = (uint16_t)(acc);
    slot_e = (uint16_t)(data);
    src = (uint16_t)(arg_d);
    seg_ds = seg_ds;
    dst = (uint16_t)(mem_read16(seg_ds, (uint16_t)(src + 2U)));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xE55FU, 0xD1AU));
    seg_ds = (uint16_t)(mem_read16(0xE55FU, 0xD1CU));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
L_0049:
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0x84U), (uint16_t)(acc));
    if ((acc) != 0U) { goto L_005D; }
    return acc;
L_005D:
    if ((uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp - 0x84U))) == (uint16_t)(0x0025U)) { goto L_006E; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    arg_a = (uint16_t)(arg_a + 1U);
L_006A:
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    goto L_0049;
L_006E:
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    base = (uint16_t)(0x082CU);
    cnt = (uint16_t)(7U);
L_007D:
    base = (uint16_t)(base + 1U);
    base = (uint16_t)(base + 1U);
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_007D; }
    if ((uint16_t)(acc) == (uint16_t)(mem_read16(0xE55FU, base))) { goto L_0089; }
    return acc;
L_0089:
    return acc;
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc)));
    data = (uint16_t)(data + 1U);
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + lo8(data)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + hi8(acc)));
    if ((mem_read8(seg_ss, (uint16_t)(frame_bp + src))) == 0U) { goto L_009B; }
L_009B:
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) | mem_read8(seg_ss, (uint16_t)(frame_bp + src + 8U))));
    dst = (uint16_t)(dst | data);
    base = (uint16_t)(base | data);
    base = set_lo8(base, (uint8_t)(lo8(base) | hi8(data)));
    mem_write8(seg_ds, (uint16_t)(dst + 10U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 10U)) | hi8(cnt)));
    dst = (uint16_t)(arg_d);
    seg_ds = seg_ds;
    if ((int16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U))) >= (int16_t)(0U)) { goto L_00CF; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    arg_a = (uint16_t)(arg_a + 1U);
    acc = (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp - 0x84U)));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    dst = (uint16_t)(arg_a);
    arg_a = (uint16_t)(arg_a + 1U);
    src = (uint16_t)(slot_b);
    seg_es = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_es, src)));
    goto L_006A;
L_00CF:
    if ((uint16_t)(arg_f) != (uint16_t)(0U)) { goto L_00EB; }
    src = (uint16_t)(arg_d);
    seg_ds = seg_ds;
    dst = (uint16_t)(mem_read16(seg_ds, (uint16_t)(src + 4U)));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xE55FU, 0xD1EU));
    seg_ds = (uint16_t)(mem_read16(0xE55FU, 0xD20U));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    goto L_0100;
L_00EB:
    src = (uint16_t)(arg_d);
    seg_ds = seg_ds;
    dst = (uint16_t)(mem_read16(seg_ds, (uint16_t)(src + 4U)));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xE55FU, 0xD1EU));
    seg_ds = (uint16_t)(mem_read16(0xE55FU, 0xD20U));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 1U))));
L_0100:
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xE55FU, 0xD22U));
    seg_ds = (uint16_t)(mem_read16(0xE55FU, 0xD24U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
L_011D:
    acc = (uint16_t)err_append_param_label(arg_a, arg_b, acc, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    arg_a = (uint16_t)(arg_a + acc);
    goto L_0049;
    dst = (uint16_t)(arg_d);
    seg_ds = seg_ds;
    acc = (uint16_t)sprintf_ret_buf((uint16_t)(frame_bp - 0x82U), seg_ss, 0x0D77U, seg_cs, mem_read16(seg_ds, (uint16_t)(dst + 6U)));
    acc = (uint16_t)((uint16_t)(frame_bp - 0x82U));
    goto L_011D;
    dst = (uint16_t)(arg_d);
    seg_ds = seg_ds;
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 9U))));
    base = (uint16_t)(0x090EU);
    cnt = (uint16_t)(5U);
L_015F:
    base = (uint16_t)(base + 1U);
    base = (uint16_t)(base + 1U);
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_015F; }
    if ((uint16_t)(acc) == (uint16_t)(mem_read16(0xE55FU, base))) { goto L_016B; }
    goto L_0049;
L_016B:
    return acc;
}

/**
 * @brief err_lookup_event_entry @ E55F:0B73 (phys 0xE6163, 97 B, 37 insns)
 *        Look up event descriptor entry by normalized error code
 */
uint16_t err_lookup_event_entry(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d)
{
    (void)arg_b;
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 8U))) != (uint8_t)(0U)) { goto L_001D; }
    acc = (uint16_t)err_table_binary_search(dst);
L_001D:
    slot_b = (uint16_t)(0U);
    acc = (uint16_t)err_classify_event_severity(arg_a);
    slot_a = (uint16_t)(acc);
    if ((uint16_t)(slot_a) == (uint16_t)(0xFFFFU)) { goto L_0049; }
    dst = (uint16_t)(slot_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + arg_c);
    seg_ds = (uint16_t)(arg_d);
    goto L_0051;
L_0049:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
L_0051:
    if (true) { goto L_0058; }
    slot_b = (uint16_t)(1U);
L_0058:
    acc = (uint16_t)(slot_b);
    return acc;
}

/**
 * @brief err_classify_event_severity @ E55F:0BD4 (phys 0xE61C4, 143 B, 59 insns)
 *        Classify instrument event code severity and category
 */
uint16_t err_classify_event_severity(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    slot_a = (uint16_t)(0xFFFFU);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 8U))));
    base = (uint16_t)(0x0BF7U);
    cnt = (uint16_t)(7U);
L_0018:
    base = (uint16_t)(base + 1U);
    base = (uint16_t)(base + 1U);
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_0018; }
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(0xE55FU, base))) { goto L_0086; }
    return acc;
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + mem_read8(seg_ds, (uint16_t)(base + src))));
    acc = (uint16_t)(acc + mem_read16(seg_ds, (uint16_t)(base + src)));
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) & acc));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) & mem_read8(seg_ds, (uint16_t)(base + src))));
    acc = (uint16_t)(acc & mem_read16(seg_ds, (uint16_t)(base + src)));
    acc = (uint16_t)(acc & 0x2600U);
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + hi8(base)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | 0x3FU));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | 0x15U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | 0x1CU));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | 0x23U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | 0x2AU));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | 0x31U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | 0xC7U));
    src = (uint16_t)(src + 1U);
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + 1U));
    base = set_lo8(base, (uint8_t)(lo8(base) + hi8(cnt)));
    mem_write16(seg_ds, (uint16_t)(frame_bp - 2U), (uint16_t)(2U));
    goto L_0086;
    slot_a = (uint16_t)(5U);
    goto L_0086;
    slot_a = (uint16_t)(3U);
    goto L_0086;
    slot_a = (uint16_t)(6U);
    goto L_0086;
    slot_a = (uint16_t)(7U);
    goto L_0086;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) == (uint16_t)(0x0193U)) { goto L_0081; }
    if ((uint16_t)(acc) != (uint16_t)(0x01C9U)) { goto L_0086; }
    slot_a = (uint16_t)(4U);
    goto L_0086;
L_0081:
    slot_a = (uint16_t)(8U);
L_0086:
    acc = (uint16_t)(slot_a);
    return acc;
}

/**
 * @brief err_enqueue_and_signal_srq @ E55F:0C63 (phys 0xE6253, 132 B, 46 insns)
 *        Enqueue formatted error event and signal GPIB SRQ if enabled
 */
uint16_t err_enqueue_and_signal_srq(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    acc = (uint16_t)err_lookup_event_entry(mem_read16(0xE55FU, 0xD2CU), mem_read16(0xE55FU, 0xD2EU), mem_read16(0xE55FU, 0xD30U), mem_read16(0xE55FU, 0xD32U));
    src = (uint16_t)(acc);
    if ((uint16_t)(arg_a) == (uint16_t)(0U)) { goto L_002D; }
    if ((src) != 0U) { goto L_0080; }
L_002D:
    vrtx_lock();
    acc = (uint16_t)gpib_proto_lock_channel();
    if ((src) != 0U) { goto L_0040; }
    acc = (uint16_t)event_queue_append_entry();
L_0040:
    dst = (uint16_t)(mem_read16(0xE55FU, 0xD34U));
    seg_ds = mem_read16(0xE55FU, (uint16_t)(0xD34U + 2U));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    outb(IO_GPIB_SPMR, (uint8_t)(acc));
    dst = (uint16_t)(mem_read16(0xE55FU, 0xD2CU));
    seg_ds = mem_read16(0xE55FU, (uint16_t)(0xD2CU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) == (uint16_t)(0x0190U)) { goto L_0066; }
    acc = (uint16_t)(0x0098U);
    goto L_0069;
L_0066:
    acc = (uint16_t)(0x0018U);
L_0069:
    outb(IO_GPIB_AUXCR, (uint8_t)(acc));
    acc = (uint16_t)gpib_proto_start_tx();
    vrtx_unlock();
L_0080:
    return acc;
}

/**
 * @brief err_append_param_label @ E55F:0CE7 (phys 0xE62D7, 201 B, 88 insns)
 *        Append parameter label text to formatted error report
 */
uint16_t err_append_param_label(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e, uint16_t arg_f, uint16_t arg_g, uint16_t arg_h, uint16_t arg_i, uint16_t arg_j, uint16_t arg_k, uint16_t arg_l, uint16_t arg_m, uint16_t arg_n, uint16_t arg_o)
{
    (void)arg_b;
    (void)arg_d;
    (void)arg_e;
    (void)arg_f;
    (void)arg_g;
    (void)arg_h;
    (void)arg_i;
    (void)arg_j;
    (void)arg_k;
    (void)arg_l;
    (void)arg_m;
    (void)arg_n;
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    bool carry_flag = false;
    slot_a = (uint16_t)(0U);
L_000B:
    dst = (uint16_t)(arg_c);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, dst)) == (uint8_t)(0U)) { goto L_0029; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    arg_a = (uint16_t)(arg_a + 1U);
    src = (uint16_t)(arg_c);
    seg_es = seg_ds;
    arg_c = (uint16_t)(arg_c + 1U);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_es, src)));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    slot_a = (uint16_t)(slot_a + 1U);
    goto L_000B;
L_0029:
    acc = (uint16_t)(slot_a);
    return acc;
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) + 1U));
    mem_write8(seg_ds, (uint16_t)(base + src - 0x1DU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src - 0x1DU)) + lo8(base)));
    if ((int8_t)(mem_read8(seg_ds, (uint16_t)(base + src - 0x1DU))) < 0) { goto L_003A; }
    carry_flag = false;
L_003A:
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_003C; }
L_003C:
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + hi8(base)));
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_007C; }
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + hi8(cnt)));
    base = set_lo8(base, (uint8_t)(lo8(base) + lo8(arg_o)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    acc = (uint16_t)(mem_read16(seg_ds, 0xC626U));
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(base + src)));
    mem_write8(seg_ds, (uint16_t)(base + dst + 0x5026U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst + 0x5026U)) + hi8(acc)));
    acc = (uint16_t)(acc | 0xE55FU);
    acc = (uint16_t)(acc | 0xE55FU);
    acc = (uint16_t)(acc | 0xE55FU);
    acc = (uint16_t)(acc | 0xE55FU);
    cnt = (uint16_t)((int16_t)(mem_read16(seg_ds, dst)) * (int16_t)(0x005FU));
    acc = (uint16_t)(inw(0x0071U));
    acc = (uint16_t)(acc | 0xE55FU);
    frame_bp = (uint16_t)(frame_bp - 1U);
    cnt = (uint16_t)(cnt + 1U);
    cnt = (uint16_t)(cnt - 1U);
    src = (uint16_t)(src - 1U);
    src = (uint16_t)(src + 1U);
    cnt = (uint16_t)(cnt + 1U);
    frame_bp = (uint16_t)(frame_bp - 1U);
    frame_bp = (uint16_t)(frame_bp + 1U);
    mem_write8(seg_ds, (uint16_t)(dst + 0x43U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 0x43U)) + lo8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) & lo8(acc)));
    src = (uint16_t)(src - 1U);
L_007C:
    mem_write8(seg_ds, (uint16_t)(dst + 0x43U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 0x43U)) + lo8(cnt)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) & lo8(acc)));
    frame_bp = (uint16_t)(frame_bp - 1U);
    base = (uint16_t)(base + 1U);
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) & lo8(acc)));
    frame_bp = (uint16_t)(frame_bp - 1U);
    base = (uint16_t)(base + 1U);
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) & lo8(acc)));
    acc = (uint16_t)(acc & 0x0064U);
    acc = (uint16_t)(acc & 0x2064U);
    frame_bp = (uint16_t)((int16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + 0x75U))) * (int16_t)(0x6574U));
    if (!carry_flag) { goto L_00A0; }
L_00A0:
    mem_write8(seg_ds, (uint16_t)(base + dst + 0x6EU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst + 0x6EU)) & hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) & lo8(acc)));
    mem_write8(seg_ds, dst, (uint8_t)(mem_read8(seg_ds, dst) + hi8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0x65U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0x65U)) & hi8(data)));
    if (!carry_flag) { goto L_00B2; }
L_00B2:
    acc = (uint16_t)(acc & 0x0064U);
    acc = (uint16_t)(acc & 0x3430U);
    base = set_hi8(base, (uint8_t)(hi8(base) + hi8(base)));
    return acc;
}

/**
 * @brief report_instrument_error @ E63A:0000 (phys 0xE63A0, 288 B, 101 insns)
 *        Normalize & enqueue Tektronix 11801 event/error code (4000->0xCD, 5000->0x226)
 */
uint16_t report_instrument_error(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    (void)data;
    if ((int16_t)(arg_a) < (int16_t)(0x0FA0U)) { goto L_0026; }
    if ((int16_t)(arg_a) >= (int16_t)(0x1388U)) { goto L_0026; }
    acc = (uint16_t)(arg_a);
    acc = (uint16_t)(acc - 0x0FA0U);
    slot_d = (uint16_t)(acc);
    slot_f = (uint16_t)(0x00CDU);
    goto L_0043;
L_0026:
    if ((int16_t)(arg_a) < (int16_t)(0x1388U)) { goto L_003D; }
    acc = (uint16_t)(arg_a);
    acc = (uint16_t)(acc - 0x1388U);
    slot_d = (uint16_t)(acc);
    slot_f = (uint16_t)(0x0226U);
    goto L_0043;
L_003D:
    acc = (uint16_t)(arg_a);
    slot_f = (uint16_t)(acc);
L_0043:
    if ((int16_t)(arg_b) < (int16_t)(0U)) { goto L_006A; }
    if ((uint16_t)(arg_b) == (uint16_t)(0U)) { goto L_006A; }
    if ((uint16_t)(arg_a) == (uint16_t)(0x0226U)) { goto L_005D; }
    if ((uint16_t)(arg_a) != (uint16_t)(0x00CDU)) { goto L_006A; }
L_005D:
    slot_e = (uint16_t)(0U);
    acc = (uint16_t)(arg_b);
    slot_d = (uint16_t)(acc);
    goto L_0070;
L_006A:
    acc = (uint16_t)(arg_b);
    slot_e = (uint16_t)(acc);
L_0070:
    acc = (uint16_t)(arg_c);
    slot_b = set_lo8(slot_b, (uint8_t)(lo8(acc)));
    acc = (uint16_t)(arg_d);
    slot_c = (uint16_t)(acc);
    acc = (uint16_t)(arg_e);
    slot_a = set_lo8(slot_a, (uint8_t)(lo8(acc)));
    if ((int16_t)(slot_f) < (int16_t)(0x00C8U)) { goto L_0090; }
    if ((int16_t)(slot_f) <= (int16_t)(0x012BU)) { goto L_00B7; }
L_0090:
    if ((int16_t)(slot_f) < (int16_t)(0x01F4U)) { goto L_009E; }
    if ((int16_t)(slot_f) <= (int16_t)(0x0257U)) { goto L_00B7; }
L_009E:
    if ((int16_t)(slot_f) < (int16_t)(0x0064U)) { goto L_00AB; }
    if ((int16_t)(slot_f) <= (int16_t)(0x00C7U)) { goto L_00B7; }
L_00AB:
    if ((int16_t)(slot_f) < (int16_t)(0U)) { goto L_00EB; }
    if ((int16_t)(slot_f) > (int16_t)(0x0063U)) { goto L_00EB; }
L_00B7:
    dst = (uint16_t)(mem_read16(0xE63AU, 0x114U));
    seg_ds = mem_read16(0xE63AU, (uint16_t)(0x114U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(acc) >= (int16_t)(6U)) { goto L_010D; }
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE63AU, 0x11CU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)(acc + mem_read16(0xE63AU, 0x118U));
    memcpy_far_ds(acc, mem_read16(0xE63AU, 0x11AU), slot_f);
    goto L_010D;
L_00EB:
    acc = set_lo8(acc, (uint8_t)(lo8(slot_a)));
    acc = set_lo8(acc, (uint8_t)(lo8(slot_b)));
    acc = (uint16_t)event_queue_record_error(slot_f, slot_e, acc, slot_c, acc, slot_d, 0xF000U);
L_010D:
    return acc;
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0x26U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0x26U)) + lo8(cnt)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0x26U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0x26U)) + lo8(cnt)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | mem_read8(seg_ds, (uint16_t)(base + src))));
    return acc;
}

/**
 * @brief acq_init_signal_queue @ E64C:0000 (phys 0xE64C0, 35 B, 16 insns)
 *        Create Task 05 real-time acquisition signal queue
 */
uint16_t acq_init_signal_queue(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    dst = (uint16_t)(mem_read16(0xE64CU, 0x220U));
    seg_ds = mem_read16(0xE64CU, (uint16_t)(0x220U + 2U));
    acc = (uint16_t)ipc_create_signal_queue(0x0013U, mem_read16(seg_ds, dst));
    dst = (uint16_t)(mem_read16(0xE64CU, 0x21CU));
    seg_ds = mem_read16(0xE64CU, (uint16_t)(0x21CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    return acc;
}

/**
 * @brief acq_init_msg_queue @ E64C:0023 (phys 0xE64E3, 36 B, 18 insns)
 *        Create Task 05 real-time acquisition message queue
 */
uint16_t acq_init_msg_queue(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)ipc_create_msg_queue(0x0014U, 2U, 0x0080U);
    dst = (uint16_t)(mem_read16(0xE64CU, 0x224U));
    seg_ds = mem_read16(0xE64CU, (uint16_t)(0x224U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    return acc;
}

/**
 * @brief task05_realtime_acq @ E64C:0047 (phys 0xE6507, 553 B, 190 insns)
 *        VRTX Task 5 (prio 2, Bank 1, FPU): Highest-priority acquisition/real-time task
 */
uint16_t task05_realtime_acq(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e, uint16_t arg_f, uint16_t arg_g, uint16_t arg_h)
{
    (void)arg_a;
    (void)arg_b;
    (void)arg_c;
    (void)arg_d;
    (void)arg_e;
    (void)arg_f;
    (void)arg_g;
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    bool carry_flag = false;
    double fpu_st[8] = { 0.0 };
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    slot_d = (uint16_t)(acc);
    acc = (uint16_t)bank0_hardcopy_acq_hook();
    acc = (uint16_t)switch_rom_bank(slot_d);
    acc = (uint16_t)wca_notify_buffer_ready();
    acc = (uint16_t)banked_svc_helper_y();
    slot_e = (uint16_t)(0xEA60U);
    dst = (uint16_t)(mem_read16(0xE64CU, 0x228U));
    seg_ds = mem_read16(0xE64CU, (uint16_t)(0x228U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(2U));
    acc = (uint16_t)bank1_acq_realtime_step();
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_0070; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)banked_svc_helper_z(mem_read16(0xE64CU, 0x22CU), mem_read16(0xE64CU, 0x22EU), acc, acc);
    acc = (uint16_t)banked_svc_helper_aa(mem_read16(0xE64CU, 0x230U), mem_read16(0xE64CU, 0x232U));
L_0070:
    acc = (uint16_t)banked_svc_helper_ab();
    dst = (uint16_t)(mem_read16(0xE64CU, 0x234U));
    seg_ds = mem_read16(0xE64CU, (uint16_t)(0x234U + 2U));
    mem_write8(seg_ds, dst, (uint8_t)(0U));
    dst = (uint16_t)(mem_read16(0xE64CU, 0x238U));
    seg_ds = mem_read16(0xE64CU, (uint16_t)(0x238U + 2U));
    mem_write8(seg_ds, dst, (uint8_t)(0U));
    acc = (uint16_t)banked_svc_helper_ac();
    src = (uint16_t)(src - src);
L_008C:
    if ((int16_t)(src) >= (int16_t)(0x0088U)) { goto L_00BB; }
    dst = (uint16_t)(src);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xE64CU, 0x23CU));
    seg_ds = (uint16_t)(mem_read16(0xE64CU, 0x23EU));
    acc = (uint16_t)(src);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE64CU, 0x244U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    base = (uint16_t)(acc);
    base = (uint16_t)(base + mem_read16(0xE64CU, 0x240U));
    seg_es = (uint16_t)(mem_read16(0xE64CU, 0x242U));
    acc = (uint16_t)(mem_read16(seg_es, base));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    src = (uint16_t)(src + 1U);
    goto L_008C;
L_00BB:
    dst = (uint16_t)(mem_read16(0xE64CU, 0x246U));
    seg_ds = mem_read16(0xE64CU, (uint16_t)(0x246U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    acc = (uint16_t)vrtx_tpriority(0x00FAU, 0U);
L_00D7:
    base = (uint16_t)(mem_read16(0xE64CU, 0x220U));
    seg_es = mem_read16(0xE64CU, (uint16_t)(0x220U + 2U));
    dst = (uint16_t)(mem_read16(0xE64CU, 0x228U));
    seg_ds = mem_read16(0xE64CU, (uint16_t)(0x228U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(acc) >= (int16_t)(mem_read16(seg_es, base))) { goto L_0109; }
    dst = (uint16_t)(mem_read16(0xE64CU, 0x246U));
    seg_ds = mem_read16(0xE64CU, (uint16_t)(0x246U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    acc = (uint16_t)(acc - slot_b);
    data = (uint16_t)(data - slot_a - (uint16_t)carry_flag);
    base = (uint16_t)(acc);
    cnt = (uint16_t)(data);
    if ((uint16_t)(cnt) != 0U) { goto L_0109; }
    if (false) { goto L_00D7; }
    if ((uint16_t)(base) <= (uint16_t)(0x1F40U)) { goto L_00D7; }
L_0109:
    acc = (uint16_t)vrtx_tpriority(2U, 0U);
    src = (uint16_t)(src - src);
L_0117:
    dst = (uint16_t)(mem_read16(0xE64CU, 0x220U));
    seg_ds = mem_read16(0xE64CU, (uint16_t)(0x220U + 2U));
    if ((int16_t)(src) >= (int16_t)(mem_read16(seg_ds, dst))) { goto L_0132; }
    dst = (uint16_t)(mem_read16(0xE64CU, 0x21CU));
    seg_ds = mem_read16(0xE64CU, (uint16_t)(0x21CU + 2U));
    vrtx_qsignal(mem_read16(seg_ds, dst));
    src = (uint16_t)(src + 1U);
    goto L_0117;
L_0132:
    dst = (uint16_t)(mem_read16(0xE64CU, 0x24EU));
    seg_ds = mem_read16(0xE64CU, (uint16_t)(0x24EU + 2U));
    acc = (uint16_t)crt_udiv32(mem_read16(seg_ds, dst), mem_read16(seg_ds, (uint16_t)(dst + 2U)), 0x27C0U, 9U);
    dst = (uint16_t)(mem_read16(0xE64CU, 0x24AU));
    seg_ds = mem_read16(0xE64CU, (uint16_t)(0x24AU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)) + data + (uint16_t)carry_flag));
    fpu_push(fpu_st, (double)mem_read_f32(seg_ds, dst));
    dst = (uint16_t)(mem_read16(0xE64CU, 0x252U));
    seg_ds = mem_read16(0xE64CU, (uint16_t)(0x252U + 2U));
    mem_write_f32(seg_ds, dst, (float)(fpu_pop(fpu_st)));
    fpu_push(fpu_st, mem_read_f64(0xE64CU, 0x256U));
    fpu_st[0] = (double)mem_read_f32(seg_ds, dst) / fpu_st[0];
    mem_write_f32(seg_ds, dst, (float)(fpu_pop(fpu_st)));
    acc = (uint16_t)vrtx_tpriority(0x000FU, 0U);
    slot_c = (uint16_t)(1U);
L_017E:
    src = (uint16_t)(src - src);
L_0180:
    vrtx_delay_ms(slot_e);
    src = (uint16_t)(src + 1U);
    if ((uint16_t)(src) != (uint16_t)(0x000AU)) { goto L_0180; }
    dst = (uint16_t)(mem_read16(0xE64CU, 0x24AU));
    seg_ds = mem_read16(0xE64CU, (uint16_t)(0x24AU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)) + 0U + (uint16_t)carry_flag));
    fpu_push(fpu_st, (double)mem_read_f32(seg_ds, dst));
    dst = (uint16_t)(mem_read16(0xE64CU, 0x252U));
    seg_ds = mem_read16(0xE64CU, (uint16_t)(0x252U + 2U));
    mem_write_f32(seg_ds, dst, (float)(fpu_pop(fpu_st)));
    fpu_push(fpu_st, mem_read_f64(0xE64CU, 0x256U));
    fpu_st[0] = (double)mem_read_f32(seg_ds, dst) / fpu_st[0];
    mem_write_f32(seg_ds, dst, (float)(fpu_pop(fpu_st)));
    acc = (uint16_t)bank1_param_db_set(0x0017U, 3U, 0x002EU, slot_c, seg_ss);
    goto L_017E;
    return acc;
    mem_write16(seg_ds, src, (uint16_t)(seg_es));
    { uint16_t swap_tmp = dst; dst = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) - lo8(acc) - (uint16_t)carry_flag));
    data = set_hi8(data, (uint8_t)(hi8(data) + lo8(cnt)));
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) - acc - (uint16_t)carry_flag));
    mem_write8(seg_ss, (uint16_t)(frame_bp - 0x75E8U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp - 0x75E8U)) + lo8(data)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x97U));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) - lo8(acc) - (uint16_t)carry_flag));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) + mem_read8(seg_ss, (uint16_t)(frame_bp + src + 0x1BU))));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    acc = (uint16_t)(acc - mem_read16(seg_ss, (uint16_t)(frame_bp + src)));
    mem_write8(seg_ds, base, (uint8_t)(mem_read8(seg_ds, base) + hi8(cnt)));
    src = (uint16_t)(src - mem_read16(seg_ss, (uint16_t)(frame_bp + src)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst + 0x4128U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst + 0x4128U)) + hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(src - 0x31FBU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src - 0x31FBU)) + lo8(acc)));
    mem_write16(seg_ss, (uint16_t)(frame_bp + src), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + src)) - frame_bp - (uint16_t)carry_flag));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + 0x218U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0x218U)) + lo8(data)));
    arg_h = set_lo8(arg_h, (uint8_t)(lo8(arg_h) + lo8(data)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(base)));
    acc = (uint16_t)(acc + 1U);
    return acc;
}
