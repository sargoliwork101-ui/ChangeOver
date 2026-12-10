/* Verify panel-only factory reset without invoking any board command. */
static void func__T_TestFactoryReset(void)
{
    LittleFS.format();BOOL__G__FsOk=true;BOOL__G__FactoryResetPending=false;
    File sentinel=LittleFS.open("/factory-sentinel","w");sentinel.print("keep");sentinel.close();
    func__Simple_AuthDefaults();func__Simple_AuthLogout();func__T_ClearCookie();
    SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("X-Admin-Token","");
    SIMPLE_WEB_SERVER_T__G__Server.simClear();func__Simple_HttpFactoryReset();
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus()==403 && LittleFS.exists("/factory-sentinel"),"factory reset rejects unsigned callers");
    func__Simple_LoginClear();func__T_Login("admin","admin");
    SIMPLE_WEB_SERVER_T__G__Server.simClear();func__Simple_HttpFactoryReset();
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus()==400 && LittleFS.exists("/factory-sentinel"),"factory reset requires explicit erase confirmation");
    SIMPLE_WEB_SERVER_T__G__Server.on("/test-factory",HTTP_POST,func__Simple_HttpFactoryReset);
    BOOL__T__FormatFail=true;
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/test-factory",HTTP_POST,"confirm=ERASE_ESP");
    BOOL__T__FormatFail=false;
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus()==500 && !BOOL__G__FactoryResetPending && LittleFS.exists("/factory-sentinel"),"failed format is never reported as a successful factory reset");
    BOOL__T__FormatNoErase=true;
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/test-factory",HTTP_POST,"confirm=ERASE_ESP");
    BOOL__T__FormatNoErase=false;
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus()==200 && LittleFS.exists("/factory-sentinel") &&
        SIMPLE_WEB_SERVER_T__G__Server.simBody().find("\"erased\":1")==std::string::npos,
        "a formatter returning success without erasing old files never reports factory erasure");
    func__T_Check(BOOL__G__FactoryResetPending,"unverified erasure still blocks stale RAM writes until restart");
    BOOL__G__FactoryResetPending=false;BOOL__G__FsOk=true;
    func__T_Login("admin","admin");
    for(const char *name:{SIMPLE_USERS_FILE,SIMPLE_WIFI_FILE,SIMPLE_TIME_FILE,SIMPLE_THEME_FILE,SIMPLE_DIAG_FILE,SIMPLE_CHARGE_HISTORY_FILE,SIMPLE_CHARTS_FILE,"/params.json","/evt-20261104.csv","/other-private-file"})
    {File f=LittleFS.open(name,"w");f.print("old-private-value");f.close();}
    uint8_t byte;while(Serial.takeEspByte(&byte)){}
    UINT32_T__G__ChargeCountCh1=123u;UINT32_T__G__ChargeCountCh2=456u;
    BOOL__T__SlowFactoryMount=true;
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/test-factory",HTTP_POST,"confirm=ERASE_ESP");
    BOOL__T__SlowFactoryMount=false;
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus()==200 && !BOOL__G__FactoryRestartArmed && BOOL__G__FactoryResetPending,"verified erase waits for explicit user acknowledgement");
    UNSIGNED_LONG__G__MillisStart-=60000u;
    bool restarted=false;
    try { func__Simple_FactoryResetTick(); } catch (const SimRestartRequest &) { restarted=true; }
    func__T_Check(!restarted,"even a minute without acknowledgement never restarts ESP");
    func__Simple_HttpFactoryStatus();
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus()==200 && SIMPLE_WEB_SERVER_T__G__Server.simBody().find("\"erased\":1")!=std::string::npos,"owner can read verified result after initial response was lost");
    SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("X-Admin-Token","wrong");
    func__Simple_HttpFactoryRestart();
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus()==403 && !BOOL__G__FactoryRestartArmed,"another browser cannot acknowledge restart");
    SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("X-Admin-Token",CHAR__G__FactoryOwnerToken);
    SIMPLE_WEB_SERVER_T__G__Server.on("/test-ack",HTTP_POST,func__Simple_HttpFactoryRestart);
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/test-ack",HTTP_POST,"confirm=wrong");
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus()==400 && !BOOL__G__FactoryRestartArmed,"restart requires explicit confirmation token");
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/test-ack",HTTP_POST,"confirm=RESTART_ESP");
    func__T_Check(BOOL__G__FactoryRestartArmed,"user acknowledgement arms ESP restart");
    UNSIGNED_LONG__G__MillisStart-=1100u;
    try { func__Simple_FactoryResetTick(); } catch (const SimRestartRequest &) { restarted=true; }
    func__T_Check(restarted,"only the acknowledged operation restarts ESP");
    bool empty=true;
    for(const char *name:{SIMPLE_USERS_FILE,SIMPLE_WIFI_FILE,SIMPLE_TIME_FILE,SIMPLE_THEME_FILE,SIMPLE_DIAG_FILE,SIMPLE_CHARGE_HISTORY_FILE,SIMPLE_CHARTS_FILE,"/params.json","/evt-20261104.csv","/other-private-file","/factory-sentinel","/fs-check"})empty=empty && !LittleFS.exists(name);
    func__T_Check(empty && !BOOL__G__FsOk && !func__Simple_IsAdmin(),"factory erase leaves no old data or credentials and revokes the session");
    func__T_Check(!Serial.takeEspByte(&byte) && UINT32_T__G__ChargeCountCh1==123u && UINT32_T__G__ChargeCountCh2==456u,"factory erase sends no UART commands and does not reset board counters");
    BOOL__G__FactoryResetPending=false;BOOL__G__FsOk=true;
    func__Simple_AuthLoad();func__Simple_WifiLoad();func__Simple_ThemeLoad();
    func__T_Check(func__Simple_VerifyUserPass("admin","admin") && strcmp(CHAR__G__WifiSsid,SIMPLE_WIFI_AP_SSID)==0 && strcmp(CHAR__G__WifiPass,SIMPLE_WIFI_AP_PASS)==0 && UINT8_T__G__Theme==0u,"empty panel restores default admin, Wi-Fi and theme");
    SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("X-Admin-Token","");
    func__T_Login("admin","admin");BOOL__T__MountFail=true;
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/test-factory",HTTP_POST,"confirm=ERASE_ESP");BOOL__T__MountFail=false;
    func__T_Check(SIMPLE_WEB_SERVER_T__G__Server.simStatus()==200 && BOOL__G__FactoryResetPending && SIMPLE_WEB_SERVER_T__G__Server.simBody().find("\"erased\":1")==std::string::npos && SIMPLE_WEB_SERVER_T__G__Server.simBody().find("\"waitAck\":1")!=std::string::npos,"erase followed by mount failure reports uncertainty and still blocks old RAM saves");
    BOOL__G__FactoryResetPending=false;BOOL__G__FsOk=true;
}
