'use strict';
// Click the real factory-reset control through the HTTP preview, then inspect storage after exec/reboot.
const {chromium}=require('playwright-core');
const fs=require('fs'),os=require('os'),path=require('path'),net=require('net'),cp=require('child_process'),assert=require('assert/strict');
const binary=process.env.SIMPLE_SIM_BINARY,executablePath=process.env.CHROMIUM_PATH;
assert(binary&&executablePath,'SIMPLE_SIM_BINARY and CHROMIUM_PATH are required');
const root=fs.mkdtempSync(path.join(os.tmpdir(),'factory-browser-'));
let server,browser,log='',checks=0;
function check(ok,why){assert.ok(ok,why);checks++;console.log('PASS: '+why);}
const delay=ms=>new Promise(resolve=>setTimeout(resolve,ms));
(async()=>{
 try{
  const sock=net.createServer();await new Promise(resolve=>sock.listen(0,'127.0.0.1',resolve));const port=sock.address().port;await new Promise(resolve=>sock.close(resolve));
  server=cp.spawn(path.resolve(binary),[],{env:{...process.env,SIMPLE_SIM_FS:root,SIMPLE_SIM_PORT:String(port),SIMPLE_SIM_PREVIEW:path.resolve(__dirname,'..','simple_preview.html')},stdio:['ignore','pipe','pipe']});
  await new Promise((resolve,reject)=>{
   const timer=setTimeout(()=>reject(Error('startup timeout: '+log)),15000);
   const read=data=>{log=(log+data).slice(-60000);if(log.includes('0.0.0.0:'+port)){clearTimeout(timer);resolve();}};
   server.stdout.on('data',read);server.stderr.on('data',read);server.once('error',reject);
  });
  const base='http://127.0.0.1:'+port;
  browser=await chromium.launch({executablePath,headless:true,args:['--no-sandbox','--disable-dev-shm-usage']});
  const page=await browser.newPage();const errors=[];page.on('pageerror',e=>errors.push(e.message));
  await page.goto(base);await page.waitForFunction(()=>typeof factoryResetPanel==='function');
  // One failed read previously diverted subsequent writes into the browser-only mock for ten seconds.
  await page.route('**/t',route=>route.abort());
  await page.evaluate(()=>fetch('/t').catch(()=>{}));
  await page.evaluate(()=>admOpen());await page.locator('#admPass').fill('admin');await page.locator('#admLoginBtn').click();
  await page.waitForFunction(()=>!document.getElementById('adminCard').hidden);
  check(log.includes('POST /login -> 200'),'login after a failed telemetry read reaches the actual ESP program');
  const oldSession={ts:Math.floor(Date.now()/1000)-1234,start:Math.floor(Date.now()/1000)-4712,ch:1,dur:3478};
  // Stored history uses internal time; /diag applies the persisted user-clock offset.
  const historyPath=path.join(root,'charge_hist.json');
  const matchesStored=record=>Array.isArray(record)&&record.length===5&&
   record[0]===oldSession.ts&&record[1]===oldSession.ch&&record[2]===oldSession.dur&&
   record[3]===oldSession.start&&record[4]===1;
  function hasStoredSession(){
   if(!fs.existsSync(historyPath))return false;
   const record=JSON.parse(fs.readFileSync(historyPath,'utf8'));
   assert.equal(record.v,2,'history format must remain valid');
   return record.hist.some(matchesStored);
  }
  function hasShownSession(diag){
   const clock=JSON.parse(fs.readFileSync(path.join(root,'time.json'),'utf8'));
   assert.ok(clock.co===0||clock.co===1,'clock offset sign must be valid');
   assert.ok(Number.isInteger(clock.cm)&&clock.cm>=0,'clock offset magnitude must be valid');
   const offset=(clock.co?-1:1)*clock.cm;
   return diag.chargeHistory.some(event=>event.ts===oldSession.ts+offset&&
    event.start===oldSession.start+offset&&event.ch===oldSession.ch&&
    event.dur===oldSession.dur&&event.status==='complete');
  }
  fs.writeFileSync(path.join(root,'charge_hist.json'),JSON.stringify({v:2,hist:[[oldSession.ts,1,3478,oldSession.start,1]]}));
  await page.waitForFunction(async()=>{const d=await(await fetch('/diag')).json();return d.workPeriod?.valid===1;});
  const interruptedWork=fs.readFileSync(path.join(root,'work_period.txt'),'utf8');
  fs.writeFileSync(path.join(root,'work_period.txt.tmp'),interruptedWork);fs.writeFileSync(path.join(root,'work_period.txt'),'broken');
  await page.evaluate(async()=>{const response=await fetch('/wifi',{method:'POST',headers:admHeaders({'Content-Type':'application/x-www-form-urlencoded'}),body:'ssid=before-reset&pass=before-reset-secret'});if(!response.ok)throw Error('seed Wi-Fi');});
  // Wait for the Wi-Fi-change restart and authenticate the new process.
  await page.unroute('**/t');await delay(3000);await page.reload();
  await page.evaluate(()=>admOpen());await page.locator('#admPass').fill('admin');await page.locator('#admLoginBtn').click();
  await page.waitForFunction(()=>!document.getElementById('adminCard').hidden);
  const originalHistory=await page.evaluate(async()=>await(await fetch('/diag')).json());
  check(fs.readFileSync(path.join(root,'work_period.txt'),'utf8')===interruptedWork&&!fs.existsSync(path.join(root,'work_period.txt.tmp')),'ordinary process restart restores a complete interrupted work record without factory reset');
  check(!log.includes('POST /factory/reset')&&hasStoredSession(),'automatic work recovery retains the exact raw history and does not invoke factory reset');
  check(hasShownSession(originalHistory),'restored history applies the saved clock offset to both timestamps and preserves duration, channel and status');
  const saved=await page.evaluate(async()=>{
   const current=await(await fetch('/pack/settings',{headers:admHeaders()})).json();
   const response=await fetch('/pack/settings',{method:'POST',headers:admHeaders({'Content-Type':'application/x-www-form-urlencoded'}),body:'limit=347&revision='+current.revision});
   return await response.json();
  });
  check(saved.ok===1&&saved.limit===347&&fs.existsSync(path.join(root,'pack_review.txt')),'non-default maintenance data is really committed before factory reset');
  const repairPath=path.join(root,'work_period.txt'),packBeforeRepair=fs.readFileSync(path.join(root,'pack_review.txt'),'utf8');
  fs.writeFileSync(repairPath,'broken');fs.rmSync(repairPath+'.tmp',{force:true});
  await page.evaluate(async()=>{const r=await fetch('/wifi',{method:'POST',headers:admHeaders({'Content-Type':'application/x-www-form-urlencoded'}),body:'ssid=before-reset-repair&pass=before-reset-secret'});if(!r.ok)throw Error('repair restart');});
  await delay(2500);await page.reload();await page.waitForFunction(()=>typeof pollDiag==='function');
  await page.evaluate(()=>admOpen());await page.locator('#admPass').fill('admin');await page.locator('#admLoginBtn').click();
  await page.waitForFunction(()=>!document.getElementById('adminCard').hidden);await page.evaluate(()=>pollDiag());
  check(await page.locator('#workNotice').textContent().then(t=>t.includes('خام‌کردن پنل لازم نیست')),'unrecoverable work explains the non-factory recovery path in the real page');
  await page.locator('#technicalInfo').evaluate(e=>e.open=true);
  page.once('dialog',d=>d.dismiss());await page.locator('#workPeriodReset').click();
  check(fs.readFileSync(repairPath,'utf8')==='broken','cancelling selective recovery leaves the damaged work record untouched');
  page.once('dialog',d=>d.accept());await page.locator('#workPeriodReset').click();
  await page.waitForFunction(()=>document.getElementById('admCardMsg').textContent==='شروع دورهٔ جدید در برد ذخیره شد.');
  check(fs.readFileSync(repairPath,'utf8').startsWith('WP2,')&&await page.locator('#workNotice').isHidden(),'confirmed work-only recovery resumes clocks without a factory reset');
  const repaired=await page.evaluate(async()=>({d:await(await fetch('/diag')).json(),w:await(await fetch('/wifi',{headers:admHeaders()})).json()}));
  check(hasStoredSession()&&hasShownSession(repaired.d)&&repaired.w.ssid==='before-reset-repair'&&fs.readFileSync(path.join(root,'pack_review.txt'),'utf8')===packBeforeRepair,'work-only recovery preserves real old history, Wi-Fi settings and exact maintenance record');
  check(!log.includes('POST /factory/reset'),'automatic and confirmed selective recovery never invoke the destructive factory route');
  await page.waitForFunction(async()=>{const d=await(await fetch('/diag')).json();return d.workPeriod?.valid===1;});
  const workFile=path.join(root,'work_period.txt');
  const recreatedNames=['users.json','time.json'];
  check(recreatedNames.every(name=>fs.existsSync(path.join(root,name))),'normal account and clock files already exist before reset');
  const obsolete=['old-private-file','.old-private-file','old-directory/nested-private-file'];
  for(const name of obsolete){fs.mkdirSync(path.dirname(path.join(root,name)),{recursive:true});fs.writeFileSync(path.join(root,name),'must be erased');}
  await page.route('**/t',route=>route.abort());await page.evaluate(()=>fetch('/t').catch(()=>{}));
  await page.evaluate(()=>showTab(2));await page.locator('.admin-section').filter({has:page.locator('#admFactoryReset')}).evaluate(e=>e.open=true);
  let notice='',confirmations=0;
  page.on('dialog',async dialog=>{if(dialog.type()==='confirm'){confirmations++;await dialog.accept();}else{notice=dialog.message();await dialog.accept();}});
  const responseWait=page.waitForResponse(r=>r.url()===base+'/factory/reset'&&r.request().method()==='POST',{timeout:15000});
  await page.locator('#admFactoryReset').click();const response=await responseWait;const result=await response.json();
  check(response.ok()&&result.ok===1&&result.erased===1,'real factory POST confirms an erased filesystem, not a simulated browser result: '+JSON.stringify(result));
  check(confirmations===1&&obsolete.every(name=>!fs.existsSync(path.join(root,name))),'confirmed reset removes old normal, hidden and nested data before success');
  check([...recreatedNames,'wifi.json','pack_review.txt','charge_hist.json','work_period.txt'].every(name=>!fs.existsSync(path.join(root,name))),'old program files are absent during the reset barrier, before the next boot can recreate them');
  await delay(2500);await page.unroute('**/t');await page.reload();
  check(notice.includes('پنل پاک شد')&&notice.includes('123456789'),'only verified erasure announces default credentials');
  check(log.includes('POST /factory/reset -> 200')&&log.split('اجرای دوبارهٔ برنامه').length>=3,'factory action reaches the server and performs a real process restart');
  check(await page.locator('#adminCard').isHidden(),'old browser session is locked after factory reboot');
  await page.waitForFunction(async()=>{const d=await(await fetch('/diag')).json();return d.workPeriod?.valid===1;});
  const freshWork=fs.readFileSync(workFile,'utf8');
  const work=await page.evaluate(async()=>await(await fetch('/diag')).json());
  check(freshWork.startsWith('WP2,')&&work.workPeriod.revision===1&&work.workPeriod.charge<=2&&work.workPeriod.uptime<=2,'factory reboot automatically creates one fresh zero period for both clocks');
  check(work.totalChargeSec>1000,'factory period reset leaves the real board total charge time intact');
  const packZero=await page.evaluate(async()=>await(await fetch('/pack')).json());
  check(work.chargeCountCh1>0&&work.chargeCountCh2>0&&packZero.valid===1&&packZero.count===0&&packZero.progress===0&&packZero.replaced===0,'factory resets public pack work despite nonzero real lifetime board counts and without a fake replacement');
  check(work.workPeriod.packValid===1&&work.workPeriod.upper===0&&work.workPeriod.lower===0,'factory also resets both public per-battery counts');
  await page.evaluate(()=>showTab(1));await page.waitForFunction(()=>document.querySelector('#packWork .wear-number').textContent==='۰');
  check(await page.locator('#packWork .wear-number').textContent()==='۰','real public pack card displays zero after factory reset');
  await page.evaluate(d=>renderDiag(d),work);
  check(await page.locator('#batHighChargeCount').textContent()==='0'&&await page.locator('#batLowChargeCount').textContent()==='0','actual battery cards display the fresh zero origin, not lifetime board counts');
  check(await page.evaluate(d=>document.getElementById('boardInfo').textContent==='زمان کل شارژ: '+fmtSecLive(d.workPeriod.charge)+'کارکرد: '+fmtSecLive(d.workPeriod.uptime)+'ساعت برد: '+fmtTime(d.boardTime),work),'board details also start from the factory period and preserve the genuine board clock');

  await page.evaluate(()=>admOpen());await page.locator('#admPass').fill('admin');await page.locator('#admLoginBtn').click();
  await page.waitForFunction(()=>!document.getElementById('adminCard').hidden);
  const wifi=await page.evaluate(async()=>await(await fetch('/wifi',{headers:admHeaders()})).json());
  check(wifi.ssid==='changeover_userpannel','custom Wi-Fi is gone and factory network defaults survive the reboot');
  check(obsolete.every(name=>!fs.existsSync(path.join(root,name))),'erased old files never return from stale RAM after reboot');
  const defaults=await page.evaluate(async()=>await(await fetch('/pack/settings',{headers:admHeaders()})).json());
  check(defaults.ok===1&&defaults.limit===300&&defaults.at===0&&defaults.revision===0,'old maintenance values are gone rather than merely hidden behind a fresh file list');
  await page.waitForFunction(()=>document.getElementById('wearLimit').value==='300');
  check(await page.locator('#wearLimit').inputValue()==='300','factory boot puts the 300-charge program default in the real settings input');
  check(fs.existsSync(path.join(root,'users.json')),'the account file is legitimately recreated with the same name after a verified erase');
  const userBytes=fs.readFileSync(path.join(root,'users.json'));
  const clock=await page.evaluate(async()=>await(await fetch('/clock?sec='+Math.floor(Date.now()/1000)+'&tz=0',{method:'POST'})).json());
  check(clock.ok===1&&fs.existsSync(path.join(root,'time.json')),'fresh automatic clock data can recreate the old clock filename without a reset failure');
  const snapshot=await page.evaluate(async()=>await(await fetch('/evt/snap',{method:'POST',headers:admHeaders()})).json());
  const logName=fs.readdirSync(root).find(name=>/^evt-\d{8}\.csv$/.test(name));
  check(snapshot.ok===1&&!!logName,'new observations may create a valid log after factory reboot');
  const logPrefix=fs.readFileSync(path.join(root,logName));
  for(let refresh=0;refresh<2;refresh++){
   await page.reload();await page.waitForFunction(()=>typeof admHeaders==='function');
   const fresh=await page.evaluate(async()=>{
    const headers=admHeaders();
    const [wifi,pack,history,storage]=await Promise.all(['/wifi','/pack/settings','/diag','/evt/fs'].map(url=>fetch(url,{headers}).then(r=>r.json())));
    return {wifi,pack,history,storage};
   });
   check(fresh.wifi.ssid==='changeover_userpannel'&&fresh.pack.limit===300,'refresh '+refresh+' retains defaults, not the erased custom settings');
   check(fs.readFileSync(workFile,'utf8')===freshWork,'refresh '+refresh+' cannot silently start another work period');
   check(await page.evaluate(d=>{renderDiag(d);return document.getElementById('boardInfo').textContent==='زمان کل شارژ: '+fmtSecLive(d.workPeriod.charge)+'کارکرد: '+fmtSecLive(d.workPeriod.uptime)+'ساعت برد: '+fmtTime(d.boardTime);},fresh.history),'refresh '+refresh+' keeps board details on the persisted new period, never the lifetime total');
   const pack=await page.evaluate(async()=>await(await fetch('/pack')).json());
   check(pack.valid===1&&pack.count===0&&pack.progress===0&&fresh.history.workPeriod.upper===0&&fresh.history.workPeriod.lower===0,'refresh '+refresh+' never resurrects lifetime pack or per-battery work');
   check(!hasStoredSession()&&!fresh.history.chargeHistory.some(event=>event.ch===oldSession.ch&&event.dur===oldSession.dur),'refresh '+refresh+' never resurrects the erased ESP history record');
   check(fresh.storage.fs===1&&fresh.storage.used>0,'refresh '+refresh+' accepts a mounted nonempty filesystem containing newly generated files');
   check(userBytes.equals(fs.readFileSync(path.join(root,'users.json')))&&fs.readFileSync(path.join(root,logName)).subarray(0,logPrefix.length).equals(logPrefix),'refresh '+refresh+' preserves the new account and log instead of repeatedly wiping them');
  }
  check(log.split('POST /factory/reset ->').length===2,'refreshes and ordinary polls do not execute factory reset again');
  check(errors.length===0,'real preview reset flow has no JavaScript errors: '+JSON.stringify(errors));
  console.log('ALL '+checks+' LIVE FACTORY RESET CHECKS PASSED');
 }finally{
  if(browser)await browser.close();
  if(server&&server.exitCode===null&&!server.signalCode)await new Promise(resolve=>{const timer=setTimeout(()=>server.kill('SIGKILL'),3000);server.once('exit',()=>{clearTimeout(timer);resolve();});server.kill('SIGTERM');});
  fs.rmSync(root,{recursive:true,force:true});
 }
})().catch(e=>{console.error(e);console.error(log);process.exitCode=1;});
