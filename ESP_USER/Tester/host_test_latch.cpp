/* host_test_latch.cpp - تست هاست صف ریست قفل‌های پنل ساده
   فقط فارسی - مثل بقیهٔ این پوشه

   چرا این فایل: کارت «ریست قفل‌ها» یک مسیر نوشتن تازه به پنل اضافه کرده
   (صف اسلات + فریم SET_PARAM + پژواک REPORT + NAK). هیچ تستی این مسیر را
   نگه نمی‌داشت و اشتباه در چیدمان فریم یا CRC فقط روی برد و با تأخیر
   معلوم می‌شد. اینجا همان توابع خود برنامه (`simple_link.h`، بدون کپی)
   روی PC صدا زده می‌شوند و بایت‌به‌بایت بررسی می‌شوند.

   چه چیزهایی ثابت می‌شود:
   - صف: درخواست تکراری ادغام می‌شود و شناسهٔ بیرون بازه رد می‌شود.
   - فاصلهٔ ارسال: تا نرسیدن SIMPLE_SLOT_TX_GAP_MS هیچ فریمی نمی‌رود.
   - فریم: SOF، نسخه، نوع ۰x01، طول ۵، شناسه، مقدار ۳۲بیتی LE و CRC16 LE.
   - پژواک REPORT: مقدار اعمال‌شده ثبت و خانهٔ همان درخواست آزاد می‌شود.
   - NAK: شناسه و کد ثبت می‌شوند و خانهٔ صف دست نمی‌خورد.
   - پارامترهای عادی (شناسهٔ ۵) دست‌نخورده از مسیر قبلی می‌روند.
   - سناریوی ۵ در مسیر واقعی: اول شمارنده‌ها، بعد قفل؛ پنل فقط پس از پژواک
     تازهٔ شناسهٔ هدف و دریافت پاسخ‌های لازم موفقیت اعلام می‌کند.

   اجرا: bash ESP_USER/Tester/run_simple_tests.sh            */

#include "stub_arduino.h"
#include "stub_web_server.h"

/* خود اسکچ این typedef را انتخاب می‌کند (شاخهٔ ESP8266). اینجا همان شاخه با
   شیم سیمولاتور انتخاب می‌شود تا هدرها بدون تغییر برنامه کامپایل شوند. */
typedef ESP8266WebServer esp_web_server_t;

#include "../simple_config.h"
#include "../simple_state.h"
#include "../simple_panel.h"
#include "../simple_link.h"
#include "../simple_auth.h"
#include "../simple_theme.h"
#include "../simple_diag.h"
#include "../simple_http.h"

#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <string>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

/*
 * [EN] The day file now holds CRC-protected records, so the tests that used to
 * read raw CSV must decode first. This helper is the test's own reader: it
 * turns a day file into the CSV text the panel and the download get.
 */
static std::string func__T_DayText(const char *char__ptr_path)
{
    std::string string__out;
    File file__day = LittleFS.open(char__ptr_path, "r");
    if (!file__day) { return string__out; }
    SimpleLogCodec::State codec;
    const int int__kind = SimpleLogCodec::begin(file__day, codec);
    if (int__kind == 1) {
        char char__row[SIMPLE_LOG_RAM_ROW_MAX];
        while (SimpleLogCodec::next(file__day, codec)) {
            const size_t size_t__len = SimpleLogCodec::text(codec, char__row, sizeof(char__row));
            if (size_t__len > 0u) { string__out.append(char__row, size_t__len); }
        }
    } else if (int__kind == 0) {
        (void)file__day.seek(0u);
        while (file__day.available() > 0) {
            string__out += file__day.readStringUntil('\n').c_str();
            string__out += "\n";
        }
    }
    file__day.close();
    return string__out;
}
/* ==================== نمونه‌های سراسری استاب‌ها ==================== */
SimSerialLink Serial;
SimWiFi WiFi;
SimEsp ESP;
SimLittleFS LittleFS;
static bool BOOL__T__FormatFail = false;
static bool BOOL__T__FormatNoErase = false;
static bool BOOL__T__MountFail = false;
static bool BOOL__T__SettingsWriteFail = false;
static bool BOOL__T__RemoveFail = false;
static bool BOOL__T__CredentialRenameFail = false;
static bool BOOL__T__CredentialReadFail = false;
static bool BOOL__T__CredentialOpenFail = false;
static bool BOOL__T__ChartJournalOpenFail = false;
static bool BOOL__T__ChartJournalReadFail = false;
static unsigned UINT__T__ChartReadFailureCountdown = 0u;
static unsigned UINT__T__ChartSnapshotWrites = 0u;

/* فایل‌سیستم تست در /tmp نگه داشته می‌شود تا مسیر ذخیره و بازیابی هم بررسی شود. */
static std::string func__T_FsPath(const char *char__ptr_path)
{
    const char *char__ptr_name = (char__ptr_path[0] == '/') ? (char__ptr_path + 1) : char__ptr_path;
    return std::string("/tmp/changeover_simple_test_") + std::string(char__ptr_name);
}
bool SimLittleFS::begin(bool bool__formatOnFail) { (void)bool__formatOnFail; return !BOOL__T__MountFail; }
bool SimLittleFS::format(void)
{
    if (BOOL__T__FormatFail) return false;
    if (BOOL__T__FormatNoErase) return true;
    static const std::string PREFIX = "changeover_simple_test_";
    DIR *dir__handle = ::opendir("/tmp");
    if (dir__handle != NULL)
    {
        struct dirent *entry__item;
        while ((entry__item = ::readdir(dir__handle)) != NULL)
        {
            std::string string__name(entry__item->d_name);
            if (string__name.compare(0u, PREFIX.size(), PREFIX) != 0)
            {
                continue;
            }
            std::string string__victim = std::string("/tmp/") + string__name;
            (void)::unlink(string__victim.c_str());
        }
        ::closedir(dir__handle);
    }
    return true;
}
bool SimLittleFS::info(FSInfo &fsInfo__out)
{
    static const std::string PREFIX = "changeover_simple_test_";
    size_t size_t__used = 0u;
    DIR *dir__handle = ::opendir("/tmp");
    if (dir__handle != NULL)
    {
        struct dirent *entry__item;
        while ((entry__item = ::readdir(dir__handle)) != NULL)
        {
            std::string string__name(entry__item->d_name);
            if (string__name.compare(0u, PREFIX.size(), PREFIX) != 0)
            {
                continue;
            }
            struct stat struct_stat__st;
            std::string string__p = std::string("/tmp/") + string__name;
            if (::stat(string__p.c_str(), &struct_stat__st) == 0)
            {
                size_t__used += (size_t)struct_stat__st.st_size;
            }
        }
        ::closedir(dir__handle);
    }
    fsInfo__out.totalBytes = SIM_SIZE_T__G__FsTotalBytes;
    fsInfo__out.usedBytes = size_t__used;
    return true;
}
File SimLittleFS::open(const char *char__ptr_path, const char *char__ptr_mode)
{
    if ((char__ptr_path == NULL) || (char__ptr_path[0] != '/'))
    {
        return File(std::string(), "r");
    }
    if (strcmp(char__ptr_path, SIMPLE_CHART_JOURNAL_FILE) == 0 && strcmp(char__ptr_mode, "r") == 0 &&
        UINT__T__ChartReadFailureCountdown && --UINT__T__ChartReadFailureCountdown == 0u) return File();
    if (strcmp(char__ptr_path, SIMPLE_CHARTS_FILE ".tmp") == 0 && strcmp(char__ptr_mode, "w") == 0) UINT__T__ChartSnapshotWrites++;
    if (strcmp(char__ptr_path, SIMPLE_CHART_JOURNAL_FILE) == 0 &&
        ((BOOL__T__ChartJournalOpenFail && strcmp(char__ptr_mode, "a") == 0) ||
         (BOOL__T__ChartJournalReadFail && strcmp(char__ptr_mode, "r") == 0))) return File();
    if (strstr(char__ptr_path, ".tmp") != NULL &&
        ((BOOL__T__CredentialReadFail && strcmp(char__ptr_mode, "r") == 0) ||
         (BOOL__T__CredentialOpenFail && strcmp(char__ptr_mode, "w") == 0))) return File();
    if (BOOL__T__SettingsWriteFail && (strcmp(char__ptr_path, SIMPLE_USERS_FILE) == 0 ||
        strcmp(char__ptr_path, SIMPLE_USERS_FILE ".tmp") == 0) &&
        strcmp(char__ptr_mode, "w") == 0) return File();
    return File(func__T_FsPath(char__ptr_path), char__ptr_mode);
}
bool SimLittleFS::rename(const char *char__ptr_from, const char *char__ptr_to)
{
    if (BOOL__T__CredentialRenameFail) return false;
    return ::rename(func__T_FsPath(char__ptr_from).c_str(), func__T_FsPath(char__ptr_to).c_str()) == 0;
}
bool SimLittleFS::remove(const char *char__ptr_path)
{
    if ((char__ptr_path == NULL) || (char__ptr_path[0] != '/'))
    {
        return false;
    }
    if (BOOL__T__RemoveFail) return false;
    return (::unlink(func__T_FsPath(char__ptr_path).c_str()) == 0);
}
bool SimLittleFS::exists(const char *char__ptr_path)
{
    if ((char__ptr_path == NULL) || (char__ptr_path[0] != '/'))
    {
        return false;
    }
    return (::access(func__T_FsPath(char__ptr_path).c_str(), F_OK) == 0);
}

/* فهرست پوشه: همین پوشهٔ /tmp که فایل‌های تست در آن هستند، بی زیرپوشه. */
SimDir SimLittleFS::openDir(const char *char__ptr_path)
{
    static const std::string PREFIX = "changeover_simple_test_";
    SimDir dir__result;
    DIR *dir__handle = ::opendir("/tmp");

    (void)char__ptr_path;
    if (dir__handle == NULL)
    {
        return dir__result;
    }
    {
        struct dirent *entry__item;

        while ((entry__item = ::readdir(dir__handle)) != NULL)
        {
            std::string string__name(entry__item->d_name);

            if (string__name.compare(0u, PREFIX.size(), PREFIX) != 0)
            {
                continue;
            }
            struct stat struct_stat__st;
            std::string string__full = std::string("/tmp/") + string__name;
            size_t size_t__sz = (::stat(string__full.c_str(), &struct_stat__st) == 0)
                ? (size_t)struct_stat__st.st_size : 0u;
            std::string string__base = string__name.substr(PREFIX.size());
            /* شبیه‌سازی دقیق ESP8266 واقعی: dir.fileName() نام فایل را بدون «/» ابتدایی می‌دهد */
            dir__result.names.push_back(string__base);
            dir__result.sizes.push_back(size_t__sz);
        }
    }
    ::closedir(dir__handle);
    return dir__result;
}

/* ==================== شمارندهٔ بررسی‌ها ==================== */
static uint32_t UINT32_T__G__Checks = 0u;
static uint32_t UINT32_T__G__Failures = 0u;

static void func__T_Check(bool bool__condition, const char *char__ptr_what)
{
    UINT32_T__G__Checks++;
    if (bool__condition)
    {
        (void)printf("  ok   %s\n", char__ptr_what);
    }
    else
    {
        UINT32_T__G__Failures++;
        (void)printf("  FAIL %s\n", char__ptr_what);
    }
}

/* ==================== کمک‌تابع‌های نشست ==================== */
static void func__T_ClearCookie(void)
{
    SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("Cookie", "");
}

static void func__T_UseTokenCookie(void)
{
    std::string string__cookie = std::string(SIMPLE_SESSION_COOKIE) + "=" + CHAR__G__SessionToken;
    SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("Cookie", string__cookie.c_str());
}

static void func__T_UseCookie(const std::string &string__token)
{
    if (string__token.empty())
    {
        func__T_ClearCookie();
    }
    else
    {
        std::string string__cookie = std::string(SIMPLE_SESSION_COOKIE) + "=" + string__token;
        SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("Cookie", string__cookie.c_str());
    }
}

static int32_t func__T_Login(const char *char__ptr_name, const char *char__ptr_pass)
{
    int32_t int32_t__result = func__Simple_AuthLogin(char__ptr_name, char__ptr_pass);
    if (int32_t__result == 1)
    {
        func__T_UseTokenCookie();
    }
    else
    {
        func__T_ClearCookie();
    }
    return int32_t__result;
}

static std::string func__T_CookieFromHeader(void)
{
    std::string string__header = SIMPLE_WEB_SERVER_T__G__Server.simHeader("Set-Cookie");
    std::string string__key = std::string(SIMPLE_SESSION_COOKIE) + "=";
    size_t size_t__pos = string__header.find(string__key);
    size_t size_t__start;
    size_t size_t__end;

    if (size_t__pos == std::string::npos) return "";
    size_t__start = size_t__pos + string__key.size();
    size_t__end = string__header.find(';', size_t__start);
    return (size_t__end == std::string::npos) ? string__header.substr(size_t__start)
                                              : string__header.substr(size_t__start, size_t__end - size_t__start);
}

/* ==================== کمک‌تابع‌ها ==================== */
static uint8_t func__T_PendingCount(void)
{
    uint8_t uint8_t__count = 0u;
    uint8_t uint8_t__i;
    for (uint8_t__i = 0u; uint8_t__i < SIMPLE_SLOT_QUEUE_LEN; uint8_t__i++)
    {
        if (BOOL__G__SlotQueuePending[uint8_t__i]) { uint8_t__count++; }
    }
    return uint8_t__count;
}

static void func__T_ClearQueue(void)
{
    uint8_t uint8_t__i;
    for (uint8_t__i = 0u; uint8_t__i < SIMPLE_SLOT_QUEUE_LEN; uint8_t__i++)
    {
        BOOL__G__SlotQueuePending[uint8_t__i] = false;
    }
}

/* فریم برد -> ESP را با همان الگوریتم CRC خود برنامه می‌سازد */
static uint16_t func__T_MakeFrame(uint8_t *uint8_t__ptr_out, uint8_t uint8_t__type,
                                  const uint8_t *uint8_t__ptr_payload, uint16_t uint16_t__length)
{
    uint16_t uint16_t__crc = func__Simple_Crc16(SIMPLE_LINK_CRC16_INIT, SIMPLE_LINK_PROTOCOL_VERSION);
    uint16_t uint16_t__index = 0u;
    uint16_t uint16_t__i;

    uint8_t__ptr_out[uint16_t__index++] = SIMPLE_LINK_SOF_BYTE0;
    uint8_t__ptr_out[uint16_t__index++] = SIMPLE_LINK_SOF_BYTE1;
    uint8_t__ptr_out[uint16_t__index++] = SIMPLE_LINK_PROTOCOL_VERSION;
    uint8_t__ptr_out[uint16_t__index++] = uint8_t__type;
    uint8_t__ptr_out[uint16_t__index++] = (uint8_t)(uint16_t__length & 0xFFu);
    uint8_t__ptr_out[uint16_t__index++] = (uint8_t)((uint16_t__length >> 8) & 0xFFu);
    uint16_t__crc = func__Simple_Crc16(uint16_t__crc, uint8_t__type);
    uint16_t__crc = func__Simple_Crc16(uint16_t__crc, (uint8_t)(uint16_t__length & 0xFFu));
    uint16_t__crc = func__Simple_Crc16(uint16_t__crc, (uint8_t)((uint16_t__length >> 8) & 0xFFu));
    for (uint16_t__i = 0u; uint16_t__i < uint16_t__length; uint16_t__i++)
    {
        uint8_t__ptr_out[uint16_t__index++] = uint8_t__ptr_payload[uint16_t__i];
        uint16_t__crc = func__Simple_Crc16(uint16_t__crc, uint8_t__ptr_payload[uint16_t__i]);
    }
    uint8_t__ptr_out[uint16_t__index++] = (uint8_t)(uint16_t__crc & 0xFFu);
    uint8_t__ptr_out[uint16_t__index++] = (uint8_t)((uint16_t__crc >> 8) & 0xFFu);
    return uint16_t__index;
}

/* فریم را وارد گیرندهٔ برنامه می‌کند (همان مسیری که UART واقعی می‌رود) */
static void func__T_InjectFrame(uint8_t uint8_t__type, const uint8_t *uint8_t__ptr_payload,
                                uint16_t uint16_t__length)
{
    uint8_t uint8_t__frame[SIMPLE_LINK_MAX_PAYLOAD + 8u];
    uint16_t uint16_t__size = func__T_MakeFrame(uint8_t__frame, uint8_t__type, uint8_t__ptr_payload, uint16_t__length);
    Serial.boardToEsp(uint8_t__frame, (size_t)uint16_t__size);
    func__Simple_DrainSerial();
}

/* ==================== بررسی‌ها ==================== */
static std::string func__T_ReadEspUserSource(const char *char__ptr_fileName)
{
    std::string string__path(__FILE__);
    std::size_t size_t__separator = string__path.find_last_of("/\\\\");
    if (size_t__separator != std::string::npos) { string__path.resize(size_t__separator); }
    size_t__separator = string__path.find_last_of("/\\\\");
    if (size_t__separator != std::string::npos) { string__path.resize(size_t__separator); }
    string__path += "/";
    string__path += char__ptr_fileName;

    std::ifstream file__source(string__path.c_str());
    std::ostringstream stream__source;
    if (!file__source) { return std::string(); }
    stream__source << file__source.rdbuf();
    return stream__source.str();
}

// Seed a pre-existing credential in the test fixture, never through production HTTP.
static bool func__T_SeedAdminPassword(const char *password)
{
    func__Simple_AuthDefaults();
    func__Simple_HashPass(password, SIMPLE_USER_T__G__Users[0].passHash);
    return func__Simple_AuthSave();
}

static void func__T_TestResetOrderAndHandshake(void)
{
    const std::string string__http = func__T_ReadEspUserSource("simple_http.h");
    const std::string string__panel = func__T_ReadEspUserSource("simple_panel.h");
    const std::size_t size_t__routeStart = string__http.find("static void func__Simple_HttpLatchReset(");
    const std::size_t size_t__routeEnd = string__http.find("static void func__Simple_HttpLatchState(", size_t__routeStart);
    const std::string string__route = (size_t__routeStart != std::string::npos &&
                                       size_t__routeEnd != std::string::npos)
        ? string__http.substr(size_t__routeStart, size_t__routeEnd - size_t__routeStart)
        : std::string();
    const std::size_t size_t__events = string__route.find("func__Simple_QueueSlot(SIMPLE_SLOT_EVENTS_ID, 0u)");
    const std::size_t size_t__cycles = string__route.find("func__Simple_QueueSlot(SIMPLE_SLOT_CYCLES_ID, 0u)");
    const std::size_t size_t__latch = string__route.find("func__Simple_QueueSlot(SIMPLE_SLOT_LATCH_ID, 0u)");
    (void)printf("\n== ترتیب ریست و پنل فقط‌خواندنی ==\n");
    func__T_Check(size_t__routeStart != std::string::npos && size_t__routeEnd != std::string::npos &&
                  size_t__events < size_t__cycles && size_t__cycles < size_t__latch,
                  "مسیر واقعی اول شمارندهٔ رویداد/سیکل و در آخر قفل را صف می‌کند");
    /* دستور کاربر ۲۰۲۶-۱۱-۰۴ (به‌روزشده): کاربر عادی هیچ چیز مدیریتی نمی‌بیند؛
       مدیر با پنج ضربه روی «نسخهٔ» پایین صفحه رمز می‌زند و تنها پس از رمز
       درست کارت مدیریت باز می‌شود. */
    func__T_Check((string__panel.find("id=\"adminCard\" hidden") != std::string::npos) &&
                  (string__panel.find("id=\"admGate\" class=\"gate\" hidden") != std::string::npos) &&
                  (string__panel.find("admTap()") != std::string::npos) &&
                  (string__panel.find("admProbe(") != std::string::npos),
                  "کارت مدیریت و کادر رمز در آغاز پنهان‌اند و فقط با پنج ضربه روی نسخه باز می‌شوند");
    {
        const std::size_t size_t__card = string__panel.find("id=\"adminCard\"");
        const std::size_t size_t__tail = string__panel.find("id=\"admCardMsg\"");
        func__T_Check((size_t__card != std::string::npos) && (size_t__tail > size_t__card),
                      "کارت مدیریت در انتهای صفحهٔ تنظیمات می‌نشیند");
        static const char *char__ptr_adminOnly[] = {"'/latch/reset'", "'/clear'",
                                                    "'/evt/clr'", "'/evt/snap'", "'/wifi'"};
        bool bool__onlyInside = true;
        for (std::size_t size_t__i = 0u; size_t__i < 5u; ++size_t__i)
        {
            const std::size_t size_t__pos = string__panel.find(char__ptr_adminOnly[size_t__i]);
            if ((size_t__pos == std::string::npos) || (size_t__pos < size_t__card))
            {
                bool__onlyInside = false;
            }
        }
        func__T_Check(bool__onlyInside,
                      "هر پنج کار تغییر (قفل، تاریخچه، لاگ، وای‌فای) فقط داخل کارت مدیریت صدا زده می‌شود");
        /* برد برای ریست قفل عدد n می‌خواهد (۵ کامل، ۶ ماسک مرده، ۸ ضعیف)؛
           بدون آن درخواست با ۴۰۰ رد می‌شد و دکمه بی‌اثر بود. */
        func__T_Check((string__panel.find("'/latch/reset',{n:5}") != std::string::npos) &&
                      (string__panel.find("'/latch/reset',{n:6}") != std::string::npos) &&
                      (string__panel.find("'/latch/reset',{n:8}") != std::string::npos) &&
                      (string__panel.find("'/latch/reset',{}") == std::string::npos),
                      "هر سه دکمهٔ قفل عدد n لازم برد را می‌فرستند");
        func__T_Check((string__panel.find("const ADM_ERR=") != std::string::npos) &&
                      (string__panel.find("function admWhy(") != std::string::npos) &&
                      (string__panel.find("رمز فعلی درست نیست") != std::string::npos),
                      "پیام خطای برد (فیلد e) به فارسی ترجمه می‌شود، نه «انجام نشد»");
        func__T_Check((string__panel.find("همهٔ لاگ‌ها پاک شد") != std::string::npos) &&
                      (string__panel.find("<option value=\"log\">لاگ</option>") != std::string::npos) &&
                      (string__panel.find("title=\"حذف لاگ\"") == std::string::npos) &&
                      (string__panel.find("پاک‌کردن امروز") == std::string::npos),
                      "حذف لاگ داخل فهرست پاک‌سازی است و دکمهٔ جدا ندارد");
        func__T_Check((string__panel.find("function admDl(") != std::string::npos) &&
                      (string__panel.find("return evtDlDay((sel&&sel.value)||evtToday())") != std::string::npos),
                      "لینک دانلود همان روزِ انتخابی کارت لاگ را می‌گیرد");
        func__T_Check((string__panel.find("onclick=\"setPass(") == std::string::npos) &&
                      (string__panel.find("onclick=\"latchReset(") == std::string::npos) &&
                      (string__panel.find("function admLogin(") != std::string::npos) &&
                      (string__panel.find("'/login'") != std::string::npos),
                      "ورود فقط از راه تابع admLogin انجام می‌شود و هیچ دکمهٔ قدیمی بیرون کارت نمانده");
    }
    func__T_Check((string__panel.find("class=\"evtv\"") == std::string::npos) &&
                  (string__panel.find("span class=\"evtd\"") != std::string::npos),
                  "فهرست لاگ فقط پیام کوتاه را نشان می‌دهد و جزئیات را نمایش نمی‌دهد");
    {
        const std::size_t size_t__pg2 = string__panel.find("id=\"pg2\"");
        const std::size_t size_t__admin = string__panel.find("id=\"adminCard\"");
        const std::size_t size_t__evt = string__panel.find("id=\"evtCard\"");
        func__T_Check((size_t__pg2 != std::string::npos) && (size_t__evt > size_t__pg2) &&
                      (size_t__evt < size_t__admin),
                      "کارت لاگ فقط داخل تنظیمات و بیرون بخش مدیر می‌نشیند");
    }
    {
        /* نمودارها دیگر بازهٔ ثابت ندارند: کمینه/بیشینه و تعداد خط محور از
           خود داده و از ارتفاع بوم حساب می‌شود. اگر کسی دوباره عدد ثابت
           بگذارد (۰ تا ۱۰۰ یا ۱۸ تا ۳۰ ولت) این بررسی قرمز می‌شود. */
        func__T_Check((string__panel.find("function autoScale(") != std::string::npos) &&
                      (string__panel.find("function niceStep(") != std::string::npos) &&
                      (string__panel.find("function ticksBetween(") != std::string::npos),
                      "بازهٔ محور نمودارها از خود داده حساب می‌شود");
        func__T_Check((string__panel.find("drawAxisY(ctx, [0,25,50,75,100]") == std::string::npos) &&
                      (string__panel.find("drawAxisY(ctx, [18000,21000,24000,27000,30000]") == std::string::npos) &&
                      (string__panel.find("let min=18000, max=30000") == std::string::npos),
                      "هیچ محور نموداری بازهٔ دستی و ثابت ندارد");
        func__T_Check((string__panel.find("محور عمودی: ولتاژ ۱۸ تا ۳۰ ولت") == std::string::npos) &&
                      (string__panel.find("هر نقطه یک ساعت یا یک روز") == std::string::npos) &&
                      (string__panel.find("لیست ۲۰ شارژ آخر") == std::string::npos) &&
                      (string__panel.find("id=\"voltAxisInfo\"") == std::string::npos) &&
                      (string__panel.find("id=\"pctAxisInfo\"") == std::string::npos),
                      "متن زیر نمودارها هم از داده نوشته می‌شود، نه دستی");
        func__T_Check((string__panel.find("repeat(auto-fit,minmax(min(100%") != std::string::npos) &&
                      (string__panel.find(".canvas-wrap canvas{width:100%!important;height:clamp(") != std::string::npos) &&
                      (string__panel.find("font-size:clamp(") != std::string::npos) &&
                      (string__panel.find("function prepCanvas(") != std::string::npos) &&
                      (string__panel.find("devicePixelRatio") != std::string::npos),
                      "چیدمان با clamp و auto-fit داینامیک است و بوم با تراکم پیکسل دستگاه رسم می‌شود");
    }
}

static void func__T_TestQueue(void)
{
    (void)printf("\n== صف درخواست ریست ==\n");

    func__T_ClearQueue();
    func__T_Check(func__Simple_QueueSlot(SIMPLE_SLOT_LATCH_ID, 0u), "درخواست ریست قفل در صف نشست");
    func__T_Check(func__T_PendingCount() == 1u, "یک خانه اشغال شد");

    func__T_Check(func__Simple_QueueSlot(SIMPLE_SLOT_LATCH_ID, 7u), "درخواست تکراری هم پذیرفته می‌شود");
    func__T_Check(func__T_PendingCount() == 1u, "درخواست تکراری خانهٔ تازه نمی‌گیرد (ادغام)");
    func__T_Check(UINT32_T__G__SlotQueueValue[0] == 7u, "مقدار درخواست تکراری تازه می‌شود");

    func__T_Check(!func__Simple_QueueSlot(SIMPLE_SLOT_FIRST_ID - 1u, 0u), "شناسهٔ کم‌تر از بازه رد می‌شود");
    func__T_Check(!func__Simple_QueueSlot(SIMPLE_SLOT_LAST_ID + 1u, 0u), "شناسهٔ بیش‌تر از بازه رد می‌شود");

    func__T_ClearQueue();
    func__T_Check(func__Simple_QueueSlot(SIMPLE_SLOT_EVENTS_ID, 0u) &&
                  func__Simple_QueueSlot(SIMPLE_SLOT_CYCLES_ID, 0u) &&
                  func__Simple_QueueSlot(SIMPLE_SLOT_LATCH_ID, 0u) &&
                  func__Simple_QueueSlot(SIMPLE_SLOT_DEAD_MASK_ID, 0u) &&
                  func__Simple_QueueSlot(SIMPLE_SLOT_WEAK_RESET_ID, 0u),
                  "هر پنج شناسهٔ ریست در صف می‌نشینند");
    func__T_Check(func__T_PendingCount() == SIMPLE_SLOT_QUEUE_LEN, "صف پر شد");
    /* شناسه‌های مجاز و طول صف یکی‌اند، پس با ادغام تکراری‌ها صف پر عملاً
       غیرقابل‌رسیدن است؛ شمارندهٔ رد باید صفر بماند. */
    func__T_Check(func__Simple_QueueSlot(SIMPLE_SLOT_EVENTS_ID, 0u) && (uint8_t)UINT8_T__G__SlotBusyReject == 0u,
                  "با صف پر، درخواست تکراری ادغام می‌شود و ردی ثبت نمی‌شود");
}

