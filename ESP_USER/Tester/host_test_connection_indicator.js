'use strict';
// The header link must follow fresh telemetry and real transport failures,
// never the last successful response after the connection has gone away.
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
function response(body,ok=true,status=200){return {ok,status,json:async()=>body};}
function indicator(w){
 const dot=w.document.getElementById('hdrDot');
 return {on:dot.classList.contains('on'),cls:dot.className,text:w.document.getElementById('hdrText').textContent,
  label:dot.getAttribute('aria-label')};
}
function panel(fetchImpl){
 const dom=new JSDOM(html,{runScripts:'outside-only',pretendToBeVisual:true,url:'http://panel.test/'});
 const w=dom.window;w.setInterval=()=>0;w.addEventListener=()=>{};w.fetch=fetchImpl;
 w.eval(html.match(/<script>([\s\S]*?)<\/script>/)[1]);
 return {dom,w};
}
(async()=>{
 {
  const {dom,w}=panel(async()=>response(frame(true)));
  try{
   check(!indicator(w).on && indicator(w).text==='قطع','initial header makes no connection claim before telemetry arrives');
   w.render(frame(true));
   check(indicator(w).on && indicator(w).text==='متصل','fresh board telemetry lights the real connected state');
   w.render(frame(false));
   check(!indicator(w).on && indicator(w).text==='قطع','board-reported UART loss turns the light off');
   const rules=[...w.document.styleSheets[0].cssRules];
   const off=rules.find(r=>r.selectorText==='header .dot::after');
   const on=rules.find(r=>r.selectorText==='header .dot.on::after');
   check(off && off.style.getPropertyValue('animation')==='none','disconnected dot has no fake activity pulse');
   check(on && on.style.getPropertyValue('animation').includes('pulse'),'only the genuinely connected dot pulses');
  }finally{dom.window.close();}
 }
 {
  let mode='ok';
  const {dom,w}=panel(async()=>{
   if(mode==='network')throw Error('connection cut');
   if(mode==='http')return response(frame(true),false,503);
   if(mode==='bad')return response({ok:1});
   return response(frame(true));
  });
  try{
   await w.poll();
   check(indicator(w).on && indicator(w).text==='متصل','successful /t poll establishes the link');
   mode='network';await w.poll();
   check(!indicator(w).on && indicator(w).text==='قطع','actual /t network failure immediately clears a stale green light');
   mode='http';await w.poll();
   check(!indicator(w).on,'HTTP error cannot be presented as a live link');
   mode='bad';await w.poll();
   check(!indicator(w).on,'malformed telemetry cannot be presented as a live link');
   mode='ok';await w.poll();
   check(indicator(w).on && indicator(w).text==='متصل','a later valid telemetry response restores the link');
  }finally{dom.window.close();}
 }
 {
  let release;
  const {dom,w}=panel(()=>new Promise(resolve=>{release=resolve;}));
  try{
   const first=w.poll();
   w.fetch=async()=>response(frame(true));
   await w.poll();
   check(indicator(w).on,'newest telemetry request controls the indicator');
   release(response(frame(false)));await first;
   check(indicator(w).on,'a late reply from an older request cannot overwrite newer link state');
  }finally{dom.window.close();}
 }
 {
  const {dom,w}=panel(()=>new Promise(()=>{}));
  try{
   const timers=[];
   w.setTimeout=(fn,ms)=>{timers.push({fn,ms});return timers.length;};
   w.clearTimeout=()=>{};
   w.fetch=(url,options)=>new Promise((resolve,reject)=>{
    options.signal.addEventListener('abort',()=>{const e=new Error('aborted');e.name='AbortError';reject(e);});
   });
   const pending=w.poll();
   check(timers.length===1 && timers[0].ms===2500,'telemetry poll has a bounded connection deadline');
   /* v1.121: one overdue answer is a refresh queue, not a disconnection;
      the lamp only says "cut" after two misses in a row. */
   timers[0].fn();await pending;
   check(!indicator(w).on && indicator(w).text==='در حال اتصال','a single hung request probes instead of claiming the link is dead');
   const again=w.poll();timers[timers.length-1].fn();await again;
   check(!indicator(w).on && indicator(w).text==='قطع','a second hung request does report the link as disconnected');
  }finally{dom.window.close();}
 }
 {
  const {dom,w}=panel(async()=>response(frame(true)));
  try{
   w.render(frame(true));
   const realNow=w.Date.now;
   w.Date.now=()=>realNow()+3000;
   w.tickDiagClocks();
   w.Date.now=realNow;
   check(!indicator(w).on,'freshness watchdog turns off a light if polling itself stops');
  }finally{dom.window.close();}
 }
 console.log('ALL '+checks+' CONNECTION INDICATOR CHECKS PASSED');
})().catch(e=>{console.error(e);process.exitCode=1;});