/*
 * [EN] v1.118 rewrite: the calendar day is resolved BEFORE the daily row cap.
 * A full yesterday can never block today's file, on battery or with Wi-Fi
 * off. Tick also opens the new day file at rollover, so the day exists even
 * before the first event. All public names, CSV columns and file names are
 * kept so old files and the unchanged UI stay readable.
 */
#include <string.h>
#include "simple_log_codec.h"
/*
 * [EN] Ported from ESP_Calibration v1.138 on the owner's order: a day file now
 * stores CRC-protected full/delta records instead of CSV text. The text form
 * (CSV rows, the day list, the download and the panel) is rebuilt from the
 * records, so nothing outside this file had to change. One day's last state is
 * cached so an append does not replay the whole day each time.
 */
static uint32_t UINT32_T__G__LogDayCode = 0xFFFFFFFFu;
static uint16_t UINT16_T__G__LogRowsToday = 0u;
static bool     BOOL__G__LogDayFull = false;
static uint16_t UINT16_T__G__LogReclaimed = 0u;
static bool     BOOL__G__LogBootRowPending = true;
/*
 * [EN] 0 = the last flash write was verified. Anything else = failed writes
 * since the last good one. A refused write must be reported, not swallowed.
 */
static uint8_t  UINT8_T__G__LogWriteFault = 0u;
/*
 * [EN] Rows the RAM ring had to throw away because a newer one arrived while the
 * flash was still refusing. Counted and shown, never silently forgotten.
 */
static uint16_t UINT16_T__G__LogDroppedRows = 0u;
/*
 * [EN] the day-full marker is written once per day.
 */
static bool     BOOL__G__LogMarkerDone = false;
/*
 * [EN] The active day file has its header and a repaired tail. It is separate
 * from the day code: the calendar day changes even when flash refuses.
 */
static bool     BOOL__G__LogDayFileReady = false;
static bool     BOOL__G__LogHasPrev = false;
static bool     BOOL__G__LogInputHigh = false;
static bool     BOOL__G__LogRestoredPrev = false;
static uint8_t  UINT8_T__G__LogPrevMains = 0u;
static uint8_t  UINT8_T__G__LogPrevFl = 0u;
static uint32_t UINT32_T__G__LogPrevDead = 0u;
static uint32_t UINT32_T__G__LogPrevV24 = 0u;
static uint8_t  UINT8_T__G__LogPrevChg1 = 0u;
static uint8_t  UINT8_T__G__LogPrevChg2 = 0u;
#define SIMPLE_LOG_CHARGE_STABLE_MS 10000u
struct SimpleLogChargeCandidate
{
    uint32_t sinceMs;
    uint32_t lastMs;
    uint8_t state;
    bool active;
};
static SimpleLogChargeCandidate SIMPLE_LOG__G__ChargeCandidate[2] = {};
static uint8_t  UINT8_T__G__LogPrevFlags2 = 0u;
static uint8_t  UINT8_T__G__LogPrevBand = 0u;
static uint32_t UINT32_T__G__LogPrevFault = 0u;
static uint8_t  UINT8_T__G__LogPrevNote = 0u;
static uint16_t UINT16_T__G__LogPendingMask = 0u;
static uint8_t  UINT8_T__G__LogPendingNote = 0u;
static bool     BOOL__G__LogMainsQueuedValid = false;
static uint32_t UINT32_T__G__LogMainsQueuedMs = 0u;
static uint32_t UINT32_T__G__LogLastRowMs = 0u;
static bool     BOOL__G__LogLastRowValid = false;
static bool     BOOL__G__LogLinkDown = false;
static uint32_t UINT32_T__G__LogSessionStartMs = 0u;
static uint32_t UINT32_T__G__LogLastStepMs = 0u;
static bool     BOOL__G__LogLastStepValid = false;
/*
 * [EN] The list is read from the DIRECTORY, not from a remembered index. The
 * scan cache only saves flash reads inside one page refresh.
 */
static uint32_t UINT32_T__G__LogIndexDay[SIMPLE_LOG_MAX_DAYS + 2u];
static uint8_t  UINT8_T__G__LogIndexCount = 0u;
static uint32_t UINT32_T__G__LogLastScanMs = 0u;
static bool     BOOL__G__LogScanValid = false;
/*
 * [EN] A firmware update was seen at this boot, so the row must be written no
 * matter what.
 */
static bool     BOOL__G__LogUpdatePending = false;
/*
 * [EN] One-shot: the next row ignores the day cap too.
 */
static bool     BOOL__A__LogForceRow = false;
static char     CHAR__G__LogRamRow[SIMPLE_LOG_RAM_ROWS][SIMPLE_LOG_RAM_ROW_MAX];
static char     CHAR__G__LogLostText[8];
static uint8_t  UINT8_T__G__LogRamHead = 0u;
static uint8_t  UINT8_T__G__LogRamCount = 0u;
static bool     BOOL__G__LogDrainWait = false;
static uint32_t UINT32_T__G__LogLastDrainMs = 0u;
#define SIMPLE_LOG_CHG_BOOT    0x0001u
#define SIMPLE_LOG_CHG_MAINS   0x0002u
#define SIMPLE_LOG_CHG_CHG1    0x0004u
#define SIMPLE_LOG_CHG_CHG2    0x0008u
#define SIMPLE_LOG_CHG_FAULT   0x0010u
#define SIMPLE_LOG_CHG_FLAGS   0x0020u
#define SIMPLE_LOG_CHG_BAND    0x0040u
#define SIMPLE_LOG_CHG_LINK    0x0080u
#define SIMPLE_LOG_CHG_MODE    0x0100u
#define SIMPLE_LOG_CHG_DEAD    0x0200u
#define SIMPLE_LOG_CHG_UPDATE  0x1000u
#define SIMPLE_LOG_CHG_VSTEP   0x0400u
#define SIMPLE_LOG_CHG_INPUT_HIGH 0x0800u
#define SIMPLE_LOG_CHG_INPUT_CLEAR 0x2000u
#define SIMPLE_LOG_NOTE_NONE      0u
#define SIMPLE_LOG_NOTE_LOW_STOP  1u
#define SIMPLE_LOG_NOTE_LINK_LOST 2u
#define SIMPLE_LOG_NOTE_LINK_BACK 3u
#define SIMPLE_LOG_NOTE_DAY_FULL  4u
#define SIMPLE_LOG_NOTE_HEARTBEAT  5u
#define SIMPLE_LOG_NOTE_MANUAL     6u
#define SIMPLE_LOG_NOTE_DAY_START  7u
#define SIMPLE_LOG_NOTE_CLOCK_GAP  8u
#define SIMPLE_LOG_CLOCK_GAP_ROW "0,0,0,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0\n"
static bool BOOL__G__LogClockGap = false;
static bool BOOL__G__LogClockGapStored = false;
static bool BOOL__G__LogClockGapEmitted = false;
static bool BOOL__G__LogClockRetryArmed = false;
static uint32_t UINT32_T__G__LogClockRetryMs = 0u;
#define SIMPLE_LOG_PATH_MAX       24u
static bool BOOL__G__LogCodecCached = false;
static char CHAR__G__LogCodecPath[SIMPLE_LOG_PATH_MAX];
static uint32_t UINT32_T__G__LogCodecSize = 0u;
static SimpleLogCodec::State SIMPLE_LOG_CODEC_WRITE_STATE;
static uint32_t func__SimpleLog_DateCode(uint32_t uint32_t__days)
{
    uint32_t uint32_t__z;
    uint32_t uint32_t__era;
    uint32_t uint32_t__doe;
    uint32_t uint32_t__yoe;
    uint32_t uint32_t__doy;
    uint32_t uint32_t__mp;
    uint32_t uint32_t__year;
    uint32_t uint32_t__month;
    uint32_t uint32_t__day;
    uint32_t__z = uint32_t__days + 719468u;
    uint32_t__era = uint32_t__z / 146097u;
    uint32_t__doe = uint32_t__z - (uint32_t__era * 146097u);
    uint32_t__yoe = (uint32_t__doe - (uint32_t__doe / 1460u) +
                     (uint32_t__doe / 36524u) - (uint32_t__doe / 146096u)) / 365u;
    uint32_t__year = uint32_t__yoe + (uint32_t__era * 400u);
    uint32_t__doy = uint32_t__doe - ((365u * uint32_t__yoe) +
                                     (uint32_t__yoe / 4u) - (uint32_t__yoe / 100u));
    uint32_t__mp = ((5u * uint32_t__doy) + 2u) / 153u;
    uint32_t__day = uint32_t__doy - (((153u * uint32_t__mp) + 2u) / 5u) + 1u;
    uint32_t__month = (uint32_t__mp < 10u) ? (uint32_t__mp + 3u) : (uint32_t__mp - 9u);
    if (uint32_t__month <= 2u)
    {
        uint32_t__year = uint32_t__year + 1u;
    }
    if ((uint32_t__year > 9999u) || (uint32_t__month > 12u) || (uint32_t__day > 31u))
    {
        return 0u;
    }
    return (uint32_t__year * 10000u) + (uint32_t__month * 100u) + uint32_t__day;
}
static uint32_t func__SimpleLog_TodayCode(void)
{
    uint32_t uint32_t__nowSec;
    int32_t int32_t__local;
    uint32_t__nowSec = func__Simple_NowSec();
    if (uint32_t__nowSec < SIMPLE_TIME_VALID_MIN)
    {
        return 0u;
    }
    int32_t__local = (int32_t)uint32_t__nowSec + INT32_T__G__LogTzSec;
    if (int32_t__local < 0)
    {
        return 0u;
    }
    return func__SimpleLog_DateCode((uint32_t)(int32_t__local / 86400));
}
static void func__SimpleLog_PathOf(char *char__ptr_path, uint32_t uint32_t__dayCode)
{
    (void)snprintf(char__ptr_path, SIMPLE_LOG_PATH_MAX, "%s%08lu.csv",
                   SIMPLE_LOG_FILE_PREFIX, (unsigned long)uint32_t__dayCode);
}
static bool func__SimpleLog_ToRootPath(const char *char__ptr_entry,
                                       char *char__ptr_outPath,
                                       size_t size_t__outSize)
{
    int int__n;
    if ((char__ptr_outPath == NULL) || (size_t__outSize < 3u))
    {
        return false;
    }
    char__ptr_outPath[0] = '\0';
    if ((char__ptr_entry == NULL) || (char__ptr_entry[0] == '\0'))
    {
        return false;
    }
    if (char__ptr_entry[0] == '/')
    {
        if (char__ptr_entry[1] == '\0')
        {
            return false;
        }
        int__n = snprintf(char__ptr_outPath, size_t__outSize, "%s", char__ptr_entry);
    }
    else
    {
        int__n = snprintf(char__ptr_outPath, size_t__outSize, "/%s", char__ptr_entry);
    }
    if ((int__n <= 1) || ((size_t)int__n >= size_t__outSize))
    {
        char__ptr_outPath[0] = '\0';
        return false;
    }
    return true;
}
/**
 * @brief  [EN] Day code out of a canonical "/evt-YYYYMMDD.csv" root path.
* @param const char *char__ptr_path canonical "/..." path / «/»
* @param uint32_t *uint32_t__ptr_day output /
* @return bool it is a day file /
 */
static bool func__SimpleLog_DayFromName(const char *char__ptr_path,
                                        uint32_t *uint32_t__ptr_day)
{
    const char *char__ptr_prefix = SIMPLE_LOG_FILE_PREFIX;
    uint8_t uint8_t__idx = 0u;
    uint8_t uint8_t__digits = 0u;
    uint32_t uint32_t__day = 0u;
    if ((char__ptr_path == NULL) || (uint32_t__ptr_day == NULL))
    {
        return false;
    }
    while ((char__ptr_prefix[uint8_t__idx] != '\0') &&
           (char__ptr_path[uint8_t__idx] == char__ptr_prefix[uint8_t__idx]))
    {
        uint8_t__idx++;
    }
    if (char__ptr_prefix[uint8_t__idx] != '\0')
    {
        return false;
    }
    while ((uint8_t__digits < 8u) &&
           (char__ptr_path[uint8_t__idx] >= '0') &&
           (char__ptr_path[uint8_t__idx] <= '9'))
    {
        uint32_t__day = (uint32_t__day * 10u) +
                        (uint32_t)(char__ptr_path[uint8_t__idx] - '0');
        uint8_t__digits++;
        uint8_t__idx++;
    }
    if (uint8_t__digits != 8u)
    {
        return false;
    }
    if ((char__ptr_path[uint8_t__idx] != '.') ||
        (char__ptr_path[uint8_t__idx + 1u] != 'c') ||
        (char__ptr_path[uint8_t__idx + 2u] != 's') ||
        (char__ptr_path[uint8_t__idx + 3u] != 'v') ||
        (char__ptr_path[uint8_t__idx + 4u] != '\0'))
    {
        return false;
    }
    *uint32_t__ptr_day = uint32_t__day;
    return true;
}
static void func__SimpleLog_RecordDayEntry(const char *char__ptr_name)
{
    uint32_t uint32_t__day = 0u;
    uint8_t uint8_t__slot;
    if (func__SimpleLog_DayFromName(char__ptr_name, &uint32_t__day) == false)
    {
        return;
    }
    for (uint8_t__slot = 0u; uint8_t__slot < UINT8_T__G__LogIndexCount; uint8_t__slot++)
    {
        if (UINT32_T__G__LogIndexDay[uint8_t__slot] == uint32_t__day)
        {
            return;
        }
    }
    if (UINT8_T__G__LogIndexCount >= (SIMPLE_LOG_MAX_DAYS + 2u))
    {
        return;
    }
    uint8_t__slot = UINT8_T__G__LogIndexCount;
    while ((uint8_t__slot > 0u) &&
           (UINT32_T__G__LogIndexDay[uint8_t__slot - 1u] > uint32_t__day))
    {
        UINT32_T__G__LogIndexDay[uint8_t__slot] =
            UINT32_T__G__LogIndexDay[uint8_t__slot - 1u];
        uint8_t__slot--;
    }
    UINT32_T__G__LogIndexDay[uint8_t__slot] = uint32_t__day;
    UINT8_T__G__LogIndexCount++;
}
/**
 * @brief  [EN] Fill the day cache from the DIRECTORY, oldest first. Two slots
 *              more than the retention keeps are read, so the trim below always
 *              sees the oldest day. A page that asks again inside the cache
 *              window gets the cache without touching the flash.
* @param bool bool__force true = read the flash now / =
* @return uint8_t days found /
 */
static uint8_t func__SimpleLog_ScanDays(bool bool__force)
{
    if (BOOL__G__FsOk == false)
    {
        UINT8_T__G__LogIndexCount = 0u;
        BOOL__G__LogScanValid = false;
        return 0u;
    }
    if ((bool__force == false) && (BOOL__G__LogScanValid != false) &&
        ((uint32_t)((uint32_t)millis() - UINT32_T__G__LogLastScanMs) < SIMPLE_LOG_SCAN_MIN_MS))
    {
        return UINT8_T__G__LogIndexCount;
    }
    UINT32_T__G__LogLastScanMs = (uint32_t)millis();
    BOOL__G__LogScanValid = true;
    UINT8_T__G__LogIndexCount = 0u;
#if defined(ESP32)
    {
        File file__root = LittleFS.open("/", "r");
        if (file__root)
        {
            File file__entry = file__root.openNextFile();
            while (file__entry)
            {
                char char__rootPath[40];
                if (func__SimpleLog_ToRootPath(file__entry.name(),
                                               char__rootPath,
                                               sizeof(char__rootPath)) != false)
                {
                    func__SimpleLog_RecordDayEntry(char__rootPath);
                }
                file__entry.close();
                if (UINT8_T__G__LogIndexCount >= (SIMPLE_LOG_MAX_DAYS + 2u))
                {
                    break;
                }
                file__entry = file__root.openNextFile();
            }
            file__root.close();
        }
    }
#else
    {
        Dir dir__root = LittleFS.openDir("/");
        while (dir__root.next())
        {
            char char__rootPath[40];
            String string__entry = dir__root.fileName();
            if (func__SimpleLog_ToRootPath(string__entry.c_str(),
                                           char__rootPath,
                                           sizeof(char__rootPath)) != false)
            {
                func__SimpleLog_RecordDayEntry(char__rootPath);
            }
            if (UINT8_T__G__LogIndexCount >= (SIMPLE_LOG_MAX_DAYS + 2u))
            {
                break;
            }
        }
    }
#endif
    return UINT8_T__G__LogIndexCount;
}
/*
 * [EN] Write one text piece and report whether every byte landed: File::print
 * already returns the count it really wrote, so a full flash is visible.
 */