static void func__T_TestSender(void)
{
    uint8_t uint8_t__byte;
    uint8_t uint8_t__frame[16];
    uint8_t uint8_t__size = 0u;
    uint16_t uint16_t__crc;

    (void)printf("\n== فرستندهٔ SET_PARAM ==\n");

    func__T_ClearQueue();
    (void)func__Simple_QueueSlot(SIMPLE_SLOT_LATCH_ID, 0u);

    /* فاصلهٔ ارسال: بلافاصله بعد از صف‌شدن چیزی نمی‌رود */
    func__Simple_SlotTick();
    func__T_Check(Serial.takeEspByte(&uint8_t__byte) == false, "قبل از رسیدن فاصلهٔ ارسال فریمی نمی‌رود");

    usleep((useconds_t)(SIMPLE_SLOT_TX_GAP_MS + 40u) * 1000u);
    func__Simple_SlotTick();
    while (Serial.takeEspByte(&uint8_t__byte))
    {
        if (uint8_t__size < (uint8_t)sizeof(uint8_t__frame)) { uint8_t__frame[uint8_t__size] = uint8_t__byte; }
        uint8_t__size++;
    }
    func__T_Check(uint8_t__size == 13u, "فریم SET_PARAM سیزده بایت است");
    func__T_Check(func__T_PendingCount() == 0u, "خانهٔ ارسال‌شده از صف آزاد شد");
    if (uint8_t__size == 13u)
    {
        func__T_Check(uint8_t__frame[0] == SIMPLE_LINK_SOF_BYTE0 && uint8_t__frame[1] == SIMPLE_LINK_SOF_BYTE1,
                      "SOF درست است");
        func__T_Check(uint8_t__frame[2] == (uint8_t)SIMPLE_LINK_PROTOCOL_VERSION, "نسخهٔ پروتکل درست است");
        func__T_Check(uint8_t__frame[3] == SIMPLE_MSG_SET_PARAM, "نوع فریم SET_PARAM است");
        func__T_Check((uint8_t__frame[4] == 5u) && (uint8_t__frame[5] == 0u), "طول بار مفید ۵ است");
        func__T_Check(uint8_t__frame[6] == SIMPLE_SLOT_LATCH_ID, "شناسهٔ اسلات درست است");
        func__T_Check((uint8_t__frame[7] == 0u) && (uint8_t__frame[8] == 0u) &&
                      (uint8_t__frame[9] == 0u) && (uint8_t__frame[10] == 0u), "مقدار ریست صفر و LE است");
        uint16_t__crc = func__Simple_Crc16(SIMPLE_LINK_CRC16_INIT, uint8_t__frame[2]);
        for (uint8_t uint8_t__i = 3u; uint8_t__i < 11u; uint8_t__i++)
        {
            uint16_t__crc = func__Simple_Crc16(uint16_t__crc, uint8_t__frame[uint8_t__i]);
        }
        func__T_Check(((uint16_t)((uint16_t)uint8_t__frame[12] << 8) | (uint16_t)uint8_t__frame[11]) == uint16_t__crc,
                      "CRC16 کم‌بایت‌اول و مطابق محاسبهٔ خود برنامه است");
    }

    /* مقدار غیرصفر هم درست شکسته می‌شود */
    func__T_ClearQueue();
    (void)func__Simple_QueueSlot(SIMPLE_SLOT_DEAD_MASK_ID, 0x01020304u);
    usleep((useconds_t)(SIMPLE_SLOT_TX_GAP_MS + 40u) * 1000u);
    func__Simple_SlotTick();
    uint8_t__size = 0u;
    while (Serial.takeEspByte(&uint8_t__byte))
    {
        if (uint8_t__size < (uint8_t)sizeof(uint8_t__frame)) { uint8_t__frame[uint8_t__size] = uint8_t__byte; }
        uint8_t__size++;
    }
    func__T_Check((uint8_t__size == 13u) && (uint8_t__frame[6] == SIMPLE_SLOT_DEAD_MASK_ID) &&
                  (uint8_t__frame[7] == 0x04u) && (uint8_t__frame[8] == 0x03u) &&
                  (uint8_t__frame[9] == 0x02u) && (uint8_t__frame[10] == 0x01u),
                  "مقدار ۳۲بیتی کم‌بایت‌اول می‌رود");
}

static void func__T_TestEchoAndNak(void)
{
    uint8_t uint8_t__payload[5];
    uint32_t uint32_t__echoBefore = UINT32_T__G__SlotEchoCount;
    uint32_t uint32_t__nakBefore = UINT32_T__G__SlotNakCount;

    (void)printf("\n== پژواک REPORT و NAK ==\n");

    func__T_ClearQueue();
    (void)func__Simple_QueueSlot(SIMPLE_SLOT_LATCH_ID, 0u);
    uint8_t__payload[0] = SIMPLE_SLOT_LATCH_ID;
    uint8_t__payload[1] = 0u;
    uint8_t__payload[2] = 0u;
    uint8_t__payload[3] = 0u;
    uint8_t__payload[4] = 0u;
    func__T_InjectFrame(SIMPLE_MSG_PARAM_REPORT, uint8_t__payload, 5u);
    func__T_Check(UINT32_T__G__SlotEchoCount == (uint32_t__echoBefore + 1u), "پژواک اسلات شمرده شد");
    func__T_Check(BOOL__G__SlotLastKnown && (UINT8_T__G__SlotLastId == SIMPLE_SLOT_LATCH_ID) &&
                  (UINT32_T__G__SlotLastValue == 0u), "آخرین مقدار اعمال‌شده ثبت شد");
    func__T_Check(func__T_PendingCount() == 0u, "خانهٔ تأییدشده از صف آزاد شد");

    /* پارامتر عادی نباید از مسیر صف رد شود */
    uint8_t__payload[0] = 5u;
    uint8_t__payload[1] = 0x39u;
    uint8_t__payload[2] = 0x30u;
    uint8_t__payload[3] = 0u;
    uint8_t__payload[4] = 0u;
    func__T_InjectFrame(SIMPLE_MSG_PARAM_REPORT, uint8_t__payload, 5u);
    func__T_Check(func__Simple_BoardParam(5u) == 0x3039u, "پارامتر عادی از مسیر قبلی ذخیره می‌شود");
    func__T_Check(UINT32_T__G__SlotEchoCount == (uint32_t__echoBefore + 1u), "پارامتر عادی شمارندهٔ پژواک را بالا نمی‌برد");

    uint8_t__payload[0] = SIMPLE_SLOT_DEAD_MASK_ID;
    uint8_t__payload[1] = 9u;
    func__T_InjectFrame(SIMPLE_MSG_PARAM_NAK, uint8_t__payload, 2u);
    func__T_Check(UINT32_T__G__SlotNakCount == (uint32_t__nakBefore + 1u), "NAK اسلات شمرده شد");
    func__T_Check((UINT8_T__G__SlotNakId == SIMPLE_SLOT_DEAD_MASK_ID) && (UINT8_T__G__SlotNakCode == 9u),
                  "شناسه و کد NAK ثبت شدند");

    uint8_t__payload[0] = 5u;
    uint8_t__payload[1] = 9u;
    func__T_InjectFrame(SIMPLE_MSG_PARAM_NAK, uint8_t__payload, 2u);
    func__T_Check(UINT32_T__G__SlotNakCount == (uint32_t__nakBefore + 1u), "NAK پارامتر عادی شمرده نمی‌شود");
}

static void func__T_TestWifiPowerSave(void)
{
    uint8_t uint8_t__byte = 0u;
    uint8_t uint8_t__frame[16];
    uint8_t uint8_t__size = 0u;

    (void)printf("\n== سناریوی ترکیبی کاهش مصرف و قدرت آنتن وای‌فای ==\n");

    /* ۱. حضور برق ورودی: روشنِ دائم با بیشترین قدرت آنتن (۲۰٫۵ dBm) */
    BOOL__G__TlmSeen = true;
    UINT8_T__G__TlmFlags = SIMPLE_TLM_FLAG_INPUT_PRESENT;
    BOOL__G__BrowserSeen = false;
    WiFi.setStationNum(0);
    (void)WiFi.softAP(CHAR__G__WifiSsid, CHAR__G__WifiPass);
    WiFi.setOutputPower(SIMPLE_WIFI_TX_MAX_DBM);
    BOOL__G__WifiApActive = true;
    BOOL__G__WifiHighPower = true;
    BOOL__G__WifiBatteryIdleTracking = false;
    BOOL__G__WifiLastReportedConnected = false;

    func__Simple_WifiPowerSaveTick(1000u);
    func__T_Check(WiFi.isApActive() && (WiFi.outputPowerDbm() > 20.0f),
                  "در زمان وجود برق ورودی: وای‌فای روشن و قدرت آنتن روی بیشترین مقدار است");

    /* ۲. قطع برق (روی باتری) و بدون کاربر: ۳۰ دقیقهٔ اول روشن با قدرت آنتن پایین (۰ dBm) */
    UINT8_T__G__TlmFlags = 0u;
    func__Simple_WifiPowerSaveTick(2000u);
    func__T_Check(WiFi.isApActive() && (WiFi.outputPowerDbm() < 0.1f),
                  "شروع کار روی باتری بدون کاربر: وای‌فای روشن با قدرت آنتن پایین");

    func__Simple_WifiPowerSaveTick(2000u + 1799000u);
    func__T_Check(WiFi.isApActive() && (WiFi.outputPowerDbm() < 0.1f),
                  "انتهای ۳۰ دقیقهٔ اول روی باتری: همچنان روشن با قدرت آنتن پایین");

    /* ۳. پس از ۳۰ دقیقه (۱۸۰۰۰۰۰ms): ۲ دقیقه خاموش و ۱ دقیقه روشن با قدرت آنتن پایین */
    func__Simple_WifiPowerSaveTick(2000u + 1800000u);
    func__T_Check(!WiFi.isApActive(),
                  "پس از ۳۰ دقیقه بدون کاربر: ورود به بازهٔ ۲ دقیقه خاموشی وای‌فای");

    func__Simple_WifiPowerSaveTick(2000u + 1800000u + 119000u);
    func__T_Check(!WiFi.isApActive(),
                  "در ثانیهٔ ۱۱۹ از بازهٔ خاموشی: همچنان خاموش");

    func__Simple_WifiPowerSaveTick(2000u + 1800000u + 120000u);
    func__T_Check(WiFi.isApActive() && (WiFi.outputPowerDbm() < 0.1f),
                  "پس از ۲ دقیقه خاموشی: روشن شدن ۱ دقیقه‌ای با قدرت آنتن پایین");

    func__Simple_WifiPowerSaveTick(2000u + 1800000u + 180000u);
    func__T_Check(!WiFi.isApActive(),
                  "پایان ۱ دقیقه روشنایی: شروع چرخهٔ بعدی ۲ دقیقه خاموشی");

    /* ۴. اتصال کاربر در حین کار روی باتری: روشنِ دائم + بیشترین قدرت آنتن + ارسال فریم ۰x۳۳ به برد */
    while (Serial.takeEspByte(&uint8_t__byte)) {}
    WiFi.setStationNum(1);
    func__Simple_WifiPowerSaveTick(2000u + 1800000u + 190000u);
    func__T_Check(WiFi.isApActive() && (WiFi.outputPowerDbm() > 20.0f),
                  "به‌محض اتصال کاربر: وای‌فای روشن و قدرت آنتن روی بیشترین مقدار (۲۰٫۵ dBm)");

    uint8_t__size = 0u;
    while (Serial.takeEspByte(&uint8_t__byte))
    {
        if (uint8_t__size < (uint8_t)sizeof(uint8_t__frame)) { uint8_t__frame[uint8_t__size] = uint8_t__byte; }
        uint8_t__size++;
    }
    func__T_Check((uint8_t__size == 9u) &&
                  (uint8_t__frame[3] == SIMPLE_MSG_WIFI_CLIENT_STATE) &&
                  (uint8_t__frame[6] == 1u),
                  "فریم گزارش اتصال کاربر (۰x۳۳ با مقدار ۱) برای برد ارسال شد");

    /* ۵. قطع اتصال کاربر: تایمر ۳۰ دقیقه‌ای از اول شروع می‌شود و قدرت آنتن پایین می‌آید */
    WiFi.setStationNum(0);
    func__Simple_WifiPowerSaveTick(2000u + 1800000u + 200000u);
    func__T_Check(WiFi.isApActive() && (WiFi.outputPowerDbm() < 0.1f),
                  "پس از قطع اتصال کاربر روی باتری: شروع مجدد ۳۰ دقیقهٔ اول با قدرت آنتن پایین");

    /* Low battery does not override a connected viewer; STM32 owns CH_PD. */
    WiFi.setStationNum(1);
    UINT32_T__G__TlmField[15] = 22000u; /* ۱۲ درصد (< ۲۰٪) */
    func__Simple_WifiPowerSaveTick(2000u + 1800000u + 210000u);
    func__T_Check(WiFi.isApActive() && WiFi.outputPowerDbm() > 20.0f,
                  "باتری ضعیف، اتصال کاربر را در ESP مستقلاً قطع نمی‌کند");

    /* ۷. بازگشت برق ورودی: روشن شدن مجدد با بیشترین قدرت آنتن */
    UINT8_T__G__TlmFlags = SIMPLE_TLM_FLAG_INPUT_PRESENT;
    func__Simple_WifiPowerSaveTick(2000u + 1800000u + 220000u);
    func__T_Check(WiFi.isApActive() && (WiFi.outputPowerDbm() > 20.0f),
                  "با وصل شدن مجدد برق ورودی، وای‌فای با بیشترین قدرت آنتن روشن می‌شود");
}

/* ==================== کاربر فعال و چرخهٔ خاموش/روشن ==================== */
/**
 * Reproduce the field symptom on the production ESP power-save code:
 * the board is already in the 2-minute OFF / 1-minute ON battery cycle,
 * then a user joins during an ON window and keeps the panel alive.
 * The AP must leave the cycle immediately; a station-less but polling
 * browser must work too, and ending activity must start a fresh 30-minute
 * idle window rather than switching off after one minute.
 */
static void func__T_TestActiveSessionEscapesPowerCycle(void)
{
    static const uint8_t uint8_t__expectedFrame[9] = {
        0xAAu, 0x55u, 0x02u, SIMPLE_MSG_WIFI_CLIENT_STATE,
        0x01u, 0x00u, 0x01u, 0xABu, 0xC5u
    };
    uint8_t uint8_t__byte = 0u;
    uint8_t uint8_t__frame[9];
    uint8_t uint8_t__frameLen = 0u;
    uint32_t uint32_t__t;
    uint32_t uint32_t__i;
    uint32_t uint32_t__reports = 0u;
    /* Reports land on the first tick, then once per 30 s. The final
     * renewal at exactly 180 s/60 s is outside these half-open loops. */
    const uint32_t uint32_t__expectedReports =
        1u + ((180000u - 1u) / SIMPLE_WIFI_CLIENT_REPORT_MS);
    const uint32_t uint32_t__expectedMismatchReports =
        1u + ((60000u - 1u) / SIMPLE_WIFI_CLIENT_REPORT_MS);
    bool bool__apStayedOn = true;
    bool bool__frameMatches = false;
    bool bool__firstFrame = true;

    (void)printf("\n== کاربر فعال نباید در چرخهٔ خاموش/روشن باتری بماند ==\n");

    BOOL__G__TlmSeen = true;
    UINT8_T__G__TlmFlags = 0u; /* battery */
    UINT32_T__G__TlmField[15] = 25000u; /* 50 percent */
    BOOL__G__BrowserSeen = false;
    WiFi.setStationNum(0);
    (void)WiFi.softAP(CHAR__G__WifiSsid, CHAR__G__WifiPass);
    WiFi.setOutputPower(SIMPLE_WIFI_TX_MAX_DBM);
    BOOL__G__WifiApActive = true;
    BOOL__G__WifiHighPower = true;
    BOOL__G__WifiBatteryIdleTracking = false;
    UINT32_T__G__WifiBatteryIdleStartMs = 0u;
    BOOL__G__WifiLastReportedConnected = false;
    UINT32_T__G__WifiLastReportMs = 0u;
    UINT32_T__G__WifiStationSinceMs = 0u;
    while (Serial.takeEspByte(&uint8_t__byte)) {}

    /* Reach the ordinary OFF phase with nobody using the board. */
    func__Simple_WifiPowerSaveTick(1000u);
    func__Simple_WifiPowerSaveTick(1000u + SIMPLE_WIFI_IDLE_LOW_POWER_MS);
    func__T_Check(!WiFi.isApActive(),
                  "چرخهٔ تست: بدون کاربر، AP وارد فاز خاموش می‌شود");

    /* Enter the one-minute ON window. */
    uint32_t__t = 1000u + SIMPLE_WIFI_IDLE_LOW_POWER_MS +
                  SIMPLE_WIFI_CYCLE_OFF_MS;
    func__Simple_WifiPowerSaveTick(uint32_t__t);
    func__T_Check(WiFi.isApActive(),
                  "چرخهٔ تست: پنجرهٔ یک‌دقیقهٔ روشن شروع می‌شود");

    /* A user joins and the open panel really polls /t every second. */
    WiFi.setStationNum(1);
    BOOL__G__BrowserSeen = true;
    for (uint32_t__i = 0u; uint32_t__i < 180u; uint32_t__i++)
    {
        uint32_t__t += 1000u;
        UINT32_T__G__LastBrowserPollMs = uint32_t__t;
        func__Simple_WifiPowerSaveTick(uint32_t__t);
        if (!WiFi.isApActive())
        {
            bool__apStayedOn = false;
        }
        while (Serial.takeEspByte(&uint8_t__byte))
        {
            uint8_t__frame[uint8_t__frameLen++] = uint8_t__byte;
            if (uint8_t__frameLen == sizeof(uint8_t__frame))
            {
                if ((uint8_t__frame[3] == SIMPLE_MSG_WIFI_CLIENT_STATE) &&
                    (uint8_t__frame[6] == 1u))
                {
                    uint32_t__reports++;
                }
                if (bool__firstFrame)
                {
                    bool__frameMatches =
                        (memcmp(uint8_t__frame, uint8_t__expectedFrame,
                                sizeof(uint8_t__frame)) == 0);
                    bool__firstFrame = false;
                }
                uint8_t__frameLen = 0u;
            }
        }
    }
    func__T_Check(bool__apStayedOn,
                  "کاربر فعال در پنجرهٔ روشن، AP را برای ۳ دقیقهٔ کامل روشن نگه می‌دارد");
    func__T_Check(uint32_t__reports == uint32_t__expectedReports,
                  "ESP با فاصلهٔ ۳۰ ثانیه گزارش 0x33=1 را برای STM32 می‌فرستد");
    func__T_Check(bool__frameMatches,
                  "بایت‌های 0x33 تولیدشده با فریم مورد انتظار STM32 یکسان است");

    /* A browser-only client also keeps the AP awake (station count is 0). */
    WiFi.setStationNum(0);
    BOOL__G__BrowserSeen = true;
    bool__apStayedOn = true;
    for (uint32_t__i = 0u; uint32_t__i < 120u; uint32_t__i++)
    {
        uint32_t__t += 1000u;
        UINT32_T__G__LastBrowserPollMs = uint32_t__t;
        func__Simple_WifiPowerSaveTick(uint32_t__t);
        if (!WiFi.isApActive())
        {
            bool__apStayedOn = false;
        }
    }
    func__T_Check(bool__apStayedOn,
                  "حتی اگر station count صفر باشد، polling فعال پنل AP را روشن نگه می‌دارد");

    /* Once the user really leaves, the next OFF is a fresh 30 minutes away,
       not the remainder of the old one-minute ON window. */
    WiFi.setStationNum(0);
    BOOL__G__BrowserSeen = false;
    bool__apStayedOn = true;
    for (uint32_t__i = 0u; uint32_t__i < 120u; uint32_t__i++)
    {
        uint32_t__t += 1000u;
        func__Simple_WifiPowerSaveTick(uint32_t__t);
        if (!WiFi.isApActive())
        {
            bool__apStayedOn = false;
        }
    }
    func__T_Check(bool__apStayedOn,
                  "پس از پایان واقعی نشست، AP بعد از یک دقیقه خاموش نمی‌شود");

    /*
     * The STM32, not the ESP, owns the battery power decision. A stale or
     * not-yet-received telemetry flag can make the ESP believe mains is
     * present while the STM32 is on battery. That disagreement must not stop
     * the 30-second active-user keepalive, otherwise the STM32 sees one
     * report (or none) and resumes its OFF/ON cycle under a working user.
     */
    BOOL__G__TlmSeen = true;
    UINT8_T__G__TlmFlags = SIMPLE_TLM_FLAG_INPUT_PRESENT;
    BOOL__G__BrowserSeen = true;
    WiFi.setStationNum(1);
    BOOL__G__WifiBatteryIdleTracking = false;
    BOOL__G__WifiLastReportedConnected = false;
    UINT32_T__G__WifiLastReportMs = 0u;
    while (Serial.takeEspByte(&uint8_t__byte)) {}
    uint32_t__reports = 0u;
    uint8_t__frameLen = 0u;
    for (uint32_t__i = 0u; uint32_t__i < 60u; uint32_t__i++)
    {
        uint32_t__t += 1000u;
        UINT32_T__G__LastBrowserPollMs = uint32_t__t;
        func__Simple_WifiPowerSaveTick(uint32_t__t);
        while (Serial.takeEspByte(&uint8_t__byte))
        {
            uint8_t__frame[uint8_t__frameLen++] = uint8_t__byte;
            if (uint8_t__frameLen == sizeof(uint8_t__frame))
            {
                if ((uint8_t__frame[3] == SIMPLE_MSG_WIFI_CLIENT_STATE) &&
                    (uint8_t__frame[6] == 1u))
                {
                    uint32_t__reports++;
                }
                uint8_t__frameLen = 0u;
            }
        }
    }
    (void)printf("  active keepalive reports while ESP thinks mains: %lu in 60s\n",
                 (unsigned long)uint32_t__reports);
    func__T_Check(uint32_t__reports == uint32_t__expectedMismatchReports,
                  "اختلاف نظر ESP و STM32 دربارهٔ برق ورودی، keepalive کاربر فعال را قطع نمی‌کند");
}

/* ==================== توان آنتن روی باتری: فقط وقتی کسی تماشا می‌کند (v1.112) ====================
   دستور کاربر ۲۰۲۶-۱۰-۲۵: «می‌توانی توان وای‌فای را کم کنی».
   چرا این تست: ایراد واقعی این بود که گوشیِ وصل‌شده به شبکه (حتی با پنل بسته)
   تا بی‌نهایت «کاربر» حساب می‌شد و توان آنتن روی بیشینه می‌ماند. اکنون توان
   بیشینه فقط تا وقتی است که درخواست HTTP تازه بیاید یا کاربر تازه وصل شده باشد. */
static void func__T_TestWifiViewerPower(void)
{
    uint32_t uint32_t__t = 5000000u;

    (void)printf("\n== توان آنتن روی باتری: فقط با تماشاگر (v1.112) ==\n");

    /* آماده‌سازی: روی باتری، باتری ۵۰٪، یک گوشی به شبکه وصل، هیچ درخواستی نیامده */
    BOOL__G__TlmSeen = true;
    UINT8_T__G__TlmFlags = 0u;
    UINT32_T__G__TlmField[15] = 25000u;
    WiFi.setStationNum(1);
    (void)WiFi.softAP(CHAR__G__WifiSsid, CHAR__G__WifiPass);
    WiFi.setOutputPower(SIMPLE_WIFI_TX_MAX_DBM);
    BOOL__G__WifiApActive = true;
    BOOL__G__WifiHighPower = true;
    BOOL__G__WifiBatteryIdleTracking = false;
    BOOL__G__WifiLastReportedConnected = false;
    BOOL__G__BrowserSeen = false;
    UINT32_T__G__WifiStationSinceMs = 0u;

    /* ۱. کاربر تازه وصل شده: تا ۱۰ دقیقه فرصت دارد پنل را باز کند */
    func__Simple_WifiPowerSaveTick(uint32_t__t);
    func__T_Check(WiFi.isApActive() && (WiFi.outputPowerDbm() > 20.0f),
                  "کاربری که تازه به شبکه وصل شد، ۱۰ دقیقه توان بیشینه دارد");

    /* ۲. ۱۱ دقیقه گذشت و هیچ درخواستی نیامد: وای‌فای روشن می‌ماند ولی توان کم */
    uint32_t__t += 660000u;
    func__Simple_WifiPowerSaveTick(uint32_t__t);
    func__T_Check(WiFi.isApActive() && (WiFi.outputPowerDbm() < 0.1f),
                  "گوشیِ وصل ولی بدون باز کردن پنل: وای‌فای روشن، توان کم");

    /* ۳. کاربر پنل را باز کرد (درخواست HTTP): توان فوراً بیشینه */
    BOOL__G__BrowserSeen = true;
    UINT32_T__G__LastBrowserPollMs = uint32_t__t;
    func__Simple_WifiPowerSaveTick(uint32_t__t + 1000u);
    func__T_Check(WiFi.outputPowerDbm() > 20.0f,
                  "با باز شدن پنل: توان آنتن فوراً بیشینه می‌شود");

    /* ۴. پنل بسته شد و ۱۱ دقیقه خبری نشد: دوباره کم */
    uint32_t__t += 1000u + 660000u;
    func__Simple_WifiPowerSaveTick(uint32_t__t);
    func__T_Check(WiFi.outputPowerDbm() < 0.1f,
                  "۱۰ دقیقه پس از بستن پنل: توان دوباره کم می‌شود");

    /* ۵. با برق شهر همیشه بیشینه، حتی بدون تماشاگر */
    UINT8_T__G__TlmFlags = SIMPLE_TLM_FLAG_INPUT_PRESENT;
    func__Simple_WifiPowerSaveTick(uint32_t__t + 1000u);
    func__T_Check(WiFi.outputPowerDbm() > 20.0f,
                  "با برق شهر: توان همیشه بیشینه است (هزینهٔ باتری ندارد)");

    /* ۶. بازگشت به باتری و تازه‌واردِ جدید: باز هم بیشینه */
    UINT8_T__G__TlmFlags = 0u;
    WiFi.setStationNum(0);
    func__Simple_WifiPowerSaveTick(uint32_t__t + 2000u);
    WiFi.setStationNum(1);
    func__Simple_WifiPowerSaveTick(uint32_t__t + 3000u);
    func__T_Check(WiFi.outputPowerDbm() > 20.0f,
                  "اتصال دوبارهٔ گوشی روی باتری: باز هم ۱۰ دقیقه بیشینه");
}

