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
 * Complete Instruction-Lifted Common ROM Functions (21 functions)
 * Reconstructed directly from firmware/exp_bank0_80286.bin (0xE0000..0xFFFFF).
 * ============================================================================ */

/**
 * @brief sub_E50D_0000 @ E50D:0000 (phys 0xE50D0, 192 B, 59 insns)
 * @calls memcpy_ds(F9A4:0000), sub_F78E_010E(F78E:010E), sub_E2AC_00A2(E2AC:00A2), outb(F7DE:0015), sub_F78E_0070(F78E:0070)
 */
uint16_t sub_E50D_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xA2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xA0U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x9EU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x9CU))));
    cmn_far_call(cpu, 0xF9A4U, 0x0000U); /* memcpy_ds */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0xA0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->si = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0xA4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0xA8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0044;
    cmn_far_call(cpu, 0xF78EU, 0x010EU); /* sub_F78E_010E */
L_0044:;
    cmn_far_call(cpu, 0xE2ACU, 0x00A2U); /* sub_E2AC_00A2 */
    { uint16_t _ea = (uint16_t)(0xACU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x410AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0xA0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0190U);
    if (CMN_ZF(cpu)) goto L_007a;
    cpu->ax = (uint16_t)((uint16_t)0x0098U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_007a:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x0193U);
    if (!CMN_ZF(cpu)) goto L_0089;
    { uint16_t _ea = (uint16_t)(0xB0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_0089:;
    { uint16_t _ea = (uint16_t)(0xA8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0098;
    cmn_far_call(cpu, 0xF78EU, 0x0070U); /* sub_F78E_0070 */
L_0098:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(0x26U)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0xA26U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0xA26U)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x26U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x26U)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1BU)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_or8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(0x26U)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si - 0xDAU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si - 0xDAU)), CMN_BH(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_E519_0000 @ E519:0000 (phys 0xE5190, 105 B, 32 insns)
 * @calls vrtx_lock(EFEB:07BD), sub_F576_023B(F576:023B), sub_E519_0144(E519:0144), sub_F576_01DC(F576:01DC), sub_E519_00F7(E519:00F7), vrtx_unlock(EFEB:07C3), sub_E2DA_0000(E2DA:0000), sub_E2C3_0000(E2C3:0000)
 */
uint16_t sub_E519_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_far_call(cpu, 0xEFEBU, 0x07BDU); /* vrtx_lock */
    cmn_far_call(cpu, 0xF576U, 0x023BU); /* sub_F576_023B */
    { uint16_t _ea = (uint16_t)(0x1B6U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)((uint16_t)0x0002U));
    cmn_far_call(cpu, 0xE519U, 0x0144U); /* sub_E519_0144 */
    cpu->si = (uint16_t)(cpu->ax);
    cmn_far_call(cpu, 0xF576U, 0x01DCU); /* sub_F576_01DC */
    cmn_far_call(cpu, 0xE519U, 0x00F7U); /* sub_E519_00F7 */
    cpu->di = (uint16_t)(cpu->ax);
    cmn_far_call(cpu, 0xEFEBU, 0x07C3U); /* vrtx_unlock */
    cpu->si = (uint16_t)(cmn_or16(cpu, cpu->si, cpu->si));
    if (!CMN_ZF(cpu)) goto L_0046;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1EAU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1E8U))));
    cmn_far_call(cpu, 0xE2DAU, 0x0000U); /* sub_E2DA_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_0046:;
    cpu->di = (uint16_t)(cmn_or16(cpu, cpu->di, cpu->di));
    if (!CMN_ZF(cpu)) goto L_005c;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1EAU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1E8U))));
    cmn_far_call(cpu, 0xE2C3U, 0x0000U); /* sub_E2C3_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_005c:;
    { uint16_t _ea = (uint16_t)(0x1BAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)((uint16_t)0x0001U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E519_0069 @ E519:0069 (phys 0xE51F9, 142 B, 47 insns)
 * @calls vrtx_lock(EFEB:07BD), sub_F576_023B(F576:023B), sub_E519_0144(E519:0144), sub_F576_01DC(F576:01DC), sub_E519_00F7(E519:00F7), vrtx_unlock(EFEB:07C3)
 */
