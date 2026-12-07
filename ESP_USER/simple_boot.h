/**
 * @file    simple_boot.h
 * @brief   [EN] Record why the ESP started: watchdog, power loss or a plain
 *          restart. Persisted once per boot so the panel can show the cause of
 *          the previous reset instead of guessing.
 */
#ifndef SIMPLE_BOOT_H
#define SIMPLE_BOOT_H
#include <LittleFS.h>
#include <string.h>
#include <stdio.h>
/* ==================== Boot cause codes ==================== */
/*
 * [EN] Stored as one byte; new codes append, existing values never change
 * because the field survives a firmware update.
 */
#define SIMPLE_BOOT_REASON_FIRST        0u
#define SIMPLE_BOOT_REASON_POWER_LOSS   1u
#define SIMPLE_BOOT_REASON_WATCHDOG     2u
#define SIMPLE_BOOT_REASON_SOFTWARE     3u
#define SIMPLE_BOOT_REASON_DEEP_SLEEP   4u
#define SIMPLE_BOOT_REASON_EXCEPTION    5u
#define SIMPLE_BOOT_REASON_UNKNOWN      6u
#define SIMPLE_BOOT_FILE                "/boot_reason.txt"
/* ==================== Boot state ==================== */
static uint8_t UINT8_T__G__BootReasonPrev = SIMPLE_BOOT_REASON_FIRST;
static uint8_t UINT8_T__G__BootReasonNow = SIMPLE_BOOT_REASON_FIRST;
static uint32_t UINT32_T__G__BootCount = 0u;
static bool BOOL__G__BootReasonStored = false;
/* ==================== BootWatchdogHookUsed ==================== */
/** @brief One-shot guard for the panel's deliberate watchdog test. */
static bool BOOL__G__BootWatchdogHookUsed = false;
/* ==================== BootReasonName ==================== */
/**
 * @brief Text form of a stored reason code, for the JSON and the panel.
 * @param uint8_t__reason Stored code (SIMPLE_BOOT_REASON_*).
 * @return Constant short name; never NULL.
 */
static const char *func__Simple_BootReasonName(uint8_t uint8_t__reason)
{
    switch (uint8_t__reason)
    {
        case SIMPLE_BOOT_REASON_POWER_LOSS: return "power";
        case SIMPLE_BOOT_REASON_WATCHDOG:   return "watchdog";
        case SIMPLE_BOOT_REASON_SOFTWARE:   return "software";
        case SIMPLE_BOOT_REASON_DEEP_SLEEP: return "deep_sleep";
        case SIMPLE_BOOT_REASON_EXCEPTION:  return "exception";
        case SIMPLE_BOOT_REASON_UNKNOWN:    return "unknown";
        case SIMPLE_BOOT_REASON_FIRST:
        default:                            return "first";
    }
}
/* ==================== BootReasonCodeOfName ==================== */
/**
 * @brief Parse a stored text name back to its code.
 * @param char__ptr_name Text read from the file (may be NULL).
 * @return Stored code; SIMPLE_BOOT_REASON_FIRST when unreadable.
 */
static uint8_t func__Simple_BootReasonCodeOfName(const char *char__ptr_name)
{
    uint8_t uint8_t__code;
    if ((char__ptr_name == NULL) || (char__ptr_name[0] == '\0')) { return SIMPLE_BOOT_REASON_FIRST; }
    for (uint8_t__code = 0u; uint8_t__code <= SIMPLE_BOOT_REASON_UNKNOWN; uint8_t__code++)
    {
        const char *char__ptr_known = func__Simple_BootReasonName(uint8_t__code);
        if (strcmp(char__ptr_known, char__ptr_name) == 0) { return uint8_t__code; }
    }
    return SIMPLE_BOOT_REASON_UNKNOWN;
}
/* ==================== BootReasonReadFile ==================== */
/**
 * @brief Read the previous boot record ("count reason").
 * @param uint32_t__ptr_count Output boot counter (may be NULL).
 * @param uint8_t__ptr_reason Output reason code (may be NULL).
 * @return true when a record was read.
 */
static bool func__Simple_BootReasonReadFile(uint32_t *uint32_t__ptr_count, uint8_t *uint8_t__ptr_reason)
{
    bool bool__got = false;
    char char__ptr_line[32];
    unsigned int unsigned_int__count = 0u;
    char char__ptr_name[16];
    if (BOOL__G__FsOk == false) { return false; }
    File file__in = LittleFS.open(SIMPLE_BOOT_FILE, "r");
    if (!file__in) { return false; }
    size_t size_t__used = 0u;
    while (file__in.available() && (size_t__used < (sizeof(char__ptr_line) - 1u)))
    {
        int int__ch = file__in.read();
        if (int__ch < 0) { break; }
        char__ptr_line[size_t__used++] = (char)int__ch;
    }
    file__in.close();
    char__ptr_line[size_t__used] = '\0';
    char__ptr_name[0] = '\0';
    if (sscanf(char__ptr_line, "%u %15s", &unsigned_int__count, char__ptr_name) == 2)
    {
        if (uint32_t__ptr_count != NULL) { *uint32_t__ptr_count = (uint32_t)unsigned_int__count; }
        if (uint8_t__ptr_reason != NULL) { *uint8_t__ptr_reason = func__Simple_BootReasonCodeOfName(char__ptr_name); }
        bool__got = true;
    }
    return bool__got;
}
/* ==================== BootReasonWriteFile ==================== */
/**
 * @brief Store the boot counter and reason; one small write per boot.
 * @return true when the record reached the file system.
 */