/** @brief Exercise production radio policy across cutoffs, voltage maps and old recovery edges. */
static void func__T_TestNoLocalWifiCutoff(void)
{
    const unsigned before = UINT32_T__G__Checks;
    const unsigned failures = UINT32_T__G__Failures;
    const uint32_t cutoffs[] = {0u, 10u, 20u, 40u, 98u, 100u};
    const uint32_t maps[][2] = {{21000u,29000u},{21000u,25000u},{25000u,25000u}};
    const uint32_t volts[] = {0u,20000u,21000u,22000u,22520u,22600u,22680u,22760u,25000u,29000u,UINT32_MAX};
    BOOL__G__TlmSeen = true;
    UINT8_T__G__TlmFlags = 0u;
    BOOL__G__BrowserSeen = false;
    WiFi.setStationNum(0);
    for (const auto &map : maps)
    {
        func__Simple_StoreBoardParam(SIMPLE_PARAM_PCT_VMIN_MV, map[0]);
        func__Simple_StoreBoardParam(SIMPLE_PARAM_PCT_VMAX_MV, map[1]);
        for (uint32_t cutoff : cutoffs)
        {
            func__Simple_StoreBoardParam(SIMPLE_PARAM_WIFI_BAT_CUTOFF_PCT, cutoff);
            BOOL__G__WifiBatteryIdleTracking = false;
            for (uint32_t voltage : volts)
            {
                UINT32_T__G__TlmField[15] = voltage;
                func__Simple_WifiPowerSaveTick(1000u);
                func__T_Check(WiFi.isApActive() && WiFi.outputPowerDbm() < 0.1f,
                    "voltage/cutoff does not shut down battery idle AP or change low TX");
            }
        }
    }
    // At zero volts and a 100-percent cutoff the ordinary cycle must still work.
    UINT32_T__G__TlmField[15] = 0u;
    func__Simple_WifiPowerSaveTick(1000u + SIMPLE_WIFI_IDLE_LOW_POWER_MS);
    func__T_Check(!WiFi.isApActive() && !BOOL__G__DnsRunning && !WIFI_UDP_T__G__DnsUdp.listening,
        "ordinary OFF phase stops AP and DNS even after percentage cutoff removal");
    func__Simple_WifiPowerSaveTick(1000u + SIMPLE_WIFI_IDLE_LOW_POWER_MS + SIMPLE_WIFI_CYCLE_OFF_MS);
    func__T_Check(WiFi.isApActive() && BOOL__G__DnsRunning && WIFI_UDP_T__G__DnsUdp.listening &&
        WIFI_UDP_T__G__DnsUdp.boundPort == 53u && WiFi.outputPowerDbm() < 0.1f,
        "ordinary ON phase restarts AP and port-53 DNS at low TX without percent recovery");
    func__Simple_WifiPowerSaveTick(1000u + SIMPLE_WIFI_IDLE_LOW_POWER_MS + SIMPLE_WIFI_CYCLE_PERIOD_MS);
    func__T_Check(!WiFi.isApActive(), "ordinary second OFF phase remains enabled");
    WiFi.setStationNum(1);
    func__Simple_WifiPowerSaveTick(2000u + SIMPLE_WIFI_IDLE_LOW_POWER_MS + SIMPLE_WIFI_CYCLE_PERIOD_MS);
    func__T_Check(WiFi.isApActive() && BOOL__G__DnsRunning && WiFi.outputPowerDbm() > 20.0f && BOOL__G__WifiClientConnected,
        "connected user wakes ordinary OFF phase at maximum TX regardless of battery percent");
    WiFi.setStationNum(0);
    BOOL__G__TlmSeen = false;
    func__Simple_StopSoftAp();
    func__Simple_WifiPowerSaveTick(3000u);
    func__T_Check(WiFi.isApActive() && BOOL__G__DnsRunning && WiFi.outputPowerDbm() > 20.0f,
        "no telemetry retains startup availability at maximum TX");
    for (uint8_t id : {SIMPLE_PARAM_PCT_VMIN_MV, SIMPLE_PARAM_PCT_VMAX_MV, SIMPLE_PARAM_WIFI_BAT_CUTOFF_PCT})
        BOOL__G__BoardParamKnown[id] = false;
    BOOL__G__TlmSeen = true;
    UINT8_T__G__TlmFlags = SIMPLE_TLM_FLAG_INPUT_PRESENT;
    UINT32_T__G__TlmField[15] = 25000u;
    func__Simple_WifiPowerSaveTick(4000u);
    printf("WIFI CUTOFF REMOVAL: checks=%u failures=%u\n", UINT32_T__G__Checks-before, UINT32_T__G__Failures-failures);
}

/* ==================== همگام‌سازی ساعت از میکرو STM32 و ثبت نمودار با ثانیهٔ واقعی ==================== */
static void func__T_TestStm32TimeAndChartScheduling(void)
{
    uint8_t uint8_t__payload[23];
    uint8_t uint8_t__frame[48];
    uint16_t uint16_t__len;
    uint16_t uint16_t__i;
    uint32_t uint32_t__stmTimeSec = 1790000000u;

    (void)printf("\n== همگام‌سازی ساعت از میکرو STM32 و ثبت نمودار زمان‌دار ==\n");

    BOOL__G__FsOk = true;
    func__Simple_ChartsClear();
    /* پنل با یک ساعت قدیمی‌تر (مثلاً ۲ دقیقه عقب‌تر از میکرو بعد از خواب CH_PD) بیدار می‌شود */
    func__Simple_TimeSet(uint32_t__stmTimeSec - 120u, false);

    for (uint16_t__i = 0u; uint16_t__i < 23u; uint16_t__i++)
    {
        uint8_t__payload[uint16_t__i] = 0u;
    }
    uint8_t__payload[0] = 0u; /* chunk 0 */
    uint8_t__payload[17] = (uint8_t)(uint32_t__stmTimeSec & 0xFFu);
    uint8_t__payload[18] = (uint8_t)((uint32_t__stmTimeSec >> 8) & 0xFFu);
    uint8_t__payload[19] = (uint8_t)((uint32_t__stmTimeSec >> 16) & 0xFFu);
    uint8_t__payload[20] = (uint8_t)((uint32_t__stmTimeSec >> 24) & 0xFFu);

    uint16_t__len = func__T_MakeFrame(uint8_t__frame, SIMPLE_MSG_DIAG_DATA, uint8_t__payload, 23u);
    for (uint16_t__i = 0u; uint16_t__i < uint16_t__len; uint16_t__i++)
    {
        func__Simple_ParseByte(uint8_t__frame[uint16_t__i]);
    }

    func__T_Check(func__Simple_NowSec() >= uint32_t__stmTimeSec,
                  "به‌محض دریافت دیاگ از میکرو STM32، ساعت پنل با ساعت جلوترِ میکرو همگام می‌شود");

    func__Simple_ChartAddTimed(80u, 24000u, 25000u);
    func__T_Check((UINT16_T__G__Chart1D_Count == 1u) && (UINT16_T__G__Chart7D_Count == 1u),
                  "اولین نقطهٔ نمودار ۱ روزه و ۷ روزه با ساعت میکرو ثبت شد");

    /* Advance one board-clock hour without advancing ESP millis by an hour. */
    uint32_t__stmTimeSec += SIMPLE_CHART_SAMPLE_SEC;
    uint8_t__payload[17] = (uint8_t)(uint32_t__stmTimeSec & 0xFFu);
    uint8_t__payload[18] = (uint8_t)((uint32_t__stmTimeSec >> 8) & 0xFFu);
    uint8_t__payload[19] = (uint8_t)((uint32_t__stmTimeSec >> 16) & 0xFFu);
    uint8_t__payload[20] = (uint8_t)((uint32_t__stmTimeSec >> 24) & 0xFFu);
    uint16_t__len = func__T_MakeFrame(uint8_t__frame, SIMPLE_MSG_DIAG_DATA, uint8_t__payload, 23u);
    for (uint16_t__i = 0u; uint16_t__i < uint16_t__len; uint16_t__i++)
    {
        func__Simple_ParseByte(uint8_t__frame[uint16_t__i]);
    }

    func__Simple_ChartAddTimed(82u, 24000u, 25200u);
    func__T_Check((UINT16_T__G__Chart1D_Count == 2u) && (UINT16_T__G__Chart7D_Count == 1u) && (UINT32_T__G__Chart7D_Vpack[0] == 25100u),
                  "نقطهٔ بعدی نمودارها بر اساس ثانیهٔ واقعی میکرو (حتی پس از ریست millis) ثبت شد");
}

/* ==================== نمودار با تله‌متری کهنه: صفر با زمان درست ==================== */
static void func__T_TestChartZeroOnStaleTelemetry(void)
{
    uint32_t uint32_t__baseSec = 1790000000u;
    uint8_t uint8_t__lastSlot;

    (void)printf("\n== نمودار با تله‌متری کهنه: صفر با زمان درست ==\n");

    func__Simple_ChartsClear();
    func__Simple_TimeSet(uint32_t__baseSec, false);

    BOOL__G__TlmSeen = true;
    UINT8_T__G__TlmFlags = SIMPLE_TLM_FLAG_INPUT_PRESENT;
    UINT32_T__G__TlmField[14] = 24000u;
    UINT32_T__G__TlmField[15] = 25500u;
    UINT32_T__G__TlmField[17] = 12500u;
    UINT32_T__G__TlmField[18] = 13000u;
    UINT32_T__G__TlmField[19] = 0x40u;
    UINT32_T__G__TlmField[25] = 7u;
    UINT32_T__G__LastLocalFaultMask = 0u;
    UINT8_T__G__DiagErrorCount = 0u;
    BOOL__G__LastLocalInputValid = true;
    BOOL__G__LastLocalInputPresent = true;
    BOOL__G__LocalPowerOffActive = false;
    UINT8_T__G__PowerEventCount = 0u;

    /* آخرین فریم آن‌قدر قدیمی است که دیگر دادهٔ تازه حساب نشود */
    UINT32_T__G__LastTlmMs = (uint32_t)millis() - (SIMPLE_LINK_TIMEOUT_MS + 100u);
    UINT32_T__G__LastChartMs = (uint32_t)millis() - 5001u;
    func__Simple_ChartTick();

    uint8_t__lastSlot = (uint8_t)((UINT8_T__G__ChartIndex + SIMPLE_CHART_HISTORY_SIZE - 1u) % SIMPLE_CHART_HISTORY_SIZE);
    func__T_Check((UINT8_T__G__ChartCount == 1u) &&
                  (UINT32_T__G__ChartVin[uint8_t__lastSlot] == 0u) &&
                  (UINT32_T__G__ChartVpack[uint8_t__lastSlot] == 0u) &&
                  (UINT32_T__G__ChartPct[uint8_t__lastSlot] == 0u) &&
                  (UINT32_T__G__ChartImb[uint8_t__lastSlot] == 0u),
                  "تله‌متری کهنه در نمودار کوتاه به‌جای عددهای قبلی صفر می‌نشیند");
    func__T_Check(UINT16_T__G__Chart1D_Count == 0u,
                  "داده کهنه نقطه صفر جعلی در نمودار ذخیره‌شده نمی‌سازد");
    func__T_Check(UINT16_T__G__Chart7D_Count == 0u && UINT16_T__G__Chart1M_Count == 0u && UINT16_T__G__Chart3M_Count == 0u,
                  "خلاصه‌های بلندمدت هم فقط از نمونه معتبر ساخته می‌شوند");
    func__T_Check((UINT8_T__G__PowerEventCount == 0u) &&
                  (BOOL__G__LastLocalInputPresent != false),
                  "دادهٔ کهنه رویداد قطع برق محلی نمی‌سازد");
    func__T_Check((UINT8_T__G__DiagErrorCount == 0u) &&
                  (UINT32_T__G__LastLocalFaultMask == 0u),
                  "دادهٔ کهنه خطای محلی نمی‌سازد");

    /* فریم تازه برمی‌گردد، ولی هنوز گام بعدی نمودار زمان‌دار نرسیده است */
    UINT32_T__G__LastTlmMs = (uint32_t)millis();
    UINT32_T__G__LastChartMs = (uint32_t)millis() - 5001u;
    func__Simple_ChartTick();
    uint8_t__lastSlot = (uint8_t)((UINT8_T__G__ChartIndex + SIMPLE_CHART_HISTORY_SIZE - 1u) % SIMPLE_CHART_HISTORY_SIZE);
    func__T_Check((UINT8_T__G__ChartCount == 2u) &&
                  (UINT32_T__G__ChartVin[uint8_t__lastSlot] == 24000u) &&
                  (UINT32_T__G__ChartVpack[uint8_t__lastSlot] == 25500u) &&
                  (UINT16_T__G__Chart1D_Count == 1u),
                  "با فریم تازه عددهای واقعی برمی‌گردند و نقطهٔ زمان‌دار زودتر از گام خودش ساخته نمی‌شود");

    /* یک گام کامل جلو می‌رویم تا نقطهٔ تازهٔ زمان‌دار هم ساخته شود */
    func__Simple_TimeSet(uint32_t__baseSec + SIMPLE_CHART_SAMPLE_SEC, false);
    UINT32_T__G__LastTlmMs = (uint32_t)millis();
    UINT32_T__G__LastChartMs = (uint32_t)millis() - 5001u;
    func__Simple_ChartTick();
    func__T_Check((UINT16_T__G__Chart1D_Count == 2u) &&
                  (UINT32_T__G__Chart1D_Pct[1] > 0u) &&
                  (UINT32_T__G__Chart1D_Vin[1] == 24000u) &&
                  (UINT32_T__G__Chart1D_Vpack[1] == 25500u) &&
                  (UINT32_T__G__Chart1D_Time[1] >= (uint32_t__baseSec + SIMPLE_CHART_SAMPLE_SEC)),
                  "پس از صفرِ بی‌داده، نقطهٔ تازه با زمان درست ثبت می‌شود");

    /* اگر برد از اول هم دیده نشده باشد، باز هم جای خالی داده صفر است */
    func__Simple_ChartsClear();
    BOOL__G__TlmSeen = false;
    func__Simple_TimeSet(uint32_t__baseSec + 120u, false);
    UINT32_T__G__LastChartMs = (uint32_t)millis() - 5001u;
    func__Simple_ChartTick();
    func__T_Check(UINT16_T__G__Chart1D_Count == 0u,
                  "برد دیده‌نشده هیچ نقطه جعلی روی فلش نمی‌سازد");

    func__Simple_ChartsClear();
    BOOL__G__TlmSeen = false;
    UINT32_T__G__LastTlmMs = 0u;
}

/* ==================== ۷) ذخیرهٔ وضعیت کانال‌ها در خطا و پاک‌سازی تاریخچه ==================== */
static void func__T_TestDiagStatePersistenceAndClear(void)
{
    (void)printf("\n== ذخیرهٔ وضعیت کانال‌ها در خطا و پاک‌سازی تاریخچه ==\n");

    BOOL__G__FsOk = LittleFS.begin();
    UINT8_T__G__DiagErrorCount = 0u;
    UINT32_T__G__LastLocalFaultMask = 0u;
    UINT32_T__G__TlmField[6] = 1u;
    UINT32_T__G__TlmField[13] = 10u;
    UINT32_T__G__TlmField[19] = 0x40u;

    func__Simple_LocalRecordFault(0x40u, 24000u, 25000u, 12500u, 12500u);
    UINT32_T__G__LastLocalFaultMask = 0x40u;
    func__T_Check((UINT8_T__G__DiagErrorCount == 1u) &&
                  (SIMPLE_DIAG_ERROR_T__G__Errors[0].state1 == 1u) &&
                  (SIMPLE_DIAG_ERROR_T__G__Errors[0].state2 == 10u),
                  "ثبت محلی خطا وضعیت کانال ۱ و ۲ (s1 و s2) را از تله‌متری ذخیره می‌کند");

    func__Simple_DiagSave();
    SIMPLE_DIAG_ERROR_T__G__Errors[0].state1 = 0u;
    SIMPLE_DIAG_ERROR_T__G__Errors[0].state2 = 0u;
    UINT8_T__G__DiagErrorCount = 0u;
    func__Simple_DiagLoad();
    func__T_Check((UINT8_T__G__DiagErrorCount == 1u) &&
                  (SIMPLE_DIAG_ERROR_T__G__Errors[0].state1 == 1u) &&
                  (SIMPLE_DIAG_ERROR_T__G__Errors[0].state2 == 10u),
                  "فایل /diag.json وضعیت کانال ۱ و ۲ را پس از بارگذاری حفظ می‌کند");

    BOOL__G__DiagDirty = true;
    BOOL__G__ChartsDirty = true;
    func__Simple_DiagClear();
    func__Simple_ChartsClear();
    func__T_Check((BOOL__G__DiagDirty == false) && (BOOL__G__ChartsDirty == false),
                  "پاک‌سازی تاریخچه پرچم‌های Dirty را صفر می‌کند");

    /* همان خطای فعال قبلی نباید در تیک بعدی دوباره وارد تاریخچه شود */
    func__Simple_LocalRecordFault(0x40u, 24000u, 25000u, 12500u, 12500u);
    func__T_Check(UINT8_T__G__DiagErrorCount == 0u,
                  "خطای فعالِ فعلی بلافاصله بعد از پاک کردن تاریخچه دوباره ثبت نمی‌شود");
}

/* ==================== ۸) حفاظت از نقش ادمین و شمارش کاربران ==================== */
static void func__T_TestAuthAdminProtection(void)
{
    (void)printf("\n== تنها کاربر پنل: admin ==\n");

    BOOL__G__FsOk = LittleFS.begin();
    func__Simple_CryptoKeyInit();
    func__Simple_AuthDefaults();
    func__Simple_AuthLogout();
    func__T_ClearCookie();

    /* دستور کاربر: تنها یک کاربر وجود دارد و آن هم admin با نقش کامل است */
    func__T_Check(SIMPLE_USERS_MAX == 1u, "آرایهٔ کاربران فقط یک جایگاه دارد");
    func__T_Check((UINT8_T__G__UserCount == 1u) && SIMPLE_USER_T__G__Users[0].active &&
                  (SIMPLE_USER_T__G__Users[0].role == 1u) &&
                  (strcmp(SIMPLE_USER_T__G__Users[0].name, "admin") == 0),
                  "پیش‌فرض فقط یک حساب admin با نقش ۱ دارد");

    /* فایل قدیمی سه‌کاربری نباید حساب اضافه زنده کند */
    String string__legacy = "{\"users\":[{\"name\":\"admin\",\"pass\":\"x\",\"role\":1},"
                            "{\"name\":\"viewer1\",\"pass\":\"y\",\"role\":0},"
                            "{\"name\":\"viewer2\",\"pass\":\"z\",\"role\":0}]}";
    func__Simple_AuthParse(string__legacy);
    func__T_Check((UINT8_T__G__UserCount == 1u) && SIMPLE_USER_T__G__Users[0].active &&
                  (strcmp(SIMPLE_USER_T__G__Users[0].name, "admin") == 0),
                  "فایل سه‌کاربری قدیمی فقط admin را نگه می‌دارد");

    (void)func__Simple_AuthDefaults();
    func__T_Check(func__T_Login("admin", "admin") == 1, "ورود admin با رمز پیش‌فرض انجام می‌شود");
    func__Simple_AuthLogout();
    func__T_ClearCookie();
    func__T_Check(func__T_Login("viewer1", "view1234") == 0, "نام کاربری دوم پذیرفته نمی‌شود");
    func__Simple_AuthLogout();
    func__T_ClearCookie();
    func__Simple_AuthLogout();
    func__T_ClearCookie();
}

/* ==================== تاریخچهٔ وضعیت ====================
   دستور کاربر ۲۰۲۶-۱۰-۲۳: هر پنل تاریخچهٔ وضعیت خودش را دارد. اینجا سه قول
   قفل می‌شود: فقط تغییر واقعی ردیف می‌سازد، ردیف در فایل همان روز می‌نشیند و
   پاک کردن، فایل‌ها را برمی‌دارد. */