uint16_t sub_E519_0069(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x1BEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_0090;
    { uint16_t _ea = (uint16_t)(0x1C2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_0090;
    cpu->si = (uint16_t)((uint16_t)0x0003U);
    goto L_00e5;
L_0090:;
    cmn_far_call(cpu, 0xEFEBU, 0x07BDU); /* vrtx_lock */
    cmn_far_call(cpu, 0xF576U, 0x023BU); /* sub_F576_023B */
    cmn_far_call(cpu, 0xE519U, 0x0144U); /* sub_E519_0144 */
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF576U, 0x01DCU); /* sub_F576_01DC */
    cmn_far_call(cpu, 0xE519U, 0x00F7U); /* sub_E519_00F7 */
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1BEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_00dc;
    { uint16_t _ea = (uint16_t)(0x1C2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_00d6;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_00e2;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
L_00cf:;
    if (CMN_ZF(cpu)) goto L_00e2;
L_00d1:;
    cpu->si = (uint16_t)((uint16_t)0x0002U);
    goto L_00e5;
L_00d6:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    goto L_00cf;
L_00dc:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_00d1;
L_00e2:;
    cpu->si = (uint16_t)((uint16_t)0x0001U);
L_00e5:;
    { uint16_t _ea = (uint16_t)(0x1B6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xEFEBU, 0x07C3U); /* vrtx_unlock */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E519_00F7 @ E519:00F7 (phys 0xE5287, 77 B, 32 insns)
 */
uint16_t sub_E519_00F7(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x1C6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0193U);
    if (!CMN_ZF(cpu)) goto L_0110;
L_010b:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_013e;
L_0110:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1CAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1CCU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
L_0122:;
    { uint16_t _ea = (uint16_t)(0x1CEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_013c;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0193U);
    if (CMN_ZF(cpu)) goto L_010b;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x000AU)));
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    goto L_0122;
L_013c:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_013e:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E519_0144 @ E519:0144 (phys 0xE52D4, 82 B, 32 insns)
 */
uint16_t sub_E519_0144(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->si = (uint16_t)((uint16_t)0x0193U);
    { uint16_t _ea = (uint16_t)(0x1D2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (!CMN_ZF(cpu)) goto L_015d;
L_0158:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_0190;
L_015d:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1D6U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1D8U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
L_0172:;
    { uint16_t _ea = (uint16_t)(0x1DAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_018e;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (CMN_ZF(cpu)) goto L_0158;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x000AU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    goto L_0172;
L_018e:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_0190:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E519_0196 @ E519:0196 (phys 0xE5326, 106 B, 14 insns)
 * @calls sub_E29D_008A(E29D:008A)
 */
uint16_t sub_E519_0196(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0xF000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1F8U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1F6U))));
    cmn_far_call(cpu, 0xE29DU, 0x008AU); /* sub_E29D_008A */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E539_0000 @ E539:0000 (phys 0xE5390, 65 B, 25 insns)
 * @calls memcpy_ds(F9A4:0000)
 */
uint16_t sub_E539_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    { uint16_t _ea = (uint16_t)(0x222U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x21EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x226U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0191U);
    if (CMN_ZF(cpu)) goto L_003d;
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x22CU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x22AU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x228U))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xF9A4U, 0x0000U); /* memcpy_ds */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_003d:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E539_0041 @ E539:0041 (phys 0xE53D1, 102 B, 39 insns)
 * @calls memcpy_ds(F9A4:0000), outb(F7DE:0015)
 */
uint16_t sub_E539_0041(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    { uint16_t _ea = (uint16_t)(0x232U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x22EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x236U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0191U);
    if (CMN_ZF(cpu)) goto L_00a3;
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x22CU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x22AU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x238U))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xF9A4U, 0x0000U); /* memcpy_ds */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x23AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x410AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0018U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_00a3:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E539_00A7 @ E539:00A7 (phys 0xE5437, 138 B, 46 insns)
 * @calls int_disable(F7DE:002B), sub_F78E_010E(F78E:010E), outb(F7DE:0015), sub_F78E_0070(F78E:0070), int_enable(F7DE:0035)
 */
uint16_t sub_E539_00A7(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    { uint16_t _ea = (uint16_t)(0x23EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_00c0;
    cmn_far_call(cpu, 0xF78EU, 0x010EU); /* sub_F78E_010E */
L_00c0:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    { uint16_t _ea = (uint16_t)(0x232U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x22EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x236U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0191U));
    { uint16_t _ea = (uint16_t)(0x242U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0024U));
    { uint16_t _ea = (uint16_t)(0x23AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x01U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x410AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x246U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0109;
    cpu->ax = (uint16_t)((uint16_t)0x0098U);
    goto L_010c;
L_0109:;
    cpu->ax = (uint16_t)((uint16_t)0x0018U);
L_010c:;
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x23EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0128;
    cmn_far_call(cpu, 0xF78EU, 0x0070U); /* sub_F78E_0070 */
L_0128:;
    cmn_far_call(cpu, 0xF7DEU, 0x0035U); /* int_enable */
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E539_0131 @ E539:0131 (phys 0xE54C1, 303 B, 104 insns)
 * @calls int_disable(F7DE:002B), sub_E539_0000(E539:0000), sub_F78E_010E(F78E:010E), sub_E539_0041(E539:0041), outb(F7DE:0015), sub_F78E_0070(F78E:0070), int_enable(F7DE:0035), b1_aabf_0000(AABF:0000), ... (+4 more)
 */
uint16_t sub_E539_0131(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    cmn_far_call(cpu, 0xE539U, 0x0000U); /* sub_E539_0000 */
    { uint16_t _ea = (uint16_t)(0x23EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0152;
    cmn_far_call(cpu, 0xF78EU, 0x010EU); /* sub_F78E_010E */
L_0152:;
    cmn_far_call(cpu, 0xE539U, 0x0041U); /* sub_E539_0041 */
    { uint16_t _ea = (uint16_t)(0x246U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0181;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x236U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0190U);
    if (CMN_ZF(cpu)) goto L_0181;
    cpu->ax = (uint16_t)((uint16_t)0x0098U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_0181:;
    { uint16_t _ea = (uint16_t)(0x23EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0190;
    cmn_far_call(cpu, 0xF78EU, 0x0070U); /* sub_F78E_0070 */
L_0190:;
    cmn_far_call(cpu, 0xF7DEU, 0x0035U); /* int_enable */
    { uint16_t _ea = (uint16_t)(0x24AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x10U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x24EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x10U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x252U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x256U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_01c7;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    goto L_01ef;
L_01c7:;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xAABFU, 0x0000U); /* b1_aabf_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xAA60U, 0x0000U); /* b1_aa60_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_01ef:;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xAA60U, 0x00A6U); /* b1_aa60_00a6 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xAABFU, 0x005CU); /* b1_aabf_005c */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_indirect_call(cpu, (uint32_t)(cmn_rd32(cpu->ds, (uint16_t)(cpu->si - 0x78FFU))));
    cmn_far_call(cpu, 0x0026U, 0x8701U); /* far_0026_8701 */
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0x6426U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0x6426U)), CMN_AL(cpu))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->si - 0x571EU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->si - 0x571EU)), cpu->bp)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->di - 0x59DAU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->di - 0x59DAU)), cpu->sp)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x26U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x26U)), cpu->sp)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x826U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x826U)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x26U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x26U)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1BU)), CMN_AH(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(0xC426U)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0xDAU);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0xC6U);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0x00U);
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si + 0x2E26U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si + 0x2E26U)), CMN_BH(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x26U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x26U)), CMN_CL(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_E55F_0000 @ E55F:0000 (phys 0xE55F0, 245 B, 98 insns)
 */
uint16_t sub_E55F_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->si = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x0064U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_001c;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x00C7U);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_001c;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x21U));
    goto L_00f1;
L_001c:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x01F4U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0032;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x0257U);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0032;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x25U));
    goto L_00f1;
L_0032:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x00C8U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0048;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x012BU);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0048;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x22U));
    goto L_00f1;
L_0048:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x012CU);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_005e;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x018FU);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_005e;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x23U));
    goto L_00f1;
L_005e:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x0258U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0073;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x02BBU);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0073;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x26U));
    goto L_00f1;
L_0073:;
    cpu->ax = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)((uint16_t)0x0086U);
    cpu->cx = (uint16_t)((uint16_t)0x0014U);
