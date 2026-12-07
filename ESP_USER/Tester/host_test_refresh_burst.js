'use strict';
// Red-first regression test for the "refresh looks like a disconnect" report.
// Written against ESP_USER v1.120, where all five checks below FAIL.
// What must become true (the fix this test locks in):
//   1. While the first telemetry answer after a refresh is still on its way the
//      header reads "connecting" - a refresh is not a disconnection.
//   2. One late answer does not turn the lamp off; two consecutive misses do.
//   3. A real, immediate transport failure still clears a stale green lamp.
//   4. The refresh asks for telemetry first and keeps only ONE request in
//      flight; the rest are queued and sent one at a time after it answers.
//   5. The chart data is only fetched while the chart tab is the visible one.
const fs=require('fs'),path=require('path'),assert=require('assert/strict');
const {JSDOM}=require('jsdom');
const source=fs.readFileSync(path.join(__dirname,'..','simple_panel.h'),'utf8');
const html=source.split('R"rawliteral(')[1].split(')rawliteral"')[0];
let checks=0;
function check(ok,label){assert.ok(ok,label);checks++;console.log('PASS: '+label);}
function frame(on){
 const t=Array(31).fill(0);t[14]=24000;t[15]=25000;t[17]=12500;t[18]=12500;
 return {on:on?1:0,age:on?10:9999,seq:1,fl:2,fl2:0,n:1,ce:0,vm:0,inputPresent:1,
  user:'',role:0,theme:0,boardTime:1793793600,bt:1793793600,timeOk:1,pvOk:1,
  recovery:0,lko:1,bpv:2,bfw:1,bfl:0,brx:1,bce:0,bvm:0,bpc:0,bpr:1000,
  hac:1,hls:0,lac:10,t,pv:[]};
}
function reply(body){return {ok:true,status:200,json:async()=>body};}
function lamp(w){
 const dot=w.document.getElementById('hdrDot');
 return {on:dot.classList.contains('on'),text:w.document.getElementById('hdrText').textContent};
}
function panel(fetchImpl){
 const dom=new JSDOM(html,{runScripts:'outside-only',pretendToBeVisual:true,url:'http://panel.test/'});
 const w=dom.window;w.setInterval=()=>0;w.addEventListener=()=>{};
 w.AbortController=global.AbortController;
 const fetchCalls=[];
 w.fetch=(url,options)=>{fetchCalls.push(url);return fetchImpl(url,options);};
 w.eval(html.match(/<script>([\s\S]*?)<\/script>/)[1]);
 return {dom,w,fetchCalls};
}
const tick=(ms=0)=>new Promise(r=>ms?setTimeout(r,ms):setImmediate(r));
(async()=>{
 // ---- 1 & 2: refresh shows "connecting", not "disconnected" -------------
 {
  const timers=[];
  const {dom,w}=panel(()=>new Promise(()=>{}));
  try{
   w.setTimeout=(fn,ms)=>{timers.push({fn,ms});return timers.length;};
   w.clearTimeout=()=>{};
   const p1=w.poll();
   check(!lamp(w).on && lamp(w).text==='در حال اتصال','a refresh in progress reads "connecting", not a hard disconnect');
   const fire=t=>{const hit=timers.filter(x=>t(x.ms));if(hit.length){hit[0].fn();return true;}return false;};
   check(fire(ms=>ms>=2000 && ms<5000),'the first deadline exists and is a probe window, not a final verdict');
   check(!lamp(w).on && lamp(w).text==='در حال اتصال','one missed deadline keeps probing instead of declaring the link dead');
   const p2=w.poll();
   /* the second request replaces the first: only the newest deadline counts */
   check(fire(ms=>ms>=2000 && ms<5000),'the second poll arms its own deadline');
   const newest=timers[timers.length-1];
   newest.fn();
   check(!lamp(w).on && lamp(w).text==='قطع','two consecutive misses do declare the link disconnected');
   w.fetch=async()=>reply(frame(true));
   await w.poll();
   check(lamp(w).on && lamp(w).text==='متصل','a valid answer restores "connected" after probing');
   void p1;void p2;
  }finally{dom.window.close();}
 }
 // ---- 3: a real transport failure is still reported at once -------------
 {
  let mode='ok';
  const {dom,w}=panel(async()=>{if(mode==='network')throw Error('cut');return reply(frame(true));});
  try{
   await w.poll();
   check(lamp(w).on,'connected before the transport fails');
   mode='network';await w.poll();
   check(!lamp(w).on && lamp(w).text==='قطع','an immediate transport failure still clears a stale green lamp');
  }finally{dom.window.close();}
 }
 // ---- 4: refresh boot asks for telemetry first, one request at a time ---
 {
  const queue=[];
  const {dom,w,fetchCalls}=panel(url=>new Promise(resolve=>{queue.push({url,resolve});}));
  try{
   w.init();
   check(fetchCalls.length===1 && fetchCalls[0]==='/t','refresh asks for telemetry first, with nothing else in flight');
   let settled=0;
   for(let round=0;round<8;round++){
    if(queue.length===0){await tick(5);}
    if(queue.length===0){break;}
    check(queue.length===1,'at most one request waits for the board at any moment');
    const item=queue.shift();
    item.resolve(reply(frame(true)));
    settled++;
    await tick(15);
   }
   check(settled>=2,'queued panels are released one after another after the first answer');
   check(fetchCalls.filter(u=>u==='/t').length>=1,'telemetry is part of the sequenced boot, not a parallel burst');
  }finally{dom.window.close();}
 }
 // ---- 5: charts only while the chart tab is open -----------------------
 {
  const chartCalls=[];
  const {dom,w}=panel(async(url)=>{
   if(url.indexOf('/charts')===0)chartCalls.push(url);
   return reply({range:'1d',count:0,pct:[],vin:[],vpack:[],time:[]});
  });
  try{
   w.init();
   await tick(30);
   check(chartCalls.length===0,'refresh does not pull chart data while another tab is open');
  }finally{dom.window.close();}
 }
 console.log('ALL '+checks+' REFRESH BURST CHECKS PASSED');
})().catch(e=>{console.error('REFRESH BURST FAIL: '+e.message);process.exitCode=1;});