static void func__T_TestStateHistoryLog(void)
{
    (void)printf("\n== تاریخچهٔ وضعیت ==\n");

    /* ساعت گوشی و منطقهٔ زمانی */
    func__Simple_TimeSet(1792756800u, false);
    INT32_T__G__LogTzSec = 12600;

    /* فایل‌های /tmp از اجرای قبلی پاک می‌شوند تا شمارش ردیف‌ها از صفر شروع شود */
    {
        char char__ptr_old[SIMPLE_LOG_PATH_MAX];
        const uint32_t uint32_t__old[3] = { 20261001u, 20261002u, 20261003u };
        for (uint8_t uint8_t__i = 0u; uint8_t__i < 3u; uint8_t__i++)
        {
            func__SimpleLog_PathOf(char__ptr_old, uint32_t__old[uint8_t__i]);
            (void)LittleFS.remove(char__ptr_old);
        }
        func__SimpleLog_PathOf(char__ptr_old, func__SimpleLog_TodayCode());
        (void)LittleFS.remove(char__ptr_old);
        (void)LittleFS.remove(SIMPLE_LOG_INDEX_PATH);
        (void)LittleFS.remove(SIMPLE_LOG_LAST_PATH);
    }

    /* پاک کردن وضعیت قبلی */
    UINT8_T__G__LogIndexCount = 0u;
    UINT32_T__G__LogDayCode = 0xFFFFFFFFu;
    UINT16_T__G__LogRowsToday = 0u;
    BOOL__G__LogDayFull = false;
    BOOL__G__LogHasPrev = false;
    BOOL__G__LogBootRowPending = true;
    BOOL__G__LogLastRowValid = false;
    BOOL__G__LogLinkDown = false;
    BOOL__G__TlmSeen = false;
    UINT32_T__G__LastTlmMs = (uint32_t)millis();
    UINT16_T__G__LogPendingMask = 0u;
    BOOL__G__LogMainsQueuedValid = false;

    UINT32_T__G__TlmField[15] = 24000u;
    UINT8_T__G__TlmFlags = 0u;
    /* v1.106: ردیف بوت دیگر منتظر برد نمی‌ماند - خودِ Tick در شروع می‌نویسد */
    func__SimpleLog_Tick();
    func__T_Check(UINT16_T__G__LogRowsToday == 1u,
                  "با روشن‌شدن پنل - حتی بدون هیچ فریمی از برد - یک ردیف «پنل روشن شد» نوشته می‌شود");

    const uint32_t uint32_t__day = func__SimpleLog_TodayCode();
    char char__path[SIMPLE_LOG_PATH_MAX];
    func__SimpleLog_PathOf(char__path, uint32_t__day);
    func__T_Check((uint32_t__day != 0u) && LittleFS.exists(char__path),
                  "ردیف در فایل روزِ خودِ گوشی ذخیره می‌شود");

    func__SimpleLog_OnFrame();   /* اولین فریم فقط وضعیت قبلی را می‌کارد */
    func__SimpleLog_OnFrame();
    func__T_Check(UINT16_T__G__LogRowsToday == 1u,
                  "وضعیت ثابت ردیف تازه نمی‌سازد");

    /* پنجرهٔ ادغام ۲ ثانیه‌ای: بی‌آنکه تست ۲ ثانیه بخوابد، ساعت را جلو می‌بریم */
    UINT8_T__G__TlmFlags = 0x02u;   /* برق شهر آمد */
    UINT32_T__G__LogLastRowMs = (uint32_t)millis() - SIMPLE_LOG_MIN_INTERVAL_MS - 10u;
    func__SimpleLog_OnFrame();
    func__T_Check(UINT16_T__G__LogRowsToday == 2u,
                  "آمدن برق شهر یک ردیف می‌نویسد");

    UINT32_T__G__TlmField[15] = 20608u;   /* زیر مرز قطع */
    UINT32_T__G__TlmField[17] = 10300u;UINT32_T__G__TlmField[18] = 10308u;
    UINT32_T__G__LogLastRowMs = (uint32_t)millis() - SIMPLE_LOG_MIN_INTERVAL_MS - 10u;
    func__SimpleLog_OnFrame();
    func__T_Check(UINT16_T__G__LogRowsToday == 3u,
                  "رسیدن باتری به مرز قطع یک ردیف می‌نویسد");
    func__T_Check(LittleFS.exists(SIMPLE_LOG_LAST_PATH) == false,
                  "فایل کمکی «آخرین وضعیت» دیگر ساخته نمی‌شود؛ خودِ ردیف لاگ حافظه است");
    /* خاموش/روشن شدن پنل: همان آخرین ردیف، وضعیت قبلی را برمی‌گرداند */
    BOOL__G__LogHasPrev = false;
    UINT8_T__G__LogPrevBand = 0u;
    UINT32_T__G__LogPrevV24 = 0u;
    func__SimpleLog_RestoreFromLastRow();
    func__T_Check((BOOL__G__LogHasPrev != false) && (UINT8_T__G__LogPrevBand == 1u) &&
                  (UINT32_T__G__LogPrevV24 == 20608u),
                  "پس از روشن شدن دوباره، آخرین ردیفِ همان روز وضعیت قبلی را برمی‌گرداند");

    /* مود دستی هم یک وضعیت است و باید در تاریخچه بیاید */
    UINT8_T__G__TlmFlags = 0x22u;   /* برق شهر + مود دستی */
    UINT32_T__G__LogLastRowMs = (uint32_t)millis() - SIMPLE_LOG_MIN_INTERVAL_MS - 10u;
    func__SimpleLog_OnFrame();
    func__T_Check(UINT16_T__G__LogRowsToday == 4u,
                  "روشن شدن مود دستی یک ردیف می‌نویسد");
    {
        unsigned char unsigned_char__head[8] = {0};
        bool bool__headerOk = false;
        File file__head = LittleFS.open(char__path, "r");
        if (file__head) {
            bool__headerOk = (file__head.readBytes((char *)unsigned_char__head, 8u) == 8u) &&
                             (memcmp(unsigned_char__head, SimpleLogCodec::header(), 8u) == 0);
            file__head.close();
        }
        func__T_Check(bool__headerOk,
                      "روز تازه با سرصفحهٔ نسخه‌دار و شماره‌دارِ رکوردها ساخته می‌شود");
        func__T_Check(std::string(SIMPLE_LOG_HEADER).find(",fl,") != std::string::npos,
                      "ستون بایت عمومی وضعیت در سرصفحهٔ CSV (همان که دانلود می‌دهد) هست");
        func__T_Check(func__T_DayText(char__path).find(",fl,") == std::string::npos,
                      "بدنهٔ فایل دیگر متن CSV نیست (فشرده و CRC-دار است)");
    }

    char char__ptr_out[1024];
    (void)func__SimpleLog_Tail(char__ptr_out, sizeof(char__ptr_out), 0u, 10u);
    std::string string__tail(char__ptr_out);
    func__T_Check(string__tail.find("10308") != std::string::npos,
                  "خواندن تاریخچه ردیف‌های ذخیره‌شده را برمی‌گرداند");

    /* ---------- v1.96: گام ولتاژ، ضربان و بودجهٔ حجم ---------- */
    func__T_Check(SIMPLE_LOG_VSTEP_MV == 500u, "event-log voltage step is 500 mV");
    /* Keep the minute gate open so sub-threshold rows are rejected by voltage, not time. */
    UINT32_T__G__LogLastStepMs = (uint32_t)millis() - SIMPLE_LOG_VSTEP_MIN_MS - 10u;
    UINT32_T__G__LogLastRowMs = (uint32_t)millis() - SIMPLE_LOG_MIN_INTERVAL_MS - 10u;
    UINT32_T__G__TlmField[15] = 20608u + 200u;
    func__SimpleLog_OnFrame();
    func__T_Check(UINT16_T__G__LogRowsToday == 4u,
                  "a 200 mV voltage-only move no longer creates a log row");
    UINT32_T__G__LogLastRowMs = (uint32_t)millis() - SIMPLE_LOG_MIN_INTERVAL_MS - 10u;
    UINT32_T__G__TlmField[15] = 20608u + 499u;
    func__SimpleLog_OnFrame();
    func__T_Check(UINT16_T__G__LogRowsToday == 4u,
                  "جهش کمتر از گام ولتاژ ردیف نمی‌سازد");

    /* پنجرهٔ «یک ردیف گام در دقیقه» را باز می‌کنیم تا گامِ تنها بنویسد */
    UINT32_T__G__LogLastStepMs = (uint32_t)millis() - SIMPLE_LOG_VSTEP_MIN_MS - 10u;
    UINT32_T__G__LogLastRowMs = (uint32_t)millis() - SIMPLE_LOG_MIN_INTERVAL_MS - 10u;
    UINT32_T__G__TlmField[15] = 20608u + 500u;
    func__SimpleLog_OnFrame();
    func__T_Check(UINT16_T__G__LogRowsToday == 5u,
                  "پلهٔ ۵۰۰ میلی‌ولتی ولتاژ پک یک ردیف می‌سازد");
    {
        char char__ptr_tail[1024];
        (void)func__SimpleLog_Tail(char__ptr_tail, sizeof(char__ptr_tail), 0u, 10u);
        std::string string__last(char__ptr_tail);
        func__T_Check(string__last.find(",1024,") != std::string::npos,
                      "آن ردیف با بیت «گام ولتاژ» علامت می‌خورد");
    }

    /* ---------- v1.98: لاگ نباید خودش را پر کند ---------- */
    {
        const uint16_t uint16_t__before = UINT16_T__G__LogRowsToday;

        /* نوسان روی مرز قطع: ۲۱٬۱۵۰ ← ۲۱٬۲۵۰ ← ۲۱٬۱۸۰، همه داخل مرز */
        const uint32_t uint32_t__wobble[3] = { 21150u, 21250u, 21180u };
        for (uint8_t uint8_t__k = 0u; uint8_t__k < 3u; uint8_t__k++)
        {
            UINT32_T__G__TlmField[15] = uint32_t__wobble[uint8_t__k];
            UINT32_T__G__LogLastRowMs = (uint32_t)millis() - SIMPLE_LOG_MIN_INTERVAL_MS - 10u;
            func__SimpleLog_OnFrame();
        }
        func__T_Check(UINT16_T__G__LogRowsToday == uint16_t__before,
                      "نوسان باتری روی مرز قطع هیچ ردیفی نمی‌نویسد");

        /* خروج از مرز فقط بالای ۲۱٬۴۰۰: یک ردیف، نه یکی به ازای هر عبور */
        UINT32_T__G__TlmField[15] = 21500u;
        UINT32_T__G__LogLastRowMs = (uint32_t)millis() - SIMPLE_LOG_MIN_INTERVAL_MS - 10u;
        func__SimpleLog_OnFrame();
        func__T_Check(UINT16_T__G__LogRowsToday == (uint16_t)(uint16_t__before + 1u),
                      "خروج از مرز بالای ۲۱٬۴۰۰ دقیقاً یک ردیف می‌نویسد");

        /* بازهٔ مردهٔ هیسترزیس + گام‌های داخل یک دقیقه: بی‌صدا */
        const uint16_t uint16_t__after = UINT16_T__G__LogRowsToday;
        UINT32_T__G__TlmField[15] = 21300u;
        UINT32_T__G__LogLastRowMs = (uint32_t)millis() - SIMPLE_LOG_MIN_INTERVAL_MS - 10u;
        func__SimpleLog_OnFrame();
        UINT32_T__G__TlmField[15] = 21800u;
        UINT32_T__G__LogLastRowMs = (uint32_t)millis() - SIMPLE_LOG_MIN_INTERVAL_MS - 10u;
        func__SimpleLog_OnFrame();
        func__T_Check(UINT16_T__G__LogRowsToday == uint16_t__after,
                      "گام‌های پشت‌سرهم داخل یک دقیقه ردیف تازه نمی‌سازند");

        /* بعد از گذشتن دقیقه، گام دوباره می‌نویسد */
        UINT32_T__G__LogLastStepMs = (uint32_t)millis() - SIMPLE_LOG_VSTEP_MIN_MS - 10u;
        UINT32_T__G__TlmField[15] = 22100u;
        UINT32_T__G__LogLastRowMs = (uint32_t)millis() - SIMPLE_LOG_MIN_INTERVAL_MS - 10u;
        func__SimpleLog_OnFrame();
        func__T_Check(UINT16_T__G__LogRowsToday == (uint16_t)(uint16_t__after + 1u),
                      "بعد از گذشتن یک دقیقه، گام ولتاژ دوباره می‌نویسد");
    }

    /* ---- v1.109 (دستور کاربر: «توی دشارژ هر وقت اومد بالا باید یک رکورد
       ذخیره بشه»): در دشارژ هر بالا آمدنِ پک، حتی داخل یک دقیقه، ردیف خودش را
       می‌نویسد؛ پایین‌رفتن هنوز داخل دقیقه بی‌صداست. لاگ ۱۸ ستون دارد. ---- */
    {
        const uint16_t uint16_t__before = UINT16_T__G__LogRowsToday;
        UINT8_T__G__TlmFlags = 0x00u;   /* برق شهر قطع = دشارژ */
        UINT32_T__G__LogLastRowMs = (uint32_t)millis() - SIMPLE_LOG_MIN_INTERVAL_MS - 10u;
        func__SimpleLog_OnFrame();
        func__T_Check(UINT16_T__G__LogRowsToday == (uint16_t)(uint16_t__before + 1u),
                      "قطع برق شهر برای شروع دشارژ یک ردیف می‌نویسد");

        /* A 500 mV discharge rise still bypasses the minute cooldown. */
        const uint16_t uint16_t__mid = UINT16_T__G__LogRowsToday;
        UINT32_T__G__TlmField[15] = UINT32_T__G__TlmField[15] + 500u;
        UINT32_T__G__LogLastRowMs = (uint32_t)millis() - SIMPLE_LOG_MIN_INTERVAL_MS - 10u;
        func__SimpleLog_OnFrame();
        func__T_Check(UINT16_T__G__LogRowsToday == (uint16_t)(uint16_t__mid + 1u),
                      "هر بالا آمدن در دشارژ، حتی داخل یک دقیقه، ردیف خودش را می‌نویسد");


        /* پایین‌رفتنِ همان اندازه، هنوز داخل دقیقه، بی‌صدا می‌ماند */
        const uint16_t uint16_t__mid2 = UINT16_T__G__LogRowsToday;
        UINT32_T__G__TlmField[15] = UINT32_T__G__TlmField[15] - 500u;
        UINT32_T__G__LogLastRowMs = (uint32_t)millis() - SIMPLE_LOG_MIN_INTERVAL_MS - 10u;
        func__SimpleLog_OnFrame();
        func__T_Check(UINT16_T__G__LogRowsToday == uint16_t__mid2,
                      "پایین‌رفتن در دشارژ هنوز داخل یک دقیقه ردیف نمی‌سازد");

        char row[256];uint32_t columns[SimpleLogCodec::Fields];
        func__SimpleLog_BuildRow(row,sizeof(row),0u,0u);
        func__T_Check(SimpleLogCodec::Fields==18u && SimpleLogCodec::parse(row,columns) &&
            columns[10]==UINT32_T__G__TlmField[17] && columns[11]==UINT32_T__G__TlmField[18] &&
            columns[12]==UINT32_T__G__TlmField[28] && columns[17]==UINT32_T__G__TlmField[12],
            "log has exactly 18 calibration columns, ending in channel 2 duty, not battery percent");

        /* برق شهر را برمی‌گردانیم تا وضعیت برای ادامهٔ تست‌ها مثل قبل بماند */
        UINT8_T__G__TlmFlags = 0x02u;
        UINT32_T__G__LogLastRowMs = (uint32_t)millis() - SIMPLE_LOG_MIN_INTERVAL_MS - 10u;
        func__SimpleLog_OnFrame();
    }

    /* ---- v1.108 (دستور ۲۰۲۶-۱۰-۲۴: «لاگ باید کامل باشد»): قطع/وصل برق شهر
       هرگز پشت پنجرهٔ ادغام نمی‌ماند. برد ممکن است همان لحظهٔ قطع، برق پنل را
       ببرد؛ پس ردیف باید بی‌درنگ به فلش برسد - تست عمداً پنجره را باز نمی‌کند. */
    {
        const uint16_t uint16_t__before = UINT16_T__G__LogRowsToday;
        UINT8_T__G__TlmFlags = 0x00u;   /* برق شهر قطع شد */
        func__SimpleLog_OnFrame();      /* داخل پنجرهٔ ادغام، نگه داشته می‌شود */
        UINT32_T__G__LogMainsQueuedMs = (uint32_t)millis() - SIMPLE_LOG_MAINS_FLUSH_MS - 10u;
        func__SimpleLog_Tick();
        func__T_Check(UINT16_T__G__LogRowsToday == (uint16_t)(uint16_t__before + 1u),
                      "قطع برق شهر در پنجرهٔ کوتاه برق شهر می‌نشیند، نه پنجرهٔ ۲ثانیه‌ای");
        UINT8_T__G__TlmFlags = 0x02u;   /* برق شهر وصل شد */
        func__SimpleLog_OnFrame();
        UINT32_T__G__LogMainsQueuedMs = (uint32_t)millis() - SIMPLE_LOG_MAINS_FLUSH_MS - 10u;
        func__SimpleLog_Tick();
        func__T_Check(UINT16_T__G__LogRowsToday == (uint16_t)(uint16_t__before + 2u),
                      "وصل برق شهر هم به همان سرعت ردیف می‌نویسد");
    }

    /* ---- v1.106 (دستور ۲۰۲۶-۱۰-۲۴): لاگ با وصل‌نبودن برد هم می‌نویسد ----
       پنل شاهدِ خودش است: بوت، «برد نیست»، ضربان و «برد آمد» - همه بدون فریم. */
    {
        (void)func__SimpleLog_Clear();
        BOOL__G__TlmSeen = false;
        BOOL__G__LogHasPrev = false;
        BOOL__G__LogBootRowPending = true;
        BOOL__G__LogLastRowValid = false;
        BOOL__G__LogLinkDown = false;
        UINT8_T__G__LogIndexCount = 0u;
        UINT32_T__G__LogDayCode = 0xFFFFFFFFu;
        UINT16_T__G__LogRowsToday = 0u;
        UINT16_T__G__LogPendingMask = 0u;
        BOOL__G__LogMainsQueuedValid = false;

        func__SimpleLog_Tick();
        func__T_Check(UINT16_T__G__LogRowsToday == 1u,
                      "با بردِ هرگز وصل‌نشده، ردیف بوت نوشته می‌شود");

        /* سکوت از شروع نشست: یک ردیف «اتصال قطع است» */
        UINT32_T__G__LogLastRowMs = (uint32_t)millis() - SIMPLE_LOG_MIN_INTERVAL_MS - 10u;
        UINT32_T__G__LogSessionStartMs = (uint32_t)millis() - SIMPLE_LOG_LINK_TIMEOUT_MS - 10u;
        func__SimpleLog_Tick();
        func__T_Check(UINT16_T__G__LogRowsToday == 2u,
                      "با سکوتِ برد از همان شروع، ردیف «اتصال قطع است» نوشته می‌شود");
        func__T_Check(BOOL__G__LogLinkDown != false,
                      "وضعیت قطع ثبت می‌ماند تا با اولین فریم جفت شود");

        /* ضربان هم بدون برد ادامه می‌یابد */
        UINT32_T__G__LogLastBeatSec = func__Simple_NowSec() - (SIMPLE_LOG_HEARTBEAT_MS / 1000u);
        UINT32_T__G__LogLastRowMs = (uint32_t)millis() - SIMPLE_LOG_HEARTBEAT_MS;
        func__SimpleLog_Tick();
        func__T_Check(UINT16_T__G__LogRowsToday == 3u,
                      "ضربان «زنده‌ام» هم بدون برد ادامه می‌یابد");

        /* اولین فریمِ دیررسیده: جفتِ همان قطع، «اتصال برقرار شد» */
        UINT32_T__G__TlmField[15] = 24000u;
        UINT8_T__G__TlmFlags = 0x02u;
        UINT32_T__G__LogLastRowMs = (uint32_t)millis() - SIMPLE_LOG_MIN_INTERVAL_MS - 10u;
        func__SimpleLog_OnFrame();
        func__T_Check(UINT16_T__G__LogRowsToday == 4u,
                      "اولین فریم، ردیف «اتصال برقرار شد» را جفتِ قطع می‌نویسد");
    }

    /* ضربان: در یک بازهٔ کامل هیچ اتفاقی نمی‌افتد، یک ردیف «زنده‌ام» نوشته می‌شود */
    {
        const uint16_t uint16_t__before = UINT16_T__G__LogRowsToday;
        UINT32_T__G__LastTlmMs = (uint32_t)millis();
        UINT32_T__G__LogLastBeatSec = func__Simple_NowSec() - (SIMPLE_LOG_HEARTBEAT_MS / 1000u);
        UINT32_T__G__LogLastRowMs = (uint32_t)millis() - SIMPLE_LOG_HEARTBEAT_MS;
        UINT32_T__G__LastTlmMs = (uint32_t)millis();
        func__SimpleLog_Tick();
        func__T_Check(UINT16_T__G__LogRowsToday == (uint16_t)(uint16_t__before + 1u),
                      "بعد از یک بازهٔ آرام، یک ردیف «زنده‌ام» نوشته می‌شود");
        char char__ptr_tail[1024];
        (void)func__SimpleLog_Tail(char__ptr_tail, sizeof(char__ptr_tail), 0u, 10u);
        std::string string__beat(char__ptr_tail);
        func__T_Check(string__beat.find(",5,") != std::string::npos,
                      "آن ردیف یادداشت ضربان را دارد");
    }

    /* ---- v1.112: یک نوشتنِ ردشده کل فایل روز را پنهان نمی‌کند ---- */
    {
        char char__ptr_day[SIMPLE_LOG_PATH_MAX];
        char char__ptr_text[4096];
        uint32_t uint32_t__day = func__SimpleLog_TodayCode();
        uint8_t uint8_t__i;
        uint32_t uint32_t__lines = 0u;

        func__SimpleLog_PathOf(char__ptr_day, uint32_t__day);
        (void)LittleFS.remove(char__ptr_day);
        for (uint8_t__i = 0u; uint8_t__i < 3u; uint8_t__i++)
        {
            char char__ptr_row[128];
            (void)snprintf(char__ptr_row, sizeof(char__ptr_row),
                           "179275680%d,10,1,0,1,2,24000,22000,26000,0,0,0,0,0,0,0,0,0",
                           (int)uint8_t__i);
            (void)func__SimpleLog_AppendRow(uint32_t__day, char__ptr_row);
        }
        UINT8_T__G__LogRamHead = 0u;
        UINT8_T__G__LogRamCount = 0u;
        (void)func__SimpleLog_RamPush("1792756809,14,64,0,1,2,24000,22000,26000,0,0,0,0,0,0,0,0,0");
        (void)func__SimpleLog_RamPush("1792756810,15,512,0,1,2,24000,22000,26000,0,0,0,0,0,0,0,0,0");
        UINT8_T__G__LogWriteFault = 1u;

        (void)func__SimpleLog_Tail(char__ptr_text, sizeof(char__ptr_text), uint32_t__day, 30u);
        {
            size_t size_t__i;
            for (size_t__i = 0u; char__ptr_text[size_t__i] != '\0'; size_t__i++)
            {
                if (char__ptr_text[size_t__i] == '\n') { uint32_t__lines++; }
            }
        }
        func__T_Check(uint32_t__lines == 5u,
                      "کارت لاگ سه ردیف فایل و دو ردیف رم را با هم نشان می‌دهد");
        func__T_Check(char__ptr_text[0] == '1',
                      "اولین ردیف کارت، قدیمی‌ترین ردیف فایل است");

        /* روزِ بی‌ردیف باید خالی بماند، نه اینکه از رم چیزی بسازد */
        char__ptr_text[0] = '\0';
        (void)func__SimpleLog_Tail(char__ptr_text, sizeof(char__ptr_text), 20260101u, 30u);
        func__T_Check(char__ptr_text[0] == '\0',
                      "روزِ بی‌ردیف خالی می‌ماند و از رم ردیف نمی‌سازد");

        /* فایل‌سیستم خاموش: فهرست روزها باز هم امروز را نام می‌برد */
        UINT8_T__G__LogRamCount = 0u;
        UINT8_T__G__LogWriteFault = 0u;
        BOOL__G__FsOk = false;
        (void)func__SimpleLog_Days(char__ptr_text, sizeof(char__ptr_text));
        {
            char char__ptr_want[16];
            (void)snprintf(char__ptr_want, sizeof(char__ptr_want), "%08lu",
                           (unsigned long)uint32_t__day);
            func__T_Check(strcmp(char__ptr_text, char__ptr_want) == 0,
                          "با فایل‌سیستم خاموش، فهرست روزها باز هم امروز را نام می‌برد");
        }
        BOOL__G__FsOk = true;

        /* پاک‌کردن وضعیت برای تست‌های بعدی */
        UINT8_T__G__LogWriteFault = 0u;
        (void)LittleFS.remove(char__ptr_day);
        UINT32_T__G__LogDayCode = 0xFFFFFFFFu;
        UINT16_T__G__LogRowsToday = 0u;
    }

    (void)func__SimpleLog_Clear();
    func__T_Check((UINT8_T__G__LogIndexCount == 0u) && (!LittleFS.exists(char__path)),
                  "پاک کردن، فایل روزها را برمی‌دارد");


    /* بودجهٔ حجم: روزهای بزرگ‌تر از بودجه، از قدیمی‌ترین حذف می‌شوند */
    {
        const uint32_t uint32_t__days[3] = { 20261001u, 20261002u, 20261003u };
        std::string string__big(80000u, 'x');
        UINT8_T__G__LogIndexCount = 0u;
        for (uint8_t uint8_t__k = 0u; uint8_t__k < 3u; uint8_t__k++)
        {
            char char__ptr_day[SIMPLE_LOG_PATH_MAX];
            func__SimpleLog_PathOf(char__ptr_day, uint32_t__days[uint8_t__k]);
            File file__big = LittleFS.open(char__ptr_day, "w");
            if (file__big) { file__big.print(string__big.c_str()); file__big.close(); }
            UINT32_T__G__LogIndexDay[UINT8_T__G__LogIndexCount] = uint32_t__days[uint8_t__k];
            UINT8_T__G__LogIndexCount++;
        }
        func__SimpleLog_TrimDays();
        func__T_Check(UINT8_T__G__LogIndexCount == 1u,
                      "روزهای بیشتر از بودجهٔ حجم، از قدیمی‌ترین حذف می‌شوند");
        func__T_Check(UINT32_T__G__LogIndexDay[0] == 20261003u,
                      "روزی که می‌ماند جدیدترین است");
        for (uint8_t uint8_t__i = 0u; uint8_t__i < 3u; uint8_t__i++)
        {
            char char__ptr_day[SIMPLE_LOG_PATH_MAX];
            func__SimpleLog_PathOf(char__ptr_day, uint32_t__days[uint8_t__i]);
            (void)LittleFS.remove(char__ptr_day);
        }

    /* یک ماه تاریخچه: ۳۰ روز عادی داخل بودجه جا می‌شود و روز بعدی قدیمی‌ترین را می‌برد */
    {
        func__Simple_TimeSet(1788048000u,true); // 2026-08-30: fixtures cover the current 30 calendar days.
        const uint16_t uint16_t__days = 30u;
        const uint32_t uint32_t__rowBytes = 300u;   /* اندازهٔ اندازه‌گیری‌شدهٔ یک روز عادی */
        char char__ptr_day[SIMPLE_LOG_PATH_MAX];
        std::string string__row(uint32_t__rowBytes - 1u, 'y');
        (void)func__SimpleLog_Clear();
        UINT8_T__G__LogIndexCount = 0u;
        for (uint16_t uint16_t__k = 0u; uint16_t__k < uint16_t__days; uint16_t__k++)
        {
            uint32_t uint32_t__code = 20260801u + uint16_t__k;
            func__SimpleLog_PathOf(char__ptr_day, uint32_t__code);
            File file__day = LittleFS.open(char__ptr_day, "w");
            if (file__day) { file__day.print(string__row.c_str()); file__day.close(); }
            UINT32_T__G__LogIndexDay[UINT8_T__G__LogIndexCount] = uint32_t__code;
            UINT8_T__G__LogIndexCount++;
        }
        func__SimpleLog_TrimDays();
        func__T_Check(UINT8_T__G__LogIndexCount == (uint8_t)uint16_t__days,
                      "۳۰ روز تاریخچهٔ عادی داخل سهم فعلی لاگ جا می‌شود");
        func__T_Check(UINT32_T__G__LogIndexDay[0] == 20260801u,
                      "وقتی جا هست، قدیمی‌ترین روز هم می‌ماند");
        {
            func__Simple_TimeSet(1788134400u,true); // Advance the calendar with the added day.
            uint32_t uint32_t__code = 20260801u + uint16_t__days;
            func__SimpleLog_PathOf(char__ptr_day, uint32_t__code);
            File file__extra = LittleFS.open(char__ptr_day, "w");
            if (file__extra) { file__extra.print(string__row.c_str()); file__extra.close(); }
            UINT32_T__G__LogIndexDay[UINT8_T__G__LogIndexCount] = uint32_t__code;
            UINT8_T__G__LogIndexCount++;
        }
        func__SimpleLog_TrimDays();
        func__T_Check((UINT8_T__G__LogIndexCount == (uint8_t)uint16_t__days) &&
                      (UINT32_T__G__LogIndexDay[0] == 20260802u),
                      "روز سی‌ویکم فقط قدیمی‌ترین روز را حذف می‌کند");
        for (uint16_t uint16_t__k = 0u; uint16_t__k <= uint16_t__days; uint16_t__k++)
        {
            func__SimpleLog_PathOf(char__ptr_day, 20260801u + uint16_t__k);
            (void)LittleFS.remove(char__ptr_day);
        }
    }

    /* Unknown wall time blocks samples; historical day-zero files stay readable. */
    {
        (void)func__SimpleLog_Clear();
        (void)LittleFS.remove("/evt-00000000.csv");
        BOOL__G__TimeValid = false;
        BOOL__G__LogHasPrev = false;
        BOOL__G__LogBootRowPending = true;
        BOOL__G__LogLastRowValid = false;
        UINT8_T__G__LogIndexCount = 0u;
        UINT32_T__G__LogDayCode = 0xFFFFFFFFu;
        UINT16_T__G__LogRowsToday = 0u;
        UINT16_T__G__LogPendingMask = 0u;
        UINT8_T__G__TlmFlags = 0x02u;
        UINT32_T__G__TlmField[15] = 23800u;

        func__SimpleLog_Tick();
        func__T_Check(!LittleFS.exists("/evt-00000000.csv"),
                      "بدون ساعت، نمونهٔ عادی حتی در فایل روز صفر هم ثبت نمی‌شود");
        {File old=LittleFS.open("/evt-00000000.csv","w");old.print(SIMPLE_LOG_CLOCK_GAP_ROW);old.close();}
        BOOL__G__LogScanValid=false;
        func__SimpleLog_OnFrame();   /* کاشتن وضعیت قبلی برای تشخیص تغییر */

        func__Simple_TimeSet(1792756800u, false);
        UINT8_T__G__TlmFlags = 0x00u;
        UINT32_T__G__LogLastRowMs = (uint32_t)millis() - SIMPLE_LOG_MIN_INTERVAL_MS - 10u;
        func__SimpleLog_OnFrame();
        func__T_Check(UINT8_T__G__LogIndexCount == 2u,
                      "بعد از رسیدن ساعت، فایل روزِ امروز هم به فهرست اضافه می‌شود");
        func__T_Check(LittleFS.exists("/evt-00000000.csv"),
                      "فایل «بدون ساعت» دور ریخته نمی‌شود");
        {
            char char__zeroTail[512];
            (void)func__SimpleLog_Tail(char__zeroTail, sizeof(char__zeroTail), SIMPLE_LOG_DAY_ZERO, 10u);
            std::string string__zero(char__zeroTail);
            func__T_Check(string__zero.rfind("0,", 0u) == 0u,
                          "خواندن صریح روز صفر (00000000) حتی پس از ساخته‌شدن فایل امروز همان فایل بدون ساعت را برمی‌گرداند");
        }
        {
            BOOL__G__FsOk = false;
            UINT8_T__G__LogRamHead = 0u;
            UINT8_T__G__LogRamCount = 0u;
            BOOL__G__LogHasPrev = false;
            BOOL__G__LogBootRowPending = true;
            BOOL__G__LogLastRowValid = false;
            BOOL__G__LogDayFull = false;
            UINT16_T__G__LogRowsToday = 0u;
            UINT16_T__G__LogPendingMask = 0u;
            func__SimpleLog_Tick();
            char char__ramTail[512];
            (void)func__SimpleLog_Tail(char__ramTail, sizeof(char__ramTail), SIMPLE_LOG_DAY_AUTO, 10u);
            func__T_Check(strlen(char__ramTail) > 0u,
                          "در صورت غیرفعال بودن فایل‌سیستم فلش هم رویدادها در حلقهٔ رم ثبت و خوانده می‌شوند");
            (void)func__SimpleLog_Clear();
            BOOL__G__FsOk = true;
        }
    }

    /* فلشی که نوشتن را رد می‌کند (۲۰۲۶-۱۰-۲۷): همان ایراد پنل فنی. ردیف
       نباید گم شود، خرابی باید گزارش شود، و اولین نوشتن سالم گزارش را پاک
       کند. */
    {
        (void)func__SimpleLog_Clear();
        (void)LittleFS.remove("/evt-00000000.csv");
        SIM_BOOL__G__RefuseWrites = true;
        BOOL__G__FsOk = true;
        UINT8_T__G__LogWriteFault = 0u;
        UINT8_T__G__LogRamHead = 0u;
        UINT8_T__G__LogRamCount = 0u;
        UINT8_T__G__LogIndexCount = 0u;
        UINT32_T__G__LogDayCode = 0xFFFFFFFFu;
        UINT16_T__G__LogRowsToday = 0u;
        BOOL__G__LogDayFull = false;
        BOOL__G__LogHasPrev = false;
        BOOL__G__LogBootRowPending = true;
        BOOL__G__LogLastRowValid = false;
        BOOL__G__LogLinkDown = false;
        UINT16_T__G__LogPendingMask = 0u;
        UINT8_T__G__TlmFlags = 0x02u;
        UINT32_T__G__TlmField[15] = 24000u;
        func__Simple_TimeSet(1792756800u, false);

        func__SimpleLog_Tick();
        func__T_Check(UINT8_T__G__LogWriteFault != 0u,
                      "نوشتن ردشده روی فلش گزارش می‌شود (شمارندهٔ خطا بالا می‌رود)");
        func__T_Check(UINT8_T__G__LogRamCount == 1u,
                      "ردیفی که فلش نپذیرفت در حلقهٔ رم می‌ماند و گم نمی‌شود");
        {
            char char__refused[512];
            (void)func__SimpleLog_Tail(char__refused, sizeof(char__refused), SIMPLE_LOG_DAY_AUTO, 10u);
            func__T_Check(strlen(char__refused) > 0u,
                          "خواندن تاریخچه در همین حالت ردیف را نشان می‌دهد، نه کارت خالی");
        }

        SIM_BOOL__G__RefuseWrites = false;
        UINT8_T__G__TlmFlags = 0x00u;
        UINT32_T__G__LogLastRowMs = (uint32_t)millis() - SIMPLE_LOG_MIN_INTERVAL_MS - 10u;
        func__SimpleLog_OnFrame();   /* کاشتن وضعیت قبلی: برق شهر قطع */
        UINT8_T__G__TlmFlags = 0x02u;   /* برق شهر آمد - یک تغییر واقعی */
        UINT32_T__G__LogLastRowMs = (uint32_t)millis() - SIMPLE_LOG_MIN_INTERVAL_MS - 10u;
        func__SimpleLog_OnFrame();
        func__T_Check(UINT8_T__G__LogWriteFault == 0u,
                      "اولین نوشتن سالم، گزارش خرابی را پاک می‌کند");
        func__T_Check(UINT16_T__G__LogRowsToday >= 1u,
                      "و آن ردیف واقعاً در فایل روز نشست");
        (void)func__SimpleLog_Clear();
    }

    /* روز شلوغ: جدیدترین ردیف‌ها باید بیایند، نه قدیمی‌ترین‌ها */
    {
        const uint32_t uint32_t__busy = 20261005u;
        char char__busyPath[SIMPLE_LOG_PATH_MAX];
        func__SimpleLog_PathOf(char__busyPath, uint32_t__busy);
        (void)LittleFS.remove(char__busyPath);
        {
            File file__busy = LittleFS.open(char__busyPath, "w");
            std::string string__rows = SIMPLE_LOG_HEADER;
            if (file__busy)
            {
                file__busy.print(string__rows.c_str());
                for (int int__k = 1; int__k <= 40; int__k++)
                {
                    uint32_t values[SimpleLogCodec::Fields];
                    for(unsigned i=0;i<SimpleLogCodec::Fields;i++)values[i]=UINT32_MAX;
                    values[0]=4000000000u+(uint32_t)int__k;values[1]=4000000000u;
                    values[2]=1024u;values[3]=100u+(uint32_t)int__k;values[4]=1u;
                    values[5]=255u;values[9]=255u;values[17]=(uint32_t)int__k;
                    std::string line;
                    for(unsigned i=0;i<SimpleLogCodec::Fields;i++)
                        line+=std::to_string(values[i])+(i+1u==SimpleLogCodec::Fields ? "\n" : ",");
                    file__busy.print(line.c_str());
                }
                file__busy.close();
            }
        }
        {
            char char__busyTail[512];
            std::string string__got;
            size_t size_t__lastBreak;

            (void)func__SimpleLog_Tail(char__busyTail, sizeof(char__busyTail), uint32_t__busy, 30u);
            string__got = char__busyTail;
            func__T_Check(string__got.size() <= sizeof(char__busyTail),
                          "پاسخ تاریخچه در بافر خودش می‌ماند");
            func__T_Check(string__got.find(",140,") != std::string::npos,
                          "جدیدترین ردیف روز شلوغ در پاسخ هست");
            func__T_Check(string__got.find(",101,") == std::string::npos,
                          "قدیمی‌ترین ردیف روز شلوغ دور ریخته می‌شود، نه جدیدترین");
            std::string string__lastLine = string__got;
            while ((!string__lastLine.empty()) &&
                   (string__lastLine[string__lastLine.size() - 1u] == '\n'))
            {
                string__lastLine.erase(string__lastLine.size() - 1u);
            }
            size_t__lastBreak = string__lastLine.rfind('\n');
            if (size_t__lastBreak != std::string::npos)
            {
                string__lastLine = string__lastLine.substr(size_t__lastBreak + 1u);
            }
            func__T_Check(string__lastLine.find(",140,") != std::string::npos,
                          "آخرین خط پاسخ همان جدیدترین ردیف روز است (کامل، نه نصفه)");
        }
        (void)LittleFS.remove(char__busyPath);
    }

    /* ردیف‌های منتظر در رم، با سالم شدن فلش به فایل روز خودشان برمی‌گردند */
    {
        char char__dayPath[SIMPLE_LOG_PATH_MAX];
        (void)func__SimpleLog_Clear();
        (void)LittleFS.remove("/evt-00000000.csv");
        func__Simple_TimeSet(1792756800u, false);
        INT32_T__G__LogTzSec = 12600;
        BOOL__G__FsOk = true;
        UINT8_T__G__LogWriteFault = 0u;
        UINT8_T__G__LogRamHead = 0u;
        UINT8_T__G__LogRamCount = 0u;
        UINT16_T__G__LogDroppedRows = 0u;
        UINT8_T__G__LogIndexCount = 0u;
        UINT32_T__G__LogDayCode = 0xFFFFFFFFu;
        UINT16_T__G__LogRowsToday = 0u;
        BOOL__G__LogDayFull = false;
        BOOL__G__LogMarkerDone = false;
        BOOL__G__LogHasPrev = false;
        BOOL__G__LogBootRowPending = true;
        BOOL__G__LogLastRowValid = false;
        UINT16_T__G__LogPendingMask = 0u;
        UINT8_T__G__TlmFlags = 0x02u;
        UINT32_T__G__TlmField[15] = 24000u;
        func__SimpleLog_PathOf(char__dayPath, func__SimpleLog_TodayCode());
        (void)LittleFS.remove(char__dayPath);

        SIM_BOOL__G__RefuseWrites = true;
        func__SimpleLog_Tick();
        SIM_BOOL__G__RefuseWrites = false;
        func__T_Check(UINT8_T__G__LogRamCount == 1u,
                      "ردیفِ ردشده در رم منتظر می‌ماند");

        /* قبل از رسیدن فاصلهٔ ۳۰ ثانیه‌ای، Tick به فلش نمی‌کوبد */
        func__SimpleLog_Tick();
        func__T_Check(UINT8_T__G__LogRamCount == 1u,
                      "پیش از گذشتن مهلت خنک‌شدن ۳۰ ثانیه‌ای، حلقهٔ اصلی به فلش نمی‌کوبد");

        /* پس از گذشتن فاصلهٔ مجاز، فلش سالم شده و Tick ردیف را برمی‌گرداند */
        UINT32_T__G__LogLastDrainMs = (uint32_t)millis() - SIMPLE_LOG_DRAIN_RETRY_MS - 10u;
        func__SimpleLog_Tick();
        func__T_Check(UINT8_T__G__LogRamCount == 0u,
                      "با سالم شدن فلش، ردیف منتظر به فایل روز برگردانده می‌شود");
        func__T_Check(LittleFS.exists(char__dayPath),
                      "و فایل همان روز ساخته می‌شود");
        {
            char char__drained[512];
            (void)func__SimpleLog_Tail(char__drained, sizeof(char__drained), SIMPLE_LOG_DAY_AUTO, 10u);
            func__T_Check(strlen(char__drained) > 0u,
                          "و همان ردیف از فلش خوانده می‌شود");
        }

        /* حلقهٔ رم پر شود: ردیف‌های دورریخته شمرده می‌شوند */
        SIM_BOOL__G__RefuseWrites = true;
        {
            SIMPLE_WEB_SERVER_T__G__Server.simClear();
            func__Simple_HttpEventLog();
            func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simHeader("X-Log-Lost") == "0",
                          "در حالت سالم، شمار ردیف‌های ازدست‌رفته صفر است");
        }
        for (uint8_t uint8_t__k = 0u; uint8_t__k < (SIMPLE_LOG_RAM_ROWS + 3u); uint8_t__k++)
        {
            (void)func__SimpleLog_WriteRow(0u, SIMPLE_LOG_NOTE_NONE);
        }
        func__T_Check(UINT8_T__G__LogRamCount == SIMPLE_LOG_RAM_ROWS,
                      "حلقهٔ رم تا سقف خودش پر می‌شود");
        func__T_Check(UINT16_T__G__LogDroppedRows == 3u,
                      "هر ردیفی که حلقه ناچار دور ریخت شمرده می‌شود");
        {
            SIMPLE_WEB_SERVER_T__G__Server.simClear();
            func__Simple_HttpEventLog();
            func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simHeader("X-Log-Lost") == "3",
                          "و صفحه شمار ردیف‌های دورریخته را می‌بیند");
        }
        SIM_BOOL__G__RefuseWrites = false;
        UINT8_T__G__LogRamHead = 0u;
        UINT8_T__G__LogRamCount = 0u;
        UINT16_T__G__LogDroppedRows = 0u;
        UINT8_T__G__LogWriteFault = 0u;
        (void)func__SimpleLog_Clear();
    }

    /* دنبالهٔ خراب: ردیفی که پایان‌بند ندارد، ردیف بعدی را نمی‌خورد */
    {
        char char__cutPath[SIMPLE_LOG_PATH_MAX];
        (void)func__SimpleLog_Clear();
        func__Simple_TimeSet(1792756800u, false);
        INT32_T__G__LogTzSec = 12600;
        BOOL__G__FsOk = true;
        UINT8_T__G__LogWriteFault = 0u;
        UINT8_T__G__LogIndexCount = 0u;
        UINT32_T__G__LogDayCode = 0xFFFFFFFFu;
        UINT16_T__G__LogRowsToday = 0u;
        BOOL__G__LogDayFull = false;
        BOOL__G__LogMarkerDone = false;
        BOOL__G__LogBootRowPending = true;
        BOOL__G__LogLastRowValid = false;
        UINT16_T__G__LogPendingMask = 0u;
        func__SimpleLog_PathOf(char__cutPath, func__SimpleLog_TodayCode());
        (void)LittleFS.remove(char__cutPath);
        {
            File file__cut = LittleFS.open(char__cutPath, "w");
            if (file__cut)
            {
                file__cut.print(SIMPLE_LOG_HEADER);
                file__cut.print("1792756000,1,1024,0,1,0,0,0,0,0,12000,11900,0,0,0,0,0,0");
                file__cut.close();
            }
        }
        func__SimpleLog_Tick();
        {
            char char__cutTail[512];
            (void)func__SimpleLog_Tail(char__cutTail, sizeof(char__cutTail), SIMPLE_LOG_DAY_AUTO, 10u);
            std::string string__cut(char__cutTail);
            func__T_Check(string__cut.find(",12000,11900,") != std::string::npos,
                          "ردیفِ نیمه‌نوشتهٔ پیش از قطع برق خوانا می‌ماند");
            func__T_Check(string__cut.find(",0,0\n") != std::string::npos,
                          "و پایان‌بندش نوشته می‌شود تا ردیف بعدی به آن نچسبد");
        }
        (void)func__SimpleLog_Clear();
        (void)LittleFS.remove(char__cutPath);
    }
    }
}