L_007b:;
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) goto L_007b;
    if (!CMN_ZF(cpu)) goto L_00f1;
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x28U)))); return cpu->ax;
    { uint16_t _tmp = cpu->cx; cpu->cx = (uint16_t)(cpu->ax); cpu->ax = (uint16_t)(_tmp); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->di - 0x45FFU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di - 0x45FFU)), cpu->dx)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->di - 0x43FFU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di - 0x43FFU)), cpu->di)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di - 0x41FFU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di - 0x41FFU)), cpu->di)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx - 0x3FFFU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx - 0x3FFFU)), cpu->di)));
    cpu->cx = (uint16_t)(cmn_add16(cpu, cpu->cx, cpu->ax));
    cpu->dx = (uint16_t)(cmn_add16(cpu, cpu->dx, cpu->ax));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cpu->ax));
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, cpu->ax));
    cpu->cx = (uint16_t)(cmn_add16(cpu, cpu->cx, cpu->cx));
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, cpu->cx));
    cpu->bp = (uint16_t)(cmn_add16(cpu, cpu->bp, cpu->cx));
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cpu->cx));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cpu->cx));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cpu->dx));
    cpu->cx = (uint16_t)(cmn_add16(cpu, cpu->cx, cpu->dx));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cpu->bx));
    CMN_SET_LO(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DL(cpu), CMN_CH(cpu))));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CL(cpu), CMN_AH(cpu))));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CL(cpu), CMN_AH(cpu))));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CL(cpu), CMN_AH(cpu))));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CL(cpu), CMN_AH(cpu))));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CL(cpu), CMN_AH(cpu))));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CL(cpu), CMN_AH(cpu))));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CL(cpu), CMN_AH(cpu))));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CL(cpu), CMN_AH(cpu))));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CL(cpu), CMN_AH(cpu))));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CL(cpu), CMN_AH(cpu))));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CL(cpu), CMN_AH(cpu))));
    CMN_SET_LO(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DL(cpu), CMN_CH(cpu))));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CL(cpu), CMN_AH(cpu))));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CL(cpu), CMN_AH(cpu))));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CL(cpu), CMN_AH(cpu))));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CL(cpu), CMN_AH(cpu))));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CL(cpu), CMN_AH(cpu))));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CL(cpu), CMN_AH(cpu))));
    CMN_SET_HI(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CH(cpu), CMN_AL(cpu))));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) { cmn_tail_jump(cpu, 0xE55FU, 0x00E5U); return cpu->ax; }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x01U));
    goto L_00f1;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x02U));
    goto L_00f1;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x03U));
L_00f1:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E55F_00F5 @ E55F:00F5 (phys 0xE56E5, 1708 B, 683 insns)
 */
uint16_t sub_E55F_00F5(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->bx = (uint16_t)((uint16_t)0x0114U);
    cpu->cx = (uint16_t)((uint16_t)0x00AAU);
L_0105:;
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) goto L_0105;
    if (CMN_ZF(cpu)) goto L_0111;
    goto L_0794;
L_0111:;
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x154U)))); return cpu->ax;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_xor8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bx + cpu->si)), CMN_BH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_BH(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_BH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_CH(cpu))));
    cmn_misc_op(cpu, "insw word ptr es:[di], dx");
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si - 0x6500U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si - 0x6500U)), CMN_BL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si - 0x6300U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si - 0x6300U)), CMN_BL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x5F00U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x5F00U)), CMN_AH(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si - 0x5D00U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si - 0x5D00U)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si - 0x5900U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si - 0x5900U)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x5700U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x5700U)), CMN_CH(cpu))));
    CMN_SET_LO(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DL(cpu), CMN_CL(cpu))));
    CMN_SET_LO(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BL(cpu), CMN_CL(cpu))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AH(cpu), CMN_CL(cpu))));
    CMN_SET_HI(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CH(cpu), CMN_CL(cpu))));
    CMN_SET_LO(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BL(cpu), CMN_DL(cpu))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AH(cpu), CMN_DL(cpu))));
    CMN_SET_HI(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CH(cpu), CMN_DL(cpu))));
    CMN_SET_HI(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DH(cpu), CMN_DL(cpu))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_DL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), CMN_BL(cpu))));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CL(cpu), CMN_BL(cpu))));
    CMN_SET_LO(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DL(cpu), CMN_BL(cpu))));
    CMN_SET_LO(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BL(cpu), CMN_BL(cpu))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AH(cpu), CMN_BL(cpu))));
    CMN_SET_HI(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CH(cpu), CMN_BL(cpu))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_BL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), CMN_AH(cpu))));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CL(cpu), CMN_AH(cpu))));
    CMN_SET_LO(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DL(cpu), CMN_AH(cpu))));
    CMN_SET_LO(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BL(cpu), CMN_AH(cpu))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    CMN_SET_HI(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CH(cpu), CMN_AH(cpu))));
    CMN_SET_HI(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DH(cpu), CMN_AH(cpu))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_AH(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), CMN_CH(cpu))));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CL(cpu), CMN_CH(cpu))));
    CMN_SET_LO(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DL(cpu), CMN_CH(cpu))));
    CMN_SET_LO(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BL(cpu), CMN_CH(cpu))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AH(cpu), CMN_CH(cpu))));
    CMN_SET_HI(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CH(cpu), CMN_CH(cpu))));
    CMN_SET_HI(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DH(cpu), CMN_CH(cpu))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_CH(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), CMN_DH(cpu))));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CL(cpu), CMN_DH(cpu))));
    CMN_SET_LO(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BL(cpu), CMN_DH(cpu))));
    CMN_SET_HI(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DH(cpu), CMN_DH(cpu))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_DH(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), CMN_BH(cpu))));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CL(cpu), CMN_BH(cpu))));
    CMN_SET_LO(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DL(cpu), CMN_BH(cpu))));
    CMN_SET_LO(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BL(cpu), CMN_BH(cpu))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AH(cpu), CMN_BH(cpu))));
    CMN_SET_HI(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CH(cpu), CMN_BH(cpu))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_BH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->ax)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), cpu->ax)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->ax)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)), cpu->ax)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->cx)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->cx)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), cpu->cx)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), cpu->cx)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->si), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->si)), cpu->cx)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->cx)));
    cmn_wr16(cpu->ds, (uint16_t)(0xF01U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(0xF01U)), cpu->cx)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->dx)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->dx)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), cpu->dx)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), cpu->dx)));
    cmn_wr16(cpu->ds, (uint16_t)(0x1701U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(0x1701U)), cpu->dx)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->bx)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->bx)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), cpu->bx)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), cpu->bx)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->si), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->si)), cpu->bx)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->bx)));
    cmn_wr16(cpu->ds, (uint16_t)(0x1F01U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(0x1F01U)), cpu->bx)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->sp)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->sp)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), cpu->sp)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), cpu->sp)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->si), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->si)), cpu->sp)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->sp)));
    cmn_wr16(cpu->ds, (uint16_t)(0x2701U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(0x2701U)), cpu->sp)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->bp)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->bp)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), cpu->bp)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), cpu->bp)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->si), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->si)), cpu->si)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->si - 0x7CFFU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si - 0x7CFFU)), cpu->ax)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->si - 0x79FFU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->si - 0x79FFU)), cpu->ax)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx - 0x76FFU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx - 0x76FFU)), cpu->ax)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->si - 0x74FFU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si - 0x74FFU)), cpu->cx)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x6EFFU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x6EFFU)), cpu->dx)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->di - 0x46FFU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di - 0x46FFU)), cpu->dx)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->si - 0x44FFU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si - 0x44FFU)), cpu->di)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->si - 0x42FFU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->si - 0x42FFU)), cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x40FFU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x40FFU)), cpu->di)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cpu->ax));
    cpu->cx = (uint16_t)(cmn_add16(cpu, cpu->cx, cpu->ax));
    cpu->dx = (uint16_t)(cmn_add16(cpu, cpu->dx, cpu->ax));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cpu->ax));
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, cpu->ax));
    cpu->cx = (uint16_t)(cmn_add16(cpu, cpu->cx, cpu->cx));
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, cpu->cx));
    cpu->bp = (uint16_t)(cmn_add16(cpu, cpu->bp, cpu->cx));
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cpu->cx));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cpu->cx));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cpu->dx));
    cpu->cx = (uint16_t)(cmn_add16(cpu, cpu->cx, cpu->dx));
    cpu->dx = (uint16_t)(cmn_add16(cpu, cpu->dx, cpu->dx));
    cmn_wr16(cpu->ds, (uint16_t)(0x2702U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(0x2702U)), cpu->sp)));
    CMN_SET_HI(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    CMN_SET_HI(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)))));
    CMN_SET_HI(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CH(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)))));
    CMN_SET_HI(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CH(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)))));
    CMN_SET_HI(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->si)))));
    CMN_SET_HI(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->di)))));
    CMN_SET_HI(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CH(cpu), cmn_rd8(cpu->ds, (uint16_t)(0x2F02U)))));
    CMN_SET_HI(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    CMN_SET_HI(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)))));
    CMN_SET_HI(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DH(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)))));
    CMN_SET_HI(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DH(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)))));
    CMN_SET_HI(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->si)))));
    CMN_SET_HI(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->di)))));
    CMN_SET_HI(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DH(cpu), cmn_rd8(cpu->ds, (uint16_t)(0x3702U)))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->si)))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->di)))));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->di - 0x71FEU)))));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx - 0x6FFEU)))));
    CMN_SET_LO(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di - 0x6DFEU)))));
    CMN_SET_LO(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->di - 0x69FEU)))));
    CMN_SET_LO(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx - 0x67FEU)))));
    CMN_SET_LO(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di - 0x3AFEU)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x13U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x056DU));
    if (!CMN_SF(cpu)) goto L_0277;
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0279;
    cpu->ax = (uint16_t)(cmn_xor16(cpu, cpu->ax, (uint16_t)0xBE07U));