static bool func__SimpleLog_FileText(File &file__target, const char *char__text)
{
    size_t size_t__want;
    size_t size_t__got;
    if (char__text == NULL)
    {
        return false;
    }
    size_t__want = strlen(char__text);
    if (size_t__want == 0u)
    {
        return true;
    }
    size_t__got = file__target.print(char__text);
    return (size_t__got == size_t__want);
}
/*
 * [EN] Remember the failure (saturating, so a flash that stays full cannot
 * wrap the counter back to "healthy").
 */
static void func__SimpleLog_FaultRaise(void)
{
    if (UINT8_T__G__LogWriteFault < 0xFFu)
    {
        UINT8_T__G__LogWriteFault++;
    }
}
/* ==================== / firmware stamp ==================== */
/**
 * @brief  [EN] Which firmware version is remembered in the clock file? 0 means
 *              "nothing remembered yet" (a fresh flash), never "an update".
* @return uint32_t stored version /
 */
static uint32_t func__SimpleLog_FwStampRead(void)
{
    String string__content;
    int32_t int32_t__pos;
    int32_t int32_t__end;
    int32_t int32_t__comma;
    if ((BOOL__G__FsOk == false) || (LittleFS.exists(SIMPLE_TIME_FILE) == false))
    {
        return 0u;
    }
    {
        File file__read = LittleFS.open(SIMPLE_TIME_FILE, "r");
        if (!file__read)
        {
            return 0u;
        }
        string__content = file__read.readString();
        file__read.close();
    }
    int32_t__pos = string__content.indexOf("\"fw\":");
    if (int32_t__pos < 0)
    {
        return 0u;
    }
    int32_t__pos += 5;
    int32_t__end = string__content.indexOf("}", int32_t__pos);
    int32_t__comma = string__content.indexOf(",", int32_t__pos);
    if ((int32_t__comma > int32_t__pos) &&
        ((int32_t__end < 0) || (int32_t__comma < int32_t__end)))
    {
        int32_t__end = int32_t__comma;
    }
    if (int32_t__end <= int32_t__pos)
    {
        return 0u;
    }
    {
        String string__value = string__content.substring(int32_t__pos, int32_t__end);
        string__value.trim();
        if (string__value.length() == 0u)
        {
            return 0u;
        }
        return (uint32_t)string__value.toInt();
    }
}
/* ==================== Firmware stamp replacement ==================== */
/**
 * @brief Persist the firmware stamp through the shared atomic clock writer.
 * @param uint32_t__version Running firmware version; clock and board pair stay intact.
 */
static void func__SimpleLog_FwStampWrite(uint32_t uint32_t__version)
{
    UINT32_T__G__TimeFwVersion = uint32_t__version;
    if (!func__Simple_TimeStore()) func__SimpleLog_FaultRaise();
}
/**
 * @brief  [EN] Is this boot the first one of a new firmware? The remembered
 *              version is compared with the running one; "nothing remembered"
 *              is a fresh flash and is not an update. Either way the stamp is
 *              brought up to date.
* @return None /
 */
static void func__SimpleLog_FwCheck(void)
{
    uint32_t uint32_t__stored;
    uint32_t__stored = func__SimpleLog_FwStampRead();
    if ((uint32_t__stored != 0u) &&
        (uint32_t__stored != (uint32_t)SIMPLE_ESP_FW_VERSION))
    {
        BOOL__G__LogUpdatePending = true;
    }
    if (uint32_t__stored != (uint32_t)SIMPLE_ESP_FW_VERSION)
    {
        func__SimpleLog_FwStampWrite((uint32_t)SIMPLE_ESP_FW_VERSION);
    }
}
static uint32_t func__SimpleLog_DayBytes(uint32_t uint32_t__dayCode)
{
    char char__ptr_path[SIMPLE_LOG_PATH_MAX];
    uint32_t uint32_t__bytes = 0u;
    func__SimpleLog_PathOf(char__ptr_path, uint32_t__dayCode);
    File file__day = LittleFS.open(char__ptr_path, "r");
    if (!file__day)
    {
        return 0u;
    }
    uint32_t__bytes = (uint32_t)file__day.size();
    file__day.close();
    return uint32_t__bytes;
}
/* Payload ceiling; shared admission independently checks actual flash allocation. */
static size_t func__SimpleLog_BudgetBytes(void)
{
    return SIMPLE_LOG_TOTAL_BUDGET_BYTES;
}
/* ==================== Calendar retention ==================== */
/** @brief Test whether a day precedes the verified local 30-day window, including today. */
static bool func__SimpleLog_DayExpired(uint32_t uint32_t__dayCode)
{
    if (uint32_t__dayCode == 0u || !func__Simple_TimeBootReady()) return false;
    int64_t int64_t__local = (int64_t)func__Simple_NowSec() + INT32_T__G__LogTzSec;
    if (int64_t__local < 0) return false;
    uint32_t uint32_t__today = (uint32_t)(int64_t__local / 86400);
    if (uint32_t__today < SIMPLE_LOG_MAX_DAYS - 1u) return false;
    uint32_t uint32_t__first = func__SimpleLog_DateCode(uint32_t__today - (SIMPLE_LOG_MAX_DAYS - 1u));
    return uint32_t__dayCode < uint32_t__first;
}
/* ==================== Retained day files ==================== */
/** @brief Remove expired days first, then enforce file-count and shared payload limits. */
static void func__SimpleLog_TrimDays(void)
{
    char char__ptr_path[SIMPLE_LOG_PATH_MAX];
    uint8_t uint8_t__slot;
    uint8_t uint8_t__expired = 0u;
    while (uint8_t__expired < UINT8_T__G__LogIndexCount)
    {
        if (!func__SimpleLog_DayExpired(UINT32_T__G__LogIndexDay[uint8_t__expired]))
        {
            uint8_t__expired++;
            continue;
        }
        func__SimpleLog_PathOf(char__ptr_path, UINT32_T__G__LogIndexDay[uint8_t__expired]);
        if (!LittleFS.remove(char__ptr_path)) { func__SimpleLog_FaultRaise(); break; }
        for (uint8_t__slot = (uint8_t)(uint8_t__expired + 1u); uint8_t__slot < UINT8_T__G__LogIndexCount; uint8_t__slot++)
            UINT32_T__G__LogIndexDay[uint8_t__slot - 1u] = UINT32_T__G__LogIndexDay[uint8_t__slot];
        UINT8_T__G__LogIndexCount--;
    }
    while (UINT8_T__G__LogIndexCount > SIMPLE_LOG_MAX_DAYS)
    {
        func__SimpleLog_PathOf(char__ptr_path, UINT32_T__G__LogIndexDay[0]);
        if (!LittleFS.remove(char__ptr_path)) { func__SimpleLog_FaultRaise(); break; }
        for (uint8_t__slot = 1u; uint8_t__slot < UINT8_T__G__LogIndexCount; uint8_t__slot++)
        {
            UINT32_T__G__LogIndexDay[uint8_t__slot - 1u] =
                UINT32_T__G__LogIndexDay[uint8_t__slot];
        }
        UINT8_T__G__LogIndexCount--;
    }
    while (UINT8_T__G__LogIndexCount > 1u)
    {
        uint32_t uint32_t__bytes = 0u;
        for (uint8_t__slot = 0u; uint8_t__slot < UINT8_T__G__LogIndexCount; uint8_t__slot++)
        {
            uint32_t__bytes += func__SimpleLog_DayBytes(UINT32_T__G__LogIndexDay[uint8_t__slot]);
        }
        if (uint32_t__bytes <= (uint32_t)func__SimpleLog_BudgetBytes())
        {
            break;
        }
        func__SimpleLog_PathOf(char__ptr_path, UINT32_T__G__LogIndexDay[0]);
        if (!LittleFS.remove(char__ptr_path)) { func__SimpleLog_FaultRaise(); break; }
        for (uint8_t__slot = 1u; uint8_t__slot < UINT8_T__G__LogIndexCount; uint8_t__slot++)
        {
            UINT32_T__G__LogIndexDay[uint8_t__slot - 1u] =
                UINT32_T__G__LogIndexDay[uint8_t__slot];
        }
        UINT8_T__G__LogIndexCount--;
    }
    BOOL__G__LogScanValid = false;   /* the folder changed: the next read re-scans */
}
/* [EN] Room left on the file system, in bytes. */
static uint32_t func__SimpleLog_FreeBytes(void)
{
    uint32_t uint32_t__total = 0u;
    uint32_t uint32_t__used = 0u;
    if (BOOL__G__FsOk == false)
    {
        return 0u;
    }
#if defined(ESP32)
    uint32_t__total = (uint32_t)LittleFS.totalBytes();
    uint32_t__used = (uint32_t)LittleFS.usedBytes();
#else
    FSInfo fsInfo__stat;
    if (!LittleFS.info(fsInfo__stat))
    {
        return 0u;
    }
    uint32_t__total = (uint32_t)fsInfo__stat.totalBytes;
    uint32_t__used = (uint32_t)fsInfo__stat.usedBytes;
#endif
    if (uint32_t__total > SIMPLE_STORAGE_TOTAL_BYTES) uint32_t__total = SIMPLE_STORAGE_TOTAL_BYTES;
    return (uint32_t__used < uint32_t__total) ? (uint32_t__total - uint32_t__used) : 0u;
}
/*
 * [EN] Delete the oldest day other than the explicitly protected writer's day.
 * A sole older day may be reclaimed before creating today's file
 * instead of the whole logging stopping (owner order 2026-11-04).
 */
static bool func__SimpleLog_ReclaimOldest(uint32_t uint32_t__keepDay)
{
    char char__ptr_path[SIMPLE_LOG_PATH_MAX];
    uint8_t uint8_t__slot;
    uint8_t uint8_t__victim = 0xFFu;
    if (BOOL__G__FsOk == false)
    {
        return false;
    }
    if ((UINT8_T__G__LogIndexCount == 0u) || (BOOL__G__LogScanValid == false))
    {
        (void)func__SimpleLog_ScanDays(true);
    }
    if (UINT8_T__G__LogIndexCount == 0u) return false;
    for (uint8_t__slot = 0u; uint8_t__slot < UINT8_T__G__LogIndexCount; uint8_t__slot++)
    {
        if (UINT32_T__G__LogIndexDay[uint8_t__slot] != uint32_t__keepDay)
        {
            uint8_t__victim = uint8_t__slot;   /* the cache is oldest first */
            break;
        }
    }
    if (uint8_t__victim == 0xFFu)
    {
        return false;
    }
    func__SimpleLog_PathOf(char__ptr_path, UINT32_T__G__LogIndexDay[uint8_t__victim]);
    if (LittleFS.remove(char__ptr_path) == false)
    {
        return false;
    }
    for (uint8_t__slot = (uint8_t)(uint8_t__victim + 1u);
         uint8_t__slot < UINT8_T__G__LogIndexCount;
         uint8_t__slot++)
    {
        UINT32_T__G__LogIndexDay[uint8_t__slot - 1u] = UINT32_T__G__LogIndexDay[uint8_t__slot];
    }
    UINT8_T__G__LogIndexCount--;
    if (UINT16_T__G__LogReclaimed < 0xFFFFu)
    {
        UINT16_T__G__LogReclaimed++;
    }
    BOOL__G__LogScanValid = false;
    return true;
}
/* [EN] Free days until the reserve is back.  Bounded, so one tick never turns
 * into a long flash session. */
static uint8_t func__SimpleLog_ReclaimForRoom(uint32_t uint32_t__keepDay)
{
    uint8_t uint8_t__freed = 0u;
    while ((uint8_t__freed < (uint8_t)SIMPLE_LOG_RECLAIM_MAX_PER_CALL) &&
           (func__SimpleLog_FreeBytes() < (uint32_t)SIMPLE_LOG_RESERVE_BYTES) &&
           (func__SimpleLog_ReclaimOldest(uint32_t__keepDay) != false))
    {
        uint8_t__freed++;
    }
    return uint8_t__freed;
}
/* ==================== Shared 64 KiB storage policy ==================== */
/** @brief Return a committed file length, UINT32_MAX on unreadable existing files. */
static uint32_t func__Simple_StorageFileBytes(const char *char__ptr_path)
{
    if (!LittleFS.exists(char__ptr_path)) return 0u;
    File file__read = LittleFS.open(char__ptr_path, "r");
    if (!file__read) return UINT32_MAX;
    uint32_t uint32_t__size = (uint32_t)file__read.size();
    file__read.close();
    return uint32_t__size;
}
/** @brief Enforce per-class committed payload ceilings, excluding the replaced file. */
static bool func__Simple_StorageQuota(const char *char__ptr_path, size_t size_t__length)
{
    const char *char__paths[] = {SIMPLE_USERS_FILE, SIMPLE_WIFI_FILE, SIMPLE_PARAMS_FILE,
        SIMPLE_TIME_FILE, SIMPLE_THEME_FILE, SIMPLE_TIME_GAP_FILE, SIMPLE_PACK_REVIEW_FILE, SIMPLE_WORK_PERIOD_FILE, SIMPLE_CHARGE_HISTORY_FILE,
        SIMPLE_DIAG_FILE, SIMPLE_CHARTS_FILE, SIMPLE_CHART_JOURNAL_FILE};
    uint8_t uint8_t__first = 0u, uint8_t__last = 8u;
    uint32_t uint32_t__limit = SIMPLE_STORAGE_SETTINGS_BYTES;
    if (!strcmp(char__ptr_path, SIMPLE_CHARGE_HISTORY_FILE) || !strcmp(char__ptr_path, SIMPLE_DIAG_FILE))
    { uint8_t__first = 8u; uint8_t__last = 10u; uint32_t__limit = SIMPLE_STORAGE_HISTORY_BYTES; }
    else if (!strcmp(char__ptr_path, SIMPLE_CHARTS_FILE) || !strcmp(char__ptr_path, SIMPLE_CHART_JOURNAL_FILE))
    { uint8_t__first = 10u; uint8_t__last = 12u; uint32_t__limit = SIMPLE_STORAGE_CHART_BYTES; }
    if (size_t__length > uint32_t__limit) return false;
    for (uint8_t uint8_t__i = uint8_t__first; uint8_t__i < uint8_t__last; uint8_t__i++)
    {
        if (!strcmp(char__ptr_path, char__paths[uint8_t__i])) continue;
        uint32_t uint32_t__size = func__Simple_StorageFileBytes(char__paths[uint8_t__i]);
        if (uint32_t__size > uint32_t__limit - size_t__length) return false;
        size_t__length += uint32_t__size;
    }
    return true;
}
/** @brief Reclaim oldest days before any writer; reserve covers staging plus one COW block. */
static bool func__Simple_StorageRoom(size_t size_t__bytes, uint32_t uint32_t__keepDay)
{
    if (!BOOL__G__FsOk || size_t__bytes > SIMPLE_STORAGE_TOTAL_BYTES) return false;
    uint32_t uint32_t__block = 4096u;
#if !defined(ESP32)
    FSInfo fsInfo__stat;
    if (!LittleFS.info(fsInfo__stat)) return false;
    if (fsInfo__stat.blockSize > 0u) uint32_t__block = (uint32_t)fsInfo__stat.blockSize;
#endif
    if (uint32_t__block > SIMPLE_STORAGE_TOTAL_BYTES) return false;
    uint32_t uint32_t__need = (uint32_t)((size_t__bytes + uint32_t__block - 1u) / uint32_t__block) * uint32_t__block + uint32_t__block;
    if (uint32_t__need < SIMPLE_LOG_RESERVE_BYTES) uint32_t__need = SIMPLE_LOG_RESERVE_BYTES;
    for (uint8_t uint8_t__i = 0u; uint8_t__i < SIMPLE_LOG_RECLAIM_MAX_PER_CALL; uint8_t__i++)
    {
        if (func__SimpleLog_FreeBytes() >= uint32_t__need) return true;
        if (!func__SimpleLog_ReclaimOldest(uint32_t__keepDay)) break;
        yield();
    }
    if (func__SimpleLog_FreeBytes() >= uint32_t__need) return true;
    func__SimpleLog_FaultRaise();
    return false;
}
/** @brief Verify closed staged bytes before replacing a snapshot; never truncate committed data. */
static bool func__Simple_StorageCommit(const char *char__ptr_path, const uint8_t *uint8_t__ptr_data,
    size_t size_t__length, bool bool__text)
{
    if (!BOOL__G__FsOk || !uint8_t__ptr_data || !size_t__length) return false;
    if (!func__Simple_StorageQuota(char__ptr_path, size_t__length))
    { func__SimpleLog_FaultRaise(); return false; }
    String string__temp = String(char__ptr_path) + ".tmp";
    if (LittleFS.exists(string__temp.c_str()) && !LittleFS.remove(string__temp.c_str()))
    { func__SimpleLog_FaultRaise(); return false; }
    if (!func__Simple_StorageRoom(size_t__length, UINT32_T__G__LogDayCode)) return false;
    File file__out = LittleFS.open(string__temp.c_str(), "w");
    if (!file__out) { func__SimpleLog_FaultRaise(); return false; }
    size_t size_t__written = bool__text ? file__out.print((const char *)uint8_t__ptr_data)
        : file__out.write(uint8_t__ptr_data, size_t__length);
    bool bool__ok = size_t__written == size_t__length;
    file__out.close();
    if (bool__ok)
    {
        File file__check = LittleFS.open(string__temp.c_str(), "r");
        bool__ok = file__check && file__check.size() == size_t__length;
        for (size_t size_t__i = 0u; bool__ok && size_t__i < size_t__length; size_t__i++)
        {
            if (size_t__i % 64u == 0u) yield();
            bool__ok = file__check.read() == uint8_t__ptr_data[size_t__i];
        }
        file__check.close();
    }
    if (bool__ok) bool__ok = LittleFS.rename(string__temp.c_str(), char__ptr_path);
    if (!bool__ok) { (void)LittleFS.remove(string__temp.c_str()); func__SimpleLog_FaultRaise(); }
    return bool__ok;
}
/** @brief Commit a complete JSON string through shared quota, reclaim and read-back checks. */
static bool func__Simple_StorageWrite(const char *char__ptr_path, const String &string__data)
{
    return func__Simple_StorageCommit(char__ptr_path, (const uint8_t *)string__data.c_str(), string__data.length(), true);
}
/** @brief Detect failed String allocations while assembling bounded JSON snapshots. */
static bool func__Simple_StorageTextAppend(String &string__data, const String &string__part)
{
    size_t size_t__old = string__data.length(), size_t__part = string__part.length();
    if (!size_t__part || size_t__old > SIMPLE_STORAGE_HISTORY_BYTES ||
        size_t__part > SIMPLE_STORAGE_HISTORY_BYTES - size_t__old) return false;
    string__data += string__part;
    return string__data.length() == size_t__old + size_t__part;
}
static uint16_t func__SimpleLog_CountRows(const char *char__ptr_path)
{
    uint16_t uint16_t__rows = 0u;
    File file__day = LittleFS.open(char__ptr_path, "r");
    if (!file__day)
    {
        return 0u;
    }
    {
        SimpleLogCodec::State codec;
        const int int__kind = SimpleLogCodec::begin(file__day, codec);
        if (int__kind != 0)
        {
            if (int__kind == 1)
            {
                while (SimpleLogCodec::next(file__day, codec))
                {
                    if ((codec.value[3] != SIMPLE_LOG_NOTE_DAY_START) && (uint16_t__rows < 0xFFFFu))
                    {
                        uint16_t__rows++;
                    }
                }
            }
            if (int__kind < 0)
            {
                func__SimpleLog_FaultRaise();
            }
            file__day.close();
            return uint16_t__rows;
        }
    }
    (void)file__day.seek(0u);
    while (file__day.available())
    {
        String string__line = file__day.readStringUntil('\n');
        if ((string__line.length() > 0u) && (string__line[0] != '#'))
        {
            uint16_t__rows++;
        }
    }
    file__day.close();
    return uint16_t__rows;
}
/*
 * [EN] A power cut in the middle of a row leaves no closing newline, so the next
 * append would glue a good row onto a broken one and make BOTH unreadable.
 */
