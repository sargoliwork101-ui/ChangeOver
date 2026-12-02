/**
 * @file    host_test_fault.c
 * @brief   [EN] Host unit test for the Fault module. The PRODUCTION fault.c
 *              is compiled as-is and driven through a fake kernel clock and
 *              a fake charger. No board, no RTOS, no HAL.
 * @note    [EN] Covers the mask API, the two battery-lost detectors with
 *              their debounces, the recovery path, the manual-test freeze,
 *              the alarm-parameter clamps, the shared input-window getter
 *              and the tick wrap.
 */
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include "fault.h"
#include "charger.h"
/* ==================== Check helper ==================== */
static int INT32_T__G__Checks = 0;
static int INT32_T__G__Fails  = 0;
#define CHECK(cond) do { \
        INT32_T__G__Checks++; \
        if (!(cond)) { INT32_T__G__Fails++; \
            printf("FAIL line %d: %s\n", __LINE__, #cond); } \
    } while (0)
/* ==================== Fake world ==================== */
static uint32_t UINT32_T__G__FakeTick       = 0u;
static bool     BOOL__G__Ch0Active          = false;
static bool     BOOL__G__Ch1Active          = false;
static bool     BOOL__G__ManualTestActive   = false;
static uint32_t UINT32_T__G__FakeOvCutoffMv = 15000u;
uint32_t osKernelGetTickCount(void);
uint32_t osKernelGetTickCount(void)
{
    return UINT32_T__G__FakeTick;
}
/*
 * [EN] The module only uses the lock to make a read-modify-write atomic;
 * on the host there is a single thread, so a token is enough.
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
uint32_t func__Rtos_MillisecondsToTicks(uint32_t uint32_t__milliseconds)
{
    return uint32_t__milliseconds;
}
bool func__Charger_IsChannelActive(uint8_t uint8_t__channelIndex)
{
    return (uint8_t__channelIndex == 0u) ? BOOL__G__Ch0Active : BOOL__G__Ch1Active;
}
bool func__Charger_IsManualTestModeActive(void)
{
    return BOOL__G__ManualTestActive;
}
/*
 * [EN] The fault module asks the charger for the absorb/OV numbers that bound
 * the disconnect threshold. Report the compiled profile values.
 */
bool func__Charger_GetProfileParam(uint8_t uint8_t__paramId, uint32_t *uint32_t__value)
{
    if (uint32_t__value == NULL)
    {
        return false;
    }
    *uint32_t__value = 14400u;
    (void)uint8_t__paramId;
    return true;
}
bool func__Charger_GetAlarmParam(uint8_t uint8_t__paramId, uint32_t *uint32_t__value)
{
    if (uint32_t__value == NULL)
    {
        return false;
    }
    *uint32_t__value = UINT32_T__G__FakeOvCutoffMv;
    (void)uint8_t__paramId;
    return true;
}
/*
 * [EN] The panel's discharge map floor (id 74 = the millivolts that read 0 %),
 *      reaching Fault through the provider pointer the RTOS wiring layer
 *      registers - Fault deliberately has no Ui include. The boot readiness gate
 *      DERIVES both of its voltage thresholds from this one number, so a
 *      scenario can move the whole gate by moving it, which is exactly what the
 *      panel does in the field. Zero means "unknown" and Fault must then use its
 *      compiled fallback.
 */
static uint32_t UINT32_T__G__FakeUiMapFloorMv = 21000u;
static uint32_t func__Test_BootMapFloorMv(void)
{
    return UINT32_T__G__FakeUiMapFloorMv;
}
/* ==================== Test driver ==================== */
static measurement_snapshot_t MEASUREMENT_SNAPSHOT_T__G__Snap;
static void func__Advance(uint32_t uint32_t__milliseconds)
{
    UINT32_T__G__FakeTick += uint32_t__milliseconds;
}
/**
 * @brief  [EN] Healthy world: mains in range, both halves at 12.5 V, no
 *              channel pumping, manual test off, fresh fault module.
 */
static void func__Reset(uint32_t uint32_t__startTick)
{
    UINT32_T__G__FakeTick     = uint32_t__startTick;
    BOOL__G__Ch0Active        = false;
    BOOL__G__Ch1Active        = false;
    BOOL__G__ManualTestActive = false;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv       = 24000u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv    = 25000u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat12_mv    = 12500u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_low_mv  = 12500u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_high_mv = 12500u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.i_ch1_ma      = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.i_ch2_ma      = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.input_present = true;
    MEASUREMENT_SNAPSHOT_T__G__Snap.valid         = true;
    func__Fault_Init();
}
/**
 * @brief  [EN] Run N evaluation passes, 10 ms apart like the control task.
 */
static void func__RunMs(uint32_t uint32_t__milliseconds)
{
    uint32_t uint32_t__elapsed;
    for (uint32_t__elapsed = 0u;
         uint32_t__elapsed < uint32_t__milliseconds;
         uint32_t__elapsed += 10u)
    {
        func__Advance(10u);
        func__Fault_Evaluate(&MEASUREMENT_SNAPSHOT_T__G__Snap);
    }
}
int main(void)
{
    uint32_t uint32_t__value;
    uint32_t uint32_t__minMv;
    uint32_t uint32_t__maxMv;
    printf("== Fault host test ==\n");
    /* ---- 1. mask API: set, read, clear, Any ---- */
    func__Reset(1000u);
    CHECK(func__Fault_Get() == FAULT_NONE);
    CHECK(func__Fault_Any() == false);
    func__Fault_Set(FAULT_ADC);
    CHECK(func__Fault_Get() == FAULT_ADC);
    CHECK(func__Fault_Any() == true);
    func__Fault_Set(FAULT_CHARGER_BAT_LOST);
    CHECK(func__Fault_Get() == (FAULT_ADC | FAULT_CHARGER_BAT_LOST));
    func__Fault_Clear(FAULT_ADC);
    CHECK(func__Fault_Get() == FAULT_CHARGER_BAT_LOST);
    func__Fault_Clear(FAULT_CHARGER_BAT_LOST);
    CHECK(func__Fault_Any() == false);
    /*
 * [EN] Setting zero or clearing an unset bit must be harmless.
 */
    func__Fault_Set(FAULT_NONE);
    func__Fault_Clear(FAULT_CHARGER_BAT_LOST);
    CHECK(func__Fault_Get() == FAULT_NONE);
    /* ---- 2. no snapshot / invalid snapshot: nothing may latch ---- */
    func__Reset(2000u);
    func__Fault_Evaluate(NULL);
    CHECK(func__Fault_Get() == FAULT_NONE);
    MEASUREMENT_SNAPSHOT_T__G__Snap.valid = false;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_low_mv = 0u;      /* [EN] would trip if judged */
    func__RunMs(5000u);
    CHECK(func__Fault_Get() == FAULT_NONE);
    CHECK(func__Fault_IsBatteryAbsent() == false);
    /*
 * ---- 3. detector 1: a PUMPED half flying over the disconnect level ----
 * [EN] The rule is armed per half by that half's own charging channel.
 * With no channel pumping, even a half far above the threshold must
 * NOT latch (this is the v1.21 false-3-beep fix).
 */
    func__Reset(3000u);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_low_mv = FAULT_BAT_DISCONNECT_MV + 500u;
    func__RunMs(3000u);
    CHECK(func__Fault_Get() == FAULT_NONE);
    CHECK(func__Fault_IsBatteryAbsent() == false);
    /*
 * [EN] Now the LOW half's own channel (index 1) pumps: after the 150 ms
 * debounce the bit latches - but not before it.
 */
    BOOL__G__Ch1Active = true;
    func__RunMs(100u);
    CHECK(func__Fault_Get() == FAULT_NONE);
    CHECK(func__Fault_IsBatteryAbsent() == true);
    func__RunMs(100u);
    CHECK(func__Fault_Get() == FAULT_CHARGER_BAT_LOST);
    CHECK(func__Fault_IsBatteryAbsent() == true);
    /*
 * [EN] The wrong channel must not arm the other half.
 */
    func__Reset(10000u);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_high_mv = FAULT_BAT_DISCONNECT_MV + 500u;
    BOOL__G__Ch1Active = true;              /* [EN] low-half channel only */
    func__RunMs(3000u);
    CHECK(func__Fault_Get() == FAULT_NONE);
    BOOL__G__Ch0Active = true;              /* [EN] the high half's own channel */
    func__RunMs(500u);
    CHECK(func__Fault_Get() == FAULT_CHARGER_BAT_LOST);
    /* ---- 4. detector 2: a half under 6 V while the input is healthy ---- */
    func__Reset(20000u);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_low_mv = FAULT_BAT_ABSENT_MV - 1u;
    func__RunMs(900u);
    CHECK(func__Fault_Get() == FAULT_NONE);          /* [EN] 1 s debounce not done */
    CHECK(func__Fault_IsBatteryAbsent() == true);    /* [EN] reset signal is live, not latched */
    func__RunMs(200u);
    CHECK(func__Fault_Get() == FAULT_CHARGER_BAT_LOST);
    CHECK(func__Fault_IsBatteryAbsent() == true);
    /*
 * [EN] Same dip WITHOUT a healthy input must never latch: no mains means
 * no way to tell a missing battery from a flat one.
 */
    func__Reset(30000u);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = FAULT_INPUT_PRESENT_MIN_MV - 1u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_low_mv = FAULT_BAT_ABSENT_MV - 1u;
    func__RunMs(5000u);
    CHECK(func__Fault_Get() == FAULT_NONE);
    /*
 * [EN] An input ABOVE the window is just as invalid as one below it.
 */
    func__Reset(35000u);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = FAULT_INPUT_PRESENT_MAX_MV + 1u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_low_mv = FAULT_BAT_ABSENT_MV - 1u;
    func__RunMs(5000u);
    CHECK(func__Fault_Get() == FAULT_NONE);
    /*
 * [EN] A hard-open half remains visible to the reset-only signal with no
 * mains, while the shared charger-fault bit stays clear. Exactly 3 V is
 * not below the threshold; one mV less is.
 */
    func__Reset(37000u);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.input_present = false;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_low_mv = FAULT_BAT_HARD_ABSENT_MV;
    func__RunMs(20u);
    CHECK(func__Fault_IsBatteryAbsent() == false);
    CHECK(func__Fault_Get() == FAULT_NONE);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_low_mv = FAULT_BAT_HARD_ABSENT_MV - 1u;
    func__RunMs(10u);
    CHECK(func__Fault_IsBatteryAbsent() == true);
    CHECK(func__Fault_Get() == FAULT_NONE);
    MEASUREMENT_SNAPSHOT_T__G__Snap.valid = false;
    func__RunMs(10u);
    CHECK(func__Fault_IsBatteryAbsent() == false);
    /*
 * ---- 5. recovery: 7 V back-threshold with 1 V hysteresis ----
 * [EN] A battery sitting between 6 V and 7 V has stopped tripping but is
 * not healthy yet, so the latched bit must stay.
 */
    func__Reset(40000u);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_low_mv = FAULT_BAT_ABSENT_MV - 1u;
    func__RunMs(1200u);
    CHECK(func__Fault_Get() == FAULT_CHARGER_BAT_LOST);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_low_mv = FAULT_BATTERY_BACK_MV - 1u;
    func__RunMs(10u);
    CHECK(func__Fault_Get() == FAULT_CHARGER_BAT_LOST);
    CHECK(func__Fault_IsBatteryAbsent() == false);
    func__RunMs(4990u);
    CHECK(func__Fault_Get() == FAULT_CHARGER_BAT_LOST);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_low_mv = FAULT_BATTERY_BACK_MV;
    func__RunMs(900u);
    CHECK(func__Fault_Get() == FAULT_CHARGER_BAT_LOST);   /* [EN] recover time */
    func__RunMs(200u);
    CHECK(func__Fault_Get() == FAULT_NONE);
    /* ---- 6. manual test mode freezes the battery verdicts ---- */
    func__Reset(50000u);
    BOOL__G__ManualTestActive = true;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_low_mv = FAULT_BAT_ABSENT_MV - 1u;
    func__RunMs(5000u);
    CHECK(func__Fault_Get() == FAULT_NONE);
    CHECK(func__Fault_IsBatteryAbsent() == false);
    /*
 * [EN] And it also freezes CLEARING: a bit latched before the mode was
 * entered survives until the mode ends.
 */
    BOOL__G__ManualTestActive = false;
    func__RunMs(1200u);
    CHECK(func__Fault_Get() == FAULT_CHARGER_BAT_LOST);
    BOOL__G__ManualTestActive = true;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_low_mv = 12500u;
    func__RunMs(5000u);
    CHECK(func__Fault_Get() == FAULT_CHARGER_BAT_LOST);
    CHECK(func__Fault_IsBatteryAbsent() == false);
    BOOL__G__ManualTestActive = false;
    func__RunMs(1200u);
    CHECK(func__Fault_Get() == FAULT_NONE);
    /* ---- 7. alarm parameters: range clamps and read-back ---- */
    func__Reset(60000u);
    CHECK(func__Fault_GetAlarmParam(FAULT_ALARM_PARAM_DISCONNECT_MV, &uint32_t__value));
    CHECK(uint32_t__value == FAULT_BAT_DISCONNECT_MV);
    /* q27 is an independent hard window. Even when the OV setting is below
       the requested disconnect level, the Fault setter must accept the
       contract values 14.8 V and 15.0 V and report them unchanged. */
    UINT32_T__G__FakeOvCutoffMv = 14500u;
    CHECK(func__Fault_SetAlarmParam(FAULT_ALARM_PARAM_DISCONNECT_MV, 14800u, &uint32_t__value));
    CHECK(uint32_t__value == 14800u);
    CHECK(func__Fault_SetAlarmParam(FAULT_ALARM_PARAM_DISCONNECT_MV, 15000u, &uint32_t__value));
    CHECK(uint32_t__value == 15000u);
    UINT32_T__G__FakeOvCutoffMv = 15000u;
    CHECK(func__Fault_SetAlarmParam(FAULT_ALARM_PARAM_DISCONNECT_DEB_MS, 0u, &uint32_t__value));
    CHECK(uint32_t__value >= 50u);                 /* [EN] clamped up to the floor */
    CHECK(func__Fault_SetAlarmParam(FAULT_ALARM_PARAM_DISCONNECT_DEB_MS, 99999u, &uint32_t__value));
    CHECK(uint32_t__value <= 1000u);               /* [EN] clamped down to the ceiling */
    CHECK(func__Fault_SetAlarmParam(FAULT_ALARM_PARAM_DISCONNECT_DEB_MS,
                                    FAULT_BAT_DISCONNECT_DEBOUNCE_MS, &uint32_t__value));
    CHECK(uint32_t__value == FAULT_BAT_DISCONNECT_DEBOUNCE_MS);
    /*
 * [EN] absent/back must keep at least 500 mV of hysteresis whichever
 * side is written first.
 */
    CHECK(func__Fault_SetAlarmParam(FAULT_ALARM_PARAM_ABSENT_MV, 7900u, &uint32_t__value));
    CHECK(func__Fault_GetAlarmParam(FAULT_ALARM_PARAM_BACK_MV, &uint32_t__value));
    CHECK(uint32_t__value >= 500u);
    CHECK(func__Fault_SetAlarmParam(FAULT_ALARM_PARAM_ABSENT_MV, FAULT_BAT_ABSENT_MV, &uint32_t__value));
    CHECK(func__Fault_SetAlarmParam(FAULT_ALARM_PARAM_BACK_MV, FAULT_BATTERY_BACK_MV, &uint32_t__value));
    /*
 * [EN] An id this module does not own must be refused, not silently
 * swallowed (the panel relies on the false to try the next owner).
 */
    CHECK(func__Fault_SetAlarmParam(200u, 1u, &uint32_t__value) == false);
    CHECK(func__Fault_GetAlarmParam(200u, &uint32_t__value) == false);
    /*
 * ---- 7b. shared healthy-input window getter (q33/q34) ----
 * [EN] NULL outputs are refused; the factory pair is returned; a panel
 * write is clamped and read back as one consistent pair.
 */
    func__Reset(65000u);
    CHECK(func__Fault_GetInputWindow(NULL, &uint32_t__maxMv) == false);
    CHECK(func__Fault_GetInputWindow(&uint32_t__minMv, NULL) == false);
    CHECK(func__Fault_GetInputWindow(&uint32_t__minMv, &uint32_t__maxMv) == true);
    CHECK(uint32_t__minMv == FAULT_INPUT_PRESENT_MIN_MV);
    CHECK(uint32_t__maxMv == FAULT_INPUT_PRESENT_MAX_MV);
    CHECK(func__Fault_SetAlarmParam(FAULT_ALARM_PARAM_INPUT_MIN_MV, 22000u, &uint32_t__value));
    CHECK(uint32_t__value == 22000u);
    CHECK(func__Fault_SetAlarmParam(FAULT_ALARM_PARAM_INPUT_MAX_MV, 27000u, &uint32_t__value));
    CHECK(uint32_t__value == 27000u);
    CHECK(func__Fault_GetInputWindow(&uint32_t__minMv, &uint32_t__maxMv) == true);
    CHECK(uint32_t__minMv == 22000u);
    CHECK(uint32_t__maxMv == 27000u);
    /*
 * [EN] The 1000 mV minimum separation is enforced whichever edge moves.
 */
    CHECK(func__Fault_SetAlarmParam(FAULT_ALARM_PARAM_INPUT_MAX_MV, 22500u, &uint32_t__value));
    CHECK(uint32_t__value >= 23000u);
    CHECK(func__Fault_GetInputWindow(&uint32_t__minMv, &uint32_t__maxMv) == true);
    CHECK(uint32_t__maxMv >= (uint32_t__minMv + 1000u));
    CHECK(func__Fault_SetAlarmParam(FAULT_ALARM_PARAM_INPUT_MIN_MV, 21000u, &uint32_t__value));
    CHECK(func__Fault_SetAlarmParam(FAULT_ALARM_PARAM_INPUT_MAX_MV, 28000u, &uint32_t__value));
    /*
 * ---- 7c. shared input Schmitt margins + one published permission ----
 * [EN] q169/q170 are panel-settable, clamped to 0..3000 and span/4.
 * The permission drops outside q33/q34 and re-arms only inside the
 * inner band; invalid snapshots publish false. Manual mode still
 * refreshes the permission even though battery debounce freezes.
 */
    func__Reset(66000u);
    CHECK(func__Fault_SetAlarmParam(FAULT_ALARM_PARAM_INPUT_MIN_MV, 21000u, &uint32_t__value));
    CHECK(func__Fault_SetAlarmParam(FAULT_ALARM_PARAM_INPUT_MAX_MV, 28000u, &uint32_t__value));
    CHECK(func__Fault_SetInputHystParam(FAULT_ALARM_PARAM_INPUT_HYST_LOW_MV, 500u, &uint32_t__value));
    CHECK(uint32_t__value == 500u);
    CHECK(func__Fault_SetInputHystParam(FAULT_ALARM_PARAM_INPUT_HYST_HIGH_MV, 500u, &uint32_t__value));
    CHECK(uint32_t__value == 500u);
    CHECK(func__Fault_GetInputHystParam(FAULT_ALARM_PARAM_INPUT_HYST_LOW_MV, &uint32_t__value));
    CHECK(uint32_t__value == 500u);
    CHECK(func__Fault_SetInputHystParam(99u, 500u, &uint32_t__value) == false);
    CHECK(func__Fault_GetInputHystParam(99u, &uint32_t__value) == false);
    {
        bool bool__valid = true;
        bool bool__permitted = true;
        CHECK(func__Fault_GetInputPermission(NULL, &bool__permitted) == false);
        CHECK(func__Fault_GetInputPermission(&bool__valid, NULL) == false);
        /*
 * [EN] Boot/released: 21200 is inside the raw window but below the
 * lower re-arm margin, so the shared permission stays false.
 */
        MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 21200u;
        func__Fault_Evaluate(&MEASUREMENT_SNAPSHOT_T__G__Snap);
        CHECK(func__Fault_GetInputPermission(&bool__valid, &bool__permitted));
        CHECK(bool__valid == true);
        CHECK(bool__permitted == false);
        MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 21500u;
        func__Fault_Evaluate(&MEASUREMENT_SNAPSHOT_T__G__Snap);
        CHECK(func__Fault_GetInputPermission(&bool__valid, &bool__permitted));
        CHECK(bool__permitted == true);
        /*
 * [EN] Armed: 21200 again stays armed until the raw edge is crossed.
 */
        MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 21200u;
        func__Fault_Evaluate(&MEASUREMENT_SNAPSHOT_T__G__Snap);
        CHECK(func__Fault_GetInputPermission(&bool__valid, &bool__permitted));
        CHECK(bool__permitted == true);
        MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 20999u;
        func__Fault_Evaluate(&MEASUREMENT_SNAPSHOT_T__G__Snap);
        CHECK(func__Fault_GetInputPermission(&bool__valid, &bool__permitted));
        CHECK(bool__permitted == false);
        /*
 * [EN] Upper edge is symmetric: drop above 28000, re-arm at 27500.
 */
        MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 27500u;
        func__Fault_Evaluate(&MEASUREMENT_SNAPSHOT_T__G__Snap);
        CHECK(func__Fault_GetInputPermission(&bool__valid, &bool__permitted));
        CHECK(bool__permitted == true);
        MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 27800u;
        func__Fault_Evaluate(&MEASUREMENT_SNAPSHOT_T__G__Snap);
        CHECK(func__Fault_GetInputPermission(&bool__valid, &bool__permitted));
        CHECK(bool__permitted == true);
        MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 28001u;
        func__Fault_Evaluate(&MEASUREMENT_SNAPSHOT_T__G__Snap);
        CHECK(func__Fault_GetInputPermission(&bool__valid, &bool__permitted));
        CHECK(bool__permitted == false);
        MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 27800u;
        func__Fault_Evaluate(&MEASUREMENT_SNAPSHOT_T__G__Snap);
        CHECK(func__Fault_GetInputPermission(&bool__valid, &bool__permitted));
        CHECK(bool__permitted == false);
        MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 27500u;
        func__Fault_Evaluate(&MEASUREMENT_SNAPSHOT_T__G__Snap);
        CHECK(func__Fault_GetInputPermission(&bool__valid, &bool__permitted));
        CHECK(bool__permitted == true);
        /*
 * [EN] Invalid snapshot fails closed and is reported as invalid.
 */
        MEASUREMENT_SNAPSHOT_T__G__Snap.valid = false;
        func__Fault_Evaluate(&MEASUREMENT_SNAPSHOT_T__G__Snap);
        CHECK(func__Fault_GetInputPermission(&bool__valid, &bool__permitted));
        CHECK(bool__valid == false);
        CHECK(bool__permitted == false);
        MEASUREMENT_SNAPSHOT_T__G__Snap.valid = true;
        /*
 * [EN] Manual mode freezes battery debounce but NOT the shared input
 * permission, so the charger cannot keep a stale input decision.
 */
        BOOL__G__ManualTestActive = true;
        MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 20000u;
        func__Fault_Evaluate(&MEASUREMENT_SNAPSHOT_T__G__Snap);
        CHECK(func__Fault_GetInputPermission(&bool__valid, &bool__permitted));
        CHECK(bool__valid == true);
        CHECK(bool__permitted == false);
        BOOL__G__ManualTestActive = false;
    }
    /*
 * [EN] Narrow window caps each margin at span/4; the applied read-back
 * reports the cap, and widening the window does not invert anything.
 */
    CHECK(func__Fault_SetAlarmParam(FAULT_ALARM_PARAM_INPUT_MIN_MV, 24000u, &uint32_t__value));
    CHECK(func__Fault_SetAlarmParam(FAULT_ALARM_PARAM_INPUT_MAX_MV, 25000u, &uint32_t__value));
    CHECK(func__Fault_SetInputHystParam(FAULT_ALARM_PARAM_INPUT_HYST_LOW_MV, 3000u, &uint32_t__value));
    CHECK(uint32_t__value == 250u);
    CHECK(func__Fault_SetInputHystParam(FAULT_ALARM_PARAM_INPUT_HYST_HIGH_MV, 3000u, &uint32_t__value));
    CHECK(uint32_t__value == 250u);
    CHECK(func__Fault_SetAlarmParam(FAULT_ALARM_PARAM_INPUT_MIN_MV, 21000u, &uint32_t__value));
    CHECK(func__Fault_SetAlarmParam(FAULT_ALARM_PARAM_INPUT_MAX_MV, 28000u, &uint32_t__value));
    CHECK(func__Fault_SetInputHystParam(FAULT_ALARM_PARAM_INPUT_HYST_LOW_MV, 500u, &uint32_t__value));
    CHECK(func__Fault_SetInputHystParam(FAULT_ALARM_PARAM_INPUT_HYST_HIGH_MV, 500u, &uint32_t__value));
    /*
 * ---- 8. the 49.7-day tick wrap must not break a debounce ----
 * [EN] Start the absent debounce just before the counter wraps.
 */
    func__Reset(0xFFFFFC00u);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_low_mv = FAULT_BAT_ABSENT_MV - 1u;
    func__RunMs(2000u);
    CHECK(UINT32_T__G__FakeTick < 0xFFFFFC00u);          /* [EN] really wrapped */
    CHECK(func__Fault_Get() == FAULT_CHARGER_BAT_LOST);
    /*
 * ---- 9. the boot readiness gate (user order 2026-11-21) ----
 * [EN] Power-up with the mains arriving before the battery used to satisfy the
 *      charger's open-transistor signature (PWM above 20 %, a valid half
 *      voltage, zero charge current) and latch the power stage off for the
 *      whole session - the bench saw it as the scenario-7 face, all three LEDs
 *      blinking together. The gate keeps the charger idle until there is
 *      evidence the pack is really there, and it must never keep it idle in the
 *      dark state, because charging is the only way back from that.
 *      Both voltage thresholds come from the discharge map floor (UI id 74):
 *      ready at the floor, deep one volt under it.
 */
    /* 9-pre. No provider wired (or the panel has no value yet): the compiled
              fallback floor must be used, not zero and not "always ready". */
    func__Reset(0u);
    UINT32_T__G__FakeUiMapFloorMv = 0u;
    func__Fault_SetBootMapFloorProvider(NULL);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = FAULT_BOOT_MAP_FLOOR_FALLBACK_MV - 1u;
    func__RunMs(100u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_CHECKING);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = FAULT_BOOT_MAP_FLOOR_FALLBACK_MV;
    /* [EN] The first-start-up minute (user order 2026-12-01) is part of every
            wait now, so the fallback floor is proved at the end of it. */
    func__RunMs(FAULT_BOOT_MIN_CHECK_MS);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_READY);
    /* From here the panel value is wired, as it is on the board. */
    func__Fault_SetBootMapFloorProvider(func__Test_BootMapFloorMv);
    /* 9a. No input and a pack under the map floor: still checking, and the
           charger is completely idle. */
    func__Reset(0u);
    UINT32_T__G__FakeUiMapFloorMv = 21000u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 20500u;
    func__RunMs(1000u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_CHECKING);
    CHECK(func__Fault_BootChargerBlocked() == true);
    /* A whole further minute changes nothing: the wait repeats, it does not give
       up and it does not declare ready on its own. */
    func__RunMs(FAULT_BOOT_MIN_CHECK_MS);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_CHECKING);
    CHECK(func__Fault_BootChargerBlocked() == true);
    /* 9b. One volt under the floor is NOT deep discharge. The deep threshold is
           floor - 1000 mV, so 20000 mV exactly is still only "checking". */
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 20000u;
    func__RunMs(FAULT_BOOT_DEEP_HOLD_MS - 1000u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_CHECKING);
    /* 9c. Reaching the map floor ends the wait at once and frees the charger. */
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 21000u;
    func__RunMs(10u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_READY);
    CHECK(func__Fault_BootChargerBlocked() == false);
    /* 9d. A valid input ends the wait even with a pack well under the floor, and
           it must free the charger: blocking it in the dark state would make
           that state permanent, and charging is the way back. */
    func__Reset(0u);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 15000u;
    /* [EN] The first-start-up minute runs with no evidence at all, so what it is
            followed by still measures the input and not the wait. */
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 0u;
    func__RunMs(FAULT_BOOT_MIN_CHECK_MS);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 24000u;
    func__RunMs(10u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_READY);
    CHECK(func__Fault_BootChargerBlocked() == false);
    /* 9e. The input has to be PERMITTED, not merely a raw reading: 20999 mV is
           outside the shared window, and 21200 mV is inside it but below the
           re-arm band (q33 + hysteresis), so neither counts. */
    func__Reset(0u);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 15000u;
    /* [EN] Minute first, evidence second: the band edges below must stay the
            reason the gate opens, not the wait running out. */
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 0u;
    func__RunMs(FAULT_BOOT_MIN_CHECK_MS);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_CHECKING);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 20999u;
    func__RunMs(1000u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_CHECKING);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 21200u;
    func__RunMs(1000u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_CHECKING);
    /* Inside the re-arm band it counts at once. */
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 21500u;
    func__RunMs(10u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_READY);
    /* Once ready, always ready: the gate exists to get the board safely started,
       not to supervise the pack afterwards - losing the input later is the job of
       the input window, the changeover cut and the battery cutoff, and a gate
       that could fall back to CHECKING would idle the charger again mid-session. */
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 20000u;
    func__RunMs(1000u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_READY);
    CHECK(func__Fault_BootChargerBlocked() == false);
    /* 9f. Deep discharge: one volt under the floor, held for the whole 30 min,
           goes dark - and the charger must NOT be blocked there. */
    func__Reset(0u);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 19999u;
    func__RunMs(FAULT_BOOT_DEEP_HOLD_MS - 1000u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_CHECKING);
    /* +10 ms: the very first pass only seeds the debounce, so the hold completes
       on the pass after the full length has elapsed. */
    func__RunMs(1010u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_DEEP_DISCHARGE);
    CHECK(func__Fault_BootChargerBlocked() == false);
    /* 9g. One rise back above the deep threshold restarts the 30 min from zero,
           so a wobbling pack never reaches the dark state by accident. */
    func__Reset(0u);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 19999u;
    func__RunMs(FAULT_BOOT_DEEP_HOLD_MS - 1000u);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 20000u;
    func__RunMs(10u);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 19999u;
    func__RunMs(FAULT_BOOT_DEEP_HOLD_MS - 1000u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_CHECKING);
    /* 9h. Leaving the dark state: a swapped or charged pack that reaches the map
           floor comes back to normal operation without a power cycle. */
    func__Reset(0u);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 19000u;
    func__RunMs(FAULT_BOOT_DEEP_HOLD_MS + 10u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_DEEP_DISCHARGE);
    /* Climbing back above the deep threshold but not yet to the map floor: the
       dark face ends, the lamps come back and the charger is held again, because
       the evidence is once more "not enough". */
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 20000u;
    func__RunMs(10u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_CHECKING);
    CHECK(func__Fault_BootChargerBlocked() == true);
    /* Falling back under it starts a fresh 30 min, and reaching the floor ends
       the wait at once - no power cycle needed to come back from the dark. */
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 19000u;
    func__RunMs(FAULT_BOOT_DEEP_HOLD_MS + 10u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_DEEP_DISCHARGE);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 21000u;
    func__RunMs(10u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_READY);
    /* 9h2. The other way out of the dark state: a permitted input alone, with
            the pack still far below the floor (mains plugged in after a deep
            discharge, or a swapped-in pack being charged). */
    func__Reset(0u);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 19000u;
    func__RunMs(FAULT_BOOT_DEEP_HOLD_MS + 10u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_DEEP_DISCHARGE);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 21500u;
    func__RunMs(10u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_READY);
    CHECK(func__Fault_BootChargerBlocked() == false);
    /* 9i. No measurement, no verdict: an invalid snapshot changes nothing and
           the wait simply goes on. */
    func__Reset(0u);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 15000u;
    func__RunMs(1000u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_CHECKING);
    MEASUREMENT_SNAPSHOT_T__G__Snap.valid = false;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 25000u;
    func__RunMs(1000u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_CHECKING);
    /* 9j. Both thresholds follow the panel's own map floor: with id 74 set down
           to 15000 mV, ready is 15000 and the deep threshold is 14000, i.e. dark
           strictly BELOW 14000. */
    func__Reset(0u);
    UINT32_T__G__FakeUiMapFloorMv = 15000u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 14999u;
    func__RunMs(1000u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_CHECKING);
    /* 14000 mV exactly is the threshold, not under it: still checking. */
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 14000u;
    func__RunMs(FAULT_BOOT_DEEP_HOLD_MS + 10u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_CHECKING);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 13999u;
    func__RunMs(FAULT_BOOT_DEEP_HOLD_MS + 10u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_DEEP_DISCHARGE);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 15000u;
    func__RunMs(10u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_READY);
    UINT32_T__G__FakeUiMapFloorMv = 21000u;
    /* 9k. THE BENCH CASE (report 2026-11-21, after the first gate landed): the
           mains is plugged in and no battery is connected yet. A permitted input
           ends the readiness wait for the LAMPS, but it says nothing about the
           pack, so the charger must stay completely idle. Otherwise it pumps into
           an open output, the half-voltage sense reads that same PWM back as a
           valid voltage with exactly zero charge current - which IS the
           open-transistor signature - and the session locks into the three-LED
           face before anybody has touched the battery. */
    func__Reset(0u);
    UINT32_T__G__FakeUiMapFloorMv = 21000u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 24000u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_low_mv = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_high_mv = 0u;
    /* [EN] Past the first-start-up minute: the lamps are ready and the charger is
            still completely idle, which is the whole point of this scenario. */
    func__RunMs(FAULT_BOOT_MIN_CHECK_MS);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_READY);
    CHECK(func__Fault_BootChargerBlocked() == true);
    /* And it stays blocked: no ceiling, no fast failure, no verdict of any kind. */
    func__RunMs(60000u);
    CHECK(func__Fault_BootChargerBlocked() == true);
    /* 9l. Half-seated pack - one lead makes contact before the other, which is
           how the board was lost on the bench. One half is not evidence either. */
    func__Reset(0u);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 24000u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 12500u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_low_mv = 12500u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_high_mv = 0u;
    /* [EN] Past the first-start-up minute, so "blocked" here can only mean "no
            battery evidence": the gate itself is already open on the mains. */
    func__RunMs(FAULT_BOOT_MIN_CHECK_MS + 1000u);
    CHECK(func__Fault_BootChargerBlocked() == true);
    /* 9m. Both installed halves at or above the panel's own battery-back
           threshold (id 30, default 7 V), measured while the stage is still idle
           so the numbers are the pack's and not our own PWM: that IS evidence,
           and a properly connected pack must never be kept waiting. */
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_high_mv = 12500u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 25000u;
    func__RunMs(10u);
    CHECK(func__Fault_BootChargerBlocked() == false);
    /* The stage really starts pumping: from this pass on the evidence belongs to
       the session, which is what 9n is about. */
    BOOL__G__Ch0Active = true;
    BOOL__G__Ch1Active = true;
    func__RunMs(10u);
    CHECK(func__Fault_BootChargerBlocked() == false);
    /* 9n. The evidence is remembered for the session ONCE THE STAGE HAS STARTED.
           A pack pulled out mid-charge belongs to the battery-lost scenario
           (tested and locked elsewhere), not to a boot gate that would stop the
           charger from ever bringing it back. */
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_low_mv = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_high_mv = 0u;
    func__RunMs(1000u);
    CHECK(func__Fault_BootChargerBlocked() == false);
    /* 9o. THE FIRST POWER-UP WAITS (user order 2026-12-01): even with a
           permitted input AND a pack above the map floor on the very first pass,
           the gate stays in the lamp walk for FAULT_BOOT_MIN_CHECK_MS and the
           charger stays completely idle. The minute is up on the pass that
           reaches it, with no extra debounce of its own. */
    func__Reset(0u);
    UINT32_T__G__FakeUiMapFloorMv = 21000u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 24000u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 25000u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_low_mv = 12500u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_high_mv = 12500u;
    func__RunMs(10u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_CHECKING);
    CHECK(func__Fault_BootChargerBlocked() == true);
    func__RunMs(FAULT_BOOT_MIN_CHECK_MS - 20u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_CHECKING);
    CHECK(func__Fault_BootChargerBlocked() == true);
    func__RunMs(10u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_READY);
    CHECK(func__Fault_BootChargerBlocked() == false);
    /* 9p. The minute belongs to the power-up, not to every entry into CHECKING:
           a pack that comes back from the dark state is not made to wait again,
           and one that never had evidence is not let through when the minute
           ends. Both halves matter: the wait is a floor, never a timeout. */
    func__Reset(0u);
    UINT32_T__G__FakeUiMapFloorMv = 21000u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 20500u;
    func__RunMs(FAULT_BOOT_MIN_CHECK_MS + 10u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_CHECKING);
    CHECK(func__Fault_BootChargerBlocked() == true);
    /* Four more minutes of "nothing proved yet": still checking, still idle. */
    func__RunMs(4u * FAULT_BOOT_MIN_CHECK_MS);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_CHECKING);
    CHECK(func__Fault_BootChargerBlocked() == true);
    /* The evidence, whenever it arrives, opens the gate on that same pass. */
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 21000u;
    func__RunMs(10u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_READY);
    CHECK(func__Fault_BootChargerBlocked() == false);
    /* And a return from the dark state costs no second minute. */
    func__Reset(0u);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 19000u;
    func__RunMs(FAULT_BOOT_DEEP_HOLD_MS + 10u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_DEEP_DISCHARGE);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 20000u;
    func__RunMs(10u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_CHECKING);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 21000u;
    func__RunMs(10u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_READY);
    /* 9q. THE GAP (bench analysis 2026-12-01, reproduced with a probe before
           this test was written: gate=ready, blocked=0): both packs are measured
           while the stage is idle, then ONE is pulled while the first-start-up
           wait is still running and nothing has pumped yet. When the wait ends
           the stage must NOT be released - at the moment of the first charge
           start both packs have to be there, or the missing half's channel pumps
           into an open output and reads its own PWM back as the open-transistor
           signature. The battery-lost detector is a second net, not the first:
           it needs a valid input and a half under 6 V, and a cut wire can float
           above that. */
    func__Reset(0u);
    UINT32_T__G__FakeUiMapFloorMv = 21000u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 24000u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 25000u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_low_mv = 12500u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_high_mv = 12500u;
    func__RunMs(1000u);
    CHECK(func__Fault_BootChargerBlocked() == true);   /* [EN] the wait itself */
    /* One pack is pulled, still inside the wait, still nothing pumping. */
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_low_mv = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 12500u;
    func__RunMs(FAULT_BOOT_MIN_CHECK_MS);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_READY);
    CHECK(func__Fault_BootChargerBlocked() == true);
    /* And it stays blocked for as long as the pack is missing. */
    func__RunMs(60000u);
    CHECK(func__Fault_BootChargerBlocked() == true);
    /* The pack comes back: released on that same pass, no second wait. */
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_low_mv = 12500u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 25000u;
    func__RunMs(10u);
    CHECK(func__Fault_BootChargerBlocked() == false);
    /* Pulled again before the first start: blocked again. */
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_high_mv = 0u;
    func__RunMs(10u);
    CHECK(func__Fault_BootChargerBlocked() == true);
    /* 9r. The other side, which must NOT change: once the stage has really
           started pumping, the evidence belongs to the session and a pulled pack
           is the battery-lost scenario's business - re-blocking there would stop
           the charger from ever bringing the pack back. */
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_high_mv = 12500u;
    func__RunMs(10u);
    CHECK(func__Fault_BootChargerBlocked() == false);
    BOOL__G__Ch0Active = true;
    BOOL__G__Ch1Active = true;
    func__RunMs(10u);
    CHECK(func__Fault_BootChargerBlocked() == false);
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_low_mv = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_high_mv = 0u;
    func__RunMs(60000u);
    CHECK(func__Fault_BootChargerBlocked() == false);
    /* 9s. The deep-discharge hold is a claim about 30 minutes of READINGS, so
           a blind stretch longer than FAULT_BOOT_BLIND_GRACE_MS must throw the
           count away (user decision 2026-12-02, option 2). One second of
           evidence, five seconds blind, evidence again: the WALL clock passes
           30 minutes but the evidence does not, so the board must stay in the
           checking face - and must still go dark once 30 minutes of real
           evidence has been served, or the protection would be lost. */
    func__Reset(0u);
    UINT32_T__G__FakeUiMapFloorMv = 21000u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 19000u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_low_mv = 9500u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_high_mv = 9500u;
    func__RunMs(1000u);
    MEASUREMENT_SNAPSHOT_T__G__Snap.valid = false;
    func__RunMs(5000u);
    MEASUREMENT_SNAPSHOT_T__G__Snap.valid = true;
    func__RunMs(1795000u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_CHECKING);
    func__RunMs(10000u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_DEEP_DISCHARGE);
    /* 9t. The grace itself: a blind stretch SHORTER than it must not throw the
           count away, so an occasional dropped frame can never postpone the
           dark face for ever. Same wall clock as 9s, one 900 ms gap instead of
           five seconds: the board must go dark on time. */
    func__Reset(0u);
    UINT32_T__G__FakeUiMapFloorMv = 21000u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 19000u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_low_mv = 9500u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_high_mv = 9500u;
    func__RunMs(1000u);
    MEASUREMENT_SNAPSHOT_T__G__Snap.valid = false;
    func__RunMs(FAULT_BOOT_BLIND_GRACE_MS - 100u);
    MEASUREMENT_SNAPSHOT_T__G__Snap.valid = true;
    func__RunMs(FAULT_BOOT_DEEP_HOLD_MS - 1000u);
    CHECK(func__Fault_BootGate() == FAULT_BOOT_DEEP_DISCHARGE);
    /* 9u. Two blind stretches, a long one and then a short one. The short one
           must be judged on its OWN length: the blindness stamp has to be
           cleared by the frames that arrive in between, otherwise a stale stamp
           makes every later gap look long and the dark face drifts later on
           each one. Long gap (5 s) clears the count, 1 s of evidence restarts
           it, short gap (900 ms) must NOT clear it again, so the board goes
           dark 30 minutes after that restart and not a moment later. */
    func__Reset(0u);
    UINT32_T__G__FakeUiMapFloorMv = 21000u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_in_mv = 0u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat24_mv = 19000u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_low_mv = 9500u;
    MEASUREMENT_SNAPSHOT_T__G__Snap.v_bat_high_mv = 9500u;
    func__RunMs(1000u);
    MEASUREMENT_SNAPSHOT_T__G__Snap.valid = false;
    func__RunMs(5000u);                          /* long gap: count thrown away */
    MEASUREMENT_SNAPSHOT_T__G__Snap.valid = true;
    func__RunMs(1000u);                          /* evidence restarts at 6010 ms */
    MEASUREMENT_SNAPSHOT_T__G__Snap.valid = false;
    func__RunMs(FAULT_BOOT_BLIND_GRACE_MS - 100u);  /* short gap: tolerated */
    MEASUREMENT_SNAPSHOT_T__G__Snap.valid = true;
    func__RunMs(1799000u);                       /* t = 1806900 ms */
    CHECK(func__Fault_BootGate() == FAULT_BOOT_DEEP_DISCHARGE);
    printf("checks: %d, fails: %d\n", INT32_T__G__Checks, INT32_T__G__Fails);
    return (INT32_T__G__Fails == 0) ? 0 : 1;
}
