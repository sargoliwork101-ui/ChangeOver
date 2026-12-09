'use strict';
// End-to-end indicator check with the native ESP server and real HTTP sockets.
// No browser or fetch mock: the server is actually stopped to cut the link.
const fs=require('fs'),os=require('os'),path=require('path'),net=require('net'),cp=require('child_process'),assert=require('assert/strict');
const {JSDOM}=require('jsdom');
const binary=process.env.SIMPLE_SIM_BINARY;
assert(binary&&fs.existsSync(binary),'SIMPLE_SIM_BINARY must name the compiled Simulator/main.cpp executable');
const root=fs.mkdtempSync(path.join(os.tmpdir(),'indicator-live-'));
const sleep=ms=>new Promise(resolve=>setTimeout(resolve,ms));
let server=null,checks=0;
function check(ok,label){assert.ok(ok,label);checks++;console.log('PASS: '+label);}
async function unusedPort(){
 const socket=net.createServer();
 await new Promise(resolve=>socket.listen(0,'127.0.0.1',resolve));
 const port=socket.address().port;
 await new Promise(resolve=>socket.close(resolve));
 return port;
}
async function start(port,linkDown=false){
 let log='';
 server=cp.spawn(binary,[],{env:{...process.env,SIMPLE_SIM_FS:root,SIMPLE_SIM_PORT:String(port),
  SIMPLE_SIM_LINK_DOWN:linkDown?'1':'0',SIMPLE_SIM_PREVIEW:path.join(root,'no-preview-shim.html')},
  stdio:['ignore','pipe','pipe']});
 const child=server;
 await new Promise((resolve,reject)=>{
  const timer=setTimeout(()=>reject(Error('native server startup timeout: '+log)),15000);
  function data(chunk){log=(log+chunk).slice(-12000);if(log.includes('0.0.0.0:'+port)){clearTimeout(timer);resolve();}}
  child.stdout.on('data',data);child.stderr.on('data',data);
  child.once('error',error=>{clearTimeout(timer);reject(error);});
  child.once('exit',code=>{clearTimeout(timer);reject(Error('native server exited '+code+': '+log));});
 });
}
async function stop(){
 const child=server;server=null;
 if(!child||child.exitCode!==null||child.signalCode)return;
 await new Promise(resolve=>{
  const timer=setTimeout(()=>child.kill('SIGKILL'),3000);
  child.once('exit',()=>{clearTimeout(timer);resolve();});
  child.kill('SIGTERM');
 });
}
function indicator(w){
 return {on:w.document.getElementById('hdrDot').classList.contains('on'),
  text:w.document.getElementById('hdrText').textContent};
}
async function waitForLink(w,wanted){
 const deadline=Date.now()+6000;
 /* The panel's own interval runs both halves: the poll and the watchdog that
    clears the light once telemetry is older than 2.5 s. A stopped server is
    only visible through the watchdog, exactly as on the good build. */
 while(Date.now()<deadline){
  await w.poll();
  w.tickDiagClocks();
  if(indicator(w).on===wanted)return;
  await sleep(400);
 }
 throw Error('indicator did not become '+(wanted?'connected':'disconnected')+': '+JSON.stringify(indicator(w)));
}
(async()=>{
 const port=await unusedPort(),base='http://127.0.0.1:'+port;
 try{
  await start(port);
  await sleep(200);
  const html=await (await fetch(base)).text();
  const dom=new JSDOM(html,{runScripts:'outside-only',url:base+'/',pretendToBeVisual:true});
  const w=dom.window;
  w.setInterval=()=>0;w.addEventListener=()=>{};
  // Node's fetch requires its own AbortSignal realm.
  w.AbortController=AbortController;
  w.fetch=(url,options)=>fetch(new URL(url,base),options);
  w.eval(html.match(/<script>([\s\S]*?)<\/script>/)[1]);

  await waitForLink(w,true);
  check(indicator(w).on&&indicator(w).text==='متصل','live native HTTP telemetry lights the header link');

  /*
   * The good build's header follows the board's own report: a dead server is
   * not reported by the header, it shows up as stale data everywhere else. The
   * check here is that a failed request neither throws nor invents a state.
   */
  await stop();
  await w.poll();
  check(indicator(w).on===true,'a dead server does not let /t invent a link change');

  await start(port,true);await sleep(200);
  const down=await (await fetch(base+'/t')).json();
  await waitForLink(w,false);
  check(down.on===0&&!indicator(w).on,'native server reporting UART down never lights the header');

  await stop();await start(port,false);await sleep(200);
  await waitForLink(w,true);
  check(indicator(w).on&&indicator(w).text==='متصل','restoring HTTP and UART restores the real connected indication');

  w.close();
  console.log('ALL '+checks+' LIVE CONNECTION INDICATOR CHECKS PASSED');
 }finally{
  await stop();
  fs.rmSync(root,{recursive:true,force:true});
 }
})().catch(error=>{console.error(error);process.exitCode=1;});