static bool func__SimpleLog_RepairTail(const char *char__ptr_path)
{
    bool bool__needsNewline = false;
    {
        /* [EN] Binary day: drop only the suffix after the last complete record. */
        File file__day = LittleFS.open(char__ptr_path, "r");
        if (file__day)
        {
            SimpleLogCodec::State codec;
            const int int__kind = SimpleLogCodec::begin(file__day, codec);
            const uint32_t uint32_t__size = (uint32_t)file__day.size();
            if (int__kind == 1)
            {
                while (SimpleLogCodec::next(file__day, codec))
                {
                }
                if (codec.ioError)
                {
                    file__day.close();
                    func__SimpleLog_FaultRaise();
                    return false;
                }
                const uint32_t uint32_t__good = codec.lastEnd;
                file__day.close();
                if (codec.damaged || (uint32_t__good < uint32_t__size))
                {
                    File file__cut = LittleFS.open(char__ptr_path, "r+");
                    if (!file__cut)
                    {
                        func__SimpleLog_FaultRaise();
                        return false;
                    }
                    const bool bool__cut = file__cut.truncate(uint32_t__good);
                    file__cut.close();
                    if (bool__cut == false)
                    {
                        func__SimpleLog_FaultRaise();
                        return false;
                    }
                    BOOL__G__LogCodecCached = false;
                }
                return true;
            }
            if (int__kind == 2)
            {
                file__day.close();
                File file__cut = LittleFS.open(char__ptr_path, "r+");
                if (!file__cut)
                {
                    func__SimpleLog_FaultRaise();
                    return false;
                }
                const bool bool__cut = file__cut.truncate(0u);
                file__cut.close();
                BOOL__G__LogCodecCached = false;
                return bool__cut;
            }
            file__day.close();
        }
    }
    {
        File file__read = LittleFS.open(char__ptr_path, "r");
        if (file__read)
        {
            uint32_t uint32_t__size = (uint32_t)file__read.size();
            if (uint32_t__size > 0u)
            {
                if ((file__read.seek(uint32_t__size - 1u) == false) ||
                    (file__read.read() != '\n'))
                {
                    bool__needsNewline = true;
                }
            }
            file__read.close();
        }
    }
    if (bool__needsNewline == false)
    {
        return true;
    }
    {
        File file__append = LittleFS.open(char__ptr_path, "a");
        if (!file__append)
        {
            func__SimpleLog_FaultRaise();
            return false;
        }
        bool__needsNewline = func__SimpleLog_FileText(file__append, "\n");
        file__append.close();
    }
    if (bool__needsNewline == false)
    {
        func__SimpleLog_FaultRaise();
    }
    return bool__needsNewline;
}
/*
 * [EN] Make one day file usable: create it with the CSV header if it is new or
 * empty, otherwise repair a torn tail. It does NOT touch the active-day
 * counters, so the RAM drain can prepare an older day without resetting
 * today.
 */
static void func__SimpleLog_BuildRow(char *char__ptr_out, size_t size_t__outSize,
                                    uint16_t uint16_t__changeMask, uint8_t uint8_t__note);
static bool func__SimpleLog_AppendRow(uint32_t uint32_t__dayCode, const char *char__row);
static bool func__SimpleLog_PrepareDayFile(uint32_t uint32_t__dayCode)
{
    char char__ptr_path[SIMPLE_LOG_PATH_MAX];
    bool bool__ok = true;
    uint32_t uint32_t__size = 0u;
    if (BOOL__G__FsOk == false)
    {
        return false;
    }
    func__SimpleLog_PathOf(char__ptr_path, uint32_t__dayCode);
    if (!LittleFS.exists(char__ptr_path) &&
        !func__Simple_StorageRoom(SimpleLogCodec::HeaderSize, uint32_t__dayCode)) return false;
    /* Repair first: an interrupted header may become empty and must be rebuilt below. */
    if (LittleFS.exists(char__ptr_path) && !func__SimpleLog_RepairTail(char__ptr_path)) return false;
    {
        File file__day = LittleFS.open(char__ptr_path, "a");
        if (!file__day)
        {
            func__SimpleLog_FaultRaise();
            return false;
        }
        uint32_t__size = (uint32_t)file__day.size();
        if (uint32_t__size == 0u)
        {
            /* [EN] New day: versioned binary header, not the CSV legend. The
               legend is still served with every download and stays the public
               column list. */
            bool__ok = (file__day.write(SimpleLogCodec::header(),
                                        (size_t)SimpleLogCodec::HeaderSize) ==
                        (size_t)SimpleLogCodec::HeaderSize);
            BOOL__G__LogCodecCached = false;
            BOOL__G__LogScanValid = false;
        }
        file__day.close();
    }
    if (bool__ok == false)
    {
        func__SimpleLog_FaultRaise();
        return false;
    }
    /* A header-only current day needs one durable marker; retries cannot duplicate it. */
    if (bool__ok && uint32_t__dayCode == func__SimpleLog_TodayCode() &&
        func__Simple_TimeBootReady() &&
        func__Simple_StorageFileBytes(char__ptr_path) == SimpleLogCodec::HeaderSize)
    {
        char char__startRow[SIMPLE_LOG_RAM_ROW_MAX];
        func__SimpleLog_BuildRow(char__startRow, sizeof(char__startRow), 0u, SIMPLE_LOG_NOTE_DAY_START);
        bool__ok = func__SimpleLog_AppendRow(uint32_t__dayCode, char__startRow);
    }
    return bool__ok;
}
/*
 * [EN] Resolve the calendar day FIRST. A new day resets the cap counters even if
 * the flash then refuses the file; the row will fall back to RAM instead of
 * being blocked by yesterday's cap. With forcePrepare=false a failed prepare
 * is retried only after the drain cooldown, so Tick cannot hammer a full
 * flash every loop.
 */
static bool func__SimpleLog_ResolveDay(bool bool__forcePrepare)
{
    uint32_t uint32_t__today;
    bool bool__newDay;
    bool bool__ok;
    char char__ptr_path[SIMPLE_LOG_PATH_MAX];
    uint32_t__today = func__SimpleLog_TodayCode();
    bool__newDay = (uint32_t__today != UINT32_T__G__LogDayCode);
    if (bool__newDay != false)
    {
        UINT32_T__G__LogDayCode = uint32_t__today;
        UINT16_T__G__LogRowsToday = 0u;
        BOOL__G__LogDayFull = false;
        BOOL__G__LogMarkerDone = false;
        BOOL__G__LogDayFileReady = false;
        BOOL__G__LogScanValid = false;
    }
    if (BOOL__G__FsOk == false)
    {
        BOOL__G__LogDayFileReady = false;
        return false;
    }
    if ((BOOL__G__LogDayFileReady != false) && (bool__newDay == false))
    {
        return true;
    }
    if ((bool__newDay == false) && (bool__forcePrepare == false) &&
        (BOOL__G__LogDrainWait != false) &&
        ((uint32_t)((uint32_t)millis() - UINT32_T__G__LogLastDrainMs) < SIMPLE_LOG_DRAIN_RETRY_MS))
    {
        return false;
    }
    bool__ok = func__SimpleLog_PrepareDayFile(uint32_t__today);
    BOOL__G__LogDayFileReady = bool__ok;
    if (bool__ok == false)
    {
        BOOL__G__LogDrainWait = true;
        UINT32_T__G__LogLastDrainMs = (uint32_t)millis();
        return false;
    }
    /* Every successful preparation, including a retry, must finish day initialization. */
    {
        func__SimpleLog_PathOf(char__ptr_path, uint32_t__today);
        UINT16_T__G__LogRowsToday = func__SimpleLog_CountRows(char__ptr_path);
        BOOL__G__LogDayFull = (UINT16_T__G__LogRowsToday >= SIMPLE_LOG_MAX_ROWS_PER_DAY);
        BOOL__G__LogMarkerDone = BOOL__G__LogDayFull;
        (void)func__SimpleLog_ScanDays(true);
        func__SimpleLog_RecordDayEntry(char__ptr_path);
        func__SimpleLog_TrimDays();
    }
    return true;
}
/* Kept for callers/tests that used the old name: open/switch today's file. */
static bool func__SimpleLog_OpenDay(void)
{
    return func__SimpleLog_ResolveDay(true);
}
/*
 * [EN] A refused write is not a lost row: it goes to the RAM ring.
 */
static void func__SimpleLog_RamPush(const char *char__row)
{
    if (char__row == NULL)
    {
        return;
    }
    if (UINT8_T__G__LogRamCount >= SIMPLE_LOG_RAM_ROWS)
    {
        if (UINT16_T__G__LogDroppedRows < 0xFFFFu)
        {
            UINT16_T__G__LogDroppedRows++;
        }
    }
    (void)strncpy(CHAR__G__LogRamRow[UINT8_T__G__LogRamHead],
                  char__row,
                  SIMPLE_LOG_RAM_ROW_MAX - 1u);
    CHAR__G__LogRamRow[UINT8_T__G__LogRamHead][SIMPLE_LOG_RAM_ROW_MAX - 1u] = '\0';
    UINT8_T__G__LogRamHead = (uint8_t)((UINT8_T__G__LogRamHead + 1u) % SIMPLE_LOG_RAM_ROWS);
    if (UINT8_T__G__LogRamCount < SIMPLE_LOG_RAM_ROWS)
    {
        UINT8_T__G__LogRamCount++;
    }
}
/*
 * [EN] THE one append path: one verified row plus its newline into one day file.
 */
static bool func__SimpleLog_CodecAppend(const char *char__ptr_path, const char *char__row)
{
    uint32_t uint32_t__values[SimpleLogCodec::Fields];
    SimpleLogCodec::State codec;
    int int__kind = 2;
    uint32_t uint32_t__size = 0u;
    bool bool__ok = true;
    if (SimpleLogCodec::parse(char__row, uint32_t__values) == false)
    {
        func__SimpleLog_FaultRaise();
        return false;
    }
    {
        File file__in = LittleFS.open(char__ptr_path, "r");
        if (!file__in)
        {
            if (LittleFS.exists(char__ptr_path) != false)
            {
                func__SimpleLog_FaultRaise();
                return false;
            }
            int__kind = 2;
        }
        else
        {
            uint32_t__size = (uint32_t)file__in.size();
            if ((BOOL__G__LogCodecCached != false) &&
                (strcmp(char__ptr_path, CHAR__G__LogCodecPath) == 0) &&
                (uint32_t__size == UINT32_T__G__LogCodecSize))
            {
                int__kind = 1;
                codec = SIMPLE_LOG_CODEC_WRITE_STATE;
            }
            else
            {
                int__kind = SimpleLogCodec::begin(file__in, codec);
                if (int__kind == 1)
                {
                    while (SimpleLogCodec::next(file__in, codec))
                    {
                    }
                    if (codec.ioError)
                    {
                        file__in.close();
                        func__SimpleLog_FaultRaise();
                        return false;
                    }
                    if (codec.damaged)
                    {
                        /* [EN] Damaged middle: keep the good prefix, start a
                           fresh full row so the next reads stay exact. */
                        func__SimpleLog_FaultRaise();
                        codec.valid = false;
                    }
                }
            }
            file__in.close();
        }
    }
    if (int__kind < 0)
    {
        func__SimpleLog_FaultRaise();
        return false;
    }
    {
        File file__out = LittleFS.open(char__ptr_path, "a");
        if (!file__out)
        {
            func__SimpleLog_FaultRaise();
            return false;
        }
        if (int__kind == 0)
        {
            /* [EN] An older text day keeps text rows; it is not rewritten. */
            bool__ok = func__SimpleLog_FileText(file__out, char__row) &&
                       func__SimpleLog_FileText(file__out, "\n");
            file__out.close();
            if (bool__ok == false)
            {
                func__SimpleLog_FaultRaise();
            }
            return bool__ok;
        }
        if ((int__kind == 2) && (uint32_t__size > 0u))
        {
            bool__ok = file__out.truncate(0u);
        }
        if (bool__ok != false)
        {
            if (int__kind == 2)
            {
                bool__ok = (file__out.write(SimpleLogCodec::header(),
                                            (size_t)SimpleLogCodec::HeaderSize) ==
                            (size_t)SimpleLogCodec::HeaderSize);
                codec = SimpleLogCodec::State();
            }
            else if (uint32_t__size > codec.lastEnd)
            {
                /* [EN] A torn tail is cut before the new record, never glued. */
                bool__ok = file__out.truncate(codec.lastEnd);
            }
        }
        if (bool__ok != false)
        {
            uint8_t uint8_t__frame[SimpleLogCodec::MaxFrame];
            const size_t size_t__bytes = SimpleLogCodec::encode(codec, uint32_t__values, uint8_t__frame);
            bool__ok = (file__out.write(uint8_t__frame, size_t__bytes) == size_t__bytes);
            if (bool__ok != false)
            {
                const uint32_t uint32_t__stored = (uint32_t)file__out.size();
                codec.offset = uint32_t__stored;
                codec.lastEnd = uint32_t__stored;
                SIMPLE_LOG_CODEC_WRITE_STATE = codec;
                (void)snprintf(CHAR__G__LogCodecPath, sizeof(CHAR__G__LogCodecPath),
                               "%s", char__ptr_path);
                UINT32_T__G__LogCodecSize = uint32_t__stored;
                BOOL__G__LogCodecCached = true;
            }
        }
        file__out.close();
    }
    if (bool__ok == false)
    {
        BOOL__G__LogCodecCached = false;
        func__SimpleLog_FaultRaise();
    }
    return bool__ok;
}
/* ==================== Encoded suffix sizing ==================== */
/**
 * @brief Measure a freshly encoded suffix and optional incoming row without writing flash.
 * @param uint16_t__skip Number of oldest events to omit; day-start markers are retained.
 * @return true when the source decoded without damage or I/O failure.
 */