/* ==================== دست‌دادن دوطرفه با برد (v1.111) ====================
   چرا این بخش: تا امروز تنها نشانهٔ ارتباط، آمدن تله‌متری بود. آن فقط می‌گوید
   برد حرف می‌زند؛ نمی‌گوید ESP هم به برد می‌رسد و نمی‌گوید ارتباط «درست» است.
   اکنون ESP هر ۲ ثانیه HELLO می‌فرستد و برد با HELLO_ACK جواب می‌دهد و در آن
   سلامت دریافت خودش را می‌گوید. اینجا همان توابع خود برنامه صدا زده می‌شوند:
   - قاب HELLO بایت‌به‌بایت (SOF، نسخه، نوع ۰x40، طول ۸، CRC) بررسی می‌شود.
   - رسیدن پاسخ: وضعیت «دوطرفه سالم» و مقدارهای گزارش برد ثبت می‌شوند.
   - سکوت برد: بعد از مهلت، ارتباط قطع اعلام می‌شود و شمرده می‌شود.
   اجرا: bash ESP_USER/Tester/run_simple_tests.sh */
static void func__T_TestHandshake(void)
{
    uint8_t uint8_t__frame[64];
    uint8_t uint8_t__payload[SIMPLE_HELLO_ACK_LEN];
    uint8_t uint8_t__byte;
    uint16_t uint16_t__len;
    uint16_t uint16_t__i;
    uint16_t uint16_t__crc = SIMPLE_LINK_CRC16_INIT;

    (void)printf("\n== دست‌دادن دوطرفه با برد (v1.111) ==\n");

    /* ۱) قاب HELLO که ESP می‌فرستد */
    while (Serial.takeEspByte(&uint8_t__byte)) { }
    func__Simple_SendHello();
    uint16_t__len = 0u;
    while (Serial.takeEspByte(&uint8_t__byte))
    {
        if (uint16_t__len < (uint16_t)sizeof(uint8_t__frame))
        {
            uint8_t__frame[uint16_t__len] = uint8_t__byte;
        }
        uint16_t__len++;
    }
    uint16_t__len = (uint16_t)(SIMPLE_LINK_HEADER_SIZE + SIMPLE_HELLO_LEN + SIMPLE_LINK_CRC_SIZE);
    func__T_Check(uint8_t__frame[0] == SIMPLE_LINK_SOF_BYTE0 &&
                  uint8_t__frame[1] == SIMPLE_LINK_SOF_BYTE1,
                  "قاب دست‌دادن با SOF درست شروع می‌شود");
    func__T_Check(uint8_t__frame[2] == (uint8_t)SIMPLE_LINK_PROTOCOL_VERSION,
                  "نسخهٔ سیم در قاب دست‌دادن درست است");
    func__T_Check(uint8_t__frame[3] == (uint8_t)SIMPLE_MSG_HELLO,
                  "نوع پیام ۰x40 (HELLO) است");
    func__T_Check(uint8_t__frame[4] == 8u && uint8_t__frame[5] == 0u,
                  "طول پیام دست‌دادن ۸ بایت است");
    func__T_Check(uint8_t__frame[6] == (uint8_t)SIMPLE_LINK_PROTOCOL_VERSION &&
                  uint8_t__frame[7] == (uint8_t)SIMPLE_ESP_FW_VERSION &&
                  uint8_t__frame[8] == (uint8_t)SIMPLE_ESP_ROLE_USER,
                  "پیام دست‌دادن نسخه، نسخهٔ پنل و نقش را می‌برد");
    uint16_t__crc = func__Simple_Crc16(uint16_t__crc, (uint8_t)SIMPLE_LINK_PROTOCOL_VERSION);
    uint16_t__crc = func__Simple_Crc16(uint16_t__crc, (uint8_t)SIMPLE_MSG_HELLO);
    uint16_t__crc = func__Simple_Crc16(uint16_t__crc, 8u);
    uint16_t__crc = func__Simple_Crc16(uint16_t__crc, 0u);
    for (uint16_t__i = 0u; uint16_t__i < (uint16_t)SIMPLE_HELLO_LEN; uint16_t__i++)
    {
        uint16_t__crc = func__Simple_Crc16(uint16_t__crc, uint8_t__frame[SIMPLE_LINK_HEADER_SIZE + uint16_t__i]);
    }
    func__T_Check(uint8_t__frame[uint16_t__len - 2u] == (uint8_t)(uint16_t__crc & 0xFFu) &&
                  uint8_t__frame[uint16_t__len - 1u] == (uint8_t)((uint16_t__crc >> 8) & 0xFFu),
                  "CRC قاب دست‌دادن همان چیزی است که برد محاسبه می‌کند");

    /* ۲) پاسخ برد: هویت، سلامت دریافت خودش و بازپس آپتایم ما */
    for (uint16_t__i = 0u; uint16_t__i < (uint16_t)SIMPLE_HELLO_ACK_LEN; uint16_t__i++)
    {
        uint8_t__payload[uint16_t__i] = 0u;
    }
    uint8_t__payload[0] = (uint8_t)SIMPLE_LINK_PROTOCOL_VERSION;
    uint8_t__payload[1] = 111u;              /* نسخهٔ فرم‌ور برد */
    uint8_t__payload[2] = 0x0Fu;             /* همهٔ ماژول‌ها */
    uint8_t__payload[8] = 0x34u;             /* فریم سالم از دید برد = 52 */
    uint8_t__payload[12] = 0u;               /* خطای CRC برد = 0 */
    uint8_t__payload[13] = 0u;
    uint8_t__payload[16] = (uint8_t)(171u & 0xFFu);  /* تعداد پارامتر */
    uint8_t__payload[18] = (uint8_t)(100u & 0xFFu);  /* دورهٔ تله‌متری ۱۰۰ms */
    uint16_t__len = func__T_MakeFrame(uint8_t__frame, SIMPLE_MSG_HELLO_ACK,
                                      uint8_t__payload, (uint16_t)SIMPLE_HELLO_ACK_LEN);
    Serial.boardToEsp(uint8_t__frame, (size_t)uint16_t__len);
    func__Simple_DrainSerial();

    func__T_Check(BOOL__G__HelloSeen, "با رسیدن پاسخ برد، ارتباط دوطرفه سالم اعلام می‌شود");
    func__T_Check(UINT8_T__G__BoardFwVersion == 111u, "نسخهٔ فرم‌ور برد از پاسخ خوانده می‌شود");
    func__T_Check(UINT32_T__G__BoardRxFrames == 52u, "تعداد فریم سالمِ دیده‌شده توسط برد خوانده می‌شود");
    func__T_Check(UINT16_T__G__BoardCrcErrors == 0u && UINT16_T__G__BoardVerErrors == 0u,
                  "خطای CRC و ناهم‌نسخگی برد (صفر = ارتباط درست) خوانده می‌شود");
    func__T_Check(UINT16_T__G__BoardParamCount == 171u && UINT16_T__G__BoardPeriodMs == 100u,
                  "تعداد پارامتر و دورهٔ تله‌متری برد خوانده می‌شود");
    func__T_Check(UINT32_T__G__HelloAckCount == 1u, "پاسخ‌های برد شمرده می‌شوند");

    /* ۳) سکوت برد: بعد از مهلت، ارتباط قطع اعلام و شمرده می‌شود */
    UINT32_T__G__LastHelloAckMs = (uint32_t)millis() - SIMPLE_HELLO_TIMEOUT_MS - 10u;
    func__Simple_HandshakeTick((uint32_t)millis());
    func__T_Check(!BOOL__G__HelloSeen, "با سکوت برد، ارتباط دوطرفه قطع اعلام می‌شود");
    func__T_Check(UINT32_T__G__HelloLossCount == 1u, "قطع ارتباط یک بار شمرده می‌شود");

    /* ۴) پاسخ با طول غلط نباید ارتباط بسازد */
    UINT32_T__G__LastHelloAckMs = (uint32_t)millis() - SIMPLE_HELLO_TIMEOUT_MS - 10u;
    func__Simple_HandshakeTick((uint32_t)millis());
    uint16_t__len = func__T_MakeFrame(uint8_t__frame, SIMPLE_MSG_HELLO_ACK, uint8_t__payload, 8u);
    Serial.boardToEsp(uint8_t__frame, (size_t)uint16_t__len);
    func__Simple_DrainSerial();
    func__T_Check(!BOOL__G__HelloSeen, "پاسخ با طول غلط نادیده گرفته می‌شود");
}

/* ---- v1.113: فایل روزی که فهرست نمی‌شناخت، و ردیف بروزرسانی فرم‌ور ----
   [EN] Two user reports of 2026-10-28: rows that the clear button could not
        delete, and one record per firmware update with no conditions.
   [FA] دو گزارش کاربر ۲۰۲۶-۱۰-۲۸: ردیف‌هایی که دکمهٔ پاک‌کردن نمی‌توانست
        حذفشان کند، و یک رکورد برای هر بروزرسانی فرم‌ور، بدون هیچ شرطی. */
static void func__T_TestClearOrphansAndUpdateRow(void)
{
    (void)printf("\n-- v1.113: فایل روزِ بیرون از فهرست و ردیف بروزرسانی --\n");

    /* ۱) فایل روزی که هیچ فهرستی آن را به یاد ندارد (همان حالتی که روی برد
          دیده شد: ردیف روی فلش هست، در فهرست نیست و پاک نمی‌شود). */
    (void)func__SimpleLog_Clear();
    {
        File file__orphan = LittleFS.open("/evt-20250101.csv", "w");

        if (file__orphan) {
            file__orphan.print("# روز قدیمی\n100,2,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0\n");
            file__orphan.close();
        }
    }
    (void)func__SimpleLog_ScanDays(true);
    {
        char char__days[128];

        char__days[0] = '\0';
        (void)func__SimpleLog_Days(char__days, sizeof char__days);
        func__T_Check(std::string(char__days).find("20250101") != std::string::npos,
                      "فایل روزی که در فهرست نبود، حالا در فهرست روزها دیده می‌شود");
        func__T_Check(func__SimpleLog_Clear() == 1u,
                      "همان فایل روز با «پاک کردن تاریخچه» پاک می‌شود");
        func__T_Check(!LittleFS.exists("/evt-20250101.csv"),
                      "و بعد از پاک‌کردن دیگر روی فلش نیست");
    }

    /* ۲) ردیف بروزرسانی: مهر نسخهٔ کهنه روی فلش، فرم‌ور در حال اجرا تازه */
    (void)func__SimpleLog_Clear();
    {
        File file__time = LittleFS.open(SIMPLE_TIME_FILE, "w");

        if (file__time) {
            file__time.print("{\"ts\":0,\"tz\":0,\"fw\":1}");
            file__time.close();
        }
    }
    BOOL__G__LogUpdatePending = false;
    func__SimpleLog_Begin();
    func__T_Check(BOOL__G__LogUpdatePending,
                  "نسخهٔ کهنهٔ روی فلش، بروزرسانی فرم‌ور را اعلام می‌کند");
    func__T_Check(func__SimpleLog_FwStampRead() == (uint32_t)SIMPLE_ESP_FW_VERSION,
                  "مهر نسخه با نسخهٔ در حال اجرا تازه می‌شود");

    /* تایمرهای لاگ را دستی کثیف می‌کنیم: ردیف بروزرسانی باید بی‌اعتنا بنویسد */
    UINT32_T__G__LogLastRowMs = (uint32_t)millis();
    BOOL__G__LogLastRowValid = true;
    UINT32_T__G__LogLastStepMs = (uint32_t)millis();
    BOOL__G__LogLastStepValid = true;
    BOOL__G__LogLinkDown = true;
    BOOL__G__TlmSeen = false;
    BOOL__G__LogBootRowPending = true;
    BOOL__G__LogHasPrev = false;
    func__SimpleLog_Tick();
    func__T_Check(BOOL__G__LogUpdatePending == false,
                  "بروزرسانی فقط یک بار اعلام می‌شود، نه در هر تیک");
    func__T_Check(BOOL__A__LogForceRow == false,
                  "اجبارِ نوشتن یک‌بارمصرف است و بعد خاموش می‌شود");
    func__T_Check(BOOL__G__LogLastStepValid == false,
                  "تایمر گام ولتاژ در همین ردیف صفر شد");

    /* ردیف نوشته‌شده: ستون سوم باید هر دو بیت «روشن شد» و «بروزرسانی» را داشته باشد */
    {
        char char__path[SIMPLE_LOG_PATH_MAX];
        std::string string__text;

        func__SimpleLog_PathOf(char__path, func__SimpleLog_TodayCode());
        string__text = func__T_DayText(char__path);
        bool bool__found = false;

        {
            size_t size_t__start = 0u;

            while (size_t__start < string__text.size()) {
                size_t size_t__end = string__text.find('\n', size_t__start);

                if (size_t__end == std::string::npos) {
                    break;
                }
                {
                    std::string string__row = string__text.substr(size_t__start,
                                                                  size_t__end - size_t__start);
                    size_t size_t__first = string__row.find(',');

                    if ((string__row.empty() == false) && (string__row[0] != '#')) {
                        /* ستون سوم ردیف است: زمان، آپتایم، ماسک تغییر */
                        size_t size_t__second = (size_t__first == std::string::npos)
                                                ? std::string::npos
                                                : string__row.find(',', size_t__first + 1u);
                        size_t size_t__third = (size_t__second == std::string::npos)
                                               ? std::string::npos
                                               : string__row.find(',', size_t__second + 1u);
                        if ((size_t__second != std::string::npos) &&
                            (size_t__third != std::string::npos)) {
                            std::string string__mask = string__row.substr(size_t__second + 1u,
                                                                          size_t__third - size_t__second - 1u);
                            if ((string__mask == "4097") || (string__mask == "4097\r")) {
                                bool__found = true;
                            }
                        }
                    }
                }
                size_t__start = size_t__end + 1u;
            }
        }
        func__T_Check(bool__found,
                      "ردیف نوشته‌شده هم «پنل روشن شد» و هم «بروزرسانی» را با هم دارد");
    }

    /* ۳) بوت بعدی با همان نسخه: دیگر ردیف بروزرسانی نمی‌سازد */
    (void)func__SimpleLog_Clear();
    BOOL__G__LogUpdatePending = false;
    func__SimpleLog_Begin();
    func__T_Check(BOOL__G__LogUpdatePending == false,
                  "بوت بعدی با همان نسخه، بروزرسانی حساب نمی‌شود");

    /* ۴) فلشِ تازه (بی‌مهر) هم بروزرسانی حساب نمی‌شود */
    (void)func__SimpleLog_Clear();
    (void)LittleFS.remove(SIMPLE_TIME_FILE);
    BOOL__G__LogUpdatePending = false;
    func__SimpleLog_Begin();
    func__T_Check(BOOL__G__LogUpdatePending == false,
                  "پنلِ تازه‌فلش‌شده بی‌مهر قبلی، بروزرسانی حساب نمی‌شود");

    /* ۵) زدن دکمهٔ «به‌روزرسانی» (POST /evt/snap): بدون هیچ شرطی یک رکورد ثبت
          می‌کند (حتی در پنجرهٔ ۲ ثانیه و حتی در سقف پر بودن روز) و فقط تایمرهای
          مربوط به لاگ را صفر می‌کند. */
    (void)func__SimpleLog_Clear();
    func__Simple_TimeSet(1792756800u, false);
    UINT16_T__G__LogRowsToday = SIMPLE_LOG_MAX_ROWS_PER_DAY;
    BOOL__G__LogDayFull = true;
    UINT32_T__G__LogLastRowMs = (uint32_t)millis();
    BOOL__G__LogLastRowValid = true;
    UINT32_T__G__LogLastStepMs = (uint32_t)millis();
    BOOL__G__LogLastStepValid = true;
    UINT32_T__G__LogMainsQueuedMs = (uint32_t)millis();
    BOOL__G__LogMainsQueuedValid = true;
    UINT32_T__G__LastDiagReqMs = 5151u;
    UINT32_T__G__WifiBatteryIdleStartMs = 8282u;

    /* ثبت دستی ردیف هم تغییر است: بدون نشست مدیر باید رد شود */
    func__Simple_AuthLogout();
    func__T_ClearCookie();
    SIMPLE_WEB_SERVER_T__G__Server.simClear();
    func__Simple_HttpEventSnap();
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 403,
                  "ثبت دستی ردیف بدون ورود مدیر با ۴۰۳ رد می‌شود");
    (void)func__T_Login("admin", "admin");
    SIMPLE_WEB_SERVER_T__G__Server.simClear();
    func__Simple_HttpEventSnap();
    func__T_Check(BOOL__G__LogLastStepValid == false && UINT32_T__G__LogLastStepMs == 0u &&
                  BOOL__G__LogMainsQueuedValid == false && UINT32_T__G__LogMainsQueuedMs == 0u,
                  "زدن به‌روزرسانی تایمرهای مربوط به لاگ را صفر می‌کند");
    func__T_Check(UINT32_T__G__LastDiagReqMs == 5151u &&
                  UINT32_T__G__WifiBatteryIdleStartMs == 8282u,
                  "زدن به‌روزرسانی به تایمرهای غیرِ لاگ دست نمی‌زند");

    /* بار دوم بلافاصله (زیر ۲ ثانیه) هم باید رکورد دوم را ثبت کند */
    SIMPLE_WEB_SERVER_T__G__Server.simClear();
    func__Simple_HttpEventSnap();
    {
        char char__tail[1024];
        size_t size_t__hits = 0u;
        size_t size_t__pos = 0u;

        (void)func__SimpleLog_Tail(char__tail, sizeof char__tail, SIMPLE_LOG_DAY_AUTO, 30u);
        std::string string__tail(char__tail);
        while ((size_t__pos = string__tail.find(",0,6,", size_t__pos)) != std::string::npos)
        {
            size_t__hits++;
            size_t__pos += 5u;
        }
        func__T_Check(size_t__hits == 2u,
                      "دو بار زدن پیاپی دکمهٔ به‌روزرسانی دو رکورد دستی با note=6 ثبت می‌کند");
    }
    func__Simple_AuthLogout();
    func__T_ClearCookie();
    (void)func__SimpleLog_Clear();

    /* بررسی ضربان ۱ ساعته، یکسان‌سازی مسیرهای با اسلش ابتدایی، پاک‌سازی فایل‌های جامانده و پیشگیری‌های وای‌فای */
    {
        func__T_Check(SIMPLE_LOG_HEARTBEAT_MS == 3600000u,
                      "ضربان دوره‌ای بدون تغییر دقیقاً ۱ ساعت (۳٬۶۰۰٬۰۰۰ میلی‌ثانیه) است");

        BOOL__G__FsOk = true;
        BOOL__G__LogScanValid = false;
        {
            File file__day = LittleFS.open("/evt-20261028.csv", "w");
            if (file__day) { file__day.print("1792700000,1,1,0\n"); file__day.close(); }
            File file__old = LittleFS.open("/leftover_old_fw.dat", "w");
            if (file__old) { file__old.print("OLD_DATA_123456"); file__old.close(); }
        }
        func__T_Check(func__SimpleLog_ScanDays(true) >= 1u,
                      "اسکن روزها نام بدون اسلش دایرکتوری را به مسیر استاندارد تبدیل و شناسایی می‌کند");

        /* نشست ادمین واقعی با کوکی، نه فقط مقداردهی دستی نام/نقش */
        func__Simple_AuthLogout();
        (void)snprintf(CHAR__G__CurrentUser, sizeof(CHAR__G__CurrentUser), "%s", "admin");
        UINT8_T__G__CurrentRole = 1u;
        UINT32_T__G__SessionStartMs = (uint32_t)millis();
        func__Simple_SessionTokenMake(CHAR__G__SessionToken);
        func__T_UseTokenCookie();
        SIMPLE_WEB_SERVER_T__G__Server.simClear();
        func__Simple_HttpEventFsStatus();
        func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simBody().find("\"name\":\"/evt-20261028.csv\"") != std::string::npos &&
                      SIMPLE_WEB_SERVER_T__G__Server.simBody().find("leftover_old_fw.dat") != std::string::npos &&
                      SIMPLE_WEB_SERVER_T__G__Server.simBody().find("\"own\"") == std::string::npos,
                      "مدیر فهرست همهٔ فایل‌ها از جمله فایل قدیمی را بدون محتوای آن‌ها می‌بیند");
        func__T_Check(LittleFS.exists("/leftover_old_fw.dat") &&
                      (func__SimpleLog_ScanDays(true) == 1u),
                      "برنامه فایل‌های قدیمی را نه می‌خواند و نه دست می‌زند");

        SIMPLE_WEB_SERVER_T__G__Server.simClear();
        func__Simple_HttpEventFormat();
        func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simBody() == "ok" &&
                      !LittleFS.exists("/evt-20261028.csv") &&
                      LittleFS.exists(SIMPLE_USERS_FILE) &&
                      LittleFS.exists(SIMPLE_WIFI_FILE),
                      "فرمت کامل حافظهٔ ESP همهٔ لاگ‌ها و فایل‌های قدیمی را پاک و کاربران و وای‌فای را بازنویسی می‌کند");

        (void)func__SimpleLog_Clear();

        /* بررسی اعمال مجدد WIFI_NONE_SLEEP پس از بیدار شدن از WIFI_OFF و پاسخ فوری NXDOMAIN درگاه ۵۳ */
        {
            BOOL__G__TlmSeen = true;
            UINT8_T__G__TlmFlags = 0u;
            UINT32_T__G__TlmField[15] = 22000u;
            WiFi.setStationNum(0);
            BOOL__G__BrowserSeen = false;
            BOOL__G__WifiBatteryIdleTracking = true;
            // Exercise the retained ordinary OFF phase, not the removed percent latch.
            UINT32_T__G__WifiBatteryIdleStartMs = 9000000u -
                func__Simple_BoardParam(SIMPLE_PARAM_WIFI_IDLE_LOW_POWER_MS);
            func__Simple_WifiPowerSaveTick(9000000u);
            func__T_Check(!WiFi.isApActive() && !WiFi.sleepDisabled && !BOOL__G__DnsRunning,
                          "در حالت WIFI_OFF رادیو خاموش و سوکت درگاه ۵۳ بسته می‌شود");

            UINT8_T__G__TlmFlags = SIMPLE_TLM_FLAG_INPUT_PRESENT;
            func__Simple_WifiPowerSaveTick(9001000u);
            func__T_Check(WiFi.isApActive() && WiFi.sleepDisabled && BOOL__G__DnsRunning,
                          "پس از بیدار شدن مجدد وای‌فای از WIFI_OFF، خواب رادیو دوباره غیرفعال و درگاه ۵۳ فعال می‌شود");

            const uint8_t uint8_t__dnsQuery[] = {
                0x12u, 0x34u, 0x01u, 0x00u, 0x00u, 0x01u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
                11u, 'c','o','n','n','e','c','t','t','e','s','t',
                3u, 'c','o','m', 0u,
                0x00u, 0x01u, 0x00u, 0x01u
            };
            WIFI_UDP_T__G__DnsUdp.txPackets.clear();
            WIFI_UDP_T__G__DnsUdp.feedPacket(
                std::vector<uint8_t>(uint8_t__dnsQuery, uint8_t__dnsQuery + sizeof(uint8_t__dnsQuery)));
            func__Simple_DnsTick();
            func__T_Check(WIFI_UDP_T__G__DnsUdp.txPackets.size() == 1u &&
                          WIFI_UDP_T__G__DnsUdp.txPackets[0].size() == sizeof(uint8_t__dnsQuery) &&
                          WIFI_UDP_T__G__DnsUdp.txPackets[0][0] == 0x12u &&
                          WIFI_UDP_T__G__DnsUdp.txPackets[0][1] == 0x34u &&
                          (WIFI_UDP_T__G__DnsUdp.txPackets[0][3] & 0x0Fu) == 3u,
                          "پرسش درگاه ۵۳ فوراً با RCODE=3 NXDOMAIN پاسخ داده می‌شود تا اتصال معطل نماند");
        }
    }
}

