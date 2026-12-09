'use strict';
// Execute the firmware renderer with independent board-supplied percentage maps.
const fs=require('fs'),path=require('path'),assert=require('assert/strict');
const {JSDOM}=require('jsdom');
const source=fs.readFileSync(path.join(__dirname,'../simple_panel.h'),'utf8');
const html=source.split('R"rawliteral(')[1].split(')rawliteral"')[0];
let checks=0,failures=0;
function check(ok,message){checks++;try{assert.ok(ok,message);console.log('PASS: '+message);}catch(e){failures++;console.error('FAIL: '+message);}}
function session(){
 const dom=new JSDOM(html,{runScripts:'outside-only',url:'http://panel.test/'}),w=dom.window;
 w.setInterval=()=>0;w.setTimeout=()=>0;w.addEventListener=()=>{};w.fetch=async()=>{throw Error('offline');};
 w.eval(html.match(/<script>([\s\S]*?)<\/script>/)[1]+';window.readChargingGate=()=>g_isCharging;');
 return {dom,w,render({dis=[21000,27000],chg=[21000,29000],v=27000,low=v/2,high=v/2,input=false,state=0,fl2=0,on=1,fault=0,dead=0}={}){
  const t=Array(31).fill(0);t[14]=input?24000:0;t[15]=v;t[17]=low;t[18]=high;t[6]=t[13]=state;t[19]=fault;t[28]=dead;
  const data={on,age:0,ce:0,n:1,t,fl:input?2:0,fl2,inputPresent:input?1:0,
   pv:[1000,10,1000,150,...dis,100,95,5,2,2,3,...chg,21000,28000,500,500,1000]};
  w.render(data);return data;
 }};
}
for(const [label,args,want] of [
 ['discharge uses 74/75',{input:false},[100,100,100]],
 ['charge uses 119/120 for pack AND both batteries',{input:true},[75,75,75]],
 ['lower charge ceiling never clips discharge',{dis:[21000,29000],chg:[21000,27000],v:29000},[100,100,100]],
 ['charge uses its own lower limit',{dis:[20000,28000],chg:[22000,30000],v:24000,input:true},[25,25,25]],
 ['discharge uses its own lower limit',{dis:[20000,28000],chg:[22000,30000],v:24000},[50,50,50]],
 ['unequal batteries use independent measured voltages',{dis:[21000,27000],chg:[23000,29000],v:26000,low:12500,high:13500,input:true},[50,33,66]],
 ['charge zero bound',{v:21000,input:true},[0,0,0]],
 ['charge saturation',{v:31000,input:true},[100,100,100]],
 ['discharge zero bound',{v:20000},[0,0,0]]
]){
 const s=session();try{
  const data=s.render(args);
  check(JSON.stringify([data.pctPack,data.pctLowStable,data.pctHighStable])===JSON.stringify(want),label);
  check(s.w.document.getElementById('batPct').textContent===want[0]+'%',label+' reaches the displayed pack number');
 }finally{s.dom.window.close();}
}
{
 const s=session();try{
  s.render({input:true});const d=s.render({input:false});
  check(d.pctPack===100&&d.pctLowStable===100&&d.pctHighStable===100,'input loss switches all three numbers to the discharge map');
  const c=s.render({input:true});
  check(c.pctPack===75&&c.pctLowStable===75&&c.pctHighStable===75,'input return restores the separate charge map');
  const edited=s.render({input:true,chg:[21000,27000]});
  check(edited.pctPack===100&&edited.pctLowStable===100&&edited.pctHighStable===100,'fresh board charge bounds update the three numbers');
  const raw=s.w.eval('vToPctPack(27000)');s.render({input:true,dis:[21000,29000],chg:[21000,27000]});
  check(raw===100&&s.w.eval('vToPctPack(27000)')===75&&s.w.eval('vToPctPackChg(27000)')===100,'a new discharge bound does not overwrite the charge bound');
 }finally{s.dom.window.close();}
}
{
 const s=session();try{
  const d=s.render({input:true,state:3});
  check(d.pctPack===75&&s.w.document.getElementById('statusTitle').textContent==='شارژ کامل','FLOAT completion remains independent of the voltage percentage');
  const c=s.render({input:true,state:1});
  check(c.isCharging&&s.w.document.getElementById('batPct').style.display==='none','active charging keeps the existing hidden-number presentation');
 }finally{s.dom.window.close();}
}
// The empty-battery override belongs only to no-input operation, never charging mode.
const batteryIds=['batMainFill','batHighFill','batLowFill'];
const percentIds=['batPct','batHighPct','batLowPct','batMainSvgPct','batHighSvgPct','batLowSvgPct'];
function presentation(w){
 const d=w.document;
 return JSON.stringify({text:[...percentIds,'statusTitle','statusSub','batHighStatus','batLowStatus'].map(id=>[d.getElementById(id).style.display==='none'?'':d.getElementById(id).textContent,d.getElementById(id).style.display]),fills:batteryIds.map(id=>['fill','height','y'].map(attr=>d.getElementById(id).getAttribute(attr))),bolts:['batMainBolt','batHighBolt','batLowBolt'].map(id=>d.getElementById(id).className)});
}
for(const state of [0,1,2,3,4,5,6,7,8,9,10]){
 const normal=session(),cut=session();try{
  const a=normal.render({input:true,state}),b=cut.render({input:true,state,fl2:32});
  check(presentation(normal.w)===presentation(cut.w),'valid input isolates every charge display surface from PATH_CUT: '+state);
  for(let i=0;i<100;i++){normal.w.updateChargingAnim();cut.w.updateChargingAnim();}
  check(presentation(normal.w)===presentation(cut.w),'valid-input charging animations and colors are unchanged with the bit set: '+state);
  check(a.pctPack===b.pctPack&&b.pctPack===75&&a.isCharging===b.isCharging,'valid-input percentage and real charging metadata are never overridden: '+state);
 }finally{normal.dom.window.close();cut.dom.window.close();}
}
for(const state of [0,1,2,3,5,10]){
 const s=session();try{
  const d=s.render({state,fl2:32}),doc=s.w.document;
  check(d.pctPack===5&&d.fillPct===5,'no-input PATH_CUT caps the pack percentage: '+state);
  check(percentIds.every(id=>doc.getElementById(id).textContent==='5%'&&doc.getElementById(id).style.display!=='none'),'all three batteries show low numbers even if the last charger state is stale: '+state);
  check(batteryIds.every(id=>+doc.getElementById(id).getAttribute('height')<=79*.05+.001)&&doc.getElementById('batMainFill').getAttribute('fill')==='url(#gMainL)'&&doc.getElementById('batHighFill').getAttribute('fill')==='url(#gl)'&&doc.getElementById('batLowFill').getAttribute('fill')==='url(#gl)','all three no-input battery fills stay red and low: '+state);
  check(doc.getElementById('statusTitle').textContent==='باتری خالی است و مسیر خروجی قطع است'&&doc.getElementById('statusSub').textContent==='','no-input cut message contains no mixed-in charging scenario: '+state);
  check(d.isCharging===(state===1||state===2)&&d.state1===state&&d.state2===state&&s.w.readChargingGate()===d.isCharging,'display override never changes real charger metadata or diagnostic clock gate: '+state);
  check(d.vPackCal===27000&&d.rawPackDis===100&&d.rawPackChg===75&&d.pctPackStable===100&&d.pctLowStable===100&&d.pctHighStable===100,'measured voltage and all three voltage stabilizers remain untouched: '+state);
  for(let i=0;i<100;i++)s.w.updateChargingAnim();
  check(batteryIds.every(id=>+doc.getElementById(id).getAttribute('height')<4.1)&&!doc.getElementById('batHighBolt').classList.contains('show')&&!doc.getElementById('batLowBolt').classList.contains('show'),'animation ticks cannot refill no-input cut batteries or add charging bolts: '+state);
  const restored=s.render();
  check(restored.pctPack===100&&percentIds.every(id=>doc.getElementById(id).textContent==='100%'),'clearing the bit restores all three normal discharge percentages immediately: '+state);
 }finally{s.dom.window.close();}
}
for(const [v,want] of [[20000,0],[21000,0],[21120,2],[21300,5],[27000,5],[31000,5]]){
 const s=session();try{const d=s.render({v,fl2:32});check(d.pctPack===want&&percentIds.every(id=>s.w.document.getElementById(id).textContent===want+'%'),'no-input override never raises a lower percentage on any battery: '+v);}finally{s.dom.window.close();}
}
for(const fl2 of [1,2,4,8,16,64,127]){
 const s=session();try{const d=s.render({fl2});check(d.pctPack===((fl2&32)?5:100),'only the exact PATH_CUT bit controls the override: '+fl2);}finally{s.dom.window.close();}
}
for(const [args,title] of [[{on:0},'ارتباط با برد قطع است'],[{fault:64},'باتری قطع شده'],[{fault:128},'خطای فنی'],[{fault:1},'خطای اندازه‌گیری ولتاژ'],[{dead:1},'باتری خراب'],[{fl2:34},'قفل عدم‌توازن'],[{fl2:48},'باتری ضعیف']]){
 const s=session();try{const d=s.render({...args,fl2:args.fl2||32});check(d.pctPack===5&&s.w.document.getElementById('statusTitle').textContent===title,'empty display never masks a higher-priority warning: '+title);}finally{s.dom.window.close();}
}
{
 const s=session(),control=session();try{
  for(let i=0;i<5;i++){
   s.render({fl2:32});s.render({input:true,state:1,fl2:32});control.render({input:true,state:1});
   for(let tick=0;tick<100;tick++){s.w.updateChargingAnim();control.w.updateChargingAnim();}
   check(presentation(s.w)===presentation(control.w),'input return restores normal charge presentation without waiting for the bit to clear: '+i);
   s.render({fl2:32});check(percentIds.every(id=>s.w.document.getElementById(id).textContent==='5%'),'input loss reapplies all three low indicators without cached charging state: '+i);
   s.render();control.render();
   check(presentation(s.w)===presentation(control.w),'clearing the bit restores normal no-input presentation: '+i);
  }
 }finally{s.dom.window.close();control.dom.window.close();}
}
{
 const s=session();try{
  s.render({fl2:32,low:10500,high:16500});
  check(s.w.document.getElementById('batLowPct').textContent==='0%'&&s.w.document.getElementById('batHighPct').textContent==='5%','unequal half batteries are capped independently and zero is never raised to five');
 }finally{s.dom.window.close();}
}
/*
 * A lost board link must not blank the batteries and must not invent a number:
 * the last measured values stay, and each battery carries the offline stamp.
 */