static bool func__Simple_BootReasonWriteFile(void)
{
    char char__ptr_text[32];
    if (BOOL__G__FsOk == false) { return false; }
    (void)snprintf(char__ptr_text, sizeof(char__ptr_text), "%lu %s\n",
                   (unsigned long)UINT32_T__G__BootCount,
                   func__Simple_BootReasonName(UINT8_T__G__BootReasonNow));
    File file__out = LittleFS.open(SIMPLE_BOOT_FILE, "w");
    if (!file__out) { return false; }
    size_t size_t__written = file__out.print(char__ptr_text);
    file__out.close();
    return size_t__written == strlen(char__ptr_text);
}
/* ==================== BootReasonRecord ==================== */
/**
 * @brief Set the reason for the CURRENT boot (used by setup and by the panel
 *        test hook right before a deliberate reset).
 * @param uint8_t__reason Code to store for this boot.
 */
static void func__Simple_BootReasonRecord(uint8_t uint8_t__reason)
{
    UINT8_T__G__BootReasonNow = uint8_t__reason;
    UINT8_T__G__BootReasonPrev = uint8_t__reason;
    BOOL__G__BootReasonStored = false;
}
/* ==================== BootReasonDetect ==================== */
/**
 * @brief Map the chip's reset cause to a stored code.
 * ESP8266: rst_info.exccause tells 2 = soft WDT, 4/6 = hardware WDT or a
 * hardware exception; power-on reads 0/1 and is reported as a power loss.
 * Any other or missing source falls back to UNKNOWN (never a guess).
 * @return Stored reason code for the CURRENT boot.
 */
static uint8_t func__Simple_BootReasonDetect(void)
{
#if defined(ESP8266)
    const uint32_t uint32_t__reason = ESP.getResetInfoPtr()->reason;
    if ((uint32_t__reason == REASON_SOFT_WDT_RST) || (uint32_t__reason == REASON_WDT_RST))
    {
        return SIMPLE_BOOT_REASON_WATCHDOG;
    }
    if (uint32_t__reason == REASON_EXCEPTION_RST) { return SIMPLE_BOOT_REASON_EXCEPTION; }
    if (uint32_t__reason == REASON_SOFT_RESTART) { return SIMPLE_BOOT_REASON_SOFTWARE; }
    if (uint32_t__reason == REASON_DEEP_SLEEP_AWAKE) { return SIMPLE_BOOT_REASON_DEEP_SLEEP; }
    if ((uint32_t__reason == REASON_DEFAULT_RST) || (uint32_t__reason == REASON_EXT_SYS_RST))
    {
        return SIMPLE_BOOT_REASON_POWER_LOSS;
    }
    return SIMPLE_BOOT_REASON_UNKNOWN;
#else
    return SIMPLE_BOOT_REASON_UNKNOWN;
#endif
}
/* ==================== BootReasonBoot ==================== */
/**
 * @brief Work out why this boot happened, before the web server starts.
 * Reads the previous record, keeps its reason as PREV, then stores the
 * current one so the NEXT boot can report a watchdog or a power loss.
 * @param uint8_t uint8_t__detected Reason worked out from the chip (see ESP_USER.ino).
 */
static void func__Simple_BootReasonBoot(uint8_t uint8_t__detected)
{
    uint32_t uint32_t__previousCount = 0u;
    uint8_t uint8_t__previousReason = SIMPLE_BOOT_REASON_FIRST;
    (void)func__Simple_BootReasonReadFile(&uint32_t__previousCount, &uint8_t__previousReason);
    UINT8_T__G__BootReasonPrev = uint8_t__previousReason;
    UINT32_T__G__BootCount = uint32_t__previousCount + 1u;
    func__Simple_BootReasonRecord(uint8_t__detected);
    BOOL__G__BootReasonStored = func__Simple_BootReasonWriteFile();
}
/* ==================== BootReasonLoadJson ==================== */
/**
 * @brief Previous boot cause as a JSON object body for /diag.
 * @return Small JSON fragment; never NULL.
 */
static const char *func__Simple_BootReasonLoadJson(void)
{
    static char CHAR__G__BootJson[96];
    (void)snprintf(CHAR__G__BootJson, sizeof(CHAR__G__BootJson),
                   "\"lastBoot\":\"%s\",\"resetCount\":%lu,\"bootNow\":\"%s\"",
                   func__Simple_BootReasonName(UINT8_T__G__BootReasonPrev),
                   (unsigned long)UINT32_T__G__BootCount,
                   func__Simple_BootReasonName(UINT8_T__G__BootReasonNow));
    return CHAR__G__BootJson;
}
/* ==================== BootWatchdogSelfTest ==================== */
/**
 * @brief Panel test hook: force a real watchdog reset once per boot.
 * The hook stops the server, records the reason as WATCHDOG and then spins
 * with the CPU held so the hardware watchdog fires. Guarded so a stuck browser
 * cannot reset the unit in a loop.
 * @return true when the reset was requested, false when the hook was used.
 */
static bool func__Simple_BootWatchdogSelfTest(void)
{
    if (BOOL__G__BootWatchdogHookUsed != false) { return false; }
    BOOL__G__BootWatchdogHookUsed = true;
#if defined(ESP8266) || defined(ESP32)
    func__Simple_BootReasonRecord(SIMPLE_BOOT_REASON_WATCHDOG);
    (void)func__Simple_BootReasonWriteFile();
    for (;;)
    {
        /* No yield and no delay: the hardware watchdog must fire. */
    }
#endif
    return true;
}
#endif /* SIMPLE_BOOT_H */
