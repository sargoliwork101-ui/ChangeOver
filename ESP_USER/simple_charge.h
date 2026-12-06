/**
 * @file simple_charge.h
 * @brief ESP-observed charge sessions; no inferred time across missing telemetry.
 */
#pragma once
static const uint32_t SIMPLE_CHARGE_QUALIFY_MS = 600000u;
static bool BOOL__G__ChargeHistFlushPending = false;
static bool BOOL__G__ChargeRecover[2] = {false, false};
static bool BOOL__G__ChargePending[2] = {false, false};
static uint32_t UINT32_T__G__ChargeStartSec[2] = {0u, 0u};
static bool BOOL__G__ChargeStartKnown[2] = {false, false};
static uint32_t UINT32_T__G__ChargeStartMs[2] = {0u, 0u};
static bool BOOL__G__ChargeSeen[2] = {false, false};
static bool BOOL__G__ChargePumping[2] = {false, false};
static uint64_t UINT64_T__G__ChargeElapsedMs[2] = {0u, 0u};
static uint32_t UINT32_T__G__ChargeFrameMs = 0u;
static uint32_t UINT32_T__G__ChargeFrameSec = 0u;
static bool BOOL__G__ChargeFrameSeen = false;
static bool BOOL__G__ChargeClockSeen = false;
/* ==================== Internal/display time conversion ==================== */
/**
 * @brief Convert one stored internal charge timestamp to the user-facing clock.
 * @param uint32_t__internalSec Stored epoch, or zero when the start is unknown.
 * @return User-clock epoch, or zero when it is outside the supported range.
 */
static uint32_t func__Simple_ChargeDisplaySec(uint32_t uint32_t__internalSec)
{
    int64_t int64_t__shown;
    if (uint32_t__internalSec == 0u) return 0u;
    int64_t__shown = (int64_t)uint32_t__internalSec + INT64_T__G__ChargeTimeOffsetSec;
    if ((int64_t__shown < SIMPLE_TIME_VALID_MIN) || (int64_t__shown > (int64_t)UINT32_MAX)) return 0u;
    return (uint32_t)int64_t__shown;
}
/**
 * @brief Read the internal clock used by charge observations. Browser sync only
 *        changes its display offset, so a correction never looks like a gap.
 * @return Internal epoch, or zero when no valid clock exists.
 */
static uint32_t func__Simple_ChargeRawNowSec(void)
{
    return func__Simple_TimeInternalNowSec();
}
/* ==================== Session lookup ==================== */
/** @brief Find a live session for a zero-based channel; return -1 if absent. */
static int func__Simple_ChargeFind(uint8_t uint8_t__channel)
{
    for (uint8_t uint8_t__i = 0u; uint8_t__i < UINT8_T__G__ChargeHistoryCount; uint8_t__i++)
    {
        const simple_charge_event_t &event = SIMPLE_CHARGE_EVENT_T__G__ChargeHistory[uint8_t__i];
        if (event.channel == uint8_t__channel + 1u && event.status == 3u) return uint8_t__i;
    }
    return -1;
}
/* ==================== Session reset ==================== */
/** @brief Forget observation baselines; bool__keepRecovery preserves boot candidates awaiting a clock. */
static void func__Simple_ChargeReset(bool bool__keepRecovery = false)
{
    BOOL__G__ChargeFrameSeen = false;
    BOOL__G__ChargeClockSeen = false;
    for (uint8_t uint8_t__ch = 0u; uint8_t__ch < 2u; uint8_t__ch++)
    {
        if (!bool__keepRecovery) BOOL__G__ChargeRecover[uint8_t__ch] = false;
        BOOL__G__ChargePending[uint8_t__ch] = false;
        UINT32_T__G__ChargeStartSec[uint8_t__ch] = 0u;
        BOOL__G__ChargeStartKnown[uint8_t__ch] = false;
        UINT32_T__G__ChargeStartMs[uint8_t__ch] = 0u;
        BOOL__G__ChargeSeen[uint8_t__ch] = false;
        BOOL__G__ChargePumping[uint8_t__ch] = false;
        UINT64_T__G__ChargeElapsedMs[uint8_t__ch] = 0u;
    }
}
/* ==================== Incomplete observation ==================== */
/** @brief Seal live rows as unknown; bool__keepRecovery leaves unconfirmed boot candidates intact. */
static void func__Simple_ChargeGap(bool bool__keepRecovery = false)
{
    for (uint8_t uint8_t__i = 0u; uint8_t__i < UINT8_T__G__ChargeHistoryCount; uint8_t__i++)
    {
        simple_charge_event_t &event = SIMPLE_CHARGE_EVENT_T__G__ChargeHistory[uint8_t__i];
        if (event.status == 3u && !(bool__keepRecovery && BOOL__G__ChargeRecover[event.channel - 1u]))
        {
            event.status = 0u;
            event.durationSec = 0u;
            BOOL__G__ChargeHistDirty = true;
            BOOL__G__ChargeHistFlushPending = true;
        }
    }
    func__Simple_ChargeReset(bool__keepRecovery);
}
/* ==================== Unrecovered rows while the clock is unavailable ==================== */
/**
 * @brief Seal saved rows that cannot be resumed, without erasing the live
 *        observation baseline. A panel may watch a charge start before its
 *        clock is trusted; that observed edge is still a real observation.
 */
