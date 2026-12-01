/*
 * @file    host_test_parser.c
 * @brief   [EN] Host regression test for the production EspLink parser and the
 *              Wi-Fi power policy, driven through the real func__EspLink_Run.
 * Host regression test for the production EspLink byte parser, the one-shot
 * LUT_RESET authorization predicate and the ESP power policy. The production
 * esp_link.c is compiled directly; only the module graph around it (UART byte
 * source, measurement globals, charger/imbalance/CalLut/NVM calls) is stubbed.
 * The logical BSP input-detect read and the charger manual-test call stay REAL
 * calls that this file answers, so neither edge is compiled out of the policy.
 */
#include "esp_link.h"
#include "esp_link_nvm.h"
#include "app_config.h"
#include "bsp_gpio.h"
#include "bsp_uart.h"
#include "measurement.h"
#include "charger.h"
#include "imbalance.h"
#include "cal_lut.h"
#include "changeover.h"
#include "ui_led.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
static unsigned g_checks;
static unsigned g_failures;
#define CHECK(condition) do { \
    g_checks++; \
    if (!(condition)) { \
        g_failures++; \
        (void)fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #condition); \
    } \
} while (0)
static uint16_t crc16_byte(uint16_t crc, uint8_t byte)
{
    uint8_t bit;
    crc ^= (uint16_t)byte << 8;
    for (bit = 0u; bit < 8u; bit++)
    {
        crc = ((crc & 0x8000u) != 0u) ?
            (uint16_t)((crc << 1) ^ 0x1021u) : (uint16_t)(crc << 1);
    }
    return crc;
}
static uint16_t frame_crc(uint8_t version,
                          uint8_t type,
                          uint8_t lengthLo,
                          uint8_t lengthHi,
                          const uint8_t *payload,
                          uint16_t length)
{
    uint16_t crc = (uint16_t)ESPLINK_CRC16_INIT;
    uint16_t index;
    crc = crc16_byte(crc, version);
    crc = crc16_byte(crc, type);
    crc = crc16_byte(crc, lengthLo);
    crc = crc16_byte(crc, lengthHi);
    for (index = 0u; index < length; index++)
    {
        crc = crc16_byte(crc, payload[index]);
    }
    return crc;
}
/*
 * [EN] Byte source for the REAL func__EspLink_Run. In queue mode feed_frame
 *      pushes the frame into the buffer that func__BspUart_ReadByte serves, so
 *      a command reaches the policy through the production parse loop of Run
 *      instead of through a host probe. Outside queue mode the bytes go to the
 *      parser probe exactly as before.
 */
static uint8_t g_rxQueue[128];
static uint16_t g_rxQueueLen;
static uint16_t g_rxQueuePos;
static bool g_rxQueueMode;
static void emit_byte(uint8_t byte)
{
    if (g_rxQueueMode)
    {
        if (g_rxQueueLen < (uint16_t)sizeof(g_rxQueue))
        {
            g_rxQueue[g_rxQueueLen] = byte;
            g_rxQueueLen++;
        }
    }
    else
    {
        func__EspLink_HostTest_FeedByte(byte);
    }
}
static void rx_queue_reset(void)
{
    g_rxQueueLen = 0u;
    g_rxQueuePos = 0u;
}
static void feed_frame(uint8_t type,
                       const uint8_t *payload,
                       uint16_t length,
                       bool corruptCrc)
{
    uint16_t crc;
    uint16_t index;
    crc = frame_crc((uint8_t)ESPLINK_PROTOCOL_VERSION,
                    type,
                    (uint8_t)(length & 0xFFu),
                    (uint8_t)(length >> 8),
                    payload,
                    length);
    emit_byte((uint8_t)ESPLINK_SOF_BYTE0);
    emit_byte((uint8_t)ESPLINK_SOF_BYTE1);
    emit_byte((uint8_t)ESPLINK_PROTOCOL_VERSION);
    emit_byte(type);
    emit_byte((uint8_t)(length & 0xFFu));
    emit_byte((uint8_t)(length >> 8));
    for (index = 0u; index < length; index++)
    {
        emit_byte(payload[index]);
    }
    emit_byte((uint8_t)((crc & 0xFFu) ^ (corruptCrc ? 1u : 0u)));
    emit_byte((uint8_t)(crc >> 8));
}
/*
 * [EN] v1.111 handshake stubs: the ACK leaves through the UART port, so the
 *      test captures the real frame bytes instead of transmitting them, and
 *      provides the one config value the ACK reports (telemetry period).
 */
static uint8_t g_tx[64];
static uint16_t g_txLen;
bool func__BspUart_Write(const uint8_t *uint8_t__data, uint16_t uint16_t__length)
{
    uint16_t index;
    g_txLen = (uint16_t__length > (uint16_t)sizeof(g_tx)) ? (uint16_t)sizeof(g_tx)
                                                          : uint16_t__length;
    for (index = 0u; index < g_txLen; index++)
    {
        g_tx[index] = uint8_t__data[index];
    }
    return true;
}
/*
 * [EN] Module graph around func__EspLink_Run. Measurement publishes its
 *      results as volatile globals that the telemetry frame reads; the host
 *      build defines them here instead of linking measurement.c. The two BSP
 *      edges the policy really uses - the UART byte source and the logical
 *      input-detect signal - are answered from test state, and so is the
 *      charger manual-test flag, so none of the three paths is compiled out.
 */
volatile bool BOOL__G__MeasDataValid = false;
volatile uint32_t UINT32_T__G__MeasInputVoltageMv = 0u;
volatile uint32_t UINT32_T__G__MeasBattery24Mv = 0u;
volatile uint32_t UINT32_T__G__MeasBattery12Mv = 0u;
volatile uint32_t UINT32_T__G__MeasBatteryLowMv = 0u;
volatile uint32_t UINT32_T__G__MeasBatteryHighMv = 0u;
volatile uint32_t UINT32_T__G__MeasVddaMv = 0u;
volatile uint32_t UINT32_T__G__MeasVinRawCounts = 0u;
volatile uint32_t UINT32_T__G__MeasV24RawCounts = 0u;
volatile uint32_t UINT32_T__G__MeasV12RawCounts = 0u;
volatile uint32_t UINT32_T__G__MeasVrefintRawCounts = 0u;
volatile uint32_t UINT32_T__G__MeasCurrent1Ma = 0u;
volatile uint32_t UINT32_T__G__MeasCurrent2Ma = 0u;
volatile uint32_t UINT32_T__G__MeasCurrent1RawCounts = 0u;
volatile uint32_t UINT32_T__G__MeasCurrent1ShuntUv = 0u;
volatile uint32_t UINT32_T__G__MeasCurrent1MaUnfiltered = 0u;
volatile uint32_t UINT32_T__G__MeasCurrent2RawCounts = 0u;
volatile uint32_t UINT32_T__G__MeasCurrent2ShuntUv = 0u;
volatile uint32_t UINT32_T__G__MeasCurrent2MaUnfiltered = 0u;
volatile uint32_t UINT32_T__G__ChargerDiag[CHG_DIAG_COUNT] = {0u};
volatile uint32_t UINT32_T__G__ChargerIest1Ma = 0u;
volatile uint32_t UINT32_T__G__ChargerIest2Ma = 0u;
static imbalance_outputs_t g_imbalanceOutputs;
static bool g_input24vPresent;
static bool g_manualTestModeActive;
static uint32_t g_manualTestModeCalls;
/* ==================== BSP stubs ==================== */
bool func__BspUart_ReadByte(uint8_t *uint8_t__byte)
{
    if (g_rxQueuePos >= g_rxQueueLen)
    {
        return false;
    }
    *uint8_t__byte = g_rxQueue[g_rxQueuePos];
    g_rxQueuePos++;
    return true;
}
/*
 * [EN] The logical input-detect signal (board reference: PB4, active high).
 *      The power policy reads it directly, so this stub is the seam that
 *      proves the policy follows the PIN and not the ADC validity bit.
 */
bool func__BspGpio_Read(bsp_gpio_id_t bsp_gpio_id_t__id)
{
    if (bsp_gpio_id_t__id == BSP_GPIO_INPUT_24V_PRESENT)
    {
        return g_input24vPresent;
    }
    return false;
}
/* ==================== Module stubs ==================== */
bool func__Charger_IsManualTestModeActive(void)
{
    g_manualTestModeCalls++;
    return g_manualTestModeActive;
}
bool func__Charger_GetChannelEspEnable(uint8_t uint8_t__channelIndex)
{
    (void)uint8_t__channelIndex;
    return false;
}
bool func__Charger_IsAnyChannelInThermalRest(void)
{
    return false;
}
uint8_t func__Charger_DeadMask(void)
{
    return 0u;
}
uint32_t func__Charger_DeadElapsedSeconds(uint8_t uint8_t__channelIndex)
{
    (void)uint8_t__channelIndex;
    return 0u;
}
void func__Imbalance_GetOutputs(imbalance_outputs_t *imbalance_outputs_t__outputs)
{
    *imbalance_outputs_t__outputs = g_imbalanceOutputs;
}
void func__CalLut_Tick(void)
{
}
void func__EspLink_NvmTick(void)
{
}
/*
 * [EN] Changeover answer for the recovery HOLD TIME EspLink reads LIVE since
 *      2026-11-20 (id 150). The default mirrors the compiled Changeover
 *      default; a scenario moves it to prove EspLink honours the live parameter
 *      instead of its own fallback. The rest floor (id 165) is no longer an
 *      input to the Wi-Fi recovery: the battery door is the BatteryRun ladder.
 */