L_0277:;
    cpu->bp = (uint16_t)(cmn_add16(cpu, cpu->bp, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx))));
L_0279:;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0xC9U)));
    cpu->cx = (uint16_t)(cmn_add16(cpu, cpu->cx, cpu->di));
    cpu->dx = (uint16_t)(cmn_add16(cpu, cpu->dx, cpu->bp));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cpu->bx));
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, cpu->cx));
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, cpu->di));
    cpu->bp = (uint16_t)(cmn_add16(cpu, cpu->bp, cpu->bp));
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cpu->bx));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cpu->cx));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cpu->bx));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di - 0x74FBU))));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0669U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di)))));
    cpu->bx = (uint16_t)(cmn_dec16(cpu, cpu->bx));
    cmn_push(cpu, (uint16_t)(cpu->es));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x7104U));
    cpu->es = (uint16_t)(cmn_pop(cpu));
    cmn_misc_op(cpu, "insb byte ptr es:[di], dx");
    cpu->es = (uint16_t)(cmn_pop(cpu));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->es = (uint16_t)(cmn_pop(cpu));
    cpu->ax = (uint16_t)(cmn_pop(cpu));
    cpu->es = (uint16_t)(cmn_pop(cpu));
    cmn_push(cpu, (uint16_t)(cpu->bx));
    cpu->es = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_dec16(cpu, cpu->si));
    cpu->es = (uint16_t)(cmn_pop(cpu));
    cpu->sp = (uint16_t)(cmn_inc16(cpu, cpu->sp));
    cpu->es = (uint16_t)(cmn_pop(cpu));
    cmn_misc_op(cpu, "aas");
    cpu->es = (uint16_t)(cmn_pop(cpu));
    (void)cmn_sub8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)(cmn_xor8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx)), CMN_AL(cpu))));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && CMN_ZF(cpu)) goto L_02b6;
    cmn_misc_op(cpu, "aad 6");
    return cpu->ax;
    cmn_push(cpu, (uint16_t)(cpu->es));
    cmn_str_op(cpu, "stosw word ptr es:[di], ax");
    cmn_push(cpu, (uint16_t)(cpu->es));
L_02b6:;
    cmn_str_op(cpu, "movsw word ptr es:[di], word ptr [si]");
    cmn_push(cpu, (uint16_t)(cpu->es));
    cpu->sp = cpu->bp; cpu->bp = cmn_pop(cpu);
    cmn_push(cpu, (uint16_t)(cpu->es));
    cmn_wr16(cpu->ds, (uint16_t)(0x627U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(0x627U)), (uint16_t)0x0603U)));
    cmn_wr16(cpu->ds, (uint16_t)(0x5EBU), (uint16_t)(cmn_or16(cpu, cmn_rd16(cpu->ds, (uint16_t)(0x5EBU)), cpu->ax)));
    cmn_misc_op(cpu, "int1");
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x05F7U));
    cpu->flags = (uint16_t)(cpu->flags | CMN_FLAG_DF);
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x05BBU));
    cpu->ax = (uint16_t)(cmn_adc16(cpu, cpu->ax, (uint16_t)0x2106U));
    cmn_push(cpu, (uint16_t)(cpu->es));
    cmn_wr16(cpu->ds, (uint16_t)(0x9D05U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0591U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x5B06U));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0555U));
    cpu->di = (uint16_t)(cmn_dec16(cpu, cpu->di));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0543U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->si), (uint16_t)(cmn_adc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->si)), cpu->ax)));
    cpu->ss = (uint16_t)(cmn_pop(cpu));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x1DU)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0xBDU)));
    cmn_push(cpu, (uint16_t)(cpu->es));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->si))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)(cmn_pop(cpu)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->si), (uint16_t)(cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->si)), cpu->ax)));
    if (!CMN_PF(cpu)) goto L_02f7;
    cmn_misc_op(cpu, "clts");
    cpu->ax = (uint16_t)(cmn_xor16(cpu, cpu->ax, (uint16_t)0x3B04U));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x41U)));
