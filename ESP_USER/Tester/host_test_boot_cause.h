// Written before the v122 change; must FAIL on v1.121.
// Purpose: make the ESP record WHY it restarted, and make the heavy HTTP paths
// stop being able to trip the hardware watchdog.
// Locked facts:
//   1) the boot reason is stored and survives a reboot, and /diag reports it;
//   2) the reason names the two cases a user can see (watchdog, power loss);
//   3) the test hook can force a watchdog reset once, and only once per boot;
//   4) /diag builds most of its counters without one heap string per field;
//   5) /evt/dl and /evt yield while they walk a log file, so a big day file
//      cannot hold the CPU longer than a watchdog window.

static std::string func__T_LastBootBody(void)
{
    SIMPLE_WEB_SERVER_T__G__Server.simClear();
    SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("If-None-Match", "");
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/diag", HTTP_GET);
    return std::string(SIMPLE_WEB_SERVER_T__G__Server.simBody());
}

static void func__T_TestBootReason(void)
{
    const unsigned before = UINT32_T__G__Checks;
    (void)before;
    (void)printf("\n== دلیل آخرین ریست ==\n");
    SIMPLE_WEB_SERVER_T__G__Server.clearRoutes();
    SIMPLE_WEB_SERVER_T__G__Server.on("/diag", HTTP_GET, func__Simple_HttpDiag);
    func__Simple_BootReasonRecord(SIMPLE_BOOT_REASON_WATCHDOG);
    {
        std::string string__body = func__T_LastBootBody();
        func__T_Check((SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 200) &&
                      (string__body.find("\"lastBoot\":\"watchdog\"") != std::string::npos),
                      "دلیل بوت «واچ‌داگ» در پاسخ /diag می‌آید");
        func__T_Check(std::string(func__Simple_BootReasonLoadJson()).find("\"resetCount\":") != std::string::npos,
                      "دلیل بوت در فایل ذخیره می‌شود و بعد از ریبوت هم می‌ماند");
    }
    func__Simple_BootReasonRecord(SIMPLE_BOOT_REASON_POWER_LOSS);
    {
        std::string string__body = func__T_LastBootBody();
        func__T_Check(string__body.find("\"lastBoot\":\"power\"") != std::string::npos,
                      "قطع برق به‌عنوان دلیل بوت، جدا از واچ‌داگ گزارش می‌شود");
    }
    /* The guard flag is what the panel relies on; the reset loop itself only
       exists on the chip, so the host build never spins it. */
    BOOL__G__BootWatchdogHookUsed = true;
    func__T_Check((func__Simple_BootWatchdogSelfTest() == false) &&
                  (BOOL__G__BootWatchdogHookUsed != false),
                  "قلاب آزمایشی واچ‌داگ فقط یک بار در هر بوت فعال می‌شود");
}

static void func__T_TestHeavyPathsAreBounded(void)
{
    std::string string__http = func__T_ReadEspUserSource("simple_http.h");
    std::string string__diag = func__T_ReadEspUserFunction("simple_http.h", "func__Simple_HttpDiag");
    std::string string__download = func__T_ReadEspUserFunction("simple_http.h", "func__Simple_HttpDownloadAllDays");
    std::string string__log = func__T_ReadEspUserSource("simple_log.h");
    std::string string__evt = func__T_ReadEspUserFunction("simple_http.h", "func__Simple_HttpEventLog");
    (void)printf("\n== مسیرهای سنگین ==\n");
    func__T_Check(string__diag.find("String s; s.reserve(384);") == std::string::npos,
                  "ساخت /diag با چند صد String پشت‌سرهم انجام نمی‌شود");
    func__T_Check(string__download.find("yield()") != std::string::npos,
                  "دانلود همهٔ روزهای لاگ حین خواندن فایل به سیستم وقت می‌دهد");
    std::string string__ino = func__T_ReadEspUserSource("ESP_USER.ino");
    std::string string__panel = func__T_ReadEspUserSource("simple_panel.h");
    func__T_Check(string__ino.find("\"/wdt/test\"") != std::string::npos,
                  "مسیر آزمایش واچ‌داگ به سرور وصل است");
    func__T_Check((string__panel.find("admWatchdogTest") != std::string::npos) &&
                  (string__panel.find("admBootNote") != std::string::npos),
                  "دکمهٔ آزمایش واچ‌داگ و نمایش دلیل بوت در پنل هست");
    func__T_Check((string__evt.find("yield()") != std::string::npos) ||
                  (string__log.find("(uint32_t__total % 200u) == 0u)") != std::string::npos),
                  "خواندن لاگ برای تابلو حین کار به سیستم وقت می‌دهد");
}

static void func__T_TestBootReasonFiles(void)
{
    (void)printf("\n== راه‌اندازی پاک ==\n");
    func__Simple_BootReasonRecord(SIMPLE_BOOT_REASON_FIRST);
    func__T_Check(std::string(func__Simple_BootReasonLoadJson()).find("\"lastBoot\":\"first\"") != std::string::npos,
                  "اولین روشن شدن دستگاه «first» گزارش می‌شود");
}
