/**
 * @file simple_work_period.h
 * @brief Persistent ESP panel origins for clocks and out-of-box per-battery work.
 */
#pragma once
struct SimpleWorkPeriod
{
    uint32_t charge;
    uint32_t uptime;
    uint32_t reset;
    uint32_t revision;
    uint32_t packUpper = 0u;
    uint32_t packLower = 0u;
    bool packReady = false;
};
static SimpleWorkPeriod SIMPLE_WORK__G__Period = {};
static SimpleWorkPeriod SIMPLE_WORK__G__Pending = {};
static bool BOOL__G__WorkActive = false;
static bool BOOL__G__WorkAuto = false;
static bool BOOL__G__WorkPending = false;
static uint32_t UINT32_T__G__WorkRetryMs = 0u;
/* ==================== Durable period record ==================== */
/** @brief Encode counts in seconds with a canonical CRC16-protected revision. */
static String func__Simple_WorkEncode(const SimpleWorkPeriod &record)
{
    char text[160];
    int length = snprintf(text, sizeof(text), "WP2,%lu,%lu,%lu,%lu,%lu,%lu,%u,", (unsigned long)record.charge,
        (unsigned long)record.uptime, (unsigned long)record.reset, (unsigned long)record.revision,
        (unsigned long)record.packUpper, (unsigned long)record.packLower,
        record.packReady ? 1u : 0u);
    if (length <= 0 || (size_t)length >= sizeof(text)) return String("");
    uint16_t crc = 0xFFFFu;
    for (int i = 0; i < length; i++) crc = func__Simple_Crc16(crc, (uint8_t)text[i]);
    (void)snprintf(text + length, sizeof(text) - (size_t)length, "%u", (unsigned int)crc);
    return String(text);
}
/** @brief Reject overflow, truncation, noncanonical text and checksum mismatch. */
static bool func__Simple_WorkDecode(const String &raw, SimpleWorkPeriod &record)
{
    bool legacy = strncmp(raw.c_str(), "WP1,", 4u) == 0;
    if ((!legacy && strncmp(raw.c_str(), "WP2,", 4u)) || raw.length() > 159u) return false;
    uint32_t fields[8] = {};
    const uint8_t count = legacy ? 5u : 8u;
    size_t pos = 4u, crcStart = 0u;
    for (uint8_t field = 0u; field < count; field++)
    {
        size_t start = pos;
        if (field == count - 1u) crcStart = pos;
        while (pos < raw.length() && raw[(unsigned int)pos] >= '0' && raw[(unsigned int)pos] <= '9')
        {
            uint32_t digit = (uint32_t)(raw[(unsigned int)pos] - '0');
            if (fields[field] > (UINT32_MAX - digit) / 10u) return false;
            fields[field] = fields[field] * 10u + digit;
            pos++;
        }
        if (pos == start || (pos - start > 1u && raw[(unsigned int)start] == '0')) return false;
        if (field < count - 1u && (pos >= raw.length() || raw[(unsigned int)pos++] != ',')) return false;
    }
    if (pos != raw.length() || fields[count - 1u] > 65535u || !fields[3]) return false;
    if (!legacy && (fields[6] > 1u || (!fields[6] && (fields[4] || fields[5])))) return false;
    uint16_t crc = 0xFFFFu;
    for (size_t i = 0u; i < crcStart; i++) crc = func__Simple_Crc16(crc, (uint8_t)raw[(unsigned int)i]);
    if (crc != fields[count - 1u]) return false;
    record = {fields[0], fields[1], fields[2], fields[3]};
    if (!legacy)
    { record.packUpper = fields[4]; record.packLower = fields[5]; record.packReady = fields[6] != 0u; }
    return true;
}
/** @brief Read one bounded CRC-checked record; never treat an unreadable file as empty. */
static bool func__Simple_WorkRead(const char *path, SimpleWorkPeriod &record)
{
    File file = LittleFS.open(path, "r");
    if (!file || file.size() > 159u) { file.close(); return false; }
    String raw = file.readString();
    file.close();
    return func__Simple_WorkDecode(raw, record);
}
/** @brief Restore the committed snapshot or atomically promote complete interrupted staging, never a guessed zero. */
static bool func__Simple_WorkRestore(void)
{
    if (!BOOL__G__FsOk || BOOL__G__FactoryResetPending) return false;
    SimpleWorkPeriod record;
    if (!func__Simple_WorkRead(SIMPLE_WORK_PERIOD_FILE, record))
    {
        String staged = String(SIMPLE_WORK_PERIOD_FILE) + ".tmp";
        if (!func__Simple_WorkRead(staged.c_str(), record) ||
            !LittleFS.rename(staged.c_str(), SIMPLE_WORK_PERIOD_FILE)) return false;
    }
    SIMPLE_WORK__G__Period = record;
    BOOL__G__WorkActive = true;
    BOOL__G__WorkAuto = false;
    return true;
}
/** @brief Load durable offsets and require new live diagnostics; only truly absent records authorize a new period. */
static void func__Simple_WorkLoad(void)
{
    SIMPLE_WORK__G__Period = {};
    BOOL__G__WorkActive = false;
    BOOL__G__WorkPending = false;
    BOOL__G__WorkDiagSeen = false;
    BOOL__G__PackCountersSeen = false;
    UINT32_T__G__WorkRetryMs = 0u;
    BOOL__G__WorkAuto = BOOL__G__FsOk && !LittleFS.exists(SIMPLE_WORK_PERIOD_FILE) &&
        !LittleFS.exists((String(SIMPLE_WORK_PERIOD_FILE) + ".tmp").c_str());
    if (!BOOL__G__FsOk || BOOL__G__WorkAuto) return;
    (void)func__Simple_WorkRestore();
}
/** @brief Require live diagnostic chunk zero and live telemetry, never restored RAM totals. */
static bool func__Simple_WorkFresh(void)
{
    uint32_t now = (uint32_t)millis();
    return BOOL__G__WorkDiagSeen && BOOL__G__DiagValid && BOOL__G__TlmSeen &&
        (uint32_t)(now - UINT32_T__G__WorkDiagMs) <= 20000u &&
        (uint32_t)(now - UINT32_T__G__LastTlmMs) <= SIMPLE_LINK_TIMEOUT_MS;
}
/** @brief Require live extended counters from this board epoch before capturing or publishing an origin. */
static bool func__Simple_OriginFresh(void)
{
    uint32_t now = (uint32_t)millis();
    return func__Simple_WorkFresh() && BOOL__G__PackCountersSeen &&
        (uint32_t)(now - UINT32_T__G__PackCountersMs) <= 20000u &&
        UINT32_T__G__PackCounterReset == UINT32_T__G__ResetCount;
}
/** @brief Check a durable factory origin without guessing counts from missing, stale or rolled-back data. */
static bool func__Simple_OriginValid(void)
{
    return BOOL__G__FsOk && BOOL__G__WorkActive && SIMPLE_WORK__G__Period.packReady &&
        func__Simple_OriginFresh() &&
        UINT32_T__G__ChargeCountCh1 >= SIMPLE_WORK__G__Period.packUpper &&
        UINT32_T__G__ChargeCountCh2 >= SIMPLE_WORK__G__Period.packLower;
}
/** @brief Capture both raw per-channel counts together; timestamps never imply a battery replacement. */
static void func__Simple_OriginCapture(SimpleWorkPeriod &record)
{
    record.packUpper = UINT32_T__G__ChargeCountCh1;
    record.packLower = UINT32_T__G__ChargeCountCh2;
    record.packReady = true;
}
/** @brief Publish RAM only after closed staging bytes and atomic replacement are verified. */
static bool func__Simple_WorkSave(const SimpleWorkPeriod &record)
{
    String raw = func__Simple_WorkEncode(record);
    SimpleWorkPeriod checked;
    if (!func__Simple_WorkDecode(raw, checked) || !func__Simple_StorageWrite(SIMPLE_WORK_PERIOD_FILE, raw)) return false;
    SIMPLE_WORK__G__Period = record;
    BOOL__G__WorkActive = true;
    BOOL__G__WorkAuto = false;
    BOOL__G__WorkPending = false;
    return true;
}
/** @brief Start an empty/factory panel once; preserve the captured start through bounded write retries. */
static void func__Simple_WorkTick(void)
{
    if (!BOOL__G__FsOk || BOOL__G__FactoryResetPending || !func__Simple_WorkFresh()) return;
    if (!BOOL__G__WorkActive && !BOOL__G__WorkAuto)
    {
        uint32_t now = (uint32_t)millis();
        if (UINT32_T__G__WorkRetryMs && (uint32_t)(now - UINT32_T__G__WorkRetryMs) < 30000u) return;
        UINT32_T__G__WorkRetryMs = now ? now : 1u;
        if (!func__Simple_WorkRestore()) return;
    }
    if (!BOOL__G__WorkPending)
    {
        if (BOOL__G__WorkAuto)
        {
            SIMPLE_WORK__G__Pending = {UINT32_T__G__TotalChargeSec, UINT32_T__G__UptimeSec, UINT32_T__G__ResetCount, 1u};
            if (func__Simple_OriginFresh()) func__Simple_OriginCapture(SIMPLE_WORK__G__Pending);
        }
        else if (BOOL__G__WorkActive && !SIMPLE_WORK__G__Period.packReady && func__Simple_OriginFresh() &&
                 SIMPLE_WORK__G__Period.revision < UINT32_MAX)
        {
            SIMPLE_WORK__G__Pending = SIMPLE_WORK__G__Period;
            SIMPLE_WORK__G__Pending.revision++;
            func__Simple_OriginCapture(SIMPLE_WORK__G__Pending);
            UINT32_T__G__WorkRetryMs = 0u;
        }
        else return;
        BOOL__G__WorkPending = true;
    }
    if (!SIMPLE_WORK__G__Pending.packReady && func__Simple_OriginFresh()) func__Simple_OriginCapture(SIMPLE_WORK__G__Pending);
    uint32_t now = (uint32_t)millis();
    if (UINT32_T__G__WorkRetryMs && (uint32_t)(now - UINT32_T__G__WorkRetryMs) < 30000u) return;
    UINT32_T__G__WorkRetryMs = now ? now : 1u;
    (void)func__Simple_WorkSave(SIMPLE_WORK__G__Pending);
}
/** @brief Classify unknown work so a customer can recover only the period, without erasing the panel. */
static uint8_t func__Simple_WorkReason(void)
{
    if (!BOOL__G__FsOk) return 2u;
    if (!BOOL__G__WorkActive && !BOOL__G__WorkAuto) return 3u;
    if (!func__Simple_WorkFresh()) return 1u;
    if (!BOOL__G__WorkActive) return BOOL__G__WorkPending ? 7u : 1u;
    if (UINT32_T__G__ResetCount != SIMPLE_WORK__G__Period.reset) return 4u;
    if (UINT32_T__G__TotalChargeSec < SIMPLE_WORK__G__Period.charge) return 5u;
    if (UINT32_T__G__UptimeSec < SIMPLE_WORK__G__Period.uptime) return 6u;
    return 0u;
}
/** @brief Return period deltas in seconds, or unknown for missing, stale or rolled-back counters. */
static String func__Simple_WorkPublic(void)
{
    uint8_t reason = func__Simple_WorkReason();
    bool valid = reason == 0u;
    bool packValid = func__Simple_OriginValid();
    char text[256];
    (void)snprintf(text, sizeof(text), "{\"valid\":%u,\"charge\":%lu,\"uptime\":%lu,\"revision\":%lu,\"reason\":%u,\"packValid\":%u,\"upper\":%lu,\"lower\":%lu}", valid ? 1u : 0u,
        (unsigned long)(valid ? UINT32_T__G__TotalChargeSec - SIMPLE_WORK__G__Period.charge : 0u),
        (unsigned long)(valid ? UINT32_T__G__UptimeSec - SIMPLE_WORK__G__Period.uptime : 0u),
        (unsigned long)SIMPLE_WORK__G__Period.revision, (unsigned int)reason, packValid ? 1u : 0u,
        (unsigned long)(packValid ? UINT32_T__G__ChargeCountCh1 - SIMPLE_WORK__G__Period.packUpper : 0u),
        (unsigned long)(packValid ? UINT32_T__G__ChargeCountCh2 - SIMPLE_WORK__G__Period.packLower : 0u));
    return String(text);
}
/** @brief Keep the committed offset, including invalid data, through ordinary format. */
static String func__Simple_WorkBackup(void)
{
    if (!LittleFS.exists(SIMPLE_WORK_PERIOD_FILE)) return BOOL__G__WorkActive ? func__Simple_WorkEncode(SIMPLE_WORK__G__Period) : String("");
    File file = LittleFS.open(SIMPLE_WORK_PERIOD_FILE, "r");
    if (!file || file.size() > 159u) { file.close(); return String("invalid"); }
    String raw = file.readString();
    file.close();
    return raw.length() ? raw : String("invalid");
}