/* ==================== نشست یکتا: اولویت دسترسی بالاتر ==================== */
static void func__T_TestSingleSessionPolicy(void)
{
    std::string string__cookieA;
    std::string string__cookieB;

    (void)printf("\n== دیدن آزاد، تغییر با رمز مدیر ==\n");
    /* تست هاست setup() را صدا نمی‌زند؛ مسیرهای HTTP خود برنامه اینجا ثبت می‌شوند */
    SIMPLE_WEB_SERVER_T__G__Server.on("/login", HTTP_POST, func__Simple_HttpLogin);
    SIMPLE_WEB_SERVER_T__G__Server.on("/logout", HTTP_POST, func__Simple_HttpLogout);
    SIMPLE_WEB_SERVER_T__G__Server.on("/t", HTTP_GET, func__Simple_HttpTelemetry);
    BOOL__G__FsOk = LittleFS.begin();
    func__Simple_CryptoKeyInit();
    func__Simple_AuthDefaults();
    func__Simple_AuthLogout();
    func__T_ClearCookie();

    /* دیدن پنل و نمودارها بدون رمز آزاد است */
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/t", HTTP_GET);
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 200,
                  "تله‌متری بدون رمز پاسخ ۲۰۰ می‌دهد");
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simBody().find("\"user\":\"\"") != std::string::npos,
                  "بدون ورود، نام کاربری خالی است و کسی ادمین حساب نمی‌شود");

    /* تغییر بدون رمز بسته است */
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/setpass", HTTP_POST, "");
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 404,
                  "مسیر حذف‌شده تغییر رمز بدون ورود هم وجود ندارد");

    func__T_ClearCookie();
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/login", HTTP_POST, "user=admin&pass=admin");
    string__cookieA = func__T_CookieFromHeader();
    func__T_Check((SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 200) && !string__cookieA.empty(),
                  "ورود admin کوکی نشست می‌گیرد");

    func__T_UseCookie(string__cookieA);
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/t", HTTP_GET);
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simBody().find("\"user\":\"admin\"") != std::string::npos,
                  "تله‌متری با کوکی مدیر، نام admin را نشان می‌دهد");
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/setpass", HTTP_POST, "");
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 404,
                  "حتی مدیر هم مسیر تغییر رمز ندارد");

    /* یک نشست فعال: دستگاه دوم رد می‌شود */
    func__T_ClearCookie();
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/login", HTTP_POST, "user=admin&pass=admin");
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 409,
                  "ورود هم‌زمان دستگاه دوم با ۴۰۹ رد می‌شود");
    func__T_Check(strcmp(CHAR__G__CurrentUser, "admin") == 0, "کاربر فعلی همان admin می‌ماند");
    func__T_UseCookie(string__cookieA);
    func__T_Check(func__Simple_SessionValid(), "کوکی نشست فعال پس از تلاش دوم هنوز معتبر است");

    /* حساب دومی وجود ندارد، پس ورودش مثل رمز غلط رد می‌شود */
    func__T_ClearCookie();
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/login", HTTP_POST, "user=bob&pass=1234");
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 401,
                  "نام کاربری غیر از admin با ۴۰۱ رد می‌شود");

    /* خروج فقط با کوکی صاحب نشست کار می‌کند */
    func__T_ClearCookie();
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/logout", HTTP_POST);
    func__T_Check(func__Simple_SessionActive(), "خروج بدون کوکی، نشست مدیر را نمی‌بندد");
    func__T_UseCookie("deadbeef");
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/logout", HTTP_POST);
    func__T_Check(func__Simple_SessionActive(), "خروج با کوکی نامعتبر، نشست مدیر را نمی‌بندد");
    func__T_UseCookie(string__cookieA);
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/logout", HTTP_POST);
    func__T_Check(!func__Simple_SessionActive(), "خروج با کوکی درست، نشست را می‌بندد");

    /* پس از خروج یا پایان مهلت، ورود دوباره ممکن است */
    func__T_ClearCookie();
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/login", HTTP_POST, "user=admin&pass=admin");
    string__cookieB = func__T_CookieFromHeader();
    func__T_Check((SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 200) && !string__cookieB.empty(),
                  "پس از خروج، ورود مدیر دوباره ممکن است");
    UINT32_T__G__SessionStartMs = (uint32_t)millis() - SIMPLE_SESSION_TIMEOUT_MS - 1u;
    func__T_Check(!func__Simple_SessionActive(), "پایان مهلت، نشست را می‌بندد");
    func__T_ClearCookie();
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/login", HTTP_POST, "user=admin&pass=admin");
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 200, "پس از پایان مهلت، ورود دوباره ممکن است");
    func__Simple_AuthLogout();
    func__T_ClearCookie();
}

/* ==================== چرخش روز روی باتری (v1.118) ====================
   گزارش کاربر: وقتی پنل روی باتری به روز بعد می‌رود، فایل روز تازه ساخته
   نمی‌شود. علت اثبات‌شده: سقف ۴۰۰ ردیفِ روز قبل، پیش از باز کردن روز تازه
   بررسی می‌شد و همان‌جا جلوی هر ردیف غیر اجباری را می‌گرفت. این آزمون‌ها
   همان مسیر را با وای‌فای خاموش و بدون برق شهر می‌آزمایند. */
static void func__T_TestLogMidnightRollover(void)
{
    (void)printf("\n== چرخش روز تاریخچه روی باتری ==\n");

    const uint32_t uint32_t__oldEpoch = 1792756800u;
    const uint32_t uint32_t__newEpoch = uint32_t__oldEpoch + 86400u;
    char char__oldPath[SIMPLE_LOG_PATH_MAX];
    char char__newPath[SIMPLE_LOG_PATH_MAX];

    /* روز قبل را با همان هستهٔ واقعی پر می‌کند: ردیف بوت + نوشتن تا سقف. */
    auto func__T_RolloverSetup = [&](bool bool__fillPreviousDay)
    {
        (void)func__SimpleLog_Clear();
        (void)LittleFS.remove(SIMPLE_TIME_FILE);
        func__Simple_TimeSet(uint32_t__oldEpoch, false);
        INT32_T__G__LogTzSec = 12600;
        BOOL__G__FsOk = true;
        SIM_BOOL__G__RefuseWrites = false;
        WiFi.mode(WIFI_OFF);
        UINT8_T__G__TlmFlags = 0u;                 /* برق شهر نیست = باتری */
        UINT32_T__G__TlmField[15] = 24000u;
        BOOL__G__TlmSeen = true;
        UINT32_T__G__LastTlmMs = (uint32_t)millis();
        UINT8_T__G__LogIndexCount = 0u;
        BOOL__G__LogScanValid = false;
        UINT32_T__G__LogDayCode = 0xFFFFFFFFu;
        UINT16_T__G__LogRowsToday = 0u;
        BOOL__G__LogDayFull = false;
        BOOL__G__LogMarkerDone = false;
        BOOL__G__LogHasPrev = false;
        BOOL__G__LogBootRowPending = true;
        BOOL__G__LogLastRowValid = false;
        BOOL__G__LogLinkDown = false;
        UINT16_T__G__LogPendingMask = 0u;
        UINT8_T__G__LogPendingNote = 0u;
        BOOL__G__LogMainsQueuedValid = false;
        UINT8_T__G__LogRamHead = 0u;
        UINT8_T__G__LogRamCount = 0u;
        BOOL__G__LogDrainWait = false;
        UINT8_T__G__LogWriteFault = 0u;
        UINT16_T__G__LogDroppedRows = 0u;
        func__SimpleLog_PathOf(char__oldPath, func__SimpleLog_TodayCode());
        func__SimpleLog_PathOf(char__newPath, func__SimpleLog_DateCode((uint32_t__newEpoch + 12600u) / 86400u));
        (void)LittleFS.remove(char__newPath);
        func__SimpleLog_Tick();                    /* ردیف بوت روز قبل */
        if (bool__fillPreviousDay)
        {
            for (uint16_t uint16_t__k = 0u; uint16_t__k < SIMPLE_LOG_MAX_ROWS_PER_DAY; uint16_t__k++)
            {
                (void)func__SimpleLog_WriteRow(0u, SIMPLE_LOG_NOTE_NONE);
            }
        }
        /* شبِ بی‌رویداد: نه صف ادغام، نه ضربانِ رسیده، نه سکوت لینک. */
        BOOL__G__LogBootRowPending = false;
        UINT16_T__G__LogPendingMask = 0u;
        UINT8_T__G__LogPendingNote = 0u;
        BOOL__G__LogMainsQueuedValid = false;
        BOOL__G__LogLinkDown = false;
        BOOL__G__TlmSeen = true;
        UINT32_T__G__LastTlmMs = (uint32_t)millis();
        UINT32_T__G__LogSessionStartMs = (uint32_t)millis();
        UINT32_T__G__LogLastRowMs = (uint32_t)millis();
        BOOL__G__LogLastRowValid = true;
    };

    /* ۱) روز قبل پر، باتری، وای‌فای خاموش: خودِ چرخش روز باید فایل تازه را بسازد. */
    func__T_RolloverSetup(true);
    const uint16_t keptRows = func__SimpleLog_CountRows(char__oldPath);
    func__T_Check(keptRows > 0u && keptRows <= SIMPLE_LOG_MAX_ROWS_PER_DAY &&
                  func__Simple_StorageFileBytes(char__oldPath) <= SIMPLE_LOG_DAY_MAX_BYTES,
                  "روز پرترافیک از سقف ۲۰۰ ردیف و یک بلوک بیشتر نمی‌شود");
    /* Also exercise a legacy full-day latch at rollover. */
    UINT16_T__G__LogRowsToday = SIMPLE_LOG_MAX_ROWS_PER_DAY; BOOL__G__LogDayFull = true;
    func__Simple_TimeSet(uint32_t__newEpoch, false);
    UINT32_T__G__LogLastBeatSec = func__Simple_NowSec(); /* quiet rollover, not a due heartbeat */
    func__SimpleLog_Tick();
    func__T_Check(LittleFS.exists(char__newPath),
                  "با رسیدن روز بعد روی باتری و وای‌فای خاموش، فایل روز تازه ساخته می‌شود");
    func__T_Check(UINT32_T__G__LogDayCode == func__SimpleLog_TodayCode() &&
                  UINT16_T__G__LogRowsToday == 0u && !BOOL__G__LogDayFull,
                  "سقف و شمارندهٔ روز قبل به روز تازه منتقل نمی‌شود");
    func__T_Check(func__SimpleLog_CountRows(char__oldPath) == keptRows,
                  "چرخش روز، ردیف‌های باقی‌ماندهٔ روز قبل را دست‌نخورده نگه می‌دارد");

    /* ۲) همان حالت، با ضربان رسیده: اولین ردیف روز تازه باید بنشیند. */
    func__T_RolloverSetup(true);
    func__Simple_TimeSet(uint32_t__newEpoch, false);
    UINT32_T__G__LogLastRowMs = (uint32_t)millis() - SIMPLE_LOG_HEARTBEAT_MS - 10u;
    func__SimpleLog_Tick();
    func__T_Check(LittleFS.exists(char__newPath) &&
                  func__SimpleLog_CountRows(char__newPath) == 1u &&
                  UINT16_T__G__LogRowsToday == 1u,
                  "اولین ضربان روز تازه روی باتری، در فایل همان روز نوشته می‌شود");

    /* ۳) روز قبل پر نیست: باتری/وای‌فای خاموش هرگز مانع ساخت فایل نیست. */
    func__T_RolloverSetup(false);
    func__Simple_TimeSet(uint32_t__newEpoch, false);
    UINT32_T__G__LogLastRowMs = (uint32_t)millis() - SIMPLE_LOG_HEARTBEAT_MS - 10u;
    func__SimpleLog_Tick();
    func__T_Check(LittleFS.exists(char__newPath) &&
                  func__SimpleLog_CountRows(char__newPath) == 1u,
                  "با روز قبلِ پر نشده هم باتری و وای‌فای خاموش فایل روز تازه را می‌سازند");

    /* ۴) فلش درستِ لحظهٔ چرخش را رد کند: روز عوض می‌شود، ردیف به رم می‌رود،
          و با سالم شدن فلش به فایل روز خودش برمی‌گردد. */
    func__T_RolloverSetup(true);
    func__Simple_TimeSet(uint32_t__newEpoch, false);
    SIM_BOOL__G__RefuseWrites = true;
    UINT32_T__G__LogLastRowMs = (uint32_t)millis() - SIMPLE_LOG_HEARTBEAT_MS - 10u;
    func__SimpleLog_Tick();
    func__T_Check(UINT32_T__G__LogDayCode == func__SimpleLog_TodayCode() &&
                  !BOOL__G__LogDayFull && UINT8_T__G__LogRamCount >= 1u &&
                  UINT8_T__G__LogWriteFault != 0u,
                  "رد شدن فلش در نیمه‌شب، روز را عوض می‌کند و ردیف را در رم نگه می‌دارد");
    SIM_BOOL__G__RefuseWrites = false;
    UINT32_T__G__LogLastDrainMs = (uint32_t)millis() - SIMPLE_LOG_DRAIN_RETRY_MS - 10u;
    func__SimpleLog_Tick();
    func__T_Check(UINT8_T__G__LogRamCount == 0u &&
                  LittleFS.exists(char__newPath) &&
                  func__SimpleLog_CountRows(char__newPath) >= 1u,
                  "با سالم شدن فلش، ردیف نیمه‌شب به فایل روز تازه برمی‌گردد");

    /* ۵) ثبت دستی هم در روز تازه باید بی‌قید و شرط بنشیند. */
    func__T_RolloverSetup(true);
    func__Simple_TimeSet(uint32_t__newEpoch, false);
    (void)func__SimpleLog_SnapshotNow();
    func__T_Check(LittleFS.exists(char__newPath) &&
                  func__SimpleLog_CountRows(char__newPath) == 1u,
                  "ثبت دستی پس از چرخش روز، فایل روز تازه را می‌سازد و می‌نویسد");

    (void)func__SimpleLog_Clear();
    SIM_BOOL__G__RefuseWrites = false;
    WiFi.mode(WIFI_AP);
}

#include "host_test_log_codec.h"

/* ==================== ۱۰) ذخیرهٔ نمودارها: فقط تغییرها ==================== */
static void func__T_FillChartSamples(void)
{
    uint16_t uint16_t__i;
    for (uint16_t__i = 0u; uint16_t__i < SIMPLE_CHART_1D_SIZE; uint16_t__i++)
    {
        UINT32_T__G__Chart1D_Time[uint16_t__i] = 1762300000u + ((uint32_t)uint16_t__i * 3600u);
        UINT32_T__G__Chart1D_Pct[uint16_t__i] = 55u + (uint32_t)(uint16_t__i % 10u);
        UINT32_T__G__Chart1D_Vin[uint16_t__i] = 24100u;
        UINT32_T__G__Chart1D_Vpack[uint16_t__i] = 24000u + ((uint32_t)uint16_t__i * 40u);
    }
    for (uint16_t__i = 0u; uint16_t__i < SIMPLE_CHART_7D_SIZE; uint16_t__i++)
    {
        UINT32_T__G__Chart7D_Time[uint16_t__i] = 1762300000u + ((uint32_t)uint16_t__i * 21600u);
        UINT32_T__G__Chart7D_Pct[uint16_t__i] = 70u - (uint32_t)(uint16_t__i % 20u);
        UINT32_T__G__Chart7D_Vin[uint16_t__i] = (uint16_t__i % 2u == 0u) ? 0u : 24150u;
        UINT32_T__G__Chart7D_Vpack[uint16_t__i] = 23000u + ((uint32_t)uint16_t__i * 30u);
    }
    for (uint16_t__i = 0u; uint16_t__i < SIMPLE_CHART_1M_SIZE; uint16_t__i++)
    {
        UINT32_T__G__Chart1M_Time[uint16_t__i] = 1762300000u + ((uint32_t)uint16_t__i * 86400u);
        UINT32_T__G__Chart1M_Pct[uint16_t__i] = 30u + (uint32_t)(uint16_t__i % 50u);
        UINT32_T__G__Chart1M_Vin[uint16_t__i] = 24080u + (uint32_t)(uint16_t__i % 4u) * 10u;
        UINT32_T__G__Chart1M_Vpack[uint16_t__i] = 22000u + ((uint32_t)uint16_t__i * 60u);
    }
    for (uint16_t__i = 0u; uint16_t__i < SIMPLE_CHART_3M_SIZE; uint16_t__i++)
    {
        UINT32_T__G__Chart3M_Time[uint16_t__i] = 1762300000u + ((uint32_t)uint16_t__i * 86400u);
        UINT32_T__G__Chart3M_Pct[uint16_t__i] = 40u + (uint32_t)(uint16_t__i % 60u);
        UINT32_T__G__Chart3M_Vin[uint16_t__i] = (uint16_t__i % 3u == 0u) ? 0u : (24100u + (uint32_t)(uint16_t__i % 7u) * 15u);
        UINT32_T__G__Chart3M_Vpack[uint16_t__i] = 21000u + (uint32_t)(uint16_t__i % 60u) * 80u;
    }
    UINT16_T__G__Chart1D_Count = (uint16_t)SIMPLE_CHART_1D_SIZE;
    UINT16_T__G__Chart7D_Count = (uint16_t)SIMPLE_CHART_7D_SIZE;
    UINT16_T__G__Chart1M_Count = (uint16_t)SIMPLE_CHART_1M_SIZE;
    UINT16_T__G__Chart3M_Count = (uint16_t)SIMPLE_CHART_3M_SIZE;
    UINT16_T__G__Chart1D_Index = 0u;
    UINT16_T__G__Chart7D_Index = 0u;
    UINT16_T__G__Chart1M_Index = 0u;
    UINT16_T__G__Chart3M_Index = 0u;
}
static void func__T_TestChartStorage(void)
{
    uint32_t uint32_t__size = 0u;
    size_t size_t__realTotal = SIM_SIZE_T__G__FsTotalBytes;
    (void)printf("\n== نمودارها: ذخیرهٔ فشردهٔ تغییرها ==\n");
    BOOL__G__FsOk = LittleFS.begin();
    func__Simple_ChartsClear();
    func__T_FillChartSamples();
    BOOL__G__ChartsDirty = true;
    func__Simple_ChartsSave();
    if (LittleFS.exists(SIMPLE_CHARTS_FILE))
    {
        File file__f = LittleFS.open(SIMPLE_CHARTS_FILE, "r");
        if (file__f)
        {
            uint32_t__size = (uint32_t)file__f.size();
            file__f.close();
        }
    }
    func__T_Check((uint32_t__size > (uint32_t)SIMPLE_CHART_FILE_HEADER) &&
                  (uint32_t__size <= (uint32_t)SIMPLE_CHART_FILE_MAX_BYTES),
                  "فایل نمودار ساخته می‌شود و داخل سقف خودش می‌ماند");
    /* همان چهار بازه به‌صورت JSON متنی حدود ۴٬۳۰۰ بایت بود */
    func__T_Check(uint32_t__size < 4096u,
                  "چهار بازهٔ کامل با ۲۸۸ نقطه روزانه زیر ۴ کیلوبایت ذخیره می‌شود");
    UINT16_T__G__Chart1D_Count = 0u;
    UINT16_T__G__Chart7D_Count = 0u;
    UINT16_T__G__Chart1M_Count = 0u;
    UINT16_T__G__Chart3M_Count = 0u;
    func__Simple_ChartsLoad();
    func__T_Check((UINT16_T__G__Chart1D_Count == (uint16_t)SIMPLE_CHART_1D_SIZE) &&
                  (UINT16_T__G__Chart7D_Count == (uint16_t)SIMPLE_CHART_7D_SIZE) &&
                  (UINT16_T__G__Chart1M_Count == (uint16_t)SIMPLE_CHART_1M_SIZE) &&
                  (UINT16_T__G__Chart3M_Count == (uint16_t)SIMPLE_CHART_3M_SIZE),
                  "هر چهار بازه با همان تعداد نقطه برمی‌گردند");
    func__T_Check((UINT32_T__G__Chart3M_Time[(uint16_t)SIMPLE_CHART_3M_SIZE - 1u] ==
                   (1762300000u + (((uint32_t)SIMPLE_CHART_3M_SIZE - 1u) * 86400u))) &&
                  (UINT32_T__G__Chart3M_Pct[5] == 45u) &&
                  (UINT32_T__G__Chart3M_Vin[3] == 0u) &&
                  (UINT32_T__G__Chart1D_Vpack[7] == 24280u),
                  "مقدارهای بازیابی‌شده بیت‌به‌بیت همان مقدارهای ذخیره‌شده هستند");
    {
        std::string string__bytes;
        File file__read = LittleFS.open(SIMPLE_CHARTS_FILE, "r");
        if (file__read)
        {
            string__bytes = file__read.readString().c_str();
            file__read.close();
        }
        if (string__bytes.size() > 12u)
        {
            string__bytes[12] = (char)(string__bytes[12] ^ 0x5A);
        }
        File file__write = LittleFS.open(SIMPLE_CHARTS_FILE, "w");
        if (file__write)
        {
            file__write.print(string__bytes.c_str());
            file__write.close();
        }
    }
    UINT16_T__G__Chart1D_Count = 0u;
    UINT16_T__G__Chart7D_Count = 0u;
    UINT16_T__G__Chart1M_Count = 0u;
    UINT16_T__G__Chart3M_Count = 0u;
    func__Simple_ChartsLoad();
    func__T_Check((UINT16_T__G__Chart1D_Count == 0u) && (UINT16_T__G__Chart3M_Count == 0u),
                  "فایل نمودار خراب کلاً رد می‌شود و نمودار جعلی نمی‌کشد");
    LittleFS.remove(SIMPLE_CHARTS_FILE);
    func__Simple_ChartsLoad();
    func__T_Check(UINT16_T__G__Chart1D_Count == 0u,
                  "بدون فایل نمودار چیزی خوانده نمی‌شود (فایل متنی قدیمی دیگر پشتیبانی نمی‌شود)");
    BOOL__G__ChartsDirty = true;
    func__Simple_ChartsSave();
    func__T_Check(LittleFS.exists(SIMPLE_CHARTS_FILE),
                  "اولین ذخیره، فایل باینری نمودار را می‌سازد");
    SIM_SIZE_T__G__FsTotalBytes = 64000u;
    func__T_Check(func__SimpleLog_BudgetBytes() ==
                  (size_t)SIMPLE_LOG_TOTAL_BUDGET_BYTES,
                  "سقف حجم گزارش‌ها روی فلش ۶۴ کیلوبایتی ۲۸ کیبی‌بایت است");
    {
        char char__ptr_day[SIMPLE_LOG_PATH_MAX];
        std::string string__day(284u, 'z');
        func__Simple_TimeSet(1788048000u,true);
        (void)func__SimpleLog_Clear();
        UINT8_T__G__LogIndexCount = 0u;
        for (uint16_t uint16_t__k = 0u; uint16_t__k < 30u; uint16_t__k++)
        {
            uint32_t uint32_t__code = 20260801u + uint16_t__k;
            func__SimpleLog_PathOf(char__ptr_day, uint32_t__code);
            File file__day = LittleFS.open(char__ptr_day, "w");
            if (file__day) { file__day.print(string__day.c_str()); file__day.close(); }
            UINT32_T__G__LogIndexDay[UINT8_T__G__LogIndexCount] = uint32_t__code;
            UINT8_T__G__LogIndexCount++;
        }
        func__SimpleLog_TrimDays();
        func__T_Check(UINT8_T__G__LogIndexCount == 30u,
                      "حجم محتوای ۳۰ فایل آزمایشی داخل سقف است؛ این تست تخصیص واقعی فلش را مدل نمی‌کند");
        for (uint16_t uint16_t__k = 0u; uint16_t__k < 30u; uint16_t__k++)
        {
            func__SimpleLog_PathOf(char__ptr_day, 20260801u + uint16_t__k);
            (void)LittleFS.remove(char__ptr_day);
        }
    }
    SIM_SIZE_T__G__FsTotalBytes = size_t__realTotal;
    func__T_Check(func__SimpleLog_BudgetBytes() == (size_t)SIMPLE_LOG_TOTAL_BUDGET_BYTES,
                  "روی فلش بزرگ نیز سقف گزارش‌های این برنامه افزایش نمی‌یابد");
    func__Simple_ChartsClear();
}

/* ==================== ۱۱) ساعت پس از قطع برق ==================== */
/** @brief Return the committed clock file text, or an empty string when absent. */
static std::string func__T_ReadClockFile(void)
{
    std::string string__text;
    if (!LittleFS.exists(SIMPLE_TIME_FILE)) return string__text;
    File file__read = LittleFS.open(SIMPLE_TIME_FILE, "r");
    if (!file__read) return string__text;
    string__text = file__read.readString().c_str();
    file__read.close();
    return string__text;
}
/*
 * A correction that is already on disk must not be written again by the next
 * periodic save: before v1.121 every accepted /clock wrote the clock file twice,
 * and a tab that wakes or refreshes often turned that into a stream of flash
 * writes, which is what stalls Wi-Fi on the real board.
 */
