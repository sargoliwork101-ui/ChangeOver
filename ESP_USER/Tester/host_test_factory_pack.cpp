/* Assert out-of-box pack statistics after erasure while real board counters remain nonzero. */
#define main func__T_UnusedSimulatorMain
#include "../Simulator/main.cpp"
#undef main
#include <cassert>
#include <cstdio>
static unsigned checks=0;
static void check(bool ok,const char *why){if(!ok){fprintf(stderr,"FACTORY PACK FAIL: %s\n",why);abort();}checks++;printf("PASS: %s\n",why);}
static String bytes(const char *path){File f=LittleFS.open(path,"r");String text=f.readString();f.close();return text;}
static void diag(uint32_t upper,uint32_t lower,unsigned length=39)
{
    memset(UINT8_T__G__RxPayload,0,sizeof(UINT8_T__G__RxPayload));
    const uint32_t fields[]={600u,42u,1000u,3u,1793836800u};
    for(unsigned n=0;n<5;n++)for(unsigned i=0;i<4;i++)UINT8_T__G__RxPayload[1+n*4+i]=(uint8_t)(fields[n]>>(8*i));
    for(unsigned i=0;i<4;i++){UINT8_T__G__RxPayload[23+i]=(uint8_t)(upper>>(8*i));UINT8_T__G__RxPayload[27+i]=(uint8_t)(lower>>(8*i));}
    UINT8_T__G__RxType=SIMPLE_MSG_DIAG_DATA;UINT16_T__G__RxLen=length;func__Simple_HandleFrame();
    BOOL__G__TlmSeen=true;UINT32_T__G__LastTlmMs=(uint32_t)millis();
}
static void login(){func__Simple_AuthDefaults();func__Simple_AuthLogout();check(func__Simple_AuthLogin("admin","admin")==1,"factory administrator authenticates");SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("X-Admin-Token",CHAR__G__SessionToken);}
int main()
{
    setenv("SIMPLE_SIM_FS","/tmp/changeover_factory_pack_fs",1);setenv("SIMPLE_SIM_PORT","0",1);
    BOOL__G__FsOk=LittleFS.begin();assert(LittleFS.format());setup();diag(270,330);func__Simple_WorkTick();login();
    SimplePackReview old={347u,200u,250u,1793836700u,4u};check(func__Simple_PackSave(old),"seed nondefault limit and prior replacement");
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/factory/reset",HTTP_POST,"confirm=ERASE_ESP");
    check(SIMPLE_WEB_SERVER_T__G__Server.simStatus()==200&&!LittleFS.exists(SIMPLE_WORK_PERIOD_FILE)&&!LittleFS.exists(SIMPLE_PACK_REVIEW_FILE),"factory reset really removes both old baseline files");
    BOOL__G__FactoryResetPending=false;BOOL__G__FsOk=true;BOOL__G__PackCountersSeen=false;BOOL__G__TlmSeen=false;
    func__Simple_WorkLoad();func__Simple_PackLoad();
    check(func__Simple_PackPublic().indexOf("\"valid\":0")>=0,"cached board totals cannot pretend to be factory-zero work");
    diag(270,330);func__Simple_WorkTick();
    const String status=func__Simple_PackPublic();
    check(status.indexOf("\"valid\":1")>=0&&status.indexOf("\"count\":0")>=0&&status.indexOf("\"progress\":0")>=0,"nonzero real board counters produce zero factory pack work");
    check(SIMPLE_PACK__G__Review.limit==300&&SIMPLE_PACK__G__Review.replacedAt==0&&UINT32_T__G__ChargeCountCh1==270&&UINT32_T__G__ChargeCountCh2==330,"factory defaults do not invent a battery replacement or alter board counters");
    const String origin=bytes(SIMPLE_WORK_PERIOD_FILE);
    check(func__Simple_WorkPublic().indexOf("\"upper\":0")>=0&&func__Simple_WorkPublic().indexOf("\"lower\":0")>=0,"both displayed per-battery counts start at zero");
    diag(272,331);func__Simple_WorkTick();
    check(func__Simple_PackPublic().indexOf("\"count\":2")>=0&&func__Simple_WorkPublic().indexOf("\"lower\":1")>=0,"new pack work grows from the durable factory origin");
    func__Simple_WorkLoad();func__Simple_PackLoad();
    check(!func__Simple_OriginValid(),"reboot requires real new counters before displaying saved deltas");
    diag(272,331);func__Simple_WorkTick();
    check(bytes(SIMPLE_WORK_PERIOD_FILE)==origin&&func__Simple_PackPublic().indexOf("\"count\":2")>=0,"reboot never zeros or resurrects lifetime pack work");
    login();SIMPLE_WEB_SERVER_T__G__Server.simCall("/work/reset",HTTP_POST,(String("confirm=START_WORK_PERIOD&revision=")+String((unsigned long)SIMPLE_WORK__G__Period.revision)).c_str());
    check(SIMPLE_WEB_SERVER_T__G__Server.simStatus()==200&&SIMPLE_WORK__G__Period.packUpper==270&&SIMPLE_WORK__G__Period.packLower==330&&func__Simple_PackPublic().indexOf("\"count\":2")>=0,"manual clock reset keeps the independent pack origin");
    const String manual=bytes(SIMPLE_WORK_PERIOD_FILE);
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/evt/format",HTTP_POST,"");
    check(SIMPLE_WEB_SERVER_T__G__Server.simStatus()==200&&bytes(SIMPLE_WORK_PERIOD_FILE)==manual,"ordinary format preserves the factory pack origin");
    diag(269,331);check(!func__Simple_OriginValid(),"counter rollback cannot underflow into fake usage");
    diag(272,331,23);check(!func__Simple_OriginValid(),"short diagnostics cannot publish cached battery counts");
    diag(272,331);UINT32_T__G__PackCountersMs-=20001u;check(!func__Simple_OriginValid(),"stale extended diagnostics cannot publish pack work");
    // Simulate erased boot with only short diagnostics, then delayed extended counts.
    assert(LittleFS.format());BOOL__G__FsOk=true;func__Simple_WorkLoad();func__Simple_PackLoad();
    diag(400,500,23);func__Simple_WorkTick();
    check(BOOL__G__WorkActive&&!SIMPLE_WORK__G__Period.packReady&&!func__Simple_OriginValid(),"short real diagnostics can initialize clocks but not invent a pack origin");
    diag(400,500);func__Simple_WorkTick();
    check(SIMPLE_WORK__G__Period.packReady&&func__Simple_PackPublic().indexOf("\"count\":0")>=0,"later extended diagnostics commit the missing pack origin once");
    // First snapshot is retained through write failures and newer board counters.
    assert(LittleFS.format());BOOL__G__FsOk=true;func__Simple_WorkLoad();func__Simple_PackLoad();diag(600,700);
    SIM_BOOL__G__ShortPrint=true;func__Simple_WorkTick();SIM_BOOL__G__ShortPrint=false;
    check(!BOOL__G__WorkActive&&BOOL__G__WorkPending&&!func__Simple_OriginValid(),"failed initialization never publishes an uncommitted zero");
    diag(603,702);UINT32_T__G__WorkRetryMs=(uint32_t)millis()-30001u;func__Simple_WorkTick();
    check(SIMPLE_WORK__G__Period.packUpper==600&&SIMPLE_WORK__G__Period.packLower==700&&func__Simple_PackPublic().indexOf("\"count\":3")>=0,"retry retains first real snapshot rather than losing intervening usage");
    const String durable=bytes(SIMPLE_WORK_PERIOD_FILE);
    for(size_t i=0;i<durable.length();i++){SimpleWorkPeriod out;check(!func__Simple_WorkDecode(String(std::string(durable.c_str(),i)),out),"truncated combined origin is rejected");}
    File bad=LittleFS.open(SIMPLE_WORK_PERIOD_FILE,"w");bad.print("WP2,broken");bad.close();func__Simple_WorkLoad();diag(603,702);func__Simple_WorkTick();
    check(!BOOL__G__WorkActive&&!func__Simple_OriginValid()&&bytes(SIMPLE_WORK_PERIOD_FILE)=="WP2,broken","corrupt committed origin stays unknown rather than silently re-zeroing");
    // Legacy WP1 remains readable and upgrades without moving its clock offsets.
    String legacy="WP1,100,200,3,7,";uint16_t crc=0xFFFFu;for(size_t i=0;i<legacy.length();i++)crc=func__Simple_Crc16(crc,(uint8_t)legacy[(unsigned)i]);legacy+=String((unsigned long)crc);
    check(func__Simple_StorageWrite(SIMPLE_WORK_PERIOD_FILE,legacy),"seed a valid legacy work-period record");
    func__Simple_WorkLoad();diag(603,702);func__Simple_WorkTick();
    check(SIMPLE_WORK__G__Period.charge==100&&SIMPLE_WORK__G__Period.uptime==200&&SIMPLE_WORK__G__Period.packReady&&SIMPLE_WORK__G__Period.revision==8,"legacy migration preserves clock offsets and adds real per-channel origin");
    check(UINT32_T__G__ChargeCountCh1==603&&UINT32_T__G__ChargeCountCh2==702,"all factory-origin operations leave board lifetime counts unchanged");
    printf("ALL %u FACTORY PACK CHECKS PASSED\n",checks);
}
