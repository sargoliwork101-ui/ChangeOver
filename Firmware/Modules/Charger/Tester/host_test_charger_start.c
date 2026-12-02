/**
 * @file    host_test_charger_start.c
 * @brief   [EN] Host unit test for the charger START conditions: the moments
 *              the production charger.c is allowed to leave zero duty and
 *              begin pumping. charger.c is compiled as-is and driven through
 *              a fake kernel clock, a fake BSP PWM/GPIO layer, a fake Fault
 *              (shared input permission, boot readiness gate, alarm params)
 *              and a fake Imbalance verdict. No board, no RTOS, no HAL.
 * @note    [EN] The charger policy file host_test_charger.py checks SOURCE
 *              CONTRACTS only (it reads charger.c as text), so until this
 *              harness existed nothing measured WHEN the stage really starts.
 *              These scenarios do: the connection settle (panel id 104), the
 *              shared input permission, the boot readiness gate, and the
 *              interaction of the three at first power-up and at every later
 *              mains arrival.
 */
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include "app_types.h"
#include "charger.h"
#include "fault.h"
#include "bsp_pwm.h"
#include "bsp_gpio.h"
#include "imbalance.h"
#include "diag.h"
#include "rtos_time.h"
/* ==================== Check helper ==================== */
static int INT32_T__G__Checks = 0;
static int INT32_T__G__Fails  = 0;
#define CHECK(cond) do { \
        INT32_T__G__Checks++; \
        if (!(cond)) { INT32_T__G__Fails++; \
            printf("FAIL line %d: %s\n", __LINE__, #cond); } \
    } while (0)
/* ==================== Fake world ==================== */
static uint32_t     UINT32_T__G__FakeTick       = 0u;
static bool         BOOL__G__BootBlocked        = false;
static bool         BOOL__G__PermValid          = true;
static bool         BOOL__G__PermAllowed        = false;
static bool         BOOL__G__InputPinHigh       = false;
static bool         BOOL__G__BatteryAbsent      = false;
static bool         BOOL__G__ChargingAllowed    = true;
static bool         BOOL__G__ChannelAbsent[2]   = {false, false};
static fault_mask_t FAULT_MASK_T__G__Mask       = 0u;
static uint16_t     UINT16_T__G__Duty[2]        = {0u, 0u};
uint32_t osKernelGetTickCount(void);
uint32_t osKernelGetTickCount(void)
{
    return UINT32_T__G__FakeTick;
}
/*
 * [EN] The charger only uses the kernel lock to make a read-modify-write
 * atomic; on the host there is a single thread, so a token is enough.
 */
int32_t osKernelLock(void);
int32_t osKernelLock(void)
{
    return 0;
}
int32_t osKernelRestoreLock(int32_t int32_t__state);
int32_t osKernelRestoreLock(int32_t int32_t__state)
{
    return int32_t__state;
}
/*
 * [EN] The production board runs at a 1 kHz tick, so milliseconds and ticks
 * are the same number here - exactly like the Fault module harness does it.
 */
uint32_t func__Rtos_MillisecondsToTicks(uint32_t uint32_t__milliseconds);
uint32_t func__Rtos_MillisecondsToTicks(uint32_t uint32_t__milliseconds)
{
    return uint32_t__milliseconds;
}
uint32_t func__Rtos_TicksToMilliseconds(uint32_t uint32_t__ticks);
uint32_t func__Rtos_TicksToMilliseconds(uint32_t uint32_t__ticks)
{
    return uint32_t__ticks;
}
/* ==================== Fake BSP ==================== */
void func__BspPwm_SetDutyPermille(bsp_pwm_channel_t bsp_pwm_channel_t__channel,
                                  uint16_t uint16_t__permille);
void func__BspPwm_SetDutyPermille(bsp_pwm_channel_t bsp_pwm_channel_t__channel,
                                  uint16_t uint16_t__permille)
{
    if ((uint32_t)bsp_pwm_channel_t__channel < 2u)
    {
        UINT16_T__G__Duty[bsp_pwm_channel_t__channel] = uint16_t__permille;
    }
}
void func__BspPwm_StopAll(void);
void func__BspPwm_StopAll(void)
{
    UINT16_T__G__Duty[0] = 0u;
    UINT16_T__G__Duty[1] = 0u;
}
void func__BspGpio_Write(bsp_gpio_id_t bsp_gpio_id_t__id, bool bool__asserted);
void func__BspGpio_Write(bsp_gpio_id_t bsp_gpio_id_t__id, bool bool__asserted)
{
    (void)bsp_gpio_id_t__id;
    (void)bool__asserted;
}
bool func__BspGpio_Read(bsp_gpio_id_t bsp_gpio_id_t__id);
bool func__BspGpio_Read(bsp_gpio_id_t bsp_gpio_id_t__id)
{
    if (bsp_gpio_id_t__id == BSP_GPIO_INPUT_24V_PRESENT)
    {
        return BOOL__G__InputPinHigh;
    }
    return false;
}
/* ==================== Fake Fault ==================== */
bool func__Fault_BootChargerBlocked(void);
bool func__Fault_BootChargerBlocked(void)
{
    return BOOL__G__BootBlocked;
}
bool func__Fault_GetInputPermission(bool *bool__snapshotValid, bool *bool__permitted);
bool func__Fault_GetInputPermission(bool *bool__snapshotValid, bool *bool__permitted)
{
    if (bool__snapshotValid != NULL)
    {
        *bool__snapshotValid = BOOL__G__PermValid;
    }
    if (bool__permitted != NULL)
    {
        *bool__permitted = BOOL__G__PermAllowed;
    }
    return true;
}
bool func__Fault_GetInputWindow(uint32_t *uint32_t__minMv, uint32_t *uint32_t__maxMv);
bool func__Fault_GetInputWindow(uint32_t *uint32_t__minMv, uint32_t *uint32_t__maxMv)
{
    if (uint32_t__minMv != NULL)
    {
        *uint32_t__minMv = 21000u;
    }
    if (uint32_t__maxMv != NULL)
    {
        *uint32_t__maxMv = 28000u;
    }
    return true;
}
bool func__Fault_GetAlarmParam(uint8_t uint8_t__paramId, uint32_t *uint32_t__value);
bool func__Fault_GetAlarmParam(uint8_t uint8_t__paramId, uint32_t *uint32_t__value)
{
    if (uint32_t__value == NULL)
    {
        return false;
    }
    /* [EN] Factory disconnect debounce (id 28). */
    *uint32_t__value = 150u;
    (void)uint8_t__paramId;
    return true;
}
void func__Fault_Set(fault_mask_t fault_mask_t__bits);
void func__Fault_Set(fault_mask_t fault_mask_t__bits)
{
    FAULT_MASK_T__G__Mask |= fault_mask_t__bits;
}
void func__Fault_Clear(fault_mask_t fault_mask_t__bits);
void func__Fault_Clear(fault_mask_t fault_mask_t__bits)
{
    FAULT_MASK_T__G__Mask &= (fault_mask_t)~fault_mask_t__bits;
}
fault_mask_t func__Fault_Get(void);
fault_mask_t func__Fault_Get(void)
{
    return FAULT_MASK_T__G__Mask;
}
bool func__Fault_IsBatteryAbsent(void);
bool func__Fault_IsBatteryAbsent(void)
{
    return BOOL__G__BatteryAbsent;
}
bool func__Fault_IsChannelBatteryAbsent(uint8_t uint8_t__channelIndex);
bool func__Fault_IsChannelBatteryAbsent(uint8_t uint8_t__channelIndex)
{
    return ((uint32_t)uint8_t__channelIndex < 2u)
               ? BOOL__G__ChannelAbsent[uint8_t__channelIndex]
               : false;
}
void func__Fault_OnSupervisionChange(void);
void func__Fault_OnSupervisionChange(void)
{
}
/* ==================== Fake Imbalance / Jitter / Diag ==================== */
void func__Imbalance_GetOutputs(imbalance_outputs_t *imbalance_outputs_t__outputs);
void func__Imbalance_GetOutputs(imbalance_outputs_t *imbalance_outputs_t__outputs)
{
    if (imbalance_outputs_t__outputs == NULL)
    {
        return;
    }
    imbalance_outputs_t__outputs->uint32_t__imbalanceMv    = 0u;
    imbalance_outputs_t__outputs->bool__episode            = false;
    imbalance_outputs_t__outputs->uint32_t__events         = 0u;
    imbalance_outputs_t__outputs->bool__latched            = false;
    imbalance_outputs_t__outputs->uint32_t__latchedCycles  = 0u;
    imbalance_outputs_t__outputs->bool__blockOutput        = false;
    imbalance_outputs_t__outputs->bool__chargingAllowed    = BOOL__G__ChargingAllowed;
    imbalance_outputs_t__outputs->bool__beepDue            = false;
    imbalance_outputs_t__outputs->bool__halvesMismatch     = false;
}
bool func__Jitter_ChannelTripped(uint8_t uint8_t__channel);
bool func__Jitter_ChannelTripped(uint8_t uint8_t__channel)
{
    (void)uint8_t__channel;
    return false;
}
void func__Jitter_ClearChannel(uint8_t uint8_t__channel);
void func__Jitter_ClearChannel(uint8_t uint8_t__channel)
{
    (void)uint8_t__channel;
}
void func__Diag_RecordChargeComplete(uint8_t uint8_t__channel);
void func__Diag_RecordChargeComplete(uint8_t uint8_t__channel)
{
    (void)uint8_t__channel;
}
/* ==================== Test driver ==================== */
static measurement_snapshot_t MEASUREMENT_SNAPSHOT_T__G__Snap;
/**
 * @brief  [EN] Healthy pack (both halves 12.5 V, well inside the charger's
 *              valid battery window), fresh charger module, and the input
 *              permission either present or absent from the very first pass.
 */
static void func__SetWorld(uint32_t uint32_t__startTick, bool bool__inputPermitted)
{
    UINT32_T__G__FakeTick     = uint32_t__startTick;
    UINT16_T__G__Duty[0]      = 0u;
    UINT16_T__G__Duty[1]      = 0u;
    BOOL__G__BootBlocked      = false;
    BOOL__G__PermValid        = true;
    BOOL__G__PermAllowed      = bool__inputPermitted;
    BOOL__G__InputPinHigh     = bool__inputPermitted;
    BOOL__G__BatteryAbsent    = false;
    BOOL__G__ChargingAllowed  = true;
    BOOL__G__ChannelAbsent[0] = false;
    BOOL__G__ChannelAbsent[1] = false;
    FAULT_MASK_T__G__Mask     = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv       =
        (bool__inputPermitted != false) ? 24000u : 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv    = 25000u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat12_mv    = 12500u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_low_mv  = 12500u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_high_mv = 12500u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.i_ch1_ma      = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.i_ch2_ma      = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.input_present = bool__inputPermitted;
    MEASUREMENT_SNAPSHOT_T__G__Snap.valid         = true;
    func__Charger_Init();
}
/**
 * @brief  [EN] Drive the production evaluate the way the control task does:
 *              one pass every 10 ms.
 */
static void func__RunMs(uint32_t uint32_t__milliseconds)
{
    uint32_t uint32_t__elapsed;
    for (uint32_t__elapsed = 0u;
         uint32_t__elapsed < uint32_t__milliseconds;
         uint32_t__elapsed += 10u)
    {
        UINT32_T__G__FakeTick += 10u;
        func__Charger_Evaluate(&MEASUREMENT_SNAPSHOT_T__G__Snap, APP_STATE_INPUT);
    }
}
/**
 * @brief  [EN] Step forward until a channel really pumps, and report the
 *              absolute millisecond it happened at. Zero means it never did.
 */
static uint32_t func__ScanForPumpMs(uint32_t uint32_t__maxMilliseconds)
{
    uint32_t uint32_t__elapsed;
    for (uint32_t__elapsed = 0u;
         uint32_t__elapsed < uint32_t__maxMilliseconds;
         uint32_t__elapsed += 10u)
    {
        UINT32_T__G__FakeTick += 10u;
        func__Charger_Evaluate(&MEASUREMENT_SNAPSHOT_T__G__Snap, APP_STATE_INPUT);
        if ((UINT16_T__G__Duty[0] > 0u) || (UINT16_T__G__Duty[1] > 0u))
        {
            return UINT32_T__G__FakeTick;
        }
    }
    return 0u;
}
/**
 * @brief  [EN] Publish the shared permission the way fault.c does: a valid
 *              frame inside the Schmitt band arms it, anything else - a frame
 *              that never arrived included - fails closed.
 */
static void func__SetInput(bool bool__permitted)
{
    BOOL__G__PermAllowed  = bool__permitted;
    BOOL__G__InputPinHigh = bool__permitted;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv       =
        (bool__permitted != false) ? 24000u : 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.input_present = bool__permitted;
}
int main(void)
{
    uint32_t uint32_t__pumpMs;
    uint32_t uint32_t__applied = 0u;
    printf("== Charger start host test ==\n");
    /*
     * 1) The pack is connected from power-on but the mains arrives five
     *    minutes later. The connection settle has long been served, so the
     *    ONLY thing that may hold the stage back is the input itself: the
     *    panel's settle knob (id 104, factory 15000 ms) must be served on
     *    the confirmed INPUT before the first pump, not on the battery.
     *    Measured before the fix: the stage pumped 10 ms after the
     *    permission appeared.
     */
    func__SetWorld(0u, false);
    func__RunMs(300000u);
    CHECK(UINT16_T__G__Duty[0] == 0u);
    func__SetInput(true);
    uint32_t__pumpMs = func__ScanForPumpMs(200000u);
    printf("1) pack from 0 ms, mains at 300000 ms : first pump at %u ms\n",
           (unsigned)uint32_t__pumpMs);
    CHECK(uint32_t__pumpMs != 0u);
    CHECK((uint32_t__pumpMs + 100u) >= 315000u);
    CHECK(uint32_t__pumpMs <= 316000u);
    /*
     * 2) Charging is running, the mains dips for a single 10 ms pass and
     *    comes back. User decision 2026-12-02: EVERY arrival of the input
     *    owes the full confirmation again, with no grace window, so the
     *    stage must stay at zero duty for the whole knob after the dip.
     */
    func__SetWorld(0u, true);
    func__RunMs(100000u);
    CHECK(UINT16_T__G__Duty[0] > 0u);
    func__SetInput(false);
    func__RunMs(10u);
    CHECK(UINT16_T__G__Duty[0] == 0u);
    func__SetInput(true);
    uint32_t__pumpMs = func__ScanForPumpMs(200000u);
    printf("2) 10 ms dip at 100000 ms : pumping again at %u ms\n",
           (unsigned)uint32_t__pumpMs);
    CHECK(uint32_t__pumpMs != 0u);
    CHECK((uint32_t__pumpMs + 100u) >= 115000u);
    CHECK(uint32_t__pumpMs <= 116000u);
    /*
     * 3) First power-up with the mains already there: the boot readiness
     *    gate holds the stage idle for its minute. The input confirmation
     *    must run IN PARALLEL with that minute - the board can see the input
     *    perfectly well while the gate is closed - so when the gate opens
     *    the only wait left is the pack's own connection settle. Guard: if
     *    the confirmation were stamped only after the gate released, this
     *    would land at 90000 ms instead of 75000 ms.
     */
    func__SetWorld(0u, true);
    BOOL__G__BootBlocked = true;
    func__RunMs(60000u);
    CHECK(UINT16_T__G__Duty[0] == 0u);
    BOOL__G__BootBlocked = false;
    uint32_t__pumpMs = func__ScanForPumpMs(60000u);
    printf("3) gate opens at 60000 ms, mains present since 0 : first pump at %u ms\n",
           (unsigned)uint32_t__pumpMs);
    CHECK(uint32_t__pumpMs != 0u);
    CHECK((uint32_t__pumpMs + 100u) >= 75000u);
    CHECK(uint32_t__pumpMs <= 76000u);
    /*
     * 4) The knob is the panel's own (id 104): set it to zero and both waits
     *    disappear, so a mains arrival pumps on the next pass again. Guard
     *    against a hard-coded second timer that the panel cannot reach.
     */
    func__SetWorld(0u, false);
    CHECK(func__Charger_SetLimitParam(CHG_LIMIT_PARAM_CONNECT_SETTLE_MS, 0u,
                                      &uint32_t__applied) == true);
    CHECK(uint32_t__applied == 0u);
    func__RunMs(300000u);
    func__SetInput(true);
    uint32_t__pumpMs = func__ScanForPumpMs(5000u);
    printf("4) settle knob 0 ms, mains at 300000 ms : first pump at %u ms\n",
           (unsigned)uint32_t__pumpMs);
    CHECK(uint32_t__pumpMs != 0u);
    CHECK(uint32_t__pumpMs <= 300100u);
    CHECK(func__Charger_SetLimitParam(CHG_LIMIT_PARAM_CONNECT_SETTLE_MS, 15000u,
                                      &uint32_t__applied) == true);
    CHECK(uint32_t__applied == 15000u);
    /*
     * 5) The existing flap-killer must survive: a pack that is not really
     *    there (half voltage outside the charger's valid window) keeps the
     *    connection stamp at zero, so a confirmed input alone never pumps.
     */
    func__SetWorld(0u, true);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_high_mv = 1000u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_low_mv  = 1000u;
    func__RunMs(60000u);
    printf("5) halves at 1000 mV with a confirmed input : duty %u / %u\n",
           (unsigned)UINT16_T__G__Duty[0], (unsigned)UINT16_T__G__Duty[1]);
    CHECK(UINT16_T__G__Duty[0] == 0u);
    CHECK(UINT16_T__G__Duty[1] == 0u);
    /*
     * 6) A frame that did not arrive confirms nothing. The permission
     *    publishes valid=false while the measurement is blind, so 20 s of
     *    blindness followed by sight must serve the whole knob from the
     *    moment the board can see again.
     */
    func__SetWorld(0u, true);
    BOOL__G__PermValid = false;
    func__RunMs(20000u);
    CHECK(UINT16_T__G__Duty[0] == 0u);
    BOOL__G__PermValid = true;
    uint32_t__pumpMs = func__ScanForPumpMs(60000u);
    printf("6) blind for 20000 ms from power-on : first pump at %u ms\n",
           (unsigned)uint32_t__pumpMs);
    CHECK(uint32_t__pumpMs != 0u);
    CHECK((uint32_t__pumpMs + 100u) >= 35000u);
    CHECK(uint32_t__pumpMs <= 36000u);
    /*
     * 7) The input comes back WHILE the boot readiness gate is still holding
     *    the stage idle, and the gate opens 20 s later. The confirmation must
     *    have been served during those 20 s - the board can see the input
     *    perfectly well while the stage is idle - so the gate opening pumps on
     *    the next pass. Guard on the placement of the stamp: if it were served
     *    only after the gate's early return, this would land at 105000 ms
     *    instead of 90010 ms, i.e. the boot window would stack a second wait
     *    on top of the pack's own settle.
     */
    func__SetWorld(0u, true);
    func__RunMs(50000u);
    CHECK(UINT16_T__G__Duty[0] > 0u);
    func__SetInput(false);
    func__RunMs(10u);
    CHECK(UINT16_T__G__Duty[0] == 0u);
    BOOL__G__BootBlocked = true;
    func__RunMs(19990u);                 /* gate holds until 70000 ms */
    func__SetInput(true);                /* mains back, gate still closed */
    func__RunMs(20000u);                 /* 20 s of confirmed input, still idle */
    CHECK(UINT16_T__G__Duty[0] == 0u);
    BOOL__G__BootBlocked = false;
    uint32_t__pumpMs = func__ScanForPumpMs(40000u);
    printf("7) input back at 70000 ms, gate opens at 90000 ms : first pump at %u ms\n",
           (unsigned)uint32_t__pumpMs);
    CHECK(uint32_t__pumpMs != 0u);
    CHECK((uint32_t__pumpMs + 100u) >= 90000u);
    CHECK(uint32_t__pumpMs <= 91000u);
    printf("checks: %d, fails: %d\n", INT32_T__G__Checks, INT32_T__G__Fails);
    return (INT32_T__G__Fails == 0) ? 0 : 1;
}
