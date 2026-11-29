/**
 * @file simple_work_period.h
 * @brief ESP-only persistent offsets for the two public work-period clocks.
 */
#pragma once
struct SimpleWorkPeriod
{
    uint32_t charge;
    uint32_t uptime;
    uint32_t reset;
    uint32_t revision;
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
    char text[96];
    int length = snprintf(text, sizeof(text), "WP1,%lu,%lu,%lu,%lu,", (unsigned long)record.charge,
        (unsigned long)record.uptime, (unsigned long)record.reset, (unsigned long)record.revision);
    if (length <= 0 || (size_t)length >= sizeof(text)) return String("");
    uint16_t crc = 0xFFFFu;
    for (int i = 0; i < length; i++) crc = func__Simple_Crc16(crc, (uint8_t)text[i]);
    (void)snprintf(text + length, sizeof(text) - (size_t)length, "%u", (unsigned int)crc);
    return String(text);
}
/** @brief Reject overflow, truncation, noncanonical text and checksum mismatch. */
static bool func__Simple_WorkDecode(const String &raw, SimpleWorkPeriod &record)
{
    if (strncmp(raw.c_str(), "WP1,", 4u) || raw.length() > 95u) return false;
    uint32_t fields[5] = {};
    size_t pos = 4u;
    for (uint8_t field = 0u; field < 5u; field++)
    {
        size_t start = pos;
        while (pos < raw.length() && raw[(unsigned int)pos] >= '0' && raw[(unsigned int)pos] <= '9')
        {
            uint32_t digit = (uint32_t)(raw[(unsigned int)pos] - '0');
            if (fields[field] > (UINT32_MAX - digit) / 10u) return false;
            fields[field] = fields[field] * 10u + digit;
            pos++;
        }
        if (pos == start || (field < 4u && raw[(unsigned int)pos++] != ',')) return false;
    }
    if (pos != raw.length() || fields[4] > 65535u || !fields[3]) return false;
    record = {fields[0], fields[1], fields[2], fields[3]};
    return func__Simple_WorkEncode(record) == raw;
}
/** @brief Missing records await a new live baseline; corrupt records never silently reset. */
static void func__Simple_WorkLoad(void)
{
    SIMPLE_WORK__G__Period = {};
    BOOL__G__WorkActive = false;
    BOOL__G__WorkPending = false;
    BOOL__G__WorkDiagSeen = false;
    UINT32_T__G__WorkRetryMs = 0u;
    BOOL__G__WorkAuto = BOOL__G__FsOk && !LittleFS.exists(SIMPLE_WORK_PERIOD_FILE);
    if (!BOOL__G__FsOk || BOOL__G__WorkAuto) return;
    File file = LittleFS.open(SIMPLE_WORK_PERIOD_FILE, "r");
    if (!file || file.size() > 95u) { file.close(); return; }
    String raw = file.readString();
    file.close();
    BOOL__G__WorkActive = func__Simple_WorkDecode(raw, SIMPLE_WORK__G__Period);
}
/** @brief Require live diagnostic chunk zero and live telemetry, never restored RAM totals. */
static bool func__Simple_WorkFresh(void)
{
    uint32_t now = (uint32_t)millis();
    return BOOL__G__WorkDiagSeen && BOOL__G__DiagValid && BOOL__G__TlmSeen &&
        (uint32_t)(now - UINT32_T__G__WorkDiagMs) <= 20000u &&
        (uint32_t)(now - UINT32_T__G__LastTlmMs) <= SIMPLE_LINK_TIMEOUT_MS;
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
    if (!BOOL__G__WorkAuto || !BOOL__G__FsOk || BOOL__G__FactoryResetPending || !func__Simple_WorkFresh()) return;
    if (!BOOL__G__WorkPending)
    {
        SIMPLE_WORK__G__Pending = {UINT32_T__G__TotalChargeSec, UINT32_T__G__UptimeSec, UINT32_T__G__ResetCount, 1u};
        BOOL__G__WorkPending = true;
    }
    uint32_t now = (uint32_t)millis();
    if (UINT32_T__G__WorkRetryMs && (uint32_t)(now - UINT32_T__G__WorkRetryMs) < 30000u) return;
    UINT32_T__G__WorkRetryMs = now ? now : 1u;
    (void)func__Simple_WorkSave(SIMPLE_WORK__G__Pending);
}
/** @brief Return period deltas in seconds, or unknown for missing, stale or rolled-back counters. */
static String func__Simple_WorkPublic(void)
{
    bool valid = BOOL__G__FsOk && BOOL__G__WorkActive && func__Simple_WorkFresh() &&
        UINT32_T__G__ResetCount == SIMPLE_WORK__G__Period.reset &&
        UINT32_T__G__TotalChargeSec >= SIMPLE_WORK__G__Period.charge && UINT32_T__G__UptimeSec >= SIMPLE_WORK__G__Period.uptime;
    char text[144];
    (void)snprintf(text, sizeof(text), "{\"valid\":%u,\"charge\":%lu,\"uptime\":%lu,\"revision\":%lu}", valid ? 1u : 0u,
        (unsigned long)(valid ? UINT32_T__G__TotalChargeSec - SIMPLE_WORK__G__Period.charge : 0u),
        (unsigned long)(valid ? UINT32_T__G__UptimeSec - SIMPLE_WORK__G__Period.uptime : 0u),
        (unsigned long)SIMPLE_WORK__G__Period.revision);
    return String(text);
}
/** @brief Keep the committed offset, including invalid data, through ordinary format. */
static String func__Simple_WorkBackup(void)
{
    if (!LittleFS.exists(SIMPLE_WORK_PERIOD_FILE)) return BOOL__G__WorkActive ? func__Simple_WorkEncode(SIMPLE_WORK__G__Period) : String("");
    File file = LittleFS.open(SIMPLE_WORK_PERIOD_FILE, "r");
    if (!file || file.size() > 95u) { file.close(); return String("invalid"); }
    String raw = file.readString();
    file.close();
    return raw.length() ? raw : String("invalid");
}
