#include <LittleFS.h>
static bool BOOL__G__FsOk = false;
static bool BOOL__G__FsMountFailed = false;
static simple_rx_state_t SIMPLE_RX_STATE_T__G__RxState = SIMPLE_RX_WAIT_SOF0;
static uint8_t  UINT8_T__G__RxType = 0u;
static uint16_t UINT16_T__G__RxLen = 0u;
static uint16_t UINT16_T__G__RxIndex = 0u;
static uint8_t  UINT8_T__G__RxPayload[SIMPLE_LINK_MAX_PAYLOAD];
static uint32_t UINT32_T__G__TlmField[SIMPLE_LINK_TLM_FIELD_COUNT];
static uint8_t  UINT8_T__G__TlmFlags = 0u;
static uint8_t  UINT8_T__G__TlmFlags2 = 0u;
static uint16_t UINT16_T__G__TlmSeq = 0u;
static uint32_t UINT32_T__G__TlmFrameCount = 0u;
static uint32_t UINT32_T__G__LastTlmMs = 0u;
static bool     BOOL__G__TlmSeen = false;
static bool BOOL__G__PackCountersSeen = false;
static uint32_t UINT32_T__G__PackCountersMs = 0u;
static uint32_t UINT32_T__G__PackCounterReset = 0u;
static uint32_t UINT32_T__G__RxCrcError = 0u;
static uint32_t UINT32_T__G__RxVersionMismatch = 0u;
static uint16_t UINT16_T__G__RxCrc = 0u;
static uint8_t  UINT8_T__G__RxCrcLow = 0u;
/*
 * ==================== (v1.111) ====================
 */
