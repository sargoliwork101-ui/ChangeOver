/* Run the real sketch setup/loop without a responding simulated board. */
#define main func__T_UnusedSimulatorMain
#include "../Simulator/main.cpp"
#undef main
#include <cassert>
#include <cstdio>
static unsigned func__T_CountOutgoing(uint8_t wanted)
{
    std::vector<uint8_t> bytes;uint8_t byte;
    while(Serial.takeEspByte(&byte))bytes.push_back(byte);
    unsigned count=0u;
    for(size_t pos=0u;pos+8u<=bytes.size();)
    {
        assert(bytes[pos]==SIMPLE_LINK_SOF_BYTE0 && bytes[pos+1u]==SIMPLE_LINK_SOF_BYTE1);
        size_t length=(size_t)bytes[pos+4u]+((size_t)bytes[pos+5u]<<8u);
        assert(pos+8u+length<=bytes.size());
        if(bytes[pos+3u]==wanted)count++;
        assert(bytes[pos+3u]!=SIMPLE_MSG_TIME_SYNC);
        pos+=length+8u;
    }
    return count;
}
int main()
{
    setenv("SIMPLE_SIM_FS","/tmp/changeover_clock_loop_test_fs",1);
    setenv("SIMPLE_SIM_PORT","0",1);
    BOOL__G__FsOk=LittleFS.begin();assert(BOOL__G__FsOk);assert(LittleFS.format());
    func__Simple_TimeLoad();
    assert(BOOL__G__TimeInitial && func__Simple_TimeBootReady());
    assert(func__Simple_NowSec()==SIMPLE_TIME_INITIAL_SEC && INT32_T__G__LogTzSec==12600);
    UNSIGNED_LONG__G__MillisStart-=5000u;
    assert(func__Simple_NowSec()==SIMPLE_TIME_INITIAL_SEC+5u);
    func__Simple_TimeSave();assert(!LittleFS.exists(SIMPLE_TIME_FILE));
    assert(func__Simple_TimeStore());func__Simple_TimeLoad();
    assert(BOOL__G__TimeInitial && func__Simple_TimeBootReady() && !BOOL__G__TimeFromDisk);
    assert(func__Simple_TimeAdoptFromBoard(SIMPLE_TIME_INITIAL_SEC-3600u));
    assert(!BOOL__G__TimeInitial && func__Simple_NowSec()==SIMPLE_TIME_INITIAL_SEC-3600u);
    LittleFS.remove(SIMPLE_TIME_FILE);func__Simple_TimeLoad();assert(BOOL__G__TimeInitial);
    func__Simple_TimeSet(1793836790u,true);assert(!BOOL__G__TimeInitial);
    printf("INITIAL CLOCK PASS: Iran midnight, running seconds, no placeholder save, real board/phone replacement\n");
    const uint32_t base=1793836790u;
    func__Simple_TimeSet(base,true);func__Simple_TimeNoteBoard(100u,true,3u);func__Simple_TimeSave();
    setup();
    assert(!func__Simple_TimeBootReady());
    // Public contact content is compiled separately and never sends board commands.
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/about",HTTP_GET);
    assert(SIMPLE_WEB_SERVER_T__G__Server.simStatus()==200);
    assert(SIMPLE_WEB_SERVER_T__G__Server.simBody()==SIMPLE_ABOUT_JSON);
    assert(SIMPLE_WEB_SERVER_T__G__Server.simHeader("Cache-Control")=="no-store");
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/about.js",HTTP_GET);
    assert(SIMPLE_WEB_SERVER_T__G__Server.simStatus()==200);
    assert(SIMPLE_WEB_SERVER_T__G__Server.simBody()==SIMPLE_ABOUT_FOOTER_JS);
    printf("REAL ABOUT ROUTE PASS: exact separate compiled JSON, public GET, no-store\n");
    unsigned requests=0u;
    for(unsigned seconds=1u;seconds<=40u;seconds++)
    {
        UNSIGNED_LONG__G__MillisStart-=1000u;
        BOOL__G__TlmSeen=true;UINT32_T__G__LastTlmMs=(uint32_t)millis();
        BOOL__G__DiagValid=true; // Stored diagnostics are not a fresh clock confirmation.
        loop();requests+=func__T_CountOutgoing(SIMPLE_MSG_DIAG_REQ);
        assert(!func__Simple_TimeBootReady());
        assert(UINT16_T__G__Chart1D_Count==0u && UINT16_T__G__LogRowsToday==0u);
        if(seconds<40u)assert(!LittleFS.exists(SIMPLE_TIME_GAP_FILE));
    }
    assert(requests>=3u && LittleFS.exists(SIMPLE_TIME_GAP_FILE));
    uint8_t payload[23]={};const uint32_t uptime=260u;
    for(unsigned i=0u;i<4u;i++)payload[9u+i]=(uint8_t)(uptime>>(i*8u));
    payload[13]=3u;
    func__Sim_SendFrame(SIMPLE_MSG_DIAG_DATA,payload,sizeof(payload));
    loop();
    assert(func__Simple_TimeBootReady() && func__Simple_NowSec()==base+160u);
    UNSIGNED_LONG__G__MillisStart-=5000u;loop();
    assert(!LittleFS.exists(SIMPLE_TIME_GAP_FILE));
    char path[SIMPLE_LOG_PATH_MAX];func__SimpleLog_PathOf(path,func__SimpleLog_TodayCode());
    File file=LittleFS.open(path,"r");SimpleLogCodec::State state;unsigned warnings=0u;
    assert(file && SimpleLogCodec::begin(file,state)==1);
    while(SimpleLogCodec::next(file,state))if(state.value[3]==SIMPLE_LOG_NOTE_CLOCK_GAP)warnings++;
    assert(!state.ioError && warnings==1u);
    printf("REAL SETUP/LOOP CLOCK PASS: %u repeated DIAG requests, no stale TIME_SYNC, 40-second durable warning, late UART recovery without browser\n",requests);
    // Exercise the real loop barrier with dirty RAM and queued serial work.
    func__Simple_AuthDefaults();func__Simple_AuthLogout();func__Simple_LoginClear();
    assert(func__Simple_AuthLogin("admin","admin")==1);
    SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("X-Admin-Token",CHAR__G__SessionToken);
    while(Serial.takeEspByte(payload)){}
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/factory/reset",HTTP_POST,"confirm=ERASE_ESP");
    assert(SIMPLE_WEB_SERVER_T__G__Server.simStatus()==200 && BOOL__G__FactoryResetPending);
    BOOL__G__ChartsDirty=true;BOOL__G__DiagDirty=true;BOOL__G__BoardParamsDirty=true;BOOL__G__ChargeHistDirty=true;
    loop();assert(!Serial.takeEspByte(payload));
    assert(!LittleFS.exists(SIMPLE_CHARTS_FILE) && !LittleFS.exists(SIMPLE_USERS_FILE) && !LittleFS.exists(SIMPLE_WIFI_FILE));
    UNSIGNED_LONG__G__MillisStart-=60000u;
    loop();assert(!BOOL__G__FactoryRestartArmed);
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/t",HTTP_GET);
    assert(SIMPLE_WEB_SERVER_T__G__Server.simStatus()==503);
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/factory/status",HTTP_GET);
    assert(SIMPLE_WEB_SERVER_T__G__Server.simStatus()==200);
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/factory/restart",HTTP_POST,"confirm=RESTART_ESP");
    assert(BOOL__G__FactoryRestartArmed);
    UNSIGNED_LONG__G__MillisStart-=1100u;
    bool restarted=false;try{loop();}catch(const SimRestartRequest &){restarted=true;}
    assert(restarted && !Serial.takeEspByte(payload) && !LittleFS.exists(SIMPLE_DIAG_FILE));
    printf("REAL LOOP FACTORY RESET PASS: dirty RAM never re-saved, zero board commands, deferred ESP restart\n");
    return 0;
}
