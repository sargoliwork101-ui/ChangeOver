/* Exercise recovery of an interrupted work snapshot without a factory erase. */
#define main func__T_UnusedSimulatorMain
#include "../Simulator/main.cpp"
#undef main
#include <cassert>
#include <cstdio>
static unsigned checks=0;
static void check(bool ok,const char *why){if(!ok){fprintf(stderr,"RECOVERY FAIL: %s\n",why);abort();}checks++;printf("PASS: %s\n",why);}
static void put(const char *path,const String &raw){File f=LittleFS.open(path,"w");assert(f&&f.print(raw)==raw.length());f.close();}
static String read(const char *path){File f=LittleFS.open(path,"r");String raw=f.readString();f.close();return raw;}
static void fresh(){BOOL__G__DiagValid=true;BOOL__G__WorkDiagSeen=true;BOOL__G__TlmSeen=true;UINT32_T__G__WorkDiagMs=(uint32_t)millis();UINT32_T__G__LastTlmMs=(uint32_t)millis();UINT32_T__G__ResetCount=3;UINT32_T__G__TotalChargeSec=700;UINT32_T__G__UptimeSec=1200;}
int main(){
 setenv("SIMPLE_SIM_FS","/tmp/changeover-work-recovery",1);setenv("SIMPLE_SIM_PORT","0",1);BOOL__G__FsOk=LittleFS.begin();assert(LittleFS.format());setup();
 SimpleWorkPeriod record={600,1000,3,7,270,330,true};String raw=func__Simple_WorkEncode(record);
 put("/keep-history","history");put("/keep-settings","settings");
 put(SIMPLE_WORK_PERIOD_FILE,"broken");put("/work_period.txt.tmp",raw);func__Simple_WorkLoad();fresh();func__Simple_WorkTick();
 check(BOOL__G__WorkActive&&read(SIMPLE_WORK_PERIOD_FILE)==raw,"valid interrupted snapshot repairs unreadable committed work without factory reset");
 check(func__Simple_WorkPublic().indexOf("\"charge\":100")>=0&&func__Simple_WorkPublic().indexOf("\"uptime\":200")>=0,"recovered period retains original progress, not a new zero");
 check(SIMPLE_WORK__G__Period.packUpper==270&&SIMPLE_WORK__G__Period.packLower==330&&read("/keep-history")=="history"&&read("/keep-settings")=="settings","recovery preserves battery origin, settings and history");
 SimpleWorkPeriod newer=record;newer.revision++;newer.charge=650;put("/work_period.txt.tmp",func__Simple_WorkEncode(newer));func__Simple_WorkLoad();
 check(SIMPLE_WORK__G__Period.revision==7&&read(SIMPLE_WORK_PERIOD_FILE)==raw,"valid committed data wins over an uncommitted newer staging record");
 LittleFS.remove(SIMPLE_WORK_PERIOD_FILE);put("/work_period.txt.tmp",raw);func__Simple_WorkLoad();fresh();func__Simple_WorkTick();
 check(BOOL__G__WorkActive&&!BOOL__G__WorkAuto&&read(SIMPLE_WORK_PERIOD_FILE)==raw,"missing committed file with a complete staged origin resumes instead of re-zeroing");
 // Corruption with no valid staging is never silently converted into a zero.
 delay(2);put(SIMPLE_WORK_PERIOD_FILE,"broken");put("/work_period.txt.tmp","bad");func__Simple_WorkLoad();fresh();func__Simple_WorkTick();
 check(!BOOL__G__WorkActive&&!BOOL__G__WorkAuto&&func__Simple_WorkReason()==3,"unrecoverable record reports a specific cause, never an automatic destructive reset");
 put(SIMPLE_WORK_PERIOD_FILE,raw);func__Simple_WorkTick();check(!BOOL__G__WorkActive,"failed reads retry at bounded intervals, not every loop");
 UINT32_T__G__WorkRetryMs=(uint32_t)millis()-30001u;func__Simple_WorkTick();
 check(BOOL__G__WorkActive&&SIMPLE_WORK__G__Period.revision==7,"readable data recovers automatically after a temporary read problem");
 fresh();check(func__Simple_WorkReason()==0,"healthy live period reports no error");
 UINT32_T__G__WorkDiagMs-=20001u;check(func__Simple_WorkReason()==1,"missing fresh diagnostics is distinguished from damaged storage");fresh();
 BOOL__G__FsOk=false;check(func__Simple_WorkReason()==2,"unavailable filesystem is not mistaken for an empty panel");BOOL__G__FsOk=true;
 UINT32_T__G__ResetCount=4;check(func__Simple_WorkReason()==4,"counter epoch mismatch has an explicit recovery cause");fresh();
 UINT32_T__G__TotalChargeSec=599;check(func__Simple_WorkReason()==5,"charge rollback cannot masquerade as a data-link error");fresh();
 UINT32_T__G__UptimeSec=999;check(func__Simple_WorkReason()==6,"uptime rollback cannot masquerade as a data-link error");fresh();
 // Selective recovery already has admin confirmation/revision gates; verify it never needs factory erasure.
 func__Simple_AuthDefaults();assert(func__Simple_AuthLogin("admin","admin")==1);SIMPLE_WEB_SERVER_T__G__Server.simSetHeader("X-Admin-Token",CHAR__G__SessionToken);
 SimplePackReview pack={347,250,300,1793836800u,5};assert(func__Simple_PackSave(pack));const String packBytes=read(SIMPLE_PACK_REVIEW_FILE);
 UINT32_T__G__UptimeSec=10;
 SIMPLE_WEB_SERVER_T__G__Server.simCall("/work/reset",HTTP_POST,"confirm=START_WORK_PERIOD&revision=7");
 check(SIMPLE_WEB_SERVER_T__G__Server.simStatus()==200&&func__Simple_WorkReason()==0,"confirmed selective repair resolves unusable work without a factory reset");
 check(SIMPLE_WORK__G__Period.packUpper==270&&SIMPLE_WORK__G__Period.packLower==330&&read(SIMPLE_PACK_REVIEW_FILE)==packBytes&&read("/keep-history")=="history"&&read("/keep-settings")=="settings","selective repair keeps maintenance date, origins, custom settings and history intact");
 SimpleWorkPeriod saved=SIMPLE_WORK__G__Period;func__Simple_WorkLoad();fresh();UINT32_T__G__UptimeSec=20;
 check(BOOL__G__WorkActive&&SIMPLE_WORK__G__Period.uptime==saved.uptime&&func__Simple_WorkPublic().indexOf("\"uptime\":10")>=0,"selectively repaired period survives reload and grows instead of needing erasure again");
 // Incomplete staged-only initialization must await explicit repair, not invent its lost origin.
 LittleFS.remove(SIMPLE_WORK_PERIOD_FILE);put("/work_period.txt.tmp","WP2,partial");func__Simple_WorkLoad();fresh();func__Simple_WorkTick();
 check(!BOOL__G__WorkActive&&!BOOL__G__WorkAuto&&func__Simple_WorkReason()==3,"incomplete staged-only initialization never loses evidence by silently resetting");
 printf("ALL %u WORK RECOVERY CHECKS PASSED\n",checks);
}