static bool     BOOL__G__HelloSeen = false;
static uint32_t UINT32_T__G__LastHelloAckMs = 0u;
static uint32_t UINT32_T__G__LastHelloTxMs = 0u;
static uint32_t UINT32_T__G__HelloAckCount = 0u;
static uint32_t UINT32_T__G__HelloLossCount = 0u;
static uint8_t  UINT8_T__G__BoardProtoVersion = 0u;
static uint8_t  UINT8_T__G__BoardFwVersion = 0u;
static uint8_t  UINT8_T__G__BoardFlags = 0u;
static uint32_t UINT32_T__G__BoardUptimeSec = 0u;
static uint32_t UINT32_T__G__BoardRxFrames = 0u;
static uint16_t UINT16_T__G__BoardCrcErrors = 0u;
static uint16_t UINT16_T__G__BoardVerErrors = 0u;
static uint16_t UINT16_T__G__BoardParamCount = 0u;
static uint16_t UINT16_T__G__BoardPeriodMs = 0u;
static uint32_t UINT32_T__G__ChartVin[SIMPLE_CHART_HISTORY_SIZE];
static uint32_t UINT32_T__G__ChartVpack[SIMPLE_CHART_HISTORY_SIZE];
static uint32_t UINT32_T__G__ChartPct[SIMPLE_CHART_HISTORY_SIZE];
static uint32_t UINT32_T__G__ChartImb[SIMPLE_CHART_HISTORY_SIZE];
static uint8_t  UINT8_T__G__ChartIndex = 0u;
static uint8_t  UINT8_T__G__ChartCount = 0u;
static uint32_t UINT32_T__G__LastChartMs = 0u;
static uint32_t UINT32_T__G__Chart1D_Pct[SIMPLE_CHART_1D_SIZE];
static uint32_t UINT32_T__G__Chart1D_Vin[SIMPLE_CHART_1D_SIZE];
static uint32_t UINT32_T__G__Chart1D_Vpack[SIMPLE_CHART_1D_SIZE];
static uint32_t UINT32_T__G__Chart1D_Time[SIMPLE_CHART_1D_SIZE];
static uint16_t UINT16_T__G__Chart1D_Count = 0u;
static uint16_t UINT16_T__G__Chart1D_Index = 0u;
static uint32_t UINT32_T__G__Last1D_Ms = 0u;
static uint32_t UINT32_T__G__Chart7D_Pct[SIMPLE_CHART_7D_SIZE];
static uint32_t UINT32_T__G__Chart7D_Vin[SIMPLE_CHART_7D_SIZE];
static uint32_t UINT32_T__G__Chart7D_Vpack[SIMPLE_CHART_7D_SIZE];
static uint32_t UINT32_T__G__Chart7D_Time[SIMPLE_CHART_7D_SIZE];
static uint16_t UINT16_T__G__Chart7D_Count = 0u;
static uint16_t UINT16_T__G__Chart7D_Index = 0u;
static uint32_t UINT32_T__G__Last7D_Ms = 0u;
static uint32_t UINT32_T__G__Chart1M_Pct[SIMPLE_CHART_1M_SIZE];
static uint32_t UINT32_T__G__Chart1M_Vin[SIMPLE_CHART_1M_SIZE];
static uint32_t UINT32_T__G__Chart1M_Vpack[SIMPLE_CHART_1M_SIZE];
static uint32_t UINT32_T__G__Chart1M_Time[SIMPLE_CHART_1M_SIZE];
static uint16_t UINT16_T__G__Chart1M_Count = 0u;
static uint16_t UINT16_T__G__Chart1M_Index = 0u;
static uint32_t UINT32_T__G__Last1M_Ms = 0u;
static uint32_t UINT32_T__G__Chart3M_Pct[SIMPLE_CHART_3M_SIZE];
static uint32_t UINT32_T__G__Chart3M_Vin[SIMPLE_CHART_3M_SIZE];
static uint32_t UINT32_T__G__Chart3M_Vpack[SIMPLE_CHART_3M_SIZE];
static uint32_t UINT32_T__G__Chart3M_Time[SIMPLE_CHART_3M_SIZE];
static uint16_t UINT16_T__G__Chart3M_Count = 0u;
static uint16_t UINT16_T__G__Chart3M_Index = 0u;
static uint32_t UINT32_T__G__Last3M_Ms = 0u;
typedef struct
{
    uint32_t timestamp;
    uint32_t faultMask;
    uint32_t vIn;
    uint32_t vPack;
    uint32_t vLow;
    uint32_t vHigh;
    uint32_t state1;
    uint32_t state2;
} simple_diag_error_t;
typedef struct
{
    uint32_t offTime;
    uint32_t onTime;
    uint32_t durationSec;
} simple_power_event_t;
typedef struct
{
    uint32_t timestamp;
    uint8_t channel;
    uint32_t durationSec;
    uint32_t startSec;
    uint8_t status; /* 0 unknown, 1 complete, 2 interrupted, 3 ongoing. */
} simple_charge_event_t;
static simple_diag_error_t SIMPLE_DIAG_ERROR_T__G__Errors[SIMPLE_DIAG_MAX_ERRORS];
static uint8_t UINT8_T__G__DiagErrorCount = 0u;
static simple_power_event_t SIMPLE_POWER_EVENT_T__G__PowerEvents[SIMPLE_DIAG_MAX_POWER_EVENTS];
static uint8_t UINT8_T__G__PowerEventCount = 0u;
static simple_charge_event_t SIMPLE_CHARGE_EVENT_T__G__ChargeHistory[SIMPLE_DIAG_MAX_POWER_EVENTS];
static uint8_t UINT8_T__G__ChargeHistoryCount = 0u;
static uint32_t UINT32_T__G__TotalChargeSec = 0u;
static bool BOOL__G__WorkDiagSeen = false;
static uint32_t UINT32_T__G__WorkDiagMs = 0u;
static uint32_t UINT32_T__G__ChargeCount = 0u;
static uint32_t UINT32_T__G__ChargeCountCh1 = 0u;
static uint32_t UINT32_T__G__ChargeCountCh2 = 0u;
static uint32_t UINT32_T__G__ChargeSecCh1 = 0u;
static uint32_t UINT32_T__G__ChargeSecCh2 = 0u;
static uint32_t UINT32_T__G__UptimeSec = 0u;
static uint32_t UINT32_T__G__ResetCount = 0u;
static uint32_t UINT32_T__G__BoardTimeSec = 0u;
static bool BOOL__G__DiagValid = false;
static uint32_t UINT32_T__G__LastDiagReqMs = 0u;
static uint32_t UINT32_T__G__BoardParam[SIMPLE_PARAM_COUNT];
static bool BOOL__G__BoardParamKnown[SIMPLE_PARAM_COUNT];
static bool BOOL__G__BoardParamSeen = false;
static bool BOOL__G__BoardParamsDirty = false;
static uint32_t UINT32_T__G__ParamBulkFrames = 0u;
static uint32_t UINT32_T__G__LastParamsReqMs = 0u;
static uint32_t func__Simple_BoardParamDefault(uint8_t uint8_t__id)
{
    switch (uint8_t__id)
    {
        case SIMPLE_PARAM_GREEN_PERIOD_MS:  return 1000u;
        case SIMPLE_PARAM_GREEN_MIN_OFF_MS: return 10u;
        case SIMPLE_PARAM_YELLOW_PERIOD_MS: return 1000u;
        case SIMPLE_PARAM_YELLOW_MIN_ON_MS: return 150u;
        case SIMPLE_PARAM_PCT_VMIN_MV:      return 21000u;
        case SIMPLE_PARAM_PCT_VMAX_MV:      return 29000u;
        case SIMPLE_PARAM_FULL_ENTER_PCT:   return 100u;
        case SIMPLE_PARAM_FULL_EXIT_PCT:    return 95u;
        case SIMPLE_PARAM_CHG_HYST_PCT:     return 5u;
        case SIMPLE_PARAM_RUN_HYST_PCT:     return 2u;
        case SIMPLE_PARAM_RUN_ZERO_EXIT:    return 2u;
        case SIMPLE_PARAM_RUN_ONE_EXIT:     return 3u;
        case SIMPLE_PARAM_CHG_PCT_VMIN_MV:  return 21000u;
        case SIMPLE_PARAM_CHG_PCT_VMAX_MV:  return 29000u;
        case SIMPLE_PARAM_WIFI_IDLE_LOW_POWER_MS: return SIMPLE_WIFI_IDLE_LOW_POWER_MS;
        case SIMPLE_PARAM_WIFI_CYCLE_ON_MS:       return SIMPLE_WIFI_CYCLE_ON_MS;
        case SIMPLE_PARAM_WIFI_CYCLE_OFF_MS:      return SIMPLE_WIFI_CYCLE_OFF_MS;
        case SIMPLE_PARAM_WIFI_BAT_CUTOFF_PCT:    return SIMPLE_WIFI_BAT_CUTOFF_PCT;
        case SIMPLE_PARAM_INPUT_MIN_MV:         return 21000u;
        case SIMPLE_PARAM_INPUT_MAX_MV:         return 28000u;
        case SIMPLE_PARAM_INPUT_HYST_LOW_MV:    return 500u;
        case SIMPLE_PARAM_INPUT_HYST_HIGH_MV:   return 500u;
        case SIMPLE_PARAM_OV_HYST_MV:           return 1000u;
        default:                            return 0u;
    }
}
static uint32_t func__Simple_BoardParam(uint8_t uint8_t__id)
{
    if (uint8_t__id >= SIMPLE_PARAM_COUNT) return 0u;
    if (BOOL__G__BoardParamKnown[uint8_t__id]) return UINT32_T__G__BoardParam[uint8_t__id];
    return func__Simple_BoardParamDefault(uint8_t__id);
}
static uint8_t  UINT8_T__G__SlotQueueId[SIMPLE_SLOT_QUEUE_LEN];
static uint32_t UINT32_T__G__SlotQueueValue[SIMPLE_SLOT_QUEUE_LEN];
static bool     BOOL__G__SlotQueuePending[SIMPLE_SLOT_QUEUE_LEN];
static uint32_t UINT32_T__G__LastSlotTxMs = 0u;
static uint8_t  UINT8_T__G__SlotLastId = 0u;
static uint32_t UINT32_T__G__SlotLastValue = 0u;
static bool     BOOL__G__SlotLastKnown = false;
static uint32_t UINT32_T__G__SlotRequestCount = 0u;
static uint32_t UINT32_T__G__SlotEchoCount = 0u;
static uint32_t UINT32_T__G__SlotNakCount = 0u;
static uint8_t  UINT8_T__G__SlotNakId = 0u;
static uint8_t  UINT8_T__G__SlotNakCode = 0u;
static uint8_t  UINT8_T__G__SlotBusyReject = 0u;
static const uint8_t UINT8_T__G__ParamUiIds[SIMPLE_PARAM_UI_COUNT] =
{
    SIMPLE_PARAM_GREEN_PERIOD_MS,   /* 0 */
    SIMPLE_PARAM_GREEN_MIN_OFF_MS,  /* 1 */
    SIMPLE_PARAM_YELLOW_PERIOD_MS,  /* 2 */
    SIMPLE_PARAM_YELLOW_MIN_ON_MS,  /* 3 */
    SIMPLE_PARAM_PCT_VMIN_MV,       /* 4 */
    SIMPLE_PARAM_PCT_VMAX_MV,       /* 5 */
    SIMPLE_PARAM_FULL_ENTER_PCT,    /* 6 */
    SIMPLE_PARAM_FULL_EXIT_PCT,     /* 7 */
    SIMPLE_PARAM_CHG_HYST_PCT,      /* 8 */
    SIMPLE_PARAM_RUN_HYST_PCT,      /* 9 */
    SIMPLE_PARAM_RUN_ZERO_EXIT,     /* 10 */
    SIMPLE_PARAM_RUN_ONE_EXIT,      /* 11 */
    SIMPLE_PARAM_CHG_PCT_VMIN_MV,   /* 12 */
    SIMPLE_PARAM_CHG_PCT_VMAX_MV,   /* 13 */
    SIMPLE_PARAM_INPUT_MIN_MV,      /* 14 */
    SIMPLE_PARAM_INPUT_MAX_MV,      /* 15 */
    SIMPLE_PARAM_INPUT_HYST_LOW_MV, /* 16 */
    SIMPLE_PARAM_INPUT_HYST_HIGH_MV, /* 17 */
    SIMPLE_PARAM_OV_HYST_MV          /* 18 */
};
static bool func__Simple_IsUiParamId(uint8_t uint8_t__id)
{
    uint8_t uint8_t__i;
    for (uint8_t__i = 0u; uint8_t__i < SIMPLE_PARAM_UI_COUNT; uint8_t__i++)
    {
        if (UINT8_T__G__ParamUiIds[uint8_t__i] == uint8_t__id)
        {
            return true;
        }
    }
    return false;
}
static void func__Simple_StoreBoardParam(uint8_t uint8_t__id, uint32_t uint32_t__value)
{
    uint32_t uint32_t__prevEffective;
    if (uint8_t__id >= SIMPLE_PARAM_COUNT) return;
    uint32_t__prevEffective = func__Simple_BoardParam(uint8_t__id);
    if (func__Simple_IsUiParamId(uint8_t__id) && (uint32_t__prevEffective != uint32_t__value))
    {
        BOOL__G__BoardParamsDirty = true;
    }
    UINT32_T__G__BoardParam[uint8_t__id] = uint32_t__value;
    BOOL__G__BoardParamKnown[uint8_t__id] = true;
    BOOL__G__BoardParamSeen = true;
}
static uint32_t UINT32_T__G__TimeAnchorSec = 0u;
static uint32_t UINT32_T__G__TimeAnchorMs = 0u;
static bool BOOL__G__TimeValid = false;
static bool BOOL__G__TimePushed = false;
static bool BOOL__G__BrowserTimePending = false;
static uint32_t UINT32_T__G__TimePushMs = 0u;
static uint32_t UINT32_T__G__TimePushArmedMs = 0u;
static bool BOOL__G__TimeFromDisk = false;
static bool BOOL__G__TimeBoardSeen = false;
static uint32_t UINT32_T__G__TimeBootMs = 0u;
/* A separate wall/uptime pair stays matched even when a save precedes HELLO. */
static uint32_t UINT32_T__G__TimePairWallSec = 0u;
static uint32_t UINT32_T__G__TimePairUptimeSec = 0u;
static bool BOOL__G__TimePairValid = false;
static bool BOOL__G__TimePairResetKnown = false;
static uint32_t UINT32_T__G__TimePairResetCount = 0u;
static bool BOOL__G__TimeBoardResetKnown = false;
static uint32_t UINT32_T__G__TimeBoardResetCount = 0u;
static bool BOOL__G__TimeBoardEpochBlocked = false;
static bool BOOL__G__TimeBoardLive = false;
static uint32_t UINT32_T__G__TimeBoardNowSec = 0u;
static uint32_t UINT32_T__G__TimeBoardRxMs = 0u;
static bool BOOL__G__TimePairSaveWanted = false;
static uint32_t UINT32_T__G__TimeFwVersion = 0u;
static uint32_t UINT32_T__G__LogLastBeatSec = 0u;
static uint32_t UINT32_T__G__LastSavedTimeSec = 0u;
static int32_t INT32_T__G__LogTzSec = 0;
static int32_t INT32_T__G__LastSavedTzSec = 0;
static uint32_t UINT32_T__G__LastChartSaveSec = 0u;
/* Charge events use a continuous internal clock, independent of clock trust. */
static uint32_t UINT32_T__G__TimeInternalAnchorSec = 0u;
static uint32_t UINT32_T__G__TimeInternalAnchorMs = 0u;
static bool BOOL__G__TimeInternalValid = false;
/* Signed user-minus-internal offset for displayed charge history. */
static int64_t INT64_T__G__ChargeTimeOffsetSec = 0;
static uint32_t UINT32_T__G__TimeUserFixCount = 0u;
static uint32_t UINT32_T__G__TimeUserFixLastSec = 0u;
static uint32_t UINT32_T__G__TimeUserFixDates[SIMPLE_TIME_USER_FIX_DATES_MAX] = {0u};
static uint8_t UINT8_T__G__TimeUserFixDateCount = 0u;
static uint8_t UINT8_T__G__TimeUserFixDateNext = 0u;
static bool BOOL__G__TimeUserFixDirty = false;
/* Last user correction this file already holds; see func__Simple_TimeSave. */
static uint32_t UINT32_T__G__TimeUserFixStoredSec = 0u;
/*
 * [EN] A clock file that refused a write is not retried on every panel pulse:
 *      each retry costs a slow flash write on the board and the loop stops
 *      answering the panel behind it. Only the *same* save is held back; as
 *      soon as the clock, the zone or the board pair changes, the new data is
 *      written at once, because holding it back would lose it.
 */