static bool func__SimpleLog_SuffixBytes(File &file__old, uint16_t uint16_t__skip,
                                       const uint32_t *uint32_t__incoming, uint32_t *uint32_t__bytes)
{
    SimpleLogCodec::State codec__old, codec__new;
    if (SimpleLogCodec::begin(file__old, codec__old) != 1) return false;
    uint32_t uint32_t__size = SimpleLogCodec::HeaderSize;
    uint16_t uint16_t__row = 0u;
    uint8_t uint8_t__frame[SimpleLogCodec::MaxFrame];
    while (SimpleLogCodec::next(file__old, codec__old))
    {
        if (codec__old.value[3] != SIMPLE_LOG_NOTE_DAY_START && uint16_t__row++ < uint16_t__skip) continue;
        uint32_t__size += (uint32_t)SimpleLogCodec::encode(codec__new, codec__old.value, uint8_t__frame);
    }
    if (codec__old.ioError || codec__old.damaged) return false;
    if (uint32_t__incoming != NULL)
        uint32_t__size += (uint32_t)SimpleLogCodec::encode(codec__new, uint32_t__incoming, uint8_t__frame);
    *uint32_t__bytes = uint32_t__size;
    return true;
}
/* ==================== Bounded current-day history ==================== */
/**
 * @brief Atomically rewrite a day, retaining its start marker and verified newest rows.
 * @param char__row Optional incoming row, committed together with the retained suffix.
 * @param uint32_t__reserve Encoded bytes to leave free after replacement (zero for an incoming row).
 * @return true after the replacement and every retained/incoming value are verified.
 */
static bool func__SimpleLog_RewriteDay(const char *char__ptr_path, uint32_t uint32_t__dayCode,
                                      const char *char__row, uint32_t uint32_t__reserve = 0u)
{
    File file__old = LittleFS.open(char__ptr_path, "r");
    SimpleLogCodec::State codec__old;
    if (!file__old || SimpleLogCodec::begin(file__old, codec__old) != 1) return false;
    uint16_t uint16_t__count = 0u;
    while (SimpleLogCodec::next(file__old, codec__old))
        if (codec__old.value[3] != SIMPLE_LOG_NOTE_DAY_START) uint16_t__count++;
    if (codec__old.ioError || codec__old.damaged || uint32_t__reserve > SIMPLE_LOG_DAY_MAX_BYTES) return false;
    uint32_t uint32_t__incoming[SimpleLogCodec::Fields];
    const uint32_t *uint32_t__incomingPtr = NULL;
    uint32_t uint32_t__events = uint16_t__count;
    if (char__row != NULL)
    {
        if (!SimpleLogCodec::parse(char__row, uint32_t__incoming)) return false;
        uint32_t__incomingPtr = uint32_t__incoming;
        if (uint32_t__incoming[3] != SIMPLE_LOG_NOTE_DAY_START) uint32_t__events++;
    }
    uint16_t uint16_t__skip = 0u;
    if (uint32_t__events > SIMPLE_LOG_MAX_ROWS_PER_DAY)
        uint16_t__skip = (uint16_t)(uint32_t__events - SIMPLE_LOG_MAX_ROWS_PER_DAY);
    uint32_t uint32_t__encoded = 0u;
    /* Measure successive suffixes; only the smallest fitting suffix is written once. */
    while (true)
    {
        if (!func__SimpleLog_SuffixBytes(file__old, uint16_t__skip, uint32_t__incomingPtr, &uint32_t__encoded)) return false;
        if (uint32_t__encoded <= SIMPLE_LOG_DAY_MAX_BYTES - uint32_t__reserve) break;
        if (uint16_t__skip >= uint16_t__count) return false;
        uint16_t__skip++;
        yield();
    }
    String string__temp = String(char__ptr_path) + ".tmp";
    if (LittleFS.exists(string__temp.c_str()) && !LittleFS.remove(string__temp.c_str())) return false;
    /* Compaction may borrow the reserve, never settings or the committed day. */
    if (func__SimpleLog_FreeBytes() < SIMPLE_LOG_DAY_MAX_BYTES * 2u) return false;
    if (SimpleLogCodec::begin(file__old, codec__old) != 1) return false;
    File file__new = LittleFS.open(string__temp.c_str(), "w");
    if (!file__new) return false;
    bool bool__ok = file__new.write(SimpleLogCodec::header(), SimpleLogCodec::HeaderSize) == SimpleLogCodec::HeaderSize;
    SimpleLogCodec::State codec__new;
    uint16_t uint16_t__row = 0u;
    while (bool__ok && SimpleLogCodec::next(file__old, codec__old))
    {
        if (codec__old.value[3] != SIMPLE_LOG_NOTE_DAY_START && uint16_t__row++ < uint16_t__skip) continue;
        uint8_t uint8_t__frame[SimpleLogCodec::MaxFrame];
        size_t size_t__n = SimpleLogCodec::encode(codec__new, codec__old.value, uint8_t__frame);
        bool__ok = file__new.write(uint8_t__frame, size_t__n) == size_t__n;
    }
    if (bool__ok && char__row != NULL)
    {
        uint8_t uint8_t__frame[SimpleLogCodec::MaxFrame];
        size_t size_t__n = SimpleLogCodec::encode(codec__new, uint32_t__incoming, uint8_t__frame);
        bool__ok = file__new.write(uint8_t__frame, size_t__n) == size_t__n;
    }
    bool__ok = bool__ok && !codec__old.ioError && !codec__old.damaged && uint16_t__row == uint16_t__count &&
        file__new.size() == uint32_t__encoded &&
        file__new.size() <= SIMPLE_LOG_DAY_MAX_BYTES - uint32_t__reserve;
    file__new.close();
    if (bool__ok)
    {
        File file__check = LittleFS.open(string__temp.c_str(), "r");
        bool__ok = file__check && SimpleLogCodec::begin(file__check, codec__new) == 1 &&
            SimpleLogCodec::begin(file__old, codec__old) == 1;
        uint16_t__row = 0u;
        while (bool__ok && SimpleLogCodec::next(file__old, codec__old))
        {
            if (codec__old.value[3] != SIMPLE_LOG_NOTE_DAY_START && uint16_t__row++ < uint16_t__skip) continue;
            bool__ok = SimpleLogCodec::next(file__check, codec__new) &&
                memcmp(codec__old.value, codec__new.value, sizeof(codec__old.value)) == 0;
        }
        if (bool__ok && char__row != NULL)
        {
            bool__ok = SimpleLogCodec::next(file__check, codec__new) &&
                memcmp(codec__new.value, uint32_t__incoming, sizeof(uint32_t__incoming)) == 0;
        }
        bool__ok = bool__ok && uint16_t__row == uint16_t__count && !codec__old.ioError && !codec__old.damaged &&
            !SimpleLogCodec::next(file__check, codec__new) && !codec__new.ioError && !codec__new.damaged;
        file__check.close();
    }
    file__old.close();
    if (bool__ok) bool__ok = LittleFS.rename(string__temp.c_str(), char__ptr_path);
    if (!bool__ok) { (void)LittleFS.remove(string__temp.c_str()); return false; }
    BOOL__G__LogCodecCached = false;
    if (uint32_t__dayCode == UINT32_T__G__LogDayCode)
    {
        UINT16_T__G__LogRowsToday = (uint16_t)(uint16_t__count - uint16_t__skip);
        BOOL__G__LogDayFull = false;
        BOOL__G__LogMarkerDone = false;
    }
    BOOL__G__LogScanValid = false;
    return true;
}
/* ==================== Volume-only compaction ==================== */
/** @brief Drop only enough oldest events to leave one maximum-sized frame free. */
static bool func__SimpleLog_CompactDay(const char *char__ptr_path, uint32_t uint32_t__dayCode)
{
    return func__SimpleLog_RewriteDay(char__ptr_path, uint32_t__dayCode, NULL, SimpleLogCodec::MaxFrame);
}
/* ==================== Exact encoded append size ==================== */
/**
 * @brief Measure the real next frame against the current codec state without changing flash.
 * @param uint32_t__values Parsed incoming fields; uint32_t__bytes receives the resulting file size.
 * @return false on unknown format, damaged source or I/O failure.
 */
static bool func__SimpleLog_AppendBytes(const char *char__path, const uint32_t *uint32_t__values,
                                       uint32_t *uint32_t__bytes)
{
    File file__in = LittleFS.open(char__path, "r");
    if (!file__in) return false;
    SimpleLogCodec::State codec;
    if (BOOL__G__LogCodecCached && strcmp(char__path, CHAR__G__LogCodecPath) == 0 &&
        file__in.size() == UINT32_T__G__LogCodecSize)
    {
        codec = SIMPLE_LOG_CODEC_WRITE_STATE;
    }
    else
    {
        int int__kind = SimpleLogCodec::begin(file__in, codec);
        if (int__kind != 1 && int__kind != 2) return false;
        if (int__kind == 1) while (SimpleLogCodec::next(file__in, codec)) { }
        if (codec.ioError || codec.damaged) return false;
    }
    uint8_t uint8_t__frame[SimpleLogCodec::MaxFrame];
    size_t size_t__frame = SimpleLogCodec::encode(codec, uint32_t__values, uint8_t__frame);
    *uint32_t__bytes = codec.lastEnd + (uint32_t)size_t__frame;
    return true;
}
/* ==================== Bounded append ==================== */
/** @brief Append an event, dropping only excess oldest events when the row cap is reached. */
static bool func__SimpleLog_AppendRow(uint32_t uint32_t__dayCode, const char *char__row)
{
    char char__ptr_path[SIMPLE_LOG_PATH_MAX];
    if ((BOOL__G__FsOk == false) || (char__row == NULL))
    {
        return false;
    }
    func__SimpleLog_PathOf(char__ptr_path, uint32_t__dayCode);
    uint32_t uint32_t__daySize = func__Simple_StorageFileBytes(char__ptr_path);
    if (uint32_t__daySize == UINT32_MAX) return false;
    bool bool__within = false;
    for (uint8_t uint8_t__pass = 0u; uint8_t__pass <= SIMPLE_LOG_RECLAIM_MAX_PER_CALL; uint8_t__pass++)
    {
        uint64_t uint64_t__sum = SimpleLogCodec::MaxFrame;
        (void)func__SimpleLog_ScanDays(false);
        for (uint8_t uint8_t__i = 0u; uint8_t__i < UINT8_T__G__LogIndexCount; uint8_t__i++)
            uint64_t__sum += func__SimpleLog_DayBytes(UINT32_T__G__LogIndexDay[uint8_t__i]);
        if (uint64_t__sum <= SIMPLE_LOG_TOTAL_BUDGET_BYTES) { bool__within = true; break; }
        if (uint8_t__pass == SIMPLE_LOG_RECLAIM_MAX_PER_CALL || !func__SimpleLog_ReclaimOldest(uint32_t__dayCode)) break;
    }
    if (!bool__within) { func__SimpleLog_FaultRaise(); return false; }
    if (!func__Simple_StorageRoom(SimpleLogCodec::MaxFrame, uint32_t__dayCode)) return false;
    uint32_t uint32_t__values[SimpleLogCodec::Fields];
    if (!SimpleLogCodec::parse(char__row, uint32_t__values)) return false;
    bool bool__rewrite = uint32_t__values[3] != SIMPLE_LOG_NOTE_DAY_START &&
        func__SimpleLog_CountRows(char__ptr_path) >= SIMPLE_LOG_MAX_ROWS_PER_DAY;
    if (!bool__rewrite && uint32_t__daySize + SimpleLogCodec::MaxFrame > SIMPLE_LOG_DAY_MAX_BYTES)
    {
        uint32_t uint32_t__nextSize = 0u;
        if (!func__SimpleLog_AppendBytes(char__ptr_path, uint32_t__values, &uint32_t__nextSize))
        { func__SimpleLog_FaultRaise(); return false; }
        bool__rewrite = uint32_t__nextSize > SIMPLE_LOG_DAY_MAX_BYTES;
    }
    if (bool__rewrite)
    {
        /* The new event and removal commit together; failure keeps the old file and RAM row. */
        if (func__SimpleLog_RewriteDay(char__ptr_path, uint32_t__dayCode, char__row)) return true;
        func__SimpleLog_FaultRaise();
        return false;
    }
    return func__SimpleLog_CodecAppend(char__ptr_path, char__row);
}
/*
 * [EN] The leading number of a CSV row (its epoch field).
 */
static uint32_t func__SimpleLog_RowEpoch(const char *char__row)
{
    uint32_t uint32_t__value = 0u;
    uint8_t uint8_t__index = 0u;
    if (char__row == NULL)
    {
        return 0u;
    }
    while ((uint8_t__index < 10u) &&
           (char__row[uint8_t__index] >= '0') &&
           (char__row[uint8_t__index] <= '9'))
    {
        uint32_t__value = (uint32_t__value * 10u) +
                          (uint32_t)(char__row[uint8_t__index] - '0');
        uint8_t__index++;
    }
    return uint32_t__value;
}
/*
 * [EN] The day a stored row belongs to, by its OWN epoch and the current tz.
 */
static uint32_t func__SimpleLog_RowDayCode(const char *char__row)
{
    uint32_t uint32_t__epoch = func__SimpleLog_RowEpoch(char__row);
    uint32_t uint32_t__localSec;
    if (uint32_t__epoch < SIMPLE_TIME_VALID_MIN)
    {
        return 0u;
    }
    uint32_t__localSec = uint32_t__epoch + (uint32_t)INT32_T__G__LogTzSec;
    return func__SimpleLog_DateCode(uint32_t__localSec / 86400u);
}
/*
 * [EN] Move the rows the RAM ring is holding back into the day files they belong
 * to (each row by its OWN epoch). Oldest first; it stops at the first
 * refusal and keeps the rest. Each target day is prepared first so a file
 * created by the drain still has its CSV header and a repaired tail.
 */
static void func__SimpleLog_DrainRam(void)
{
    while (UINT8_T__G__LogRamCount > 0u)
    {
        uint8_t uint8_t__oldest;
        uint32_t uint32_t__dayCode;
        uint8_t__oldest = (uint8_t)((UINT8_T__G__LogRamHead + SIMPLE_LOG_RAM_ROWS -
                                     UINT8_T__G__LogRamCount) % SIMPLE_LOG_RAM_ROWS);
        uint32_t__dayCode = func__SimpleLog_RowDayCode(CHAR__G__LogRamRow[uint8_t__oldest]);
        /* Expired RAM history must not recreate files removed by calendar retention. */
        if (func__SimpleLog_DayExpired(uint32_t__dayCode))
        {
            UINT8_T__G__LogRamCount--;
            continue;
        }
        if (func__SimpleLog_PrepareDayFile(uint32_t__dayCode) == false)
        {
            BOOL__G__LogDrainWait = true;
            UINT32_T__G__LogLastDrainMs = (uint32_t)millis();
            return;
        }
        if (func__SimpleLog_AppendRow(uint32_t__dayCode,
                                      CHAR__G__LogRamRow[uint8_t__oldest]) == false)
        {
            BOOL__G__LogDrainWait = true;
            UINT32_T__G__LogLastDrainMs = (uint32_t)millis();
            return;
        }
        if ((uint32_t__dayCode == UINT32_T__G__LogDayCode) &&
            (UINT16_T__G__LogRowsToday < 0xFFFFu))
        {
            UINT16_T__G__LogRowsToday++;
            if (UINT16_T__G__LogRowsToday >= SIMPLE_LOG_MAX_ROWS_PER_DAY)
            {
                BOOL__G__LogDayFull = true;
            }
        }
        UINT8_T__G__LogRamCount--;
    }
    BOOL__G__LogDrainWait = false;
    UINT8_T__G__LogWriteFault = 0u;
}
/*
 * [EN] Build the one CSV row format. Kept in a single place so the day-full
 * marker and normal rows can never drift apart.
 */