static void func__T_TestClockSaveNotRepeated(void)
{
    (void)printf("\n== هر اصلاح ساعت فقط یک نوشتن روی فلش ==\n");
    const uint32_t uint32_t__sec = 1793800000u;
    func__Simple_TimeSet(uint32_t__sec, false);
    BOOL__G__TimeUserFixDirty = false;
    UINT32_T__G__TimeUserFixLastSec = 0u;
    UINT32_T__G__TimeUserFixStoredSec = 0u;
    const std::string string__before = func__T_ReadClockFile();
    func__T_Check(func__Simple_TimeSetFromUser(uint32_t__sec + 600u) == true,
                  "اصلاح واقعی ساعت پذیرفته می‌شود");
    func__Simple_TimeSave();
    const std::string string__saved = func__T_ReadClockFile();
    func__T_Check(string__saved != string__before,
                  "اصلاح ساعت روی فلش نوشته شد");
    func__Simple_TimeSave();
    func__T_Check(func__T_ReadClockFile() == string__saved,
                  "ذخیرهٔ دوره‌ای بعدی همان اصلاح را دوباره روی فلش نمی‌نویسد");
    func__T_Check(UINT32_T__G__TimeUserFixStoredSec == UINT32_T__G__TimeUserFixLastSec,
                  "مهر اصلاح ذخیره‌شده با آخرین اصلاح هم‌خوان است");
    func__T_Check(func__Simple_TimeSetFromUser(uint32_t__sec + 1800u) == true,
                  "اصلاح واقعی بعدی هنوز پذیرفته می‌شود");
    func__Simple_TimeSave();
    func__T_Check(func__T_ReadClockFile() != string__saved,
                  "اصلاح تازه در همان ذخیرهٔ بعدی روی فلش می‌نشیند");
    /*
     * A clock file that refuses the write must be retried once per save window,
     * not once per poll: every retry blocks the loop, and a blocked loop is what
     * the user sees as "the page stopped refreshing".
     */
    BOOL__G__TimeUserFixDirty = true;
    UINT32_T__G__TimeUserFixLastSec = 1793810000u;
    UINT32_T__G__TimeUserFixStoredSec = 1793800000u;
    for (uint8_t uint8_t__i = 0u; uint8_t__i < 3u; uint8_t__i++) func__Simple_TimeSave();
    BOOL__G__TimeUserFixDirty = false;
    func__Simple_TimeSave();
    func__T_Check(UINT32_T__G__TimeUserFixStoredSec == UINT32_T__G__TimeUserFixLastSec,
                  "اصلاح ذخیره‌شده دوباره در هر ذخیرهٔ دوره‌ای تلاش نمی‌شود");
    /*
     * A refused clock write is retried once per retry window, not on every panel
     * pulse: each retry costs a slow flash write and the loop stops answering.
     */
    BOOL__G__TimeSaveFailed = true;
    UINT32_T__G__TimeSaveRetryAtMs = (uint32_t)millis() + SIMPLE_TIME_SAVE_RETRY_MS;
    UINT32_T__G__TimeUserFixStoredSec = 0u;
    func__Simple_TimeSave();
    func__T_Check(UINT32_T__G__TimeUserFixStoredSec == 0u,
                  "پس از شکست نوشتن ساعت، تلاش دوبارهٔ فوری انجام نمی‌شود");
    /*
     * Inside the window a *new* correction is not the failed save: holding it
     * back would throw the new clock away, so it must be written at once.
     */
    BOOL__G__TimeUserFixDirty = true;
    UINT32_T__G__TimeUserFixLastSec = func__Simple_NowSec() + 120u;
    func__Simple_TimeSave();
    func__T_Check(UINT32_T__G__TimeUserFixStoredSec == UINT32_T__G__TimeUserFixLastSec,
                  "اصلاح تازه حتی داخل پنجرهٔ انتظار همان لحظه ذخیره می‌شود");
    /* Once the window has passed, the same refused save is retried. */
    BOOL__G__TimeSaveFailed = true;
    UINT32_T__G__TimeSaveRetryAtMs = (uint32_t)millis() + SIMPLE_TIME_SAVE_RETRY_MS;
    UINT32_T__G__TimeUserFixStoredSec = 0u;
    BOOL__G__TimeUserFixDirty = true;
    UNSIGNED_LONG__G__MillisStart -= (SIMPLE_TIME_SAVE_RETRY_MS + 1000u);
    func__Simple_TimeSave();
    UNSIGNED_LONG__G__MillisStart += (SIMPLE_TIME_SAVE_RETRY_MS + 1000u);
    func__T_Check(UINT32_T__G__TimeUserFixStoredSec == UINT32_T__G__TimeUserFixLastSec,
                  "پس از پایان پنجرهٔ انتظار، همان اصلاح دوباره ذخیره می‌شود");
    BOOL__G__TimeSaveFailed = false;
    /* Leave no correction state behind for the tests that follow. */
    INT64_T__G__ChargeTimeOffsetSec = 0;
    UINT32_T__G__TimeUserFixCount = 0u;
    UINT32_T__G__TimeUserFixLastSec = 0u;
    UINT8_T__G__TimeUserFixDateCount = 0u;
    UINT8_T__G__TimeUserFixDateNext = 0u;
    memset(UINT32_T__G__TimeUserFixDates, 0, sizeof(UINT32_T__G__TimeUserFixDates));
    BOOL__G__TimeUserFixDirty = false;
    UINT32_T__G__TimeUserFixStoredSec = 0u;
    (void)LittleFS.remove(SIMPLE_TIME_FILE);
}
static void func__T_TestBootClock(void)
{
    uint32_t uint32_t__before;
    (void)printf("\n== ساعت پس از قطع برق: انتظار برای میکرو و ممنوعیت بازگشت به عقب ==\n");
    BOOL__G__FsOk = LittleFS.begin();
    (void)func__SimpleLog_Clear();
    func__Simple_TimeSet(1792756800u, false);
    BOOL__G__TimeFromDisk = true;
    BOOL__G__TimeBoardSeen = false;
    UINT32_T__G__TimeBootMs = (uint32_t)millis();
    func__T_Check(func__Simple_TimeBootReady() == false,
                  "ساعتی که از فلش برگشته، تا جواب میکرو تأییدشده حساب نمی‌شود");
    func__T_Check(func__SimpleLog_WriteRow(0u, (uint8_t)SIMPLE_LOG_NOTE_MANUAL) == false,
                  "در پنجرهٔ انتظار هیچ ردیفی با ساعت کهنه نوشته نمی‌شود");
    UINT32_T__G__TimeBootMs = (uint32_t)millis() - 8100u;
    func__T_Check(func__Simple_TimeBootReady() == false,
                  "گذشت هشت ثانیه ساعت ذخیره‌شده را معتبر نمی‌کند");
    func__T_Check(func__SimpleLog_WriteRow(0u, (uint8_t)SIMPLE_LOG_NOTE_MANUAL) == false,
                  "پس از هشت ثانیه هم هیچ ردیف تاریخ‌دار با ساعت قدیمی نوشته نمی‌شود");
    BOOL__G__TimeFromDisk = true;
    BOOL__G__TimeBoardSeen = false;
    UINT32_T__G__TimeBootMs = (uint32_t)millis();
    func__T_Check(func__Simple_TimeAdoptFromBoard(1792756800u + 3600u) != false,
                  "ساعت جلوترِ میکرو پذیرفته می‌شود");
    func__T_Check(func__Simple_TimeBootReady() != false,
                  "با رسیدن ساعت میکرو، انتظار همان لحظه تمام می‌شود");
    uint32_t__before = func__Simple_NowSec();
    func__T_Check(func__Simple_TimeAdoptFromBoard(uint32_t__before - 3600u) == false,
                  "ساعت عقب‌ترِ میکرو (مثلاً بعد از ریست خودِ میکرو) پذیرفته نمی‌شود");
    func__T_Check(func__Simple_NowSec() >= uint32_t__before,
                  "ساعت پنل هرگز به عقب برنمی‌گردد");
    BOOL__G__TimeFromDisk = false;
    BOOL__G__TimeBoardSeen = false;
    UINT32_T__G__TimeBootMs = 0u;
}

/* ==================== ۱۲) بستهٔ دیاگ با ۱۰ رکورد (آفست بیش از ۲۵۵ بایت) ==================== */
static void func__T_TestDiagChunkFullLength(void)
{
    uint16_t uint16_t__idx;
    bool bool__ok = true;
    (void)printf("\n== بستهٔ دیاگ با ۱۰ رکورد: آفست ۱۶ بیتی ==\n");
    UINT8_T__G__RxType = (uint8_t)SIMPLE_MSG_DIAG_DATA;
    UINT8_T__G__RxPayload[0] = 1u;    /* chunk */
    UINT8_T__G__RxPayload[1] = 0u;    /* first slot */
    UINT8_T__G__RxPayload[2] = 10u;   /* how many records come */
    for (uint16_t__idx = 0u; uint16_t__idx < 10u; uint16_t__idx++)
    {
        uint16_t uint16_t__base = (uint16_t)(3u + (uint16_t__idx * 32u));
        uint32_t uint32_t__ts = 1700000000u + ((uint32_t)uint16_t__idx * 1000u);
        uint8_t uint8_t__k;
        for (uint8_t__k = 0u; uint8_t__k < 32u; uint8_t__k++)
        {
            UINT8_T__G__RxPayload[uint16_t__base + uint8_t__k] = 0u;
        }
        UINT8_T__G__RxPayload[uint16_t__base + 0u] = (uint8_t)(uint32_t__ts & 0xFFu);
        UINT8_T__G__RxPayload[uint16_t__base + 1u] = (uint8_t)((uint32_t__ts >> 8) & 0xFFu);
        UINT8_T__G__RxPayload[uint16_t__base + 2u] = (uint8_t)((uint32_t__ts >> 16) & 0xFFu);
        UINT8_T__G__RxPayload[uint16_t__base + 3u] = (uint8_t)((uint32_t__ts >> 24) & 0xFFu);
        UINT8_T__G__RxPayload[uint16_t__base + 4u] = (uint8_t)(0x40u + (uint8_t)uint16_t__idx);
    }
    UINT16_T__G__RxLen = (uint16_t)(3u + (10u * 32u));
    BOOL__G__DiagClearPending = false;
    func__Simple_HandleFrame();
    for (uint16_t__idx = 0u; uint16_t__idx < 10u; uint16_t__idx++)
    {
        if ((SIMPLE_DIAG_ERROR_T__G__Errors[uint16_t__idx].timestamp !=
             (1700000000u + ((uint32_t)uint16_t__idx * 1000u))) ||
            (SIMPLE_DIAG_ERROR_T__G__Errors[uint16_t__idx].faultMask !=
             (0x40u + (uint32_t)uint16_t__idx)))
        {
            bool__ok = false;
        }
    }
    func__T_Check(bool__ok,
                  "همهٔ ۱۰ رکورد دیاگ درست خوانده می‌شوند (آفست بالای ۲۵۵ بایت هم)");
}

/* ==================== ۱۳) جا کم آمد: قدیمی‌ترین روز پاک می‌شود، سیستم نمی‌خوابد ==================== */
static void func__T_TestSpaceReclaim(void)
{
    char char__row[256];
    uint32_t uint32_t__realTotal = SIM_SIZE_T__G__FsTotalBytes;
    uint16_t uint16_t__before;
    bool bool__ok;
    (void)printf("\n== جا کم آمد: قدیمی‌ترین روز پاک می‌شود ==\n");
    BOOL__G__FsOk = true;
    BOOL__G__LogScanValid = false;
    UINT16_T__G__LogReclaimed = 0u;
    SIM_SIZE_T__G__FsTotalBytes = 65536u;
    (void)LittleFS.remove("/evt-20261001.csv");
    (void)LittleFS.remove("/evt-20261002.csv");
    (void)LittleFS.remove("/evt-20261003.csv");
    (void)func__SimpleLog_PrepareDayFile(20261001u);
    (void)func__SimpleLog_PrepareDayFile(20261002u);
    (void)func__SimpleLog_PrepareDayFile(20261003u);
    func__T_Check(func__SimpleLog_ScanDays(true) >= 3u, "سه روز برای آزمون ساخته شد");
    /* فلش عملاً پر: فضای آزاد کمتر از ذخیرهٔ لازم */
    SIM_SIZE_T__G__FsTotalBytes = 1000u;
    func__T_Check(func__SimpleLog_FreeBytes() == 0u, "روی فلش پر، فضای آزاد صفر گزارش می‌شود");
    uint16_t__before = UINT16_T__G__LogReclaimed;
    bool__ok = func__SimpleLog_ReclaimOldest(20261003u);
    func__T_Check((bool__ok != false) && !LittleFS.exists("/evt-20261001.csv") &&
                  LittleFS.exists("/evt-20261003.csv"),
                  "برای جا باز کردن، قدیمی‌ترین روز پاک می‌شود و روز جاری دست‌نخورده می‌ماند");
    bool__ok = func__SimpleLog_ReclaimOldest(20261003u);
    func__T_Check((bool__ok != false) && !LittleFS.exists("/evt-20261002.csv") &&
                  LittleFS.exists("/evt-20261003.csv"),
                  "روز دوم هم وقتی جا لازم باشد پاک می‌شود");
    func__T_Check((uint16_t)(UINT16_T__G__LogReclaimed - uint16_t__before) == 2u,
                  "شمارندهٔ روزهای پاک‌شده دقیق است");
    while (func__SimpleLog_ReclaimOldest(20261003u))
    {
        /* هر چه روز دیگر مانده بود هم پاک می‌شود، تا فقط روز جاری بماند */
    }
    bool__ok = func__SimpleLog_ReclaimOldest(20261003u);
    func__T_Check((bool__ok == false) && (UINT8_T__G__LogIndexCount == 1u) &&
                  LittleFS.exists("/evt-20261003.csv"),
                  "وقتی فقط روز جاری می‌ماند، دیگر چیزی پاک نمی‌شود");
    /* Reclaim cannot claim a successful write if physical admission still fails. */
    { File old = LittleFS.open("/evt-20261001.csv", "w"); old.print("old"); old.close(); }
    BOOL__G__LogScanValid = false;
    uint16_t__before = UINT16_T__G__LogReclaimed;
    func__Simple_TimeSet(1762000000u, false);
    func__SimpleLog_BuildRow(char__row, sizeof(char__row), 0x0001u, 0u);
    bool__ok = func__SimpleLog_AppendRow(20261003u, char__row);
    func__T_Check(!bool__ok && !LittleFS.exists("/evt-20261001.csv"),
                  "اگر پس از حذف قدیمی‌ها هنوز جا نیست، نوشتن موفق گزارش نمی‌شود");
    func__T_Check((uint16_t)(UINT16_T__G__LogReclaimed - uint16_t__before) == 1u,
                  "پاک‌سازی خودکار هنگام نوشتن هم شمرده می‌شود");
    (void)LittleFS.remove("/evt-20261001.csv");
    (void)LittleFS.remove("/evt-20261002.csv");
    (void)LittleFS.remove("/evt-20261003.csv");
    SIM_SIZE_T__G__FsTotalBytes = uint32_t__realTotal;
    BOOL__G__LogScanValid = false;
}
/* ==================== ۱۴) بازبینی کل کد: بستن در ورود، هش قدیمی، بستهٔ خارج از محدوده، JSON ==================== */
static void func__T_TestReviewFixes(void)
{
    uint8_t uint8_t__k;
    (void)printf("\n== بازبینی: ورود، هش قدیمی، آفست بسته، JSON سالم ==\n");
    BOOL__G__FsOk = true;

    /* ۱) پنج رمز اشتباه پشت‌سرهم در ورود را می‌بندد */
    func__Simple_AuthLogout();
    func__Simple_LoginClear();
    for (uint8_t__k = 0u; uint8_t__k < (uint8_t)(SIMPLE_LOGIN_FAIL_LIMIT - 1u); uint8_t__k++)
    {
        (void)func__Simple_AuthLogin("admin", "wrong-pass");
    }
    func__T_Check(func__Simple_AuthLogin("admin", "wrong-pass") == -2,
                  "پنجمین رمز اشتباه، ورود را موقتاً می‌بندد");
    func__T_Check(func__Simple_AuthLogin("admin", "admin") == -2,
                  "در مدت بستن، حتی رمز درست هم پذیرفته نمی‌شود");
    func__Simple_LoginClear();
    func__T_Check(func__Simple_AuthLogin("admin", "admin") == 1,
                  "پس از پایان مهلت، ورود درست دوباره کار می‌کند");
    func__Simple_AuthLogout();

    /* ۲) هش قدیمی ۸ رقمی دیگر راه ورود نیست */
    func__Simple_AuthDefaults();
    (void)snprintf(SIMPLE_USER_T__G__Users[0].passHash,
                   sizeof(SIMPLE_USER_T__G__Users[0].passHash), "%s", "ABCD1234");
    func__T_Check(func__Simple_VerifyUserPass("admin", "admin") == false,
                  "هش ۸ رقمی نسل قبل دیگر پذیرفته نمی‌شود");
    func__Simple_AuthDefaults();
    func__T_Check(func__Simple_VerifyUserPass("admin", "admin") != false,
                  "رمز پیش‌فرض با هش کامل ۶۴ رقمی کار می‌کند");

    /* ۳) بستهٔ دیاگ با شروع خارج از محدوده، هیچ خانه‌ای را خراب نمی‌کند */
    for (uint8_t__k = 0u; uint8_t__k < SIMPLE_DIAG_MAX_ERRORS; uint8_t__k++)
    {
        SIMPLE_DIAG_ERROR_T__G__Errors[uint8_t__k].timestamp = 0xDEADBEEFu;
        SIMPLE_DIAG_ERROR_T__G__Errors[uint8_t__k].faultMask = 0xDEADBEEFu;
    }
    UINT8_T__G__RxType = (uint8_t)SIMPLE_MSG_DIAG_DATA;
    UINT8_T__G__RxPayload[0] = 1u;
    UINT8_T__G__RxPayload[1] = 250u;   /* start beyond the table */
    UINT8_T__G__RxPayload[2] = 10u;
    UINT16_T__G__RxLen = (uint16_t)(3u + 10u * 32u);
    BOOL__G__DiagClearPending = false;
    func__Simple_HandleFrame();
    {
        bool bool__clean = true;
        for (uint8_t__k = 0u; uint8_t__k < SIMPLE_DIAG_MAX_ERRORS; uint8_t__k++)
        {
            if (SIMPLE_DIAG_ERROR_T__G__Errors[uint8_t__k].timestamp != 0xDEADBEEFu)
            {
                bool__clean = false;
            }
        }
        func__T_Check(bool__clean, "بستهٔ دیاگ با شمارهٔ خانهٔ خارج از جدول، هیچ رکوردی را بازنویسی نمی‌کند");
    }

    /* ۴) تله‌متری همیشه JSON سالم است */
    func__Simple_AuthLogout();
    func__T_ClearCookie();
    SIMPLE_WEB_SERVER_T__G__Server.simClear();
    func__Simple_HttpTelemetry();
    {
        const std::string string__body = SIMPLE_WEB_SERVER_T__G__Server.simBody();
        func__T_Check((string__body.size() > 2u) && (string__body.front() == '{') &&
                      (string__body.back() == '}') &&
                      (string__body.find("\"t\":[") != std::string::npos),
                      "پاسخ /t با آکولاد باز و بسته و آرایهٔ t کامل می‌آید");
    }

    /* ۵) دانلود همهٔ روزها با یک درخواست */
    {
        char char__row[256];
        uint8_t uint8_t__d;
        (void)func__SimpleLog_Clear();
        for (uint8_t__d = 0u; uint8_t__d < 2u; uint8_t__d++)
        {
            uint32_t uint32_t__day = 20261101u + (uint32_t)uint8_t__d;
            (void)func__SimpleLog_PrepareDayFile(uint32_t__day);
            func__Simple_TimeSet(1762000000u + ((uint32_t)uint8_t__d * 86400u), false);
            func__SimpleLog_BuildRow(char__row, sizeof(char__row), 0x0001u, 0u);
            (void)func__SimpleLog_AppendRow(uint32_t__day, char__row);
        }
        BOOL__G__LogScanValid = false;
        (void)func__SimpleLog_ScanDays(true);
        SIMPLE_WEB_SERVER_T__G__Server.simClear();
        func__Simple_HttpDownloadAllDays();
        {
            const std::string string__all = SIMPLE_WEB_SERVER_T__G__Server.simBody();
            size_t size_t__rows = 0u;
            size_t size_t__pos = 0u;
            while ((size_t__pos = string__all.find('\n', size_t__pos)) != std::string::npos)
            {
                size_t__pos++;
                if ((size_t__pos < string__all.size()) && (string__all[size_t__pos] != '#'))
                {
                    size_t__rows++;
                }
            }
            func__T_Check((size_t__rows >= 2u) &&
                          (string__all.find(SIMPLE_LOG_HEADER) != std::string::npos),
                          "دانلود همهٔ روزها، همهٔ ردیف‌ها را با یک سرستون می‌دهد");
        }
        (void)func__SimpleLog_Clear();
    }

    /* ۶) نمودارها با همان قالب چهار آرایه برمی‌گردند */
    SIMPLE_WEB_SERVER_T__G__Server.simClear();
    func__Simple_HttpCharts();
    {
        const std::string string__chart = SIMPLE_WEB_SERVER_T__G__Server.simBody();
        func__T_Check((string__chart.find("\"range\":\"1d\"") != std::string::npos) &&
                      (string__chart.find("\"pct\":[") != std::string::npos) &&
                      (string__chart.find("\"vin\":[") != std::string::npos) &&
                      (string__chart.find("\"vpack\":[") != std::string::npos) &&
                      (string__chart.find("\"time\":[") != std::string::npos),
                      "نمودار همان قالب چهار آرایه را دارد");
    }
}

static void func__T_TestLoginAndFormatRecovery(void)
{
    func__Simple_AuthLogout();
    func__Simple_LoginClear();
    func__T_ClearCookie();
    BOOL__G__FsOk = false;
    BOOL__G__FsMountFailed = true;
    func__Simple_AuthLoad();
    func__T_Check(UINT8_T__G__UserCount == 1u && func__Simple_VerifyUserPass("admin", "admin"),
                  "حافظهٔ بازنشده، پنل را بدون حساب اولیه رها نمی‌کند");
    File file__sentinel = LittleFS.open("/format-sentinel", "w");
    file__sentinel.print("keep until authenticated format");
    file__sentinel.close();
    SIMPLE_WEB_SERVER_T__G__Server.simClear();
    func__Simple_HttpEventFormat();
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 403 && LittleFS.exists("/format-sentinel"),
                  "فرمت بدون نشست مدیر حتی در خرابی حافظه ممنوع می‌ماند");
    func__T_Check(func__Simple_AuthLogin("admin", "wrong") == 0 &&
                  func__Simple_AuthLogin("admin", "admin") == 1,
                  "ورود اولیه در خرابی حافظه رمز می‌خواهد");
    func__T_UseTokenCookie();
    BOOL__T__FormatFail = true;
    SIMPLE_WEB_SERVER_T__G__Server.simClear();
    func__Simple_HttpEventFormat();
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 500 &&
                  SIMPLE_WEB_SERVER_T__G__Server.simBody() == "fail" && LittleFS.exists("/format-sentinel"),
                  "شکست فرمت موفقیت جعلی نمی‌دهد و وضعیت را پاک نمی‌کند");
    BOOL__T__FormatFail = false;
    SIMPLE_WEB_SERVER_T__G__Server.simClear();
    func__Simple_HttpEventFormat();
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 200 &&
                  SIMPLE_WEB_SERVER_T__G__Server.simBody() == "ok" && BOOL__G__FsOk &&
                  !BOOL__G__FsMountFailed && !LittleFS.exists("/format-sentinel") &&
                  LittleFS.exists(SIMPLE_USERS_FILE) && LittleFS.exists(SIMPLE_WIFI_FILE),
                  "فرمت با نشست مدیر حافظه را آماده و حساب و وای‌فای را ذخیره می‌کند");
    (void)func__T_SeedAdminPassword("custom-password");
    func__Simple_AuthLoad();
    func__T_Check(func__Simple_VerifyUserPass("admin", "custom-password") &&
                  !func__Simple_VerifyUserPass("admin", "admin"),
                  "رمز سفارشی در حافظهٔ سالم با رمز اولیه جایگزین نمی‌شود");
    SIMPLE_WEB_SERVER_T__G__Server.simClear();
    func__Simple_HttpEventFormat();
    func__Simple_AuthLoad();
    func__T_Check(func__Simple_VerifyUserPass("admin", "custom-password"),
                  "فرمت موفق رمز سفارشی مدیر را حفظ می‌کند");
    func__Simple_AuthLogout();
    func__T_ClearCookie();
    func__Simple_AuthDefaults();
    func__Simple_AuthSave();
}

/* [EN] Reproduce blocked browser cookies without dropping the live admin session. */
static void func__T_TestHeaderSession(void)
{
    BOOL__G__FsOk = true;
    func__Simple_AuthDefaults();
    func__Simple_LoginClear();
    func__Simple_AuthLogout();
    func__T_ClearCookie();
    SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("X-Admin-Token", "");
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/login", HTTP_POST, "user=admin&pass=admin");
    const std::string string__token = CHAR__G__SessionToken;
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simBody().find("\"token\":\"" + string__token + "\"") != std::string::npos,
                  "ورود موفق شناسهٔ نشست را برای مرورگر بدون کوکی هم برمی‌گرداند");
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simHeader("Set-Cookie").find("Max-Age") == std::string::npos,
                  "کوکی نشست در میانهٔ کار با مهلت ثابت مرورگر حذف نمی‌شود");
    func__T_ClearCookie();
    SIMPLE_WEB_SERVER_T__G__Server.simClear();
    func__Simple_HttpEventFormat();
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 403 && func__Simple_SessionActive(),
                  "درخواست بی‌شناسه مجاز نیست و نشست موجود را هم نمی‌بندد");
    func__T_Check(func__Simple_AuthLogin("admin", "admin") == -1,
                  "دستگاه دیگر بدون شناسهٔ نشست نمی‌تواند جای مدیر فعال را بگیرد");
    SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("X-Admin-Token", string__token.c_str());
    func__T_Check(func__Simple_IsAdmin(), "شناسهٔ معتبر در هدر بدون کوکی دسترسی مدیر دارد");
    func__T_UseCookie(string__token);
    SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("X-Admin-Token", "0000000000000000000000000000000000000000000000000000000000000000");
    func__T_Check(func__Simple_SessionValid(), "کوکی معتبر با هدر کهنهٔ تب دیگر هنوز مدیر را می‌شناسد");
    func__T_UseCookie("0000000000000000000000000000000000000000000000000000000000000000");
    SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("X-Admin-Token", string__token.c_str());
    func__T_Check(func__Simple_SessionValid(), "هدر معتبر با کوکی کهنه هنوز مدیر را می‌شناسد");
    SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("X-Admin-Token", "0000000000000000000000000000000000000000000000000000000000000000");
    func__T_Check(!func__Simple_SessionValid(), "کوکی و هدر کهنه با هم هیچ دسترسی‌ای نمی‌سازند");
    func__T_ClearCookie();
    SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("X-Admin-Token", string__token.c_str());
    const uint32_t uint32_t__now = (uint32_t)millis();
    UINT32_T__G__SessionStartMs = uint32_t__now - SIMPLE_SESSION_TIMEOUT_MS + 100u;
    func__T_Check(func__Simple_IsAdmin() && UINT32_T__G__SessionStartMs == (uint32_t)millis(),
                  "عملیات مدیر مهلت بی‌کاری را تازه می‌کند");
    func__T_Check(func__Simple_AuthLogin("admin", "wrong") == 0,
                  "حتی صاحب نشست با رمز اشتباه دوباره وارد نمی‌شود");
    func__T_Check(func__Simple_AuthLogin("admin", "admin") == 1 && string__token == CHAR__G__SessionToken,
                  "ورود مجدد صاحب نشست رد نمی‌شود و شناسه‌اش هم عوض نمی‌شود");
    SIMPLE_WEB_SERVER_T__G__Server.simClear();
    func__Simple_HttpEventClear();
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 200 && func__Simple_IsAdmin(),
                  "پاک‌کردن لاگ با هدر معتبر مدیر را بیرون نمی‌اندازد");
    SIMPLE_WEB_SERVER_T__G__Server.simClear();
    func__Simple_HttpClearHistory();
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 200 && func__Simple_IsAdmin(),
                  "پاک‌کردن تاریخچه نشست مدیر را نگه می‌دارد");
    BOOL__T__FormatFail = true;
    SIMPLE_WEB_SERVER_T__G__Server.simClear();
    func__Simple_HttpEventFormat();
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 500 && func__Simple_IsAdmin(),
                  "خطای واقعی فرمت، مدیر را خارج نمی‌کند");
    BOOL__T__FormatFail = false;
    SIM_BOOL__G__RefuseWrites = true;
    SIMPLE_WEB_SERVER_T__G__Server.simClear();
    func__Simple_HttpEventFormat();
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 500 &&
                  SIMPLE_WEB_SERVER_T__G__Server.simBody() == "write" && func__Simple_IsAdmin(),
                  "فرمت بدون امکان نوشتن موفقیت اعلام نمی‌کند و مدیر باقی می‌ماند");
    SIM_BOOL__G__RefuseWrites = false;
    BOOL__T__MountFail = true;
    SIMPLE_WEB_SERVER_T__G__Server.simClear();
    func__Simple_HttpEventFormat();
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 500 &&
                  SIMPLE_WEB_SERVER_T__G__Server.simBody() == "mount" &&
                  !BOOL__G__FsOk && BOOL__G__FsMountFailed && func__Simple_IsAdmin(),
                  "فرمت بدون بازشدن حافظه خطای مستقل دارد و نشست را نگه می‌دارد");
    BOOL__T__MountFail = false;
    BOOL__T__SettingsWriteFail = true;
    SIMPLE_WEB_SERVER_T__G__Server.simClear();
    func__Simple_HttpEventFormat();
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 500 &&
                  SIMPLE_WEB_SERVER_T__G__Server.simBody() == "write" && func__Simple_IsAdmin(),
                  "حتی با سالم‌بودن فایل آزمایشی شکست ذخیره رمز موفقیت محسوب نمی‌شود");
    BOOL__T__SettingsWriteFail = false;
    const unsigned unsigned__endBefore = LittleFS.endCount;
    SIMPLE_WEB_SERVER_T__G__Server.simClear();
    func__Simple_HttpEventFormat();
    func__T_Check(LittleFS.endCount == unsigned__endBefore + 1u && !LittleFS.autoFormatCfg,
                  "فرمت صریح حافظه را ابتدا می‌بندد و بازشدن دوباره خودکار پاک نمی‌کند");
    func__T_Check(!LittleFS.exists("/fs-check"), "فایل بررسی پس از فرمت باقی نمی‌ماند");
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 200 && func__Simple_IsAdmin() && string__token == CHAR__G__SessionToken,
                  "فرمت موفق بدون کوکی هم همان نشست مدیر را حفظ می‌کند");
    SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("X-Admin-Token", "invalid");
    SIMPLE_WEB_SERVER_T__G__Server.simClear();
    func__Simple_HttpLogout();
    func__T_Check(func__Simple_SessionActive() && !func__Simple_IsAdmin(),
                  "هدر جعلی نه دسترسی می‌دهد و نه مدیر اصلی را خارج می‌کند");
    SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("X-Admin-Token", string__token.c_str());
    SIMPLE_WEB_SERVER_T__G__Server.simClear();
    func__Simple_HttpLogout();
    func__T_Check(!func__Simple_SessionActive() && !func__Simple_IsAdmin(),
                  "خروج واقعی، شناسهٔ ذخیره‌شدهٔ همان نشست را هم باطل می‌کند");
    SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("X-Admin-Token", "");
    func__T_ClearCookie();
    const std::string string__sketch = func__T_ReadEspUserSource("ESP_USER.ino");
    func__T_Check(string__sketch.find("{\"Cookie\", \"X-Admin-Token\"}") != std::string::npos &&
                  string__sketch.find("collectHeaders(char__ptr_headerKeys, 2u)") != std::string::npos,
                  "وب‌سرور واقعی هر دو راه دریافت شناسهٔ نشست را جمع‌آوری می‌کند");
}

