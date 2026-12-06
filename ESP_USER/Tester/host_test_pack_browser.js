'use strict';
// Own an isolated native ESP server; exercise production HTML/assets over real HTTP without preview shims.
const {chromium}=require('playwright-core');
const fs=require('fs'),os=require('os'),path=require('path'),net=require('net'),cp=require('child_process'),assert=require('assert/strict');
const binary=process.env.SIMPLE_SIM_BINARY,chromiumPath=process.env.CHROMIUM_PATH;
assert(binary&&fs.existsSync(binary),'SIMPLE_SIM_BINARY must name the compiled Simulator/main.cpp executable');
assert(chromiumPath&&fs.existsSync(chromiumPath),'CHROMIUM_PATH must name an installed compatible Chromium');
const root=fs.mkdtempSync(path.join(os.tmpdir(),'pack-browser-'));
let server,browser,serverLog='',checks=0;
function check(ok,why){assert.ok(ok,why);checks++;console.log('PASS: '+why);}
async function unusedPort(){const s=net.createServer();await new Promise(resolve=>s.listen(0,'127.0.0.1',resolve));const port=s.address().port;await new Promise(resolve=>s.close(resolve));return port;}
async function start(port,linkDown=false){
 serverLog='';server=cp.spawn(path.resolve(binary),[],{env:{...process.env,SIMPLE_SIM_FS:root,SIMPLE_SIM_PORT:String(port),SIMPLE_SIM_LINK_DOWN:linkDown?'1':'0',SIMPLE_SIM_PREVIEW:path.join(root,'no-preview-shim.html')},stdio:['ignore','pipe','pipe']});
 await new Promise((resolve,reject)=>{
  const timer=setTimeout(()=>reject(Error('native server startup timeout')),15000);
  function data(chunk){serverLog=(serverLog+chunk).slice(-24000);if(serverLog.includes('0.0.0.0:'+port)){clearTimeout(timer);resolve();}}
  server.stdout.on('data',data);server.stderr.on('data',data);server.once('error',e=>{clearTimeout(timer);reject(e);});server.once('exit',code=>{clearTimeout(timer);reject(Error('native server exited '+code));});
 });
}
async function stop(){
 const child=server;server=null;if(!child||child.exitCode!==null||child.signalCode)return;
 await new Promise(resolve=>{const timer=setTimeout(()=>child.kill('SIGKILL'),3000);child.once('exit',()=>{clearTimeout(timer);resolve();});child.kill('SIGTERM');});
}
async function login(page){await page.evaluate(()=>admOpen());await page.locator('#admPass').fill('admin');await page.locator('#admLoginBtn').click();await page.waitForFunction(()=>!document.getElementById('adminCard').hidden&&document.getElementById('previewSavedLimit').textContent!=='—');}
(async()=>{
 try{
  const port=await unusedPort(),base='http://127.0.0.1:'+port;await start(port);
  browser=await chromium.launch({executablePath:chromiumPath,headless:true,args:['--no-sandbox','--disable-dev-shm-usage']});
  const page=await browser.newPage({viewport:{width:1280,height:1000}}),errors=[],failed=[],mutations=[];let navigating=false;
  function observe(target){
   target.on('pageerror',e=>errors.push(e.message));target.on('requestfailed',r=>{
    const error=r.failure()?.errorText;
    // Navigation and chart-range changes intentionally abort outstanding read requests, never saves.
    if(error==='net::ERR_ABORTED'&&r.method()==='GET'&&(navigating||new URL(r.url()).pathname==='/charts'))return;
    failed.push({url:r.url(),error});
   });
  }
  observe(page);page.on('request',r=>{if(r.method()==='POST'&&r.url().includes('/pack/'))mutations.push(r.url());});
  await page.request.post(base+'/sim',{form:{s1:'3',s2:'3'}});
  await page.goto(base);await page.evaluate(()=>showTab(1));await page.waitForSelector('#packWork');
  await page.waitForFunction(()=>document.querySelector('.wear-number').textContent!=='—');
  await page.waitForFunction(()=>{const image=document.querySelector('img.brand-mark');return image&&image.complete&&image.naturalWidth===192;});
  check(await page.locator('img.brand-mark').isVisible(),'approved PNG app logo decodes and is visible in the real panel');
  for(const [selector,size] of [['link[rel="icon"]',32],['link[rel="apple-touch-icon"]',180]]){
   check(await page.evaluate(async({selector,size})=>{const image=new Image();image.src=document.querySelector(selector).href;await image.decode();return image.naturalWidth===size&&image.naturalHeight===size;},{selector,size}),'embedded app icon decodes without an external server: '+size);
  }

  check(await page.locator('.brand-text b').textContent()==='ChangeOver'&&await page.locator('.brand-text span').textContent()==='مدیریت هوشمند باتری','production header keeps the application name and exact approved Persian subtitle');
  for(const width of [320,360,390,768,1366]){
   await page.setViewportSize({width,height:1000});
   for(const tab of [0,1,2]){
    await page.locator('#tab'+tab).click();
    const fits=await page.evaluate(()=>{const brand=document.querySelector('.brand'),header=document.querySelector('header');const b=brand.getBoundingClientRect(),h=header.getBoundingClientRect();return document.documentElement.scrollWidth<=innerWidth&&b.left>=h.left&&b.right<=h.right;});
    check(fits&&await page.locator('img.brand-mark').isVisible()&&await page.locator('#pg'+tab).evaluate(e=>e.classList.contains('a')),'real HTTP header and public tab '+tab+' fit at '+width+'px');
   }
  }
  await page.setViewportSize({width:1280,height:1000});await page.locator('#tab1').click();
  check(await page.locator('#packWork').isVisible()&&!await page.locator('#previewReplaceBattery').isVisible(),'public visitor sees one read-only pack card');
  check(await page.locator('#pg3,#packPreviewBanner,#wearUpper,#wearLower,.preview-admin-demo').count()===0,'production page has no simulator shim or mock controls');
  for(const route of ['/pack/settings','/pack/replace','/work/reset'])check((await page.request.post(base+route,{form:{limit:'300',revision:'0',confirm:'REPLACE_PACK'}})).status()===403,'unauthenticated real HTTP mutation denied: '+route);
  await login(page);check(await page.locator('#wearLimit').inputValue()==='300','empty filesystem opens real settings with the 300-charge program default');await page.locator('#wearLimit').fill('300');await page.locator('#previewLimitSave').click();
  await page.waitForFunction(()=>document.getElementById('previewLimitStatus').textContent==='در برد ذخیره شد.');
  check(fs.readFileSync(path.join(root,'pack_review.txt'),'utf8').startsWith('PR1,300,'),'saved message corresponds to a real ESP-path file, not browser persistence');
  await page.waitForFunction(async()=>{const d=await(await fetch('/diag')).json();return d.workPeriod&&d.workPeriod.valid===1;});
  const periodPath=path.join(root,'work_period.txt'),periodBefore=fs.readFileSync(periodPath,'utf8');
  await page.locator('#technicalInfo').evaluate(e=>e.open=true);
  page.once('dialog',d=>d.dismiss());await page.locator('#workPeriodReset').click();
  check(fs.readFileSync(periodPath,'utf8')===periodBefore,'cancelling the work-period confirmation preserves both saved offsets');
  const rawBefore=await page.evaluate(async()=>await(await fetch('/diag')).json());
  page.once('dialog',d=>d.accept());await page.locator('#workPeriodReset').click();
  await page.waitForFunction(()=>document.getElementById('admCardMsg').textContent==='شروع دورهٔ جدید در برد ذخیره شد.');
  const workRecord=fs.readFileSync(periodPath,'utf8'),rawAfter=await page.evaluate(async()=>await(await fetch('/diag')).json());
  check(workRecord!==periodBefore&&workRecord.startsWith('WP2,')&&rawAfter.workPeriod.revision===rawBefore.workPeriod.revision+1,'work-period save message matches a new committed native record');
  check(rawAfter.totalChargeSec>=rawBefore.totalChargeSec&&rawAfter.uptimeSec>=rawBefore.uptimeSec&&rawAfter.workPeriod.charge<=2&&rawAfter.workPeriod.uptime<=2,'both period deltas start near zero without resetting raw board clocks');
  check(await page.evaluate(d=>{renderDiag(d);return document.getElementById('boardInfo').textContent.startsWith('زمان کل شارژ: '+fmtSecLive(d.workPeriod.charge)+'کارکرد: '+fmtSecLive(d.workPeriod.uptime));},rawAfter),'technical board details use the same newly committed period as the public clocks');
  navigating=true;await page.reload();navigating=false;await page.waitForFunction(()=>typeof pollDiag==='function');await login(page);
  check(fs.readFileSync(periodPath,'utf8')===workRecord,'page reload cannot reset the persisted work period');
  await page.waitForFunction(async()=>{const data=await(await fetch('/diag')).json();return data.chargeHistory.every(event=>event.status!=='charging');});
  const before=await page.evaluate(async()=>{const d=await(await fetch('/diag')).json();return {up:d.chargeCountCh1,down:d.chargeCountCh2,history:d.chargeHistory};});
  const count=mutations.length;page.once('dialog',d=>d.dismiss());await page.locator('#previewReplaceBattery').click();
  check(mutations.length===count,'cancelled confirmation sends no replacement POST');
  page.once('dialog',d=>d.accept());await page.locator('#previewReplaceBattery').click();
  await page.waitForFunction(()=>document.getElementById('previewLimitStatus').textContent.includes('تعویض باتری در برد ذخیره شد'));
  await page.waitForFunction(()=>document.querySelector('.wear-number').textContent==='۰');
  check(await page.locator('.wear-number').textContent()==='۰','confirmed replacement starts at zero over real HTTP');
  const date=await page.locator('#previewReplacedAt').textContent(),record=fs.readFileSync(path.join(root,'pack_review.txt'),'utf8');
  check(date!=='ثبت نشده'&&date!=='—','persisted replacement date is displayed');
  const after=await page.evaluate(async()=>{const d=await(await fetch('/diag')).json();return {up:d.chargeCountCh1,down:d.chargeCountCh2,history:d.chargeHistory};});
  check(JSON.stringify(after)===JSON.stringify(before),'replacement leaves both lifetime counters and closed charge history unchanged');
  for(const width of [1280,768,640,390,320]){
   await page.setViewportSize({width,height:1100});await page.evaluate(()=>showTab(2));
   await page.waitForFunction(()=>document.documentElement.scrollWidth<=innerWidth);
   check(await page.locator('#previewReplaceBattery').isVisible()&&await page.locator('#adminCard .admin-section').count()===6,'all grouped admin actions fit at '+width+'px');
   check(await page.locator('#previewReplaceBattery').evaluate(e=>e.getBoundingClientRect().height>=38),'replacement touch target usable at '+width+'px');
   if(process.env.SCREENSHOT_DIR&&[1280,390].includes(width)){fs.mkdirSync(process.env.SCREENSHOT_DIR,{recursive:true});await page.screenshot({path:path.join(process.env.SCREENSHOT_DIR,'pack-admin-'+width+'.png'),fullPage:true,animations:'disabled'});}
   await page.evaluate(()=>showTab(1));check(await page.locator('#packWork').isVisible(),'public card fits at '+width+'px');
  }
  // Inject only browser telemetry; use the production page, real timers and SVG renderer.
  const cutBefore=await page.evaluate(async()=>{const d=await(await fetch('/diag')).json();return {up:d.chargeCountCh1,down:d.chargeCountCh2,history:d.chargeHistory};});
  const recordBeforeCut=fs.readFileSync(path.join(root,'pack_review.txt'),'utf8');
  let pathCut=32,chargerState=0,inputPresent=false;
  const telemetryRoute=async route=>{
   const response=await route.fetch(),data=await response.json();
   data.fl2=(data.fl2&~32)|pathCut;data.on=1;data.age=0;data.inputPresent=inputPresent?1:0;data.fl=(data.fl&~2)|(inputPresent?2:0);
   data.t[6]=data.t[13]=chargerState;data.t[14]=inputPresent?24000:0;data.t[15]=27000;data.t[17]=data.t[18]=13500;
   await route.fulfill({response,json:data});
  };
  await page.route('**/t',telemetryRoute);await page.evaluate(()=>showTab(0));await page.evaluate(()=>poll());
  await page.waitForFunction(()=>['batPct','batHighPct','batLowPct'].every(id=>document.getElementById(id).textContent==='5%'));
  check(await page.locator('#batPct').isVisible()&&await page.locator('#batMainSvgPct').textContent()==='5%','no-input cut shows the low pack percentage on both browser surfaces');
  check(await page.locator('#statusTitle').textContent()==='باتری خالی است و مسیر خروجی قطع است'&&await page.locator('#statusSub').textContent()==='','empty-battery message is exact and has no mixed-in charging subtitle');
  await page.waitForFunction(()=>['batMainFill','batHighFill','batLowFill'].every(id=>document.getElementById(id).getBBox().height<4.1));
  check(await page.locator('#batMainFill').getAttribute('fill')==='url(#gMainL)'&&await page.locator('#batHighFill').getAttribute('fill')==='url(#gl)'&&await page.locator('#batLowFill').getAttribute('fill')==='url(#gl)','all three actual rendered batteries are red with low fill');
  check(await page.locator('#batHighPct').textContent()==='5%'&&await page.locator('#batLowPct').textContent()==='5%'&&await page.locator('#batHighStatus').textContent()==='خالی'&&await page.locator('#batLowStatus').textContent()==='خالی','both separate batteries show the same empty indication without touching voltage measurements');
  for(const width of [1280,390,320]){
   await page.setViewportSize({width,height:1100});
   await page.waitForFunction(()=>document.documentElement.scrollWidth<=innerWidth);
   check(await page.locator('#statusTitle').isVisible()&&await page.locator('#batPct').isVisible(),'full empty-battery warning and percentage fit at '+width+'px');
  }
  chargerState=1;await page.evaluate(()=>poll());
  await page.waitForFunction(()=>!document.getElementById('batHighBolt').classList.contains('show'));
  check(await page.locator('#batHighPct').isVisible()&&await page.locator('#batHighPct').textContent()==='5%'&&await page.locator('#batHighFill').getAttribute('fill')==='url(#gl)','a stale charger state cannot hide, animate or recolor a no-input cut battery');
  inputPresent=true;await page.evaluate(()=>poll());
  await page.waitForFunction(()=>document.getElementById('statusTitle').textContent==='در حال شارژ'&&document.getElementById('batHighBolt').classList.contains('show'));
  check(!await page.locator('#batPct').isVisible()&&!await page.locator('#batHighPct').isVisible()&&!await page.locator('#batLowPct').isVisible(),'valid input restores ordinary charge visibility even while PATH_CUT remains set');
  check(await page.locator('#batMainFill').getAttribute('fill')==='url(#gMainM)'&&await page.locator('#batHighFill').getAttribute('fill')==='url(#gm)'&&await page.locator('#statusSub').textContent()==='قسمت 4 از ۴ (75-100٪)','valid input restores ordinary colors, animations and charge-stage description, not the empty display');
  pathCut=0;await page.evaluate(()=>poll());
  check(!await page.locator('#batPct').isVisible()&&await page.locator('#statusTitle').textContent()==='در حال شارژ','clearing the unrelated cut bit while charging does not change the charging display');
  pathCut=32;chargerState=3;await page.evaluate(()=>poll());
  await page.waitForFunction(()=>document.getElementById('batPct').textContent==='75%');
  check(await page.locator('#statusTitle').textContent()==='شارژ کامل'&&await page.locator('#batHighPct').textContent()==='75%'&&await page.locator('#batLowPct').textContent()==='75%','valid-input FLOAT retains full-charge presentation for all batteries regardless of PATH_CUT');
  inputPresent=false;chargerState=0;await page.evaluate(()=>poll());
  check(await page.locator('#batPct').textContent()==='5%'&&await page.locator('#batHighPct').textContent()==='5%'&&await page.locator('#batLowPct').textContent()==='5%','losing valid input reapplies the three empty indicators only while the cut bit is set');
  pathCut=0;await page.evaluate(()=>poll());
  const restoredDischarge=await page.evaluate(()=>[vToPctPack(lastData.t[15]),vToPctHalf(lastData.t[18]),vToPctHalf(lastData.t[17])]);
  check(await page.locator('#batPct').textContent()===restoredDischarge[0]+'%'&&await page.locator('#batHighPct').textContent()===restoredDischarge[1]+'%'&&await page.locator('#batLowPct').textContent()===restoredDischarge[2]+'%','clearing the bit without input restores all three ordinary discharge percentages using board-supplied bounds');
  await page.unroute('**/t',telemetryRoute);await page.evaluate(()=>poll());
  const cutAfter=await page.evaluate(async()=>{const d=await(await fetch('/diag')).json();return {up:d.chargeCountCh1,down:d.chargeCountCh2,history:d.chargeHistory};});
  check(JSON.stringify(cutBefore)===JSON.stringify(cutAfter)&&fs.readFileSync(path.join(root,'pack_review.txt'),'utf8')===recordBeforeCut,'PATH_CUT rendering changes neither real session history, lifetime counters nor saved pack settings');
  navigating=true;await page.reload();navigating=false;await page.evaluate(()=>showTab(1));
  // The autonomous board may complete a new charge during layout checks; reload must retain its true delta, not freeze at zero.
  await page.waitForFunction(async()=>{const p=await(await fetch('/pack')).json(),text=document.querySelector('.wear-number').textContent.replace(/[۰-۹]/g,c=>'۰۱۲۳۴۵۶۷۸۹'.indexOf(c));return p.valid===1&&Number(text)===p.count;});
  const reloadWork=await page.evaluate(async()=>({pack:await(await fetch('/pack')).json(),diag:await(await fetch('/diag')).json()}));
  const savedOffsets=record.split(',').slice(2,4).map(Number);
  check(reloadWork.pack.count===Math.max(reloadWork.diag.chargeCountCh1-savedOffsets[0],reloadWork.diag.chargeCountCh2-savedOffsets[1])&&fs.readFileSync(path.join(root,'pack_review.txt'),'utf8')===record,'reload keeps the saved origin and any genuine new charge instead of inventing another zero');
  check(!await page.locator('#previewReplaceBattery').isVisible(),'reload does not unlock private controls');
  await login(page);check(await page.locator('#previewReplacedAt').textContent()===date,'replacement date survives reload');await page.evaluate(()=>admLogout());
  navigating=true;await page.close();await stop();await start(port,true);
  const reboot=await browser.newPage();observe(reboot);await reboot.goto(base);navigating=false;await reboot.evaluate(()=>showTab(1));await reboot.waitForSelector('#packWork');
  check(fs.readFileSync(path.join(root,'pack_review.txt'),'utf8')===record,'real native process restart retains exact committed record');
  check(fs.readFileSync(periodPath,'utf8')===workRecord,'native ESP process restart retains both work offsets exactly');
  await reboot.evaluate(()=>pollDiag());
  check(await reboot.locator('#stChargeTime').textContent()==='--'&&await reboot.locator('#stUptime').textContent()==='--','disconnected reboot shows unknown period clocks, never saved raw totals or fake zeros');
  check((await reboot.locator('#boardInfo').textContent()).startsWith('زمان کل شارژ: --کارکرد: --'),'disconnected process restart cannot resurrect lifetime times inside board details');
  check(await reboot.locator('.wear-number').textContent()==='—','restart with UART disconnected never treats restored counters as fresh');
  await login(reboot);check(await reboot.locator('#previewReplacedAt').textContent()===date&&await reboot.locator('#previewSavedLimit').textContent()==='۳۰۰ شارژ کامل','private date and limit survive process restart independently of browser storage');
  await reboot.evaluate(()=>admLogout());
  check(errors.length===0&&failed.length===0,'live production browser has no script or network failures: '+JSON.stringify({errors,failed}));
  console.log('ALL '+checks+' LIVE PACK BROWSER CHECKS PASSED');
 }catch(e){console.error(serverLog);throw e;}
 finally{if(browser)await browser.close();await stop();fs.rmSync(root,{recursive:true,force:true});}
})().catch(e=>{console.error(e);process.exitCode=1;});