static bool BOOL__G__TimeSaveFailed = false;
static uint32_t UINT32_T__G__TimeSaveRetryAtMs = 0u;
static uint32_t UINT32_T__G__TimeSaveFailFixSec = 0u;
static int32_t INT32_T__G__TimeSaveFailTzSec = 0;
static bool BOOL__G__TimeSaveFailPair = false;
static uint32_t UINT32_T__G__TimeSaveFailBucket = 0u;
/* ==================== Running clock ==================== */
/** @brief Return epoch seconds from the active ESP anchor, or zero if unknown. */
static uint32_t func__Simple_NowSec(void)
{
    uint32_t uint32_t__elapsedSec;
    if (!BOOL__G__TimeValid) return 0u;
    uint32_t__elapsedSec = ((uint32_t)millis() - UINT32_T__G__TimeAnchorMs) / 1000u;
    return UINT32_T__G__TimeAnchorSec + uint32_t__elapsedSec;
}
/* ==================== Continuous internal clock ==================== */
/** @brief Return the charge-history clock even while the public clock is untrusted. */
static uint32_t func__Simple_TimeInternalNowSec(void)
{
    uint32_t uint32_t__elapsedSec;
    if (!BOOL__G__TimeInternalValid) return 0u;
    uint32_t__elapsedSec = ((uint32_t)millis() - UINT32_T__G__TimeInternalAnchorMs) / 1000u;
    return UINT32_T__G__TimeInternalAnchorSec + uint32_t__elapsedSec;
}
/** @brief Start the internal clock on a valid epoch; zero disables it. */
static void func__Simple_TimeInternalSet(uint32_t uint32_t__epochSec)
{
    if (uint32_t__epochSec < SIMPLE_TIME_VALID_MIN)
    {
        BOOL__G__TimeInternalValid = false;
        UINT32_T__G__TimeInternalAnchorSec = 0u;
        UINT32_T__G__TimeInternalAnchorMs = 0u;
        return;
    }
    UINT32_T__G__TimeInternalAnchorSec = uint32_t__epochSec;
    UINT32_T__G__TimeInternalAnchorMs = (uint32_t)millis();
    BOOL__G__TimeInternalValid = true;
}
/** @brief Place the internal anchor on the current user-minus-offset basis. */
static void func__Simple_TimeInternalAdoptUser(uint32_t uint32_t__userSec)
{
    int64_t int64_t__internalSec = (int64_t)uint32_t__userSec - INT64_T__G__ChargeTimeOffsetSec;
    if ((int64_t__internalSec < SIMPLE_TIME_VALID_MIN) || (int64_t__internalSec > UINT32_MAX))
    {
        BOOL__G__TimeInternalValid = false;
        return;
    }
    func__Simple_TimeInternalSet((uint32_t)int64_t__internalSec);
}
/**
 * @brief Follow a recovered wall-clock interval without changing the history
 *        basis. Backward/default clock replacement never rewinds internal time.
 */