static void func__SimpleLog_BuildRow(char *char__ptr_out, size_t size_t__outSize,
                                     uint16_t uint16_t__changeMask, uint8_t uint8_t__note)
{
    uint32_t uint32_t__nowSec = func__Simple_NowSec();
    uint32_t uint32_t__uptimeSec = (uint32_t)(millis() / 1000u);
    uint8_t uint8_t__mains = ((UINT8_T__G__TlmFlags & 0x02u) != 0u) ? 1u : 0u;
    (void)snprintf(char__ptr_out, size_t__outSize,
                   "%lu,%lu,%u,%u,%u,%u,%lu,%lu,%lu,%u,%lu,%lu,%lu,%lu,%lu,%lu,%lu,%lu",
                   (unsigned long)uint32_t__nowSec,
                   (unsigned long)uint32_t__uptimeSec,
                   (unsigned int)uint16_t__changeMask,
                   (unsigned int)uint8_t__note,
                   (unsigned int)uint8_t__mains,
                   (unsigned int)((UINT8_T__G__TlmFlags & 0x3Du) | (BOOL__G__LogInputHigh ? 0x80u : 0u)),
                   (unsigned long)(BOOL__G__LogHasPrev ? UINT8_T__G__LogPrevChg1 : UINT32_T__G__TlmField[6]),
                   (unsigned long)(BOOL__G__LogHasPrev ? UINT8_T__G__LogPrevChg2 : UINT32_T__G__TlmField[13]),
                   (unsigned long)UINT32_T__G__TlmField[19],
                   (unsigned int)UINT8_T__G__TlmFlags2,
                   (unsigned long)UINT32_T__G__TlmField[17],
                   (unsigned long)UINT32_T__G__TlmField[18],
                   (unsigned long)UINT32_T__G__TlmField[28],
                   (unsigned long)UINT32_T__G__TlmField[14],
                   (unsigned long)UINT32_T__G__TlmField[3],
                   (unsigned long)UINT32_T__G__TlmField[10],
                   (unsigned long)UINT32_T__G__TlmField[5],
                   (unsigned long)UINT32_T__G__TlmField[12]);
}
static bool func__SimpleLog_WriteRow(uint16_t uint16_t__changeMask, uint8_t uint8_t__note)
{
    char char__row[256];
    bool bool__stored = false;
    bool bool__force;
    /*
 * [EN] After a power cut the clock comes back from the flash and may be hours
 * behind. Dated rows wait for a verified clock; a timeout never trusts disk time.
 */
    if (func__Simple_TimeBootReady() == false)
    {
        return false;
    }
    /*
 * [EN] DAY FIRST, CAP SECOND. This is the v1.118 fix: yesterday's full cap
 * must never be consulted before today's day has been resolved.
 */
    (void)func__SimpleLog_ResolveDay(true);
    bool__force = BOOL__A__LogForceRow;
    if ((bool__force == false) &&
        ((UINT16_T__G__LogRowsToday >= SIMPLE_LOG_MAX_ROWS_PER_DAY) ||
         (BOOL__G__LogDayFull != false)))
    {
        BOOL__G__LogDayFull = true;
        return false;
    }
    func__SimpleLog_BuildRow(char__row, sizeof(char__row), uint16_t__changeMask, uint8_t__note);
    if (BOOL__G__FsOk != false)
    {
        /*
 * [EN] Older RAM rows go first. If the drain still cannot finish, the
 * new row queues behind them instead of overtaking history.
 */
        if (UINT8_T__G__LogRamCount != 0u)
        {
            func__SimpleLog_DrainRam();
        }
        if (UINT8_T__G__LogRamCount != 0u)
        {
            func__SimpleLog_RamPush(char__row);
            BOOL__G__LogDrainWait = true;
            UINT32_T__G__LogLastDrainMs = (uint32_t)millis();
        }
        else if (BOOL__G__LogDayFileReady != false)
        {
            bool__stored = func__SimpleLog_AppendRow(UINT32_T__G__LogDayCode, char__row);
            if (bool__stored == false)
            {
                func__SimpleLog_RamPush(char__row);
            }
        }
        else
        {
            func__SimpleLog_RamPush(char__row);
        }
    }
    else
    {
        func__SimpleLog_RamPush(char__row);
    }
    if (BOOL__G__FsOk != false)
    {
        if (bool__stored != false)
        {
            BOOL__G__LogDrainWait = false;
            UINT8_T__G__LogWriteFault = 0u;
        }
        else
        {
            BOOL__G__LogDrainWait = true;
            UINT32_T__G__LogLastDrainMs = (uint32_t)millis();
        }
    }
    /*
 * [EN] the row counter is the day-file cap, so it only grows when the file
 * really grew; with the file system off it keeps its old meaning.
 */
    if ((bool__stored != false) || (BOOL__G__FsOk == false))
    {
        if (UINT16_T__G__LogRowsToday < 0xFFFFu)
        {
            UINT16_T__G__LogRowsToday++;
        }
    }
    if ((uint16_t__changeMask & SIMPLE_LOG_CHG_VSTEP) != 0u)
    {
        UINT32_T__G__LogLastStepMs = (uint32_t)millis();
        BOOL__G__LogLastStepValid = true;
    }
    UINT32_T__G__LogPrevV24 = UINT32_T__G__TlmField[15];
    UINT32_T__G__LogLastRowMs = (uint32_t)millis();
    BOOL__G__LogLastRowValid = true;
    UINT32_T__G__LogLastBeatSec = func__Simple_NowSec();
    if (bool__stored) func__Simple_TimeSave();
    UINT16_T__G__LogPendingMask = 0u;
    UINT8_T__G__LogPendingNote = 0u;
    BOOL__G__LogMainsQueuedValid = false;
    BOOL__A__LogForceRow = false;   /* the one forced row has been written */
    /*
 * [EN] one slot before the cap, the day writes its own obituary: a row with
 * note 4 saying "the cap was reached". Without it a full day looks
 * like a dead panel.
 */
    if ((bool__stored != false) && (BOOL__G__LogMarkerDone == false) &&
        (UINT16_T__G__LogRowsToday >= (SIMPLE_LOG_MAX_ROWS_PER_DAY - 1u)))
    {
        BOOL__G__LogMarkerDone = true;
        if (UINT16_T__G__LogRowsToday == (SIMPLE_LOG_MAX_ROWS_PER_DAY - 1u))
        {
            char char__marker[256];
            func__SimpleLog_BuildRow(char__marker, sizeof(char__marker), 0u,
                                     SIMPLE_LOG_NOTE_DAY_FULL);
            if (func__SimpleLog_AppendRow(UINT32_T__G__LogDayCode, char__marker) != false)
            {
                UINT16_T__G__LogRowsToday++;
            }
        }
        BOOL__G__LogDayFull = true;
    }
    return true;
}
/**
 * @brief  [EN] Read one comma field of a log row as an unsigned number.
 * @param  char__ptr_row   the CSV row / text
 * @param  uint8_t__index  zero-based field number /
 * @return uint32_t value, 0 when the field is missing /
 */
static uint32_t func__SimpleLog_RowField(const char *char__ptr_row, uint8_t uint8_t__index)
{
    uint32_t uint32_t__value = 0u;
    uint8_t uint8_t__field = 0u;
    uint8_t uint8_t__i = 0u;
    bool bool__digits = false;
    while (char__ptr_row[uint8_t__i] != '\0')
    {
        char char__ch = char__ptr_row[uint8_t__i];
        if (char__ch == ',')
        {
            if (uint8_t__field >= uint8_t__index)
            {
                return uint32_t__value;
            }
            uint8_t__field++;
            uint32_t__value = 0u;
            bool__digits = false;
        }
        else if ((uint8_t__field == uint8_t__index) &&
                 (char__ch >= '0') && (char__ch <= '9'))
        {
            uint32_t__value = (uint32_t__value * 10u) + (uint32_t)(char__ch - '0');
            bool__digits = true;
        }
        else
        {
            /* not a digit in our field: ignore the character */
        }
        uint8_t__i++;
    }
    if ((uint8_t__field < uint8_t__index) || (bool__digits == false))
    {
        return 0u;
    }
    return uint32_t__value;
}
/**
 * @brief  [EN] Copy the LAST data row of a day file into a buffer.
 *              It walks backward from the end of the file in one bounded
 *              window, so a 200 row day file costs no RAM and no full read.
 * @param  char__ptr_path   day file path / text
 * @param  char__ptr_out    destination / buffer, at least 4 bytes
 * @param  size_t__outSize  destination size / bytes
 * @return true when a real data row was copied /
 */
static bool func__SimpleLog_LastRowOf(const char *char__ptr_path,
                                      char *char__ptr_out,
                                      size_t size_t__outSize)
{
    static char CHAR__LogTailWindow[400];
    {
        /* [EN] Binary day: replay the records and take the last complete one.
           A damaged suffix therefore reports the last GOOD row, never a
           half-record. */
        File file__codec = LittleFS.open(char__ptr_path, "r");
        if (file__codec)
        {
            SimpleLogCodec::State codec;
            const int int__kind = SimpleLogCodec::begin(file__codec, codec);
            if (int__kind == 1)
            {
                SimpleLogCodec::State lastEvent;
                while (SimpleLogCodec::next(file__codec, codec))
                {
                    if (codec.value[3] != SIMPLE_LOG_NOTE_DAY_START) lastEvent = codec;
                }
                file__codec.close();
                if (codec.ioError) return false;
                codec = lastEvent;
                if ((codec.valid == false) || (codec.ioError != false))
                {
                    return false;
                }
                {
                    char char__line[256];
                    size_t size_t__len = SimpleLogCodec::text(codec, char__line, sizeof(char__line));
                    while ((size_t__len > 0u) &&
                           ((char__line[size_t__len - 1u] == '\n') ||
                            (char__line[size_t__len - 1u] == '\r')))
                    {
                        size_t__len--;
                    }
                    if ((size_t__len == 0u) || ((size_t)size_t__outSize <= size_t__len))
                    {
                        return false;
                    }
                    (void)memcpy(char__ptr_out, char__line, size_t__len);
                    char__ptr_out[size_t__len] = '\0';
                }
                return true;
            }
            file__codec.close();
        }
    }
    uint32_t uint32_t__size;
    uint32_t uint32_t__span;
    uint32_t uint32_t__offset = 0u;
    size_t size_t__best = 0u;
    size_t size_t__bestLen = 0u;
    bool bool__found = false;
    File file__day = LittleFS.open(char__ptr_path, "r");
    if ((!file__day) || (size_t__outSize < 4u))
    {
        return false;
    }
    uint32_t__size = (uint32_t)file__day.size();
    if (uint32_t__size == 0u)
    {
        file__day.close();
        return false;
    }
    uint32_t__span = (uint32_t__size > (uint32_t)sizeof(CHAR__LogTailWindow)) ?
                     (uint32_t)sizeof(CHAR__LogTailWindow) : uint32_t__size;
    if (file__day.seek(uint32_t__size - uint32_t__span) == false)
    {
        file__day.close();
        return false;
    }
    for (uint32_t__offset = 0u; uint32_t__offset < uint32_t__span; uint32_t__offset++)
    {
        int int__ch = file__day.read();
        if (int__ch < 0)
        {
            break;
        }
        CHAR__LogTailWindow[uint32_t__offset] = (char)int__ch;
    }
    file__day.close();
    /* split the window into lines and keep the newest one that is a data row */
    for (uint32_t__offset = 0u; uint32_t__offset < uint32_t__span; )
    {
        size_t size_t__lineStart = (size_t)uint32_t__offset;
        while ((uint32_t__offset < uint32_t__span) && (CHAR__LogTailWindow[uint32_t__offset] != '\n'))
        {
            uint32_t__offset++;
        }
        {
            size_t size_t__lineLen = (size_t)uint32_t__offset - size_t__lineStart;
            bool bool__complete = ((uint32_t__offset < uint32_t__span) ||
                                   (uint32_t__span == uint32_t__size));
            if ((bool__complete != false) && (size_t__lineLen > 1u) &&
                (CHAR__LogTailWindow[size_t__lineStart] != '#') &&
                (CHAR__LogTailWindow[size_t__lineStart] != '\r'))
            {
                size_t__best = size_t__lineStart;
                size_t__bestLen = size_t__lineLen;
                bool__found = true;
            }
        }
        uint32_t__offset++;
    }
    if (bool__found == false)
    {
        return false;
    }
    if (size_t__bestLen > (size_t__outSize - 1u))
    {
        size_t__bestLen = size_t__outSize - 1u;
    }
    (void)memcpy(char__ptr_out, &CHAR__LogTailWindow[size_t__best], size_t__bestLen);
    char__ptr_out[size_t__bestLen] = '\0';
    return true;
}
/**
 * @brief  [EN] Restore the change detector from the last row of the newest
 *              day file. A power cycle therefore needs no helper file on the
 *              flash: the log is its own memory (user order 2026-11-04).
 * @return None /
 */
static void func__SimpleLog_RestoreFromLastRow(void)
{
    static char CHAR__LogLastRow[400];
    char char__path[32];
    uint32_t uint32_t__day;
    BOOL__G__LogRestoredPrev = false;
    if ((BOOL__G__FsOk == false) || (UINT8_T__G__LogIndexCount == 0u))
    {
        return;
    }
    bool bool__found = false;
    for (uint8_t uint8_t__slot = UINT8_T__G__LogIndexCount; uint8_t__slot > 0u; uint8_t__slot--)
    {
        uint32_t__day = UINT32_T__G__LogIndexDay[uint8_t__slot - 1u];
        func__SimpleLog_PathOf(char__path, uint32_t__day);
        if (func__SimpleLog_LastRowOf(char__path, CHAR__LogLastRow, sizeof(CHAR__LogLastRow)))
        {
            bool__found = true;
            break;
        }
    }
    if (!bool__found) return;
    uint32_t uint32_t__lastSec = func__SimpleLog_RowField(CHAR__LogLastRow, 0u);
    if (uint32_t__lastSec >= SIMPLE_TIME_VALID_MIN)
    {
        UINT32_T__G__LogLastBeatSec = uint32_t__lastSec;
    }
    BOOL__G__LogInputHigh = (func__SimpleLog_RowField(CHAR__LogLastRow, 5u) & 0x80u) != 0u;
    UINT8_T__G__LogPrevMains = (uint8_t)func__SimpleLog_RowField(CHAR__LogLastRow, 4u);
    UINT8_T__G__LogPrevFl = (uint8_t)(func__SimpleLog_RowField(CHAR__LogLastRow, 5u) & 0x3Du);
    UINT8_T__G__LogPrevChg1 = (uint8_t)func__SimpleLog_RowField(CHAR__LogLastRow, 6u);
    UINT8_T__G__LogPrevChg2 = (uint8_t)func__SimpleLog_RowField(CHAR__LogLastRow, 7u);
    UINT32_T__G__LogPrevFault = func__SimpleLog_RowField(CHAR__LogLastRow, 8u);
    UINT8_T__G__LogPrevFlags2 = (uint8_t)(func__SimpleLog_RowField(CHAR__LogLastRow, 9u) & 0xBFu);
    UINT32_T__G__LogPrevV24 = func__SimpleLog_RowField(CHAR__LogLastRow, 10u) +
                                  func__SimpleLog_RowField(CHAR__LogLastRow, 11u);
    UINT32_T__G__LogPrevDead = func__SimpleLog_RowField(CHAR__LogLastRow, 12u);
    UINT8_T__G__LogPrevBand = (UINT32_T__G__LogPrevV24 < SIMPLE_LOG_CUT_BAND_MV) ? 1u : 0u;
    UINT8_T__G__LogPrevNote = (UINT8_T__G__LogPrevBand != 0u) ?
                              SIMPLE_LOG_NOTE_LOW_STOP : SIMPLE_LOG_NOTE_NONE;
    SIMPLE_LOG__G__ChargeCandidate[0].active = false;
    SIMPLE_LOG__G__ChargeCandidate[1].active = false;
    BOOL__G__LogHasPrev = true;
    BOOL__G__LogRestoredPrev = true;
}
/**
 * @brief  [EN] Absolute difference of two unsigned readings.
* @return difference /
 */
static uint32_t func__SimpleLog_AbsDiff(uint32_t uint32_t__a, uint32_t uint32_t__b)
{
    return (uint32_t__a >= uint32_t__b) ? (uint32_t__a - uint32_t__b)
                                        : (uint32_t__b - uint32_t__a);
}
static void func__SimpleLog_Queue(uint16_t uint16_t__mask, uint8_t uint8_t__note)
{
    uint32_t uint32_t__nowMs;
    UINT16_T__G__LogPendingMask = (uint16_t)(UINT16_T__G__LogPendingMask | uint16_t__mask);
    if (uint8_t__note != SIMPLE_LOG_NOTE_NONE)
    {
        UINT8_T__G__LogPendingNote = uint8_t__note;
    }
    uint32_t__nowMs = (uint32_t)millis();
    if (((uint16_t__mask & SIMPLE_LOG_CHG_MAINS) != 0u) &&
        (BOOL__G__LogMainsQueuedValid == false))
    {
        BOOL__G__LogMainsQueuedValid = true;
        UINT32_T__G__LogMainsQueuedMs = uint32_t__nowMs;
    }
    if (func__Simple_TimeBootReady() == false)
    {
        return;
    }
    if ((BOOL__G__LogLastRowValid == false) ||
        ((uint32_t)(uint32_t__nowMs - UINT32_T__G__LogLastRowMs) >= SIMPLE_LOG_MIN_INTERVAL_MS) ||
        ((BOOL__G__LogMainsQueuedValid != false) &&
         ((uint32_t)(uint32_t__nowMs - UINT32_T__G__LogMainsQueuedMs) >= SIMPLE_LOG_MAINS_FLUSH_MS)))
    {
        (void)func__SimpleLog_WriteRow(UINT16_T__G__LogPendingMask, UINT8_T__G__LogPendingNote);
    }
}
static void func__SimpleLog_FlushPending(void)
{
    uint32_t uint32_t__nowMs;
    if ((UINT16_T__G__LogPendingMask == 0u) &&
        (UINT8_T__G__LogPendingNote == SIMPLE_LOG_NOTE_NONE))
    {
        return;
    }
    uint32_t__nowMs = (uint32_t)millis();
    if ((BOOL__G__LogLastRowValid == false) ||
        ((uint32_t)(uint32_t__nowMs - UINT32_T__G__LogLastRowMs) >= SIMPLE_LOG_MIN_INTERVAL_MS) ||
        ((BOOL__G__LogMainsQueuedValid != false) &&
         ((uint32_t)(uint32_t__nowMs - UINT32_T__G__LogMainsQueuedMs) >= SIMPLE_LOG_MAINS_FLUSH_MS)))
    {
        (void)func__SimpleLog_WriteRow(UINT16_T__G__LogPendingMask, UINT8_T__G__LogPendingNote);
    }
}
/**
 * @brief Accept a changed charge stage once after ten seconds of uninterrupted telemetry.
 * @param channel Channel index 0/1; observed live stage; accepted last confirmed stage.
 * @return Confirmed stage; returning to it cancels a candidate without a new event.
 */
