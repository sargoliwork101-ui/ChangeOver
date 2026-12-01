/**
 * @file    task_control.c
 * @brief   [EN] CMSIS-RTOS2 control thread - simple RTOS with osDelay, readable.
 * @note    [EN] When MODULE_CHANGEOVER is enabled this task obtains the real
 *              Measurement snapshot via func__Measurement_GetSnapshot() and
 *              passes it with the fault bits to func__Changeover_Evaluate().
 *              v1.74: the low-battery decision is no longer a UI flag; it is a
 *              latch internal to Changeover, so this task passes nothing extra.
 */
#include "rtos_tasks.h"
#include "modules_enable.h"
#include "app_config.h"
#include "app_types.h"
#include "cmsis_os2.h"
#include "rtos_time.h"
#include "bsp_iwdg.h"
#if MODULE_MEASUREMENT
#include "measurement.h"
#endif
#if MODULE_FAULT
#include "fault.h"
#endif
#if MODULE_CHANGEOVER
#include "changeover.h"
#include "ui_led.h"
#endif
#if MODULE_CHARGER
#include "charger.h"
#endif
#if MODULE_JITTER
#include "jitter.h"
#endif
#if MODULE_MCU_POWER_PATH
#include "mcu_power_path.h"
#endif
#if MODULE_IMBALANCE
#include "imbalance.h"
#endif
/*
 * [EN] Full-program audit 2026-10-05: this include used to require
 * MODULE_IMBALANCE, but there are TWO dirty-marking call sites below - the
 * imbalance slots 200..202 and the charger dead-battery slot 203. With the
 * imbalance module off the charger call lost its prototype and the -Werror
 * gate rejected the build. The condition now mirrors both call sites.
 */
#if (MODULE_ESP && (MODULE_IMBALANCE || MODULE_CHARGER))
#include "esp_link_nvm.h"
#endif
#if MODULE_DIAG
#include "diag.h"
#endif
#if MODULE_IMBALANCE
/*
 * [EN] Scenario 5 feed: the changeover state from the PREVIOUS pass is the
 *      "on battery = discharging" qualifier (one control period of lag -
 *      APP_CONFIG.control_period_ms, 10 ms today - is negligible against
 *      the 30 s stability times).
 */
static app_state_t APP_STATE_T__G__ImbalancePrevState = APP_STATE_BOOT;
#endif
#if MODULE_DIAG
static fault_mask_t FAULT_MASK_T__G__DiagPrev = FAULT_NONE;
static bool BOOL__G__DiagPrevInput = false;
static bool BOOL__G__DiagPrevInputValid = false;
static uint16_t UINT16_T__G__DiagTickDiv = 0u;
#endif
#if (MODULE_FAULT && MODULE_UI)
/**
 * @brief  [EN] Adapter that hands the Fault module the discharge map floor the
 *              panel owns (UI id 74, the millivolts that read 0 percent). The
 *              boot readiness gate derives BOTH of its thresholds from this one
 *              number, so a user who stretches or compresses the map in the
 *              panel moves the gate with it and no second threshold can be left
 *              behind. It lives here, in the wiring layer, because Ui already
 *              calls Fault: letting Fault include ui_led.h would close a
 *              dependency loop between the two modules.
 * @return uint32_t Map floor in mV, or 0 when the panel has no value yet /
 */
static uint32_t func__TaskControl_BootMapFloorMv(void)
{
    uint32_t uint32_t__floorMv = 0u;
    if (func__Ui_GetAlarmParam(UI_ALARM_PARAM_PCT_VMIN_MV,
                               &uint32_t__floorMv) == false)
    {
        return 0u;
    }
    return uint32_t__floorMv;
}
#endif
/* ==================== Task Control ==================== */
/**
 * @brief  [EN] Control thread entry point - the decision layer of the
 *              product. Every control period it takes one measurement
 *              snapshot and runs the enabled modules over it in a fixed
 *              order: imbalance first (it needs the previous pass's
 *              changeover state), then changeover, which produces the
 *              application state, then the charger, which is told that
 *              state. Persistent counters and latches that moved during the
 *              pass are marked dirty so the debounced NVM save picks them
 *              up. The pass ends with the watchdog pump, which refreshes
 *              the IWDG only when every supervised task checked in fresh -
 *              this task is the only kicker in the system. The loop uses
 *              the CMSIS-RTOS2 delay helper and never returns.
 * @param  void_ptr__argument [EN] CMSIS-RTOS2 thread argument, unused here
 *                                and deliberately cast to void /
 */