static void func__Simple_TimeInternalFollowUser(uint32_t uint32_t__oldUserSec,
                                                uint32_t uint32_t__newUserSec)
{
    uint32_t uint32_t__elapsedSec;
    if (uint32_t__newUserSec < SIMPLE_TIME_VALID_MIN) return;
    if (!BOOL__G__TimeInternalValid)
    {
        func__Simple_TimeInternalAdoptUser(uint32_t__newUserSec);
        return;
    }
    if ((uint32_t__oldUserSec < SIMPLE_TIME_VALID_MIN) ||
        (uint32_t__newUserSec <= uint32_t__oldUserSec)) return;
    uint32_t__elapsedSec = uint32_t__newUserSec - uint32_t__oldUserSec;
    if (UINT32_MAX - UINT32_T__G__TimeInternalAnchorSec < uint32_t__elapsedSec)
        UINT32_T__G__TimeInternalAnchorSec = UINT32_MAX;
    else UINT32_T__G__TimeInternalAnchorSec += uint32_t__elapsedSec;
}
/* ==================== Set clock ==================== */
/**
 * @brief Set the public wall clock and bind only to an observed board uptime.
 *        Internal time is untouched here; callers choose its recovery policy.
 * @param uint32_t__epochSec Unix seconds; bool__pushToBoard Request a board sync.
 */
static void func__Simple_TimeSetAnchor(uint32_t uint32_t__epochSec, bool bool__pushToBoard)
{
    if (uint32_t__epochSec < SIMPLE_TIME_VALID_MIN) return;
    if (BOOL__G__TimeBoardLive)
    {
        uint32_t uint32_t__elapsedSec = ((uint32_t)millis() - UINT32_T__G__TimeBoardRxMs) / 1000u;
        UINT32_T__G__TimePairUptimeSec = UINT32_T__G__TimeBoardNowSec + uint32_t__elapsedSec;
        BOOL__G__TimePairValid = true;
        BOOL__G__TimePairResetKnown = BOOL__G__TimeBoardResetKnown;
        UINT32_T__G__TimePairResetCount = UINT32_T__G__TimeBoardResetCount;
    }
    else if (bool__pushToBoard)
    {
        /* A phone correction cannot invent a matching board uptime. */
        BOOL__G__TimePairValid = false;
        BOOL__G__TimePairResetKnown = false;
    }
    UINT32_T__G__TimePairWallSec = uint32_t__epochSec;
    UINT32_T__G__TimeAnchorSec = uint32_t__epochSec;
    UINT32_T__G__TimeAnchorMs = (uint32_t)millis();
    BOOL__G__TimeValid = true;
    if (bool__pushToBoard)
    {
        BOOL__G__TimePushed = false;
        BOOL__G__TimeFromDisk = false;
        BOOL__G__TimeBoardEpochBlocked = false;
    }
}
/* ==================== New observation timeline ==================== */
/** @brief Set both clocks on the current user-minus-offset basis. */
static void func__Simple_TimeSet(uint32_t uint32_t__epochSec, bool bool__pushToBoard)
{
    func__Simple_TimeSetAnchor(uint32_t__epochSec, bool__pushToBoard);
    func__Simple_TimeInternalAdoptUser(uint32_t__epochSec);
}
/* ==================== Authoritative browser clock ==================== */
/** @brief Append one applied correction epoch to the bounded date ring. */
static void func__Simple_TimeUserFixLog(uint32_t uint32_t__epochSec)
{
    UINT32_T__G__TimeUserFixDates[UINT8_T__G__TimeUserFixDateNext] = uint32_t__epochSec;
    UINT8_T__G__TimeUserFixDateNext++;
    if (UINT8_T__G__TimeUserFixDateNext >= SIMPLE_TIME_USER_FIX_DATES_MAX)
        UINT8_T__G__TimeUserFixDateNext = 0u;
    if (UINT8_T__G__TimeUserFixDateCount < SIMPLE_TIME_USER_FIX_DATES_MAX)
        UINT8_T__G__TimeUserFixDateCount++;
}
/**
 * @brief Adopt browser time without moving the internal charge-history clock.
 *        The signed user-minus-internal offset is applied when history is shown.
 * @param uint32_t__epochSec Browser Unix seconds.
 * @return True when the correction is large enough to count as a history update.
 */
