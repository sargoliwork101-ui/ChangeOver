/* Exercise actual work-period persistence and factory-reset integration without a physical board. */
#define main func__T_UnusedSimulatorMain
#include "../Simulator/main.cpp"
#undef main
#include <cassert>
#include <cstdio>
static unsigned checks=0;
static void check(bool ok,const char *why){if(!ok){fprintf(stderr,"FAIL: %s\n",why);abort();}checks++;printf("PASS: %s\n",why);}
static String bytes(){File f=LittleFS.open(SIMPLE_WORK_PERIOD_FILE,"r");String s=f.readString();f.close();return s;}
static int call(const char *path,const String &body="") {SIMPLE_WEB_SERVER_T__G__Server.simCall(path,HTTP_POST,body.c_str());return SIMPLE_WEB_SERVER_T__G__Server.simStatus();}
static String resetBody(uint32_t revision){return String("confirm=START_WORK_PERIOD&revision=")+String((unsigned long)revision);}
static void diag(uint32_t charge,uint32_t uptime,uint32_t reset=3u,unsigned length=23u)
{
    memset(UINT8_T__G__RxPayload,0,sizeof(UINT8_T__G__RxPayload));
    uint32_t fields[]={charge,42u,uptime,reset,1793836800u};
    for(unsigned n=0;n<5;n++)for(unsigned i=0;i<4;i++)UINT8_T__G__RxPayload[1+n*4+i]=(uint8_t)(fields[n]>>(i*8));
    UINT8_T__G__RxType=SIMPLE_MSG_DIAG_DATA;UINT16_T__G__RxLen=length;func__Simple_HandleFrame();
    BOOL__G__TlmSeen=true;UINT32_T__G__LastTlmMs=(uint32_t)millis();
}
static void drain(){uint8_t b;while(Serial.takeEspByte(&b)){};}
int main()
{
    setenv("SIMPLE_SIM_FS","/tmp/changeover_work_period_test_fs",1);setenv("SIMPLE_SIM_PORT","0",1);
    BOOL__G__FsOk=LittleFS.begin();assert(LittleFS.format());setup();
    func__Simple_WorkTick();check(!LittleFS.exists(SIMPLE_WORK_PERIOD_FILE)&&!BOOL__G__WorkActive,"empty boot never uses restored or missing totals as a zero baseline");
    check(call("/work/reset",resetBody(0))==403,"guest cannot start a work period");
    func__Simple_AuthDefaults();check(func__Simple_AuthLogin("admin","admin")==1,"administrator authenticates");
    SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("X-Admin-Token",CHAR__G__SessionToken);
    check(call("/work/reset","revision=0")==400,"explicit confirmation is mandatory");
    check(call("/work/reset",resetBody(0))==409,"no fresh diagnostics means no reset");
    diag(600,1000,3,22);func__Simple_WorkTick();check(!BOOL__G__WorkActive,"short diagnostic chunk cannot seed a baseline");
    diag(600,1000);drain();func__Simple_WorkTick();uint8_t byte;
    check(BOOL__G__WorkActive&&SIMPLE_WORK__G__Period.charge==600&&SIMPLE_WORK__G__Period.uptime==1000,"first live snapshot starts both empty-panel clocks at zero");
    check(!Serial.takeEspByte(&byte)&&UINT32_T__G__TotalChargeSec==600&&UINT32_T__G__UptimeSec==1000,"automatic baseline sends no board command and leaves raw counters intact");
    String first=bytes();func__Simple_WorkTick();check(bytes()==first&&SIMPLE_WORK__G__Period.revision==1,"ordinary loop cannot rebase an existing period");
    diag(610,1100);String status=func__Simple_WorkPublic();check(status.indexOf("\"charge\":10")>=0&&status.indexOf("\"uptime\":100")>=0,"both deltas advance independently from the same saved period");
    func__Simple_WorkLoad();check(!func__Simple_WorkFresh()&&BOOL__G__WorkActive,"reload keeps durable offsets but requires new live counters");
    diag(610,1100);check(func__Simple_WorkPublic()==status,"reload with fresh data retains the same period");
    File sentinel=LittleFS.open("/work-history-sentinel","w");sentinel.print("keep");sentinel.close();
    diag(700,1200);drain();check(call("/work/reset",resetBody(1))==200,"confirmed administrator starts a new durable period");
    check(SIMPLE_WORK__G__Period.charge==700&&SIMPLE_WORK__G__Period.uptime==1200&&SIMPLE_WORK__G__Period.revision==2,"one commit resets both offsets together");
    check(!Serial.takeEspByte(&byte)&&LittleFS.exists("/work-history-sentinel")&&UINT32_T__G__TotalChargeSec==700&&UINT32_T__G__UptimeSec==1200,"manual reset preserves history, raw totals and UART");
    check(call("/work/reset",resetBody(1))==409,"duplicate or delayed request cannot reset a second time");
    String old=bytes();diag(800,1300);SIM_BOOL__G__ShortPrint=true;
    check(call("/work/reset",resetBody(2))==503&&bytes()==old&&SIMPLE_WORK__G__Period.charge==700,"short write preserves both prior offsets and never reports success");SIM_BOOL__G__ShortPrint=false;
    BOOL__G__FsOk=false;check(call("/work/reset",resetBody(2))==503&&bytes()==old,"unavailable flash cannot report a saved period");BOOL__G__FsOk=true;
    UINT32_T__G__WorkDiagMs-=20001;check(call("/work/reset",resetBody(2))==409,"stale diagnostic counters cannot start a period");diag(800,1300);
    UINT32_T__G__LastTlmMs-=SIMPLE_LINK_TIMEOUT_MS+1;check(call("/work/reset",resetBody(2))==409,"disconnected telemetry cannot start a period");diag(800,1300);
    check(call("/evt/file","name=/work_period.txt")==409&&call("/evt/file","name=/work_period.txt.tmp")==409,"generic deletion protects committed and staged period records");
    check(call("/evt/format")==200&&bytes()==old,"ordinary format preserves the period, unlike factory reset");
    diag(699,1400);check(func__Simple_WorkPublic().indexOf("\"valid\":0")>=0,"counter rollback is unknown, not underflow or a fake zero");
    diag(800,1400,4);check(func__Simple_WorkPublic().indexOf("\"valid\":0")>=0,"a different raw-counter epoch cannot reuse old offsets");diag(800,1400);
    SimpleWorkPeriod decoded,max={UINT32_MAX,UINT32_MAX,UINT32_MAX,UINT32_MAX};
    check(func__Simple_WorkDecode(func__Simple_WorkEncode(max),decoded)&&decoded.charge==UINT32_MAX,"record supports the entire uint32 range");
    for(unsigned n=0;n<old.length();n++)check(!func__Simple_WorkDecode(old.substring(0,n),decoded),"truncated record is rejected");
    check(!func__Simple_WorkDecode(old+"x",decoded)&&!func__Simple_WorkDecode("WP1,4294967296,1,1,1,1",decoded),"trailing data and decimal overflow are rejected");
    File corrupt=LittleFS.open(SIMPLE_WORK_PERIOD_FILE,"w");corrupt.print("broken");corrupt.close();func__Simple_WorkLoad();diag(900,1500);func__Simple_WorkTick();
    check(!BOOL__G__WorkActive&&!BOOL__G__WorkAuto&&bytes()=="broken","corrupt committed data is not silently replaced with a zero period");
    check(call("/work/reset",resetBody(0))==200,"explicit confirmed reset can recover a corrupt period");
    check(call("/factory/reset","confirm=ERASE_ESP")==200&&!LittleFS.exists(SIMPLE_WORK_PERIOD_FILE),"factory erase actually removes the old period before reboot");
    BOOL__G__FactoryResetPending=false;BOOL__G__FsOk=true;func__Simple_WorkLoad();func__Simple_WorkTick();
    check(!BOOL__G__WorkActive&&!LittleFS.exists(SIMPLE_WORK_PERIOD_FILE),"factory boot waits for fresh data, not cached pre-reset values");
    diag(1000,2000);func__Simple_WorkTick();check(SIMPLE_WORK__G__Period.charge==1000&&SIMPLE_WORK__G__Period.uptime==2000,"factory boot automatically starts a new zero period for both clocks");
    LittleFS.remove(SIMPLE_WORK_PERIOD_FILE);func__Simple_WorkLoad();diag(1010,2010);SIM_BOOL__G__ShortPrint=true;func__Simple_WorkTick();
    check(!BOOL__G__WorkActive&&BOOL__G__WorkPending,"failed automatic commit stays unknown, with its initial capture retained");
    SIM_BOOL__G__ShortPrint=false;diag(1020,2020);func__Simple_WorkTick();check(!BOOL__G__WorkActive,"automatic write retries are bounded, not every loop");
    UNSIGNED_LONG__G__MillisStart-=30001u;diag(1030,2030);func__Simple_WorkTick();
    check(BOOL__G__WorkActive&&SIMPLE_WORK__G__Period.charge==1010&&SIMPLE_WORK__G__Period.uptime==2010,"retry commits the original captured start, not a moving zero");
    printf("ALL %u WORK PERIOD CHECKS PASSED\n",checks);
}
