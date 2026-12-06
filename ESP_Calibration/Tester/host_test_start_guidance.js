/* [EN] Real panel start guidance: unknown boot readiness never becomes a local timer or success. */
'use strict';
const fs=require('fs'),path=require('path'),vm=require('vm'),assert=require('assert');
const source=fs.readFileSync(path.join(__dirname,'../plink_panel.h'),'utf8');
let checks=0;
function check(ok,msg){assert.ok(ok,msg);checks++;console.log('  ok   '+msg);}
function extract(name){const start=source.indexOf('async function '+name+'(');assert.ok(start>=0);let depth=0;const open=source.indexOf('{',start);for(let i=open;i<source.length;i++){if(source[i]==='{')depth++;if(source[i]==='}'&&!--depth)return source.slice(start,i+1);}throw Error(name);}
const hint=source.match(/const MANUAL_WAIT_HINT=('[^']*');/)[1];
function world(){let clock=0;const writes=[],logs=[];const c={W:{},WSC:{BAT1:[1],BOTH:[1,2]},D:{fl:0},writes,logs,Date:{now:()=>clock},wchk:()=>{},setv:async(id,v)=>{writes.push([id,v]);},sl:async ms=>{clock+=ms;},localStorage:{getItem:()=>null,setItem:()=>{}},wlog:async text=>logs.push(text),wsync:async()=>{},WSIG:null};vm.createContext(c);vm.runInContext('const MANUAL_WAIT_HINT='+hint+';'+extract('wprepare'),c);return c;}
(async()=>{
 const guide=source.match(/<details class="ds" id="bootStartGuide">([\s\S]*?)<\/details>/)[1];
 check(guide.includes('حداقل یک دقیقه')&&guide.includes('هر دو باتری تا شروع واقعی شارژ'),'guide explains minimum wait and both-pack requirement');
 check(guide.includes('نه وضعیت زنده')&&guide.includes('زمان باقی‌مانده را نمی‌فرستد'),'guide does not pretend to report live readiness');
 check(source.includes('زمان تأیید باتری هر کانال و پایداری ورودی')&&source.includes('زمان‌های تأیید می‌توانند هم‌زمان'),'settle guidance describes both stamps without adding their waits');
 check(source.includes('مبنای تخلیهٔ عمیق یک ولت پایین‌تر')&&source.includes('حضور هر دو نیم‌باتری تا شروع واقعی شارژ'),'existing threshold hints include new firmware roles');
 let c=world(),error;try{await c.wprepare('BOTH');}catch(e){error=String(e);}
 check(error&&error.includes('تأیید نشد')&&error.includes('یکی از علت‌های ممکن'),'missing mode acknowledgement is unknown, not a definite boot diagnosis');
 check(!c.W.man&&c.W.act===null&&c.logs.length===0,'missing acknowledgement cannot start capture or write a run log');
 check(JSON.stringify(c.writes)==='[[16,0],[18,0],[11,1],[12,1],[19,1]]','timeout does not add commands, retry manual mode or change channel selection');
 c=world();c.setv=async(id,v)=>{c.writes.push([id,v]);if(id===19)throw 'برد مقدار را گزارش نکرد';};
 try{await c.wprepare('BAT1');}catch(e){error=String(e);}
 check(error.includes('برد مقدار را گزارش نکرد')&&error.includes('حداقل یک دقیقه'),'earlier setv failure preserves its cause and adds preparation guidance');
 check(!c.W.man&&c.logs.length===0,'parameter timeout also leaves capture stopped');
 c=world();c.wchk=()=>{throw 'پایان توسط کاربر';};try{await c.wprepare('BOTH');}catch(e){error=String(e);}
 check(error==='پایان توسط کاربر'&&c.writes.length===0,'cancellation is not relabeled as an unready board');
 c=world();c.D.fl=32;
 // A real Date constructor is needed only after the acknowledgement passes.
 c.Date=class extends Date{static now(){return 0;}};await c.wprepare('BAT1');
 check(c.W.man&&JSON.stringify(c.W.act)==='[1]'&&c.logs.length===1,'actual manual bit still permits the selected capture without a browser boot countdown');
 check(source.includes('آمادگی اولیهٔ برد در این پیام گزارش نمی‌شود'),'manual preconditions no longer claim complete readiness from incomplete telemetry');
 c=world();c.D.on=1;c.W.run=false;c.manOn=()=>false;c.mpre=()=>[];c.pmConfirm=async()=>true;
 const alerts=[];c.pmAlert=async msg=>alerts.push(String(msg));c.setv=async()=>{throw 'پاسخ برد نرسید';};
 vm.runInContext(extract('mset'),c);await c.mset(1);
 check(alerts.length===1&&alerts[0].includes('پاسخ برد نرسید')&&alerts[0].includes('یکی از علت‌های ممکن'),'direct manual entry preserves failure details without asserting a boot verdict');
 c.manOn=()=>true;await c.mset(0);
 check(alerts[1]==='پاسخ برد نرسید','manual exit failure is not mislabeled as a startup wait');

 console.log(checks+' START GUIDANCE CHECKS; 0 FAILURES');
})().catch(e=>{console.error(e);process.exitCode=1;});
