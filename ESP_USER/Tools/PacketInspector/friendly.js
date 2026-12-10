'use strict';
// Presentation-only enhancement shared by the offline inspectors.
(()=>{
const d=document,main=d.querySelector('main'),input=d.getElementById('packet'),out=d.getElementById('output');
const wire=!!d.getElementById('kind'),cal=location.pathname.endsWith('calibration.html')||!!d.querySelector('script[src="parameter-names.js"]')&&!wire;
const page=wire?'uart.html':cal?'calibration.html':'index.html';
d.querySelector('h1').textContent='بسته‌خوان ارتباط برد';
const nav=d.querySelector('nav');nav.className='modes';nav.replaceChildren();
for(const [url,title]of [['index.html','پنل کاربر'],['calibration.html','پنل کالیبراسیون'],['uart.html','ارتباط برد']]){const a=d.createElement('a');a.href=url;a.textContent=title;if(url===page)a.setAttribute('aria-current','page');nav.append(a);}
const intro=nav.nextElementSibling;intro.className='helper';intro.textContent=wire?'نوع پیام را انتخاب کن، یا قاب دستگاه را بچسبان؛ روی هر عدد کلیک کن تا معنی‌اش سمت چپ مشخص شود.':'متن دریافتی را در کادر راست بچسبان؛ روی هر عدد کلیک کن تا توضیحش در کادر چپ بالا بیاید.';
const source=d.createElement('span');source.className='source-state';source.id='sourceState';
function sampleLabel(){source.className='source-state';source.textContent=cal?'نمونهٔ آموزشی؛ مقادیر دریافت‌نشده خالی‌اند':wire?'نمونهٔ آموزشی؛ اتصال زنده نیست':'نمونهٔ قبلی شما؛ اتصال زنده نیست';}
sampleLabel();intro.after(source);
const overview=d.createElement('div');overview.className='overview';source.after(overview);
const toolbar=d.createElement('div');toolbar.className='toolbar';const search=d.createElement('input');search.type='search';search.className='search';search.placeholder='جست‌وجو؛ مثلاً باتری، ورودی، p[24]';search.setAttribute('aria-label','جست‌وجو در توضیح‌ها');toolbar.append(search);
const expand=d.createElement('button');expand.textContent='جزئیات فنی';expand.setAttribute('aria-expanded','false');toolbar.append(expand);
if(!wire){const format=d.createElement('button');format.textContent='مرتب‌کردن متن';format.className='json-format';format.onclick=()=>{try{input.value=JSON.stringify(JSON.parse(input.value),null,2);input.dispatchEvent(new Event('input'));}catch{}};toolbar.append(format);}
overview.after(toolbar);
const headers=d.querySelectorAll('.bar h2');headers[0].textContent=wire?'متن ارتباط برد':'متن دریافتی';headers[1].textContent='معنی عددها';
if(wire){const select=d.getElementById('kind');for(const o of select.options){const k=window.PacketWire.kinds[o.value];o.textContent=k[3]+' — '+k[1];}const label=d.querySelector('label[for="kind"]');label.textContent='می‌خواهی کدام پیام را ببینی؟ ';const technical=d.createElement('details');technical.className='technical-info';const summary=d.createElement('summary');summary.textContent='نکته‌های فنی و محدودیت‌ها';technical.append(summary);const p=main.querySelector('p:last-of-type');if(p&&p!==intro){p.before(technical);technical.append(p);}}
const note=d.createElement('p');note.className='scope-note';note.textContent=cal?'این بخش فعلاً پاسخ وضعیت /t پنل کالیبراسیون را توضیح می‌دهد؛ سایر مسیرهای مرورگر هنوز اضافه نشده‌اند.':'این ابزار آفلاین است؛ تغییر عددها فقط برای بررسی است و چیزی روی دستگاه تغییر نمی‌کند.';main.append(note);
let technicalOpen=false;
function filter(){const q=search.value.trim().toLocaleLowerCase();for(const row of out.querySelectorAll('.row'))row.hidden=!!q&&!row.textContent.toLocaleLowerCase().includes(q);const details=out.querySelector('.technical');if(details&&(q||technicalOpen))details.open=true;}
search.oninput=filter;expand.onclick=()=>{technicalOpen=!technicalOpen;const details=out.querySelector('.technical');if(details)details.open=technicalOpen;expand.setAttribute('aria-expanded',String(technicalOpen));expand.textContent=technicalOpen?'بستن جزئیات فنی':'جزئیات فنی';};
function card(label,value){const box=d.createElement('div'),small=d.createElement('small'),strong=d.createElement('strong');small.textContent=label;strong.textContent=value;box.append(small,strong);overview.append(box);}
function unitValue(path,value,note,label){if(typeof value!=='number')return null;
if(!wire){
const param=/^(p|pv)\[(\d+)\]$/.exec(path);
if(param){const ids=[66,67,68,69,74,75,77,78,79,80,81,82,119,120,33,34,169,170,71];const id=param[1]==='p'?Number(param[2]):ids[Number(param[2])];if([20,21,22,23,24,33,34,71,74,75,119,120,165,169,170].includes(id))return (value/1000).toLocaleString('fa-IR',{maximumFractionDigits:3})+' ولت';}
const m=/^t\[(\d+)\]$/.exec(path),i=m?Number(m[1]):-1;if([14,15,16,17,18,24].includes(i))return (value/1000).toLocaleString('fa-IR',{maximumFractionDigits:3})+' ولت';if([2,3,4,9,10,11].includes(i))return value.toLocaleString('fa-IR')+' mA';if([6,13].includes(i))return ['خاموش','شارژ اصلی','تثبیت شارژ','شارژ کامل','راه‌اندازی','انتظار','انتظار ورودی','خطا','باتری قطع','دستی','استراحت'][value]||'ناشناخته';}
if(/میلی‌ولت|\(mV\)/.test(note+' '+label))return (value/1000).toLocaleString('fa-IR',{maximumFractionDigits:3})+' ولت';
if(/میلی‌آمپر/.test(note+' '+label))return value.toLocaleString('fa-IR')+' mA';
if(/میلی‌ثانیه/.test(note+' '+label))return (value/1000).toLocaleString('fa-IR',{maximumFractionDigits:3})+' ثانیه';return null;}
function explain(row){
const note=row.querySelector('.note');if(!note||note.dataset.explained)return;
const original=note.textContent,entry=window.PacketHelp?.help(row.dataset.path,original);
const short=entry?entry[0]:(original.length>140?'معنی و واحد این مقدار را در توضیح بیشتر بخوانید.':original);
const full=entry?entry[1]:(original.length>140?original:'');note.textContent=short;note.dataset.explained='true';
if(!full)return;
const details=d.createElement('details');details.className='field-help';const summary=d.createElement('summary');summary.textContent='توضیح بیشتر';
const text=d.createElement('div');text.className='help-text';text.textContent=full;
details.append(summary,text);note.after(details);
// Expanding help must not trigger the enclosing row's source-selection action.
details.addEventListener('click',event=>event.stopPropagation());details.addEventListener('keydown',event=>event.stopPropagation());
}
function decorate(){observer.disconnect();
let data=null;try{data=wire?null:JSON.parse(input.value);}catch{}
overview.replaceChildren();
if(data){card('ولتاژ پک',Number.isFinite(data.t?.[15])?(data.t[15]/1000).toLocaleString('fa-IR',{maximumFractionDigits:3})+' ولت':'در بسته نیست');card('شارژر باتری بالا',unitValue('t[6]',data.t?.[6],'','')||'در بسته نیست');card('شارژر باتری پایین',unitValue('t[13]',data.t?.[13],'','')||'در بسته نیست');}
else if(wire){const k=window.PacketWire.kinds[d.getElementById('kind').value];card('بخش انتخاب‌شده',k[1]);card('نوع بررسی','قاب آفلاین');card('ارسال فرمان به برد','انجام نمی‌شود');}else card('وضعیت متن','متن JSON کامل نیست');
let details=out.querySelector('.technical');if(!details){details=d.createElement('details');details.className='technical';details.open=technicalOpen;const summary=d.createElement('summary');summary.textContent='جزئیات فنی ارتباط و شمارنده‌ها';details.append(summary);out.append(details);}
const techPaths=wire?new Set(['SOF','version','type','length','CRC16']):new Set(['seq','fl','fl2','n','ce','vm','bpv','bfw','bfl','brx','bce','bvm','bpc','bpr','hac','hls','lac','q','q2','q3','q4','q5','q6','ka','nk','nr','nid','recovery']);
for(const row of Array.from(out.querySelectorAll('.row'))){const path=row.dataset.path,raw=row.querySelector('.value');if(techPaths.has(path)&&row.parentElement!==details)details.append(row);
if(!raw.dataset.raw)raw.dataset.raw=raw.textContent;
let value=Number(raw.dataset.raw);if(raw.dataset.raw==='null'||raw.dataset.raw==='""')value=null;
const formatted=unitValue(path,value,row.querySelector('.note')?.textContent||'',row.querySelector('.name')?.textContent||'');if(formatted){raw.textContent=formatted;const small=d.createElement('small');small.textContent='عدد خام: '+raw.dataset.raw;raw.append(small);}
explain(row);
}
filter();observer.observe(out,{childList:true});}
const observer=new MutationObserver(decorate);decorate();
function revealSelection(){const row=out.querySelector('.selected');if(!row)return;search.value='';filter();const details=row.closest('details');if(details)details.open=true;out.scrollTo({top:Math.max(0,out.scrollTop+row.getBoundingClientRect().top-out.getBoundingClientRect().top-10),behavior:'smooth'});}
input.addEventListener('click',revealSelection);input.addEventListener('keyup',revealSelection);
input.addEventListener('input',()=>{source.className='source-state pasted';source.textContent='متن واردشده یا ویرایش‌شده؛ تأییدنشده';});
d.getElementById(wire?'example':'restore').addEventListener('click',sampleLabel);
if(wire)d.getElementById('kind').addEventListener('change',sampleLabel);
})();
