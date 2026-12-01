/* Reboot the actual 64 KiB LittleFS image after each physical program/erase boundary during a pack commit. */
#define main func__T_UnusedStorageStressMain
#include "host_test_storage_littlefs.cpp"
#undef main
#include <sys/mman.h>
#include <sys/wait.h>
struct CutSnapshot {unsigned operations;uint8_t image[65536];};
static CutSnapshot *snapshot;
static unsigned stopAt;
static void cutAfterOperation()
{
    snapshot->operations++;
    memcpy(snapshot->image,medium,sizeof(medium));
    if(snapshot->operations==stopAt)_exit(73);
}
static String readFile(const char *path){File f=LittleFS.open(path,"r");String text=f.readString();f.close();return text;}
static void seedFile(const char *path,const char *text){File f=LittleFS.open(path,"w");check(f&&f.print(text)==strlen(text),"seed sentinel");f.close();}
static void reboot(const uint8_t *image,bool restore=true)
{
    check(streams.empty(),"no parent file handles");
    check(lfs_unmount(&flash)==0,"unmount parent");flash={};memcpy(medium,image,sizeof(medium));
    check(lfs_mount(&flash,&config)==0,"mount after simulated power cut");mounted=true;BOOL__G__FsOk=true;
    if(restore){func__Simple_PackLoad();func__Simple_WorkLoad();}
}
int main()
{
    snapshot=(CutSnapshot*)mmap(nullptr,sizeof(CutSnapshot),PROT_READ|PROT_WRITE,MAP_SHARED|MAP_ANONYMOUS,-1,0);
    check(snapshot!=MAP_FAILED,"shared power-cut image");
    LittleFS.format();BOOL__G__FsOk=true;clockAt(1793836800u);
    func__Simple_CryptoKeyInit();func__Simple_AuthDefaults();check(func__Simple_AuthSave(),"seed authenticated settings");
    seedFile("/evt-20261105.csv","history sentinel");seedFile(SIMPLE_CHARGE_HISTORY_FILE,"charge history sentinel");
    SimplePackReview previous={500u,270u,330u,1793836800u,1u};check(func__Simple_PackSave(previous),"initial pack snapshot");
    SimpleWorkPeriod priorWork={600u,1000u,3u,1u};check(func__Simple_WorkSave(priorWork),"initial work-period snapshot");
    const String priorWorkBytes=readFile(SIMPLE_WORK_PERIOD_FILE);
    const String committed=readFile(SIMPLE_PACK_REVIEW_FILE),users=readFile(SIMPLE_USERS_FILE);
    uint8_t baseline[65536];memcpy(baseline,medium,sizeof(medium));unsigned cuts=0,completed=0,workCuts=0;
    for(unsigned scenario=0;scenario<3;scenario++){
        SimplePackReview next=previous;next.revision++;
        if(scenario==0)next.limit=900u;
        else if(scenario==1) {next.upper=280u;next.lower=340u;next.replacedAt+=100u;}
        else next=previous;
        SimpleWorkPeriod nextWork={900u,1500u,3u,2u,280u,340u,true};
        const String nextWorkBytes=func__Simple_WorkEncode(nextWork);
        const String replacement=func__Simple_PackEncode(next);
        bool finished=false;
        for(stopAt=1;stopAt<=128;stopAt++){
            reboot(baseline);snapshot->operations=0;memcpy(snapshot->image,baseline,sizeof(medium));
            pid_t pid=fork();check(pid>=0,"fork power-cut writer");
            if(pid==0){
                afterFlashOp=cutAfterOperation;
                bool saved=scenario==2 ? func__Simple_WorkSave(nextWork) : func__Simple_PackSave(next);
                afterFlashOp=nullptr;memcpy(snapshot->image,medium,sizeof(medium));_exit(saved?0:74);
            }
            int result;check(waitpid(pid,&result,0)==pid&&WIFEXITED(result),"writer exits at a defined flash boundary");
            int code=WEXITSTATUS(result);check(code==0||code==73,"writer succeeded or lost power, not a hidden storage error");
            reboot(snapshot->image);
            String recovered=readFile(SIMPLE_PACK_REVIEW_FILE);
            check(!BOOL__G__PackReviewInvalid&&(recovered==committed||recovered==replacement),"reboot recovers exactly old or new verified record, never a hybrid");
            String workBytes=readFile(SIMPLE_WORK_PERIOD_FILE);
            check(BOOL__G__WorkActive&&(workBytes==priorWorkBytes||(scenario==2&&workBytes==nextWorkBytes)),"work-period power cut recovers a whole old or new offset pair");
            check(SIMPLE_WORK__G__Period.charge==(workBytes==priorWorkBytes?600u:900u)&&SIMPLE_WORK__G__Period.uptime==(workBytes==priorWorkBytes?1000u:1500u),"work-period RAM reload matches both committed offsets");
            if(scenario==2){
                bool isNew=workBytes==nextWorkBytes;
                check(SIMPLE_WORK__G__Period.packReady==isNew&&SIMPLE_WORK__G__Period.packUpper==(isNew?280u:0u)&&SIMPLE_WORK__G__Period.packLower==(isNew?340u:0u),"factory origin flag and both channel offsets recover atomically with clocks");
                if(code==0)check(workBytes==nextWorkBytes,"successful work-period commit survives remount");
            }
            check(readFile(SIMPLE_USERS_FILE)==users&&readFile("/evt-20261105.csv")=="history sentinel"&&readFile(SIMPLE_CHARGE_HISTORY_FILE)=="charge history sentinel","power cut never changes credentials or history");
            check(SIMPLE_PACK__G__Review.limit==(recovered==committed?previous.limit:next.limit),"reloaded RAM agrees with committed threshold");
            check(SIMPLE_PACK__G__Review.upper==(recovered==committed?previous.upper:next.upper)&&SIMPLE_PACK__G__Review.lower==(recovered==committed?previous.lower:next.lower),"reloaded baselines remain a matched pair");
            if(code==0){check(recovered==replacement,"uninterrupted commit persists requested record");finished=true;completed++;break;}
            if(scenario==2)workCuts++;else cuts++;
        }
        check(finished,"enumerated every program/erase boundary through a successful save");
    }
    printf("REAL LITTLEFS PACK POWER-CUT PASS: scenarios=%u interrupted_commits=%u, physical_image=65536 bytes\n",completed-1u,cuts);
    printf("REAL LITTLEFS WORK PERIOD POWER-CUT PASS: scenarios=1 interrupted_commits=%u, physical_image=65536 bytes\n",workCuts);
    reboot(baseline);check(LittleFS.remove(SIMPLE_WORK_PERIOD_FILE),"erase period to test first factory-origin creation");
    uint8_t emptyOrigin[65536];memcpy(emptyOrigin,medium,sizeof(medium));
    SimpleWorkPeriod factory={600u,1000u,3u,1u,270u,330u,true};
    const String factoryBytes=func__Simple_WorkEncode(factory);unsigned factoryCuts=0;bool finished=false;
    for(stopAt=1;stopAt<=128;stopAt++){
        reboot(emptyOrigin);snapshot->operations=0;memcpy(snapshot->image,emptyOrigin,sizeof(medium));
        pid_t pid=fork();check(pid>=0,"fork initial factory-origin writer");
        if(pid==0){afterFlashOp=cutAfterOperation;bool saved=func__Simple_WorkSave(factory);afterFlashOp=nullptr;memcpy(snapshot->image,medium,sizeof(medium));_exit(saved?0:74);}
        int result;check(waitpid(pid,&result,0)==pid&&WIFEXITED(result),"initial writer exits at a defined boundary");
        int code=WEXITSTATUS(result);check(code==0||code==73,"factory origin saved or physically interrupted");reboot(snapshot->image);
        if(LittleFS.exists(SIMPLE_WORK_PERIOD_FILE)){
            check(BOOL__G__WorkActive&&readFile(SIMPLE_WORK_PERIOD_FILE)==factoryBytes&&SIMPLE_WORK__G__Period.packReady&&SIMPLE_WORK__G__Period.packUpper==270&&SIMPLE_WORK__G__Period.packLower==330,"first factory origin recovers only the complete saved pair");
        }else check(!BOOL__G__WorkActive&&!func__Simple_OriginValid()&&BOOL__G__WorkAuto==!LittleFS.exists("/work_period.txt.tmp"),"interrupted first creation distinguishes truly empty storage from incomplete staging");
        check(readFile(SIMPLE_USERS_FILE)==users&&readFile("/evt-20261105.csv")=="history sentinel","initial-origin cut preserves unrelated credentials and history");
        if(code==0){check(readFile(SIMPLE_WORK_PERIOD_FILE)==factoryBytes,"successful first origin survives reboot");finished=true;break;}factoryCuts++;
    }
    check(finished,"all first-origin flash cut boundaries enumerated");
    printf("REAL LITTLEFS FACTORY ORIGIN POWER-CUT PASS: scenarios=1 interrupted_commits=%u, physical_image=65536 bytes\n",factoryCuts);
    reboot(baseline);seedFile(SIMPLE_WORK_PERIOD_FILE,"broken");seedFile("/work_period.txt.tmp",priorWorkBytes.c_str());
    uint8_t recoverImage[65536];memcpy(recoverImage,medium,sizeof(medium));unsigned recoveryCuts=0;finished=false;
    for(stopAt=1;stopAt<=128;stopAt++){
        reboot(recoverImage,false);snapshot->operations=0;memcpy(snapshot->image,recoverImage,sizeof(medium));
        pid_t pid=fork();check(pid>=0,"fork staged-record recovery");
        if(pid==0){afterFlashOp=cutAfterOperation;func__Simple_WorkLoad();afterFlashOp=nullptr;memcpy(snapshot->image,medium,sizeof(medium));_exit(BOOL__G__WorkActive?0:74);}
        int result;check(waitpid(pid,&result,0)==pid&&WIFEXITED(result),"recovery exits at a defined flash boundary");
        int code=WEXITSTATUS(result);check(code==0||code==73,"recovery completed or lost power, never a hidden storage failure");
        reboot(snapshot->image);
        check(BOOL__G__WorkActive&&!BOOL__G__WorkAuto&&readFile(SIMPLE_WORK_PERIOD_FILE)==priorWorkBytes,"recovery interrupted by another power cut still resumes the exact valid origin");
        check(readFile(SIMPLE_USERS_FILE)==users&&readFile(SIMPLE_PACK_REVIEW_FILE)==committed&&readFile("/evt-20261105.csv")=="history sentinel","staged recovery cannot erase credentials, maintenance or history");
        if(code==0){finished=true;break;}recoveryCuts++;
    }
    check(finished,"all staged-recovery flash cut boundaries enumerated");
    printf("REAL LITTLEFS WORK RECOVERY POWER-CUT PASS: scenarios=1 interrupted_commits=%u, physical_image=65536 bytes\n",recoveryCuts);
    lfs_unmount(&flash);munmap(snapshot,sizeof(CutSnapshot));return 0;
}
