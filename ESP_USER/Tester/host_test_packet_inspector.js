'use strict';
// Exercise every implemented wire message and both directions of byte selection.
const fs=require('fs'),path=require('path'),assert=require('assert/strict'),{JSDOM}=require('jsdom');
const root=path.join(__dirname,'../Tools/PacketInspector');
let checks=0;
function check(ok){assert.ok(ok);checks++;}
const dom=new JSDOM(fs.readFileSync(path.join(root,'uart.html'),'utf8'),{runScripts:'outside-only',beforeParse(w){w.structuredClone=x=>JSON.parse(JSON.stringify(x));w.HTMLElement.prototype.scrollTo=function(o){this.scrollTop=o.top;};}}),w=dom.window,d=w.document;
for(const file of ['reference.js','parameter-names.js','uart.js'])w.eval(fs.readFileSync(path.join(root,file),'utf8'));
const api=w.PacketWire;
check(api.crc16(Array.from(Buffer.from('123456789')))===0x29b1);
const header=fs.readFileSync(path.join(__dirname,'../../Firmware/Modules/EspLink/esp_link.h'),'utf8');
const actual=[...header.matchAll(/^#define ESPLINK_MSG_\w+\s+(0x[\dA-Fa-f]+)u/gm)].map(m=>parseInt(m[1],16)).filter(n=>n!==3);
check(actual.every(n=>api.kinds.some(k=>k[0]===n)));
for(let i=0;i<api.kinds.length;i++){
 const k=api.kinds[i],bytes=api.sample(k),result=api.decode(bytes);
 assert.equal(result.issues.length,0,k[1]+': '+result.issues.join());checks++;
 check(result.type===k[0]&&result.crcOk&&bytes.length===k[4]+8);
 // Every sample byte has a source explanation, including framing and CRC.
 check(bytes.every((_,j)=>result.rows.some(r=>j>=r.start&&j<r.start+r.size)));
 d.getElementById('kind').value=i;d.getElementById('kind').dispatchEvent(new w.Event('change'));
 check(d.querySelectorAll('.row').length===result.rows.length);
 const r=result.rows.find(r=>r.start>=6&&r.path!=='CRC16')||result.rows[0],input=d.getElementById('packet');
 input.setSelectionRange(r.start*3,r.start*3);input.dispatchEvent(new w.MouseEvent('click'));
 check(d.querySelector('.selected').dataset.path===r.path);
 d.querySelector('.selected').click();check(input.selectionStart===r.start*3&&input.selectionEnd===(r.start+r.size)*3-1);
 const corrupt=Array.from(bytes);corrupt[corrupt.length-1]^=1;check(api.decode(corrupt).issues.some(s=>s.includes('CRC')));
 check(api.decode(bytes.slice(0,-1)).issues.length>0);
}
const summary=api.sample(api.kinds.find(k=>k[1]==='DIAG_SUMMARY')).slice(6,-2);
check(api.decode(api.frame(50,summary.slice(0,23))).issues.length===0);
check(api.decode(api.frame(18,[0])).issues.length===0);
check(api.decode(api.frame(20,[1,0,0])).issues.length===0);
check(api.decode(api.frame(3,[])).issues.some(s=>s.includes('رزرو')));
check(api.decode(api.frame(255,[1])).issues.some(s=>s.includes('ناشناخته')));
for(let length=0;length<12;length++)check(api.decode(Array(length).fill(0)).issues.length>0);
const input=d.getElementById('packet');input.value='ZZ';input.dispatchEvent(new w.Event('input'));check(d.getElementById('status').textContent.includes('هگز'));
dom.window.close();
const jsonDom=new JSDOM(fs.readFileSync(path.join(root,'index.html'),'utf8'),{runScripts:'dangerously',beforeParse(w){w.structuredClone=x=>JSON.parse(JSON.stringify(x));w.HTMLElement.prototype.scrollIntoView=function(){};w.HTMLElement.prototype.scrollTo=function(o){this.scrollTop=o.top;};}});
const jd=jsonDom.window.document,ji=jd.querySelector('textarea');check(jd.querySelectorAll('.row').length===79);
for(const [text,path]of [['25049','t[15]'],['28834','seq']]){ji.setSelectionRange(ji.value.indexOf(text)+1,ji.value.indexOf(text)+1);ji.dispatchEvent(new jsonDom.window.MouseEvent('click'));check(jd.querySelector('.selected').dataset.path===path);}
const value=JSON.parse(ji.value);value.pv[5]=26000;ji.value=JSON.stringify(value);ji.dispatchEvent(new jsonDom.window.Event('input'));check(jd.querySelector('.changed').dataset.path==='pv[5]');
check(fs.readFileSync(path.join(root,'assets/Vazirmatn-Regular.woff2')).subarray(0,4).toString()==='wOF2');jsonDom.window.close();
// Load all presentation scripts as a browser would, including local external assets.
(async()=>{
for(const page of ['index.html','calibration.html','uart.html']){
 const html=fs.readFileSync(path.join(root,page),'utf8');
 const ui=new JSDOM(html,{runScripts:'outside-only',url:'https://inspector.test/'+page,beforeParse(w){w.structuredClone=x=>JSON.parse(JSON.stringify(x));w.HTMLElement.prototype.scrollTo=function(o){this.scrollTop=o.top;};w.HTMLElement.prototype.scrollIntoView=function(){};}});
 const win=ui.window,doc=win.document;
 for(const match of html.matchAll(/<script(?: src="([^"]+)")?>([\s\S]*?)<\/script>/g))win.eval(match[1]?fs.readFileSync(path.join(root,match[1]),'utf8'):match[2]);
 check(doc.querySelectorAll('nav.modes a').length===3);
 check(doc.querySelector('nav [aria-current]').getAttribute('href')===page);
 check(doc.querySelectorAll('.overview>div').length===3);
 check(!doc.querySelector('.technical').open);
 const help=doc.querySelector('.field-help');check(!!help&&!help.open);
 const helpSummary=help.querySelector('summary');
 helpSummary.click();check(help.open);
 check(!doc.querySelector('.selected'));
 helpSummary.click();check(!help.open);
 check(help.querySelector('.help-text').textContent.length>60);

 const source=doc.getElementById('packet'),search=doc.querySelector('.search');
 search.value='نامی که وجود ندارد';search.dispatchEvent(new win.Event('input'));
 check(Array.from(doc.querySelectorAll('.row')).every(row=>row.hidden));
 search.value='';search.dispatchEvent(new win.Event('input'));
 check(Array.from(doc.querySelectorAll('.row')).every(row=>!row.hidden));
 if(page==='calibration.html'){
  const data=JSON.parse(source.value);check(data.p.length===171&&data.p.every(v=>v===null));
  check(doc.querySelector('[data-path="p[24]"]').textContent.includes('Bulk'));
  data.p[24]=12800;source.value=JSON.stringify(data);source.dispatchEvent(new win.Event('input'));
  await new Promise(r=>setImmediate(r));
  check(doc.querySelector('.changed').dataset.path==='p[24]');
  source.setSelectionRange(source.value.indexOf('12800')+1,source.value.indexOf('12800')+1);source.dispatchEvent(new win.MouseEvent('click'));
  check(doc.querySelector('.selected').dataset.path==='p[24]');
 }else if(page==='index.html'){
  check(doc.querySelector('[data-path="t[15]"] .value').textContent.includes('ولت'));
  const pos=source.value.indexOf('28834');source.setSelectionRange(pos,pos);source.dispatchEvent(new win.MouseEvent('click'));
  check(doc.querySelector('.technical').open&&doc.querySelector('.selected').dataset.path==='seq');
 }
 check(doc.getElementById('sourceState').textContent.includes('نمونه')||doc.getElementById('sourceState').textContent.includes('تأییدنشده'));
 source.dispatchEvent(new win.Event('input'));await new Promise(r=>setImmediate(r));
 check(doc.getElementById('sourceState').textContent.includes('تأییدنشده'));
 ui.window.close();
}
console.log('ALL '+checks+' PACKET INSPECTOR CHECKS PASSED');
})().catch(e=>{console.error(e);process.exitCode=1;});