static uint32_t g_changeoverHealthyHoldMs = 10000u;
bool func__Changeover_GetParam(uint8_t uint8_t__paramId, uint32_t *uint32_t__value)
{
    if (uint32_t__value == NULL)
    {
        return false;
    }
    if (uint8_t__paramId == CHANGEOVER_PARAM_HEALTHY_HOLD_MS)
    {
        *uint32_t__value = g_changeoverHealthyHoldMs;
        return true;
    }
    return false;
}
/*
 * [EN] The UI answer for the BatteryRun ladder top edge (id 50, the percent at
 *      or above which no beep is wanted at all and the ladder is released).
 *      EspLink reads it LIVE since 2026-11-21 (user order): one panel setting
 *      decides both "the beep may quiet down" and "the Wi-Fi may come back", so
 *      the two modules cannot drift apart on a compressed percent map.
 */
static uint32_t g_uiLadderReleasePct = 40u;
bool func__Ui_GetAlarmParam(uint8_t uint8_t__paramId, uint32_t *uint32_t__value)
{
    if (uint32_t__value == NULL)
    {
        return false;
    }
    if (uint8_t__paramId == UI_ALARM_PARAM_RUN_BEEP_START_PCT)
    {
        *uint32_t__value = g_uiLadderReleasePct;
        return true;
    }
    return false;
}
const app_config_t APP_CONFIG =
{
    .ui_selftest_led_ms   = 500u,
    .ui_boot_beep_ms      = 150u,
    .control_period_ms    = 10u,
    .protection_period_ms = 5u,
    .comm_period_ms       = 100u
};
/* ==================== Power-policy helpers ==================== */
/*
 * [EN] Pack voltages on the host percent scale compiled into esp_link.c
 *      (21000 mV = 0 %, 29000 mV = 100 %): 21300 mV is the voltage the user
 *      measured on the failing device and lands on 3 %.
 */
#define TEST_BAT_MV_3PCT    21300u
#define TEST_BAT_MV_19PCT   22520u
#define TEST_BAT_MV_21PCT   22680u
#define TEST_BAT_MV_22PCT   22760u
#define TEST_BAT_MV_50PCT   25000u
/*
 * [EN] Recovery-gate voltages (2026-11-21, user order). The battery door of a
 *      latched cutoff is the BatteryRun ladder: the pack must read at or above
 *      the ladder top edge (live UI id 50, default 40 % = 24200 mV on this host
 *      map) and hold there for the Changeover healthy-hold time (live id 150,
 *      default 10000 ms). The zones below are about that percent, and LADDER40
 *      deliberately sits UNDER the 25000 mV rest floor the previous rule needed,
 *      so a passing test proves the rest floor is no longer the gate:
 *        - DIP      : 0 %, a break in the evidence, restarts the window;
 *        - UNDER40  : one percent below the ladder - must NOT recover;
 *        - LADDER40 : exactly at the ladder - recovers after the full hold;
 *        - MID      : 25 %, above the cutoff but under the ladder - no recovery;
 *        - RESTED   : 56 %, well above the ladder - recovers after the hold;
 *        - HIGH     : 68 %, above a cutoff raised to 60 % as well.
 */
