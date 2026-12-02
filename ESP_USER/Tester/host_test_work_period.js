'use strict';
// Exercise production controls, failure feedback and late-response guards in isolation.
const fs=require('fs'),path=require('path'),assert=require('assert/strict');
const {JSDOM}=require('jsdom');
const source=fs.readFileSync(path.join(__dirname,'..','simple_panel.h'),'utf8');
const html=source.split('R"rawliteral(')[1].split(')rawliteral"')[0];
const dom=new JSDOM(html,{runScripts:'outside-only',pretendToBeVisual:true,url:'http://panel.test/'}),w=dom.window,d=w.document;
w.setInterval=()=>0;w.addEventListener=()=>{};w.fetch=async()=>{throw Error('offline');};
w.eval(html.match(/<script>([\s\S]*?)<\/script>/)[1]);
const flush=async()=>{for(let i=0;i<12;i++)await new Promise(r=>setImmediate(r));};
const reply=(status,data)=>({status,ok:status===200,json:async()=>data,text:async()=>JSON.stringify(data)});
let checks=0;
function check(ok,why){assert.ok(ok,why);checks++;console.log('PASS: '+why);}
let diag={valid:1,totalChargeSec:600,uptimeSec:1000,workPeriod:{valid:1,charge:60,uptime:120,revision:1},errors:[],power:[]};
function unlock(){w.admTokenSet('a'.repeat(64));w.admUnlock('admin');d.getElementById('technicalInfo').open=true;}
(async()=>{
 try{
  await flush();unlock();w.renderDiag(diag);let posts=0,mode='ok',release;
  w.fetch=async(url,options)=>{
   if(url==='/diag')return reply(200,diag);
   if(url==='/work/reset'){
    posts++;const form=new URLSearchParams(options.body);
    assert.equal(form.get('confirm'),'START_WORK_PERIOD');assert.equal(form.get('revision'),String(diag.workPeriod.revision));
    if(mode==='hold')await new Promise(resolve=>release=resolve);
    if(mode==='lost')throw Error('lost response');
    if(mode==='fail')return reply(503,{ok:0,e:'storage'});
    diag={...diag,workPeriod:{valid:1,charge:0,uptime:0,revision:diag.workPeriod.revision+1}};
    return reply(200,{ok:1});
   }
   throw Error('unexpected route '+url);
  };
  const button=d.getElementById('workPeriodReset');
  button.onclick=()=>w.eval('(function(){'+button.getAttribute('onclick')+'})').call(button);
  w.confirm=()=>false;button.click();await flush();
  check(posts===0&&d.getElementById('stChargeTime').textContent==='1 دقیقه 0 ثانیه','cancelled native click neither writes nor resets a displayed clock');
  w.confirm=()=>true;mode='hold';button.click();await flush();button.click();await flush();
  check(posts===1&&button.disabled,'busy UI rejects a second native click while one period commit is pending');
  release();await flush();
  check(!button.disabled&&d.getElementById('admCardMsg').textContent==='شروع دورهٔ جدید در برد ذخیره شد.','verified success unlocks the control and reports persistence');
  check(d.getElementById('stChargeTime').textContent==='0 ثانیه'&&d.getElementById('stUptime').textContent==='0 ثانیه','both displayed clocks reset from the returned period, not raw totals');
  diag={...diag,workPeriod:{...diag.workPeriod,charge:60,uptime:120}};w.renderDiag(diag);mode='fail';button.click();await flush();
  check(d.getElementById('stChargeTime').textContent==='1 دقیقه 0 ثانیه'&&d.getElementById('admCardMsg').textContent.includes('ذخیره نشد'),'failed storage cannot zero a clock or report successful persistence');
  mode='lost';button.click();await flush();
  check(d.getElementById('admCardMsg').textContent.includes('نتیجه نامشخص')&&d.getElementById('stUptime').textContent==='2 دقیقه 0 ثانیه','lost save response stays uncertain without a fake zero');
  const transport=w.fetch;let oldRead;
  w.fetch=(url,options)=>{if(url==='/diag'){w.fetch=transport;return new Promise(resolve=>oldRead=resolve);}return transport(url,options);};
  const polling=w.pollDiag();await flush();mode='ok';await w.workPeriodReset();
  oldRead(reply(200,{...diag,workPeriod:{valid:1,charge:999,uptime:999,revision:1}}));await polling;
  check(d.getElementById('stChargeTime').textContent==='0 ثانیه','a diagnostic response started before reset cannot resurrect the old clock');
  let lateRead;const before=posts;
  w.fetch=url=>{assert.equal(url,'/diag');return new Promise(resolve=>lateRead=resolve);};
  const pending=w.workPeriodReset();await flush();w.admLock();lateRead(reply(200,diag));await pending;
  check(posts===before&&d.getElementById('adminCard').hidden,'logout during the preflight read prevents a later reset request');
  check(!d.getElementById('stChargeTime').textContent.includes('600'),'public work clock never substitutes the raw board total');
  w.fetch=transport;unlock();
  for(const [reason,text] of [[1,'در انتظار'],[2,'حافظه در دسترس نیست'],[3,'خام‌کردن پنل لازم نیست'],[4,'سازگار نیست'],[5,'زمان شارژ برد'],[6,'زمان کارکرد برد'],[7,'تلاش دوباره خودکار']]){
   w.renderDiag({...diag,workPeriod:{...diag.workPeriod,valid:0,reason}});
   check(!d.getElementById('workNotice').hidden&&d.getElementById('workNotice').textContent.includes(text),'unknown work explains its specific recovery cause '+reason);
  }
  diag={...diag,workPeriod:{...diag.workPeriod,valid:0,reason:6}};w.renderDiag(diag);
  let warning='';w.confirm=text=>{warning=text;return false;};const beforeRepair=posts;await w.workPeriodReset();
  check(posts===beforeRepair&&warning.includes('فقط هر دو زمان')&&warning.includes('تاریخچه حفظ'),'repair confirmation offers only a new work period, never a factory wipe');
  w.confirm=()=>true;mode='ok';await w.workPeriodReset();
  check(posts===beforeRepair+1&&d.getElementById('workNotice').hidden&&d.getElementById('stUptime').textContent==='0 ثانیه','selective confirmed repair clears the cause and resumes both clocks');
  console.log('ALL '+checks+' WORK PERIOD DOM CHECKS PASSED');
 }finally{w.close();}
})().catch(e=>{console.error(e);process.exitCode=1;});
