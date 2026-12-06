/* Exercise production admission, missing-data reconnection, snapshot, UART and simulator counts. */
#define main func__T_UnusedSimulatorMain
#include "../Simulator/main.cpp"
#undef main
#include <cassert>
#include <cstdio>
#include <filesystem>
static unsigned checks = 0u;
static void check(bool ok, const char *message)
{
    if (!ok) { fprintf(stderr, "FAIL: %s\n", message); abort(); }
    checks++; printf("PASS: %s\n", message);
}
static void frame(uint32_t first, uint32_t second, unsigned elapsed = 1000u)
{
    UNSIGNED_LONG__G__MillisStart -= elapsed;
    UINT32_T__G__TlmField[6] = first; UINT32_T__G__TlmField[13] = second;
    func__Simple_ChargeOnFrame();
}
static void run(uint32_t first, uint32_t second, unsigned seconds)
{
    for (unsigned i=0;i<seconds;i++) frame(first,second);
}
static void clean()
{
    func__Simple_ChargeHistoryClear(false); BOOL__G__TimeFromDisk=false;
    INT32_T__G__LogTzSec=0; INT64_T__G__ChargeTimeOffsetSec=0;
    UINT32_T__G__TimeUserFixCount=0u; UINT32_T__G__TimeUserFixLastSec=0u;
    UINT8_T__G__TimeUserFixDateCount=0u; UINT8_T__G__TimeUserFixDateNext=0u;
    memset(UINT32_T__G__TimeUserFixDates,0,sizeof(UINT32_T__G__TimeUserFixDates));
    BOOL__G__TimeUserFixDirty=false;
    func__Simple_TimeSet(1793836800u,true);
}
static simple_charge_event_t event(uint8_t channel)
{
    for(unsigned i=0;i<UINT8_T__G__ChargeHistoryCount;i++)
        if(SIMPLE_CHARGE_EVENT_T__G__ChargeHistory[i].channel==channel) return SIMPLE_CHARGE_EVENT_T__G__ChargeHistory[i];
    fprintf(stderr,"missing channel %u\n",channel);abort();
}
// A successful atomic replacement must use a different inode while the old file exists.
static uint64_t historyIdentity()
{
    struct stat info{};
    return stat(func__Sim_FsPath(SIMPLE_CHARGE_HISTORY_FILE).c_str(),&info)==0?(uint64_t)info.st_ino:0u;
}
static void savedLoop()
{
    BOOL__G__DiagValid=false;BOOL__G__TimePushed=true;BOOL__G__WifiRebootPending=false;
    BOOL__G__TlmSeen=true;UINT32_T__G__LastTlmMs=(uint32_t)millis();
    UINT8_T__G__TlmFlags|=2u;UINT32_T__G__TlmField[14]=24000u;
    loop();
}
static void testSaveCadence()
{
    clean();assert(func__Simple_ChargeHistoryClear(true));
    frame(0,0);frame(1,0);run(1,0,601);func__Simple_ChargeHistorySave();savedLoop();
    uint64_t identity=historyIdentity();unsigned writes=0;
    for(unsigned seconds=1;seconds<=360;seconds++){
        frame(1,0);savedLoop();uint64_t next=historyIdentity();
        if(next!=identity){writes++;identity=next;}
        check(writes==seconds/120u,"real loop checkpoints charge history only once per two minutes, not every thirty seconds");
    }
    check(writes==3u,"six observed charging minutes commit three checkpoints instead of twelve");
    frame(3,0);check(historyIdentity()==identity,"terminal UART observation never writes flash from inside the parser");
    savedLoop();check(historyIdentity()!=identity&&!BOOL__G__ChargeHistDirty,"completion commits in the next loop without waiting for the two-minute checkpoint");
    func__Simple_ChargeHistoryLoad();check(event(1).status==1,"immediate completion survives snapshot reload");
    for(uint32_t terminal:{0u,6u,7u,8u,9u}){
        clean();assert(func__Simple_ChargeHistoryClear(true));frame(0,0);frame(1,0);run(1,0,601);
        func__Simple_ChargeHistorySave();identity=historyIdentity();frame(terminal,0);savedLoop();
        check(historyIdentity()!=identity&&!BOOL__G__ChargeHistDirty,"each qualified partial ending is also committed immediately");
        func__Simple_ChargeHistoryLoad();check(event(1).status==2,"partial ending persists with the correct outcome");
    }
    clean();assert(func__Simple_ChargeHistoryClear(true));identity=historyIdentity();
    frame(0,0);frame(1,0);frame(3,0);savedLoop();
    check(historyIdentity()!=identity&&!BOOL__G__ChargeHistDirty,"genuine completion before ten minutes is committed immediately too");
    clean();assert(func__Simple_ChargeHistoryClear(true));identity=historyIdentity();frame(0,0);
    for(unsigned i=0;i<500;i++){frame(1,0);savedLoop();}
    frame(6,0);savedLoop();
    check(historyIdentity()==identity&&!UINT8_T__G__ChargeHistoryCount,"brief unqualified attempts never write charge history, even across multiple checkpoints");
    clean();assert(func__Simple_ChargeHistoryClear(true));frame(0,0);frame(1,1);run(1,1,601);
    func__Simple_ChargeHistorySave();identity=historyIdentity();frame(3,6);savedLoop();
    check(historyIdentity()!=identity&&!BOOL__G__ChargeHistDirty&&event(1).status==1&&event(2).status==2,"simultaneous channel endings share one committed snapshot");
    identity=historyIdentity();
    for(unsigned i=0;i<240;i++){frame(3,6);savedLoop();check(historyIdentity()==identity,"repeated terminal telemetry and clean periodic ticks never rewrite unchanged history");}
    clean();assert(func__Simple_ChargeHistoryClear(true));frame(0,0);frame(1,0);run(1,0,601);
    func__Simple_ChargeHistorySave();identity=historyIdentity();
    SIM_BOOL__G__RefuseWrites=true;frame(3,0);savedLoop();SIM_BOOL__G__RefuseWrites=false;
    check(historyIdentity()==identity&&BOOL__G__ChargeHistDirty,"failed immediate save preserves committed bytes and pending ending");
    for(unsigned i=0;i<29;i++){UNSIGNED_LONG__G__MillisStart-=1000u;savedLoop();}
    check(historyIdentity()==identity&&BOOL__G__ChargeHistDirty,"failed immediate save is not retried every loop and does not consume its pending ending");
    UNSIGNED_LONG__G__MillisStart-=1001u;savedLoop();
    check(historyIdentity()!=identity&&!BOOL__G__ChargeHistDirty,"failed immediate ending retries after thirty seconds without waiting two minutes");
    func__Simple_ChargeHistoryLoad();check(event(1).status==1,"retried final result survives reload");
}
static String historyBytes()
{
    File file=LittleFS.open(SIMPLE_CHARGE_HISTORY_FILE,"r");return file.readString();
}
static void testRebootRecovery()
{
    for(uint32_t state:{1u,2u,4u,5u,10u,3u,0u,6u,7u,8u,9u,99u}){
        clean();frame(0,0);frame(1,2);run(1,2,601);func__Simple_ChargeHistorySave();
        const auto first=event(1),second=event(2);String committed=historyBytes();
        func__Simple_ChargeHistoryLoad();
        SIMPLE_WEB_SERVER_T__G__Server.simCall("/diag",HTTP_GET);
        check(SIMPLE_WEB_SERVER_T__G__Server.simBody().find("\"status\":\"charging\"")==std::string::npos,"boot never presents the saved open row as freshly observed charging");
        check(event(1).durationSec==first.durationSec&&event(2).durationSec==second.durationSec,"boot preserves the last saved observed durations instead of erasing them");
        BOOL__G__TimeFromDisk=true;BOOL__G__TimeBoardSeen=false;
        frame(3,6,3600000u);func__Simple_ChargeTick();func__Simple_ChargeHistorySaveTick((uint32_t)millis());
        check(historyBytes()==committed&&!BOOL__G__ChargeHistDirty,"unconfirmed boot clock and telemetry cannot resolve or rewrite the saved candidates");
        func__Simple_ChargeHistoryLoad();
        check(event(1).durationSec==first.durationSec,"another reboot before clock confirmation retains the recoverable snapshot");
        BOOL__G__TimeFromDisk=false;frame(state,6,3600000u);
        bool active=state==1u||state==2u||state==4u||state==5u||state==10u;
        uint8_t expected=active?3u:state==3u?1u:state<=9u?2u:0u;
        check(UINT8_T__G__ChargeHistoryCount==2&&event(1).startSec==first.startSec&&event(1).status==expected,"fresh post-boot state resolves the original row without a duplicate or fabricated start");
        check(event(1).durationSec==(expected?first.durationSec:0u)&&event(2).durationSec==second.durationSec&&event(2).status==2,"neither channel adds the two unseen hours; each resolves its own state");
        frame(state,6);check(UINT8_T__G__ChargeHistoryCount==2,"repeated boot outcome cannot manufacture a second session");
        if(active){
            check(event(1).durationSec==first.durationSec+(state<=2u?1u:0u),"only fresh pumping after recovery advances the saved duration; pauses do not");
            frame(3,6);
        }
        savedLoop();func__Simple_ChargeHistoryLoad();
        check(event(1).status==(active?1u:expected)&&event(2).status==2,"resolved boot outcomes are committed immediately and survive another reload");
    }
    clean();frame(1,0);run(1,0,601);func__Simple_ChargeHistorySave();func__Simple_ChargeHistoryLoad();
    frame(1,0,3600000u);frame(3,0);
    check(UINT8_T__G__ChargeHistoryCount==1&&!event(1).startSec&&!event(1).durationSec&&event(1).status==1,"recovery does not invent a start or full duration if the original start was never seen");
    clean();frame(0,0);frame(1,0);run(1,0,601);func__Simple_ChargeHistorySave();func__Simple_ChargeHistoryLoad();
    func__Simple_ChargeGap();frame(1,0);frame(3,0);
    check(UINT8_T__G__ChargeHistoryCount==2&&event(1).status==0,"confirmed board reset still seals the old row instead of resuming it");
    clean();frame(0,0);frame(1,0);run(1,0,601);func__Simple_ChargeHistorySave();func__Simple_ChargeHistoryLoad();
    func__Simple_TimeSet(1793836800u,true);frame(1,0);frame(3,0);
    check(UINT8_T__G__ChargeHistoryCount==2&&event(1).status==0,"a boot clock earlier than the saved observation cannot resume a future-dated session");
    clean();frame(0,0);frame(1,0);run(1,0,601);func__Simple_ChargeHistorySave();func__Simple_ChargeHistoryLoad();
    check(func__Simple_ChargeHistoryClear(true),"explicit clear discards boot recovery candidates durably");
    frame(3,0);check(!UINT8_T__G__ChargeHistoryCount,"a cleared candidate cannot reappear when fresh FLOAT arrives");
    clean();frame(0,0);frame(1,0);run(1,0,601);func__Simple_ChargeHistorySave();func__Simple_ChargeHistoryLoad();
    uint8_t payload[SIMPLE_LINK_TLM_SIZE]={};func__Sim_PutU32(&payload[4+6*4],2);
    func__Sim_SendFrame(SIMPLE_MSG_TLM_LIVE,payload,sizeof(payload));func__Simple_DrainSerial();
    check(UINT8_T__G__ChargeHistoryCount==1&&event(1).status==3&&event(1).durationSec>=601u,"real CRC-framed post-boot UART resumes the saved session");
    func__Sim_PutU32(&payload[4+6*4],3);func__Sim_SendFrame(SIMPLE_MSG_TLM_LIVE,payload,sizeof(payload));func__Simple_DrainSerial();savedLoop();
    func__Simple_ChargeHistoryLoad();check(UINT8_T__G__ChargeHistoryCount==1&&event(1).status==1,"real UART resolves and durably saves the boot candidate as complete");
    for(unsigned scenario=0;scenario<3;scenario++){
        clean();BOOL__G__TimePairValid=false;BOOL__G__TimeBoardLive=false;BOOL__G__TimeBoardResetKnown=false;
        func__Simple_TimeNoteBoard(10000u,true,42u);
        frame(0,0);frame(1,0);run(1,0,601);
        func__Simple_TimeNoteBoard(10602u,true,42u);func__Simple_TimeSave();func__Simple_ChargeHistorySave();
        const auto saved=event(1);String disk=historyBytes();
        if(scenario==0){setenv("SIMPLE_SIM_PORT","0",1);setup();}
        else {func__Simple_TimeLoad();func__Simple_ChargeHistoryLoad();}
        memset(payload,0,sizeof(payload));func__Sim_PutU32(&payload[4+6*4],2u);
        func__Sim_SendFrame(SIMPLE_MSG_TLM_LIVE,payload,sizeof(payload));func__Simple_DrainSerial();
        check(event(1).durationSec==saved.durationSec&&historyBytes()==disk&&!func__Simple_TimeBootReady(),"real boot ignores UART session reconciliation until the saved clock is confirmed");
        uint8_t diag[23]={};func__Sim_PutU32(&diag[9],scenario==2?100u:14202u);func__Sim_PutU32(&diag[13],scenario==1?43u:42u);
        func__Sim_SendFrame(SIMPLE_MSG_DIAG_DATA,diag,sizeof(diag));func__Simple_DrainSerial();
        if(scenario==0){
            check(func__Simple_TimeBootReady(),"matching live board identity confirms the boot clock without a browser");
            func__Sim_SendFrame(SIMPLE_MSG_TLM_LIVE,payload,sizeof(payload));func__Simple_DrainSerial();
            check(UINT8_T__G__ChargeHistoryCount==1&&event(1).startSec==saved.startSec&&event(1).durationSec==saved.durationSec&&event(1).status==3,"real setup, clock reload and fresh UART resume one original row without an unseen hour");
        }else check(event(1).status==0&&!event(1).durationSec,"first post-boot diagnostic detects reset identity changes or uptime rollback before recovery");
    }
    clean();frame(0,0);frame(1,0);run(1,0,601);func__Simple_ChargeHistorySave();func__Simple_ChargeHistoryLoad();
    String committed=historyBytes();SIM_BOOL__G__RefuseWrites=true;frame(3,0);savedLoop();SIM_BOOL__G__RefuseWrites=false;
    check(historyBytes()==committed&&BOOL__G__ChargeHistDirty&&event(1).status==1,"failed recovery-result commit retains both the previous snapshot and the resolved result in RAM");
    UNSIGNED_LONG__G__MillisStart-=30001u;savedLoop();func__Simple_ChargeHistoryLoad();
    check(event(1).status==1&&!BOOL__G__ChargeHistDirty,"recovery outcome retries durably through the existing bounded failure schedule");
}
static void testDefaultClockRebase()
{
    clean();
    frame(0,0);frame(1,0);run(1,0,601);
    const uint32_t rawStart=event(1).startSec;
    const uint32_t rawEnd=event(1).timestamp;
    check(func__Simple_TimeStore(),"the provisional panel/default clock is saved with history");
    func__Simple_TimeLoad();
    const uint32_t defaultNow=func__Simple_NowSec();
    const uint32_t internalBefore=func__Simple_TimeInternalNowSec();
    check(defaultNow>=SIMPLE_TIME_VALID_MIN&&!func__Simple_TimeBootReady(),
          "a saved default clock is usable as the provisional record time basis");
    BOOL__G__TimeValid=false;
    check(func__Simple_TimeInternalNowSec()==internalBefore,
          "losing public-clock trust does not stop the charge history basis");
    const uint32_t userNow=defaultNow+86400u;
    check(func__Simple_TimeSetFromUser(userNow),"first user connection rebases the provisional clock");
    const int64_t offset=INT64_T__G__ChargeTimeOffsetSec;
    check(offset==(int64_t)userNow-(int64_t)internalBefore,"the user-minus-default difference is retained");
    check(func__Simple_TimeInternalNowSec()==internalBefore,
          "user synchronization does not move the continuous internal clock");
    check(func__Simple_ChargeDisplaySec(rawStart)==(uint32_t)((int64_t)rawStart+offset)&&
          func__Simple_ChargeDisplaySec(rawEnd)==(uint32_t)((int64_t)rawEnd+offset),
          "records made on the default clock move to user dates");
}
static void testUserClockRebase()
{
    clean();
    frame(0,0);frame(1,0);run(1,0,601);
    const uint32_t rawStart=event(1).startSec;
    const uint32_t rawEnd=event(1).timestamp;
    const uint32_t userNow=func__Simple_NowSec()+7200u;
    check(func__Simple_TimeSetFromUser(userNow),"a real browser-clock difference is counted as a history correction");
    check(func__Simple_NowSec()==userNow,"browser time becomes the visible panel clock");
    check(func__Simple_ChargeDisplaySec(rawStart)==rawStart+7200u&&
          func__Simple_ChargeDisplaySec(rawEnd)==rawEnd+7200u,
          "retained charge start and end both follow the user clock without rewriting raw history");
    check(UINT32_T__G__TimeUserFixCount==1u&&UINT32_T__G__TimeUserFixLastSec==userNow,
          "the correction count and user-time date are retained");
    check(UINT8_T__G__TimeUserFixDateCount==1u&&UINT32_T__G__TimeUserFixDates[0]==userNow,
          "the exact correction date enters the bounded update history");
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/diag",HTTP_GET);
    std::string body=SIMPLE_WEB_SERVER_T__G__Server.simBody();
    check(body.find("\"clockFix\":{\"count\":1,\"last\":"+std::to_string(userNow)+
                   ",\"dates\":["+std::to_string(userNow)+"]}")!=std::string::npos,
          "diagnostic JSON exposes the correction count and dates");
    check(body.find("\"ts\":"+std::to_string(rawEnd+7200u))!=std::string::npos,
          "public charge history is emitted on the user clock");
    UNSIGNED_LONG__G__MillisStart-=60000u;
    check(!func__Simple_TimeSetFromUser(userNow+60u),"an equal-rate browser refresh is not a new correction");
    check(func__Simple_ChargeDisplaySec(rawStart)==rawStart+7200u&&UINT32_T__G__TimeUserFixCount==1u,
          "repeated user sync never shifts the same history twice");
    check(func__Simple_TimeSetFromUser(userNow+3600u),"a later real clock change is another history correction");
    check(UINT32_T__G__TimeUserFixCount==2u&&UINT32_T__G__TimeUserFixLastSec==userNow+3600u&&
          UINT8_T__G__TimeUserFixDateCount==2u&&UINT32_T__G__TimeUserFixDates[0]==userNow&&
          UINT32_T__G__TimeUserFixDates[1]==userNow+3600u,
          "every real correction keeps its own date in order");
    check(func__Simple_TimeStore(),"user offset and correction metadata use the atomic clock file");
    const int64_t savedOffset=INT64_T__G__ChargeTimeOffsetSec;
    INT64_T__G__ChargeTimeOffsetSec=0;UINT32_T__G__TimeUserFixCount=0u;UINT32_T__G__TimeUserFixLastSec=0u;
    UINT8_T__G__TimeUserFixDateCount=0u;UINT8_T__G__TimeUserFixDateNext=0u;
    memset(UINT32_T__G__TimeUserFixDates,0,sizeof(UINT32_T__G__TimeUserFixDates));
    func__Simple_TimeLoad();
    check(INT64_T__G__ChargeTimeOffsetSec==savedOffset&&UINT32_T__G__TimeUserFixCount==2u&&
          UINT32_T__G__TimeUserFixLastSec==userNow+3600u&&
          UINT8_T__G__TimeUserFixDateCount==2u&&UINT32_T__G__TimeUserFixDates[0]==userNow&&
          UINT32_T__G__TimeUserFixDates[1]==userNow+3600u,
          "clock reload preserves the user offset, count, and correction dates");
    check(func__Simple_ChargeDisplaySec(rawEnd)==rawEnd+savedOffset,"reloaded history keeps the corrected user dates");
    clean();frame(0,0);frame(1,0);run(1,0,601);
    const uint32_t liveStart=event(1).startSec;
    const uint32_t liveUser=func__Simple_NowSec()+3600u;
    check(func__Simple_TimeSetFromUser(liveUser),"a correction during charging is recorded");
    frame(1,0);run(1,0,5);frame(3,0);
    check(UINT8_T__G__ChargeHistoryCount==1u&&event(1).status==1u&&event(1).startSec==liveStart,
          "user clock correction does not break the live charge observation");
    check(func__Simple_ChargeDisplaySec(event(1).startSec)==liveStart+3600u,
          "the live session start is shown on the user clock after completion");
    clean();frame(0,0);frame(1,0);run(1,0,601);
    const uint32_t recoveredStart=event(1).startSec;
    const uint32_t recoveredEnd=event(1).timestamp;
    const uint32_t recoveredUser=func__Simple_NowSec()+3600u;
    check(func__Simple_TimeSetFromUser(recoveredUser),"recovery setup applies a real user correction");
    func__Simple_TimeNoteBoard(1000u,true,42u);
    const uint32_t recoveredBase=func__Simple_NowSec();
    func__Simple_TimeNoteBoard(8200u,true,42u);
    check(func__Simple_NowSec()==recoveredBase+7200u,"board uptime recovers ESP-off time before browser comparison");
    check(!func__Simple_TimeSetFromUser(func__Simple_NowSec()),"recovered off-time is not counted as user clock error");
    check(INT64_T__G__ChargeTimeOffsetSec==3600 &&
          func__Simple_ChargeDisplaySec(recoveredStart)==recoveredStart+3600u &&
          func__Simple_ChargeDisplaySec(recoveredEnd)==recoveredEnd+3600u,
          "power-cycle recovery advances both clocks without shifting corrected charge dates");
    check(UINT32_T__G__TimeUserFixCount==1u&&UINT8_T__G__TimeUserFixDateCount==1u,
          "off-time recovery does not create a fake clock-update record");
    clean();
    const uint32_t pruneUser=func__Simple_NowSec()+7200u;
    check(func__Simple_TimeSetFromUser(pruneUser),"retention test correction is applied");
    const int64_t cutoff=((int64_t)pruneUser/86400-29)*86400;
    const int64_t offset=INT64_T__G__ChargeTimeOffsetSec;
    UINT8_T__G__ChargeHistoryCount=2u;
    SIMPLE_CHARGE_EVENT_T__G__ChargeHistory[0]={(uint32_t)(cutoff-1-offset),1u,0u,0u,1u};
    SIMPLE_CHARGE_EVENT_T__G__ChargeHistory[1]={(uint32_t)(cutoff-offset),2u,0u,0u,1u};
    func__Simple_HttpAdoptUserTime(pruneUser);
    check(UINT8_T__G__ChargeHistoryCount==1u&&event(2).timestamp==(uint32_t)(cutoff-offset),
          "connection-time retention uses corrected user dates and removes only expired rows");
    func__Simple_ChargeHistoryLoad();
    check(UINT8_T__G__ChargeHistoryCount==1u&&event(2).timestamp==(uint32_t)(cutoff-offset),
          "the retention deletion is committed on the user connection");
}
static void testClockFixRing()
{
    clean();
    const uint32_t base=func__Simple_NowSec();
    std::string expected;
    for (uint8_t uint8_t__i=1u; uint8_t__i<=20u; uint8_t__i++)
        check(func__Simple_TimeSetFromUser(base+(uint32_t)uint8_t__i*3600u),
              "each real clock correction is counted");
    check(UINT32_T__G__TimeUserFixCount==20u&&UINT8_T__G__TimeUserFixDateCount==16u&&
          UINT8_T__G__TimeUserFixDateNext==4u,
          "the date ring keeps sixteen entries while the lifetime count stays exact");
    check(func__Simple_TimeStore(),"full correction date ring fits the atomic clock file");
    func__Simple_TimeLoad();
    check(UINT32_T__G__TimeUserFixCount==20u&&UINT8_T__G__TimeUserFixDateCount==16u&&
          UINT8_T__G__TimeUserFixDateNext==4u,
          "the bounded correction history survives power-cycle reload");
    for (uint8_t uint8_t__i=5u; uint8_t__i<=20u; uint8_t__i++)
    {
        if (!expected.empty()) expected += ",";
        expected += std::to_string(base+(uint32_t)uint8_t__i*3600u);
    }
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/diag",HTTP_GET);
    check(SIMPLE_WEB_SERVER_T__G__Server.simBody().find("\"dates\":["+expected+"]")!=std::string::npos,
          "diagnostic output emits correction dates oldest to newest");
}
int main()
{
    char root[]="/tmp/changeover-charge-sessions-XXXXXX";assert(mkdtemp(root));
    setenv("SIMPLE_SIM_FS",root,1);setenv("SIMPLE_SIM_PORT","0",1);setup();clean();
    frame(0,0);frame(1,2);const uint32_t firstStart=func__Simple_NowSec();
    check(!UINT8_T__G__ChargeHistoryCount,"brief starts stay outside calendar history");
    run(1,2,599);check(!UINT8_T__G__ChargeHistoryCount,"599 seconds cannot admit either channel");
    run(2,1,2);check(UINT8_T__G__ChargeHistoryCount==2u,"both channels qualify only after over ten observed minutes");
    check(event(1).startSec==firstStart&&event(2).startSec==firstStart,"admitted sessions retain the original start, not minute ten");
    check(event(1).durationSec>=601&&event(1).durationSec<=602,"admission includes all prior observed charging time");
    frame(3,6);check(event(1).status==1&&event(2).status==2,"qualified sessions retain complete and partial outcomes");
    frame(3,6);frame(3,6);check(UINT8_T__G__ChargeHistoryCount==2,"repeated terminal frames never duplicate history");
    clean();frame(0,0);
    for(unsigned i=0;i<5;i++){frame(1,1);run(1,1,3);frame(0,7);}
    check(!UINT8_T__G__ChargeHistoryCount,"five short attempts create no fake partial or unknown history");
    frame(1,0);frame(3,0);check(UINT8_T__G__ChargeHistoryCount==1&&event(1).status==1,"a real early FLOAT completion is retained before ten minutes");
    check(event(1).startSec!=0,"early completion retains its observed start");
    clean();frame(0,0);frame(1,0);frame(4,0);
    UINT64_T__G__ChargeElapsedMs[0]=600000u;
    frame(4,0);check(!UINT8_T__G__ChargeHistoryCount,"exactly ten pumping minutes is still tentative");
    UINT64_T__G__ChargeElapsedMs[0]++;
    frame(4,0);check(UINT8_T__G__ChargeHistoryCount==1,"one millisecond over ten minutes admits the paused candidate");
    for(uint32_t state:{0u,6u,7u,8u,9u,99u}){
        clean();frame(0,0);frame(1,0);run(1,0,601);frame(state,0);
        check(event(1).status==(state<=9u?2u:0u),"qualified off/input-wait/fault/removal/manual/invalid exits retain their correct outcome");
    }
    clean();frame(0,0);frame(1,0);run(1,0,500);frame(1,1);run(1,1,102);
    check(UINT8_T__G__ChargeHistoryCount==1&&event(1).status==3,"one channel qualifying cannot promote the other channel's short attempt");
    frame(6,6);check(UINT8_T__G__ChargeHistoryCount==1&&event(1).status==2,"independent terminal exits retain only the qualified partial session");
    clean();frame(0,0);frame(1,0);run(1,0,500);run(10,0,200);run(5,0,100);run(4,0,20);
    check(!UINT8_T__G__ChargeHistoryCount,"thermal/retry/bringup pauses do not qualify a pending session");
    run(2,0,102);check(UINT8_T__G__ChargeHistoryCount==1,"resumed real charging qualifies the same candidate");
    check(event(1).durationSec>=601&&event(1).durationSec<=604,"pause time is excluded from recorded duration");
    frame(3,0);check(event(1).status==1,"pauses preserve a later valid completion");
    clean();frame(0,0);frame(1,0);run(1,0,599);
    UNSIGNED_LONG__G__MillisStart-=90000u;func__Simple_ChargeTick();
    check(!UINT8_T__G__ChargeHistoryCount,"ninety seconds without telemetry do not admit a candidate");
    frame(1,0,0);check(!UINT8_T__G__ChargeHistoryCount,"returning data does not count the missing ninety seconds");
    run(1,0,2);check(UINT8_T__G__ChargeHistoryCount==1,"short link loss resumes the same pending candidate");
    check(event(1).durationSec>=601&&event(1).durationSec<=602,"duration excludes the entire unobserved gap");
    uint32_t originalStart=event(1).startSec,observed=event(1).durationSec;
    UNSIGNED_LONG__G__MillisStart-=119000u;func__Simple_ChargeTick();
    check(event(1).status==3,"short telemetry loss leaves the qualified session open");
    frame(2,0,0);check(UINT8_T__G__ChargeHistoryCount==1&&event(1).startSec==originalStart,"same channel resumes without a fake new start");
    check(event(1).durationSec==observed,"unobserved time is never included in charging duration");
    const uint32_t last=event(1).timestamp;
    func__Simple_ChargeHistorySave();
    for(unsigned i=0;i<240;i++){
        UNSIGNED_LONG__G__MillisStart-=60000u;func__Simple_ChargeTick();
    }
    check(event(1).status==3&&event(1).timestamp==last,"four-hour telemetry loss leaves the original session awaiting fresh state, not finished unknown");
    check(event(1).durationSec==observed&&!BOOL__G__ChargeHistDirty,"watchdog neither counts missing time nor dirties history with a fake ending");
    frame(2,0);
    check(UINT8_T__G__ChargeHistoryCount==1&&event(1).startSec==originalStart&&event(1).status==3,"returning ABSORB after hours continues the same qualified session");
    check(event(1).durationSec==observed,"the whole four-hour outage is excluded from duration");
    run(2,0,601);
    check(UINT8_T__G__ChargeHistoryCount==1&&event(1).startSec==originalStart,"over ten further pumping minutes after reconnect still cannot add a duplicate session");
    frame(3,0);frame(3,0);
    check(UINT8_T__G__ChargeHistoryCount==1&&event(1).status==1,"completion after reconnect updates the original row exactly once");
    clean();frame(0,0);frame(1,0);run(1,0,500);frame(1,0,3600000u);
    check(!UINT8_T__G__ChargeHistoryCount&&BOOL__G__ChargePending[0],"an hour-long missing interval does not qualify or discard a short candidate");
    run(1,0,102);check(UINT8_T__G__ChargeHistoryCount==1,"only fresh pumping after reconnection can finish the ten-minute qualification");
    check(event(1).durationSec>=602u&&event(1).durationSec<605u,"pending observed time survives disconnection without adding the missing hour");
    for(uint32_t state:{0u,3u,6u,7u,8u,9u}){
        clean();frame(0,0);frame(1,0);run(1,0,601);
        uint32_t start=event(1).startSec,duration=event(1).durationSec;
        frame(state,0,3600000u);frame(state,0);
        check(UINT8_T__G__ChargeHistoryCount==1&&event(1).startSec==start&&event(1).status==(state==3u?1u:2u),"first terminal frame after a long outage resolves the same session as complete or partial");
        check(event(1).durationSec==duration,"terminal reconnect frame never charges the unobserved hour");
    }
    for(uint32_t state:{4u,5u,10u}){
        clean();frame(0,0);frame(1,0);run(1,0,601);uint32_t duration=event(1).durationSec;
        frame(state,0,3600000u);run(state,0,30);frame(2,0);frame(3,0);
        check(UINT8_T__G__ChargeHistoryCount==1&&event(1).status==1&&event(1).durationSec<=duration+2u,"returning in bringup/retry/thermal pause preserves one session and excludes paused and missing time");
    }
    clean();frame(0,0);frame(1,0);run(1,0,3);frame(3,0,3600000u);
    check(UINT8_T__G__ChargeHistoryCount==1&&event(1).status==1&&event(1).durationSec<5u,"observed early completion after an hour reconnect is retained without inventing duration");
    clean();frame(0,0);frame(1,0);run(1,0,3);frame(6,0,3600000u);
    check(!UINT8_T__G__ChargeHistoryCount&&!BOOL__G__ChargePending[0],"an observed partial exit still discards a brief unqualified attempt after reconnect");
    clean();frame(0,0);frame(1,2);run(1,2,601);frame(3,6,3600000u);
    check(UINT8_T__G__ChargeHistoryCount==2&&event(1).status==1&&event(2).status==2,"both channel outcomes resolve independently from the same returning frame");
    clean();frame(0,0);frame(1,0);run(1,0,500);
    check(!BOOL__G__ChargeHistDirty,"pending observation never dirties persistent history");
    func__Simple_ChargeHistorySave();func__Simple_ChargeHistoryLoad();
    check(!UINT8_T__G__ChargeHistoryCount&&!BOOL__G__ChargePending[0],"periodic save and reboot never persist a sub-threshold candidate");
    frame(1,0);run(1,0,102);check(!UINT8_T__G__ChargeHistoryCount,"reboot discards tentative elapsed time");
    clean();frame(1,0);run(2,0,601);
    check(UINT8_T__G__ChargeHistoryCount==1&&event(1).startSec==0&&event(1).durationSec==0,"mid-charge boot can qualify but never invents original start or full duration");
    frame(3,0);check(event(1).status==1,"unknown original start does not discard a true completion");
    clean();frame(0,0);frame(1,0);run(1,0,601);func__Simple_TimeSet(1793846800u,true);frame(1,0);
    check(UINT8_T__G__ChargeHistoryCount==1&&event(1).status==0,"clock jump immediately seals a qualified observation rather than merging dates");
    clean();frame(0,0);frame(1,0);run(1,0,500);func__Simple_TimeSet(1793846800u,true);frame(1,0);run(1,0,102);
    check(!UINT8_T__G__ChargeHistoryCount,"clock jump discards an unqualified candidate without leaking its elapsed time");
    clean();frame(0,0);frame(1,0);run(1,0,601);func__Simple_TimeSet(1793836800u,true);frame(1,0);
    check(UINT8_T__G__ChargeHistoryCount==1&&event(1).status==0,"backward clock correction is also a hard observation break");
    clean();BOOL__G__TimeValid=false;frame(1,0);run(1,0,610);
    check(!UINT8_T__G__ChargeHistoryCount,"unknown clock cannot create dated records");
    func__Simple_TimeSet(1793836800u,true);frame(1,0);frame(3,0);
    check(event(1).startSec==0,"clock recovery does not invent the missing start");
    // A charge edge observed while the clock is still untrusted must survive
    // clock acquisition; only panel-observed time is used to date its start.
    for (unsigned clockMode=0; clockMode<2u; clockMode++) {
        clean();
        func__Simple_TimeSet(1793836800u,true);
        const uint32_t base=func__Simple_NowSec();
        if (clockMode==0u) BOOL__G__TimeValid=false;
        else { BOOL__G__TimeFromDisk=true; BOOL__G__TimeBoardSeen=false; }
        frame(0,0);                 // observed idle edge
        frame(1,0);                 // observed charging edge without a trusted clock
        const uint32_t expectedStart=base+2u;
        run(1,0,30);
        check(!UINT8_T__G__ChargeHistoryCount,"clock acquisition never publishes a pre-clock charge record early");
        func__Simple_TimeSet(base+32u,true);
        frame(1,0);                 // first frame after the clock becomes trusted
        run(1,0,580);
        check(UINT8_T__G__ChargeHistoryCount==1&&event(1).startSec==expectedStart,
              "charge start observed before clock sync is recovered from monotonic age, not zero or a hard-gap reset");
        frame(3,0);
        check(event(1).status==1&&event(1).startSec==expectedStart&&event(1).durationSec>=600u&&event(1).durationSec<620u,
              "the recovered start survives completion with observed duration and no invented interval");
        func__Simple_ChargeHistorySave(); func__Simple_ChargeHistoryLoad();
        check(event(1).startSec==expectedStart,"the recovered start is persisted in the real history snapshot");
    }
    clean();frame(0,0);frame(1,0);run(1,0,601);frame(3,0);frame(0,1);run(0,1,601);
    func__Simple_ChargeHistorySave();check(!BOOL__G__ChargeHistDirty,"qualified snapshot persists normally");
    const uint32_t savedStart=event(1).startSec;
    func__Simple_ChargeHistoryLoad();
    check(UINT8_T__G__ChargeHistoryCount==2&&event(1).startSec==savedStart&&event(1).status==1,"completed history survives reload unchanged");
    check(event(2).durationSec>=601u&&!BOOL__G__ChargeHistDirty,"persisted open record awaits fresh state without erasing saved observation");
    frame(3,3);
    File f=LittleFS.open(SIMPLE_CHARGE_HISTORY_FILE,"r");String before=f.readString();f.close();
    SIM_BOOL__G__RefuseWrites=true;func__Simple_ChargeHistorySave();SIM_BOOL__G__RefuseWrites=false;
    File again=LittleFS.open(SIMPLE_CHARGE_HISTORY_FILE,"r");String after=again.readString();again.close();
    check(after==before&&BOOL__G__ChargeHistDirty,"failed snapshot retains committed history and retry state");
    func__Simple_ChargeHistorySave();check(!BOOL__G__ChargeHistDirty,"snapshot retries after storage recovers");
    func__Simple_ChargeHistoryClear(true);func__Simple_ChargeHistoryLoad();check(!UINT8_T__G__ChargeHistoryCount,"explicit clear remains durable");
    frame(1,0);frame(3,0);check(event(1).startSec==0,"clear during charging cannot invent a start");
    const char *bad[]={"{\"v\":2,\"hist\":[[1793836800,1,60,1793836740,1]","{\"v\":2,\"hist\":[[1793836800,3,60,0,1]]}","{\"v\":2,\"hist\":[[42949672960,1,60,0,1]]}","{\"v\":2,\"hist\":[[1793836800,1,60,1793836900,1]]}","{\"v\":2,\"hist\":[[1793836800,1,60,0,1],]}","{\"count\":1,\"hist\":[{\"ts\":1793836800,\"ch\":1}]}"};
    const char *duplicate="{\"v\":2,\"hist\":[[1793836800,1,60,1793836740,3],[1793836801,1,60,1793836740,3]]}";
    {File file=LittleFS.open(SIMPLE_CHARGE_HISTORY_FILE,"w");file.print(duplicate);file.close();func__Simple_ChargeHistoryLoad();}
    check(!UINT8_T__G__ChargeHistoryCount,"duplicate open channel slots cannot create ambiguous boot recovery");
    for(const char *text:bad){File f=LittleFS.open(SIMPLE_CHARGE_HISTORY_FILE,"w");f.print(text);f.close();func__Simple_ChargeHistoryLoad();check(!UINT8_T__G__ChargeHistoryCount,"malformed/obsolete snapshots cannot manufacture history");}
    clean();frame(0,1);run(0,1,601);
    for(unsigned i=0;i<25;i++){frame(1,1,100);frame(3,1,100);}
    check(UINT8_T__G__ChargeHistoryCount==20&&func__Simple_ChargeFind(1)>=0,"eviction preserves the other qualified live channel");
    check(SIMPLE_CHARGE_EVENT_T__G__ChargeHistory[1].timestamp<=SIMPLE_CHARGE_EVENT_T__G__ChargeHistory[UINT8_T__G__ChargeHistoryCount-1].timestamp,"capacity eviction retains the newest finished observations in order");
    clean();uint32_t now=func__Simple_NowSec();INT32_T__G__LogTzSec=12600;
    int64_t cutoff=(((int64_t)now+12600)/86400-29)*86400-12600;
    UINT8_T__G__ChargeHistoryCount=2;SIMPLE_CHARGE_EVENT_T__G__ChargeHistory[0]={(uint32_t)cutoff-1u,1,0,0,1};SIMPLE_CHARGE_EVENT_T__G__ChargeHistory[1]={(uint32_t)cutoff,2,0,0,1};
    BOOL__G__TimeFromDisk=true;BOOL__G__TimeBoardSeen=false;func__Simple_ChargePrune(now);check(UINT8_T__G__ChargeHistoryCount==2,"unconfirmed clock cannot prune history");
    BOOL__G__TimeFromDisk=false;func__Simple_ChargePrune(now);check(UINT8_T__G__ChargeHistoryCount==1&&event(2).timestamp==(uint32_t)cutoff,"local thirty-day boundary is unchanged");
    clean();UINT32_T__G__ChargeCountCh1=9;frame(0,0);frame(1,0);frame(3,0);check(UINT32_T__G__ChargeCountCh1==9,"ESP observer never changes main-board completion counts");
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/diag",HTTP_GET);std::string body=SIMPLE_WEB_SERVER_T__G__Server.simBody();
    check(body.find("\"status\":\"complete\"")!=std::string::npos&&body.find("\"start\":")!=std::string::npos,"diagnostic JSON retains existing session schema");
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/calendar.js",HTTP_GET);check(SIMPLE_WEB_SERVER_T__G__Server.simBody()==SIMPLE_CHARGE_CALENDAR_JS,"shared calendar asset is unchanged");
    clean();uint8_t payload[SIMPLE_LINK_TLM_SIZE]={};func__Sim_SendFrame(SIMPLE_MSG_TLM_LIVE,payload,sizeof(payload));func__Simple_DrainSerial();
    func__Sim_PutU32(&payload[4+6*4],1);func__Sim_SendFrame(SIMPLE_MSG_TLM_LIVE,payload,sizeof(payload));func__Simple_DrainSerial();
    check(!UINT8_T__G__ChargeHistoryCount,"real CRC-framed UART start remains pending");
    func__Sim_PutU32(&payload[4+6*4],3);func__Sim_SendFrame(SIMPLE_MSG_TLM_LIVE,payload,sizeof(payload));func__Simple_DrainSerial();
    check(UINT8_T__G__ChargeHistoryCount==1&&event(1).status==1,"real UART early completion is retained once");
    clean();func__Sim_PutU32(&payload[4+6*4],0);func__Sim_SendFrame(SIMPLE_MSG_TLM_LIVE,payload,sizeof(payload));func__Simple_DrainSerial();
    func__Sim_PutU32(&payload[4+6*4],1);func__Sim_SendFrame(SIMPLE_MSG_TLM_LIVE,payload,sizeof(payload));func__Simple_DrainSerial();
    run(1,0,601);uint32_t uartStart=event(1).startSec,uartDuration=event(1).durationSec;
    UNSIGNED_LONG__G__MillisStart-=3600000u;func__Simple_ChargeTick();
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/diag",HTTP_GET);
    check(SIMPLE_WEB_SERVER_T__G__Server.simBody().find("\"status\":\"charging\"")!=std::string::npos,"HTTP history has no fabricated terminal outcome while UART is missing");
    func__Sim_PutU32(&payload[4+6*4],2);func__Sim_SendFrame(SIMPLE_MSG_TLM_LIVE,payload,sizeof(payload));func__Simple_DrainSerial();
    check(UINT8_T__G__ChargeHistoryCount==1&&event(1).startSec==uartStart&&event(1).durationSec==uartDuration,"real CRC-framed returning UART state resumes the same session without adding the missing hour");
    func__Sim_PutU32(&payload[4+6*4],3);func__Sim_SendFrame(SIMPLE_MSG_TLM_LIVE,payload,sizeof(payload));func__Simple_DrainSerial();
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/diag",HTTP_GET);
    check(UINT8_T__G__ChargeHistoryCount==1&&SIMPLE_WEB_SERVER_T__G__Server.simBody().find("\"status\":\"complete\"")!=std::string::npos,"UART completion after reconnection updates the same public HTTP history row");
    clean();uint8_t diag[39]={};diag[0]=0;func__Sim_PutU32(&diag[13],4);func__Sim_PutU32(&diag[23],10);
    func__Sim_SendFrame(SIMPLE_MSG_DIAG_DATA,diag,sizeof(diag));func__Simple_DrainSerial();func__Sim_PutU32(&diag[23],11);func__Sim_SendFrame(SIMPLE_MSG_DIAG_DATA,diag,sizeof(diag));func__Simple_DrainSerial();
    check(!UINT8_T__G__ChargeHistoryCount&&UINT32_T__G__ChargeCountCh1==11,"counter increases alone cannot fabricate dated completions");
    func__Simple_TimeSet(1793836800u,true);frame(0,0);frame(1,0);run(1,0,601);
    func__Sim_PutU32(&diag[13],5);func__Sim_SendFrame(SIMPLE_MSG_DIAG_DATA,diag,sizeof(diag));func__Simple_DrainSerial();
    check(event(1).status==0,"confirmed board reset immediately seals qualified history");
    clean();frame(0,0);frame(1,0);run(1,0,500);
    func__Sim_PutU32(&diag[13],6);func__Sim_SendFrame(SIMPLE_MSG_DIAG_DATA,diag,sizeof(diag));func__Simple_DrainSerial();
    frame(1,0);run(1,0,102);check(!UINT8_T__G__ChargeHistoryCount,"board reset discards a tentative candidate before it can qualify");
    clean();frame(99,0);frame(1,0);frame(3,0);check(!event(1).startSec,"invalid prior state cannot establish start time");
    clean();frame(5,0);frame(1,0);frame(3,0);check(!event(1).startSec,"initial retry wait cannot invent an earlier start");
    clean();frame(0,0);frame(4,0);frame(1,0);frame(3,0);check(event(1).startSec>=SIMPLE_TIME_VALID_MIN,"known inactive edge remains armed through bringup");
    testSaveCadence();
    testRebootRecovery();
    testDefaultClockRebase();
    testUserClockRebase();
    testClockFixRing();
    // Cross the production observer's 32-bit millis wrap with a confirmed wall clock.
    UNSIGNED_LONG__G__MillisStart-=(uint32_t)(UINT32_MAX-300000u-(uint32_t)millis());
    clean();frame(0,0);frame(1,0);run(1,0,601);frame(3,0);
    check(UINT8_T__G__ChargeHistoryCount==1&&event(1).status==1&&event(1).durationSec<605u,"millis rollover neither splits a real session nor fabricates elapsed time");
    // The demo board must count completions, not minutes spent on the page.
    SIMPLE_WEB_SERVER_T__G__Server.on("/sim",HTTP_ANY,func__Sim_HttpSim);
    SIM_BOARD_STATE_T__G__Board = SimBoardState{};
    const uint32_t initialCount=SIM_BOARD_STATE_T__G__Board.chargeCount;
    for(uint32_t i=1;i<=180;i++) func__Sim_Tick(i*1000u);
    check(SIM_BOARD_STATE_T__G__Board.chargeCount==initialCount,"simulator does not invent a full charge every minute");
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/sim",HTTP_POST,"s1=3");
    check(SIM_BOARD_STATE_T__G__Board.chargeCount==initialCount+1u,"simulator counts an actual upper-channel FLOAT transition");
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/sim",HTTP_POST,"s1=3");
    check(SIM_BOARD_STATE_T__G__Board.chargeCount==initialCount+1u,"repeated simulated FLOAT never increments the completion count");
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/sim",HTTP_POST,"s2=2");
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/sim",HTTP_POST,"s2=10");
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/sim",HTTP_POST,"s2=3");
    check(SIM_BOARD_STATE_T__G__Board.chargeCount==initialCount+2u&&SIM_BOARD_STATE_T__G__Board.chargeCountCh2==22u,"simulator retains lower-channel completion across thermal pause");
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/sim",HTTP_POST,"s1=1");
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/sim",HTTP_POST,"s1=7");
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/sim",HTTP_POST,"s1=3");
    check(SIM_BOARD_STATE_T__G__Board.chargeCount==initialCount+2u,"simulated interrupted charge cannot become a later idle FLOAT completion");
    SIMPLE_WEB_SERVER_T__G__Server.simCall("/sim",HTTP_POST,"s2=2");
    uint32_t upperSec=SIM_BOARD_STATE_T__G__Board.chargeSecCh1,lowerSec=SIM_BOARD_STATE_T__G__Board.chargeSecCh2;
    func__Sim_Tick(181000u);
    check(SIM_BOARD_STATE_T__G__Board.chargeSecCh1==upperSec&&SIM_BOARD_STATE_T__G__Board.chargeSecCh2==lowerSec+1u,"simulator credits ABSORB time to the active lower channel, not the upper channel");
    std::filesystem::remove_all(root);printf("ALL %u REAL CHARGE SESSION CHECKS PASSED\n",checks);
}
