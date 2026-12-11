/* Exercise the production log with CRC telemetry and actual durable day records. */
#define main func__T_UnusedSimulatorMain
#include "../Simulator/main.cpp"
#undef main
#include <cassert>
#include <cstdio>
static unsigned checks=0;
static void check(bool ok,const char *why){if(!ok){fprintf(stderr,"STABILITY FAIL: %s\n",why);abort();}++checks;printf("PASS: %s\n",why);}
static void at(uint32_t now){(void)millis();struct timeval tv;gettimeofday(&tv,NULL);UNSIGNED_LONG__G__MillisStart=(unsigned long)(tv.tv_sec*1000L+tv.tv_usec/1000L)-now;}
static void frame(uint32_t now,uint8_t a,uint8_t b,uint32_t fault=0,bool mains=true,uint8_t flags2=0,uint32_t vin=24000){
 at(now);uint8_t payload[SIMPLE_LINK_TLM_SIZE]={};payload[2]=mains?2u:0u;payload[3]=flags2;
 uint32_t fields[SIMPLE_LINK_TLM_FIELD_COUNT]={};fields[6]=a;fields[13]=b;fields[14]=vin;fields[15]=26000;fields[17]=13000;fields[18]=13000;fields[19]=fault;
 for(unsigned k=0;k<SIMPLE_LINK_TLM_FIELD_COUNT;++k)for(unsigned j=0;j<4;++j)payload[SIMPLE_LINK_TLM_FIELD_OFFSET+k*4+j]=(uint8_t)(fields[k]>>(8*j));
 uint8_t hdr[]={SIMPLE_LINK_SOF_BYTE0,SIMPLE_LINK_SOF_BYTE1,SIMPLE_LINK_PROTOCOL_VERSION,SIMPLE_MSG_TLM_LIVE,(uint8_t)sizeof(payload),(uint8_t)(sizeof(payload)>>8)};
 uint16_t crc=SIMPLE_LINK_CRC16_INIT;for(unsigned k=2;k<sizeof(hdr);++k)crc=func__Simple_Crc16(crc,hdr[k]);for(uint8_t v:payload)crc=func__Simple_Crc16(crc,v);
 for(uint8_t v:hdr)func__Simple_ParseByte(v);
 for(uint8_t v:payload)func__Simple_ParseByte(v);
 func__Simple_ParseByte((uint8_t)crc);func__Simple_ParseByte((uint8_t)(crc>>8));
 func__SimpleLog_Tick();
}
static std::vector<SimpleLogCodec::State> rows(){char path[SIMPLE_LOG_PATH_MAX];func__SimpleLog_PathOf(path,func__SimpleLog_TodayCode());File f=LittleFS.open(path,"r");SimpleLogCodec::State s;std::vector<SimpleLogCodec::State> out;assert(f&&SimpleLogCodec::begin(f,s)==1);while(SimpleLogCodec::next(f,s))out.push_back(s);assert(!s.ioError);return out;}
int main(){
 setenv("SIMPLE_SIM_FS","/tmp/changeover-log-stability",1);setenv("SIMPLE_SIM_PORT","0",1);BOOL__G__FsOk=LittleFS.begin();assert(LittleFS.format());setup();func__Simple_TimeSet(1793836800u,true);
 frame(1000,1,1);const size_t base=rows().size();check(base>=1,"initial baseline is stored");
 for(uint32_t t=2000;t<32000;t+=1000)frame(t,(t/1000)%2?1:2,1);
 check(rows().size()==base,"repeated short bulk/absorb slips do not append any day records");
 for(uint32_t t=32000;t<=45000;t+=1000)frame(t,1,1);
 check(rows().size()==base,"return to the recorded state stays silent even after ten seconds");
 frame(46000,2,1);for(uint32_t t=47000;t<=55000;t+=1000)frame(t,2,1);frame(55990,2,1);
 check(rows().size()==base,"no charge change is stored before ten seconds");
 frame(56010,2,1);auto r=rows();check(r.size()==base+1&&r.back().value[6]==2&&(r.back().value[2]&SIMPLE_LOG_CHG_CHG1),"stable change stores exactly one new state");
 for(uint32_t t=57000;t<=90000;t+=1000)frame(t,2,1);
 check(rows().size()==base+1,"unchanged stable state is not stored again every ten seconds");
 // A fault must not accidentally record an unconfirmed charging state.
 frame(91000,3,1);frame(92000,3,1);frame(93000,3,1,1);
 r=rows();check(r.back().value[8]==1&&r.back().value[6]==2,"fault is recorded promptly without leaking the transient charge state");
 frame(94000,2,1,1);for(uint32_t t=95000;t<=106000;t+=1000)frame(t,2,1,1);
 check(rows().size()==base+2,"cancelled candidate does not reappear through another event or pending flush");
 // Each channel owns its own uninterrupted window.
 for(uint32_t t=107000;t<=119000;t+=1000)frame(t,t%2000?1:2,2,1);
 r=rows();check(r.size()==base+3&&r.back().value[6]==2&&r.back().value[7]==2,"channel two settles independently while channel one chatters");
 // A long silence is not evidence of a stable stage.
 frame(120000,3,2,1);frame(140000,3,2,1);check(rows().size()==base+3,"telemetry gap does not qualify a stale candidate");
 for(uint32_t t=141000;t<=150000;t+=1000)frame(t,3,2,1);
 // Leave a small margin beyond ten seconds; host wall-clock calls may cross a millisecond.
 frame(150020,3,2,1);
 r=rows();check(r.size()==base+4&&r.back().value[6]==3,"ten seconds of fresh evidence after a gap records once");
 // Restoring history must preserve deduplication, not seed the old candidate.
 func__SimpleLog_RestoreFromLastRow();for(uint32_t t=151000;t<=165000;t+=1000)frame(t,3,2,1);
 check(rows().size()==base+4,"restored stable state is not recorded again");
 // Mains is deliberately outside the charge-stage stability filter.
 frame(166000,3,2,1,false);r=rows();check(r.size()==base+5&&r.back().value[4]==0,"mains loss keeps its immediate event path");
 check(UINT32_T__G__TlmField[6]==3&&UINT32_T__G__TlmField[13]==2,"live telemetry remains untouched");
 // v125: only Bulk/Absorb/Float and one stop; thermal holds the accepted stage.
 uint32_t clock=167000;
 auto settle=[&](uint8_t a,uint8_t b){for(unsigned i=0;i<13;++i){frame(clock,a,b,1,false);clock+=1000;}};
 size_t before=rows().size();
 for(unsigned i=0;i<13;++i){frame(clock,10,2,1,false,64);clock+=1000;}
 settle(3,2);
 check(rows().size()==before,"thermal rest and return to Float append no charge row");
 settle(4,2);r=rows();
 check(r.size()==before+1&&r.back().value[6]==0,"leaving active charge records one normalized stop");
 before=r.size();for(uint8_t stage: {uint8_t(0),uint8_t(5),uint8_t(6),uint8_t(7),uint8_t(8),uint8_t(9)})settle(stage,2);
 check(rows().size()==before,"inactive and internal states do not repeat Charge stop");
 settle(1,2);r=rows();check(r.size()==before+1&&r.back().value[6]==1,"restart records Bulk once");
 before=r.size();settle(10,3);r=rows();check(r.size()==before+1&&r.back().value[6]==1&&r.back().value[7]==3,"other channel advances while thermal channel holds Bulk");
 func__SimpleLog_RestoreFromLastRow();before=rows().size();settle(10,3);settle(1,3);
 check(rows().size()==before,"restored stage survives thermal rest without duplicates");
 BOOL__G__LogHasPrev=false;frame(clock,0,0,1,false);clock+=1000;before=rows().size();settle(4,6);settle(0,0);
 check(rows().size()==before,"initial off and startup/wait states do not create stage rows");
 // v126: input overvoltage uses board limits, not the battery fault mask.
 auto input=[&](uint32_t vin){frame(clock,0,0,1,false,0,vin);clock+=3000;};
 before=rows().size();input(28000);check(rows().size()==before,"input at maximum is not HIGH");
 input(28001);r=rows();check(r.size()==before+1&&(r.back().value[2]&SIMPLE_LOG_CHG_INPUT_HIGH)&&(r.back().value[5]&128),"above maximum stores HIGH and durable state");
 before=r.size();input(29000);input(27500);input(27001);check(rows().size()==before,"continued HIGH and hysteresis band do not repeat");
 func__SimpleLog_RestoreFromLastRow();input(27500);check(rows().size()==before,"restoring HIGH does not duplicate the event");
 input(27000);r=rows();check(r.size()==before+1&&(r.back().value[2]&SIMPLE_LOG_CHG_INPUT_CLEAR)&&!(r.back().value[5]&128),"clear at maximum minus hysteresis stores recovery");
 before=r.size();input(26000);check(rows().size()==before,"normal input does not repeat recovery");
 func__Simple_StoreBoardParam(SIMPLE_PARAM_INPUT_MAX_MV,30000);func__Simple_StoreBoardParam(SIMPLE_PARAM_OV_HYST_MV,2000);
 input(29000);check(rows().size()==before,"custom board maximum is respected");input(30001);input(28500);input(28000);r=rows();check(r.size()==before+2&&(r.back().value[2]&SIMPLE_LOG_CHG_INPUT_CLEAR),"custom board hysteresis controls recovery");
 // v127: protection onset is retained, all-clear alone is silent.
 auto protections=[&](uint8_t flags){frame(clock,0,0,1,false,flags,28000);clock+=3000;};
 before=rows().size();protections(4);r=rows();check(r.size()==before+1&&(r.back().value[2]&SIMPLE_LOG_CHG_FLAGS)&&r.back().value[9]==4,"output-block onset is durably recorded");
 before=r.size();protections(4);check(rows().size()==before,"unchanged output-block is not repeated");
 protections(12);r=rows();check(r.size()==before+1&&r.back().value[9]==12,"charge-block alongside output-block is recorded");
 before=r.size();protections(0);protections(0);check(rows().size()==before,"all protection flags cleared creates no standalone row");
 protections(4);r=rows();check(r.size()==before+1&&r.back().value[9]==4,"a new protection episode is not suppressed after silent clear");
 printf("ALL %u LOG STABILITY CHECKS PASSED\n",checks);
}
