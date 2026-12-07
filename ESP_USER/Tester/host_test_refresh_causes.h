// Two remaining ways the panel can look "disconnected" right after a refresh.
// Written against ESP_USER v1.121, where both cases below FAIL:
//   A) the telemetry JSON has no worst-case guard: with every counter at its
//      maximum the reply cannot fit its buffer and the panel gets a broken or
//      empty answer, which reads as "no board";
//   B) the ESP tells the board "no client" after only 10 s without a poll, so a
//      slow refresh (or a sleeping phone) can make the board cut ESP power.
// What must become true (the fix this test locks in):
//   - a maximum-size telemetry answer is always complete, parseable JSON that
//     fits the buffer, whatever the counters hold;
//   - a client is still reported for at least 60 s after its last poll, while
//     a genuinely absent client is still reported as absent.

/* ==================== Worst-case JSON ==================== */
static std::string func__T_TelemetryBody(void)
{
    return std::string(CHAR__G__JsonBuffer);
}

static void func__T_TestTelemetryWorstCase(void)
{
    uint8_t uint8_t__index;
    uint16_t uint16_t__ui;
    (void)printf("\n== بدترین حالت پاسخ وضعیت ==\n");
    SIMPLE_WEB_SERVER_T__G__Server.clearRoutes();
    SIMPLE_WEB_SERVER_T__G__Server.on("/t", HTTP_GET, func__Simple_HttpTelemetry);
    BOOL__G__TlmSeen = true;
    UINT32_T__G__LastTlmMs = (uint32_t)millis();
    for (uint8_t__index = 0u; uint8_t__index < SIMPLE_LINK_TLM_FIELD_COUNT; uint8_t__index++)
    {
        UINT32_T__G__TlmField[uint8_t__index] = UINT32_MAX;
    }
    UINT8_T__G__TlmFlags = 0xFFu;
    UINT8_T__G__TlmFlags2 = 0xFFu;
    UINT16_T__G__TlmSeq = 0xFFFFu;
    UINT32_T__G__TlmFrameCount = UINT32_MAX;
    UINT32_T__G__RxCrcError = UINT32_MAX;
    UINT32_T__G__RxVersionMismatch = UINT32_MAX;
    UINT32_T__G__BoardRxFrames = UINT32_MAX;
    UINT32_T__G__HelloAckCount = UINT32_MAX;
    UINT32_T__G__HelloLossCount = UINT32_MAX;
    UINT16_T__G__BoardParamCount = 0xFFFFu;
    UINT8_T__G__BoardFwVersion = 0xFFu;
    UINT8_T__G__BoardProtoVersion = 0xFFu;
    UINT8_T__G__BoardFlags = 0xFFu;
    UINT16_T__G__BoardCrcErrors = 0xFFFFu;
    UINT16_T__G__BoardVerErrors = 0xFFFFu;
    UINT8_T__G__Theme = 0xFFu;
    UINT16_T__G__BoardPeriodMs = 0xFFFFu;
    for (uint16_t__ui = 0u; uint16_t__ui < SIMPLE_PARAM_UI_COUNT; uint16_t__ui++)
    {
        func__Simple_StoreBoardParam(UINT8_T__G__ParamUiIds[uint16_t__ui], UINT32_MAX);
    }
    SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("Cookie", "");
    SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("X-Admin-Token", "");
    SIMPLE_WEB_SERVER_T__G__Server.simClear();
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/t", HTTP_GET);
    {
        std::string string__body = func__T_TelemetryBody();
        size_t size_t__len = string__body.size();
        bool bool__ends = (size_t__len > 2u) && (string__body[size_t__len - 1u] == '}') &&
                          (string__body[size_t__len - 2u] == ']');
        bool bool__tArray = (string__body.find(",\"t\":[") != std::string::npos) &&
                            (string__body.find("],\"pv\":[") != std::string::npos);
        (void)printf("  worst-case /t body = %u bytes (buffer %u)\n",
                     (unsigned)size_t__len, (unsigned)SIMPLE_JSON_BUFFER_SIZE);
        func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus() == 200 && bool__tArray && bool__ends &&
                      (size_t__len < (size_t)SIMPLE_JSON_BUFFER_SIZE),
                      "پاسخ وضعیت در بدترین حالت کامل، بسته‌شده و داخل بافر است");
    }
}

/* ==================== Client hold window ==================== */
static void func__T_TestClientHoldWindow(void)
{
    uint32_t uint32_t__now;
    uint32_t uint32_t__holdMs = (uint32_t)SIMPLE_WIFI_CLIENT_HOLD_MS;
    (void)printf("\n== پنجرهٔ «کاربر وصل است» ==\n");
    func__T_Check(uint32_t__holdMs >= 60000u,
                  "کاربر تا دست‌کم ۶۰ ثانیه پس از آخرین درخواست، متصل حساب می‌شود");
    WiFi.setStationNum(0);
    BOOL__G__BrowserSeen = false;
    uint32_t__now = (uint32_t)millis();
    UINT32_T__G__LastBrowserPollMs = uint32_t__now;
    BOOL__G__BrowserSeen = true;
    func__T_Check(func__Simple_IsWifiClientConnected(uint32_t__now + 30000u),
                  "۳۰ ثانیه بی‌خبری (رفرش کند یا گوشی خواب) کاربر را قطع اعلام نمی‌کند");
    func__T_Check(!func__Simple_IsWifiClientConnected(uint32_t__now + 120000u),
                  "کاربر واقعاً رفته پس از دو دقیقه دیگر «وصل» گزارش نمی‌شود");
    BOOL__G__BrowserSeen = false;
}

/* ==================== Setup header in the real loop ==================== */
static void func__T_TestRealWebServerTicksSerial(void)
{
    /* The one-socket server must not spend a whole refresh without reading the
       board's UART: telemetry staleness is what dims the lamp. */
    std::string string__sketch = func__T_ReadEspUserSource("ESP_USER.ino");
    size_t size_t__loop = string__sketch.find("void loop(void)");
    size_t size_t__handle = string__sketch.find("handleClient()", size_t__loop);
    size_t size_t__drain = string__sketch.find("func__Simple_DrainSerial()", size_t__loop);
    func__T_Check((size_t__loop != std::string::npos) && (size_t__handle != std::string::npos) &&
                  (size_t__drain != std::string::npos) && (size_t__drain < size_t__handle),
                  "حلقه پیش از سرو کردن وب، سریال برد را می‌خواند");
}