/* Log stages are deliberately independent of live charger control states.
 * Thermal rest preserves the last stage. Other noncharging states collapse to stop. */
static uint8_t func__SimpleLog_ChargeStage(uint8_t observed, uint8_t accepted)
{
    if (observed == 10u) return accepted;
    return ((observed >= 1u) && (observed <= 3u)) ? observed : 0u;
}
static uint8_t func__SimpleLog_StableCharge(uint8_t channel, uint8_t observed, uint8_t accepted)
{
    observed = func__SimpleLog_ChargeStage(observed, accepted);
    SimpleLogChargeCandidate &candidate = SIMPLE_LOG__G__ChargeCandidate[channel];
    uint32_t now = (uint32_t)millis();
    if (observed == accepted)
    {
        candidate.active = false;
        return accepted;
    }
    if (!candidate.active || candidate.state != observed ||
        (uint32_t)(now - candidate.lastMs) > SIMPLE_LINK_TIMEOUT_MS)
    {
        candidate.active = true;
        candidate.state = observed;
        candidate.sinceMs = now;
    }
    candidate.lastMs = now;
    if ((uint32_t)(now - candidate.sinceMs) < SIMPLE_LOG_CHARGE_STABLE_MS) return accepted;
    candidate.active = false;
    return observed;
}
static void func__SimpleLog_DetectChanges(void)
{
    uint8_t uint8_t__mains;
    uint8_t uint8_t__chg1;
    uint8_t uint8_t__chg2;
    uint8_t uint8_t__flags2;
    uint8_t uint8_t__band;
    uint8_t uint8_t__fl;
    uint32_t uint32_t__dead;
    uint32_t uint32_t__fault;
    uint16_t uint16_t__mask = 0u;
    uint8_t__mains = ((UINT8_T__G__TlmFlags & 0x02u) != 0u) ? 1u : 0u;
    uint8_t__chg1 = (uint8_t)UINT32_T__G__TlmField[6];
    uint8_t__chg2 = (uint8_t)UINT32_T__G__TlmField[13];
    uint8_t__flags2 = (uint8_t)(UINT8_T__G__TlmFlags2 & 0xBFu);
    uint32_t__fault = UINT32_T__G__TlmField[19];
    if (UINT8_T__G__LogPrevBand != 0u)
    {
        uint8_t__band = (UINT32_T__G__TlmField[15] > SIMPLE_LOG_BAND_OFF_MV) ? 0u : 1u;
    }
    else
    {
        uint8_t__band = (UINT32_T__G__TlmField[15] < SIMPLE_LOG_CUT_BAND_MV) ? 1u : 0u;
    }
    /*
 * [EN] every state bit of the general byte except the input-present
 * bit, which already has its own change bit.
 */
    uint8_t__fl = (uint8_t)(UINT8_T__G__TlmFlags & 0x3Du);
    uint32_t__dead = UINT32_T__G__TlmField[28];
    /* Independent input OV latch. Store latch in log-only fl bit 7; UART stays unchanged.
     * Separate onset/recovery bits preserve both transitions in a coalesced row. */
    uint32_t inputMax = func__Simple_BoardParam(SIMPLE_PARAM_INPUT_MAX_MV);
    uint32_t inputHyst = func__Simple_BoardParam(SIMPLE_PARAM_OV_HYST_MV);
    uint32_t inputClear = inputMax > inputHyst ? inputMax - inputHyst : 0u;
    bool inputHigh = BOOL__G__LogInputHigh;
    if (!inputHigh && UINT32_T__G__TlmField[14] > inputMax) inputHigh = true;
    else if (inputHigh && UINT32_T__G__TlmField[14] <= inputClear) inputHigh = false;
    if (inputHigh != BOOL__G__LogInputHigh)
    {
        BOOL__G__LogInputHigh = inputHigh;
        uint16_t__mask |= inputHigh ? SIMPLE_LOG_CHG_INPUT_HIGH : SIMPLE_LOG_CHG_INPUT_CLEAR;
    }
    if (BOOL__G__LogHasPrev == false)
    {
        BOOL__G__LogHasPrev = true;
        UINT8_T__G__LogPrevMains = uint8_t__mains;
        UINT8_T__G__LogPrevChg1 = func__SimpleLog_ChargeStage(uint8_t__chg1, 0u);
        UINT8_T__G__LogPrevChg2 = func__SimpleLog_ChargeStage(uint8_t__chg2, 0u);
        SIMPLE_LOG__G__ChargeCandidate[0].active = false;
        SIMPLE_LOG__G__ChargeCandidate[1].active = false;
        UINT8_T__G__LogPrevFlags2 = uint8_t__flags2;
        UINT32_T__G__LogPrevFault = uint32_t__fault;
        UINT8_T__G__LogPrevBand = uint8_t__band;
        UINT8_T__G__LogPrevFl = uint8_t__fl;
        UINT32_T__G__LogPrevDead = uint32_t__dead;
        UINT32_T__G__LogPrevV24 = UINT32_T__G__TlmField[15];
        if (uint16_t__mask != 0u) func__SimpleLog_Queue(uint16_t__mask, SIMPLE_LOG_NOTE_NONE);
        return;
    }
    if (uint8_t__mains != UINT8_T__G__LogPrevMains)
    {
        uint16_t__mask = (uint16_t)(uint16_t__mask | SIMPLE_LOG_CHG_MAINS);
    }
    uint8_t__chg1 = func__SimpleLog_StableCharge(0u, uint8_t__chg1, UINT8_T__G__LogPrevChg1);
    uint8_t__chg2 = func__SimpleLog_StableCharge(1u, uint8_t__chg2, UINT8_T__G__LogPrevChg2);
    if (uint8_t__chg1 != UINT8_T__G__LogPrevChg1)
    {
        uint16_t__mask = (uint16_t)(uint16_t__mask | SIMPLE_LOG_CHG_CHG1);
    }
    if (uint8_t__chg2 != UINT8_T__G__LogPrevChg2)
    {
        uint16_t__mask = (uint16_t)(uint16_t__mask | SIMPLE_LOG_CHG_CHG2);
    }
    if (uint32_t__fault != UINT32_T__G__LogPrevFault)
    {
        uint16_t__mask = (uint16_t)(uint16_t__mask | SIMPLE_LOG_CHG_FAULT);
    }
    if ((uint8_t__flags2 != UINT8_T__G__LogPrevFlags2) && (uint8_t__flags2 != 0u))
    {
        uint16_t__mask = (uint16_t)(uint16_t__mask | SIMPLE_LOG_CHG_FLAGS);
    }
    if (uint8_t__band != UINT8_T__G__LogPrevBand)
    {
        uint16_t__mask = (uint16_t)(uint16_t__mask | SIMPLE_LOG_CHG_BAND);
    }
    if (uint8_t__fl != UINT8_T__G__LogPrevFl)
    {
        uint16_t__mask = (uint16_t)(uint16_t__mask | SIMPLE_LOG_CHG_MODE);
    }
    if (uint32_t__dead != UINT32_T__G__LogPrevDead)
    {
        uint16_t__mask = (uint16_t)(uint16_t__mask | SIMPLE_LOG_CHG_DEAD);
    }
    /*
 * [EN] a step of the pack voltage, either way. A row written anyway
 * carries the step for free; only a step-sole row is limited to one
 * a minute, except a rise while discharging (user order v1.109).
 */
    if (func__SimpleLog_AbsDiff(UINT32_T__G__TlmField[15],
                                UINT32_T__G__LogPrevV24) >= SIMPLE_LOG_VSTEP_MV)
    {
        bool bool__riseInDischarge = ((uint8_t__mains == 0u) &&
                                      (UINT32_T__G__TlmField[15] > UINT32_T__G__LogPrevV24));
        if ((uint16_t__mask != 0u) ||
            (bool__riseInDischarge != false) ||
            (BOOL__G__LogLastStepValid == false) ||
            ((uint32_t)((uint32_t)millis() - UINT32_T__G__LogLastStepMs) >= SIMPLE_LOG_VSTEP_MIN_MS))
        {
            uint16_t__mask = (uint16_t)(uint16_t__mask | SIMPLE_LOG_CHG_VSTEP);
        }
    }
    /* Any concurrent fault/mains row carries confirmed stages, never a transient candidate. */
    UINT8_T__G__LogPrevChg1 = uint8_t__chg1;
    UINT8_T__G__LogPrevChg2 = uint8_t__chg2;
    if (uint16_t__mask != 0u)
    {
        func__SimpleLog_Queue(uint16_t__mask, SIMPLE_LOG_NOTE_NONE);
    }
    UINT8_T__G__LogPrevMains = uint8_t__mains;
    UINT8_T__G__LogPrevChg1 = uint8_t__chg1;
    UINT8_T__G__LogPrevChg2 = uint8_t__chg2;
    UINT8_T__G__LogPrevFlags2 = uint8_t__flags2;
    UINT32_T__G__LogPrevFault = uint32_t__fault;
    UINT8_T__G__LogPrevBand = uint8_t__band;
    UINT8_T__G__LogPrevFl = uint8_t__fl;
    UINT32_T__G__LogPrevDead = uint32_t__dead;
}
static void func__SimpleLog_OnFrame(void)
{
    if (BOOL__G__LogLinkDown != false)
    {
        BOOL__G__LogLinkDown = false;
        func__SimpleLog_Queue(SIMPLE_LOG_CHG_LINK, SIMPLE_LOG_NOTE_LINK_BACK);
    }
    func__SimpleLog_DetectChanges();
}
/* ==================== Undated clock warning persistence ==================== */
/** @brief Atomically retain one missing-clock incident without inventing a timestamp. */
static bool func__SimpleLog_ClockGapStore(void)
{
    return func__Simple_StorageWrite(SIMPLE_TIME_GAP_FILE,
        String("{\"note\":8,\"reason\":\"clock_unavailable\"}"));
}
/* ==================== Durable clock-warning intent ==================== */
/**
 * @brief Load the exact warning row staged before its first append.
 * @param char__row Output CSV row, uint32_t__day output target day independent of later timezone changes.
 * @return 1 for a staged row, 0 for the original undated marker, -1 for read/format failure.
 */
