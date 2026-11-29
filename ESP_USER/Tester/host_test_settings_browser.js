'use strict';
// Mandatory offline Chromium layout and login checks; no network or real device mutations.
const {chromium}=require('playwright-core');
const {pathToFileURL}=require('url');
const path=require('path');
const assert=require('assert/strict');
(async()=>{
 const browser=await chromium.launch({executablePath:process.env.CHROMIUM_PATH,args:['--no-sandbox','--disable-dev-shm-usage'],headless:true});
 try{
  const page=await browser.newPage(),errors=[];
  page.on('pageerror',e=>errors.push(e.message));
  await page.route('**/*',r=>/^https?:/.test(r.request().url())?r.abort():r.continue());
  await page.goto(pathToFileURL(path.join(__dirname,'..','simple_preview.html')).href);
  assert.equal(await page.locator('.brand-text b').textContent(),'ChangeOver');
  assert.equal(await page.locator('.brand-text span').textContent(),'مدیریت هوشمند باتری');
  await page.waitForFunction(()=>document.querySelector('img.brand-mark')?.naturalWidth===192);
  assert(await page.evaluate(async()=>{const image=new Image();image.src=new URL('assets/app-icon-512.png',location.href).href;await image.decode();return image.naturalWidth===512&&image.naturalHeight===512;}),'large exported PNG decodes');
  for(const width of [320,360,390,768,1366]){
   await page.setViewportSize({width,height:900});
   for(const tab of [0,1,2]){
    await page.locator('#tab'+tab).click();
    assert(await page.locator('#pg'+tab).evaluate(e=>e.classList.contains('a')));
    assert(await page.locator('img.brand-mark').isVisible());
    assert(await page.evaluate(()=>document.documentElement.scrollWidth<=innerWidth),'public tab overflow at '+width);
   }
   for(const selector of ['#connectionSettings','#evtCard','#technicalInfo'])await page.locator(selector).evaluate(e=>e.open=true);
   await page.evaluate(()=>evtFs(0));
   let state=await page.evaluate(()=>({scroll:document.documentElement.scrollWidth,admin:getComputedStyle(document.getElementById('adminCard')).display,technical:document.getElementById('technicalInfo').getBoundingClientRect().height}));
   assert(state.scroll<=width,'public overflow at '+width);assert.equal(state.admin,'none');assert.equal(state.technical,0);
   await page.evaluate(()=>admOpen());
   await page.locator('#admPass').fill('admin');
   await page.locator('#admLoginBtn').click();
   await page.waitForFunction(()=>!document.getElementById('adminCard').hidden&&document.getElementById('previewSavedLimit').textContent!=='—');
   assert.equal(await page.evaluate(async()=>(await fetch('/pack/settings')).status),200,'login establishes a model session, not just visible controls');
   await page.evaluate(()=>document.querySelectorAll('#adminCard details').forEach(e=>e.open=true));
   await page.evaluate(()=>evtFs(0));
   state=await page.evaluate(()=>({scroll:document.documentElement.scrollWidth,buttons:[...document.querySelectorAll('#adminCard button')].map(b=>({h:b.getBoundingClientRect().height,w:b.getBoundingClientRect().width}))}));
   assert(state.scroll<=width,'admin overflow at '+width);assert(await page.locator('#adminCard #technicalInfo').isVisible());
   assert(state.buttons.every(b=>b.h>=38&&b.w>=38),'undersized action at '+width);
   if(process.env.SCREENSHOT_DIR)await page.screenshot({path:path.join(process.env.SCREENSHOT_DIR,'settings-'+width+'.png'),fullPage:true});
   console.log('PASS: offline tabs/header and public/admin settings at '+width+'px; no overflow; usable targets');
   await page.locator('#adminCard > .admin-head button').click();
   await page.waitForFunction(()=>document.getElementById('adminCard').hidden);
   assert.equal(await page.evaluate(async()=>(await fetch('/pack/settings')).status),403,'logout revokes the model session');
   assert(!await page.locator('#technicalInfo').isVisible(),'technical information hidden after logout');
  }
  assert.deepEqual(errors,[]);console.log('ALL OFFLINE SETTINGS BROWSER CHECKS PASSED (five widths, real login/logout controls, PNG exports, no script errors)');
 }finally{await browser.close();}
})().catch(e=>{console.error(e);process.exitCode=1;});