static bool func__Simple_TimeSetFromUser(uint32_t uint32_t__epochSec)
{
    uint32_t uint32_t__oldUserSec;
    uint32_t uint32_t__oldInternalSec;
    if (uint32_t__epochSec < SIMPLE_TIME_VALID_MIN) return false;
    uint32_t__oldUserSec = func__Simple_NowSec();
    uint32_t__oldInternalSec = func__Simple_TimeInternalNowSec();
    bool bool__internalValid = uint32_t__oldInternalSec >= SIMPLE_TIME_VALID_MIN;
    int64_t int64_t__oldShownSec = bool__internalValid
        ? (int64_t)uint32_t__oldInternalSec + INT64_T__G__ChargeTimeOffsetSec
        : (int64_t)uint32_t__oldUserSec;
    int64_t int64_t__delta = (int64_t)uint32_t__epochSec - int64_t__oldShownSec;
    uint64_t uint64_t__magnitude = (int64_t__delta < 0)
        ? (uint64_t)(-int64_t__delta) : (uint64_t)int64_t__delta;
    bool bool__corrected = false;
    func__Simple_TimeSetAnchor(uint32_t__epochSec, true);
    if (bool__internalValid)
    {
        INT64_T__G__ChargeTimeOffsetSec = (int64_t)uint32_t__epochSec - uint32_t__oldInternalSec;
        if (uint64_t__magnitude >= SIMPLE_TIME_USER_FIX_MIN_SEC)
        {
            if (UINT32_T__G__TimeUserFixCount < UINT32_MAX) UINT32_T__G__TimeUserFixCount++;
            UINT32_T__G__TimeUserFixLastSec = uint32_t__epochSec;
            func__Simple_TimeUserFixLog(uint32_t__epochSec);
            BOOL__G__TimeUserFixDirty = true;
            bool__corrected = true;
        }
    }
    else
    {
        INT64_T__G__ChargeTimeOffsetSec = 0;
        func__Simple_TimeInternalSet(uint32_t__epochSec);
    }
    return bool__corrected;
}
/* ==================== Boot clock gate ==================== */
/** @brief Only a live clock or a verified board recovery permits dated records. */
static bool func__Simple_TimeBootReady(void)
{
    return BOOL__G__TimeValid && (!BOOL__G__TimeFromDisk || BOOL__G__TimeBoardSeen);
}
/* ==================== Board epoch adoption ==================== */
/**
 * @brief Accept board epoch without rewinding or replacing unconfirmed phone time.
 * @param uint32_t__epochSec Board Unix seconds.
 * @return bool True for an accepted time or matching phone confirmation.
 */
static bool func__Simple_TimeAdoptFromBoard(uint32_t uint32_t__epochSec)
{
    uint32_t uint32_t__oldUserSec = func__Simple_NowSec();
    if (uint32_t__epochSec < SIMPLE_TIME_VALID_MIN || BOOL__G__TimeBoardEpochBlocked) return false;
    if (func__Simple_TimeBootReady())
    {
        uint32_t uint32_t__panelSec = func__Simple_NowSec();
        if (BOOL__G__BrowserTimePending)
        {
            uint32_t uint32_t__diff = (uint32_t__panelSec >= uint32_t__epochSec)
                ? uint32_t__panelSec - uint32_t__epochSec : uint32_t__epochSec - uint32_t__panelSec;
            if (uint32_t__diff > 2u) return false;
            BOOL__G__BrowserTimePending = false;
        }
        if (uint32_t__epochSec <= uint32_t__panelSec)
        {
            return ((uint32_t__panelSec - uint32_t__epochSec) < SIMPLE_TIME_ADOPT_DIFF_SEC);
        }
    }
    BOOL__G__TimeFromDisk = false;
    BOOL__G__TimeBoardSeen = true;
    func__Simple_TimeSetAnchor(uint32_t__epochSec, false);
    func__Simple_TimeInternalFollowUser(uint32_t__oldUserSec, uint32_t__epochSec);
    return true;
}
/* ==================== Shared storage admission ==================== */
/** @brief Stage bounded bytes and verify before atomic rename; text uses Print fault checks. */
static bool func__Simple_StorageCommit(const char *char__ptr_path, const uint8_t *uint8_t__ptr_data,
    size_t size_t__length, bool bool__text = false);