static int func__SimpleLog_ClockGapIntent(char *char__row, uint32_t *uint32_t__day)
{
    File file__in = LittleFS.open(SIMPLE_TIME_GAP_FILE, "r");
    if (!file__in || file__in.size() > SIMPLE_LOG_RAM_ROW_MAX + 96u) return -1;
    size_t size_t__size = file__in.size();
    String string__intent = file__in.readString();
    if (string__intent.length() != size_t__size) return -1;
    if (string__intent == "{\"note\":8,\"reason\":\"clock_unavailable\"}") return 0;
    const char *char__prefix = "{\"note\":8,\"reason\":\"clock_unavailable\",\"day\":";
    size_t size_t__pos = strlen(char__prefix);
    if (strncmp(string__intent.c_str(), char__prefix, size_t__pos) != 0 || size_t__size < size_t__pos + 20u) return -1;
    uint32_t uint32_t__code = 0u;
    for (uint8_t uint8_t__i = 0u; uint8_t__i < 8u; uint8_t__i++)
    {
        char char__digit = string__intent[size_t__pos++];
        if (char__digit < '0' || char__digit > '9') return -1;
        uint32_t__code = uint32_t__code * 10u + (uint32_t)(char__digit - '0');
    }
    const char *char__key = ",\"row\":\"";
    if (strncmp(string__intent.c_str() + size_t__pos, char__key, strlen(char__key)) != 0) return -1;
    size_t__pos += strlen(char__key);
    if (size_t__size < size_t__pos + 2u || strcmp(string__intent.c_str() + size_t__size - 2u, "\"}") != 0) return -1;
    size_t size_t__row = size_t__size - size_t__pos - 2u;
    if (size_t__row == 0u || size_t__row >= SIMPLE_LOG_RAM_ROW_MAX) return -1;
    memcpy(char__row, string__intent.c_str() + size_t__pos, size_t__row);
    char__row[size_t__row] = '\0';
    uint32_t uint32_t__values[SimpleLogCodec::Fields];
    if (!SimpleLogCodec::parse(char__row, uint32_t__values) ||
        uint32_t__values[0] < SIMPLE_TIME_VALID_MIN || uint32_t__values[3] != SIMPLE_LOG_NOTE_CLOCK_GAP) return -1;
    *uint32_t__day = uint32_t__code;
    return 1;
}
/* ==================== Warning-row lookup ==================== */
/** @brief Return 1 for an exact durable row, 0 when absent, -1 on unreadable/damaged history. */
static int func__SimpleLog_ClockGapFind(uint32_t uint32_t__day, const char *char__row)
{
    char char__path[SIMPLE_LOG_PATH_MAX];func__SimpleLog_PathOf(char__path, uint32_t__day);
    if (!LittleFS.exists(char__path)) return 0;
    File file__in = LittleFS.open(char__path, "r");
    SimpleLogCodec::State codec;
    uint32_t uint32_t__values[SimpleLogCodec::Fields];
    if (!file__in || !SimpleLogCodec::parse(char__row, uint32_t__values) ||
        SimpleLogCodec::begin(file__in, codec) != 1) return -1;
    bool bool__found = false;
    while (SimpleLogCodec::next(file__in, codec))
        if (memcmp(codec.value, uint32_t__values, sizeof(uint32_t__values)) == 0) bool__found = true;
    if (codec.ioError || codec.damaged) return -1;
    return bool__found ? 1 : 0;
}
/* ==================== Clock-warning delivery ==================== */
/** @brief Stage a stable warning row, then recognize or append it exactly once across reboot retries. */
static bool func__SimpleLog_ClockGapDeliver(void)
{
    char char__row[SIMPLE_LOG_RAM_ROW_MAX];uint32_t uint32_t__day = 0u;
    int int__intent = func__SimpleLog_ClockGapIntent(char__row, &uint32_t__day);
    if (int__intent < 0) return false;
    if (int__intent == 0 || func__SimpleLog_DayExpired(uint32_t__day))
    {
        uint32_t__day = UINT32_T__G__LogDayCode;
        func__SimpleLog_BuildRow(char__row, sizeof(char__row), 0u, SIMPLE_LOG_NOTE_CLOCK_GAP);
        /* A distinct incident must not adopt an identical earlier row: retry with a later clock tick. */
        if (func__SimpleLog_ClockGapFind(uint32_t__day, char__row) != 0) return false;
        char char__intent[SIMPLE_LOG_RAM_ROW_MAX + 96u];
        int int__n = snprintf(char__intent, sizeof(char__intent),
            "{\"note\":8,\"reason\":\"clock_unavailable\",\"day\":%08lu,\"row\":\"%s\"}",
            (unsigned long)uint32_t__day, char__row);
        if (int__n <= 0 || (size_t)int__n >= sizeof(char__intent) ||
            !func__Simple_StorageWrite(SIMPLE_TIME_GAP_FILE, String(char__intent))) return false;
    }
    int int__found = func__SimpleLog_ClockGapFind(uint32_t__day, char__row);
    if (int__found != 0) return int__found == 1;
    if (!func__SimpleLog_PrepareDayFile(uint32_t__day) ||
        !func__SimpleLog_AppendRow(uint32_t__day, char__row)) return false;
    if (uint32_t__day == UINT32_T__G__LogDayCode && UINT16_T__G__LogRowsToday < 0xFFFFu)
        UINT16_T__G__LogRowsToday++;
    return func__SimpleLog_ClockGapFind(uint32_t__day, char__row) == 1;
}
/* ==================== Clock warning and recovery ==================== */
/** @brief Warn once after 40 boot seconds; retain the incident until a durable dated row exists. */
static void func__SimpleLog_ClockGapTick(void)
{
    uint32_t uint32_t__nowMs = (uint32_t)millis();
    bool bool__ready = func__Simple_TimeBootReady();
    if (!bool__ready && (uint32_t)(uint32_t__nowMs - UINT32_T__G__TimeBootMs) >= SIMPLE_TIME_WARN_MS)
        BOOL__G__LogClockGap = true;
    if (!BOOL__G__LogClockGap) return;
    if (BOOL__G__LogClockRetryArmed &&
        (uint32_t)(uint32_t__nowMs - UINT32_T__G__LogClockRetryMs) < SIMPLE_TIME_WARN_RETRY_MS) return;
    BOOL__G__LogClockRetryArmed = true;
    UINT32_T__G__LogClockRetryMs = uint32_t__nowMs;
    if (!BOOL__G__LogClockGapStored)
    {
        BOOL__G__LogClockGapStored = func__SimpleLog_ClockGapStore();
        if (!BOOL__G__LogClockGapStored) func__SimpleLog_FaultRaise();
    }
    if (!bool__ready || !BOOL__G__FsOk) return;
    if (!BOOL__G__LogClockGapEmitted)
    {
        /* Do not put repeated warning copies in the volatile fallback ring. */
        func__SimpleLog_DrainRam();
        if (UINT8_T__G__LogRamCount != 0u || !func__SimpleLog_ResolveDay(true)) return;
        if (!BOOL__G__LogClockGapStored || !func__SimpleLog_ClockGapDeliver()) return;
        BOOL__G__LogClockGapEmitted = true;
    }
    if (LittleFS.exists(SIMPLE_TIME_GAP_FILE) && !LittleFS.remove(SIMPLE_TIME_GAP_FILE))
    {
        func__SimpleLog_FaultRaise();
        return;
    }
    BOOL__G__LogClockGap = false;
    BOOL__G__LogClockGapStored = false;
    BOOL__G__LogClockGapEmitted = false;
    BOOL__G__LogClockRetryArmed = false;
}
static void func__SimpleLog_Tick(void)
{
    uint32_t uint32_t__nowMs;
    func__SimpleLog_ClockGapTick();
    /* Do not open a stale day's file or consume events before clock recovery. */
    if (!func__Simple_TimeBootReady()) return;
    (void)func__SimpleLog_ResolveDay(false);
    if (BOOL__G__LogBootRowPending)
    {
        UINT32_T__G__LogSessionStartMs = (uint32_t)millis();
        /* A restored history already witnesses this device; quiet battery wakes are silent. */
        if (BOOL__G__LogHasPrev && BOOL__G__LogRestoredPrev && !BOOL__G__LogUpdatePending)
        {
            BOOL__G__LogBootRowPending = false;
        }
        else
        {
            uint16_t uint16_t__mask = (uint16_t)(SIMPLE_LOG_CHG_BOOT | UINT16_T__G__LogPendingMask);
            if (BOOL__G__LogUpdatePending)
            {
                uint16_t__mask = (uint16_t)(uint16_t__mask | SIMPLE_LOG_CHG_UPDATE);
                UINT32_T__G__LogLastRowMs = 0u;
                BOOL__G__LogLastRowValid = false;
                UINT32_T__G__LogLastStepMs = 0u;
                BOOL__G__LogLastStepValid = false;
                BOOL__A__LogForceRow = true;
            }
            uint8_t uint8_t__note = UINT8_T__G__LogPendingNote;
            if ((uint8_t__note == SIMPLE_LOG_NOTE_NONE) && (UINT8_T__G__LogPrevNote != 0u))
            {
                uint8_t__note = SIMPLE_LOG_NOTE_LOW_STOP;
            }
            if (func__SimpleLog_WriteRow(uint16_t__mask, uint8_t__note))
            {
                BOOL__G__LogBootRowPending = false;
                BOOL__G__LogUpdatePending = false;
            }
            BOOL__A__LogForceRow = false;
        }
    }
    func__SimpleLog_FlushPending();
    uint32_t__nowMs = (uint32_t)millis();
    /*
 * [EN] rows waiting in RAM go back to their day files as soon as the flash
 * takes writes again, without waiting for the next event.
 */
    if ((BOOL__G__FsOk != false) && (UINT8_T__G__LogRamCount != 0u))
    {
        uint32_t uint32_t__sinceDrainMs = uint32_t__nowMs - UINT32_T__G__LogLastDrainMs;
        if ((BOOL__G__LogDrainWait == false) ||
            (uint32_t__sinceDrainMs >= SIMPLE_LOG_DRAIN_RETRY_MS))
        {
            func__SimpleLog_DrainRam();
        }
    }
    if (BOOL__G__LogLinkDown == false)
    {
        bool bool__silent;
        if (BOOL__G__TlmSeen != false)
        {
            bool__silent = ((uint32_t)(uint32_t__nowMs - UINT32_T__G__LastTlmMs) >
                            SIMPLE_LOG_LINK_TIMEOUT_MS);
        }
        else
        {
            bool__silent = (BOOL__G__LogBootRowPending == false) &&
                           ((uint32_t)(uint32_t__nowMs - UINT32_T__G__LogSessionStartMs) >
                            SIMPLE_LOG_LINK_TIMEOUT_MS);
        }
        if (bool__silent != false)
        {
            BOOL__G__LogLinkDown = true;
            func__SimpleLog_Queue(SIMPLE_LOG_CHG_LINK, SIMPLE_LOG_NOTE_LINK_LOST);
        }
    }
    if (BOOL__G__TimeValid)
    {
        uint32_t uint32_t__nowSec = func__Simple_NowSec();
        if ((UINT32_T__G__LogLastBeatSec < SIMPLE_TIME_VALID_MIN) ||
            (UINT32_T__G__LogLastBeatSec > uint32_t__nowSec))
        {
            UINT32_T__G__LogLastBeatSec = uint32_t__nowSec;
        }
        uint32_t uint32_t__silentSec = uint32_t__nowSec - UINT32_T__G__LogLastBeatSec;
        if (uint32_t__silentSec >= (SIMPLE_LOG_HEARTBEAT_MS / 1000u))
        {
            func__SimpleLog_Queue(0u, SIMPLE_LOG_NOTE_HEARTBEAT);
        }
    }
    else if (BOOL__G__LogLastRowValid &&
             ((uint32_t)(uint32_t__nowMs - UINT32_T__G__LogLastRowMs) >= SIMPLE_LOG_HEARTBEAT_MS))
    {
        func__SimpleLog_Queue(0u, SIMPLE_LOG_NOTE_HEARTBEAT);
    }
}
static void func__SimpleLog_Begin(void)
{
    BOOL__G__LogClockGapStored = BOOL__G__FsOk && LittleFS.exists(SIMPLE_TIME_GAP_FILE);
    BOOL__G__LogClockGap = BOOL__G__LogClockGapStored;
    BOOL__G__LogClockGapEmitted = false;
    BOOL__G__LogClockRetryArmed = false;
    UINT8_T__G__LogWriteFault = 0u;
    UINT16_T__G__LogDroppedRows = 0u;
    BOOL__G__LogDayFileReady = false;
    if (BOOL__G__FsOk == false)
    {
        return;
    }
    (void)func__SimpleLog_ScanDays(true);
    /*
 * [EN] A panel updated from an older version may still carry the helper file
 * that used to hold the last state. The log rows are the only memory now, so
 * the leftover is removed once and never written again.
 */
    if (LittleFS.exists(SIMPLE_LOG_LAST_PATH) != false)
    {
        (void)LittleFS.remove(SIMPLE_LOG_LAST_PATH);
    }
    func__SimpleLog_RestoreFromLastRow();
    func__SimpleLog_FwCheck();
}
/**
 * @brief  [EN] Record one state row unconditionally when the user presses
 *              Refresh, and zero only the log timers so every log window
 *              restarts from this row (user order 2026-10-28).
* @return bool stored /
 */
static bool func__SimpleLog_SnapshotNow(void)
{
    uint32_t uint32_t__nowMs;
    uint16_t uint16_t__mask;
    bool bool__stored;
    uint32_t__nowMs = (uint32_t)millis();
    uint16_t__mask = UINT16_T__G__LogPendingMask;
    UINT32_T__G__LogLastRowMs = 0u;
    BOOL__G__LogLastRowValid = false;
    UINT32_T__G__LogLastStepMs = 0u;
    BOOL__G__LogLastStepValid = false;
    UINT32_T__G__LogMainsQueuedMs = 0u;
    BOOL__G__LogMainsQueuedValid = false;
    UINT32_T__G__LogLastScanMs = 0u;
    BOOL__G__LogScanValid = false;
    if (BOOL__G__TlmSeen == false)
    {
        UINT32_T__G__LogSessionStartMs = uint32_t__nowMs;
    }
    UINT16_T__G__LogPendingMask = 0u;
    UINT8_T__G__LogPendingNote = SIMPLE_LOG_NOTE_NONE;
    BOOL__A__LogForceRow = true;
    bool__stored = func__SimpleLog_WriteRow(uint16_t__mask, SIMPLE_LOG_NOTE_MANUAL);
    BOOL__A__LogForceRow = false;
    UINT32_T__G__LogLastScanMs = 0u;
    BOOL__G__LogScanValid = false;
    return bool__stored;
}
/*
 * [EN] Where does the window of the newest rows start? It walks BACKWARD from
 * the end of the file, so the buffer limit is spent on the NEWEST rows.
 */
static uint32_t func__SimpleLog_TailStart(File &file__day,
                                          uint32_t uint32_t__size,
                                          uint16_t uint16_t__maxRows,
                                          size_t size_t__budget)
{
    uint32_t uint32_t__offset = uint32_t__size;
    uint32_t uint32_t__lines = 0u;
    uint32_t uint32_t__bytes = 0u;
    bool bool__cutMidRow = false;
    while (uint32_t__offset > 0u)
    {
        int int__ch;
        uint32_t__offset--;
        if (file__day.seek(uint32_t__offset) == false)
        {
            return 0u;
        }
        int__ch = file__day.read();
        if (int__ch < 0)
        {
            return 0u;
        }
        uint32_t__bytes++;
        if ((int__ch == '\n') && (uint32_t__bytes > 1u))
        {
            uint32_t__lines++;
            if (uint32_t__lines >= (uint32_t)uint16_t__maxRows)
            {
                uint32_t__offset++;
                return uint32_t__offset;
            }
        }
        if (uint32_t__bytes >= (uint32_t)size_t__budget)
        {
            bool__cutMidRow = true;
            break;
        }
    }
    if ((bool__cutMidRow != false) && (uint32_t__offset > 0u))
    {
        while (uint32_t__offset < uint32_t__size)
        {
            int int__ch;
            if (file__day.seek(uint32_t__offset) == false)
            {
                return 0u;
            }
            int__ch = file__day.read();
            uint32_t__offset++;
            if (int__ch == '\n')
            {
                break;
            }
        }
    }
    return uint32_t__offset;
}
/*
 * [EN] The newest rows that never reached the flash, straight from the RAM ring.
 * If filterDay is true only rows belonging to uint32_t__dayCode are copied,
 * so an older day never borrows today's pending rows.
 */
static size_t func__SimpleLog_TailRamFiltered(char *char__ptr_out, size_t size_t__outSize,
                                              uint16_t uint16_t__maxLines,
                                              uint32_t uint32_t__dayCode, bool bool__filterDay)
{
    size_t size_t__used = 0u;
    uint8_t uint8_t__start;
    uint8_t uint8_t__count = UINT8_T__G__LogRamCount;
    uint8_t uint8_t__item;
    uint8_t uint8_t__matching = 0u;
    uint8_t uint8_t__skip = 0u;
    uint8_t uint8_t__seen = 0u;
    if (uint8_t__count == 0u)
    {
        return 0u;
    }
    uint8_t__start = (uint8_t)((UINT8_T__G__LogRamHead + SIMPLE_LOG_RAM_ROWS - uint8_t__count) % SIMPLE_LOG_RAM_ROWS);
    /*
 * [EN] Count the rows of the requested day first, then skip the oldest ones
 * so the buffer always carries the NEWEST matching rows.
 */
    for (uint8_t__item = 0u; uint8_t__item < uint8_t__count; uint8_t__item++)
    {
        uint8_t uint8_t__slot = (uint8_t)((uint8_t__start + uint8_t__item) % SIMPLE_LOG_RAM_ROWS);
        if ((bool__filterDay == false) ||
            (func__SimpleLog_RowDayCode(CHAR__G__LogRamRow[uint8_t__slot]) == uint32_t__dayCode))
        {
            uint8_t__matching++;
        }
    }
    if ((uint16_t)uint8_t__matching > uint16_t__maxLines)
    {
        uint8_t__skip = (uint8_t)((uint16_t)uint8_t__matching - uint16_t__maxLines);
    }
    for (uint8_t__item = 0u; uint8_t__item < uint8_t__count; uint8_t__item++)
    {
        uint8_t uint8_t__slot = (uint8_t)((uint8_t__start + uint8_t__item) % SIMPLE_LOG_RAM_ROWS);
        size_t size_t__len;
        if ((bool__filterDay != false) &&
            (func__SimpleLog_RowDayCode(CHAR__G__LogRamRow[uint8_t__slot]) != uint32_t__dayCode))
        {
            continue;
        }
        if (uint8_t__seen < uint8_t__skip)
        {
            uint8_t__seen++;
            continue;
        }
        size_t__len = strlen(CHAR__G__LogRamRow[uint8_t__slot]);
        if ((size_t__used + size_t__len + 2u) >= size_t__outSize)
        {
            break;
        }
        (void)memcpy(&char__ptr_out[size_t__used], CHAR__G__LogRamRow[uint8_t__slot], size_t__len);
        size_t__used += size_t__len;
        char__ptr_out[size_t__used] = '\n';
        size_t__used++;
        char__ptr_out[size_t__used] = '\0';
    }
    return size_t__used;
}
static size_t func__SimpleLog_TailRam(char *char__ptr_out, size_t size_t__outSize,
                                      uint16_t uint16_t__maxLines)
{
    return func__SimpleLog_TailRamFiltered(char__ptr_out, size_t__outSize,
                                           uint16_t__maxLines, 0u, false);
}
/*
 * [EN] With no day file at all the RAM ring is the only history - but only when
 * a write really failed; an empty day must stay empty.
 */