void func__TaskControl(void *void_ptr__argument)
{
    (void)void_ptr__argument;
#if MODULE_CHANGEOVER
    /*
 * [EN] Initialize Changeover once before the first evaluation so BOOT,
 * timers and the logical protect state are explicit, not only C defaults.
 */
    func__Changeover_Init();
#endif
#if MODULE_MCU_POWER_PATH
    /*
 * [EN] Initialize MCU battery path Q1 (PB5) so the MCU stays supplied from
 * battery at boot. Keeps PB11 independent (Changeover-owned).
 */
    func__McuPowerPath_Init();
#endif
#if MODULE_CHARGER
    /*
 * [EN] Charger owns its safe PWM/relay init before the first evaluation.
 */
    func__Charger_Init();
#endif
#if MODULE_JITTER
    /*
 * [EN] Clear stale comparator events before control starts.
 */
    func__Jitter_Init();
#endif
#if MODULE_IMBALANCE
    /*
 * [EN] Scenario 5 defaults; persisted counters arrive through the NVM
 * replay (EspLink boot) - both orders are safe by design.
 */
    func__Imbalance_Init();
#endif
#if (MODULE_FAULT && MODULE_UI)
    /*
 * [EN] Wire the boot readiness gate to the panel's map floor before the first
 * evaluate pass. The gate re-reads it every pass, so a panel value that arrives
 * later through the NVM replay is picked up without any restart.
 */
    func__Fault_SetBootMapFloorProvider(func__TaskControl_BootMapFloorMv);
#endif
    for (;;)
    {
#if (MODULE_CHANGEOVER || MODULE_CHARGER || MODULE_JITTER || MODULE_FAULT || \
     MODULE_IMBALANCE || MODULE_MCU_POWER_PATH)
        {
            measurement_snapshot_t measurement_snapshot_t__snap;
            measurement_snapshot_t__snap.v_in_mv       = 0u;
            measurement_snapshot_t__snap.v_bat24_mv    = 0u;
            measurement_snapshot_t__snap.v_bat12_mv    = 0u;
            measurement_snapshot_t__snap.v_bat_low_mv  = 0u;
            measurement_snapshot_t__snap.v_bat_high_mv = 0u;
            measurement_snapshot_t__snap.i_ch1_ma      = 0u;
            measurement_snapshot_t__snap.i_ch2_ma      = 0u;
            measurement_snapshot_t__snap.input_present = false;
            measurement_snapshot_t__snap.valid         = false;
            fault_mask_t fault_mask_t__faults = FAULT_NONE;
            app_state_t app_state_t__state = APP_STATE_IDLE;
#if MODULE_MEASUREMENT
            (void)func__Measurement_GetSnapshot(&measurement_snapshot_t__snap);
#endif
#if MODULE_FAULT
            /*
 * [EN] Central battery-lost detection runs first, so the fresh bit
 * is already latched/cleared in the mask this pass consumes.
 */
            func__Fault_Evaluate(&measurement_snapshot_t__snap);
            fault_mask_t__faults = func__Fault_Get();
#endif
#if MODULE_JITTER
            func__Jitter_Run();
#endif
#if MODULE_CHARGER
            /*
 * [EN] Scenario 7 is evaluated after JIT has latched this pass
 * and before Changeover/Charger are allowed to continue. Refresh
 * the fault mask immediately so the same pass enters APP_FAULT.
 */
            func__Charger_EvaluateTechnicalFault(&measurement_snapshot_t__snap);
#if MODULE_FAULT
            fault_mask_t__faults = func__Fault_Get();
#endif
#endif
#if (MODULE_FAULT && !MODULE_CHANGEOVER)
            /*
 * [EN] Without Changeover there is no state mapper to turn the
 * central fault mask into APP_STATE_FAULT. Keep the charger-safe
 * contract intact for reduced module builds.
 */
            if (fault_mask_t__faults != FAULT_NONE)
            {
                app_state_t__state = APP_STATE_FAULT;
            }
#endif
#if MODULE_MCU_POWER_PATH
            func__McuPowerPath_Run();
#endif
#if MODULE_IMBALANCE
            /*
 * [EN] Scenario 5 evaluation, BEFORE Changeover so the output
 * veto (latched + checkbox 117) and the charger gate are
 * visible to the consumers in this same pass. Time is
 * ms-from-ticks via CMSIS (no tick=1ms assumption): tick
 * count / tick frequency * 1000 with 64-bit math.
 */
            {
                imbalance_inputs_t  imbalance_inputs_t__imbalanceInputs;
                imbalance_outputs_t imbalance_outputs_t__imbalanceOutputs;
                uint32_t            uint32_t__nowMs;
                uint32_t            uint32_t__tickFrequency;
                bool                bool__timeValid;
                uint32_t__tickFrequency = osKernelGetTickFreq();
                if (uint32_t__tickFrequency == 0u)
                {
                    /*
 * [EN] A broken/host kernel clock must not turn this
 * conversion into a divide-by-zero fault. Freeze timing
 * at zero; the pure module will simply wait for a valid
 * clock on a later pass.
 */
                    uint32_t__nowMs = 0u;
                    bool__timeValid = false;
                }
                else
                {
                    /*
 * [EN] Flash diet: convert ticks via rtos_time.c (32-bit
 * split math) so libgcc __aeabi_uldivmod (~1 KiB) stays out.
 */
                    bool__timeValid = true;
                    uint32_t__nowMs =
                        func__Rtos_TicksToMilliseconds(osKernelGetTickCount());
                }
                imbalance_inputs_t__imbalanceInputs.uint32_t__vHighMv = measurement_snapshot_t__snap.v_bat_high_mv;
                imbalance_inputs_t__imbalanceInputs.uint32_t__vLowMv  = measurement_snapshot_t__snap.v_bat_low_mv;
                imbalance_inputs_t__imbalanceInputs.bool__inputPresent = measurement_snapshot_t__snap.input_present;
                imbalance_inputs_t__imbalanceInputs.bool__valid =
                    ((measurement_snapshot_t__snap.valid != false) &&
                     ((fault_mask_t__faults & FAULT_ADC) == 0u));
                /*
 * [EN] Use Fault's live, reset-only battery-removal signal;
 * the shared BAT_LOST latch also represents charger pump
 * protection and can clear on a different schedule.
 */
#if MODULE_FAULT
                imbalance_inputs_t__imbalanceInputs.bool__batAbsent =
                    func__Fault_IsBatteryAbsent();
#else
                imbalance_inputs_t__imbalanceInputs.bool__batAbsent = false;
#endif
                imbalance_inputs_t__imbalanceInputs.bool__charging =
#if MODULE_CHARGER
                    func__Charger_IsAnyChannelActive();
#else
                    false;
#endif
                imbalance_inputs_t__imbalanceInputs.bool__chargeComplete =
#if MODULE_CHARGER
                    func__Charger_IsChargeComplete();
#else
                    false;
#endif
                /*
 * [EN] v1.72: per-channel state, so imbalance only compares
 * halves that are in the same state.
 */
                imbalance_inputs_t__imbalanceInputs.bool__chargingCh1 =
#if MODULE_CHARGER
                    func__Charger_IsChannelActive(0u);
#else
                    false;
#endif
                imbalance_inputs_t__imbalanceInputs.bool__chargingCh2 =
#if MODULE_CHARGER
                    func__Charger_IsChannelActive(1u);
#else
                    false;
#endif
                imbalance_inputs_t__imbalanceInputs.bool__onBattery =
                    (APP_STATE_T__G__ImbalancePrevState == APP_STATE_BATTERY);
                imbalance_inputs_t__imbalanceInputs.bool__thermalRest =
#if MODULE_CHARGER
                    func__Charger_IsAnyChannelInThermalRest();
#else
                    false;
#endif
                if ((bool__timeValid != false) &&
                    (func__Imbalance_Evaluate(&imbalance_inputs_t__imbalanceInputs,
                                             uint32_t__nowMs,
                                             &imbalance_outputs_t__imbalanceOutputs) != false))
                {
#if MODULE_ESP
                    /*
 * [EN] A counter or the latch moved: mark slots 200..202
 * dirty so the debounced NVM save captures them.
 */
                    func__EspLink_NvmMarkDirty(IMBAL_SLOT_EVENTS_ID);
                    func__EspLink_NvmMarkDirty(IMBAL_SLOT_CYCLES_ID);
                    func__EspLink_NvmMarkDirty(IMBAL_SLOT_LATCH_ID);
#else
                    (void)imbalance_outputs_t__imbalanceOutputs;
#endif
                }
                (void)imbalance_outputs_t__imbalanceOutputs;
            }
#endif
#if MODULE_CHANGEOVER
            /*
 * [EN] v1.74: Changeover derives its own low-battery latch from
 * snapshot.v_bat24_mv, so snapshot + faults is all it needs.
 */
            app_state_t__state = func__Changeover_Evaluate(&measurement_snapshot_t__snap, fault_mask_t__faults);
#endif
#if MODULE_IMBALANCE
            /*
 * [EN] Remember this pass for the next imbalance cycle.
 */
            APP_STATE_T__G__ImbalancePrevState = app_state_t__state;
#endif
#if MODULE_CHARGER
            func__Charger_Evaluate(&measurement_snapshot_t__snap, app_state_t__state);
            /*
 * [EN] v1.72 scenario 6: the dead-battery latch changed, so slot
 * 203 must reach NVM (survives power cycles exactly like the
 * imbalance latch; only a battery swap clears it).
 */
            if (func__Charger_DeadTakePersistFlag() != false)
            {
#if MODULE_ESP
                func__EspLink_NvmMarkDirty(CHG_DEAD_SLOT_MASK_ID);
#endif
            }
#endif
#if MODULE_DIAG
            /*
 * [EN] Diag: min/max, power edge, fault edge, 1-sec tick.
 */
            func__Diag_UpdateMinMax(&measurement_snapshot_t__snap);
            if (measurement_snapshot_t__snap.valid != false)
            {
                if (BOOL__G__DiagPrevInputValid != false)
                {
                    if ((BOOL__G__DiagPrevInput != false) &&
                        (measurement_snapshot_t__snap.input_present == false))
                    {
                        func__Diag_RecordPowerOff();
                    }
                    else if ((BOOL__G__DiagPrevInput == false) &&
                             (measurement_snapshot_t__snap.input_present != false))
                    {
                        func__Diag_RecordPowerOn();
                    }
                }
                BOOL__G__DiagPrevInput = measurement_snapshot_t__snap.input_present;
                BOOL__G__DiagPrevInputValid = true;
            }
            if (fault_mask_t__faults != FAULT_NONE)
            {
                fault_mask_t fault_mask_t__newBits =
                    (fault_mask_t)(fault_mask_t__faults & (fault_mask_t)~FAULT_MASK_T__G__DiagPrev);
                if (fault_mask_t__newBits != FAULT_NONE)
                {
                    func__Diag_RecordFault(fault_mask_t__newBits, &measurement_snapshot_t__snap);
                }
            }
            FAULT_MASK_T__G__DiagPrev = fault_mask_t__faults;
            UINT16_T__G__DiagTickDiv++;
            if (UINT16_T__G__DiagTickDiv >= 100u)
            {
                UINT16_T__G__DiagTickDiv = 0u;
                func__Diag_Tick();
            }
#if MODULE_CHARGER
            /*
 * [EN] v1.113: the charge seconds are offered on EVERY pass and the
 * module takes them from the real uptime delta, so the count no
 * longer depends on this loop's rate: a pass that takes longer
 * than 10 ms can no longer lose charge time. While the channel
 * is idle this call is one comparison and nothing else.
 */
            if (func__Charger_IsChannelActive(0u) != false)
            {
                func__Diag_AddChargeSec(0u);
            }
            if (func__Charger_IsChannelActive(1u) != false)
            {
                func__Diag_AddChargeSec(1u);
            }
#endif
#endif
            (void)app_state_t__state;
        }
        /*
 * [EN] Watchdog pump (user order 2026-09-27): refresh the IWDG only
 * when every supervised task checked in fresh (see bsp_iwdg.h).
 */
        func__BspIwdg_PollKick(func__Rtos_TicksToMilliseconds(osKernelGetTickCount()));
        func__Rtos_DelayMilliseconds(APP_CONFIG.control_period_ms);
#else
        func__BspIwdg_PollKick(func__Rtos_TicksToMilliseconds(osKernelGetTickCount()));
        func__Rtos_DelayMilliseconds(1000u);
#endif
    }
}