L_02f7:;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x47U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x4DU)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x53U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x59U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x5FU)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x65U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0xE5U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x04ADU));
    CMN_SET_HI(cpu->bx, (uint8_t)((uint8_t)0x06U));
    cmn_fpu_op(cpu, "fild word ptr [di]");
    cmn_push(cpu, (uint16_t)(cpu->es));
    return cpu->ax;
    cmn_push(cpu, (uint16_t)(cpu->es));
    { uint16_t _tmp = cpu->di; cpu->di = (uint16_t)(cpu->ax); cpu->ax = (uint16_t)(_tmp); }
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x04CBU));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->si), (uint16_t)(cmn_rol16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->si)), (uint8_t)((uint16_t)0x0001U))));
    cmn_misc_op(cpu, "xlatb");
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x45U)));
    cmn_push(cpu, (uint16_t)(cpu->es));
    cpu->ax = (uint16_t)(cmn_in16((uint16_t)(cpu->dx)));
    cmn_push(cpu, (uint16_t)(cpu->es));
    cmn_fpu_op(cpu, "fld qword ptr [si]");
    if ((cpu->cx == 0U)) { cmn_tail_jump(cpu, 0xE55FU, 0x0324U); return cpu->ax; }
    cmn_tail_jump(cpu, 0xE55FU, 0xF227U); return cpu->ax;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0xF5U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0xFBU)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x39U)));
    cmn_push(cpu, (uint16_t)(cpu->es));
    cmn_misc_op(cpu, "aas");
    cmn_push(cpu, (uint16_t)(cpu->es));
    cpu->ds = (uint16_t)(cmn_pop(cpu));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0525U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_xor16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->ax)));
    cmn_misc_op(cpu, "aaa");
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x053DU));
    if (!CMN_CF(cpu)) goto L_033f;
    { uint16_t _tmp = cmn_rd16(cpu->ds, (uint16_t)(0x68DU)); cmn_wr16(cpu->ds, (uint16_t)(0x68DU), (uint16_t)(cpu->ax)); cpu->ax = (uint16_t)(_tmp); }
    { uint16_t _tmp = cpu->bx; cpu->bx = (uint16_t)(cpu->ax); cpu->ax = (uint16_t)(_tmp); }
L_033f:;
    cmn_push(cpu, (uint16_t)(cpu->es));
    cmn_push(cpu, (uint16_t)(cpu->cx));
    cmn_push(cpu, (uint16_t)(cpu->es));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->es));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cmn_push(cpu, (uint16_t)(cpu->es));
    cpu->ax = (uint16_t)(cmn_imul16_imm(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->si)), (int16_t)99));
    cmn_push(cpu, (uint16_t)(cpu->es));
    if (!CMN_OF(cpu)) goto L_0350;
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_0352;
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0354;
L_0350:;
    cpu->es = (uint16_t)(cmn_pop(cpu));
L_0352:;
    cmn_misc_op(cpu, "bound ax, dword ptr [bx]");
L_0354:;
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)(cmn_adc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)), cpu->ax)));
    cpu->ss = (uint16_t)(cmn_pop(cpu));
    cpu->es = (uint16_t)(cmn_pop(cpu));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sbb8(cpu, CMN_AL(cpu), (uint8_t)0x07U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)(cmn_and16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)), cpu->ax)));
    cpu->es = (uint16_t)(cmn_pop(cpu));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->si), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->si)), (uint16_t)0xFFDBU)));
    cmn_push(cpu, (uint16_t)(cpu->es));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x8907U));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x8FU)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x95U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x9BU)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0xA1U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0xA7U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x1BU)));
    cmn_push(cpu, (uint16_t)(cpu->es));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->bx))));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->si))));
    return cpu->ax;
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x103U))));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0519U));
    cpu->cx = (uint16_t)(cmn_dec16(cpu, cpu->cx));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0633U));
    cmn_misc_op(cpu, "popaw");
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x05C7U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_rol16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)((uint8_t)0xE7U))));
    cmn_push(cpu, (uint16_t)(cpu->es));
    cmn_sw_int(cpu, 0x05U);
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_rol16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)(CMN_CL(cpu)))));
    cmn_fpu_op(cpu, "fld dword ptr [di]");
    cmn_misc_op(cpu, "outsw dx, word ptr [si]");
    cmn_push(cpu, (uint16_t)(cpu->es));
    if (!CMN_ZF(cpu)) goto L_039e;
    if (!CMN_PF(cpu)) goto L_03a0;
    cmn_misc_op(cpu, "cdq");
    cmn_push(cpu, (uint16_t)(cpu->es));
    cmn_misc_op(cpu, "lahf");
    cmn_push(cpu, (uint16_t)(cpu->es));
L_039e:;
    cpu->flags = (uint16_t)(cpu->flags | CMN_FLAG_CF);
    cmn_push(cpu, (uint16_t)(cpu->es));
L_03a0:;
    cmn_wr16(cpu->ds, (uint16_t)(0x749U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(0x749U)))));
    (void)cmn_and16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)), cpu->ax);
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx)), (uint8_t)0xB9U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0xBFU)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0xB3U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x67U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x050DU));
    cpu->es = (uint16_t)(cmn_pop(cpu));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x05A9U));
    cmn_str_op(cpu, "scasw ax, word ptr es:[di]");
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x05B5U));
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x06U));
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) { cmn_tail_jump(cpu, 0xE55FU, 0x03C5U); return cpu->ax; }
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0001U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0002U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0003U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0004U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0005U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0006U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0007U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0008U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0009U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x000AU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x000BU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x004EU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x000CU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x000DU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x000EU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x000FU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0011U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0012U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0013U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0017U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0018U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0019U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x001AU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x001BU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x001CU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x001DU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x001EU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x001FU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0022U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0023U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0024U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0025U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0026U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0028U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0029U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x002AU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x002BU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x002CU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x002DU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0032U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0036U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x003BU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x003CU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x003DU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0038U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0039U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x003AU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0040U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0041U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0042U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0043U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0044U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0046U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0048U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x004DU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x004CU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x004AU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x004FU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0050U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0051U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0052U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0053U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0054U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0055U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0056U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0057U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x005BU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0059U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x005AU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0061U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0031U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x006BU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x006CU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x006DU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0072U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0073U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0074U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0075U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0078U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x007AU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0076U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x007BU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x007CU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x007DU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0010U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0014U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0015U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0016U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x002EU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x002FU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0021U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0030U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0033U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0034U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0035U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0037U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x003EU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x003FU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0045U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0047U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0049U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x004BU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0058U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x005CU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x005DU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x005EU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x005FU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0060U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0062U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0063U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0064U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0066U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0067U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0068U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x006EU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x006FU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0070U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0069U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0077U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x007EU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0080U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0081U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0082U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0083U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0085U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x007FU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0084U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0086U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0087U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0071U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0088U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0089U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x008AU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x008BU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x008DU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x008EU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x008FU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0090U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0091U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x008CU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0092U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0093U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0094U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0095U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0096U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0097U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0098U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x0099U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x009AU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x009BU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x009CU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x009DU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x009EU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x009FU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x00A0U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x00A1U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x00A2U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x00A3U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x00A4U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x00A5U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x00A6U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x00A7U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x00A8U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x00A9U);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x00AAU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x00ABU);
    goto L_0797;
    cpu->si = (uint16_t)((uint16_t)0x00ACU);
    goto L_0797;
