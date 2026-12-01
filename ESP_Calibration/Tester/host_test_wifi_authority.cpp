// Exercise the production radio policy; STM32 remains the only battery-cutoff authority.
#define main func__T_OriginalHostMain
#include "host_test_esp_link.cpp"
#undef main
static unsigned wifiChecks = 0u;
static unsigned wifiFailures = 0u;
static void expectWifi(bool ok, const char *message)
{
    ++wifiChecks;
    if (!ok) { ++wifiFailures; printf("FAIL: %s\n", message); }
}
static void station(int n) { WiFi.stationNum = n; }
static void prepareRadio(void)
{
    BOOL__G__TlmSeen = true;
    UINT8_T__G__TlmFlags = 0x05u;
    UINT32_T__G__TlmField[15] = 22000u;
    BOOL__G__BrowserSeen = false;
    BOOL__G__WifiBatteryIdleTracking = false;
    BOOL__G__WifiLastReportedConnected = false;
    UINT32_T__G__WifiStationSinceMs = 0u;
    BOOL__G__ParamKnown[143u] = true; UINT32_T__G__ParamApplied[143u] = 1800000u;
    BOOL__G__ParamKnown[144u] = true; UINT32_T__G__ParamApplied[144u] = 60000u;
    BOOL__G__ParamKnown[145u] = true; UINT32_T__G__ParamApplied[145u] = 120000u;
    func__Esp_StartSoftAp();
    station(1);
}
int main()
{
    // No percent latch in the ESP, including configurable cutoff and recovery fields.
    for (unsigned cutoff : {0u, 20u, 60u, 100u})
    {
        prepareRadio();
        BOOL__G__ParamKnown[146u] = true; UINT32_T__G__ParamApplied[146u] = cutoff;
        BOOL__G__ParamKnown[50u] = true; UINT32_T__G__ParamApplied[50u] = 60u;
        BOOL__G__ParamKnown[150u] = true; UINT32_T__G__ParamApplied[150u] = 20000u;
        for (unsigned mv : {22000u, 22760u, 24200u, 26000u, 0u})
        {
            UINT32_T__G__TlmField[15] = mv;
            func__Esp_WifiPowerSaveTick(1000u);
            expectWifi(WiFi.apActive, "powered chip must not impose a second percent cutoff");
        }
    }
    prepareRadio(); station(0);
    UINT8_T__G__TlmFlags = 0x25u;
    for (unsigned now : {1000u, 1801000u, 1921000u, 1981000u})
    {
        func__Esp_WifiPowerSaveTick(now);
        expectWifi(WiFi.apActive, "manual mode stays online past every idle-cycle boundary");
        expectWifi(BOOL__G__WifiHighPower, "manual mode keeps usable TX power");
    }
    // Exiting manual restarts ordinary idle timing, not an old expired cycle.
    UINT8_T__G__TlmFlags = 0x05u;
    func__Esp_WifiPowerSaveTick(1982000u);
    expectWifi(WiFi.apActive, "manual exit starts a new idle window");
    expectWifi(!BOOL__G__WifiHighPower, "unattended battery operation uses low TX");
    func__Esp_WifiPowerSaveTick(3782000u);
    expectWifi(!WiFi.apActive, "ordinary idle OFF phase is preserved");
    UINT8_T__G__TlmFlags = 0x25u;
    func__Esp_WifiPowerSaveTick(3782100u);
    expectWifi(WiFi.apActive, "manual activation wakes a radio in an idle OFF phase");
    UINT8_T__G__TlmFlags = 0x07u;
    func__Esp_WifiPowerSaveTick(3782200u);
    expectWifi(WiFi.apActive && BOOL__G__WifiHighPower, "input return keeps AP high power");
    prepareRadio(); station(0);
    func__Esp_WifiPowerSaveTick(1000u);
    func__Esp_WifiPowerSaveTick(1801000u);
    expectWifi(!WiFi.apActive, "no-client battery idle still turns radio off");
    func__Esp_WifiPowerSaveTick(1921000u);
    expectWifi(WiFi.apActive, "normal ON phase and DNS restart still work");
    expectWifi(BOOL__G__DnsRunning, "radio wake starts DNS");
    // No telemetry at boot retains access, without claiming physical battery recovery.
    prepareRadio(); station(0); BOOL__G__TlmSeen = false;
    UINT8_T__G__TlmFlags = 0u;
    func__Esp_WifiPowerSaveTick(2000u);
    expectWifi(WiFi.apActive, "startup without telemetry remains accessible");
    // The manual bit must travel through the real CRC parser, not only direct flag setup.
    prepareRadio(); station(0);
    func__Esp_WifiPowerSaveTick(1000u);
    func__Esp_WifiPowerSaveTick(1801000u);
    expectWifi(!WiFi.apActive, "wire test starts in idle OFF phase");
    std::vector<uint8_t> payload(ESP_LINK_TLM_SIZE, 0u);
    payload[2] = 0x25u;
    feed(build_frame(ESP_MSG_TLM_LIVE, payload));
    func__Esp_WifiPowerSaveTick(1801100u);
    expectWifi(WiFi.apActive && BOOL__G__WifiHighPower, "received manual telemetry wakes the radio");
    payload[2] = 0x05u;
    feed(build_frame(ESP_MSG_TLM_LIVE, payload));
    func__Esp_WifiPowerSaveTick(1801200u);
    expectWifi(WiFi.apActive && !BOOL__G__WifiHighPower, "received manual exit restores idle low TX");
    printf("WIFI AUTHORITY: %u checks, %u failures\n", wifiChecks, wifiFailures);
    return wifiFailures ? 1 : 0;
}