static void func__Simple_ChargeSealUnrecovered(void)
{
    for (uint8_t uint8_t__i = 0u; uint8_t__i < UINT8_T__G__ChargeHistoryCount; uint8_t__i++)
    {
        simple_charge_event_t &event = SIMPLE_CHARGE_EVENT_T__G__ChargeHistory[uint8_t__i];
        if (event.status == 3u && !BOOL__G__ChargeRecover[event.channel - 1u])
        {
            event.status = 0u;
            event.durationSec = 0u;
            BOOL__G__ChargeHistDirty = true;
            BOOL__G__ChargeHistFlushPending = true;
        }
    }
}
/* ==================== Bounded session removal ==================== */
/** @brief Remove one history slot, preserving the order of all newer entries. */
static void func__Simple_ChargeRemove(uint8_t uint8_t__slot)
{
    for (uint8_t uint8_t__i = uint8_t__slot + 1u; uint8_t__i < UINT8_T__G__ChargeHistoryCount; uint8_t__i++)
        SIMPLE_CHARGE_EVENT_T__G__ChargeHistory[uint8_t__i - 1u] = SIMPLE_CHARGE_EVENT_T__G__ChargeHistory[uint8_t__i];
    UINT8_T__G__ChargeHistoryCount--;
    BOOL__G__ChargeHistDirty = true;
}
/* ==================== Session retention ==================== */
/** @brief Keep today and 29 prior local dates only after the clock is confirmed. */
static void func__Simple_ChargePrune(uint32_t uint32_t__now)
{
    if (!func__Simple_TimeBootReady() || uint32_t__now < SIMPLE_TIME_VALID_MIN) return;
    int64_t int64_t__local = (int64_t)uint32_t__now + INT32_T__G__LogTzSec;
    int64_t int64_t__day = int64_t__local / 86400;
    int64_t int64_t__cutoff = (int64_t__day - 29) * 86400 - INT32_T__G__LogTzSec;
    for (uint8_t uint8_t__i = 0u; uint8_t__i < UINT8_T__G__ChargeHistoryCount;)
    {
        int64_t int64_t__shown = (int64_t)SIMPLE_CHARGE_EVENT_T__G__ChargeHistory[uint8_t__i].timestamp +
            INT64_T__G__ChargeTimeOffsetSec;
        if (int64_t__shown < int64_t__cutoff)
            func__Simple_ChargeRemove(uint8_t__i);
        else uint8_t__i++;
    }
}
/* ==================== Session allocation ==================== */
/** @brief Append a session, evicting only the oldest finished slot at capacity. */
static simple_charge_event_t &func__Simple_ChargeNew(uint8_t uint8_t__channel, uint32_t uint32_t__now, uint32_t uint32_t__start)
{
    if (UINT8_T__G__ChargeHistoryCount == SIMPLE_DIAG_MAX_POWER_EVENTS)
    {
        uint8_t uint8_t__oldest = 0u;
        while (uint8_t__oldest + 1u < UINT8_T__G__ChargeHistoryCount &&
               SIMPLE_CHARGE_EVENT_T__G__ChargeHistory[uint8_t__oldest].status == 3u) uint8_t__oldest++;
        func__Simple_ChargeRemove(uint8_t__oldest);
    }
    simple_charge_event_t &event = SIMPLE_CHARGE_EVENT_T__G__ChargeHistory[UINT8_T__G__ChargeHistoryCount++];
    event = {uint32_t__now, (uint8_t)(uint8_t__channel + 1u), 0u, uint32_t__start, 3u};
    BOOL__G__ChargeHistDirty = true;
    return event;
}
/* ==================== Boot session reconciliation ==================== */
/** @brief Restore a zero-based channel from saved observed seconds, excluding the whole unseen interval. */
static void func__Simple_ChargeRecover(uint8_t uint8_t__channel, uint32_t uint32_t__nowSec)
{
    if (!BOOL__G__ChargeRecover[uint8_t__channel]) return;
    BOOL__G__ChargeRecover[uint8_t__channel] = false;
    int int__slot = func__Simple_ChargeFind(uint8_t__channel);
    if (int__slot < 0) return;
    simple_charge_event_t &event = SIMPLE_CHARGE_EVENT_T__G__ChargeHistory[int__slot];
    if (uint32_t__nowSec < event.timestamp)
    {
        event.status = 0u;
        event.durationSec = 0u;
        BOOL__G__ChargeHistDirty = true;
        BOOL__G__ChargeHistFlushPending = true;
        return;
    }
    BOOL__G__ChargePending[uint8_t__channel] = true;
    UINT32_T__G__ChargeStartSec[uint8_t__channel] = event.startSec;
    BOOL__G__ChargeStartKnown[uint8_t__channel] = false;
    UINT32_T__G__ChargeStartMs[uint8_t__channel] = 0u;
    UINT64_T__G__ChargeElapsedMs[uint8_t__channel] = (uint64_t)event.durationSec * 1000u;
    BOOL__G__ChargePumping[uint8_t__channel] = false;
}
/* ==================== Deferred start epoch ==================== */
/**
 * @brief Convert an observed monotonic start edge to epoch once the wall clock
 *        is trusted. The age comes only from the panel's own observation, so
 *        no unseen charging interval is invented.
 */
