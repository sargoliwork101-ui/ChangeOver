// Exercise the production radio policy; STM32 remains the only battery-cutoff authority.
#define main func__T_OriginalHostMain
#include "host_test_latch.cpp"
#undef main
static unsigned wifiChecks = 0u;
static unsigned wifiFailures = 0u;
static void expectWifi(bool ok, const char *message)
{
    ++wifiChecks;
    if (!ok) { ++wifiFailures; printf("FAIL: %s\n", message); }
}
static void station(int n) { WiFi.setStationNum(n); }
static void prepareRadio(void)
{
    BOOL__G__TlmSeen = true;
    UINT8_T__G__TlmFlags = 0x05u;
    UINT32_T__G__TlmField[15] = 22000u;
    BOOL__G__BrowserSeen = false;
    BOOL__G__WifiBatteryIdleTracking = false;
    BOOL__G__WifiLastReportedConnected = false;
    UINT32_T__G__WifiStationSinceMs = 0u;
    func__Simple_StoreBoardParam(143u, 1800000u);
    func__Simple_StoreBoardParam(144u, 60000u);
    func__Simple_StoreBoardParam(145u, 120000u);
    func__Simple_StartSoftAp();
    station(1);
}
int main()
{
    // No percent latch in the ESP, including configurable cutoff and recovery fields.
    for (unsigned cutoff : {0u, 20u, 60u, 100u})
    {
        prepareRadio();
        func__Simple_StoreBoardParam(146u, cutoff);
        func__Simple_StoreBoardParam(50u, 60u);
        func__Simple_StoreBoardParam(150u, 20000u);
        for (unsigned mv : {22000u, 22760u, 24200u, 26000u, 0u})
        {
            UINT32_T__G__TlmField[15] = mv;
            func__Simple_WifiPowerSaveTick(1000u);
            expectWifi(WiFi.isApActive(), "powered chip must not impose a second percent cutoff");
        }
    }
    prepareRadio(); station(0);
    UINT8_T__G__TlmFlags = 0x25u;
    for (unsigned now : {1000u, 1801000u, 1921000u, 1981000u})
    {
        func__Simple_WifiPowerSaveTick(now);
        expectWifi(WiFi.isApActive(), "manual mode stays online past every idle-cycle boundary");
        expectWifi(BOOL__G__WifiHighPower, "manual mode keeps usable TX power");
    }
    // Exiting manual restarts ordinary idle timing, not an old expired cycle.
    UINT8_T__G__TlmFlags = 0x05u;
    func__Simple_WifiPowerSaveTick(1982000u);
    expectWifi(WiFi.isApActive(), "manual exit starts a new idle window");
    expectWifi(!BOOL__G__WifiHighPower, "unattended battery operation uses low TX");
    func__Simple_WifiPowerSaveTick(3782000u);
    expectWifi(!WiFi.isApActive(), "ordinary idle OFF phase is preserved");
    UINT8_T__G__TlmFlags = 0x25u;
    func__Simple_WifiPowerSaveTick(3782100u);
    expectWifi(WiFi.isApActive(), "manual activation wakes a radio in an idle OFF phase");
    UINT8_T__G__TlmFlags = 0x07u;
    func__Simple_WifiPowerSaveTick(3782200u);
    expectWifi(WiFi.isApActive() && BOOL__G__WifiHighPower, "input return keeps AP high power");
    prepareRadio(); station(0);
    func__Simple_WifiPowerSaveTick(1000u);
    func__Simple_WifiPowerSaveTick(1801000u);
    expectWifi(!WiFi.isApActive(), "no-client battery idle still turns radio off");
    func__Simple_WifiPowerSaveTick(1921000u);
    expectWifi(WiFi.isApActive(), "normal ON phase and DNS restart still work");
    expectWifi(BOOL__G__DnsRunning, "radio wake starts DNS");
    // No telemetry at boot retains access, without claiming physical battery recovery.
    prepareRadio(); station(0); BOOL__G__TlmSeen = false;
    UINT8_T__G__TlmFlags = 0u;
    func__Simple_WifiPowerSaveTick(2000u);
    expectWifi(WiFi.isApActive(), "startup without telemetry remains accessible");
    // The manual bit must travel through the real CRC parser, not only direct flag setup.
    prepareRadio(); station(0);
    func__Simple_WifiPowerSaveTick(1000u);
    func__Simple_WifiPowerSaveTick(1801000u);
    expectWifi(!WiFi.isApActive(), "wire test starts in idle OFF phase");
    uint8_t payload[SIMPLE_LINK_TLM_SIZE] = {};
    payload[2] = 0x25u;
    func__T_InjectFrame(SIMPLE_MSG_TLM_LIVE, payload, sizeof(payload));
    func__Simple_WifiPowerSaveTick(1801100u);
    expectWifi(WiFi.isApActive() && BOOL__G__WifiHighPower, "received manual telemetry wakes the radio");
    payload[2] = 0x05u;
    func__T_InjectFrame(SIMPLE_MSG_TLM_LIVE, payload, sizeof(payload));
    func__Simple_WifiPowerSaveTick(1801200u);
    expectWifi(WiFi.isApActive() && !BOOL__G__WifiHighPower, "received manual exit restores idle low TX");
    printf("WIFI AUTHORITY: %u checks, %u failures\n", wifiChecks, wifiFailures);
    return wifiFailures ? 1 : 0;
}
