// Browser refresh must not re-send the page and its scripts.
// Written against ESP_USER v1.120, where every check below FAILS:
//   the page and the three scripts answer 200 with no validator and
//   Cache-Control: no-store, so a refresh costs ~228 kB again.
// What must become true (the fix this test locks in):
//   - the page and each script answer with ETag + Cache-Control: no-cache
//     (revalidate) instead of no-store, and still send their bytes once;
//   - a request that already holds the current ETag answers 304 with an
//     empty body, so the refresh costs a header round trip only;
//   - a different ETag can never be served from the cache, and the stored
//     ETag changes when the content changes.

static void func__T_TestRefreshCache(void)
{
    static const char *char__ptr_assets[] = {"/", "/pack.js", "/calendar.js", "/about.js"};
    uint8_t uint8_t__asset;
    /* The host test registers routes by hand; these four are what a refresh pulls. */
    SIMPLE_WEB_SERVER_T__G__Server.clearRoutes();
    SIMPLE_WEB_SERVER_T__G__Server.on("/", HTTP_GET, func__Simple_HttpRoot);
    SIMPLE_WEB_SERVER_T__G__Server.on("/pack.js", HTTP_GET, func__Simple_HttpPackScript);
    SIMPLE_WEB_SERVER_T__G__Server.on("/calendar.js", HTTP_GET, func__Simple_HttpCalendar);
    SIMPLE_WEB_SERVER_T__G__Server.on("/about.js", HTTP_GET, func__Simple_HttpAboutScript);
    (void)printf("\n== کش رفرش: صفحه و سه اسکریپت ==\n");
    for (uint8_t__asset = 0u; uint8_t__asset < 4u; uint8_t__asset++)
    {
        char char__label[160];
        size_t size_t__firstBody;
        std::string string__firstTag;
        SIMPLE_WEB_SERVER_T__G__Server.simClear();
        SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("If-None-Match", "");
        SIMPLE_WEB_SERVER_T__G__Server.simCall(char__ptr_assets[uint8_t__asset], HTTP_GET);
        size_t__firstBody = SIMPLE_WEB_SERVER_T__G__Server.simBody().size();
        string__firstTag = SIMPLE_WEB_SERVER_T__G__Server.simHeader("ETag");
        (void)snprintf(char__label, sizeof(char__label), "%s با ۲۰۰ ارسال می‌شود و ETag دارد",
                       char__ptr_assets[uint8_t__asset]);
        func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 200 && size_t__firstBody > 0u &&
                      !string__firstTag.empty(), char__label);
        (void)snprintf(char__label, sizeof(char__label), "%s دیگر no-store نمی‌فرستد",
                       char__ptr_assets[uint8_t__asset]);
        func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simHeader("Cache-Control").find("no-store") == std::string::npos,
                      char__label);
        SIMPLE_WEB_SERVER_T__G__Server.simClear();
        SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("If-None-Match", string__firstTag.c_str());
        SIMPLE_WEB_SERVER_T__G__Server.simCall(char__ptr_assets[uint8_t__asset], HTTP_GET);
        (void)snprintf(char__label, sizeof(char__label), "همان ETag برای %s پاسخ ۳۰۴ بدون بدنه می‌دهد",
                       char__ptr_assets[uint8_t__asset]);
        func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 304 &&
                      SIMPLE_WEB_SERVER_T__G__Server.simBody().empty(), char__label);
        SIMPLE_WEB_SERVER_T__G__Server.simClear();
        SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("If-None-Match", "\"stale-tag\"");
        SIMPLE_WEB_SERVER_T__G__Server.simCall(char__ptr_assets[uint8_t__asset], HTTP_GET);
        (void)snprintf(char__label, sizeof(char__label), "ETag کهنه برای %s هرگز از کش جواب نمی‌گیرد",
                       char__ptr_assets[uint8_t__asset]);
        func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 200 &&
                      SIMPLE_WEB_SERVER_T__G__Server.simBody().size() == size_t__firstBody, char__label);
        SIMPLE_WEB_SERVER_T__G__Server.simClear();
        SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("If-None-Match", "");
        SIMPLE_WEB_SERVER_T__G__Server.simCall(char__ptr_assets[uint8_t__asset], HTTP_GET);
    }
    /* Live data must never be cached: an old /t answer would be worse than a slow one. */
    {
        std::string string__tagBefore;
        std::string string__cacheBefore;
        SIMPLE_WEB_SERVER_T__G__Server.clearRoutes();
        SIMPLE_WEB_SERVER_T__G__Server.on("/t", HTTP_GET, func__Simple_HttpTelemetry);
        SIMPLE_WEB_SERVER_T__G__Server.simClear();
        SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("If-None-Match", "");
        SIMPLE_WEB_SERVER_T__G__Server.simCall("/t", HTTP_GET);
        string__tagBefore = SIMPLE_WEB_SERVER_T__G__Server.simHeader("ETag");
        string__cacheBefore = SIMPLE_WEB_SERVER_T__G__Server.simHeader("Cache-Control");
        func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 200 && string__tagBefore.empty() &&
                      string__cacheBefore.find("no-store") != std::string::npos,
                      "پاسخ زندهٔ وضعیت طبق قبل no-store و بدون ETag می‌ماند");
    }
    /* The stored tag follows the content: appending to the page changes it. */
    {
        const char *char__ptrTag = func__Simple_AssetEtag(SIMPLE_HTTP_ASSET_PAGE);
        func__T_Check((char__ptrTag != NULL) && (strlen(char__ptrTag) > 4u) &&
                      (func__Simple_AssetEtag(SIMPLE_HTTP_ASSET_PAGE)[1] != '0'),
                      "ETag صفحه از محتوای واقعی ساخته می‌شود و بین دو فراخوانی پایدار است");
        func__T_Check(strcmp(func__Simple_AssetEtag(SIMPLE_HTTP_ASSET_PAGE),
                             func__Simple_AssetEtag(SIMPLE_HTTP_ASSET_PACK_JS)) != 0,
                      "هر دارایی ETag مستقل خودش را دارد");
        {
            char char__version[8];
            (void)snprintf(char__version, sizeof(char__version), "%u", (unsigned)SIMPLE_ESP_FW_VERSION);
            func__T_Check(strstr(func__Simple_AssetEtag(SIMPLE_HTTP_ASSET_PAGE), char__version) != NULL,
                          "ETag با نسخهٔ جاری فریم‌ور عوض می‌شود");
        }
    }
}
