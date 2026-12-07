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
    (void)printf("\n== دلیل آخرین ریست ==\n");
    SIMPLE_WEB_SERVER_T__G__Server.clearRoutes();
    SIMPLE_WEB_SERVER_T__G__Server.on("/diag", HTTP_GET, func__Simple_HttpDiag);
    /* This boot was a watchdog: /diag must say so straight away. */
    func__Simple_BootReasonRecord(SIMPLE_BOOT_REASON_WATCHDOG);
    {
        std::string string__body = func__T_LastBootBody();
        func__T_Check((SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 200) &&
                      (string__body.find("\"lastBoot\":\"watchdog\"") != std::string::npos),
                      "دلیل همین بوت در پاسخ /diag می‌آید");
        func__T_Check(string__body.find("\"faultCount\":") != std::string::npos,
                      "شمارندهٔ خطاهای ریست هم در /diag هست");
    }
    func__Simple_BootReasonRecord(SIMPLE_BOOT_REASON_POWER_LOSS);
    {
        std::string string__body = func__T_LastBootBody();
        func__T_Check(string__body.find("\"lastBoot\":\"power\"") != std::string::npos,
                      "قطع برق به‌عنوان دلیل بوت، جدا از واچ‌داگ گزارش می‌شود");
    }
    BOOL__G__BootWatchdogHookUsed = true;
    func__T_Check((func__Simple_BootWatchdogSelfTest() == false) &&
                  (BOOL__G__BootWatchdogHookUsed != false),
                  "قلاب آزمایشی واچ‌داگ فقط یک بار در هر بوت فعال می‌شود");
}

static void func__T_TestBootCauseSurvivesManyBoots(void)
{
    uint8_t uint8_t__round;
    (void)printf("\n== دلیل ریست بعد از چند بوت عادی ==\n");
    for (uint8_t__round = 0u; uint8_t__round < 5u; uint8_t__round++)
    {
        /* The chip reports a watchdog: the next /diag must name it. */
        func__Simple_BootReasonBoot(SIMPLE_BOOT_REASON_WATCHDOG);
        {
            std::string string__json(func__Simple_BootReasonLoadJson());
            func__T_Check(string__json.find("\"lastBoot\":\"watchdog\"") != std::string::npos,
                          "بوت با واچ‌داگ: همین بوت درست گزارش می‌شود");
        }
        /* A clean power-on right after must not hide that watchdog. */
        func__Simple_BootReasonBoot(SIMPLE_BOOT_REASON_POWER_LOSS);
        {
            std::string string__json(func__Simple_BootReasonLoadJson());
            func__T_Check((string__json.find("\"lastBoot\":\"power\"") != std::string::npos) &&
                          (string__json.find("\"faultCause\":\"watchdog\"") != std::string::npos),
                          "بوت عادی بعدی، واچ‌داگ قبلی را از گزارش پاک نمی‌کند");
        }
        /* A second clean boot keeps it too. */
        func__Simple_BootReasonBoot(SIMPLE_BOOT_REASON_POWER_LOSS);
        func__T_Check(std::string(func__Simple_BootReasonLoadJson()).find("\"faultCause\":\"watchdog\"") != std::string::npos,
                      "دو بوت عادی پشت‌سرهم خطای ثبت‌شده را از بین نمی‌برد");
        /* A new fault replaces it. */
        func__Simple_BootReasonBoot(SIMPLE_BOOT_REASON_EXCEPTION);
        func__T_Check(std::string(func__Simple_BootReasonLoadJson()).find("\"lastBoot\":\"exception\"") != std::string::npos,
                      "خطای سخت‌افزاری نام خودش را دارد");
        func__Simple_BootReasonBoot(SIMPLE_BOOT_REASON_POWER_LOSS);
        func__T_Check(std::string(func__Simple_BootReasonLoadJson()).find("\"faultCause\":\"exception\"") != std::string::npos,
                      "خطای جدید جای خطای قبلی را در گزارش می‌گیرد");
        /* A plain restart is still reported honestly for that boot. */
        func__Simple_BootReasonBoot(SIMPLE_BOOT_REASON_SOFTWARE);
        func__T_Check(std::string(func__Simple_BootReasonLoadJson()).find("\"lastBoot\":\"software\"") != std::string::npos,
                      "ریست نرم‌افزاری هم نام خودش را دارد");
    }
}

static void func__T_TestBootReasonFiles(void)
{
    (void)printf("\n== راه‌اندازی پاک ==\n");
    func__Simple_BootReasonRecord(SIMPLE_BOOT_REASON_FIRST);
    func__T_Check(std::string(func__Simple_BootReasonLoadJson()).find("\"lastBoot\":\"first\"") != std::string::npos,
                  "اولین روشن شدن دستگاه «first» گزارش می‌شود");
}

static void func__T_TestHeavyPathsAreBounded(void)
{
    std::string string__http = func__T_ReadEspUserSource("simple_http.h");
    std::string string__diag = func__T_ReadEspUserFunction("simple_http.h", "func__Simple_HttpDiag");
    std::string string__download = func__T_ReadEspUserFunction("simple_http.h", "func__Simple_HttpDownloadAllDays");
    std::string string__log = func__T_ReadEspUserSource("simple_log.h");
    std::string string__ino = func__T_ReadEspUserSource("ESP_USER.ino");
    std::string string__panel = func__T_ReadEspUserSource("simple_panel.h");
    (void)printf("\n== مسیرهای سنگین ==\n");
    func__T_Check(string__diag.find("String s; s.reserve(384);") == std::string::npos,
                  "ساخت /diag با چند صد String پشت‌سرهم انجام نمی‌شود");
    func__T_Check(string__diag.find("char char__buf[768]") == std::string::npos,
                  "بافر /diag روی استک ۴ کیلوبایتی نمی‌نشیند");
    func__T_Check(string__download.find("yield()") != std::string::npos,
                  "دانلود همهٔ روزهای لاگ حین خواندن فایل به سیستم وقت می‌دهد");
    func__T_Check(string__log.find("(uint32_t__total % 200u) == 0u)") != std::string::npos,
                  "خواندن لاگ برای تابلو حین کار به سیستم وقت می‌دهد");
    func__T_Check(string__ino.find("\"/wdt/test\"") != std::string::npos,
                  "مسیر آزمایش واچ‌داگ به سرور وصل است");
    func__T_Check((string__panel.find("admWatchdogTest") != std::string::npos) &&
                  (string__panel.find("admBootNote") != std::string::npos),
                  "دکمهٔ آزمایش واچ‌داگ و نمایش دلیل بوت در پنل هست");
}
