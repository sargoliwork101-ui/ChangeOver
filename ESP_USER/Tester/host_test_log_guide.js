'use strict';
// Check the offline guide against production log vocabulary and exercise its filters.
const fs=require('fs'),path=require('path'),vm=require('vm'),assert=require('assert/strict');
const {JSDOM,VirtualConsole}=require('jsdom');
const root=path.join(__dirname,'..');
const source=fs.readFileSync(path.join(root,'simple_panel.h'),'utf8');
const html=fs.readFileSync(path.join(root,'Tools/LogGuide/index.html'),'utf8');
const errors=[],vc=new VirtualConsole();vc.on('jsdomError',e=>errors.push(e.message));
const dom=new JSDOM(html,{runScripts:'dangerously',url:'file:///guide/index.html',virtualConsole:vc});
const w=dom.window,d=w.document;let checks=0;
function check(ok,msg){assert.ok(ok,msg);checks++;console.log('PASS: '+msg);}
try{
 check(d.documentElement.lang==='fa'&&d.documentElement.dir==='rtl','guide is Persian and RTL');
 check(d.title.includes('لاگ')&&d.body.textContent.includes('نسخهٔ ۲'),'guide has its independent version');
 const rows=[...d.querySelectorAll('tbody tr')];
 check(rows.length===57,'all 57 documented message variants are present');
 for(const name of ['EVT_CHG_FA','EVT_FAULT_FA','EVT_FLAG_FA','EVT_FL_FA']){
  const match=source.match(new RegExp('const '+name+'=(\\[.*?\\]);'));
  check(!!match,'production vocabulary exists: '+name);
  const list=vm.runInNewContext(match[1]);
  for(const value of list){const text=Array.isArray(value)?value[1]:value;check(rows.some(row=>row.cells[0].textContent.includes(text)),'guide covers production label: '+text);}
 }
 check(d.querySelectorAll('details').length===57&&![...d.querySelectorAll('details')].some(e=>e.open),'all extra explanations start collapsed');
 check(d.querySelectorAll('[data-audience="simple"]').length===57,'every message has a simple explanation');
 check(rows.every(row=>!row.querySelector('[data-audience="simple"]').hidden&&row.querySelector('[data-audience="expert"]').hidden),'simple mode is the default for every message');
 const originalLabels=rows.map(row=>row.cells[0].textContent);
 d.querySelector('[data-mode="expert"]').click();
 check(rows.every(row=>row.querySelector('[data-audience="simple"]').hidden&&!row.querySelector('[data-audience="expert"]').hidden),'expert mode switches all explanations');
 check(d.getElementById('meaning-heading').textContent.includes('تعمیرکار'),'heading follows selected mode');
 check(JSON.stringify(originalLabels)===JSON.stringify(rows.map(row=>row.cells[0].textContent)),'original log labels do not change');
 const detail=d.querySelector('details');detail.open=true;check(detail.open,'extra explanation can open');detail.open=false;
 d.querySelector('[data-mode="simple"]').click();
 check(!detail.open,'switching modes closes technical details');
 const search=d.getElementById('search');
 const visible=()=>rows.filter(row=>!row.hidden);
 search.value='شناور';search.dispatchEvent(new w.Event('input'));
 check(visible().length===1&&visible()[0].textContent.includes('نگه‌داری'),'search finds a charging stage and its meaning');
 search.value='باتري';search.dispatchEvent(new w.Event('input'));
 check(visible().length>1,'search normalizes Arabic/Persian letter variants');
 search.value='';search.dispatchEvent(new w.Event('input'));
 const category=d.querySelector('[data-filter="خطاها"]');category.click();
 check(visible().length===11&&category.getAttribute('aria-pressed')==='true','category filter selects the fault table');
 search.value='اضافه‌جریان';search.dispatchEvent(new w.Event('input'));
 check(visible().length===2,'search and category filters combine');
 search.value='not-a-message';search.dispatchEvent(new w.Event('input'));
 check(!visible().length&&!d.getElementById('empty').hidden,'no-result state is explicit');
 search.value='';d.querySelector('[data-filter="همه"]').click();
 check(visible().length===57&&d.getElementById('empty').hidden,'all messages can be restored');
 search.value='ABSORB';search.dispatchEvent(new w.Event('input'));
 check(visible().length===0,'simple search excludes hidden technical terms');
 d.querySelector('[data-mode="expert"]').click();
 check(visible().length===1&&visible()[0].textContent.includes('«جذب»'),'expert search includes technical explanation and keeps query');
 d.querySelector('[data-filter="خطاها"]').click();d.querySelector('[data-mode="simple"]').click();
 check(visible().length===0&&d.querySelector('[data-filter="خطاها"]').getAttribute('aria-pressed')==='true','mode switching keeps category and query');
 search.value='';d.querySelector('[data-filter="همه"]').click();
 check(visible().length===57,'all simple explanations restore after mode changes');
 check(!d.querySelector('script[src],link[href^="http"],form')&&!/\bfetch\s*\(/.test(html),'guide makes no network or device requests');
 check(errors.length===0,'guide has no script or CSS errors');
 console.log('ALL '+checks+' LOG GUIDE CHECKS PASSED');
}finally{w.close();}