L_0794:;
    cpu->si = (uint16_t)((uint16_t)0x006AU);
L_0797:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->si));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E55F_07A1 @ E55F:07A1 (phys 0xE5D91, 978 B, 138 insns)
 * @calls sub_E55F_00F5(E55F:00F5), sub_E55F_0CE7(E55F:0CE7), sprintf_a(F8BE:0000)
 */
uint16_t sub_E55F_07A1(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x008CU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x10U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_07bf;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE55FU, 0x00F5U); /* sub_E55F_00F5 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_07bf:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x10U); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->si + 0x2U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0xD1AU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xD1CU)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
L_07ea:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x84U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_07fe;
    cmn_tail_jump(cpu, 0xE55FU, 0x0AC5U); return cpu->ax;
L_07fe:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x84U)), (uint16_t)0x0025U);
    if (CMN_ZF(cpu)) goto L_080f;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)))));
L_080b:;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    goto L_07ea;
L_080f:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cpu->bx = (uint16_t)((uint16_t)0x082CU);
    cpu->cx = (uint16_t)((uint16_t)0x0007U);
L_081e:;
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) goto L_081e;
    if (CMN_ZF(cpu)) goto L_082a;
    cmn_tail_jump(cpu, 0xE55FU, 0x0ABFU); return cpu->ax;
L_082a:;
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xEU)))); return cpu->ax;
    cmn_misc_op(cpu, "aas");
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cpu->dx = (uint16_t)(cmn_inc16(cpu, cpu->dx));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_DL(cpu))));
    cmn_misc_op(cpu, "popaw");
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_AH(cpu))));
    if (CMN_ZF(cpu)) goto L_083c;
L_083c:;
    cmn_misc_op(cpu, "popaw");
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_or8(cpu, CMN_CL(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x8U)))));
    cmn_misc_op(cpu, "pushaw");
    cpu->di = (uint16_t)(cmn_or16(cpu, cpu->di, cpu->dx));
    cpu->bx = (uint16_t)(cmn_or16(cpu, cpu->bx, cpu->dx));
    CMN_SET_LO(cpu->bx, (uint8_t)(cmn_or8(cpu, CMN_BL(cpu), CMN_DH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0xAU), (uint8_t)(cmn_or8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0xAU)), CMN_CH(cpu))));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x10U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0870;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x84U)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->es, (uint16_t)(cpu->si))));
    goto L_080b;
L_0870:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_088c;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x10U); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->si + 0x4U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0xD1EU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xD20U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    goto L_08a1;
L_088c:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x10U); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->si + 0x4U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0xD1EU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xD20U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1U))));
L_08a1:;
    cmn_misc_op(cpu, "cwde");
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0xD22U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xD24U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->dx));
L_08be:;
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE55FU, 0x0CE7U); /* sub_E55F_0CE7 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), cpu->ax)));
    goto L_07ea;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x10U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U))));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x0D77U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x82U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF8BEU, 0x0000U); /* sprintf_a */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x82U));
    goto L_08be;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x10U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x9U))));
    cmn_misc_op(cpu, "cwde");
    cpu->bx = (uint16_t)((uint16_t)0x090EU);
    cpu->cx = (uint16_t)((uint16_t)0x0005U);
L_0900:;
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) goto L_0900;
    if (CMN_ZF(cpu)) goto L_090c;
    goto L_07ea;
L_090c:;
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xAU)))); return cpu->ax;
}

/**
 * @brief sub_E55F_0B73 @ E55F:0B73 (phys 0xE6163, 97 B, 37 insns)
 * @calls sub_E55F_0000(E55F:0000), sub_E55F_0BD4(E55F:0BD4)
 */
uint16_t sub_E55F_0B73(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x00U);
    if (!CMN_ZF(cpu)) goto L_0b90;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE55FU, 0x0000U); /* sub_E55F_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_0b90:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE55FU, 0x0BD4U); /* sub_E55F_0BD4 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0xFFFFU);
    if (CMN_ZF(cpu)) goto L_0bbc;
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    goto L_0bc4;
L_0bbc:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0191U);
L_0bc4:;
    if (!CMN_ZF(cpu)) goto L_0bcb;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
L_0bcb:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E55F_0BD4 @ E55F:0BD4 (phys 0xE61C4, 143 B, 59 insns)
 */
uint16_t sub_E55F_0BD4(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0xFFFFU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U))));
    cmn_misc_op(cpu, "cwde");
    cpu->bx = (uint16_t)((uint16_t)0x0BF7U);
    cpu->cx = (uint16_t)((uint16_t)0x0007U);
L_0bec:;
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) goto L_0bec;
    if (!CMN_ZF(cpu)) goto L_0c5a;
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xEU)))); return cpu->ax;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_and16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->ax)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_and8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x2600U));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_BH(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), (uint8_t)0x3FU)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), (uint8_t)0x15U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), (uint8_t)0x1CU)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), (uint8_t)0x23U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), (uint8_t)0x2AU)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), (uint8_t)0x31U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), (uint8_t)0xC7U)));
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_inc8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)))));
    CMN_SET_LO(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BL(cpu), CMN_CH(cpu))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0002U));
    goto L_0c5a;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0005U));
    goto L_0c5a;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0003U));
    goto L_0c5a;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0006U));
    goto L_0c5a;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0007U));
    goto L_0c5a;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0193U);
    if (CMN_ZF(cpu)) goto L_0c55;
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x01C9U);
    if (!CMN_ZF(cpu)) goto L_0c5a;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0004U));
    goto L_0c5a;