/** @brief Persist one complete JSON snapshot; false leaves the committed file unchanged. */
static bool func__Simple_StorageWrite(const char *char__ptr_path, const String &string__data);
/* ==================== Atomic clock replacement ==================== */
/** @brief Verify a staged clock file before replacing the committed file. @return Success. */
static bool func__Simple_TimeStore(void)
{
    char char__line[512];
    bool bool__fixDirty = BOOL__G__TimeUserFixDirty;
    uint32_t uint32_t__nowSec = (BOOL__G__TimeFromDisk && !BOOL__G__TimeBoardSeen)
        ? UINT32_T__G__LastSavedTimeSec : func__Simple_NowSec();
    uint32_t uint32_t__offsetSign = (INT64_T__G__ChargeTimeOffsetSec < 0) ? 1u : 0u;
    int64_t int64_t__offset = (INT64_T__G__ChargeTimeOffsetSec < 0)
        ? -INT64_T__G__ChargeTimeOffsetSec : INT64_T__G__ChargeTimeOffsetSec;
    uint32_t uint32_t__offsetMagnitude = (int64_t__offset > (int64_t)UINT32_MAX)
        ? UINT32_MAX : (uint32_t)int64_t__offset;
    uint8_t uint8_t__i;
    if (!BOOL__G__FsOk) return false;
    int int__length = snprintf(char__line, sizeof(char__line),
        "{\"ts\":%lu,\"tz\":%ld,\"bu\":%lu,\"bw\":%lu,\"fw\":%lu,\"beat\":%lu,\"rk\":%u,\"rc\":%lu,\"co\":%u,\"cm\":%lu,\"uc\":%lu,\"ut\":%lu,\"fn\":%u,\"fp\":%u",
        (unsigned long)uint32_t__nowSec, (long)INT32_T__G__LogTzSec,
        (unsigned long)(BOOL__G__TimePairValid ? UINT32_T__G__TimePairUptimeSec : 0u),
        (unsigned long)(BOOL__G__TimePairValid ? UINT32_T__G__TimePairWallSec : 0u),
        (unsigned long)UINT32_T__G__TimeFwVersion, (unsigned long)UINT32_T__G__LogLastBeatSec,
        BOOL__G__TimePairResetKnown ? 1u : 0u, (unsigned long)UINT32_T__G__TimePairResetCount,
        (unsigned int)uint32_t__offsetSign, (unsigned long)uint32_t__offsetMagnitude,
        (unsigned long)UINT32_T__G__TimeUserFixCount,
        (unsigned long)UINT32_T__G__TimeUserFixLastSec,
        (unsigned int)UINT8_T__G__TimeUserFixDateCount,
        (unsigned int)UINT8_T__G__TimeUserFixDateNext);
    if ((int__length <= 0) || ((size_t)int__length >= sizeof(char__line))) return false;
    for (uint8_t__i = 0u; uint8_t__i < UINT8_T__G__TimeUserFixDateCount; uint8_t__i++)
    {
        int int__written = snprintf(char__line + int__length, sizeof(char__line) - (size_t)int__length,
            ",\"f%u\":%lu", (unsigned int)uint8_t__i,
            (unsigned long)UINT32_T__G__TimeUserFixDates[uint8_t__i]);
        if ((int__written <= 0) || ((size_t)int__written >= sizeof(char__line) - (size_t)int__length))
            return false;
        int__length += int__written;
    }
    if ((size_t)int__length + 1u >= sizeof(char__line)) return false;
    char__line[int__length++] = '}';
    char__line[int__length] = '\0';
    if (!func__Simple_StorageWrite(SIMPLE_TIME_FILE, String(char__line))) return false;
    UINT32_T__G__LastSavedTimeSec = uint32_t__nowSec;
    INT32_T__G__LastSavedTzSec = INT32_T__G__LogTzSec;
    BOOL__G__TimePairSaveWanted = false;
    BOOL__G__TimeUserFixDirty = false;
    /*
     * A correction that this one write already persisted must not make the next
     * TimeSave write the same file again: before v1.121 every accepted /clock
     * wrote the clock file twice, and a correction every few seconds (a tab
     * waking, a refresh) turned into a stream of flash writes that stall Wi-Fi.
     */
    if (bool__fixDirty) UINT32_T__G__TimeUserFixStoredSec = UINT32_T__G__TimeUserFixLastSec;
    return true;
}
/* ==================== Throttled clock save ==================== */
/** @brief Save every five wall minutes; persist a newly acquired board pair immediately. */
static void func__Simple_TimeSave(void)
{
    uint32_t uint32_t__nowSec = func__Simple_NowSec();
    if (!func__Simple_TimeBootReady() || (uint32_t__nowSec < SIMPLE_TIME_VALID_MIN)) return;
    uint32_t uint32_t__diff = (uint32_t__nowSec >= UINT32_T__G__LastSavedTimeSec)
        ? uint32_t__nowSec - UINT32_T__G__LastSavedTimeSec
        : UINT32_T__G__LastSavedTimeSec - uint32_t__nowSec;
    bool bool__fixPending = BOOL__G__TimeUserFixDirty &&
        (UINT32_T__G__TimeUserFixLastSec != UINT32_T__G__TimeUserFixStoredSec);
    uint32_t uint32_t__bucket = uint32_t__nowSec / SIMPLE_TIME_ADOPT_DIFF_SEC;
    if (BOOL__G__TimeSaveFailed &&
        (UINT32_T__G__TimeSaveFailFixSec == UINT32_T__G__TimeUserFixLastSec) &&
        (INT32_T__G__TimeSaveFailTzSec == INT32_T__G__LogTzSec) &&
        (BOOL__G__TimeSaveFailPair == BOOL__G__TimePairSaveWanted) &&
        (UINT32_T__G__TimeSaveFailBucket == uint32_t__bucket) &&
        ((int32_t)((uint32_t)millis() - UINT32_T__G__TimeSaveRetryAtMs) < 0))
    {
        return;
    }
    if (!BOOL__G__TimePairSaveWanted && !bool__fixPending &&
        (UINT32_T__G__LastSavedTimeSec != 0u) &&
        (uint32_t__diff < SIMPLE_TIME_ADOPT_DIFF_SEC) &&
        (INT32_T__G__LogTzSec == INT32_T__G__LastSavedTzSec)) return;
    if (func__Simple_TimeStore())
    {
        BOOL__G__TimeSaveFailed = false;
        return;
    }
    BOOL__G__TimeSaveFailed = true;
    UINT32_T__G__TimeSaveRetryAtMs = (uint32_t)millis() + SIMPLE_TIME_SAVE_RETRY_MS;
    UINT32_T__G__TimeSaveFailFixSec = UINT32_T__G__TimeUserFixLastSec;
    INT32_T__G__TimeSaveFailTzSec = INT32_T__G__LogTzSec;
    BOOL__G__TimeSaveFailPair = BOOL__G__TimePairSaveWanted;
    UINT32_T__G__TimeSaveFailBucket = uint32_t__bucket;
}
/* ==================== Recover battery sleep time ==================== */
/**
 * @brief Recover ESP-off time only after matching the saved board reset identity.
 * @param uint32_t__uptimeSec Board seconds; bool__resetKnown True for DIAG chunk zero.
 * @param uint32_t__resetCount Existing board reset counter, not a new protocol field.
 */
static void func__Simple_TimeNoteBoard(uint32_t uint32_t__uptimeSec,
                                      bool bool__resetKnown = false, uint32_t uint32_t__resetCount = 0u)
{
    uint32_t uint32_t__oldUserSec = func__Simple_NowSec();
    uint32_t uint32_t__nowSec = uint32_t__oldUserSec;
    bool bool__waiting = BOOL__G__TimeFromDisk && !BOOL__G__TimeBoardSeen;
    bool bool__newPair = !BOOL__G__TimePairValid ||
        (bool__resetKnown && !BOOL__G__TimePairResetKnown);
    if (!bool__resetKnown && (uint32_t__uptimeSec == 0u || bool__waiting)) return;
    bool bool__restarted = (BOOL__G__TimePairValid &&
        (uint32_t__uptimeSec < UINT32_T__G__TimePairUptimeSec)) ||
        (BOOL__G__TimeBoardLive && (uint32_t__uptimeSec < UINT32_T__G__TimeBoardNowSec)) ||
        (bool__resetKnown && BOOL__G__TimePairResetKnown &&
         (uint32_t__resetCount != UINT32_T__G__TimePairResetCount));
    bool bool__sameBoot = bool__resetKnown && BOOL__G__TimePairResetKnown && !bool__restarted;
    if (bool__waiting && (!BOOL__G__TimePairValid || !bool__sameBoot))
    {
        /* A retained board epoch is not a clock after its uptime restarted. */
        BOOL__G__TimeBoardEpochBlocked = bool__restarted || BOOL__G__TimeBoardEpochBlocked ||
            (BOOL__G__TimePairValid && !BOOL__G__TimePairResetKnown);
        BOOL__G__TimeValid = false;
        uint32_t__nowSec = 0u;
    }
    else if (BOOL__G__TimePairValid && !bool__restarted)
    {
        uint32_t uint32_t__elapsedSec = uint32_t__uptimeSec - UINT32_T__G__TimePairUptimeSec;
        uint64_t uint64_t__recoveredSec = (uint64_t)UINT32_T__G__TimePairWallSec + uint32_t__elapsedSec;
        if (uint64_t__recoveredSec <= UINT32_MAX && (bool__waiting || uint64_t__recoveredSec > uint32_t__nowSec))
            uint32_t__nowSec = (uint32_t)uint64_t__recoveredSec;
    }
    UINT32_T__G__TimeBoardNowSec = uint32_t__uptimeSec;
    UINT32_T__G__TimeBoardRxMs = (uint32_t)millis();
    BOOL__G__TimeBoardLive = true;
    if (bool__resetKnown)
    {
        BOOL__G__TimeBoardResetKnown = true;
        UINT32_T__G__TimeBoardResetCount = uint32_t__resetCount;
    }
    else if (bool__restarted) BOOL__G__TimeBoardResetKnown = false;
    if (!BOOL__G__TimeValid) return;
    func__Simple_TimeSetAnchor(uint32_t__nowSec, false);
    func__Simple_TimeInternalFollowUser(uint32_t__oldUserSec, uint32_t__nowSec);
    BOOL__G__TimeBoardSeen = true;
    if (bool__newPair || bool__restarted) BOOL__G__TimePairSaveWanted = true;
    func__Simple_TimeSave();
}
/* ==================== Fresh board catch-up ==================== */
/**
 * @brief Advance a recovered clock from a recently observed board uptime before
 *        a browser sync, so ESP-off time is not mistaken for clock error.
 */