const OFF_OFF='bdg warn offline-badge', OFF_ON='bdg warn offline-badge show';
{
 const s=session();try{
  const doc=s.w.document;
  /* A float (state 3) frame shows all three numbers: charging hides them. */
  s.render({input:true,state:3});
  const stamps=['batMainOffline','batHighOffline','batLowOffline'].map(id=>doc.getElementById(id).className);
  check(stamps.every(cls=>cls===OFF_OFF),'no offline stamp is shown while telemetry is fresh');
  const live={pack:doc.getElementById('batPct').textContent,hi:doc.getElementById('batHighPct').textContent,lo:doc.getElementById('batLowPct').textContent};
  s.render({on:0});
  check(doc.getElementById('batPct').textContent===live.pack&&doc.getElementById('batHighPct').textContent===live.hi&&doc.getElementById('batLowPct').textContent===live.lo,
    'a lost link keeps the last measured pack and battery percentages instead of blanking or defaulting them');
  check(['batMainOffline','batHighOffline','batLowOffline'].every(id=>doc.getElementById(id).className===OFF_ON),
    'a lost link stamps all three batteries as offline');
  const heights=[...['batMainFill','batHighFill','batLowFill'].map(id=>+doc.getElementById(id).getAttribute('height'))];
  check(heights.every(h=>h>0),'a lost link never empties the battery fills it last measured');
  s.render({input:true,state:1,on:1});
  check(['batMainOffline','batHighOffline','batLowOffline'].every(id=>doc.getElementById(id).className===OFF_OFF),
    'fresh telemetry removes the offline stamp again');
 }finally{s.dom.window.close();}
}
{
 const s=session();try{
  const doc=s.w.document;
  s.render({on:0});
  check(['batPct','batHighPct','batLowPct'].every(id=>doc.getElementById(id).textContent==='--'),
    'a panel that never received a measurement shows dashes, not a percentage');
  check(['batMainOffline','batHighOffline','batLowOffline'].every(id=>doc.getElementById(id).className===OFF_ON),
    'a panel that never received a measurement still says the link is offline');
  s.render({input:false,v:27000});
  check(doc.getElementById('batPct').textContent!=='--','the first real measurement replaces the dashes');
 }finally{s.dom.window.close();}
}
// The generated preview must not tie its charge sliders to discharge sliders.
(async()=>{
 const preview=fs.readFileSync(path.join(__dirname,'../simple_preview.html'),'utf8');
 const {VirtualConsole}=require('jsdom');
 const errors=[],vc=new VirtualConsole();vc.on('jsdomError',e=>errors.push(e.message));
 const dom=new JSDOM(preview,{runScripts:'dangerously',url:'file:///panel.html',virtualConsole:vc,
  beforeParse(w){w.HTMLCanvasElement.prototype.getContext=()=>null;w.setInterval=()=>0;}});
 try{
  const w=dom.window;
  for(let i=0;i<6;i++)await new Promise(r=>setImmediate(r));
  const sliders=[...w.document.querySelectorAll('#pg3 .simrow')];
  function setSlider(label,value){
   const row=sliders.find(e=>e.textContent.includes(label));
   assert.ok(row,'preview slider '+label);const input=row.querySelector('input');
   input.value=value;input.dispatchEvent(new w.Event('input',{bubbles:true}));
  }
  setSlider('۱۰۰٪ دشارژ',27000);setSlider('۱۰۰٪ شارژ',30000);
  let data=await (await w.fetch('/t')).json();
  check(data.pv[5]===27000&&data.pv[13]===30000,'native preview sliders retain independent discharge and charge ceilings');
  setSlider('۱۰۰٪ دشارژ',28000);
  data=await (await w.fetch('/t')).json();
  check(data.pv[5]===28000&&data.pv[13]===30000,'editing the preview discharge ceiling leaves charge unchanged');
  await w.fetch('/sim?p119=23000&p120=29000',{method:'POST'});
  data=await (await w.fetch('/t')).json();
  check(data.pv[4]===21000&&data.pv[5]===28000&&data.pv[12]===23000&&data.pv[13]===29000,'offline simulator parameter route accepts separate charge bounds');
  check(!errors.length,'independent preview controls produce no browser script errors');
 }finally{dom.window.close();}
})().catch(e=>{failures++;console.error(e);}).finally(()=>{
 console.log(`${checks} BATTERY PERCENT CHECKS; ${failures} FAILURES`);
 if(failures)process.exitCode=1;
});