L_0c55:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0008U));
L_0c5a:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E55F_0C63 @ E55F:0C63 (phys 0xE6253, 132 B, 46 insns)
 * @calls sub_E55F_0B73(E55F:0B73), vrtx_lock(EFEB:07BD), sub_F576_023B(F576:023B), sub_E2AC_00A2(E2AC:00A2), outb(F7DE:0015), sub_F576_01DC(F576:01DC), vrtx_unlock(EFEB:07C3)
 */
uint16_t sub_E55F_0C63(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xD32U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xD30U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xD2EU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xD2CU))));
    cmn_far_call(cpu, 0xE55FU, 0x0B73U); /* sub_E55F_0B73 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->si = (uint16_t)(cpu->ax);
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0c90;
    cpu->si = (uint16_t)(cmn_or16(cpu, cpu->si, cpu->si));
    if (!CMN_ZF(cpu)) goto L_0ce3;
L_0c90:;
    cmn_far_call(cpu, 0xEFEBU, 0x07BDU); /* vrtx_lock */
    cmn_far_call(cpu, 0xF576U, 0x023BU); /* sub_F576_023B */
    cpu->si = (uint16_t)(cmn_or16(cpu, cpu->si, cpu->si));
    if (!CMN_ZF(cpu)) goto L_0ca3;
    cmn_far_call(cpu, 0xE2ACU, 0x00A2U); /* sub_E2AC_00A2 */
L_0ca3:;
    { uint16_t _ea = (uint16_t)(0xD34U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x410AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0xD2CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0190U);
    if (CMN_ZF(cpu)) goto L_0cc9;
    cpu->ax = (uint16_t)((uint16_t)0x0098U);
    goto L_0ccc;
L_0cc9:;
    cpu->ax = (uint16_t)((uint16_t)0x0018U);
L_0ccc:;
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_far_call(cpu, 0xF576U, 0x01DCU); /* sub_F576_01DC */
    cmn_far_call(cpu, 0xEFEBU, 0x07C3U); /* vrtx_unlock */
L_0ce3:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E55F_0CE7 @ E55F:0CE7 (phys 0xE62D7, 201 B, 88 insns)
 */
uint16_t sub_E55F_0CE7(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_0cf2:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (CMN_ZF(cpu)) goto L_0d10;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)))));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xEU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->es, (uint16_t)(cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_0cf2;
L_0d10:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x1DU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x1DU)), CMN_BL(cpu))));
    if (CMN_SF(cpu)) goto L_0d21;
    cpu->flags = (uint16_t)(cpu->flags & ~CMN_FLAG_CF);
L_0d21:;
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U)) goto L_0d23;
L_0d23:;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), CMN_BH(cpu))));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U)) goto L_0d63;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_CH(cpu))));
    CMN_SET_LO(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BL(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x26U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(0xC626U)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0x08U);
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x5026U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x5026U)), CMN_AH(cpu))));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, (uint16_t)0xE55FU));
    cpu->dx = (uint16_t)(cmn_pop(cpu));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, (uint16_t)0xE55FU));
    cmn_misc_op(cpu, "pushaw");
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, (uint16_t)0xE55FU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, (uint16_t)0xE55FU));
    cpu->cx = (uint16_t)(cmn_imul16_imm(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (int16_t)95));
    cpu->ax = (uint16_t)(cmn_in16((uint16_t)((uint8_t)0x71U)));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, (uint16_t)0xE55FU));
    cpu->bp = (uint16_t)(cmn_dec16(cpu, cpu->bp));
    cpu->cx = (uint16_t)(cmn_inc16(cpu, cpu->cx));
    cpu->cx = (uint16_t)(cmn_dec16(cpu, cpu->cx));
    cpu->si = (uint16_t)(cmn_dec16(cpu, cpu->si));
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cpu->cx = (uint16_t)(cmn_inc16(cpu, cpu->cx));
    cpu->bp = (uint16_t)(cmn_dec16(cpu, cpu->bp));
    cpu->bp = (uint16_t)(cmn_inc16(cpu, cpu->bp));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x43U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x43U)), CMN_CL(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cpu->si = (uint16_t)(cmn_dec16(cpu, cpu->si));
    cmn_misc_op(cpu, "outsw dx, word ptr [si]");
    cmn_misc_op(cpu, "outsb dx, byte ptr [si]");
L_0d63:;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x43U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x43U)), CMN_CL(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_AL(cpu))));
    cpu->bp = (uint16_t)(cmn_dec16(cpu, cpu->bp));
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_AL(cpu))));
    cpu->bp = (uint16_t)(cmn_dec16(cpu, cpu->bp));
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_AL(cpu))));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x0064U));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x2064U));
    cmn_misc_op(cpu, "insw word ptr es:[di], dx");
    cpu->bp = (uint16_t)(cmn_imul16_imm(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x75U)), (int16_t)25972));
    if (!CMN_CF(cpu)) { cmn_tail_jump(cpu, 0xE55FU, 0x0DAAU); return cpu->ax; }
    if (!CMN_CF(cpu)) goto L_0d87;
L_0d87:;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x6EU), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x6EU)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bp + cpu->di + 0x65U), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bp + cpu->di + 0x65U)), CMN_DH(cpu))));
    cmn_misc_op(cpu, "arpl word ptr [bx + 0x6e], bp");
    if (!CMN_CF(cpu)) goto L_0d99;
L_0d99:;
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x0064U));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x3430U));
    if (CMN_SF(cpu)) { cmn_tail_jump(cpu, 0xE55FU, 0x0DC1U); return cpu->ax; }
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_BH(cpu))));
    return cpu->ax;
}

/**
 * @brief report_instrument_error @ E63A:0000 (phys 0xE63A0, 288 B, 101 insns)
 * @calls memcpy_ds(F9A4:0000), sub_E29D_0000(E29D:0000)
 */
uint16_t report_instrument_error(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0FA0U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0026;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x1388U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0026;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x0FA0U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x00CDU));
    goto L_0043;
L_0026:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x1388U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_003d;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x1388U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0226U));
    goto L_0043;
L_003d:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
L_0043:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_006a;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_006a;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0226U);
    if (CMN_ZF(cpu)) goto L_005d;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x00CDU);
    if (!CMN_ZF(cpu)) goto L_006a;