static void func__Simple_TimeCatchUpFromBoard(void)
{
    uint32_t uint32_t__nowMs = (uint32_t)millis();
    uint32_t uint32_t__ageMs;
    uint32_t uint32_t__elapsedSec;
    uint32_t uint32_t__uptimeSec;
    if (!BOOL__G__TimeBoardLive) return;
    uint32_t__ageMs = uint32_t__nowMs - UINT32_T__G__TimeBoardRxMs;
    if (uint32_t__ageMs > SIMPLE_TIME_CATCHUP_MAX_MS) return;
    uint32_t__elapsedSec = uint32_t__ageMs / 1000u;
    uint32_t__uptimeSec = (UINT32_MAX - UINT32_T__G__TimeBoardNowSec < uint32_t__elapsedSec)
        ? UINT32_MAX : UINT32_T__G__TimeBoardNowSec + uint32_t__elapsedSec;
    func__Simple_TimeNoteBoard(uint32_t__uptimeSec, BOOL__G__TimeBoardResetKnown,
                               UINT32_T__G__TimeBoardResetCount);
}
/* ==================== Clock JSON number ==================== */
/**
 * @brief Read an unsigned clock field without signed Arduino toInt overflow.
 * @param string__content JSON record; char__ptr_key Quoted key plus colon.
 * @return uint32_t Parsed value, zero for missing or malformed fields.
 */