#define TEST_BAT_MV_DIP     21000u
#define TEST_BAT_MV_MID     23000u
#define TEST_BAT_MV_RESTED  25500u
#define TEST_BAT_MV_HIGH    26500u
/* [EN] Host percent map of esp_link.c: 21000 mV = 0 %, 80 mV per percent. */
#define TEST_MV_FROM_PCT(pct) (21000u + ((uint32_t)(pct) * 80u))
#define TEST_BAT_MV_LADDER40 TEST_MV_FROM_PCT(40u)
#define TEST_BAT_MV_UNDER40  TEST_MV_FROM_PCT(39u)
#define TEST_STEP_MS        100u   /* APP_CONFIG.comm_period_ms of this build */
static measurement_snapshot_t g_snapshot;
static fault_mask_t g_faults;
static void snapshot_set(bool valid, bool inputPresent, uint32_t bat24Mv)
{
    g_snapshot.v_in_mv = (inputPresent != false) ? 24000u : 0u;
    g_snapshot.v_bat24_mv = bat24Mv;
    g_snapshot.v_bat12_mv = bat24Mv / 2u;
    g_snapshot.v_bat_low_mv = bat24Mv / 2u;
    g_snapshot.v_bat_high_mv = bat24Mv / 2u;
    g_snapshot.i_ch1_ma = 0u;
    g_snapshot.i_ch2_ma = 0u;
    g_snapshot.input_present = inputPresent;
    g_snapshot.valid = valid;
}
static void run_once(void)
{
    func__EspLink_Run(&g_snapshot, g_faults);
}
static void run_repeat(unsigned int count)
{
    unsigned int index;
    for (index = 0u; index < count; index++)
    {
        run_once();
    }
}
static void run_null_repeat(unsigned int count)
{
    unsigned int index;
    for (index = 0u; index < count; index++)
    {
        func__EspLink_Run(NULL, g_faults);
    }
}
int main(void)
{
    uint8_t crcPayload = 0u;
    uint8_t crcType;
    uint16_t crc;
    bool foundCrcHighAa = false;
    printf("== EspLink parser host test ==\n");
    func__EspLink_HostTest_Reset();
    /* A normal zero-length frame is accepted. */
    feed_frame(0x01u, NULL, 0u, false);
    CHECK(func__EspLink_HostTest_AcceptedFrames() == 1u);
    CHECK(func__EspLink_HostTest_CrcErrors() == 0u);
    /* Version mismatch: the mismatch byte is not AA, so the following frame
       starts normally. */
    func__EspLink_HostTest_FeedByte((uint8_t)ESPLINK_SOF_BYTE0);
    func__EspLink_HostTest_FeedByte((uint8_t)ESPLINK_SOF_BYTE1);
    func__EspLink_HostTest_FeedByte(0x7Fu);
    feed_frame(0x02u, NULL, 0u, false);
    CHECK(func__EspLink_HostTest_VersionErrors() == 1u);
    CHECK(func__EspLink_HostTest_AcceptedFrames() == 2u);
    /* An impossible length whose high byte is AA must retain that AA. */
    func__EspLink_HostTest_Reset();
    func__EspLink_HostTest_FeedByte((uint8_t)ESPLINK_SOF_BYTE0);
    func__EspLink_HostTest_FeedByte((uint8_t)ESPLINK_SOF_BYTE1);
    func__EspLink_HostTest_FeedByte((uint8_t)ESPLINK_PROTOCOL_VERSION);
    func__EspLink_HostTest_FeedByte(0x03u);
    func__EspLink_HostTest_FeedByte(0x00u);
    func__EspLink_HostTest_FeedByte((uint8_t)ESPLINK_SOF_BYTE0);
    func__EspLink_HostTest_FeedByte((uint8_t)ESPLINK_SOF_BYTE1);
    func__EspLink_HostTest_FeedByte((uint8_t)ESPLINK_PROTOCOL_VERSION);
    func__EspLink_HostTest_FeedByte(0x04u);
    func__EspLink_HostTest_FeedByte(0x00u);
    func__EspLink_HostTest_FeedByte(0x00u);
    crc = frame_crc((uint8_t)ESPLINK_PROTOCOL_VERSION, 0x04u, 0u, 0u, NULL, 0u);
    func__EspLink_HostTest_FeedByte((uint8_t)crc);
    func__EspLink_HostTest_FeedByte((uint8_t)(crc >> 8));
    CHECK(func__EspLink_HostTest_AcceptedFrames() == 1u);
    /* CRC error with CRC-HI == AA: the following 55 must be consumed as
       SOF1, not discarded. Search a tiny valid frame space for such a CRC so
       this test exercises the exact byte boundary rather than assuming one. */
    for (crcType = 0u; crcType != 0xFFu; crcType++)
    {
        crc = frame_crc((uint8_t)ESPLINK_PROTOCOL_VERSION,
                        crcType, 1u, 0u, &crcPayload, 1u);
        if ((uint8_t)(crc >> 8) == (uint8_t)ESPLINK_SOF_BYTE0)
        {
            foundCrcHighAa = true;
            break;
        }
    }
    CHECK(foundCrcHighAa);
    if (foundCrcHighAa)
    {
        func__EspLink_HostTest_Reset();
        feed_frame(crcType, &crcPayload, 1u, true);
        func__EspLink_HostTest_FeedByte((uint8_t)ESPLINK_SOF_BYTE1);
        func__EspLink_HostTest_FeedByte((uint8_t)ESPLINK_PROTOCOL_VERSION);
        func__EspLink_HostTest_FeedByte(0x05u);
        func__EspLink_HostTest_FeedByte(0x00u);
        func__EspLink_HostTest_FeedByte(0x00u);
        crc = frame_crc((uint8_t)ESPLINK_PROTOCOL_VERSION, 0x05u,
                        0u, 0u, NULL, 0u);
        func__EspLink_HostTest_FeedByte((uint8_t)crc);
        func__EspLink_HostTest_FeedByte((uint8_t)(crc >> 8));
        CHECK(func__EspLink_HostTest_CrcErrors() == 1u);
        CHECK(func__EspLink_HostTest_AcceptedFrames() == 1u);
    }
    /* LUT_RESET is one-shot and requires a fresh successful commit ACK. A
       successful zero-point commit is intentionally accepted even though no
       active flash table remains. */
    func__EspLink_HostTest_Reset();
    CHECK(func__EspLink_HostTest_TryReset(true, true) == false);
    func__EspLink_HostTest_RecordCommitAck(false);
    CHECK(func__EspLink_HostTest_TryReset(true, true) == false);
    func__EspLink_HostTest_RecordCommitAck(true);
    CHECK(func__EspLink_HostTest_TryReset(false, true) == false);
    CHECK(func__EspLink_HostTest_TryReset(true, false) == true);
    CHECK(func__EspLink_HostTest_TryReset(true, true) == false);
    func__EspLink_HostTest_RecordCommitAck(true);
    CHECK(func__EspLink_HostTest_TryReset(true, true) == true);
    /* Hybrid Wi-Fi power-saving scenario on STM32:
       1) Mains input present: CH_PD stays ON, battery idle timer stays 0.
       2) Battery (input_present == false), no client:
          - First 30 minutes (1800000 ms): CH_PD stays ON.
          - After 30 minutes: cycles 2 minutes OFF (120000 ms) then 1 minute ON (60000 ms).
       3) Client connects (via ESPLINK_MSG_WIFI_CLIENT_STATE 0x33 frame or notify):
          - CH_PD immediately turns ON and stays ON, battery idle timer resets to 0.
          - When client disconnects, the 30-minute timer starts fresh from 0. */
    func__EspLink_HostTest_Reset();
    CHECK(func__EspLink_IsPowerOn() == true);
    CHECK(func__EspLink_GetBatteryIdleElapsedMs() == 0u);
    /* Mains input present -> stays ON, idle timer 0 */
    func__EspLink_PowerSaveTick(true, true, 600000u);
    CHECK(func__EspLink_IsPowerOn() == true);
    CHECK(func__EspLink_GetBatteryIdleElapsedMs() == 0u);
    /* On battery, no client: 29 minutes 59.9 seconds -> still in first 30 min (ON) */
    func__EspLink_PowerSaveTick(false, true, 1799900u);
    CHECK(func__EspLink_IsPowerOn() == true);
    CHECK(func__EspLink_GetBatteryIdleElapsedMs() == 1799900u);
    /* Reach exactly 30 minutes (1800000 ms) -> enters 2-minute OFF window */
    func__EspLink_PowerSaveTick(false, true, 100u);
    CHECK(func__EspLink_GetBatteryIdleElapsedMs() == 1800000u);
    CHECK(func__EspLink_IsPowerOn() == false);
    /* After 119.9 seconds in OFF window -> still OFF */
    func__EspLink_PowerSaveTick(false, true, 119900u);
    CHECK(func__EspLink_IsPowerOn() == false);
    /* At 120 seconds after 30-min mark -> enters 1-minute ON window */
    func__EspLink_PowerSaveTick(false, true, 100u);
    CHECK(func__EspLink_IsPowerOn() == true);
    /* After 59.9 seconds in ON window -> still ON */
    func__EspLink_PowerSaveTick(false, true, 59900u);
    CHECK(func__EspLink_IsPowerOn() == true);
    /* At 180 seconds after 30-min mark (end of 1-min ON window) -> next 2-min OFF window */
    func__EspLink_PowerSaveTick(false, true, 100u);
    CHECK(func__EspLink_IsPowerOn() == false);
    /* Client connects via 0x33 frame [1] -> wakes immediately, resets 30-min timer */
    {
        uint8_t connectedPayload = 1u;
        feed_frame((uint8_t)ESPLINK_MSG_WIFI_CLIENT_STATE, &connectedPayload, 1u, false);
    }
    CHECK(func__EspLink_IsWifiClientConnected() == true);
    CHECK(func__EspLink_IsPowerOn() == true);
    CHECK(func__EspLink_GetBatteryIdleElapsedMs() == 0u);
    /* Client disconnects via 0x33 frame [0] -> 30-minute timer starts over from 0 */
    {
        uint8_t disconnectedPayload = 0u;
        feed_frame((uint8_t)ESPLINK_MSG_WIFI_CLIENT_STATE, &disconnectedPayload, 1u, false);
    }
    CHECK(func__EspLink_IsWifiClientConnected() == false);
    func__EspLink_PowerSaveTick(false, true, 600000u);
    CHECK(func__EspLink_IsPowerOn() == true);
    CHECK(func__EspLink_GetBatteryIdleElapsedMs() == 600000u);
    /* Mains input returns -> timer resets to 0 and stays ON */
    func__EspLink_PowerSaveTick(true, true, 100u);
    CHECK(func__EspLink_IsPowerOn() == true);
    CHECK(func__EspLink_GetBatteryIdleElapsedMs() == 0u);
    /* Battery < 20% cutoff on battery power:
       - At 20%, ESP still operates normally on battery.
       - Below 20% (e.g. 19%) on battery, ESP turns completely OFF and refuses
         to turn on even if a client notification arrives.
       - When mains input is present, ESP turns back ON even if battery < 20%. */
    func__EspLink_HostTest_Reset();
    func__EspLink_SetBatteryPercent(20u);
    CHECK(func__EspLink_GetBatteryPercent() == 20u);
    func__EspLink_PowerSaveTick(false, true, 1000u);
    CHECK(func__EspLink_IsPowerOn() == true);
    func__EspLink_SetBatteryPercent(19u);
    func__EspLink_PowerSaveTick(false, true, 100u);
    CHECK(func__EspLink_IsPowerOn() == false);
    /* v1.108: the LOGICAL off is immediate (the policy is unchanged), but the
       physical CH_PD stays up for ESPLINK_POWER_OFF_GRACE_MS so the last
       telemetry frame (the mains cut) reaches the panel and its state log can
       write the row before the chip dies (user order 2026-10-24: "the log must
       be complete"). */
    CHECK(func__EspLink_IsPinPowered() == true);
    func__EspLink_PowerSaveTick(false, true, 200u);
    CHECK(func__EspLink_IsPinPowered() == true);
    func__EspLink_PowerSaveTick(false, true, 250u);
    CHECK(func__EspLink_IsPinPowered() == false);
    /* 2026-11-21 (user order): the battery door of a latched cutoff is the
       BatteryRun ladder, not a rest voltage. Under the ladder top edge (live UI
       id 50, default 40 %) nothing opens the latch however long it holds; at or
       above it the pack must hold for the Changeover healthy-hold time (live id
       150, default 10 s) and the 100th unbroken cycle opens the latch. A
       percent above the cutoff but under the ladder is still not a recovery
       reason, and a client notification still may not open the latch. */
    {
        unsigned int index;
        func__EspLink_SetBatteryPercent(20u);
        func__EspLink_PowerSaveTick(false, true, 100u);
        CHECK(func__EspLink_IsPowerOn() == false);
        func__EspLink_SetBatteryPercent(21u);
        func__EspLink_PowerSaveTick(false, true, 100u);
        CHECK(func__EspLink_IsPowerOn() == false);
        func__EspLink_NotifyWifiClientState(true);
        CHECK(func__EspLink_IsPowerOn() == false);
        CHECK(func__EspLink_IsWifiClientConnected() == false);
        func__EspLink_SetBatteryPercent(22u);
        func__EspLink_PowerSaveTick(false, true, 100u);
        CHECK(func__EspLink_IsPowerOn() == false);
        /* 20 s above the cutoff but under the ladder: the window never even
           starts, so the ladder percent is the binding gate, not the hold. */
        for (index = 0u; index < 200u; index++)
        {
            func__EspLink_PowerSaveTick(false, true, 100u);
        }
        CHECK(func__EspLink_IsPowerOn() == false);
        CHECK(func__EspLink_HostTest_LadderHoldMs() == 0u);
        /* One percent under the ladder edge, for 20 s as well: still nothing. */
        func__EspLink_SetBatteryPercent(39u);
        for (index = 0u; index < 200u; index++)
        {
            func__EspLink_PowerSaveTick(false, true, 100u);
        }
        CHECK(func__EspLink_IsPowerOn() == false);
        CHECK(func__EspLink_HostTest_LadderHoldMs() == 0u);
        /* At the ladder edge the window starts - 24200 mV, well UNDER the
           25000 mV rest floor the previous rule needed, which is the point. */
        func__EspLink_SetBatteryPercent(40u);
        func__EspLink_PowerSaveTick(false, true, 100u);
        CHECK(func__EspLink_HostTest_LadderHoldMs() == 100u);
        CHECK(func__EspLink_IsPowerOn() == false);
        /* Half a window earned, then one percent below the ladder breaks it. */
        for (index = 0u; index < 49u; index++)
        {
            func__EspLink_PowerSaveTick(false, true, 100u);
        }
        CHECK(func__EspLink_HostTest_LadderHoldMs() == 5000u);
        func__EspLink_SetBatteryPercent(39u);
        func__EspLink_PowerSaveTick(false, true, 100u);
        CHECK(func__EspLink_HostTest_LadderHoldMs() == 0u);
        CHECK(func__EspLink_IsPowerOn() == false);
        /* A cycle without a valid measurement breaks it exactly the same way. */
        func__EspLink_SetBatteryPercent(40u);
        func__EspLink_PowerSaveTick(false, false, 100u);
        CHECK(func__EspLink_HostTest_LadderHoldMs() == 0u);
        /* Earning it again from zero: the 100th unbroken cycle opens the latch,
           not the 99th. */
        func__EspLink_PowerSaveTick(false, true, 100u);
        for (index = 0u; index < 98u; index++)
        {
            func__EspLink_PowerSaveTick(false, true, 100u);
        }
        CHECK(func__EspLink_HostTest_LadderHoldMs() == 9900u);
        CHECK(func__EspLink_IsPowerOn() == false);
        func__EspLink_PowerSaveTick(false, true, 100u);
        CHECK(func__EspLink_IsPowerOn() == true);
        CHECK(func__EspLink_HostTest_LadderHoldMs() == 0u);
        /* Closing stays immediate after a recovery: one sample below the cutoff
           switches the ESP off again, with the usual 400 ms CH_PD grace. */
        func__EspLink_SetBatteryPercent(19u);
        func__EspLink_PowerSaveTick(false, true, 100u);
        CHECK(func__EspLink_IsPowerOn() == false);
        /* The INPUT door is untouched by this change: a single sample does not
           open the latch, the signal must hold WITHOUT A BREAK for
           ESPLINK_WIFI_INPUT_STABLE_MS. */
        func__EspLink_PowerSaveTick(true, true, 100u);
        CHECK(func__EspLink_IsPowerOn() == false);
        CHECK(func__EspLink_HostTest_InputHoldMs() == 100u);
        for (index = 0u; index < 298u; index++)
        {
            func__EspLink_PowerSaveTick(true, true, 100u);
        }
        CHECK(func__EspLink_HostTest_InputHoldMs() == 29900u);
        CHECK(func__EspLink_IsPowerOn() == false);
        func__EspLink_PowerSaveTick(true, true, 100u);
        CHECK(func__EspLink_IsPowerOn() == true);
        CHECK(func__EspLink_GetBatteryIdleElapsedMs() == 0u);
    }
    /* Configurable Wi-Fi parameters 143..146 via ApplyParam / GetParam */
    {
        uint32_t applied = 0u;
        uint32_t readBack = 0u;
        func__EspLink_HostTest_Reset();
        CHECK(func__EspLink_GetParam(ESPLINK_PARAM_WIFI_IDLE_LOW_POWER_MS, &readBack) == true);
        CHECK(readBack == 1800000u);
        CHECK(func__EspLink_GetParam(ESPLINK_PARAM_WIFI_CYCLE_ON_MS, &readBack) == true);
        CHECK(readBack == 60000u);
        CHECK(func__EspLink_GetParam(ESPLINK_PARAM_WIFI_CYCLE_OFF_MS, &readBack) == true);
        CHECK(readBack == 120000u);
        CHECK(func__EspLink_GetParam(ESPLINK_PARAM_WIFI_BAT_CUTOFF_PCT, &readBack) == true);
        CHECK(readBack == 20u);
        CHECK(func__EspLink_ApplyParam(ESPLINK_PARAM_WIFI_IDLE_LOW_POWER_MS, 900000u, &applied) == true);
        CHECK(func__EspLink_ApplyParam(ESPLINK_PARAM_WIFI_CYCLE_ON_MS, 45000u, &applied) == true);
        CHECK(func__EspLink_ApplyParam(ESPLINK_PARAM_WIFI_CYCLE_OFF_MS, 90000u, &applied) == true);
        CHECK(func__EspLink_ApplyParam(ESPLINK_PARAM_WIFI_BAT_CUTOFF_PCT, 35u, &applied) == true);
        CHECK(applied == 35u);
        /* func__EspLink_Init runs in TaskComm after func__EspLink_NvmInit in App_Init;
           it must NOT overwrite NVM-restored Wi-Fi parameters 143..146. */
        func__EspLink_Init();
        CHECK(func__EspLink_GetParam(ESPLINK_PARAM_WIFI_IDLE_LOW_POWER_MS, &readBack) == true && readBack == 900000u);
        CHECK(func__EspLink_GetParam(ESPLINK_PARAM_WIFI_CYCLE_ON_MS, &readBack) == true && readBack == 45000u);
        CHECK(func__EspLink_GetParam(ESPLINK_PARAM_WIFI_CYCLE_OFF_MS, &readBack) == true && readBack == 90000u);
        CHECK(func__EspLink_GetParam(ESPLINK_PARAM_WIFI_BAT_CUTOFF_PCT, &readBack) == true && readBack == 35u);
        func__EspLink_SetBatteryPercent(30u);
        func__EspLink_PowerSaveTick(false, true, 100u);
        CHECK(func__EspLink_IsPowerOn() == false);
    }
    /* v1.110 boot contract (user symptom 2026-10-25: "board on, ESP dead, no
       Wi-Fi at all"). The board port starts with CH_PD LOW, so the module must
       really DRIVE the pin high once when the link comes up - before this
       check the power-on branch believed the pin was already up, skipped the
       write, and the ESP8266 stayed switched off for the whole run.
       In the host build every physical write is counted instead of executed. */
    func__EspLink_HostTest_Reset();
    CHECK(func__EspLink_HostTest_ChPdHighWrites() == 0u);
    func__EspLink_Init();
    CHECK(func__EspLink_HostTest_ChPdHighWrites() == 1u);
    CHECK(func__EspLink_IsPinPowered() == true);
    CHECK(func__EspLink_IsPowerOn() == true);
    /* A second Init must be harmless and must not count as another boot. */
    func__EspLink_Init();
    CHECK(func__EspLink_HostTest_ChPdHighWrites() == 2u);
    /* v1.111 handshake: the ESP sends HELLO, the board answers HELLO_ACK and
       only then claims the link. These checks are the machine-verified form of
       "the two sides shook hands and the connection was correct":
       the answer carries the board's own receive health, so a panel can show
       accepted frames / CRC errors / version mismatches instead of a guess. */
    {
        uint8_t hello[8];
        uint8_t badHello[8];
        func__EspLink_HostTest_Reset();
        g_txLen = 0u;
        CHECK(func__EspLink_IsHandshakeOk() == false);
        CHECK(func__EspLink_HandshakeCount() == 0u);
        hello[0] = (uint8_t)ESPLINK_PROTOCOL_VERSION;
        hello[1] = 7u;                                  /* ESP firmware version */
        hello[2] = (uint8_t)ESPLINK_ESP_ROLE_USER;
        hello[3] = 1u;                                  /* wifi client connected */
        hello[4] = 0x10u;
        hello[5] = 0x27u;                               /* uptime 10000 s */
        hello[6] = 0x00u;
        hello[7] = 0x00u;
        CHECK(func__EspLink_HostTest_HandleHello(hello, 8u) == true);
        CHECK(func__EspLink_IsHandshakeOk() == true);
        CHECK(func__EspLink_HandshakeCount() == 1u);
        /* The ACK must be a real frame: SOF, protocol version, HELLO_ACK type,
           the declared length and a CRC that the parser itself accepts. */
        CHECK(g_txLen == (uint16_t)(ESPLINK_FRAME_HEADER_SIZE +
                                    ESPLINK_HELLO_ACK_LEN +
                                    ESPLINK_FRAME_CHECKSUM_SIZE));
        CHECK(g_tx[0] == (uint8_t)ESPLINK_SOF_BYTE0);
        CHECK(g_tx[1] == (uint8_t)ESPLINK_SOF_BYTE1);
        CHECK(g_tx[2] == (uint8_t)ESPLINK_PROTOCOL_VERSION);
        CHECK(g_tx[3] == (uint8_t)ESPLINK_MSG_HELLO_ACK);
        CHECK(g_tx[4] == (uint8_t)ESPLINK_HELLO_ACK_LEN);
        CHECK(g_tx[5] == 0u);
        /* payload[0] proto, payload[1] board fw, payload[2] flags, [3] reserved */
        CHECK(g_tx[6] == (uint8_t)ESPLINK_PROTOCOL_VERSION);
        CHECK(g_tx[7] == (uint8_t)ESPLINK_BOARD_FW_VERSION);
        CHECK((g_tx[8] & (uint8_t)ESPLINK_BOARD_FLAG_DIAG) != 0u);
        /* payload[20..23] echoes the ESP uptime of THIS hello */
        CHECK(g_tx[26] == 0x10u);
        CHECK(g_tx[27] == 0x27u);
        CHECK(g_tx[28] == 0x00u);
        CHECK(g_tx[29] == 0x00u);
        /* The answer must carry the board's OWN receive health, so the panel
           can prove the exchange was correct instead of only present. Payload
           layout (after the 6-byte header): [0] wire ver, [1] board fw,
           [2] flags, [3] reserved, [4..7] board uptime, [8..11] frames
           accepted, [12..13] CRC errors, [14..15] version errors,
           [16..17] parameter count, [18..19] comm period, [20..23] our uptime. */
        CHECK(g_tx[14] == 0u && g_tx[15] == 0u && g_tx[16] == 0u && g_tx[17] == 0u);
        CHECK(g_tx[18] == 0u && g_tx[19] == 0u);
        CHECK(g_tx[22] == (uint8_t)(ESPLINK_PARAM_COUNT & 0xFFu));
        CHECK(g_tx[23] == (uint8_t)((ESPLINK_PARAM_COUNT >> 8) & 0xFFu));
        CHECK(g_tx[24] == (uint8_t)(APP_CONFIG.comm_period_ms & 0xFFu));
        CHECK(g_tx[25] == (uint8_t)((APP_CONFIG.comm_period_ms >> 8) & 0xFFu));
        /* Feeding the answer back through the production parser proves the
           CRC is the one the other side computes. */
        func__EspLink_HostTest_Reset();
        {
            uint16_t index;
            for (index = 0u; index < g_txLen; index++)
            {
                func__EspLink_HostTest_FeedByte(g_tx[index]);
            }
        }
        CHECK(func__EspLink_HostTest_CrcErrors() == 0u);
        CHECK(func__EspLink_HostTest_AcceptedFrames() == 1u);
        CHECK(func__EspLink_HostTest_RxFrameOk() >= 1u);
        /* The reported counters are LIVE, not constants. (The host build's
           parser stops before the product dispatch graph, so the frame counter
           is driven through the real parser and the answer through the real
           HandleHello - both production code.) */
        func__EspLink_HostTest_Reset();
        feed_frame((uint8_t)ESPLINK_MSG_HELLO, hello, 8u, false);
        CHECK(func__EspLink_HostTest_RxFrameOk() == 1u);
        (void)func__EspLink_HostTest_HandleHello(hello, 8u);
        CHECK(g_tx[14] == 1u && g_tx[15] == 0u);
        /* one corrupt frame: the board counts the CRC error ... */
        feed_frame((uint8_t)ESPLINK_MSG_HELLO, hello, 8u, true);
        CHECK(func__EspLink_HostTest_CrcErrors() == 1u);
        /* ... and the NEXT answer reports it, so the panel sees a noisy wire. */
        (void)func__EspLink_HostTest_HandleHello(hello, 8u);
        CHECK(g_tx[18] == 1u && g_tx[19] == 0u);
        CHECK(g_tx[14] == 1u && g_tx[15] == 0u);
        /* A HELLO must change NOTHING outside the handshake. On battery the
           power schedule lives on the idle timer, and the client hold is what
           keeps the ESP awake; a 2 s HELLO routed into the client-state path
           would reset both forever and silently cancel the whole battery
           schedule. Regression guard for exactly that (audited 2026-10-25). */
        func__EspLink_HostTest_Reset();
        /* Mains present first, so the client-state path is genuinely armed
           (below cutoff / latched would just swallow the call and hide the
           regression we are guarding). */
        func__EspLink_PowerSaveTick(true, true, 100u);
        {
            uint8_t disconnectedPayload = 0u;
            feed_frame((uint8_t)ESPLINK_MSG_WIFI_CLIENT_STATE, &disconnectedPayload, 1u, false);
        }
        CHECK(func__EspLink_HostTest_WifiClientConnected() == false);
        CHECK(func__EspLink_HostTest_ClientHoldMs() == 0u);
        func__EspLink_HostTest_HandleHelloFrame(hello, 8u);
        CHECK(func__EspLink_IsHandshakeOk() == true);
        CHECK(func__EspLink_HostTest_WifiClientConnected() == false);
        CHECK(func__EspLink_HostTest_ClientHoldMs() == 0u);
        /* ... and the dispatcher really answered: a fresh ACK is on the wire. */
        CHECK(g_txLen == (uint16_t)(ESPLINK_FRAME_HEADER_SIZE +
                                    ESPLINK_HELLO_ACK_LEN +
                                    ESPLINK_FRAME_CHECKSUM_SIZE));
        CHECK(g_tx[3] == (uint8_t)ESPLINK_MSG_HELLO_ACK);
        /* ... and the battery schedule still advances after a HELLO. */
        func__EspLink_PowerSaveTick(false, true, 1000u);
        CHECK(func__EspLink_GetBatteryIdleElapsedMs() == 1000u);
        CHECK(func__EspLink_HostTest_ClientHoldMs() == 0u);
        CHECK(func__EspLink_HostTest_WifiClientConnected() == false);
        CHECK(func__EspLink_HostTest_ChPdHighWrites() == 0u);
        /* A HELLO with the wrong protocol version must NOT create a link. */
        badHello[0] = 0x7Fu;
        badHello[1] = 7u;
        badHello[2] = (uint8_t)ESPLINK_ESP_ROLE_USER;
        badHello[3] = 0u;
        badHello[4] = 0u;
        badHello[5] = 0u;
        badHello[6] = 0u;
        badHello[7] = 0u;
        func__EspLink_HostTest_Reset();
        CHECK(func__EspLink_HostTest_HandleHello(badHello, 8u) == false);
        CHECK(func__EspLink_IsHandshakeOk() == false);
        CHECK(func__EspLink_HandshakeCount() == 0u);
        /* A short HELLO is refused as well (no reading past the payload). */
        CHECK(func__EspLink_HostTest_HandleHello(hello, 4u) == false);
        CHECK(func__EspLink_IsHandshakeOk() == false);
        /* Timeout: three HELLOs' worth of silence drops the verdict, and the
           ESP coming back lifts it again without a reboot. */
        func__EspLink_HostTest_HandleHello(hello, 8u);
        CHECK(func__EspLink_IsHandshakeOk() == true);
        func__EspLink_HostTest_AdvanceHandshake(ESPLINK_HANDSHAKE_TIMEOUT_MS - 100u);
        CHECK(func__EspLink_IsHandshakeOk() == true);
        func__EspLink_HostTest_AdvanceHandshake(200u);
        CHECK(func__EspLink_IsHandshakeOk() == false);
        CHECK(func__EspLink_HostTest_HandleHello(hello, 8u) == true);
        CHECK(func__EspLink_IsHandshakeOk() == true);
    }
    /* ==================================================================
       INVALID MEASUREMENT DATA (2026-11-20) - driven through the REAL Run().
       User report 2026-11-20: pack about 21.3 V, input dead, output dead,
       short green blink, regular buzzer, ESP and CH_PD cycling. Run() used
       to start from inputPresent = TRUE and only overwrite it from a VALID
       snapshot, so a missing ADC frame was read as "mains present": it
       cleared the low-battery cutoff latch, zeroed the battery idle timer,
       cancelled a pending power-off grace and switched the ESP on.
       Every scenario below reads the input from the BSP seam (g_input24vPresent)
       and the battery validity from the snapshot, exactly like the board.
       ================================================================== */
    /* A) Weak pack, valid data -> cutoff latches. Then the ADC drops frames
          while the voltage does not move: the latch must survive, the ESP must
          not wake, the stored percent must not pass for a measurement, and the
          pending power-off grace must still run to completion. */
    {
        uint32_t bootWrites;
        func__EspLink_HostTest_Reset();
        rx_queue_reset();
        g_input24vPresent = false;
        g_manualTestModeActive = false;
        func__EspLink_Init();
        bootWrites = func__EspLink_HostTest_ChPdHighWrites();
        CHECK(bootWrites == 1u);
        snapshot_set(true, false, TEST_BAT_MV_3PCT);
        run_once();
        CHECK(func__EspLink_GetBatteryPercent() == 3u);
        CHECK(func__EspLink_IsPowerOn() == false);
        snapshot_set(false, false, TEST_BAT_MV_3PCT);
        run_once();
        CHECK(func__EspLink_IsPowerOn() == false);
        CHECK(func__EspLink_GetBatteryPercent() == 3u);
        /* The 400 ms grace: it must neither be cancelled nor restarted from
           zero by a cycle that brought no data. 100 ms -> still up. */
        CHECK(func__EspLink_IsPinPowered() == true);
        run_repeat(2u);
        /* 300 ms -> still up, so the grace was not re-armed either. */
        CHECK(func__EspLink_IsPinPowered() == true);
        run_once();
        /* Exactly 4 x 100 ms after the logical off -> the pin drops. */
        CHECK(func__EspLink_IsPinPowered() == false);
        run_repeat(3u);
        CHECK(func__EspLink_IsPinPowered() == false);
        CHECK(func__EspLink_HostTest_ChPdHighWrites() == bootWrites);
    }
    /* B) A NULL snapshot is "no evidence" as well, not "mains present". */
    {
        func__EspLink_HostTest_Reset();
        g_input24vPresent = false;
        func__EspLink_Init();
        snapshot_set(true, false, TEST_BAT_MV_19PCT);
        run_once();
        CHECK(func__EspLink_IsPowerOn() == false);
        run_null_repeat(1u);
        CHECK(func__EspLink_IsPowerOn() == false);
        run_null_repeat(4u);
        CHECK(func__EspLink_IsPinPowered() == false);
    }
    /* C) The battery idle timer must not be zeroed by missing data, and the
          power-saving schedule must not be postponed by it either: the timer
          keeps advancing while blind, the ESP is simply never switched on. */
    {
        func__EspLink_HostTest_Reset();
        g_input24vPresent = false;
        func__EspLink_Init();
        snapshot_set(true, false, TEST_BAT_MV_50PCT);
        run_repeat(10u);
        CHECK(func__EspLink_GetBatteryIdleElapsedMs() == (10u * TEST_STEP_MS));
        CHECK(func__EspLink_IsPowerOn() == true);
        snapshot_set(false, false, TEST_BAT_MV_50PCT);
        run_once();
        CHECK(func__EspLink_GetBatteryIdleElapsedMs() == (11u * TEST_STEP_MS));
        run_repeat(4u);
        CHECK(func__EspLink_GetBatteryIdleElapsedMs() == (15u * TEST_STEP_MS));
        /* Still inside the 30-minute window: missing data does not switch the
           ESP off either, it only forbids a wake-up. */
        CHECK(func__EspLink_IsPowerOn() == true);
        snapshot_set(true, false, TEST_BAT_MV_50PCT);
        run_once();
        CHECK(func__EspLink_GetBatteryIdleElapsedMs() == (16u * TEST_STEP_MS));
        CHECK(func__EspLink_IsPowerOn() == true);
    }
    /* C2) A user session that was legitimately started (valid data) must not
           become a way to keep re-zeroing the idle timer once the data stops:
           while blind the hold decays and the schedule advances. */
    {
        func__EspLink_HostTest_Reset();
        g_input24vPresent = false;
        func__EspLink_Init();
        snapshot_set(true, false, TEST_BAT_MV_50PCT);
        run_once();
        {
            uint8_t connectedPayload = 1u;
            rx_queue_reset();
            g_rxQueueMode = true;
            feed_frame((uint8_t)ESPLINK_MSG_WIFI_CLIENT_STATE,
                       &connectedPayload, 1u, false);
            g_rxQueueMode = false;
        }
        run_once();
        CHECK(func__EspLink_IsWifiClientConnected() == true);
        CHECK(func__EspLink_GetBatteryIdleElapsedMs() == 0u);
        CHECK(func__EspLink_IsPowerOn() == true);
        snapshot_set(false, false, TEST_BAT_MV_50PCT);
        run_repeat(5u);
        CHECK(func__EspLink_GetBatteryIdleElapsedMs() == (5u * TEST_STEP_MS));
        CHECK(func__EspLink_IsPowerOn() == true);
        rx_queue_reset();
    }
    /* D) The reported symptom: validity alternating at a CONSTANT 21.3 V.
          Twenty cycles must not produce one single false wake-up. */
    {
        uint32_t writesAfterBoot;
        unsigned int index;
        func__EspLink_HostTest_Reset();
        g_input24vPresent = false;
        func__EspLink_Init();
        writesAfterBoot = func__EspLink_HostTest_ChPdHighWrites();
        for (index = 0u; index < 20u; index++)
        {
            snapshot_set((index % 2u) == 0u, false, TEST_BAT_MV_3PCT);
            run_once();
            CHECK(func__EspLink_IsPowerOn() == false);
        }
        CHECK(func__EspLink_IsPinPowered() == false);
        CHECK(func__EspLink_GetBatteryPercent() == 3u);
        CHECK(func__EspLink_HostTest_ChPdHighWrites() == writesAfterBoot);
    }
    /* E) Neither a UART command parsed inside Run() nor a direct notify call
          may bypass the rule: with no mains on the pin and no valid battery
          measurement there is no evidence a user connection may wake on. */
    {
        func__EspLink_HostTest_Reset();
        g_input24vPresent = false;
        func__EspLink_Init();
        snapshot_set(true, false, TEST_BAT_MV_19PCT);
        run_once();
        CHECK(func__EspLink_IsPowerOn() == false);
        snapshot_set(false, false, TEST_BAT_MV_19PCT);
        run_once();
        {
            uint8_t connectedPayload = 1u;
            rx_queue_reset();
            g_rxQueueMode = true;
            feed_frame((uint8_t)ESPLINK_MSG_WIFI_CLIENT_STATE,
                       &connectedPayload, 1u, false);
            g_rxQueueMode = false;
        }
        run_once();
        CHECK(func__EspLink_IsWifiClientConnected() == false);
        CHECK(func__EspLink_HostTest_ClientHoldMs() == 0u);
        CHECK(func__EspLink_IsPowerOn() == false);
        CHECK(func__EspLink_GetBatteryIdleElapsedMs() == 0u);
        func__EspLink_NotifyWifiClientState(true);
        CHECK(func__EspLink_IsWifiClientConnected() == false);
        CHECK(func__EspLink_IsPowerOn() == false);
        rx_queue_reset();
    }
    /* F) Mains really returning on the pin is still an explicit exception, even
          while the ADC delivers nothing - but since 2026-11-20 (option B) the
          signal must hold WITHOUT A BREAK for ESPLINK_WIFI_INPUT_STABLE_MS
          before it opens a latched cutoff. One sample is no longer enough. */
    {
        func__EspLink_HostTest_Reset();
        g_input24vPresent = false;
        func__EspLink_Init();
        snapshot_set(true, false, TEST_BAT_MV_19PCT);
        run_once();
        CHECK(func__EspLink_IsPowerOn() == false);
        snapshot_set(false, false, TEST_BAT_MV_19PCT);
        run_repeat(4u);
        CHECK(func__EspLink_IsPinPowered() == false);
        g_input24vPresent = true;
        run_once();
        CHECK(func__EspLink_IsPowerOn() == false);
        CHECK(func__EspLink_HostTest_InputHoldMs() == TEST_STEP_MS);
        run_repeat(298u);
        CHECK(func__EspLink_IsPowerOn() == false);
        CHECK(func__EspLink_HostTest_InputHoldMs() == (299u * TEST_STEP_MS));
        run_once();
        CHECK(func__EspLink_IsPowerOn() == true);
        CHECK(func__EspLink_IsPinPowered() == true);
        CHECK(func__EspLink_GetBatteryIdleElapsedMs() == 0u);
        /* The percent is still the stale 19 %; the pin decision ignored it. */
        CHECK(func__EspLink_GetBatteryPercent() == 19u);
        g_input24vPresent = false;
    }
    /* F2) A snapshot field that CLAIMS mains present while the real pin says
           "on battery" must not be believed. The pin is the source of the input
           state; the snapshot field can be a cycle old (or meaningless when
           valid == false), and believing it is exactly how a stale input state
           used to open the cutoff latch again. */
    {
        func__EspLink_HostTest_Reset();
        g_input24vPresent = false;
        func__EspLink_Init();
        snapshot_set(true, true, TEST_BAT_MV_19PCT);
        run_once();
        CHECK(func__EspLink_GetBatteryPercent() == 19u);
        CHECK(func__EspLink_IsPowerOn() == false);
        func__EspLink_NotifyWifiClientState(true);
        CHECK(func__EspLink_IsWifiClientConnected() == false);
        CHECK(func__EspLink_IsPowerOn() == false);
        /* The other direction: the pin says mains, the snapshot does not. The pin
           is the source, so the cutoff does open - after the stable window. */
        g_input24vPresent = true;
        snapshot_set(true, false, TEST_BAT_MV_19PCT);
        run_once();
        CHECK(func__EspLink_IsPowerOn() == false);
        run_repeat(299u);
        CHECK(func__EspLink_IsPowerOn() == true);
        CHECK(func__EspLink_GetBatteryIdleElapsedMs() == 0u);
        g_input24vPresent = false;
    }
    /* G) An active manual test mode is the other explicit exception, and the
          host build must really ask the charger for it (the call used to be
          compiled out here, so the test proved nothing about that path). */
    {
        func__EspLink_HostTest_Reset();
        g_input24vPresent = false;
        g_manualTestModeActive = true;
        g_manualTestModeCalls = 0u;
        func__EspLink_Init();
        snapshot_set(true, false, TEST_BAT_MV_19PCT);
        run_once();
        CHECK(g_manualTestModeCalls > 0u);
        CHECK(func__EspLink_IsPowerOn() == true);
        CHECK(func__EspLink_GetBatteryIdleElapsedMs() == 0u);
        snapshot_set(false, false, TEST_BAT_MV_19PCT);
        run_once();
        CHECK(func__EspLink_IsPowerOn() == true);
        g_manualTestModeActive = false;
        snapshot_set(true, false, TEST_BAT_MV_19PCT);
        run_once();
        CHECK(func__EspLink_IsPowerOn() == false);
    }
    /* H) Cutoff = 0 keeps its documented meaning (policy disabled by the
          panel). Missing data then follows the normal battery schedule
          instead of freezing it. */
    {
        uint32_t applied = 0u;
        func__EspLink_HostTest_Reset();
        CHECK(func__EspLink_ApplyParam(ESPLINK_PARAM_WIFI_BAT_CUTOFF_PCT,
                                       0u, &applied) == true);
        CHECK(applied == 0u);
        g_input24vPresent = false;
        func__EspLink_Init();
        snapshot_set(false, false, TEST_BAT_MV_3PCT);
        run_once();
        CHECK(func__EspLink_IsPowerOn() == true);
        CHECK(func__EspLink_GetBatteryIdleElapsedMs() == TEST_STEP_MS);
    }
    /* I) Boot contract through Run(): one CH_PD high write at Init, no
          re-drive afterwards, telemetry path alive while the pin is up. */
    {
        func__EspLink_HostTest_Reset();
        g_input24vPresent = true;
        func__EspLink_Init();
        CHECK(func__EspLink_HostTest_ChPdHighWrites() == 1u);
        snapshot_set(true, true, TEST_BAT_MV_50PCT);
        run_repeat(5u);
        CHECK(func__EspLink_IsPowerOn() == true);
        CHECK(func__EspLink_IsPinPowered() == true);
        CHECK(func__EspLink_HostTest_ChPdHighWrites() == 1u);
        CHECK(func__EspLink_GetBatteryIdleElapsedMs() == 0u);
        CHECK(func__EspLink_GetBatteryPercent() == 50u);
    }
    /* J) 2026-11-21 (user order), through the real Run(): the cutoff still
          closes at once below 20 %, and the battery door that opens it again is
          the BatteryRun ladder read LIVE from the UI (id 50), not a rest
          voltage. Under the ladder a whole minute of healthy samples earns
          nothing; at the ladder the 100th unbroken cycle opens it. */
    {
        func__EspLink_HostTest_Reset();
        g_input24vPresent = false;
        func__EspLink_Init();
        snapshot_set(true, false, TEST_BAT_MV_19PCT);
        run_once();
        CHECK(func__EspLink_IsPowerOn() == false);
        snapshot_set(true, false, TEST_BAT_MV_21PCT);
        run_once();
        CHECK(func__EspLink_IsPowerOn() == false);
        snapshot_set(true, false, TEST_BAT_MV_22PCT);
        run_repeat(100u);
        CHECK(func__EspLink_IsPowerOn() == false);
        CHECK(func__EspLink_GetBatteryPercent() == 22u);
        CHECK(func__EspLink_HostTest_LadderHoldMs() == 0u);
        /* One percent under the ladder edge: a whole minute earns nothing. */
        snapshot_set(true, false, TEST_BAT_MV_UNDER40);
        run_repeat(600u);
        CHECK(func__EspLink_HostTest_LadderHoldMs() == 0u);
        CHECK(func__EspLink_IsPowerOn() == false);
        /* A dip to zero percent breaks the evidence and the latch stays closed. */
        snapshot_set(true, false, TEST_BAT_MV_DIP);
        run_once();
        CHECK(func__EspLink_HostTest_LadderHoldMs() == 0u);
        CHECK(func__EspLink_IsPowerOn() == false);
        /* At the ladder edge - 24200 mV, under the 25000 mV rest floor the
           previous rule needed - the 100th unbroken cycle opens the latch. */
        snapshot_set(true, false, TEST_BAT_MV_LADDER40);
        run_repeat(99u);
        CHECK(func__EspLink_HostTest_LadderHoldMs() == 9900u);
        CHECK(func__EspLink_IsPowerOn() == false);
        run_once();
        CHECK(func__EspLink_IsPowerOn() == true);
        CHECK(func__EspLink_GetBatteryPercent() == 40u);
    }
    /* K) The power-saving cycle with valid data, and missing data inside its
          OFF phase: the schedule keeps advancing (it is never postponed by a
          missing measurement), no false wake-up happens - not even when the ON
          phase is reached while blind - and the ON phase is applied at once
          once the measurement is back. */
    {
        uint32_t applied = 0u;
        func__EspLink_HostTest_Reset();
        CHECK(func__EspLink_ApplyParam(ESPLINK_PARAM_WIFI_IDLE_LOW_POWER_MS,
                                       1000u, &applied) == true);
        CHECK(func__EspLink_ApplyParam(ESPLINK_PARAM_WIFI_CYCLE_OFF_MS,
                                       2000u, &applied) == true);
        CHECK(func__EspLink_ApplyParam(ESPLINK_PARAM_WIFI_CYCLE_ON_MS,
                                       5000u, &applied) == true);
        g_input24vPresent = false;
        func__EspLink_Init();
        snapshot_set(true, false, TEST_BAT_MV_50PCT);
        run_repeat(10u);
        CHECK(func__EspLink_GetBatteryIdleElapsedMs() == 1000u);
        CHECK(func__EspLink_IsPowerOn() == false);
        /* Blind inside the OFF phase: the schedule advances, the ESP stays off. */
        snapshot_set(false, false, TEST_BAT_MV_50PCT);
        run_repeat(10u);
        CHECK(func__EspLink_IsPowerOn() == false);
        CHECK(func__EspLink_IsPinPowered() == false);
        CHECK(func__EspLink_GetBatteryIdleElapsedMs() == 2000u);
        /* Blind when the ON phase is reached (idle 3000 -> offset 2000):
           reaching the ON phase without data is still not a wake-up reason. */
        run_repeat(10u);
        CHECK(func__EspLink_GetBatteryIdleElapsedMs() == 3000u);
        CHECK(func__EspLink_IsPowerOn() == false);
        CHECK(func__EspLink_IsPinPowered() == false);
        /* Valid data returns: the ON phase is applied on the very next cycle. */
        snapshot_set(true, false, TEST_BAT_MV_50PCT);
        run_once();
        CHECK(func__EspLink_IsPowerOn() == true);
        CHECK(func__EspLink_GetBatteryIdleElapsedMs() == 3100u);
        /* ... and the normal rhythm continues unchanged afterwards. */
        run_repeat(9u);
        CHECK(func__EspLink_GetBatteryIdleElapsedMs() == 4000u);
        CHECK(func__EspLink_IsPowerOn() == true);
    }
    /* L) The reported field symptom: a BOUNCING input-detect pin used to open the
          cutoff latch on every high sample, so the ESP flapped on and off with
          the rhythm of that bounce. Since option B the signal must hold without a
          break, so an alternating pin produces no wake-up and no extra CH_PD
          write, however long it bounces. */
    {
        unsigned int index;
        uint32_t writesAfterBoot;
        func__EspLink_HostTest_Reset();
        g_input24vPresent = false;
        func__EspLink_Init();
        writesAfterBoot = func__EspLink_HostTest_ChPdHighWrites();
        snapshot_set(true, false, TEST_BAT_MV_3PCT);
        run_once();
        CHECK(func__EspLink_IsPowerOn() == false);
        for (index = 0u; index < 600u; index++)
        {
            g_input24vPresent = ((index % 2u) == 0u);
            snapshot_set(true, g_input24vPresent, TEST_BAT_MV_3PCT);
            run_once();
            CHECK(func__EspLink_IsPowerOn() == false);
        }
        CHECK(func__EspLink_IsPinPowered() == false);
        CHECK(func__EspLink_HostTest_InputHoldMs() <= TEST_STEP_MS);
        CHECK(func__EspLink_HostTest_ChPdHighWrites() == writesAfterBoot);
        g_input24vPresent = false;
    }
    /* M) The two recovery numbers are read LIVE - the hold time from Changeover
          (id 150) and the ladder top edge from the UI (id 50) - not from a
          private copy: moving either one moves the Wi-Fi recovery point too, so
          one setting on the panel serves both modules. */
    {
        func__EspLink_HostTest_Reset();
        g_changeoverHealthyHoldMs = 1000u;
        g_uiLadderReleasePct = 20u;
        g_input24vPresent = false;
        func__EspLink_Init();
        snapshot_set(true, false, TEST_BAT_MV_19PCT);
        run_once();
        CHECK(func__EspLink_IsPowerOn() == false);
        CHECK(func__EspLink_HostTest_LadderHoldMs() == 0u);
        /* 23000 mV is 25 %: above the lowered ladder edge (20 %) and above the
           cutoff, so the shortened hold window opens the latch on its 10th
           unbroken cycle. */
        snapshot_set(true, false, TEST_BAT_MV_MID);
        run_repeat(9u);
        CHECK(func__EspLink_HostTest_LadderHoldMs() == 900u);
        CHECK(func__EspLink_IsPowerOn() == false);
        run_once();
        CHECK(func__EspLink_IsPowerOn() == true);
        /* And the same voltage under the FACTORY ladder edge proves the read is
           live in both directions: 25 % is no longer enough, and the hold window
           does not even start. */
        g_uiLadderReleasePct = 40u;
        g_changeoverHealthyHoldMs = 10000u;
        snapshot_set(true, false, TEST_BAT_MV_19PCT);
        run_once();
        CHECK(func__EspLink_IsPowerOn() == false);
        snapshot_set(true, false, TEST_BAT_MV_MID);
        run_repeat(200u);
        CHECK(func__EspLink_HostTest_LadderHoldMs() == 0u);
        CHECK(func__EspLink_IsPowerOn() == false);
    }
    /* N) A cycle without a valid measurement is a BREAK in the evidence, exactly
          like a voltage dip: the healthy window restarts and the recovery is
          postponed. Missing data still never wakes the ESP by itself. */
    {
        func__EspLink_HostTest_Reset();
        g_input24vPresent = false;
        func__EspLink_Init();
        snapshot_set(true, false, TEST_BAT_MV_19PCT);
        run_once();
        CHECK(func__EspLink_IsPowerOn() == false);
        snapshot_set(true, false, TEST_BAT_MV_RESTED);
        run_repeat(50u);
        CHECK(func__EspLink_HostTest_LadderHoldMs() == 5000u);
        CHECK(func__EspLink_IsPowerOn() == false);
        snapshot_set(false, false, TEST_BAT_MV_RESTED);
        run_once();
        CHECK(func__EspLink_HostTest_LadderHoldMs() == 0u);
        CHECK(func__EspLink_IsPowerOn() == false);
        snapshot_set(true, false, TEST_BAT_MV_RESTED);
        run_repeat(99u);
        CHECK(func__EspLink_IsPowerOn() == false);
        run_once();
        CHECK(func__EspLink_IsPowerOn() == true);
    }
    /* O) A deliberate human act still opens a latched cutoff at once: an active
          manual test mode and the panel disabling the policy (cutoff = 0) are
          orders, not evidence about the pack, so they wait for no window. */
    {
        uint32_t applied = 0u;
        func__EspLink_HostTest_Reset();
        g_input24vPresent = false;
        g_manualTestModeActive = false;
        func__EspLink_Init();
        snapshot_set(true, false, TEST_BAT_MV_3PCT);
        run_once();
        CHECK(func__EspLink_IsPowerOn() == false);
        g_manualTestModeActive = true;
        run_once();
        CHECK(func__EspLink_IsPowerOn() == true);
        g_manualTestModeActive = false;
        run_once();
        CHECK(func__EspLink_IsPowerOn() == false);
        CHECK(func__EspLink_ApplyParam(ESPLINK_PARAM_WIFI_BAT_CUTOFF_PCT,
                                       0u, &applied) == true);
        run_once();
        CHECK(func__EspLink_IsPowerOn() == true);
        CHECK(func__EspLink_ApplyParam(ESPLINK_PARAM_WIFI_BAT_CUTOFF_PCT,
                                       20u, &applied) == true);
    }
    /* P) The cutoff percent (id 146, this module) and the ladder top edge (id
          50, UI) are two separate panel fields, so a user CAN set the cutoff
          above the ladder. Ladder evidence alone must not open the latch then:
          the next cycle would close it again and the ESP would flap with the
          hold time as its period. The stricter of the two settings governs. */
    {
        unsigned int index;
        uint32_t applied = 0u;
        uint32_t writesAfterBoot;
        func__EspLink_HostTest_Reset();
        g_input24vPresent = false;
        func__EspLink_Init();
        writesAfterBoot = func__EspLink_HostTest_ChPdHighWrites();
        CHECK(func__EspLink_ApplyParam(ESPLINK_PARAM_WIFI_BAT_CUTOFF_PCT,
                                       60u, &applied) == true);
        CHECK(applied == 60u);
        /* 25500 mV is 56 %: under the raised cutoff, so the latch closes, even
           though it is above the 40 % ladder edge. */
        snapshot_set(true, false, TEST_BAT_MV_RESTED);
        run_once();
        CHECK(func__EspLink_GetBatteryPercent() == 56u);
        CHECK(func__EspLink_IsPowerOn() == false);
        /* 300 cycles = 30 s = three full hold windows with the ladder edge
           satisfied the whole time: no wake-up, and not one extra CH_PD write,
           so there was no flap even for a single cycle. */
        for (index = 0u; index < 300u; index++)
        {
            run_once();
            CHECK(func__EspLink_IsPowerOn() == false);
        }
        CHECK(func__EspLink_HostTest_LadderHoldMs() > 10000u);
        CHECK(func__EspLink_HostTest_ChPdHighWrites() == writesAfterBoot);
        /* 26500 mV is 68 %: above BOTH gates, and the hold window is long since
           earned, so the latch opens on this very cycle - and stays open. */
        snapshot_set(true, false, TEST_BAT_MV_HIGH);
        run_once();
        CHECK(func__EspLink_GetBatteryPercent() == 68u);
        CHECK(func__EspLink_IsPowerOn() == true);
        run_repeat(50u);
        CHECK(func__EspLink_IsPowerOn() == true);
        CHECK(func__EspLink_ApplyParam(ESPLINK_PARAM_WIFI_BAT_CUTOFF_PCT,
                                       20u, &applied) == true);
    }
    /* Q) Bench report 2026-11-20, defect 1: weak battery, ESP off, and the input
          pin present for ONE 100 ms cycle with a client-connect frame arriving in
          that same cycle. The refusal inside NotifyWifiClientState was gated on
          "the pin reads on battery", so the blip made the frame look legitimate:
          it drove CH_PD high while the cutoff latch was still closed, and it
          zeroed the idle timer, so repeating the frame kept postponing the
          shutdown. A closed latch may only be opened by its own three gates. */
    {
        unsigned int index;
        uint32_t writesAfterGrace;
        func__EspLink_HostTest_Reset();
        g_input24vPresent = false;
        func__EspLink_Init();
        rx_queue_reset();
        snapshot_set(true, false, TEST_BAT_MV_3PCT);
        run_once();
        CHECK(func__EspLink_IsPowerOn() == false);
        /* Let the 400 ms CH_PD grace run out, so any later high write is a new one. */
        run_repeat(5u);
        CHECK(func__EspLink_IsPinPowered() == false);
        writesAfterGrace = func__EspLink_HostTest_ChPdHighWrites();
        for (index = 0u; index < 10u; index++)
        {
            uint8_t connectedPayload = 1u;
            g_input24vPresent = true;
            snapshot_set(true, true, TEST_BAT_MV_3PCT);
            g_rxQueueMode = true;
            feed_frame((uint8_t)ESPLINK_MSG_WIFI_CLIENT_STATE,
                       &connectedPayload, 1u, false);
            g_rxQueueMode = false;
            run_once();
            CHECK(func__EspLink_IsPowerOn() == false);
            CHECK(func__EspLink_IsPinPowered() == false);
            CHECK(func__EspLink_IsWifiClientConnected() == false);
            CHECK(func__EspLink_HostTest_ChPdHighWrites() == writesAfterGrace);
            g_input24vPresent = false;
        }
        rx_queue_reset();
    }
    /* R) Bench report 2026-11-20, defect 2: Run published the pin and the data
          validity BEFORE the receive loop but the battery percent only AFTER it,
          so a frame was judged against the PREVIOUS cycle's percent. A fresh 3 %
          sample arrived together with a client-connect frame; the frame was
          accepted on the old healthy percent and powered the ESP, and the policy
          asked for the shutdown again in the same cycle. The battery evidence has
          to be published before any command is parsed, like the pin already was. */
    {
        uint32_t writesInOffPhase;
        func__EspLink_HostTest_Reset();
        g_input24vPresent = false;
        func__EspLink_Init();
        rx_queue_reset();
        /* Healthy pack, no user connected: the 30 minute window expires and the
           schedule enters its 2 minute OFF phase, so the ESP is legitimately off
           with a healthy cached percent and an OPEN latch. */
        snapshot_set(true, false, TEST_BAT_MV_50PCT);
        run_repeat(18005u);
        CHECK(func__EspLink_GetBatteryPercent() == 50u);
        CHECK(func__EspLink_IsPowerOn() == false);
        CHECK(func__EspLink_IsPinPowered() == false);
        writesInOffPhase = func__EspLink_HostTest_ChPdHighWrites();
        /* One cycle: the fresh sample says 3 % and a connect frame arrives in the
           same pass. It must be judged against 3 %, not against the cached 50 %. */
        {
            uint8_t connectedPayload = 1u;
            snapshot_set(true, false, TEST_BAT_MV_3PCT);
            g_rxQueueMode = true;
            feed_frame((uint8_t)ESPLINK_MSG_WIFI_CLIENT_STATE,
                       &connectedPayload, 1u, false);
            g_rxQueueMode = false;
        }
        run_once();
        CHECK(func__EspLink_GetBatteryPercent() == 3u);
        CHECK(func__EspLink_IsWifiClientConnected() == false);
        CHECK(func__EspLink_IsPowerOn() == false);
        CHECK(func__EspLink_HostTest_ChPdHighWrites() == writesInOffPhase);
        rx_queue_reset();
    }
    printf("checks: %u, failures: %u\n", g_checks, g_failures);
    return (g_failures == 0u) ? 0 : 1;
}