static void func__Simple_ChargeResolveStart(uint8_t uint8_t__channel, uint32_t uint32_t__nowMs,
                                            uint32_t uint32_t__nowSec)
{
    uint32_t uint32_t__ageSec;
    uint32_t uint32_t__startSec;
    if (!BOOL__G__ChargeStartKnown[uint8_t__channel] ||
        UINT32_T__G__ChargeStartSec[uint8_t__channel] != 0u) return;
    uint32_t__ageSec = (uint32_t)(uint32_t__nowMs - UINT32_T__G__ChargeStartMs[uint8_t__channel]) / 1000u;
    if (uint32_t__nowSec < uint32_t__ageSec) return;
    uint32_t__startSec = uint32_t__nowSec - uint32_t__ageSec;
    if (uint32_t__startSec < SIMPLE_TIME_VALID_MIN) return;
    UINT32_T__G__ChargeStartSec[uint8_t__channel] = uint32_t__startSec;
}
/* ==================== Fresh telemetry observation ==================== */
/** @brief Admit over ten fresh pumping minutes or observed FLOAT; await state after any link gap. */
static void func__Simple_ChargeOnFrame(void)
{
    uint32_t uint32_t__nowMs = (uint32_t)millis();
    uint32_t uint32_t__userSec = func__Simple_NowSec();
    uint32_t uint32_t__nowSec = func__Simple_ChargeRawNowSec();
    uint32_t uint32_t__deltaMs = uint32_t__nowMs - UINT32_T__G__ChargeFrameMs;
    bool bool__clock = func__Simple_TimeBootReady() &&
        (uint32_t__userSec >= SIMPLE_TIME_VALID_MIN) &&
        (uint32_t__nowSec >= SIMPLE_TIME_VALID_MIN);
    bool bool__stale = BOOL__G__ChargeFrameSeen && uint32_t__deltaMs > SIMPLE_LINK_TIMEOUT_MS;
    bool bool__hardGap = false;
    /*
     * A clock becoming trusted is not a wall-clock jump. Compare wall and
     * monotonic time only when both sides of the interval had a trusted clock.
     */
    if (BOOL__G__ChargeFrameSeen && bool__clock && BOOL__G__ChargeClockSeen)
    {
        int64_t int64_t__wall = (int64_t)uint32_t__nowSec - UINT32_T__G__ChargeFrameSec;
        int64_t int64_t__elapsed = uint32_t__deltaMs / 1000u;
        if (int64_t__wall < 0 || int64_t__wall > int64_t__elapsed + 2) bool__hardGap = true;
    }
    if (bool__hardGap) func__Simple_ChargeGap();
    if (!bool__clock) func__Simple_ChargeSealUnrecovered();
    else func__Simple_ChargePrune(uint32_t__userSec);
    for (uint8_t uint8_t__ch = 0u; uint8_t__ch < 2u; uint8_t__ch++)
    {
        uint32_t uint32_t__state = UINT32_T__G__TlmField[uint8_t__ch == 0u ? 6u : 13u];
        bool bool__pumping = uint32_t__state == 1u || uint32_t__state == 2u;
        bool bool__pause = uint32_t__state == 4u || uint32_t__state == 5u || uint32_t__state == 10u;
        if (bool__stale) BOOL__G__ChargeSeen[uint8_t__ch] = false;
        if (bool__clock) func__Simple_ChargeRecover(uint8_t__ch, uint32_t__nowSec);
        if (!BOOL__G__ChargePending[uint8_t__ch] && bool__pumping)
        {
            BOOL__G__ChargePending[uint8_t__ch] = true;
            UINT64_T__G__ChargeElapsedMs[uint8_t__ch] = 0u;
            bool bool__known = BOOL__G__ChargeSeen[uint8_t__ch] && !BOOL__G__ChargePumping[uint8_t__ch];
            BOOL__G__ChargeStartKnown[uint8_t__ch] = bool__known;
            UINT32_T__G__ChargeStartMs[uint8_t__ch] = uint32_t__nowMs;
            UINT32_T__G__ChargeStartSec[uint8_t__ch] = (bool__known && bool__clock) ? uint32_t__nowSec : 0u;
        }
        if (BOOL__G__ChargePending[uint8_t__ch])
        {
            if (BOOL__G__ChargeFrameSeen && !bool__stale && BOOL__G__ChargePumping[uint8_t__ch])
                UINT64_T__G__ChargeElapsedMs[uint8_t__ch] += uint32_t__deltaMs;
            if (bool__clock)
            {
                func__Simple_ChargeResolveStart(uint8_t__ch, uint32_t__nowMs, uint32_t__nowSec);
                int int__slot = func__Simple_ChargeFind(uint8_t__ch);
                bool bool__qualified = UINT64_T__G__ChargeElapsedMs[uint8_t__ch] > SIMPLE_CHARGE_QUALIFY_MS;
                if (int__slot < 0 && (bool__qualified || uint32_t__state == 3u))
                {
                    (void)func__Simple_ChargeNew(uint8_t__ch, uint32_t__nowSec, UINT32_T__G__ChargeStartSec[uint8_t__ch]);
                    int__slot = func__Simple_ChargeFind(uint8_t__ch);
                }
                if (int__slot >= 0)
                {
                    simple_charge_event_t &event = SIMPLE_CHARGE_EVENT_T__G__ChargeHistory[int__slot];
                    uint32_t uint32_t__duration = event.startSec != 0u ? (uint32_t)(UINT64_T__G__ChargeElapsedMs[uint8_t__ch] / 1000u) : 0u;
                    if (event.timestamp != uint32_t__nowSec || event.durationSec != uint32_t__duration) BOOL__G__ChargeHistDirty = true;
                    event.timestamp = uint32_t__nowSec;
                    event.durationSec = uint32_t__duration;
                    if (!bool__pumping && !bool__pause)
                    {
                        event.status = uint32_t__state == 3u ? 1u : uint32_t__state <= 9u ? 2u : 0u;
                        if (event.status == 0u) event.durationSec = 0u;
                        BOOL__G__ChargeHistDirty = true;
                        BOOL__G__ChargeHistFlushPending = true;
                    }
                }
            }
            if (!bool__pumping && !bool__pause) BOOL__G__ChargePending[uint8_t__ch] = false;
        }
        if (bool__pumping) BOOL__G__ChargeSeen[uint8_t__ch] = false;
        else if (!bool__pause) BOOL__G__ChargeSeen[uint8_t__ch] = uint32_t__state <= 9u;
        BOOL__G__ChargePumping[uint8_t__ch] = bool__pumping;
    }
    UINT32_T__G__ChargeFrameMs = uint32_t__nowMs;
    if (bool__clock) UINT32_T__G__ChargeFrameSec = uint32_t__nowSec;
    BOOL__G__ChargeFrameSeen = true;
    BOOL__G__ChargeClockSeen = bool__clock;
}
/* ==================== Session maintenance ==================== */
/** @brief Prune expired dates; missing telemetry alone never decides a session outcome. */
static void func__Simple_ChargeTick(void)
{
    func__Simple_ChargePrune(func__Simple_NowSec());
}