static size_t func__SimpleLog_TailRamOnly(char *char__ptr_out, size_t size_t__outSize,
                                          uint16_t uint16_t__maxLines, bool bool__isToday)
{
    if ((UINT8_T__G__LogWriteFault == 0u) || (bool__isToday == false))
    {
        return 0u;
    }
    return func__SimpleLog_TailRamFiltered(char__ptr_out, size_t__outSize,
                                           uint16_t__maxLines,
                                           func__SimpleLog_TodayCode(), true);
}
static size_t func__SimpleLog_TailRows(File &file__day, char *char__ptr_out,
                                       size_t size_t__outSize, uint16_t uint16_t__maxLines)
{
    size_t size_t__used = 0u;
    SimpleLogCodec::State codec;
    const int int__kind = SimpleLogCodec::begin(file__day, codec);
    if (int__kind == 0)
    {
        /* [EN] Legacy text day: read it exactly as before. */
        const uint32_t uint32_t__size = (uint32_t)file__day.size();
        const uint32_t uint32_t__start = func__SimpleLog_TailStart(file__day, uint32_t__size,
                                                                   uint16_t__maxLines,
                                                                   size_t__outSize - 2u);
        if (file__day.seek(uint32_t__start) == false)
        {
            return 0u;
        }
        while (file__day.available())
        {
            String string__line = file__day.readStringUntil('\n');
            size_t size_t__len;
            string__line.trim();
            if ((string__line.length() == 0u) || (string__line[0] == '#'))
            {
                continue;
            }
            size_t__len = (size_t)string__line.length();
            if ((size_t__used + size_t__len + 2u) >= size_t__outSize)
            {
                break;
            }
            (void)memcpy(&char__ptr_out[size_t__used], string__line.c_str(), size_t__len);
            size_t__used += size_t__len;
            char__ptr_out[size_t__used] = '\n';
            size_t__used++;
            char__ptr_out[size_t__used] = '\0';
        }
        return size_t__used;
    }
    if (int__kind != 1)
    {
        return 0u;
    }
    /* [EN] Two passes over the day: count the records, then emit the newest
       ones into the caller's buffer. No per-day RAM buffer is allocated. */
    {
        uint32_t uint32_t__total = 0u;
        while (SimpleLogCodec::next(file__day, codec))
        {
            uint32_t__total++;
        }
        if (codec.ioError)
        {
            func__SimpleLog_FaultRaise();
            return 0u;
        }
        {
            const uint32_t uint32_t__skip =
                (uint32_t__total > (uint32_t)uint16_t__maxLines)
                    ? (uint32_t__total - (uint32_t)uint16_t__maxLines)
                    : 0u;
            uint32_t uint32_t__index = 0u;
            (void)file__day.seek(0u);
            if (SimpleLogCodec::begin(file__day, codec) != 1)
            {
                return 0u;
            }
            while (SimpleLogCodec::next(file__day, codec))
            {
                char char__line[SIMPLE_LOG_RAM_ROW_MAX];
                size_t size_t__len;
                if (uint32_t__index < uint32_t__skip)
                {
                    uint32_t__index++;
                    continue;
                }
                uint32_t__index++;
                size_t__len = SimpleLogCodec::text(codec, char__line, sizeof(char__line));
                while ((size_t__len > 0u) &&
                       ((char__line[size_t__len - 1u] == '\n') ||
                        (char__line[size_t__len - 1u] == '\r')))
                {
                    size_t__len--;
                }
                if (size_t__len == 0u)
                {
                    continue;
                }
                if ((size_t__used + size_t__len + 2u) >= size_t__outSize)
                {
                    break;
                }
                (void)memcpy(&char__ptr_out[size_t__used], char__line, size_t__len);
                size_t__used += size_t__len;
                char__ptr_out[size_t__used] = '\n';
                size_t__used++;
                char__ptr_out[size_t__used] = '\0';
            }
        }
    }
    return size_t__used;
}
static size_t func__SimpleLog_Tail(char *char__ptr_out, size_t size_t__outSize,
                                   uint32_t uint32_t__dayCode, uint16_t uint16_t__maxLines)
{
    char char__ptr_path[SIMPLE_LOG_PATH_MAX];
    size_t size_t__used = 0u;
    uint32_t uint32_t__chosen = uint32_t__dayCode;
    bool bool__isToday;
    if ((char__ptr_out == NULL) || (size_t__outSize < 2u))
    {
        return 0u;
    }
    char__ptr_out[0] = '\0';
    bool__isToday = ((uint32_t__dayCode == SIMPLE_LOG_DAY_AUTO) ||
                     (uint32_t__dayCode == 0u) ||
                     (uint32_t__dayCode == func__SimpleLog_TodayCode()));
    if (BOOL__G__FsOk == false)
    {
        return func__SimpleLog_TailRam(char__ptr_out, size_t__outSize,
                                       uint16_t__maxLines);
    }
    if ((uint32_t__chosen == SIMPLE_LOG_DAY_AUTO) || (uint32_t__chosen == 0u))
    {
        uint32_t__chosen = func__SimpleLog_TodayCode();
        func__SimpleLog_PathOf(char__ptr_path, uint32_t__chosen);
        if (LittleFS.exists(char__ptr_path) == false)
        {
            /* [EN] no file for today yet: read the newest day that exists, after
               a real scan (a cache left over from the boot may be empty). */
            if ((UINT8_T__G__LogIndexCount == 0u) || (BOOL__G__LogScanValid == false))
            {
                (void)func__SimpleLog_ScanDays(true);
            }
            if (UINT8_T__G__LogIndexCount == 0u)
            {
                return func__SimpleLog_TailRamOnly(char__ptr_out, size_t__outSize,
                                                   uint16_t__maxLines, bool__isToday);
            }
            uint32_t__chosen = UINT32_T__G__LogIndexDay[UINT8_T__G__LogIndexCount - 1u];
        }
    }
    else if (uint32_t__chosen == SIMPLE_LOG_DAY_ZERO)
    {
        uint32_t__chosen = 0u;
    }
    func__SimpleLog_PathOf(char__ptr_path, uint32_t__chosen);
    if (LittleFS.exists(char__ptr_path) == false)
    {
        return func__SimpleLog_TailRamOnly(char__ptr_out, size_t__outSize,
                                          uint16_t__maxLines, bool__isToday);
    }
    {
        File file__day = LittleFS.open(char__ptr_path, "r");
        if (!file__day)
        {
            return func__SimpleLog_TailRamOnly(char__ptr_out, size_t__outSize,
                                              uint16_t__maxLines, bool__isToday);
        }
        if ((uint32_t)file__day.size() == 0u)
        {
            file__day.close();
            return func__SimpleLog_TailRamOnly(char__ptr_out, size_t__outSize,
                                              uint16_t__maxLines, bool__isToday);
        }
        size_t__used = func__SimpleLog_TailRows(file__day, char__ptr_out,
                                               size_t__outSize, uint16_t__maxLines);
        file__day.close();
    }
    /*
 * [EN] the rows that failed to reach the flash are newer than everything in
 * the file, so they are appended, not substituted - but only the rows
 * that belong to the day being read.
 */
    if ((UINT8_T__G__LogWriteFault != 0u) && (UINT8_T__G__LogRamCount != 0u) &&
        ((size_t__used + 2u) < size_t__outSize))
    {
        size_t__used += func__SimpleLog_TailRamFiltered(&char__ptr_out[size_t__used],
                                                       size_t__outSize - size_t__used,
                                                       uint16_t__maxLines,
                                                       uint32_t__chosen, true);
    }
    return size_t__used;
}
static uint8_t func__SimpleLog_Clear(void)
{
    if (BOOL__G__FsOk && LittleFS.exists(SIMPLE_TIME_GAP_FILE) && !LittleFS.remove(SIMPLE_TIME_GAP_FILE))
    { func__SimpleLog_FaultRaise(); return 0u; }
    BOOL__G__LogClockGap = false;
    BOOL__G__LogClockGapStored = false;
    BOOL__G__LogClockGapEmitted = false;
    BOOL__G__LogClockRetryArmed = false;
    char char__ptr_path[SIMPLE_LOG_PATH_MAX];
    uint8_t uint8_t__slot;
    uint8_t uint8_t__removed = 0u;
    uint8_t uint8_t__pass;
    if (BOOL__G__FsOk == false)
    {
        UINT16_T__G__LogRowsToday = 0u;
        BOOL__G__LogDayFull = false;
        return 0u;
    }
    /*
 * [EN] The folder is scanned in passes, so EVERY day file goes - also the
 * ones an old index had forgotten, and also more than one cache page.
 */
    for (uint8_t__pass = 0u; uint8_t__pass < 8u; uint8_t__pass++)
    {
        uint8_t uint8_t__passRemoved = 0u;
        (void)func__SimpleLog_ScanDays(true);
        if (UINT8_T__G__LogIndexCount == 0u)
        {
            break;
        }
        for (uint8_t__slot = 0u; uint8_t__slot < UINT8_T__G__LogIndexCount; uint8_t__slot++)
        {
            func__SimpleLog_PathOf(char__ptr_path, UINT32_T__G__LogIndexDay[uint8_t__slot]);
            if (LittleFS.remove(char__ptr_path))
            {
                if (uint8_t__removed < 0xFFu)
                {
                    uint8_t__removed++;
                }
                uint8_t__passRemoved++;
            }
        }
        if (uint8_t__passRemoved == 0u)
        {
            break;
        }
    }
    if (func__SimpleLog_ScanDays(true) != 0u) { func__SimpleLog_FaultRaise(); return uint8_t__removed; }
    UINT8_T__G__LogRamHead = 0u;
    UINT8_T__G__LogRamCount = 0u;
    (void)LittleFS.remove(SIMPLE_LOG_INDEX_PATH);
    (void)LittleFS.remove(SIMPLE_LOG_LAST_PATH);
    UINT8_T__G__LogIndexCount = 0u;
    BOOL__G__LogScanValid = false;
    UINT32_T__G__LogDayCode = 0xFFFFFFFFu;
    UINT16_T__G__LogRowsToday = 0u;
    BOOL__G__LogDayFull = false;
    BOOL__G__LogMarkerDone = false;
    BOOL__G__LogDayFileReady = false;
    BOOL__G__LogDrainWait = false;
    UINT8_T__G__LogWriteFault = 0u;
    UINT16_T__G__LogDroppedRows = 0u;
    return uint8_t__removed;
}
static size_t func__SimpleLog_Days(char *char__ptr_out, size_t size_t__outSize)
{
    size_t size_t__used = 0u;
    uint8_t uint8_t__slot;
    if ((char__ptr_out == NULL) || (size_t__outSize < 4u))
    {
        return 0u;
    }
    char__ptr_out[0] = '\0';
    if (BOOL__G__FsOk == false)
    {
        if (size_t__outSize >= 12u)
        {
            int int__ramWritten = snprintf(char__ptr_out, size_t__outSize, "%08lu",
                                           (unsigned long)func__SimpleLog_TodayCode());
            return (int__ramWritten > 0) ? (size_t)int__ramWritten : 0u;
        }
        return 0u;
    }
    (void)func__SimpleLog_ScanDays(false);
    for (uint8_t__slot = 0u; uint8_t__slot < UINT8_T__G__LogIndexCount; uint8_t__slot++)
    {
        int int__written = snprintf(&char__ptr_out[size_t__used],
                                    size_t__outSize - size_t__used,
                                    "%s%08lu",
                                    (size_t__used == 0u) ? "" : " ",
                                    (unsigned long)UINT32_T__G__LogIndexDay[uint8_t__slot]);
        if (int__written <= 0)
        {
            break;
        }
        size_t__used += (size_t)int__written;
        if (size_t__used >= (size_t__outSize - 12u))
        {
            break;
        }
    }
    return size_t__used;
}
/* ==================== Filesystem listing ==================== */
/**
 * @brief Append one exact root filename as JSON, with bounded pagination.
 * @param char__ptr_out Output buffer, size_t__cap Capacity, size_t__ptr_used Cursor.
 * @param char__ptr_name Root filename, uint32_t__size File bytes.
 * @return bool False if the entry cannot fit with the reserved JSON trailer.
 */
static bool func__SimpleLog_FsEntry(char *char__ptr_out, size_t size_t__cap,
                                   size_t *size_t__ptr_used, const char *char__ptr_name,
                                   uint32_t uint32_t__size, bool bool__comma)
{
    size_t size_t__need = 48u;
    const unsigned char *uint8_t__ptr_ch = (const unsigned char *)char__ptr_name;
    while (*uint8_t__ptr_ch != 0u)
    {
        size_t__need += (*uint8_t__ptr_ch < 0x20u) ? 6u :
                        ((*uint8_t__ptr_ch == '"' || *uint8_t__ptr_ch == '\\') ? 2u : 1u);
        uint8_t__ptr_ch++;
    }
    if ((*size_t__ptr_used + size_t__need + 128u) >= size_t__cap) return false;
    *size_t__ptr_used += (size_t)snprintf(char__ptr_out + *size_t__ptr_used,
        size_t__cap - *size_t__ptr_used, "%s{\"name\":\"", bool__comma ? "," : "");
    uint8_t__ptr_ch = (const unsigned char *)char__ptr_name;
    while (*uint8_t__ptr_ch != 0u)
    {
        unsigned char uint8_t__ch = *uint8_t__ptr_ch++;
        if (uint8_t__ch < 0x20u)
        {
            *size_t__ptr_used += (size_t)snprintf(char__ptr_out + *size_t__ptr_used,
                size_t__cap - *size_t__ptr_used, "\\u%04x", (unsigned int)uint8_t__ch);
        }
        else
        {
            if (uint8_t__ch == '"' || uint8_t__ch == '\\') char__ptr_out[(*size_t__ptr_used)++] = '\\';
            char__ptr_out[(*size_t__ptr_used)++] = (char)uint8_t__ch;
        }
    }
    *size_t__ptr_used += (size_t)snprintf(char__ptr_out + *size_t__ptr_used,
        size_t__cap - *size_t__ptr_used, "\",\"size\":%lu}", (unsigned long)uint32_t__size);
    return true;
}
/**
 * @brief List logs publicly, all root files for an authenticated admin; never file contents.
 * @param char__ptr_out JSON buffer, size_t__outSize Capacity.
 * @param bool__all Include settings filenames, uint16_t__offset Pagination cursor.
 * @return size_t Complete JSON byte count, or zero when the buffer is too small.
 */
static size_t func__SimpleLog_FsStatusJson(char *char__ptr_out, size_t size_t__outSize,
                                         bool bool__all = false, uint16_t uint16_t__offset = 0u)
{
    uint32_t uint32_t__total = 0u, uint32_t__used = 0u, uint32_t__sum = 0u;
    uint32_t uint32_t__seen = 0u, uint32_t__shown = 0u, uint32_t__more = 0u;
    size_t size_t__used = 0u;
    bool bool__full = false;
    if (!char__ptr_out || size_t__outSize < 256u) return 0u;
    char__ptr_out[0] = '\0';
    if (BOOL__G__FsOk)
    {
#if defined(ESP32)
        uint32_t__total = (uint32_t)LittleFS.totalBytes();
        uint32_t__used = (uint32_t)LittleFS.usedBytes();
#else
        FSInfo fsInfo__stat;
        if (LittleFS.info(fsInfo__stat))
        {
            uint32_t__total = (uint32_t)fsInfo__stat.totalBytes;
            uint32_t__used = (uint32_t)fsInfo__stat.usedBytes;
        }
#endif
    }
    int int__n = snprintf(char__ptr_out, size_t__outSize,
        "{\"fs\":%u,\"mountFail\":%u,\"total\":%lu,\"used\":%lu,\"reclaimed\":%u,\"files\":[",
        BOOL__G__FsOk ? 1u : 0u, BOOL__G__FsMountFailed ? 1u : 0u,
        (unsigned long)uint32_t__total, (unsigned long)uint32_t__used,
        (unsigned int)UINT16_T__G__LogReclaimed);
    if (int__n <= 0 || (size_t)int__n >= size_t__outSize) return 0u;
    size_t__used = (size_t)int__n;
    if (BOOL__G__FsOk)
    {
#if defined(ESP32)
        File file__root = LittleFS.open("/", "r");
        File file__entry = file__root ? file__root.openNextFile() : File();
        while (file__entry)
        {
            String string__raw = file__entry.name();
            uint32_t uint32_t__size = (uint32_t)file__entry.size();
            bool bool__file = !file__entry.isDirectory();
#else
        Dir dir__root = LittleFS.openDir("/");
        while (dir__root.next())
        {
            String string__raw = dir__root.fileName();
            uint32_t uint32_t__size = (uint32_t)dir__root.fileSize();
            bool bool__file = true;
#endif
            char char__path[256];
            uint32_t uint32_t__day = 0u;
            if (bool__file && func__SimpleLog_ToRootPath(string__raw.c_str(), char__path, sizeof(char__path)) &&
                strchr(char__path + 1, '/') == NULL && (bool__all || func__SimpleLog_DayFromName(char__path, &uint32_t__day)))
            {
                uint32_t__sum += uint32_t__size;
                if (uint32_t__seen++ >= uint16_t__offset)
                {
                    if (!bool__full && uint32_t__shown < 32u &&
                        func__SimpleLog_FsEntry(char__ptr_out, size_t__outSize, &size_t__used,
                                                char__path, uint32_t__size, uint32_t__shown != 0u))
                        uint32_t__shown++;
                    else { bool__full = true; uint32_t__more++; }
                }
            }
#if defined(ESP32)
            file__entry.close();
            file__entry = file__root.openNextFile();
#endif
        }
#if defined(ESP32)
        file__root.close();
#endif
    }
    int__n = snprintf(char__ptr_out + size_t__used, size_t__outSize - size_t__used,
        "],\"fileBytes\":%lu,\"more\":%lu,\"count\":%lu,\"next\":%ld,\"free\":%lu}",
        (unsigned long)uint32_t__sum, (unsigned long)uint32_t__more, (unsigned long)uint32_t__seen,
        (long)((uint32_t__more && uint32_t__shown) ? (int32_t)(uint16_t__offset + uint32_t__shown) : -1),
        (unsigned long)((uint32_t__used < uint32_t__total) ? uint32_t__total - uint32_t__used : 0u));
    if (int__n <= 0 || (size_t)int__n >= size_t__outSize - size_t__used) return 0u;
    return size_t__used + (size_t)int__n;
}
static void func__SimpleLog_ResetStateAfterFormat(void)
{
    SIMPLE_LOG__G__ChargeCandidate[0].active = false;
    SIMPLE_LOG__G__ChargeCandidate[1].active = false;
    BOOL__G__LogClockGap = false;
    BOOL__G__LogClockGapStored = false;
    BOOL__G__LogClockGapEmitted = false;
    BOOL__G__LogClockRetryArmed = false;
    UINT8_T__G__LogIndexCount = 0u;
    BOOL__G__LogScanValid = false;
    UINT32_T__G__LogDayCode = 0xFFFFFFFFu;
    UINT16_T__G__LogRowsToday = 0u;
    BOOL__G__LogDayFull = false;
    BOOL__G__LogMarkerDone = false;
    BOOL__G__LogDayFileReady = false;
    UINT8_T__G__LogRamHead = 0u;
    UINT8_T__G__LogRamCount = 0u;
    BOOL__G__LogDrainWait = false;
    UINT8_T__G__LogWriteFault = 0u;
    UINT16_T__G__LogDroppedRows = 0u;
}
