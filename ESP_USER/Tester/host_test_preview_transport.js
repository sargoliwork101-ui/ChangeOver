'use strict';
// HTTP previews must never manufacture successful resets when their real server is unavailable.
const fs=require('fs'),path=require('path'),assert=require('assert/strict');
const {JSDOM,VirtualConsole}=require('jsdom');
const html=fs.readFileSync(path.join(__dirname,'..','simple_preview.html'),'utf8');
const flush=async()=>{for(let i=0;i<8;i++)await new Promise(r=>setImmediate(r));};
let checks=0;
function check(ok,why){assert.ok(ok,why);checks++;console.log('PASS: '+why);}
(async()=>{
 for(const failure of ['network','404','no-fetch']){
  const calls=[];let failReset=false;
  const dom=new JSDOM(html,{url:'http://preview.test/',runScripts:'dangerously',virtualConsole:new VirtualConsole(),beforeParse(w){
   w.HTMLCanvasElement.prototype.getContext=()=>null;w.setInterval=()=>0;
   if(failure!=='no-fetch')w.fetch=async(url,options)=>{
    const route=String(url).split('?')[0];calls.push({route,options});
    if(route==='/t'){
     if(failure==='network')throw Error('connection lost');
     return {ok:false,status:404,text:async()=>'missing'};
    }
    if(route==='/factory/reset'&&failReset)throw Error('reset response lost');
    return {ok:false,status:503,json:async()=>({ok:0,e:'real-server-failure'}),text:async()=>'{"ok":0,"e":"real-server-failure"}'};
   };
  }});
  try{
   await flush();await dom.window.fetch('/t').catch(()=>{});
   const mutations=[['/login','user=admin&pass=admin'],['/factory/reset','confirm=ERASE_ESP'],['/evt/format',''],['/evt/clr',''],['/wifi','ssid=real-network&pass=real-password'],['/pack/settings','limit=300&revision=0'],['/work/reset','confirm=START_WORK_PERIOD&revision=0']];
   for(const [url,body] of mutations){
    const before=calls.filter(c=>c.route===url).length;
    let response,error;try{response=await dom.window.fetch(url,{method:'POST',body});}catch(e){error=e;}
    if(failure==='no-fetch')check(!!error&&!response,'HTTP without fetch rejects instead of silently using a simulated '+url);
    else {
     check(calls.filter(c=>c.route===url).length===before+1,'after '+failure+', '+url+' still reaches the real server exactly once');
     check(response.status===503&&(await response.json()).e==='real-server-failure','real failure is preserved for '+url+', never replaced by a demo result');
    }
   }
   failReset=true;
   await assert.rejects(dom.window.fetch('/factory/reset',{method:'POST',body:'confirm=ERASE_ESP'}));
   check(true,'lost reset response propagates as uncertainty, never simulated erasure');
  }finally{dom.window.close();}
 }
 console.log('ALL '+checks+' PREVIEW TRANSPORT CHECKS PASSED');
})().catch(e=>{console.error(e);process.exitCode=1;});
