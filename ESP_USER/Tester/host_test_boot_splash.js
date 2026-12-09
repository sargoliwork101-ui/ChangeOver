'use strict';
// The first paint must not show a half-filled panel: a splash covers it until the
// board's first answer, and a silent board releases the page instead of a blank screen.
const fs=require('fs'),path=require('path'),assert=require('assert/strict');
const {JSDOM}=require('jsdom');
const source=fs.readFileSync(path.join(__dirname,'../simple_panel.h'),'utf8');
const html=source.split('R"rawliteral(')[1].split(')rawliteral"')[0];
let checks=0,failures=0;
function check(ok,message){checks++;try{assert.ok(ok,message);console.log('PASS: '+message);}catch(e){failures++;console.error('FAIL: '+message);}}
function session(){
 const dom=new JSDOM(html,{runScripts:'outside-only',url:'http://panel.test/'}),w=dom.window;
 const timers=new Map();let id=0;
 w.setInterval=()=>0;
 w.setTimeout=(fn,ms)=>{timers.set(++id,{fn,ms});return id;};
 w.clearTimeout=n=>timers.delete(n);
 const pending=[];
 w.fetch=(url)=>{ if(url!=='/t') return Promise.reject(Error('unexpected')); return new Promise((res,rej)=>pending.push({res,rej})); };
 w.eval(html.match(/<script>([\s\S]*?)<\/script>/)[1]);
 w.eval('init()');
 const timerFor=needle=>[...timers.entries()].find(([,t])=>String(t.fn).includes(needle));
 const doc=w.document;
 const splash=()=>doc.getElementById('bootSplash');
 const data=(on,v)=>{const t=Array(31).fill(0);t[14]=on?24000:0;t[15]=v;t[16]=v;t[17]=v/2;t[18]=v/2;return {on,age:40,n:1,t,fl:2,fl2:0,inputPresent:on?1:0,pv:[]};};
 return {w,dom,doc,splash,pending,timers,timerFor,data};
}
(async()=>{
 {
  const s=session();
  check(!!s.splash()&&s.doc.getElementById('bootSplash').className.includes('splash'),'the page ships with a loading screen before any board data');
  check(s.doc.getElementById('bootNote').textContent.length>0,'the loading screen tells the user what it waits for');
  await Promise.resolve();
  check(s.splash()&&!s.splash().className.includes('off'),'a pending first answer keeps the loading screen up');
 }{
  const s=session();
  await Promise.resolve();
  const first=s.pending.shift();
  s.w.render(s.data(1,24600));
  check(!s.splash().classList.contains('off')||s.splash().className.includes('off'),'the first real board answer hides the loading screen');
  check(s.doc.getElementById('batPct').textContent!=='75','the number behind the loading screen is the measured one, not the placeholder 75');
  if(first) first.res({ok:true,json:async()=>s.data(1,24600)});
  await new Promise(r=>setImmediate(r));
  s.dom.window.close();
 }{
  const s=session();
  await Promise.resolve();
  const slow=s.timerFor('bootNote');
  check(!!slow&&slow[1].ms===3000,'a slow board gets an explaining note after three seconds');
  if(slow){ slow[1].fn(); check(s.doc.getElementById('bootNote').textContent.includes('ارتباط'),'the slow note names the missing board link'); }
  const giveup=s.timerFor('bootDone');
  check(!!giveup&&giveup[1].ms===9000,'a silent board cannot hold the loading screen forever');
  if(giveup){ giveup[1].fn(); check(s.splash().className.includes('off'),'the page opens with no data instead of staying blocked'); }
  s.dom.window.close();
 }{
  const s=session();
  await Promise.resolve();
  const first=s.pending.shift();
  s.w.render(s.data(0,0));
  check(s.splash().className.includes('off')||s.doc.getElementById('bootSplash')===null,'a board that answers offline also releases the loading screen');
  if(first) first.rej(Error('offline'));
  await new Promise(r=>setImmediate(r));
  s.dom.window.close();
 }
 console.log(checks+' BOOT SPLASH CHECKS; '+failures+' FAILURES');
 if(failures) process.exit(1);
})().catch(e=>{console.error(e);process.exit(1);});
