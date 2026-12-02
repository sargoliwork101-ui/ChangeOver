/**
 * @file    host_test_ui_beep.c
 * @brief   [EN] Host test for the PRODUCTION ui_led.c + ui_buzzer.c: the
 *              empty-pack announcement must stay ONE bounded beep instead of
 *              turning into an endless tone. Bench report 2026-11-20: "the
 *              same continuous beep is still there in the practical test".
 * @note    [EN] No board, no RTOS, no HAL. A fake kernel clock, a GPIO
 *              recorder that measures how long the buzzer pin stayed high,
 *              and stubs for the modules the UI asks for its faces. The two
 *              production files are compiled exactly as the firmware builds
 *              them, so every assertion below is about the real code.
 */
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include "ui_led.h"
#include "ui_buzzer.h"
#include "app_config.h"
#include "bsp_gpio.h"
#include "bsp_iwdg.h"
#include "modules_enable.h"
#include "measurement.h"
#include "cmsis_os2.h"
#if MODULE_FAULT
#include "fault.h"
#endif
#if MODULE_CHARGER
#include "charger.h"
#endif
#if MODULE_IMBALANCE
#include "imbalance.h"
#endif
#if MODULE_CHANGEOVER
#include "changeover.h"
#endif
/* ==================== Check helper ==================== */
static unsigned int UINT32_T__G__Checks = 0u;
static unsigned int UINT32_T__G__Fails = 0u;
#define CHECK(cond) do { \
        UINT32_T__G__Checks++; \
        if (!(cond)) { UINT32_T__G__Fails++; \
            printf("FAIL line %d: %s\n", __LINE__, #cond); } \
    } while (0)
/* ==================== Application configuration ==================== */
const app_config_t APP_CONFIG =
{
    150u,
    150u,
    100u,
    20u,
    100u
};
/* ==================== Fake kernel clock ==================== */
static uint32_t UINT32_T__G__NowMs = 0u;
uint32_t osKernelGetTickCount(void);
uint32_t osKernelGetTickCount(void)
{
    return UINT32_T__G__NowMs;
}
uint32_t osKernelGetTickFreq(void);
uint32_t osKernelGetTickFreq(void)
{
    return 1000u;
}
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
osStatus_t osDelay(uint32_t uint32_t__ticks);
osStatus_t osDelay(uint32_t uint32_t__ticks)
{
    (void)uint32_t__ticks;
    return osOK;
}
/* ==================== GPIO recorder ==================== */
/**
 * @brief  [EN] Buzzer pin level plus the timing derived from it: how long the
 *              pin has been high in total, and the longest unbroken high run.
 *              A run longer than one announcement is the field symptom.
 */
static bool BOOL__G__BuzzerLevel = false;
static uint32_t UINT32_T__G__BuzzerLastChangeMs = 0u;
static uint32_t UINT32_T__G__BuzzerHighMs = 0u;
static uint32_t UINT32_T__G__BuzzerRunMs = 0u;
static uint32_t UINT32_T__G__BuzzerLongestRunMs = 0u;
static uint32_t UINT32_T__G__BuzzerFallingEdges = 0u;
static bool BOOL__G__GreenLevel = false;
static bool BOOL__G__RedLevel = false;
static bool BOOL__G__YellowLevel = false;
static void func__Test_BuzzerRecord(bool bool__level)
{
    uint32_t uint32_t__segmentMs = UINT32_T__G__NowMs - UINT32_T__G__BuzzerLastChangeMs;
    if (BOOL__G__BuzzerLevel != false)
    {
        UINT32_T__G__BuzzerHighMs += uint32_t__segmentMs;
        UINT32_T__G__BuzzerRunMs += uint32_t__segmentMs;
        if (UINT32_T__G__BuzzerRunMs > UINT32_T__G__BuzzerLongestRunMs)
        {
            UINT32_T__G__BuzzerLongestRunMs = UINT32_T__G__BuzzerRunMs;
        }
    }
    if ((BOOL__G__BuzzerLevel != false) && (bool__level == false))
    {
        UINT32_T__G__BuzzerFallingEdges++;
        UINT32_T__G__BuzzerRunMs = 0u;
    }
    BOOL__G__BuzzerLevel = bool__level;
    UINT32_T__G__BuzzerLastChangeMs = UINT32_T__G__NowMs;
}
static void func__Test_BuzzerClose(void)
{
    func__Test_BuzzerRecord(false);
}
void func__BspGpio_Write(bsp_gpio_id_t bsp_gpio_id_t__id, bool bool__asserted)
{
    if (bsp_gpio_id_t__id == BSP_GPIO_BUZZER)
    {
        func__Test_BuzzerRecord(bool__asserted);
    }
    else if (bsp_gpio_id_t__id == BSP_GPIO_LED_GREEN)
    {
        BOOL__G__GreenLevel = bool__asserted;
    }
    else if (bsp_gpio_id_t__id == BSP_GPIO_LED_RED)
    {
        BOOL__G__RedLevel = bool__asserted;
    }
    else if (bsp_gpio_id_t__id == BSP_GPIO_LED_YELLOW)
    {
        BOOL__G__YellowLevel = bool__asserted;
    }
    else
    {
        /* [EN] The power-path pins are not part of this test. */
    }
}
void func__BspGpio_Init(void)
{
}
void func__BspIwdg_CheckIn(bsp_iwdg_slot_t bsp_iwdg_slot_t__slot,
                           uint32_t uint32_t__nowMs)
{
    (void)bsp_iwdg_slot_t__slot;
    (void)uint32_t__nowMs;
}
/* ==================== Module face stubs ==================== */
#if MODULE_FAULT
static fault_mask_t FAULT_MASK_T__G__TestFaults = FAULT_NONE;
fault_mask_t func__Fault_Get(void)
{
    return FAULT_MASK_T__G__TestFaults;
}
bool func__Fault_GetInputWindow(uint32_t *uint32_t__minMv,
                                uint32_t *uint32_t__maxMv)
{
    *uint32_t__minMv = FAULT_INPUT_PRESENT_MIN_MV;
    *uint32_t__maxMv = FAULT_INPUT_PRESENT_MAX_MV;
    return true;
}
bool func__Fault_GetInputPermission(bool *bool__snapshotValid,
                                    bool *bool__permitted)
{
    *bool__snapshotValid = true;
    *bool__permitted = false;
    return true;
}
/*
 * [EN] Boot readiness verdict the UI must draw. READY is the default so every
 *      scenario test above keeps measuring the scenario it was written for.
 */
static fault_boot_gate_t FAULT_BOOT_GATE_T__G__TestGate = FAULT_BOOT_READY;
fault_boot_gate_t func__Fault_BootGate(void)
{
    return FAULT_BOOT_GATE_T__G__TestGate;
}
#endif
#if MODULE_CHARGER
bool func__Charger_IsAnyChannelActive(void)
{
    return false;
}
bool func__Charger_IsAnyChannelInThermalRest(void)
{
    return false;
}
bool func__Charger_IsChargeComplete(void)
{
    return false;
}
uint8_t func__Charger_DeadMask(void)
{
    return 0u;
}
void func__Charger_DeadFaceShape(uint32_t *uint32_t__beepPeriodMs,
                                 uint32_t *uint32_t__beepLenMs,
                                 uint32_t *uint32_t__blinkPeriodMs,
                                 uint32_t *uint32_t__blinkDutyPct)
{
    *uint32_t__beepPeriodMs = 1000u;
    *uint32_t__beepLenMs = 200u;
    *uint32_t__blinkPeriodMs = 1000u;
    *uint32_t__blinkDutyPct = 50u;
}
void func__Charger_DeadBeepPattern(uint32_t *uint32_t__beepCount,
                                   uint32_t *uint32_t__beepGapMs)
{
    *uint32_t__beepCount = 1u;
    *uint32_t__beepGapMs = 100u;
}
#endif
#if MODULE_IMBALANCE
void func__Imbalance_GetOutputs(imbalance_outputs_t *imbalance_outputs_t__outputs)
{
    imbalance_outputs_t__outputs->bool__latched = false;
    imbalance_outputs_t__outputs->bool__episode = false;
    imbalance_outputs_t__outputs->bool__beepDue = false;
    imbalance_outputs_t__outputs->bool__blockOutput = false;
}
bool func__Imbalance_GetParam(uint8_t uint8_t__paramId,
                              uint32_t *uint32_t__value)
{
    (void)uint8_t__paramId;
    *uint32_t__value = 1000u;
    return true;
}
#endif
#if MODULE_CHANGEOVER
bool func__Changeover_GetParam(uint8_t uint8_t__paramId,
                               uint32_t *uint32_t__value)
{
    (void)uint8_t__paramId;
    *uint32_t__value = 1000u;
    return true;
}
bool func__Changeover_WeakVerdictActive(void)
{
    return false;
}
bool func__Changeover_PathBlocked(void)
{
    return false;
}
#endif
/* ==================== Scenario driver ==================== */
static measurement_snapshot_t MEASUREMENT_SNAPSHOT_T__G__Snap;
static void func__Test_SnapshotReset(void)
{
    MEASUREMENT_SNAPSHOT_T__G__Snap.valid = false;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat12_mv = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_low_mv = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_high_mv = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.i_ch1_ma = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.i_ch2_ma = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.input_present = false;
}
static void func__Test_BatteryOnly(bool bool__valid, uint32_t uint32_t__batteryMv)
{
    func__Test_SnapshotReset();
    MEASUREMENT_SNAPSHOT_T__G__Snap.valid = bool__valid;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = uint32_t__batteryMv;
}
/**
 * @brief  [EN] Zero the measurement only: the fake clock keeps running and the
 *              UI keeps its own state, so a scenario can time one phase of a
 *              longer story (announcement, real recovery, next announcement).
 */
static void func__Test_MeasureOnlyReset(void)
{
    func__Test_BuzzerClose();
    UINT32_T__G__BuzzerHighMs = 0u;
    UINT32_T__G__BuzzerRunMs = 0u;
    UINT32_T__G__BuzzerLongestRunMs = 0u;
    UINT32_T__G__BuzzerFallingEdges = 0u;
}
static void func__Test_MeasureReset(void)
{
    func__Test_BuzzerClose();
    UINT32_T__G__NowMs = 0u;
    BOOL__G__BuzzerLevel = false;
    UINT32_T__G__BuzzerLastChangeMs = 0u;
    UINT32_T__G__BuzzerHighMs = 0u;
    UINT32_T__G__BuzzerRunMs = 0u;
    UINT32_T__G__BuzzerLongestRunMs = 0u;
    UINT32_T__G__BuzzerFallingEdges = 0u;
    BOOL__G__GreenLevel = false;
    BOOL__G__RedLevel = false;
    BOOL__G__YellowLevel = false;
#if MODULE_FAULT
    FAULT_MASK_T__G__TestFaults = FAULT_NONE;
    FAULT_BOOT_GATE_T__G__TestGate = FAULT_BOOT_READY;
#endif
    func__Test_SnapshotReset();
    func__Ui_Init();
    UINT32_T__G__NowMs = 0u;
    UINT32_T__G__BuzzerLastChangeMs = 0u;
}
/**
 * @brief  [EN] Run the UI task for a number of 10 ms ticks, exactly like
 *              task_ui.c does, and return nothing: the GPIO recorder keeps the
 *              timing. The caller supplies the pack voltage of every tick.
 */
static void func__Test_RunTicks(uint32_t uint32_t__ticks,
                                bool bool__valid,
                                uint32_t uint32_t__batteryMv)
{
    uint32_t uint32_t__index;
    for (uint32_t__index = 0u; uint32_t__index < uint32_t__ticks; uint32_t__index++)
    {
        func__Test_BatteryOnly(bool__valid, uint32_t__batteryMv);
        func__Ui_Tick(&MEASUREMENT_SNAPSHOT_T__G__Snap);
        UINT32_T__G__NowMs += UI_TICK_MS;
    }
}
/**
 * @brief  [EN] Move the fake clock to one exact millisecond and run a single UI
 *              tick there, so a lamp pattern anchored on the absolute clock can
 *              be sampled at a chosen phase. The clock only ever moves forward.
 */
static void func__Test_TickAt(uint32_t uint32_t__nowMs,
                              uint32_t uint32_t__batteryMv)
{
    func__Test_BuzzerClose();
    UINT32_T__G__NowMs = uint32_t__nowMs;
    func__Test_BatteryOnly(true, uint32_t__batteryMv);
    func__Ui_Tick(&MEASUREMENT_SNAPSHOT_T__G__Snap);
}
/* ==================== Battery voltage fixtures ==================== */
/*
 * [EN] The discharge map is UI_BAT_V_MIN_MV..UI_BAT_V_MAX_MV, so with the
 *      factory numbers one percent is exactly 80 mV: 21050 mV reads 0 %,
 *      21200 mV reads 2 %, 25000 mV reads 50 %. The bench pack sat around
 *      21.1 V, i.e. right on the 0 %/1 % edge.
 *      RECOVERED must read ABOVE the whole ladder (the start band, id 50, is
 *      40 % = 24200 mV on this map): a rebound that still lands inside a beep
 *      band is a load that was shed, not a pack that recovered, and the ladder
 *      deliberately refuses to move back down for it.
 */
#define TEST_MV_CRITICAL   21050u
#define TEST_MV_ABOVE_EXIT 21200u
#define TEST_MV_RECOVERED  25000u
/*
 * [EN] The announcement of the critical band: ids 56/57/58 give a 10 s period
 *      with one 10 s beep, i.e. a 100 % duty window, and id 61 makes it a
 *      one-shot of the same 10 s. Those numbers are the firmware defaults and
 *      are the reference for every bound below.
 */
#define TEST_CRIT_TONE_MS  10000u
/*
 * [EN] Tolerance of every bound below: switching from one pattern to another
 *      costs at most the buzzer jitter guard (UI_BUZZER_PATTERN_STABLE_MS,
 *      which holds the adopted pattern while a new request proves itself) plus
 *      two task ticks of sampling. The defects measured in milliseconds per
 *      minute, so this window changes nothing about what is caught.
 */
#define TEST_BOUND_ALLOW_MS (UI_BUZZER_PATTERN_STABLE_MS + (UI_TICK_MS * 2u))
int main(void)
{
    /* 1) Design reference: a pack that stays empty announces itself with ONE
          10 s tone and then keeps quiet. This must hold before and after the
          fix, so the fix cannot be "make the critical band silent". */
    {
        func__Test_MeasureReset();
        func__Test_RunTicks(6000u, true, TEST_MV_CRITICAL);
        func__Test_BuzzerClose();
        printf("steady empty pack: high %u ms, longest run %u ms, edges %u\n",
               (unsigned int)UINT32_T__G__BuzzerHighMs,
               (unsigned int)UINT32_T__G__BuzzerLongestRunMs,
               (unsigned int)UINT32_T__G__BuzzerFallingEdges);
        CHECK(UINT32_T__G__BuzzerHighMs <= (TEST_CRIT_TONE_MS + TEST_BOUND_ALLOW_MS));
        CHECK(UINT32_T__G__BuzzerHighMs >= (TEST_CRIT_TONE_MS - TEST_BOUND_ALLOW_MS));
        CHECK(UINT32_T__G__BuzzerLongestRunMs <= (TEST_CRIT_TONE_MS + TEST_BOUND_ALLOW_MS));
    }
    /* 2) Bench defect: the pack voltage wobbles across the 0 %/1 % edge, which
          needs only 150 mV here (0 % ends at 21079 mV, 1 % starts at 21160 mV).
          The one-shot latch used to be cleared by ONE tick outside the band, so
          every wobble re-armed a fresh 10 s tone and the beep never ended. */
    {
        uint32_t uint32_t__index;
        func__Test_MeasureReset();
        for (uint32_t__index = 0u; uint32_t__index < 6000u; uint32_t__index++)
        {
            uint32_t uint32_t__mv =
                ((uint32_t__index % 20u) < 10u) ? TEST_MV_CRITICAL : TEST_MV_ABOVE_EXIT;
            func__Test_RunTicks(1u, true, uint32_t__mv);
        }
        func__Test_BuzzerClose();
        printf("wobbling empty pack: high %u ms of 60000 ms, longest run %u ms\n",
               (unsigned int)UINT32_T__G__BuzzerHighMs,
               (unsigned int)UINT32_T__G__BuzzerLongestRunMs);
        CHECK(UINT32_T__G__BuzzerHighMs <= (TEST_CRIT_TONE_MS + TEST_BOUND_ALLOW_MS));
        CHECK(UINT32_T__G__BuzzerLongestRunMs <= (TEST_CRIT_TONE_MS + TEST_BOUND_ALLOW_MS));
    }
    /* 3) Bench defect, second route: one missing measurement frame. The invalid
          snapshot used to clear the same latch, so a 10 ms data gap restarted
          the 10 s tone. Missing data is not evidence that the pack recovered. */
    {
        uint32_t uint32_t__index;
        func__Test_MeasureReset();
        for (uint32_t__index = 0u; uint32_t__index < 120u; uint32_t__index++)
        {
            func__Test_RunTicks(49u, true, TEST_MV_CRITICAL);
            func__Test_RunTicks(1u, false, 0u);
        }
        func__Test_BuzzerClose();
        printf("empty pack with data gaps: high %u ms of 60000 ms, longest run %u ms\n",
               (unsigned int)UINT32_T__G__BuzzerHighMs,
               (unsigned int)UINT32_T__G__BuzzerLongestRunMs);
        CHECK(UINT32_T__G__BuzzerHighMs <= (TEST_CRIT_TONE_MS + TEST_BOUND_ALLOW_MS));
    }
    /* 4) The other side of the contract: a REAL recovery must still re-arm the
          announcement, so the fix may not turn the one-shot into "once ever".
          Real means the pack reads above the whole ladder (TEST_MV_RECOVERED),
          not merely one band quieter than it was.
          The clock and the UI state run straight through all three phases. */
    {
        func__Test_MeasureReset();
        func__Test_RunTicks(1500u, true, TEST_MV_CRITICAL);
        func__Test_BuzzerClose();
        CHECK(UINT32_T__G__BuzzerHighMs <= (TEST_CRIT_TONE_MS + TEST_BOUND_ALLOW_MS));
        func__Test_RunTicks(3000u, true, TEST_MV_RECOVERED);
        func__Test_MeasureOnlyReset();
        func__Test_RunTicks(1500u, true, TEST_MV_CRITICAL);
        func__Test_BuzzerClose();
        printf("re-armed after a real recovery: high %u ms, longest run %u ms\n",
               (unsigned int)UINT32_T__G__BuzzerHighMs,
               (unsigned int)UINT32_T__G__BuzzerLongestRunMs);
        CHECK(UINT32_T__G__BuzzerHighMs >= (TEST_CRIT_TONE_MS - TEST_BOUND_ALLOW_MS));
        CHECK(UINT32_T__G__BuzzerHighMs <= (TEST_CRIT_TONE_MS + TEST_BOUND_ALLOW_MS));
    }
    /* 5) Band-boundary jitter straight at the buzzer service: the 20 % edge asks
          for the double band and the triple band in alternation. The service
          used to treat every change as a new cycle and re-anchor it to "now",
          and elapsed zero is always inside the first beep, so the pin never
          came back low. Two patterns that each have silent gaps must produce
          silence. */
    {
        uint32_t uint32_t__index;
        uint32_t uint32_t__lowSamples = 0u;
        func__Test_MeasureReset();
        for (uint32_t__index = 0u; uint32_t__index < 500u; uint32_t__index++)
        {
            if ((uint32_t__index % 2u) == 0u)
            {
                func__Ui_Buzzer_SetDutyWindowMs(2100u);
                (void)func__Ui_Buzzer_Tick(60000u, 4u, 2u, 100u);
            }
            else
            {
                func__Ui_Buzzer_SetDutyWindowMs(6200u);
                (void)func__Ui_Buzzer_Tick(20000u, 31u, 3u, 100u);
            }
            if (BOOL__G__BuzzerLevel == false)
            {
                uint32_t__lowSamples++;
            }
            UINT32_T__G__NowMs += UI_TICK_MS;
        }
        printf("alternating band patterns: low samples %u of 500\n",
               (unsigned int)uint32_t__lowSamples);
        CHECK(uint32_t__lowSamples > 0u);
    }
    /* 6) The user's own bench configuration (2026-11-20): the full-charge
          ceiling (id 75) is set down to its clamp floor of 25000 mV, so on the
          21000..25000 map ONE PERCENT IS 40 mV and the whole three-beep band
          (1..10 %) is 360 mV wide. A pack wobbling 100 mV around the 10 % edge
          therefore crosses a decision edge every half cycle, and the half cycle
          here is 500 ms - longer than the buzzer's own 200 ms pattern guard, so
          the guard alone cannot hold it: each side is adopted in turn, each
          adoption re-anchors the pattern, and every pattern starts with a beep.
          A decision may only move to a QUIETER band after the evidence held. */
    {
        uint32_t uint32_t__appliedMv = 0u;
        uint32_t uint32_t__half;
        func__Test_MeasureReset();
        CHECK(func__Ui_SetAlarmParam(UI_ALARM_PARAM_PCT_VMAX_MV, 25000u,
                                     &uint32_t__appliedMv) == true);
        CHECK(uint32_t__appliedMv == 25000u);
        /* 21350 mV reads 8 % (three-beep band), 21450 mV reads 11 % (two-beep
           band): a 100 mV wobble is a band change on this map. */
        CHECK(func__Ui_BatteryVoltageToPercent(21350u) == 8u);
        CHECK(func__Ui_BatteryVoltageToPercent(21450u) == 11u);
        for (uint32_t__half = 0u; uint32_t__half < 120u; uint32_t__half++)
        {
            uint32_t uint32_t__mv =
                ((uint32_t__half % 2u) == 0u) ? 21350u : 21450u;
            func__Test_RunTicks(50u, true, uint32_t__mv);
        }
        func__Test_BuzzerClose();
        printf("10%% edge wobble on the 25 V map: high %u ms of 60000 ms, "
               "longest run %u ms, edges %u\n",
               (unsigned int)UINT32_T__G__BuzzerHighMs,
               (unsigned int)UINT32_T__G__BuzzerLongestRunMs,
               (unsigned int)UINT32_T__G__BuzzerFallingEdges);
        /* The three-beep band is three 2 s beeps with 100 ms gaps in a 20 s
           period, so no unbroken tone may be longer than one beep, and the
           gaps must exist. */
        CHECK(UINT32_T__G__BuzzerLongestRunMs <= (2000u + TEST_BOUND_ALLOW_MS));
        CHECK(UINT32_T__G__BuzzerFallingEdges >= 6u);
        CHECK(UINT32_T__G__BuzzerHighMs <= 20000u);
        /* The map is a live setting: put the factory ceiling back. */
        CHECK(func__Ui_SetAlarmParam(UI_ALARM_PARAM_PCT_VMAX_MV, UI_BAT_V_MAX_MV,
                                     &uint32_t__appliedMv) == true);
    }
    /* 7) The same compressed map at the EMPTY edge: 21020 mV reads 0 % and
          21100 mV reads 2 %, so a 80 mV wobble crosses the critical edge. The
          announcement must stay one bounded tone here too. */
    {
        uint32_t uint32_t__appliedMv = 0u;
        uint32_t uint32_t__half;
        func__Test_MeasureReset();
        CHECK(func__Ui_SetAlarmParam(UI_ALARM_PARAM_PCT_VMAX_MV, 25000u,
                                     &uint32_t__appliedMv) == true);
        CHECK(func__Ui_BatteryVoltageToPercent(21020u) == 0u);
        CHECK(func__Ui_BatteryVoltageToPercent(21100u) == 2u);
        for (uint32_t__half = 0u; uint32_t__half < 600u; uint32_t__half++)
        {
            uint32_t uint32_t__mv =
                ((uint32_t__half % 2u) == 0u) ? 21020u : 21100u;
            func__Test_RunTicks(10u, true, uint32_t__mv);
        }
        func__Test_BuzzerClose();
        printf("empty edge wobble on the 25 V map: high %u ms of 60000 ms, "
               "longest run %u ms\n",
               (unsigned int)UINT32_T__G__BuzzerHighMs,
               (unsigned int)UINT32_T__G__BuzzerLongestRunMs);
        CHECK(UINT32_T__G__BuzzerHighMs <= (TEST_CRIT_TONE_MS + TEST_BOUND_ALLOW_MS));
        CHECK(func__Ui_SetAlarmParam(UI_ALARM_PARAM_PCT_VMAX_MV, UI_BAT_V_MAX_MV,
                                     &uint32_t__appliedMv) == true);
    }
    /* 8) The loop the bench actually reported (2026-11-20), and the reason a
          TIME hold cannot fix it: the Wi-Fi module is switched off BECAUSE the
          pack reads below its cutoff percent, and shedding that load lets the
          terminal voltage rise - here 21100 mV (2 %, three beeps) to 21400 mV
          (10 %, two beeps). The rise is real and it lasts as long as the module
          stays off, i.e. far longer than any debounce window, so a timer only
          postpones the flip. The announcement must not read a load it shed as
          evidence that the pack recovered: while running on battery the ladder
          moves to a WORSE band on the tick it is asked, and it only becomes
          QUIETER again when the pack reads above the whole ladder (or the
          scenario changes), which a 300 mV rebound never does. */
    {
        uint32_t uint32_t__appliedMv = 0u;
        func__Test_MeasureReset();
        CHECK(func__Ui_SetAlarmParam(UI_ALARM_PARAM_PCT_VMAX_MV, 25000u,
                                     &uint32_t__appliedMv) == true);
        CHECK(func__Ui_BatteryVoltageToPercent(21100u) == 2u);
        CHECK(func__Ui_BatteryVoltageToPercent(21400u) == 10u);
        /* Phase A: three-beep band under load, one full 20 s period. */
        func__Test_RunTicks(2000u, true, 21100u);
        /* Phase B: the module is off, the pack reads 300 mV higher for a whole
           minute - 30x longer than the hold the previous revision used. Only
           the measurement window restarts here: the clock and the UI state run
           straight through, because the story is one continuous discharge. */
        func__Test_MeasureOnlyReset();
        func__Test_RunTicks(6000u, true, 21400u);
        func__Test_BuzzerClose();
        printf("load shed for 60 s on the 25 V map: high %u ms of 60000 ms, "
               "longest run %u ms, edges %u\n",
               (unsigned int)UINT32_T__G__BuzzerHighMs,
               (unsigned int)UINT32_T__G__BuzzerLongestRunMs,
               (unsigned int)UINT32_T__G__BuzzerFallingEdges);
        /* The two-beep band is two 1 s beeps in a 60 s period (2.1 s high, no
           tone longer than 1 s). The three-beep band is three 2 s beeps in a
           20 s period (about 6.2 s high per period). Holding the ladder means
           the pin keeps the THREE-beep shape for the whole minute. */
        CHECK(UINT32_T__G__BuzzerHighMs >= 12000u);
        CHECK(UINT32_T__G__BuzzerLongestRunMs >= (2000u - TEST_BOUND_ALLOW_MS));
        CHECK(UINT32_T__G__BuzzerLongestRunMs <= (2000u + TEST_BOUND_ALLOW_MS));
        CHECK(UINT32_T__G__BuzzerFallingEdges >= 4u);
        CHECK(func__Ui_SetAlarmParam(UI_ALARM_PARAM_PCT_VMAX_MV, UI_BAT_V_MAX_MV,
                                     &uint32_t__appliedMv) == true);
    }
    /* 9) Boot readiness, CHECKING face (user order 2026-12-01): while the gate
          is still gathering evidence the panel must stay silent. This is the
          very pack and the very minute test 1 measures a 10 s announcement on,
          so silence here can only come from the gate holding the scenario
          back - the one-shot tone is not spent by anything else. */
    {
        func__Test_MeasureReset();
        FAULT_BOOT_GATE_T__G__TestGate = FAULT_BOOT_CHECKING;
        func__Test_RunTicks(6000u, true, TEST_MV_CRITICAL);
        func__Test_BuzzerClose();
        printf("checking face, one continuous minute: high %u ms, edges %u\n",
               (unsigned int)UINT32_T__G__BuzzerHighMs,
               (unsigned int)UINT32_T__G__BuzzerFallingEdges);
        CHECK(UINT32_T__G__BuzzerHighMs == 0u);
        CHECK(UINT32_T__G__BuzzerFallingEdges == 0u);
    }
    /* 9b) The lamp walk itself (user order 2026-12-01, second message: the walk
           runs BACK TO BACK for the whole wait, with no dark gap - the operator
           must see a board that is working, not a board that looks switched
           off): RED -> YELLOW -> GREEN, 500 ms each, and the next walk starts
           the moment the green lamp ends. Sampled at exact phases of the
           absolute clock, which is what makes it non-blocking: no pass waits
           for a lamp. */
    {
        uint32_t uint32_t__ms;
        uint32_t uint32_t__darkSamples = 0u;
        func__Test_MeasureReset();
        FAULT_BOOT_GATE_T__G__TestGate = FAULT_BOOT_CHECKING;
        func__Test_TickAt(0u, TEST_MV_CRITICAL);
        CHECK(BOOL__G__RedLevel == true);
        CHECK(BOOL__G__YellowLevel == false);
        CHECK(BOOL__G__GreenLevel == false);
        func__Test_TickAt(490u, TEST_MV_CRITICAL);
        CHECK(BOOL__G__RedLevel == true);
        func__Test_TickAt(500u, TEST_MV_CRITICAL);
        CHECK(BOOL__G__RedLevel == false);
        CHECK(BOOL__G__YellowLevel == true);
        CHECK(BOOL__G__GreenLevel == false);
        func__Test_TickAt(990u, TEST_MV_CRITICAL);
        CHECK(BOOL__G__YellowLevel == true);
        func__Test_TickAt(1000u, TEST_MV_CRITICAL);
        CHECK(BOOL__G__RedLevel == false);
        CHECK(BOOL__G__YellowLevel == false);
        CHECK(BOOL__G__GreenLevel == true);
        func__Test_TickAt(1490u, TEST_MV_CRITICAL);
        CHECK(BOOL__G__GreenLevel == true);
        /* The very next tick starts the walk again: no dark gap between rounds. */
        func__Test_TickAt(1500u, TEST_MV_CRITICAL);
        CHECK(BOOL__G__RedLevel == true);
        CHECK(BOOL__G__YellowLevel == false);
        CHECK(BOOL__G__GreenLevel == false);
        func__Test_TickAt(2000u, TEST_MV_CRITICAL);
        CHECK(BOOL__G__YellowLevel == true);
        /* The whole first minute, sampled every task tick: exactly one lamp is
           on at every sample, so the wait is visibly a blink and never a dark
           panel. This is the check the once-per-minute walk failed. */
        func__Test_MeasureReset();
        FAULT_BOOT_GATE_T__G__TestGate = FAULT_BOOT_CHECKING;
        for (uint32_t__ms = 0u;
             uint32_t__ms < FAULT_BOOT_MIN_CHECK_MS;
             uint32_t__ms += UI_TICK_MS)
        {
            func__Test_TickAt(uint32_t__ms, TEST_MV_CRITICAL);
            if ((BOOL__G__RedLevel == false) &&
                (BOOL__G__YellowLevel == false) &&
                (BOOL__G__GreenLevel == false))
            {
                uint32_t__darkSamples++;
            }
        }
        printf("checking face, the whole first minute: dark samples %u of %u\n",
               (unsigned int)uint32_t__darkSamples,
               (unsigned int)(FAULT_BOOT_MIN_CHECK_MS / UI_TICK_MS));
        CHECK(uint32_t__darkSamples == 0u);
        func__Test_BuzzerClose();
        CHECK(UINT32_T__G__BuzzerHighMs == 0u);
    }
    /* 9c) The blink has NO CEILING (user order 2026-12-01, third message: it
           keeps blinking until the board is ready). Five minutes with no
           evidence at all: not one dark sample, and still not one beep - the
           wait is open-ended, the announcement is not owed until the verdict. */
    {
        uint32_t uint32_t__ms;
        uint32_t uint32_t__darkSamples = 0u;
        func__Test_MeasureReset();
        FAULT_BOOT_GATE_T__G__TestGate = FAULT_BOOT_CHECKING;
        for (uint32_t__ms = 0u; uint32_t__ms < (5u * 60000u);
             uint32_t__ms += UI_TICK_MS)
        {
            func__Test_TickAt(uint32_t__ms, TEST_MV_CRITICAL);
            if ((BOOL__G__RedLevel == false) &&
                (BOOL__G__YellowLevel == false) &&
                (BOOL__G__GreenLevel == false))
            {
                uint32_t__darkSamples++;
            }
        }
        func__Test_BuzzerClose();
        printf("checking face, five minutes with no evidence: dark samples %u "
               "of %u, buzzer high %u ms\n",
               (unsigned int)uint32_t__darkSamples,
               (unsigned int)((5u * 60000u) / UI_TICK_MS),
               (unsigned int)UINT32_T__G__BuzzerHighMs);
        CHECK(uint32_t__darkSamples == 0u);
        CHECK(UINT32_T__G__BuzzerHighMs == 0u);
    }
    /* 9d) The readiness face belongs to the start-up, and to the whole of it:
           after the dark state the walk COMES BACK (the board has still not
           started working, user order 2026-12-01, third message), and once the
           board is READY the face is over for that power session - no walk and
           no second beep, however long the session runs. */
    {
        uint32_t uint32_t__ms;
        uint32_t uint32_t__walkSamples = 0u;
        func__Test_MeasureReset();
        FAULT_BOOT_GATE_T__G__TestGate = FAULT_BOOT_CHECKING;
        func__Test_TickAt(0u, TEST_MV_CRITICAL);
        CHECK(BOOL__G__RedLevel == true);
        FAULT_BOOT_GATE_T__G__TestGate = FAULT_BOOT_DEEP_DISCHARGE;
        func__Test_TickAt(1000u, TEST_MV_CRITICAL);
        CHECK(BOOL__G__RedLevel == false);
        CHECK(BOOL__G__YellowLevel == false);
        CHECK(BOOL__G__GreenLevel == false);
        /* Back to checking on the same power session: the walk resumes. */
        FAULT_BOOT_GATE_T__G__TestGate = FAULT_BOOT_CHECKING;
        func__Test_TickAt(3000u, TEST_MV_CRITICAL);
        CHECK(BOOL__G__RedLevel == true);
        func__Test_TickAt(3500u, TEST_MV_CRITICAL);
        CHECK(BOOL__G__YellowLevel == true);
        /* Ready: one beep, then the panel belongs to the scenarios for good. */
        FAULT_BOOT_GATE_T__G__TestGate = FAULT_BOOT_READY;
        func__Test_MeasureOnlyReset();
        func__Test_RunTicks(40u, true, TEST_MV_RECOVERED);
        func__Test_BuzzerClose();
        CHECK((UINT32_T__G__BuzzerHighMs + TEST_BOUND_ALLOW_MS) >= UI_BOOT_BEEP_MS);
        CHECK(UINT32_T__G__BuzzerHighMs <= (UI_BOOT_BEEP_MS + TEST_BOUND_ALLOW_MS));
        CHECK(UINT32_T__G__BuzzerFallingEdges == 1u);
        /* Two more minutes of steady READY: the walk must never be drawn again
           (its red lamp is the fingerprint - the recovered-pack face keeps red
           off) and the beep must never sound again. */
        func__Test_MeasureOnlyReset();
        for (uint32_t__ms = 10000u; uint32_t__ms < 130000u;
             uint32_t__ms += UI_TICK_MS)
        {
            func__Test_TickAt(uint32_t__ms, TEST_MV_RECOVERED);
            if (BOOL__G__RedLevel != false)
            {
                uint32_t__walkSamples++;
            }
        }
        func__Test_BuzzerClose();
        printf("two minutes after ready: red samples %u of %u, buzzer high %u "
               "ms, edges %u\n",
               (unsigned int)uint32_t__walkSamples,
               (unsigned int)(120000u / UI_TICK_MS),
               (unsigned int)UINT32_T__G__BuzzerHighMs,
               (unsigned int)UINT32_T__G__BuzzerFallingEdges);
        CHECK(uint32_t__walkSamples == 0u);
        CHECK(UINT32_T__G__BuzzerHighMs == 0u);
        CHECK(UINT32_T__G__BuzzerFallingEdges == 0u);
    }
    /* 10) Boot readiness, DEEP_DISCHARGE face: the pack stayed a volt under the
          map floor for the whole hold, so the board is dark and silent - no
          scenario, no beep - and it stays that way for a full minute even
          though the same voltage would otherwise announce itself. */
    {
        func__Test_MeasureReset();
        FAULT_BOOT_GATE_T__G__TestGate = FAULT_BOOT_DEEP_DISCHARGE;
        func__Test_TickAt(0u, TEST_MV_CRITICAL);
        CHECK(BOOL__G__RedLevel == false);
        CHECK(BOOL__G__YellowLevel == false);
        CHECK(BOOL__G__GreenLevel == false);
        func__Test_TickAt(2500u, TEST_MV_CRITICAL);
        CHECK(BOOL__G__RedLevel == false);
        CHECK(BOOL__G__YellowLevel == false);
        CHECK(BOOL__G__GreenLevel == false);
        func__Test_MeasureOnlyReset();
        func__Test_RunTicks(6000u, true, TEST_MV_CRITICAL);
        func__Test_BuzzerClose();
        printf("deep discharge face: high %u ms of 60000 ms, edges %u\n",
               (unsigned int)UINT32_T__G__BuzzerHighMs,
               (unsigned int)UINT32_T__G__BuzzerFallingEdges);
        CHECK(UINT32_T__G__BuzzerHighMs == 0u);
        CHECK(BOOL__G__GreenLevel == false);
    }
    /* 11) Boot readiness, the READY edge: ONE beep of UI_BOOT_BEEP_MS at the
          moment the gate closes, and nothing more. A minute of steady READY
          must not repeat it; leaving READY and coming back is a new edge and
          announces again. */
    {
        func__Test_MeasureReset();
        FAULT_BOOT_GATE_T__G__TestGate = FAULT_BOOT_READY;
        func__Test_RunTicks(40u, true, TEST_MV_RECOVERED);
        func__Test_BuzzerClose();
        printf("ready edge: high %u ms, longest run %u ms, edges %u\n",
               (unsigned int)UINT32_T__G__BuzzerHighMs,
               (unsigned int)UINT32_T__G__BuzzerLongestRunMs,
               (unsigned int)UINT32_T__G__BuzzerFallingEdges);
        CHECK((UINT32_T__G__BuzzerHighMs + TEST_BOUND_ALLOW_MS) >= UI_BOOT_BEEP_MS);
        CHECK(UINT32_T__G__BuzzerHighMs <= (UI_BOOT_BEEP_MS + TEST_BOUND_ALLOW_MS));
        CHECK(UINT32_T__G__BuzzerLongestRunMs <= (UI_BOOT_BEEP_MS + TEST_BOUND_ALLOW_MS));
        CHECK(UINT32_T__G__BuzzerFallingEdges == 1u);
        func__Test_MeasureOnlyReset();
        func__Test_RunTicks(6000u, true, TEST_MV_RECOVERED);
        func__Test_BuzzerClose();
        printf("steady ready: high %u ms of 60000 ms\n",
               (unsigned int)UINT32_T__G__BuzzerHighMs);
        CHECK(UINT32_T__G__BuzzerHighMs == 0u);
        FAULT_BOOT_GATE_T__G__TestGate = FAULT_BOOT_CHECKING;
        func__Test_RunTicks(10u, true, TEST_MV_RECOVERED);
        FAULT_BOOT_GATE_T__G__TestGate = FAULT_BOOT_READY;
        func__Test_MeasureOnlyReset();
        func__Test_RunTicks(40u, true, TEST_MV_RECOVERED);
        func__Test_BuzzerClose();
        printf("second ready edge: high %u ms, edges %u\n",
               (unsigned int)UINT32_T__G__BuzzerHighMs,
               (unsigned int)UINT32_T__G__BuzzerFallingEdges);
        CHECK((UINT32_T__G__BuzzerHighMs + TEST_BOUND_ALLOW_MS) >= UI_BOOT_BEEP_MS);
        CHECK(UINT32_T__G__BuzzerHighMs <= (UI_BOOT_BEEP_MS + TEST_BOUND_ALLOW_MS));
        CHECK(UINT32_T__G__BuzzerFallingEdges == 1u);
    }
    printf("checks: %u, failures: %u\n",
           (unsigned int)UINT32_T__G__Checks,
           (unsigned int)UINT32_T__G__Fails);
    return (UINT32_T__G__Fails == 0u) ? 0 : 1;
}