static uint32_t func__Simple_TimeField(const String &string__content, const char *char__ptr_key)
{
    int32_t int32_t__pos = string__content.indexOf(char__ptr_key);
    uint32_t uint32_t__value = 0u;
    bool bool__digits = false;
    if (int32_t__pos < 0) return 0u;
    int32_t__pos += (int32_t)strlen(char__ptr_key);
    while ((size_t)int32_t__pos < string__content.length())
    {
        char char__digit = string__content[(size_t)int32_t__pos++];
        if ((char__digit == ',') || (char__digit == '}')) return bool__digits ? uint32_t__value : 0u;
        if ((char__digit < '0') || (char__digit > '9')) return 0u;
        uint32_t uint32_t__digit = (uint32_t)(char__digit - '0');
        if (uint32_t__value > (UINT32_MAX - uint32_t__digit) / 10u) return 0u;
        uint32_t__value = (uint32_t__value * 10u) + uint32_t__digit;
        bool__digits = true;
    }
    return 0u;
}
/* ==================== Restore clock ==================== */
/** @brief Load an unconfirmed disk anchor; never infer wall time from boot duration. */
static void func__Simple_TimeLoad(void)
{
    UINT32_T__G__TimeBootMs = (uint32_t)millis();
    BOOL__G__TimeValid = false;
    BOOL__G__TimeFromDisk = false;
    BOOL__G__TimeBoardSeen = false;
    BOOL__G__TimeBoardLive = false;
    BOOL__G__TimeBoardResetKnown = false;
    BOOL__G__TimeBoardEpochBlocked = false;
    BOOL__G__TimePairValid = false;
    BOOL__G__TimePairResetKnown = false;
    BOOL__G__BrowserTimePending = false;
    UINT32_T__G__LastSavedTimeSec = 0u;
    BOOL__G__TimeInternalValid = false;
    UINT32_T__G__TimeInternalAnchorSec = 0u;
    UINT32_T__G__TimeInternalAnchorMs = 0u;
    INT64_T__G__ChargeTimeOffsetSec = 0;
    UINT32_T__G__TimeUserFixCount = 0u;
    UINT32_T__G__TimeUserFixLastSec = 0u;
    UINT8_T__G__TimeUserFixDateCount = 0u;
    UINT8_T__G__TimeUserFixDateNext = 0u;
    memset(UINT32_T__G__TimeUserFixDates, 0, sizeof(UINT32_T__G__TimeUserFixDates));
    BOOL__G__TimeUserFixDirty = false;
    UINT32_T__G__TimeUserFixStoredSec = 0u;
    if (!BOOL__G__FsOk) return;
    File file__clock = LittleFS.open(SIMPLE_TIME_FILE, "r");
    if (!file__clock) return;
    String string__content = file__clock.readString();
    file__clock.close();
    UINT32_T__G__TimeFwVersion = func__Simple_TimeField(string__content, "\"fw\":");
    UINT32_T__G__LogLastBeatSec = func__Simple_TimeField(string__content, "\"beat\":");
    uint32_t uint32_t__savedSec = func__Simple_TimeField(string__content, "\"ts\":");
    int32_t int32_t__tzPos = string__content.indexOf("\"tz\":");
    if (int32_t__tzPos >= 0)
    {
        int32_t int32_t__tz = (int32_t)string__content.substring(int32_t__tzPos + 5).toInt();
        if ((int32_t__tz >= -50400) && (int32_t__tz <= 50400)) INT32_T__G__LogTzSec = int32_t__tz;
    }
    INT32_T__G__LastSavedTzSec = INT32_T__G__LogTzSec;
    UINT32_T__G__LastSavedTimeSec = uint32_t__savedSec;
    {
        uint32_t uint32_t__offsetSign = func__Simple_TimeField(string__content, "\"co\":");
        uint32_t uint32_t__offsetMagnitude = func__Simple_TimeField(string__content, "\"cm\":");
        if (uint32_t__offsetSign > 1u) uint32_t__offsetMagnitude = 0u;
        INT64_T__G__ChargeTimeOffsetSec = (uint32_t__offsetSign == 1u)
            ? -(int64_t)uint32_t__offsetMagnitude : (int64_t)uint32_t__offsetMagnitude;
    }
    UINT32_T__G__TimeUserFixCount = func__Simple_TimeField(string__content, "\"uc\":");
    UINT32_T__G__TimeUserFixLastSec = func__Simple_TimeField(string__content, "\"ut\":");
    {
        uint32_t uint32_t__dateCount = func__Simple_TimeField(string__content, "\"fn\":");
        uint32_t uint32_t__dateNext = func__Simple_TimeField(string__content, "\"fp\":");
        uint8_t uint8_t__i;
        if ((uint32_t__dateCount > SIMPLE_TIME_USER_FIX_DATES_MAX) ||
            (uint32_t__dateNext >= SIMPLE_TIME_USER_FIX_DATES_MAX))
        {
            uint32_t__dateCount = 0u;
            uint32_t__dateNext = 0u;
        }
        if (uint32_t__dateCount == 0u) uint32_t__dateNext = 0u;
        UINT8_T__G__TimeUserFixDateCount = (uint8_t)uint32_t__dateCount;
        UINT8_T__G__TimeUserFixDateNext = (uint8_t)uint32_t__dateNext;
        for (uint8_t__i = 0u; uint8_t__i < UINT8_T__G__TimeUserFixDateCount; uint8_t__i++)
        {
            char char__key[8];
            (void)snprintf(char__key, sizeof(char__key), "\"f%u\":", (unsigned int)uint8_t__i);
            UINT32_T__G__TimeUserFixDates[uint8_t__i] = func__Simple_TimeField(string__content, char__key);
        }
    }
    BOOL__G__TimeBoardLive = false;
    BOOL__G__TimePairValid = false;
    func__Simple_TimeSet(uint32_t__savedSec, false);
    UINT32_T__G__TimePairUptimeSec = func__Simple_TimeField(string__content, "\"bu\":");
    UINT32_T__G__TimePairWallSec = func__Simple_TimeField(string__content, "\"bw\":");
    BOOL__G__TimePairValid = (UINT32_T__G__TimePairUptimeSec != 0u) &&
                           (UINT32_T__G__TimePairWallSec >= SIMPLE_TIME_VALID_MIN);
    BOOL__G__TimePairResetKnown = func__Simple_TimeField(string__content, "\"rk\":") == 1u;
    UINT32_T__G__TimePairResetCount = func__Simple_TimeField(string__content, "\"rc\":");
    BOOL__G__TimePairSaveWanted = false;
    BOOL__G__TimeFromDisk = (uint32_t__savedSec >= SIMPLE_TIME_VALID_MIN);
    BOOL__G__TimeBoardSeen = false;
    UINT32_T__G__TimeBootMs = (uint32_t)millis();
}
static bool BOOL__G__ChartsDirty = false;
static bool BOOL__G__ChargeHistDirty = false;
static bool BOOL__G__DiagDirty = false;
/* ==================== STM32 ==================== */
static uint32_t UINT32_T__G__LastLocalFaultMask = 0u;
static bool BOOL__G__LastLocalInputPresent = false;
static bool BOOL__G__LastLocalInputValid = false;
static uint32_t UINT32_T__G__LocalPowerOffTime = 0u;
static bool BOOL__G__LocalPowerOffActive = false;
static char CHAR__G__WifiSsid[SIMPLE_WIFI_SSID_MAX + 1] = SIMPLE_WIFI_AP_SSID;
static char CHAR__G__WifiPass[SIMPLE_WIFI_PASS_MAX + 1] = SIMPLE_WIFI_AP_PASS;
static bool BOOL__G__FactoryResetPending = false;
static uint32_t UINT32_T__G__FactoryResetMs = 0u;
static bool BOOL__G__WifiRebootPending = false;
static uint32_t UINT32_T__G__WifiRebootMs = 0u;
/* ==================== prev ==================== */
static uint32_t UINT32_T__G__PrevChargeCountCh1 = 0u;
static uint32_t UINT32_T__G__PrevChargeCountCh2 = 0u;
static bool BOOL__G__ChargeCountBaselineReady = false;
static bool BOOL__G__DiagClearPending = false;
typedef struct
{
    char name[SIMPLE_USER_NAME_MAX + 1];
    char passHash[65];
    uint8_t role; /* 0=viewer, 1=admin */
    bool active;
} simple_user_t;
static simple_user_t SIMPLE_USER_T__G__Users[SIMPLE_USERS_MAX];
static uint8_t UINT8_T__G__UserCount = 0u;
static char CHAR__G__CurrentUser[SIMPLE_USER_NAME_MAX + 1] = {0};
static uint8_t UINT8_T__G__CurrentRole = 0u;
static uint32_t UINT32_T__G__SessionStartMs = 0u;
static char CHAR__G__SessionToken[SIMPLE_SESSION_TOKEN_LEN + 1u] = {0};
static uint8_t UINT8_T__G__Theme = 0u;
static uint8_t UINT8_T__G__CryptoKey[SIMPLE_CRYPTO_KEY_LEN];
static bool BOOL__G__CryptoKeyReady = false;
static uint32_t UINT32_T__G__CryptoNonce = 0u;
static esp_web_server_t SIMPLE_WEB_SERVER_T__G__Server(SIMPLE_HTTP_PORT);
static WiFiUDP WIFI_UDP_T__G__DnsUdp;
static bool BOOL__G__DnsRunning = false;
static char CHAR__G__JsonBuffer[SIMPLE_JSON_BUFFER_SIZE];
static uint32_t UINT32_T__G__LastBrowserPollMs = 0u;
static bool BOOL__G__BrowserSeen = false;
static bool BOOL__G__WifiApActive = true;
static bool BOOL__G__WifiHighPower = true;
static bool BOOL__G__WifiClientConnected = false;
static bool BOOL__G__WifiLastReportedConnected = false;
static uint32_t UINT32_T__G__WifiLastReportMs = 0u;
static uint32_t UINT32_T__G__WifiBatteryIdleStartMs = 0u;
static bool BOOL__G__WifiBatteryIdleTracking = false;
static uint32_t UINT32_T__G__WifiStationSinceMs = 0u;