static void func__T_TestFileDeletion(void)
{
    SIMPLE_WEB_SERVER_T__G__Server.on("/evt/file", HTTP_POST, func__Simple_HttpFileDelete);
    SIMPLE_WEB_SERVER_T__G__Server.on("/evt/fs", HTTP_GET, func__Simple_HttpEventFsStatus);
    BOOL__G__FsOk = true;
    func__Simple_AuthDefaults();
    func__Simple_LoginClear();
    func__Simple_AuthLogout();
    func__T_ClearCookie();
    SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("X-Admin-Token", "");
    File file__target = LittleFS.open("/delete-test.bin", "w");
    file__target.print("private payload");file__target.close();
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/evt/file", HTTP_POST, "name=%2Fdelete-test.bin");
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 403 && LittleFS.exists("/delete-test.bin"), "حذف فایل برای بازدیدکننده ممنوع است");
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/evt/fs", HTTP_GET);
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simBody().find("delete-test.bin") == std::string::npos, "بازدیدکننده نام فایل غیرلاگ را نمی‌بیند");
    (void)func__Simple_AuthLogin("admin", "admin");
    const std::string string__token = CHAR__G__SessionToken;
    SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("X-Admin-Token", string__token.c_str());
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/evt/fs", HTTP_GET);
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simBody().find("delete-test.bin") != std::string::npos && SIMPLE_WEB_SERVER_T__G__Server.simBody().find("private payload") == std::string::npos, "مدیر فقط نام و اندازهٔ همهٔ فایل‌ها را می‌بیند نه محتوا");
    const char *char__invalid[] = {"", "name=", "name=%2F", "name=delete-test.bin", "name=%2F..", "name=%2F.", "name=%2F..%2Fusers.json", "name=%2F%2Fusers.json", "name=%2Fbad%5Cname", "name=%2Fbad%00name", "name=%2Fbad%0Aname"};
    for (const char *char__query : char__invalid)
    {
        SIMPLE_WEB_SERVER_T__G__Server.simCall("/evt/file", HTTP_POST, char__query);
        func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 400 && LittleFS.exists("/delete-test.bin"), "نام خالی و مسیر فرار یا خراب هیچ فایلی را پاک نمی‌کند");
    }
    BOOL__G__FsOk = false;
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/evt/file", HTTP_POST, "name=%2Fdelete-test.bin");
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 503 && func__Simple_IsAdmin(), "خطای حافظه در حذف، نشست را نگه می‌دارد");
    BOOL__G__FsOk = true;BOOL__T__RemoveFail = true;
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/evt/file", HTTP_POST, "name=%2Fdelete-test.bin");
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 500 && LittleFS.exists("/delete-test.bin"), "خطای واقعی حذف موفقیت اعلام نمی‌کند");
    BOOL__T__RemoveFail = false;
    uint8_t uint8_t__tx = 0u;while (Serial.takeEspByte(&uint8_t__tx)) {}
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/evt/file", HTTP_POST, "name=%2Fdelete-test.bin");
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 200 && !LittleFS.exists("/delete-test.bin") && func__Simple_IsAdmin() && string__token == CHAR__G__SessionToken, "فقط فایل انتخابی حذف می‌شود و نشست معتبر باقی می‌ماند");
    func__T_Check(!Serial.takeEspByte(&uint8_t__tx), "حذف فایل ESP هیچ فرمانی به STM32 نمی‌فرستد");
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/evt/file", HTTP_POST, "name=%2Fdelete-test.bin");
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 404, "حذف فایل ناموجود موفقیت جعلی نمی‌دهد");
    char char__today[SIMPLE_LOG_PATH_MAX];
    const uint32_t uint32_t__today = func__SimpleLog_TodayCode();
    func__SimpleLog_PathOf(char__today, uint32_t__today);
    File file__day = LittleFS.open(char__today, "w");file__day.print("day");file__day.close();
    UINT32_T__G__LogDayCode = uint32_t__today;BOOL__G__LogDayFileReady = true;BOOL__G__LogDayFull = true;
    const std::string string__query = std::string("name=") + char__today;
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/evt/file", HTTP_POST, string__query.c_str());
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 200 && !BOOL__G__LogDayFileReady && !BOOL__G__LogDayFull && !BOOL__G__LogScanValid, "حذف روز جاری کش و سقف روز را باطل می‌کند تا ثبت بعدی سالم ادامه یابد");
    func__T_Check(func__SimpleLog_ResolveDay(true), "روز جاری پس از حذف در نوشتن بعدی دوباره ساخته می‌شود");
    func__Simple_AuthSave();func__Simple_WifiSave();
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/evt/file", HTTP_POST, "name=%2Fusers.json");
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 200 && !LittleFS.exists(SIMPLE_USERS_FILE) && LittleFS.exists(SIMPLE_WIFI_FILE) && func__Simple_IsAdmin(), "حذف فایل حساب مجاز است، وای‌فای و نشست رم را حذف نمی‌کند");
    func__Simple_AuthSave();
    char char__entry[512] = {0};size_t size_t__used = 0u;
    func__T_Check(func__SimpleLog_FsEntry(char__entry, sizeof(char__entry), &size_t__used, "/a\"<b>&.bin", 7u, false) && std::string(char__entry).find("a\\\"") != std::string::npos, "نام دارای نقل‌قول بدون تغییر نام، JSON امن دارد");
    for (unsigned uint__i = 0; uint__i < 40u; uint__i++)
    {
        char char__path[40];snprintf(char__path,sizeof(char__path),"/page-test-%02u.bin",uint__i);
        File file__item = LittleFS.open(char__path,"w");file__item.print("x");file__item.close();
    }
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/evt/fs", HTTP_GET);
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simBody().find("\"next\":32") != std::string::npos, "فهرست بزرگ صفحه‌بندی می‌شود تا همهٔ فایل‌ها قابل دسترسی باشند");
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/evt/fs", HTTP_GET, "offset=32");
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simBody().find("\"next\":-1") != std::string::npos && SIMPLE_WEB_SERVER_T__G__Server.simBody().find("\"files\":[]") == std::string::npos, "صفحهٔ بعدی بقیهٔ فایل‌ها را برمی‌گرداند");
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/evt/fs", HTTP_GET, "offset=-1");
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 400, "شمارهٔ صفحهٔ نامعتبر رد می‌شود");
    for (unsigned uint__i = 0; uint__i < 40u; uint__i++)
    {
        char char__path[40];snprintf(char__path,sizeof(char__path),"/page-test-%02u.bin",uint__i);LittleFS.remove(char__path);
    }
    func__Simple_AuthLogout();func__T_ClearCookie();SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("X-Admin-Token", "");
}

static void func__T_TestWifiJsonAudit(void)
{
    BOOL__G__FsOk = true;
    const char *char__ssid = "audit\"net\\work";
    const char *char__pass = "pass\"word\\123";
    strcpy(CHAR__G__WifiSsid, char__ssid);strcpy(CHAR__G__WifiPass, char__pass);
    func__Simple_WifiSave();func__Simple_WifiLoad();
    func__T_Check(strcmp(CHAR__G__WifiSsid,char__ssid)==0 && strcmp(CHAR__G__WifiPass,char__pass)==0, "نام و رمز وای‌فای با نقل‌قول و بک‌اسلش پس از ذخیره دقیق برمی‌گردند");
    SIMPLE_WEB_SERVER_T__G__Server.simClear();func__Simple_HttpGetWifi();
    String string__name;
    func__T_Check(func__Simple_JsonReadString(String(SIMPLE_WEB_SERVER_T__G__Server.simBody()), "ssid", string__name) && string__name == char__ssid, "پاسخ وای‌فای با نام خاص JSON درست دارد");
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simBody().find(char__pass)==std::string::npos && SIMPLE_WEB_SERVER_T__G__Server.simBody().find("\"pass\"")==std::string::npos, "رمز وای‌فای در پاسخ حتی با کاراکتر خاص افشا نمی‌شود");
    const char *char__values[] = {"plain", "a\nb\tc", "\"\\/", "نام شبکه", "😀"};
    for (const char *char__value : char__values)
    {
        String string__json = "{\"v\":";string__json += func__Simple_JsonQuote(char__value);string__json += "}";
        String string__out;
        func__T_Check(func__Simple_JsonReadString(string__json,"v",string__out) && string__out == char__value, "رشتهٔ JSON شامل کنترل و فارسی و UTF8 بدون تغییر برمی‌گردد");
    }
    String string__bad;
    func__T_Check(!func__Simple_JsonReadString("{\"v\":\"\\u0000\"}", "v", string__bad), "رشتهٔ دارای صفر تزریقی رد می‌شود");
    strcpy(CHAR__G__WifiSsid,SIMPLE_WIFI_AP_SSID);strcpy(CHAR__G__WifiPass,SIMPLE_WIFI_AP_PASS);func__Simple_WifiSave();
}

static void func__T_TestAutomaticBrowserClock(void)
{
    SIMPLE_WEB_SERVER_T__G__Server.on("/clock", HTTP_POST, func__Simple_HttpClockSet);
    SIMPLE_WEB_SERVER_T__G__Server.on("/time", HTTP_POST, func__Simple_HttpTimeSync);
    func__Simple_AuthDefaults();func__Simple_AuthLogout();func__T_ClearCookie();
    SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("X-Admin-Token", "");
    BOOL__G__FsOk = true;
    const uint32_t uint32_t__sec = 1793793600u;
    for (const char *char__query : {"sec=-1&tz=0", "sec=0", "sec=abc", "sec=2147483648", "sec=1793793600&tz=50401", "sec=1793793600&tz=bad"})
    {
        uint32_t uint32_t__before = func__Simple_NowSec();
        int32_t int32_t__tzBefore = INT32_T__G__LogTzSec;
        SIMPLE_WEB_SERVER_T__G__Server.simCall("/clock", HTTP_POST, char__query);
        func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 400 &&
                      func__Simple_NowSec() == uint32_t__before && INT32_T__G__LogTzSec == int32_t__tzBefore,
                      "ساعت یا منطقهٔ نامعتبر بدون تغییر ساعت و منطقه رد می‌شود");
    }
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/clock", HTTP_POST);
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 403, "درخواست خالی ساعت هنوز مجوز مدیر را بررسی می‌کند");
    uint8_t uint8_t__byte;while (Serial.takeEspByte(&uint8_t__byte)) {}
    func__Simple_TimeSet(uint32_t__sec-3600u,true);
    INT64_T__G__ChargeTimeOffsetSec=0;
    UINT32_T__G__TimeUserFixCount=0u;UINT32_T__G__TimeUserFixLastSec=0u;
    UINT8_T__G__TimeUserFixDateCount=0u;UINT8_T__G__TimeUserFixDateNext=0u;
    memset(UINT32_T__G__TimeUserFixDates,0,sizeof(UINT32_T__G__TimeUserFixDates));
    BOOL__G__TimeUserFixDirty=false;
    const uint32_t uint32_t__internalBefore=func__Simple_ChargeRawNowSec();
    BOOL__G__TimeFromDisk = true;
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/clock", HTTP_POST, "sec=1793793600&tz=-18000");
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 200 && func__Simple_NowSec() == uint32_t__sec &&
                  INT32_T__G__LogTzSec == -18000 && !func__Simple_IsAdmin(), "ساعت مرورگر بدون ورود و بدون اعطای دسترسی مدیر پذیرفته می‌شود");
    func__T_Check(func__Simple_ChargeRawNowSec()==uint32_t__internalBefore &&
                  UINT32_T__G__TimeUserFixCount==1u && UINT32_T__G__TimeUserFixLastSec==uint32_t__sec &&
                  UINT8_T__G__TimeUserFixDateCount==1u && UINT32_T__G__TimeUserFixDates[0]==uint32_t__sec,
                  "ساعت کاربر مبنای تاریخچه می‌شود بدون اینکه ساعت داخلی مشاهدهٔ شارژ بپرد");
    uint8_t uint8_t__frame[16];unsigned uint__len = 0;
    while (Serial.takeEspByte(&uint8_t__byte) && uint__len < sizeof(uint8_t__frame)) uint8_t__frame[uint__len++] = uint8_t__byte;
    func__T_Check(uint__len == 12u && uint8_t__frame[3] == SIMPLE_MSG_TIME_SYNC &&
                  func__Simple_ReadU32(uint8_t__frame,6u) == uint32_t__sec, "همان لحظه قاب واقعی همگام‌سازی با ساعت مرورگر برای برد فرستاده می‌شود");
    func__T_Check(BOOL__G__BrowserTimePending && !BOOL__G__TimePushed && func__Simple_TimeBootReady(), "ساعت گوشی منتظر تأیید برد است ولی منتظر ساعت کهنهٔ دیسک نمی‌ماند");
    func__T_Check(!func__Simple_TimeAdoptFromBoard(uint32_t__sec+3600u) &&
                  !func__Simple_TimeAdoptFromBoard(uint32_t__sec-60u) && func__Simple_NowSec() == uint32_t__sec,
                  "دیاگ کهنهٔ جلوتر یا عقب‌تر ساعت تازهٔ مرورگر را عوض نمی‌کند");
    func__T_Check(func__Simple_TimeAdoptFromBoard(uint32_t__sec) && !BOOL__G__BrowserTimePending,
                  "ساعت منطبق برد همگام‌سازی را تأیید می‌کند");
    func__Simple_TimeLoad();
    func__T_Check(func__Simple_NowSec() == uint32_t__sec && INT32_T__G__LogTzSec == -18000, "ساعت و منطقهٔ گوشی در فایل ساعت ذخیره و بازیابی می‌شوند");
    func__T_Check(INT64_T__G__ChargeTimeOffsetSec==3600 && UINT32_T__G__TimeUserFixCount==1u &&
                  UINT32_T__G__TimeUserFixLastSec==uint32_t__sec &&
                  UINT8_T__G__TimeUserFixDateCount==1u && UINT32_T__G__TimeUserFixDates[0]==uint32_t__sec,
                  "اختلاف ساعت و شمارنده و تاریخ اصلاح تاریخچه هم در فایل ساعت بازیابی می‌شوند");
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/time", HTTP_POST, "ts=1793793600");
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 403, "عمومی‌شدن همگام‌سازی مسیر قدیمی مدیریت را باز نمی‌کند");
    (void)func__Simple_AuthLogin("admin", "admin");
    SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("X-Admin-Token", CHAR__G__SessionToken);
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/clock", HTTP_POST, "sec=1793793660&tz=12600");
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 200 && func__Simple_NowSec() == uint32_t__sec+60u,
                  "همگام‌سازی خودکار در نشست مدیر نیز کار می‌کند");
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/clock", HTTP_POST);
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 200 && func__Simple_IsAdmin(), "بررسی نشست مدیر با همگام‌سازی عمومی اشتباه نمی‌شود");
    BOOL__G__BrowserTimePending = false;
    func__Simple_AuthLogout();func__T_ClearCookie();SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("X-Admin-Token", "");
}

static void func__T_TestFormatClearsAllHistory(void)
{
    func__Simple_AuthDefaults();func__Simple_AuthLogout();func__T_ClearCookie();
    SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("X-Admin-Token", "");
    BOOL__G__FsOk = true;
    auto func__seed = []() {
        UINT8_T__G__DiagErrorCount = 1u;UINT8_T__G__PowerEventCount = 1u;UINT8_T__G__ChargeHistoryCount = 1u;
        UINT8_T__G__ChartCount = 1u;UINT16_T__G__Chart1D_Count = 1u;UINT16_T__G__Chart7D_Count = 1u;
        UINT16_T__G__Chart1M_Count = 1u;UINT16_T__G__Chart3M_Count = 1u;
        SIMPLE_DIAG_ERROR_T__G__Errors[0].timestamp = 1790000000u;
        BOOL__G__DiagDirty = true;BOOL__G__ChartsDirty = true;BOOL__G__ChargeHistDirty = true;
        File file__diag = LittleFS.open(SIMPLE_DIAG_FILE, "w");file__diag.print("old diagnostic");file__diag.close();
    };
    func__seed();SIMPLE_WEB_SERVER_T__G__Server.simClear();func__Simple_HttpEventFormat();
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 403 && UINT8_T__G__DiagErrorCount == 1u && LittleFS.exists(SIMPLE_DIAG_FILE), "فرمت بی‌مجوز تاریخچهٔ رم و فلش را تغییر نمی‌دهد");
    func__Simple_LoginClear();(void)func__Simple_AuthLogin("admin", "admin");
    SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("X-Admin-Token", CHAR__G__SessionToken);
    std::string string__token(CHAR__G__SessionToken);
    BOOL__T__FormatFail = true;SIMPLE_WEB_SERVER_T__G__Server.simClear();func__Simple_HttpEventFormat();BOOL__T__FormatFail = false;
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 500 && UINT8_T__G__DiagErrorCount == 1u && LittleFS.exists(SIMPLE_DIAG_FILE), "شکست واقعی فرمت داده‌های قبلی را به‌دروغ پاک‌شده اعلام نمی‌کند");
    uint8_t uint8_t__byte;while (Serial.takeEspByte(&uint8_t__byte)) {}
    SIMPLE_WEB_SERVER_T__G__Server.simClear();func__Simple_HttpEventFormat();
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 200 && SIMPLE_WEB_SERVER_T__G__Server.simBody() == "ok", "فرمت مدیر پس از بررسی فلش موفق است");
    func__T_Check(UINT8_T__G__DiagErrorCount == 0u && UINT8_T__G__PowerEventCount == 0u && UINT8_T__G__ChargeHistoryCount == 0u, "فرمت تاریخچهٔ خطا و قطعی و شارژ را از رم هم پاک می‌کند");
    func__T_Check(UINT8_T__G__ChartCount == 0u && UINT16_T__G__Chart1D_Count == 0u && UINT16_T__G__Chart7D_Count == 0u && UINT16_T__G__Chart1M_Count == 0u && UINT16_T__G__Chart3M_Count == 0u, "فرمت نمونه‌های تمام بازه‌های نمودار را از رم هم پاک می‌کند");
    func__T_Check(!BOOL__G__DiagDirty && !BOOL__G__ChartsDirty && !BOOL__G__ChargeHistDirty && !LittleFS.exists(SIMPLE_DIAG_FILE) && !LittleFS.exists(SIMPLE_CHARTS_FILE), "پرچم ذخیرهٔ کهنه نمی‌تواند دادهٔ پاک‌شده را به فلش برگرداند");
    uint8_t uint8_t__frame[32];unsigned uint__len = 0;while (Serial.takeEspByte(&uint8_t__byte) && uint__len < sizeof(uint8_t__frame)) uint8_t__frame[uint__len++] = uint8_t__byte;
    func__T_Check(BOOL__G__DiagClearPending && uint__len >= 9u && uint8_t__frame[3] == SIMPLE_MSG_DIAG_REQ && uint8_t__frame[4] == 1u && uint8_t__frame[6] == 1u, "فرمت دستور واقعی پاک‌کردن دیاگ برد را می‌فرستد و منتظر تأیید می‌ماند");
    uint8_t uint8_t__payload[40] = {};uint8_t uint8_t__rx[80];uint8_t__payload[21] = 1u;uint8_t__payload[22] = 1u;
    uint16_t uint16_t__len = func__T_MakeFrame(uint8_t__rx,SIMPLE_MSG_DIAG_DATA,uint8_t__payload,23u);
    for(uint16_t uint16_t__i=0u;uint16_t__i<uint16_t__len;uint16_t__i++)func__Simple_ParseByte(uint8_t__rx[uint16_t__i]);
    func__T_Check(UINT8_T__G__DiagErrorCount == 0u && UINT8_T__G__PowerEventCount == 0u && BOOL__G__DiagClearPending, "دیاگ کهنهٔ در راه پس از فرمت تاریخچه را برنمی‌گرداند");
    uint8_t__payload[21] = 0u;uint8_t__payload[22] = 0u;uint16_t__len = func__T_MakeFrame(uint8_t__rx,SIMPLE_MSG_DIAG_DATA,uint8_t__payload,23u);
    for(uint16_t uint16_t__i=0u;uint16_t__i<uint16_t__len;uint16_t__i++)func__Simple_ParseByte(uint8_t__rx[uint16_t__i]);
    func__T_Check(!BOOL__G__DiagClearPending, "تأیید تاریخچهٔ خالی برد انتظار پاک‌کردن را تمام می‌کند");
    func__T_Check(string__token == CHAR__G__SessionToken && func__Simple_IsAdmin() && LittleFS.exists(SIMPLE_USERS_FILE) && LittleFS.exists(SIMPLE_WIFI_FILE), "پاک‌کردن تاریخچه رمزها و نشست همان مدیر را حفظ می‌کند");
    func__seed();BOOL__T__MountFail = true;SIMPLE_WEB_SERVER_T__G__Server.simClear();func__Simple_HttpEventFormat();BOOL__T__MountFail = false;
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 500 && UINT8_T__G__DiagErrorCount == 0u && UINT16_T__G__Chart1D_Count == 0u, "حتی اگر بازشدن فلش بعد از فرمت شکست بخورد رم قدیمی باقی نمی‌ماند");
    BOOL__G__FsOk = LittleFS.begin();BOOL__G__DiagClearPending = false;
    func__Simple_AuthLogout();func__T_ClearCookie();SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("X-Admin-Token", "");
}

#include "host_test_credentials.h"
#include "host_test_battery_retention.h"
#include "host_test_clock_gap.h"
#include "host_test_chart_journal.h"

#include "host_test_storage64.h"
#include "host_test_log_policy.h"
#include "host_test_log_row_cap.h"
#include "host_test_log_recovery_retention.h"
#include "host_test_log_retry_delivery.h"
#include "host_test_reset_validation.h"
/* ==================== Independent board voltage maps ==================== */
/** @brief Exercise real bulk-parameter parsing, HTTP publication and chart discharge percentages. */
static void func__T_TestIndependentVoltageMaps(void)
{
    LittleFS.format(); BOOL__G__FsOk = true;
    func__Simple_ChartsClear(false);
    func__Simple_TimeSet(1793836800u, true);
    const uint8_t ids[] = {74u, 75u, 119u, 120u};
    const uint32_t values[] = {21000u, 29000u, 22000u, 27000u};
    uint8_t payload[21] = {4u}, frame[40];
    for (unsigned i = 0u; i < 4u; i++) {
        payload[1u + i * 5u] = ids[i];
        for (unsigned b = 0u; b < 4u; b++)
            payload[2u + i * 5u + b] = (uint8_t)(values[i] >> (b * 8u));
    }
    uint16_t length = func__T_MakeFrame(frame, SIMPLE_MSG_PARAMS_BULK, payload, sizeof(payload));
    for (unsigned i = 0u; i < length; i++) func__Simple_ParseByte(frame[i]);
    for (unsigned i = 0u; i < 4u; i++)
        func__T_Check(BOOL__G__BoardParamKnown[ids[i]] && func__Simple_BoardParam(ids[i]) == values[i],
            "received board charge/discharge bounds remain separate by parameter ID");
    func__Simple_HttpTelemetry();
    const std::string reply = SIMPLE_WEB_SERVER_T__G__Server.simBody().c_str();
    func__T_Check(reply.find(",21000,29000,") != std::string::npos &&
        reply.find(",22000,27000,") != std::string::npos,
        "telemetry publishes both independent board maps to the renderer");
    BOOL__G__TlmSeen = true; UINT32_T__G__LastTlmMs = (uint32_t)millis();
    UINT32_T__G__LastChartMs = (uint32_t)millis() - 5001u;
    UINT32_T__G__TlmField[14] = 0u; UINT32_T__G__TlmField[15] = 29000u;
    UINT32_T__G__TlmField[17] = 14500u; UINT32_T__G__TlmField[18] = 14500u;
    func__Simple_ChartTick();
    unsigned slot = (UINT8_T__G__ChartIndex + SIMPLE_CHART_HISTORY_SIZE - 1u) % SIMPLE_CHART_HISTORY_SIZE;
    func__T_Check(UINT32_T__G__ChartPct[slot] == 100u && UINT16_T__G__Chart1D_Count == 1u &&
        UINT32_T__G__Chart1D_Pct[0] == 100u,
        "charge ceiling cannot clip the discharge percent in live or persisted charts");
    func__Simple_TimeSet(1793840400u, true);
    UINT32_T__G__LastTlmMs = (uint32_t)millis();
    UINT32_T__G__LastChartMs = (uint32_t)millis() - 5001u;
    UINT32_T__G__TlmField[15] = UINT32_MAX;
    func__Simple_ChartTick();
    slot = (UINT8_T__G__ChartIndex + SIMPLE_CHART_HISTORY_SIZE - 1u) % SIMPLE_CHART_HISTORY_SIZE;
    func__T_Check(UINT32_T__G__ChartPct[slot] == 100u,
        "out-of-range telemetry saturates before percent multiplication can overflow");
}
#include "host_test_factory_reset.h"
int main(void)
{
    LittleFS.format();
    (void)printf("== تست هاست صف ریست قفل پنل ساده ==\n");

    func__T_TestResetOrderAndHandshake();
    func__T_TestResetValidation();
    func__T_TestQueue();
    func__T_TestSender();
    func__T_TestEchoAndNak();
    func__T_TestWifiPowerSave();
    func__T_TestActiveSessionEscapesPowerCycle();
    func__T_TestWifiViewerPower();
    func__T_TestNoLocalWifiCutoff();
    func__T_TestStm32TimeAndChartScheduling();
    func__T_TestChartZeroOnStaleTelemetry();
    func__T_TestDiagStatePersistenceAndClear();
    func__T_TestSingleSessionPolicy();
    func__T_TestAuthAdminProtection();
    func__T_TestStateHistoryLog();
    func__T_TestHandshake();
    func__T_TestClearOrphansAndUpdateRow();
    func__T_TestLogMidnightRollover();
    func__T_TestLogCodec();
    func__T_TestChartStorage();
    func__T_TestClockSaveNotRepeated();
    func__T_TestBootClock();
    func__T_TestDiagChunkFullLength();
    func__T_TestSpaceReclaim();
    func__T_TestReviewFixes();
    func__T_TestLoginAndFormatRecovery();
    func__T_TestHeaderSession();
    func__T_TestFileDeletion();
    func__T_TestWifiJsonAudit();
    func__T_TestAutomaticBrowserClock();
    func__T_TestFormatClearsAllHistory();
    func__T_TestRetainedAdminPassword();
    func__T_TestCredentialDurability();
    func__T_TestUnsignedCredentialNonce();
    func__T_TestCredentialCommitFailures();
    func__T_TestBatteryClockRetention();
    func__T_TestBatteryLogRetention();
    func__T_TestDelayedClockGap();
    func__T_TestChartTriggersAndReplay();
    func__T_TestChartFailureRecovery();
    func__T_TestChartLongRanges();
    func__T_TestChartBatteryAndBounds();
    func__T_TestChartNinetyDayBudget();
    func__T_TestStorage64();
    func__T_TestIndependentVoltageMaps();
    func__T_TestLogPolicy();
    func__T_TestLogRowCap();
    func__T_TestLogRecoveryRetention();
    func__T_TestLogRetryDelivery();
    func__T_TestFactoryReset();

    (void)printf("\n== بررسی‌ها: %u، شکست‌ها: %u ==\n", (unsigned)UINT32_T__G__Checks, (unsigned)UINT32_T__G__Failures);
    if (UINT32_T__G__Failures != 0u)
    {
        (void)printf("تست هاست صف ریست: رد\n");
        return 1;
    }
    (void)printf("تست هاست صف ریست: قبول\n");
    return 0;
}