L_005d:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    goto L_0070;
L_006a:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
L_0070:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint8_t)(CMN_AL(cpu)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)(CMN_AL(cpu)));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x00C8U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0090;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x012BU);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_00b7;
L_0090:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x01F4U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_009e;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0257U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_00b7;
L_009e:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0064U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_00ab;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x00C7U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_00b7;
L_00ab:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_00eb;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0063U);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_00eb;
L_00b7:;
    { uint16_t _ea = (uint16_t)(0x114U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0006U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_010d;
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x11CU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(0x118U))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x11AU)));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF9A4U, 0x0000U); /* memcpy_ds */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_010d;
L_00eb:;
    cpu->ax = (uint16_t)((uint16_t)0xF000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U))));
    cmn_misc_op(cpu, "cwde");
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_misc_op(cpu, "cwde");
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    cmn_far_call(cpu, 0xE29DU, 0x0000U); /* sub_E29D_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000EU));
L_010d:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->si))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x26U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x26U)), CMN_CL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x26U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x26U)), CMN_CL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    return cpu->ax;
}

/**
 * @brief sub_E64C_0000 @ E64C:0000 (phys 0xE64C0, 35 B, 16 insns)
 * @calls sub_F2EB_0575(F2EB:0575)
 */
uint16_t sub_E64C_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x220U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->ax = (uint16_t)((uint16_t)0x0013U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x0575U); /* sub_F2EB_0575 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x21CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E64C_0023 @ E64C:0023 (phys 0xE64E3, 36 B, 18 insns)
 * @calls sub_F2EB_0549(F2EB:0549)
 */
uint16_t sub_E64C_0023(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0080U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x0549U); /* sub_F2EB_0549 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x224U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief task05_realtime_acq @ E64C:0047 (phys 0xE6507, 553 B, 190 insns)
 * @calls switch_rom_bank(EFEB:0638), hc_b0fe_0080(B0FE:0080), sub_F778_011A(F778:011A), exec_suppress_reply(A4AB:02BF), b1_c129_0183(C129:0183), b1_c006_04f7(C006:04F7), b1_c151_0000(C151:0000), b1_d1ed_0000(D1ED:0000), ... (+6 more)
 */
uint16_t task05_realtime_acq(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xB0FEU, 0x0080U); /* hc_b0fe_0080 */
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_far_call(cpu, 0xF778U, 0x011AU); /* sub_F778_011A */
    cmn_far_call(cpu, 0xA4ABU, 0x02BFU); /* exec_suppress_reply */
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0xEA60U));
    { uint16_t _ea = (uint16_t)(0x228U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0002U));
    cmn_far_call(cpu, 0xC129U, 0x0183U); /* b1_c129_0183 */
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_00b7;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x22EU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x22CU))));
    cmn_far_call(cpu, 0xC006U, 0x04F7U); /* b1_c006_04f7 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x232U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x230U))));
    cmn_far_call(cpu, 0xC151U, 0x0000U); /* b1_c151_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_00b7:;
    cmn_far_call(cpu, 0xD1EDU, 0x0000U); /* b1_d1ed_0000 */
    { uint16_t _ea = (uint16_t)(0x234U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    { uint16_t _ea = (uint16_t)(0x238U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    cmn_far_call(cpu, 0xAAE8U, 0x03B9U); /* b1_aae8_03b9 */
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
L_00d3:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x0088U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0102;
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x23CU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x23EU)));
    cpu->ax = (uint16_t)(cpu->si);
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x244U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->cs, (uint16_t)(0x240U))));
    cpu->es = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x242U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->bx)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    goto L_00d3;
L_0102:;
    { uint16_t _ea = (uint16_t)(0x246U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x00FAU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x04A9U); /* vrtx_tpriority */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_011e:;
    { uint16_t _ea = (uint16_t)(0x220U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x228U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->bx)));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0150;
    { uint16_t _ea = (uint16_t)(0x246U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cpu->dx = (uint16_t)(cmn_sbb16(cpu, cpu->dx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cpu->bx = (uint16_t)(cpu->ax);
    cpu->cx = (uint16_t)(cpu->dx);
    (void)cmn_sub16(cpu, cpu->cx, (uint16_t)0x0000U);
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_0150;
    if (CMN_CF(cpu)) goto L_011e;
    (void)cmn_sub16(cpu, cpu->bx, (uint16_t)0x1F40U);
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_011e;
L_0150:;
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x04A9U); /* vrtx_tpriority */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
L_015e:;
    { uint16_t _ea = (uint16_t)(0x220U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0179;
    { uint16_t _ea = (uint16_t)(0x21CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x0704U); /* vrtx_qsignal */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    goto L_015e;
L_0179:;
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x27C0U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x24EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF9A4U, 0x0118U); /* sub_F9A4_0118 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0x24AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->ax)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cmn_adc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)), cpu->dx)));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fild dword ptr [di]");
    { uint16_t _ea = (uint16_t)(0x252U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp dword ptr [di]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr cs:[0x256]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fdivr dword ptr [di]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp dword ptr [di]");
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x04A9U); /* vrtx_tpriority */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0001U));
L_01c5:;
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
L_01c7:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    cmn_far_call(cpu, 0xEFEBU, 0x069EU); /* vrtx_delay_ms */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x000AU);
    if (!CMN_ZF(cpu)) goto L_01c7;
    { uint16_t _ea = (uint16_t)(0x24AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0001U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cmn_adc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)), (uint16_t)0x0000U)));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fild dword ptr [di]");
    { uint16_t _ea = (uint16_t)(0x252U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp dword ptr [di]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr cs:[0x256]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fdivr dword ptr [di]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp dword ptr [di]");
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x002EU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0017U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xAAE8U, 0x0040U); /* param_db_set: */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_01c5;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->si), (uint16_t)(cpu->es));
    { uint16_t _tmp = cpu->di; cpu->di = (uint16_t)(cpu->ax); cpu->ax = (uint16_t)(_tmp); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    CMN_SET_HI(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DH(cpu), CMN_CL(cpu))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_sbb16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->ax)));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x75E8U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x75E8U)), CMN_DL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x97U)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AH(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x1BU)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_misc_op(cpu, "bound bx, dword ptr [bp + di]");
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_misc_op(cpu, "das");
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx)), CMN_CH(cpu))));
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0x00U);
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x4128U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x4128U)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si - 0x31FBU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si - 0x31FBU)), CMN_AL(cpu))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint16_t)(cmn_sbb16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), cpu->bp)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0x06U);
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0x218U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0x218U)), CMN_DL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x18U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x18U)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_BL(cpu))));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    return cpu->ax;
}

