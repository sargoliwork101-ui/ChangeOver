'use strict';
// Offline v2 wire inspector. No networking or device commands.
const kinds=[
 [1,'SET_PARAM','از ESP به برد اصلی','تنظیم یک پارامتر',5],
 [2,'GET_PARAMS','از ESP به برد اصلی','درخواست همهٔ پارامترها',0],
 [4,'LUT_BEGIN','از ESP به برد اصلی','کالیبراسیون: آغاز جدول',2],
 [5,'LUT_CHUNK','از ESP به برد اصلی','کالیبراسیون: ارسال نقاط جدول',11],
 [6,'LUT_COMMIT','از ESP به برد اصلی','کالیبراسیون: ثبت جدول',4],
 [7,'LUT_RESET','از ESP به برد اصلی','کالیبراسیون: درخواست راه‌اندازی مجدد پس از ثبت موفق',4],
 [8,'LUT_READ','از ESP به برد اصلی','کالیبراسیون: خواندن جدول فعال',0],
 [16,'TLM_LIVE','از برد اصلی به ESP','وضعیت زنده؛ ۳۱ مقدار',128],
 [17,'PARAM_REPORT','از برد اصلی به ESP','مقدار اعمال‌شدهٔ پارامتر',5],
 [18,'PARAMS_BULK','از برد اصلی به ESP','یک بخش از فهرست پارامترها؛ پاسخ ممکن است چند قاب باشد',6],
 [19,'LUT_ACK','از برد اصلی به ESP','کالیبراسیون: نتیجهٔ مرحلهٔ جدول',8],
 [20,'LUT_DATA','از برد اصلی به ESP','کالیبراسیون: نقاط جدول فعال',11],
 [21,'PARAM_NAK','از برد اصلی به ESP','رد تنظیم پارامتر',2],
 [48,'TIME_SYNC','از ESP به برد اصلی','تنظیم ساعت Unix',4],
 [49,'DIAG_REQ','از ESP به برد اصلی','درخواست دیاگ؛ دادهٔ خالی',0],
 [49,'DIAG_REQ_CLEAR','از ESP به برد اصلی','درخواست پاک‌کردن سوابق برد و دریافت دیاگ؛ فقط نمونه، اجرا نمی‌شود',1],
 [50,'DIAG_SUMMARY','از برد اصلی به ESP','دیاگ بخش صفر؛ آمار و ساعت',39],
 [50,'DIAG_ERRORS_1','از برد اصلی به ESP','دیاگ بخش یک؛ خطاها از خانهٔ صفر',35],
 [50,'DIAG_ERRORS_2','از برد اصلی به ESP','دیاگ بخش دو؛ خطاها از خانهٔ پنج',35],
 [50,'DIAG_POWER_3','از برد اصلی به ESP','دیاگ بخش سه؛ قطعی برق از خانهٔ صفر',15],
 [50,'DIAG_POWER_4','از برد اصلی به ESP','دیاگ بخش چهار؛ قطعی برق از خانهٔ ده',15],
 [51,'WIFI_CLIENT_STATE','از ESP به برد اصلی','گزارش اتصال کاربر Wi-Fi',1],
 [64,'HELLO','از ESP به برد اصلی','معرفی ESP و بررسی ارتباط',8],
 [65,'HELLO_ACK','از برد اصلی به ESP','پاسخ معرفی و شمارنده‌های برد',24]
];
const hex=v=>v.toString(16).toUpperCase().padStart(2,'0');
const states=['خاموش','شارژ اصلی فعال','تثبیت ولتاژ فعال','شارژ کامل','راه‌اندازی','انتظار تلاش دوباره','انتظار ورودی','خطای نهایی','باتری قطع','دستی','استراحت حرارتی'];
function crc16(bytes){let c=65535;for(const b of bytes){c^=b<<8;for(let i=0;i<8;i++)c=(c&32768)?((c<<1)^0x1021)&65535:(c<<1)&65535;}return c;}
function frame(type,payload){const b=[170,85,2,type,payload.length&255,payload.length>>8,...payload];const c=crc16(b.slice(2));return [...b,c&255,c>>8];}
function put(a,o,v,n=4){for(let i=0;i<n;i++)a[o+i]=Math.floor(v/2**(8*i))&255;}
function sample(k){const [t,name,,,len]=k,p=Array(len).fill(0);
 if(t===1||t===17){p[0]=24;put(p,1,12800);}
 if(t===4)p[0]=p[1]=1;
 if(t===5||t===20){p[0]=1;p[2]=1;put(p,3,100);put(p,7,650);}
 if(t===7)p.splice(0,4,82,83,84,33);
 if(t===16){const q=PacketReference.sample;put(p,0,q.seq,2);p[2]=q.fl;p[3]=q.fl2;q.t.forEach((v,i)=>put(p,4+4*i,v));}
 if(t===18){p[0]=1;p[1]=24;put(p,2,12800);}
 if(t===19){p[0]=1;p[2]=p[3]=1;}
 if(t===21){p[0]=24;p[1]=1;}
 if(t===48)put(p,0,1796895536);
 if(t===49&&len)p[0]=1;
 if(t===50){if(name==='DIAG_SUMMARY'){put(p,9,600);put(p,17,1796895536);}else{p[0]=Number(name.slice(-1));p[1]=p[0]===2?5:p[0]===4?10:0;p[2]=1;put(p,3,1796895536);}}
 if(t===51)p[0]=1;
 if(t===64){p[0]=2;p[1]=1;p[2]=1;put(p,4,600);}
 if(t===65){p[0]=2;p[1]=111;p[2]=15;put(p,4,600);put(p,16,171,2);put(p,18,100,2);}
 return frame(t,p);
}
function decode(b){
 const rows=[],issues=[];let payloadEnd=Math.max(6,b.length-2);
 function field(path,o,n,label,unit='',interpret=null){
  if(o+n>payloadEnd||o+n>b.length){issues.push('دادهٔ ناقص: '+path);return null;}
  let v=0;for(let i=0;i<n;i++)v+=b[o+i]*2**(8*i);
  rows.push({path,start:o,size:n,value:v,label,note:interpret?interpret(v):unit});return v;
 }
 // Header and trailer are included in the clickable byte map.
 payloadEnd=b.length;
 field('SOF',0,2,'نشانهٔ آغاز قاب','بایت‌ها باید AA 55 باشند');
 field('version',2,1,'نسخهٔ پروتکل','باید ۲ باشد');
 const type=field('type',3,1,'نوع پیام','شناسهٔ پیام');
 const len=field('length',4,2,'طول دادهٔ پیام','بایت؛ فقط payload');
 if(b.length<8)return {rows,issues:['قاب کوتاه‌تر از ۸ بایت است']};
 if(b[0]!==170||b[1]!==85)issues.push('آغاز قاب باید AA 55 باشد');
 if(b[2]!==2)issues.push('نسخهٔ پروتکل پشتیبانی نمی‌شود؛ تفسیر زیر فقط بر اساس نسخهٔ ۲ است');
 if(len>512)issues.push('طول پیام از سقف ۵۱۲ بایت بیشتر است');
 if(b.length!==len+8)issues.push('طول اعلام‌شده با تعداد بایت‌ها برابر نیست');
 payloadEnd=Math.min(6+len,b.length-2);
 const f=(path,o,n,label,unit='',fn=null)=>field(path,6+o,n,label,unit,fn);
 const u=(path,o,label,unit='')=>f(path,o,4,label,unit);
 const state=v=>states[v]||'وضعیت ناشناخته';
 const param=v=>'شناسهٔ پارامتر '+v+(window.PacketParamNames?.[v]?' — '+window.PacketParamNames[v]:'');
 const exact=n=>{if(len!==n)issues.push('طول مورد انتظار این پیام '+n+' بایت است');};
 const bitText=(v,names)=>names.map((s,i)=>s+': '+((v&(1<<i))?'روشن':'خاموش')).join(' · ');
 const tlmflags=['نمونه معتبر','ورودی حاضر','اندازه‌گیری معتبر','اجازه کانال ۱','اجازه کانال ۲','تست دستی','دست‌دهی'];
 const extra=['رویداد عدم‌توازن','قفل عدم‌توازن','خروجی مسدود','شارژ غیرمجاز','باتری ضعیف','مسیر قطع','استراحت حرارتی'];
 if(type===1||type===17){exact(5);f('id',0,1,'شناسهٔ پارامتر','',param);u('value',1,type===1?'مقدار درخواستی؛ نه لزوماً اعمال‌شده':'مقدار اعمال‌شده',window.PacketParamDetails?.[b[6]]||'واحد وابسته به پارامتر');}
 else if([2,8].includes(type))exact(0);
 else if(type===4){exact(2);f('n1',0,1,'تعداد نقاط کانال ۱');f('n2',1,1,'تعداد نقاط کانال ۲');}
 else if(type===5||type===20){f('channel',0,1,'شمارهٔ کانال','۱ یا ۲');f('first',1,1,'شمارهٔ اولین نقطه','از صفر');const count=f('count',2,1,'تعداد نقاط این قاب');if(count!==null){exact(3+8*count);for(let i=0;i<count&&3+8*(i+1)<=len;i++){u('points['+i+'].counts',3+i*8,'ADC نقطهٔ '+i,'شمارش');u('points['+i+'].batteryMa',7+i*8,'جریان باتری نقطهٔ '+i,'میلی‌آمپر');}}}
 else if(type===6){exact(4);u('contentCRC32',0,'CRC32 محتوای جدول','این CRC محتوای LUT است؛ با CRC16 قاب فرق دارد');}
 else if(type===7){exact(4);for(let i=0;i<4;i++)f('magic['+i+']',i,1,'نشان تأیید بازنشانی','',v=>String.fromCharCode(v));if(b.slice(6,10).join()!=='82,83,84,33')issues.push('نشان بازنشانی باید RST! باشد');}
 else if(type===16){exact(128);f('seq',0,2,'شمارهٔ قاب');f('fl',2,1,'پرچم اصلی','',v=>bitText(v,tlmflags));f('fl2',3,1,'پرچم دوم','',v=>bitText(v,extra));PacketReference.telemetry.forEach((m,i)=>f('t['+i+']',4+4*i,4,m.name,m.unit,[6,13].includes(i)?state:null));}
 else if(type===18){const count=f('count',0,1,'تعداد پارامترهای همین قاب');if(count!==null){exact(1+5*count);if(count>102)issues.push('بیش از ۱۰۲ پارامتر در یک قاب جا نمی‌شود');for(let i=0;i<count&&1+5*(i+1)<=len;i++){f('items['+i+'].id',1+i*5,1,'شناسهٔ پارامتر','',param);u('items['+i+'].value',2+i*5,'مقدار پارامتر',window.PacketParamDetails?.[b[7+i*5]]||'واحد وابسته به شناسهٔ پارامتر');}}}
 else if(type===19){exact(8);f('stage',0,1,'مرحلهٔ عملیات','',v=>['نامعتبر','آغاز','ارسال قطعه','ثبت','بازنشانی'][v]||'ناشناخته');f('status',1,1,'نتیجهٔ مرحله','',v=>['موفق','مرحله‌ای باز نیست','تعداد نامعتبر','نقطه گم‌شده','ترتیب شمارش نامعتبر','افت جدول','CRC محتوا نامعتبر','خطای فلش','خارج از محدوده'][v]||'ناشناخته');f('n1',2,1,'تعداد نقاط کانال ۱ همین تراکنش');f('n2',3,1,'تعداد نقاط کانال ۲ همین تراکنش');u('contentCRC32',4,'CRC32 محتوای جدول');}
 else if(type===21){exact(2);f('id',0,1,'پارامتر ردشده','',param);f('reason',1,1,'دلیل رد','',v=>v===1?'اعمال نشد':v===2?'طول نامعتبر':'ناشناخته');}
 else if(type===48){exact(4);u('epochSec',0,'ساعت Unix درخواستی','ثانیه از مبدأ Unix؛ نه تاریخ شمسی');}
 else if(type===49){if(![0,1].includes(len))issues.push('درخواست استاندارد باید خالی یا یک بایت 01 باشد');if(len){f('clear',0,1,'درخواست پاک‌کردن سوابق','',v=>v===1?'۱ = پاک‌کردن سوابق برد و پاسخ دیاگ':'این مقدار فرمان پاک‌کردن معتبر نیست؛ برد همچنان پاسخ دیاگ می‌دهد');}}
 else if(type===50){const chunk=f('chunk',0,1,'شمارهٔ بخش دیاگ');if(chunk===0){if(![23,39].includes(len))issues.push('خلاصهٔ قدیمی ۲۳ و خلاصهٔ کامل ۳۹ بایت است');['زمان کل شارژ (ثانیه)','تعداد شارژ کامل','کارکرد برد (ثانیه)','تعداد ریست','ساعت برد؛ در نبود ساعت، کارکرد برد'].forEach((n,i)=>u('summary['+i+']',1+4*i,n));f('errorCount',21,1,'تعداد خطاهای ذخیره‌شده');f('powerCount',22,1,'تعداد قطعی‌های ذخیره‌شده');if(len>=39)['شارژ کامل کانال ۱','شارژ کامل کانال ۲','زمان شارژ کانال ۱ (ثانیه)','زمان شارژ کانال ۲ (ثانیه)'].forEach((n,i)=>u('channelStats['+i+']',23+4*i,n));}
 else if([1,2,3,4].includes(chunk)){f('start',1,1,'اولین خانهٔ این بخش','شماره از صفر');const count=f('count',2,1,'تعداد رکوردهای این بخش');const error=chunk<3,stride=error?32:12,names=error?['زمان Unix خطا','ماسک خطا','ولتاژ ورودی (mV)','ولتاژ پک (mV)','ولتاژ پایین (mV)','ولتاژ بالا (mV)','وضعیت شارژر ۱','وضعیت شارژر ۲']:['زمان قطع Unix','زمان وصل Unix','مدت قطعی (ثانیه)'];if(count!==null){exact(3+count*stride);if(count>(error?5:10))issues.push('تعداد رکورد از اندازهٔ بخش استاندارد بیشتر است');for(let i=0;i<count&&3+(i+1)*stride<=len;i++)names.forEach((n,j)=>f('records['+i+']['+j+']',3+i*stride+4*j,4,n,'',error&&j>=6?state:null));}}
 else issues.push('شمارهٔ بخش دیاگ ناشناخته است');}
 else if(type===51){exact(1);f('connected',0,1,'اتصال کاربر Wi-Fi','',v=>v?'کاربر متصل است':'کاربری متصل نیست');}
 else if(type===64){exact(8);f('wireVersion',0,1,'نسخهٔ پروتکل معرفی');f('espFw',1,1,'نسخهٔ نرم‌افزار ESP');f('role',2,1,'نقش ESP','',v=>v===1?'پنل کاربر':v===2?'پنل کالیبراسیون':'ناشناخته');f('flags',3,1,'وضعیت ESP','',v=>bitText(v,['تله‌متری دیده شده','مرورگر درخواست می‌دهد']));u('uptimeSec',4,'کارکرد ESP','ثانیه');}
 else if(type===65){exact(24);f('wireVersion',0,1,'نسخهٔ پروتکل برد');f('boardFw',1,1,'نسخهٔ نرم‌افزار برد');f('moduleFlags',2,1,'امکانات برد','',v=>bitText(v,['NVM بارگذاری شده','شارژر','عدم‌توازن','دیاگ']));f('reserved',3,1,'رزرو');u('boardUptime',4,'کارکرد برد','ثانیه');u('framesAccepted',8,'قاب پذیرفته‌شده در برد');f('crcErrors',12,2,'خطاهای CRC برد');f('versionErrors',14,2,'خطاهای نسخه برد');f('paramCount',16,2,'تعداد پارامترهای برد');f('commPeriodMs',18,2,'دورهٔ ارتباط','میلی‌ثانیه');u('echoedEspUptime',20,'تکرار کارکرد ESP از HELLO','ثانیه');}
 else issues.push(type===3?'پیام 0x03 رزرو و بدون عملکرد است':'نوع پیام ناشناخته؛ payload تفسیر نمی‌شود');
 payloadEnd=b.length;
 const saved=field('CRC16',b.length-2,2,'CRC16 قاب','CRC-16/CCITT-FALSE');const calculated=crc16(b.slice(2,-2));
 if(saved!==calculated)issues.push('CRC نامعتبر: مقدار صحیح '+hex(calculated&255)+' '+hex(calculated>>8));
 return {rows,issues,type,len,crcOk:saved===calculated};
}
window.PacketWire={kinds,crc16,frame,sample,decode};
const input=document.getElementById('packet'),out=document.getElementById('output'),status=document.getElementById('status'),select=document.getElementById('kind'),about=document.getElementById('about');let spans=[],current=[],previous=null;
for(let i=0;i<kinds.length;i++){const o=document.createElement('option');o.value=i;o.textContent='0x'+hex(kinds[i][0])+' · '+kinds[i][1]+' · '+kinds[i][3];select.append(o);}
function activate(row){out.querySelectorAll('.selected').forEach(el=>el.classList.remove('selected'));row.classList.add('selected');out.scrollTo({top:Math.max(0,out.scrollTop+row.getBoundingClientRect().top-out.getBoundingClientRect().top-10),behavior:'smooth'});}
function render(){const text=input.value,tokens=Array.from(text.matchAll(/\S+/g));spans=tokens.map(m=>({start:m.index,end:m.index+m[0].length}));out.replaceChildren();if(tokens.some(m=>!/^[0-9a-fA-F]{2}$/.test(m[0]))){status.textContent='هر بایت باید دقیقاً دو رقم هگز باشد';return;}
 const bytes=tokens.map(m=>parseInt(m[0],16)),result=decode(bytes);current=result.rows;
 for(const r of current){const row=document.createElement('div');row.className='row';row.dataset.path=r.path;const old=previous?.find(x=>x.path===r.path);if(old&&old.value!==r.value)row.classList.add('changed');for(const [cl,value]of [['path',r.path+' @'+r.start],['value',r.value]]){const el=document.createElement('span');el.className=cl;el.textContent=value;row.append(el);}const body=document.createElement('div'),title=document.createElement('span'),note=document.createElement('span');title.className='name';title.textContent=r.label;note.className='note';note.textContent=r.size+' بایت · '+r.note;body.append(title,note);row.append(body);row.onclick=()=>{activate(row);if(spans[r.start]&&spans[r.start+r.size-1]){input.focus();input.setSelectionRange(spans[r.start].start,spans[r.start+r.size-1].end);}};out.append(row);}
 status.textContent=result.issues.length?'نیاز به بررسی':'قاب سالم';status.className=result.issues.length?'warning':'tag';if(result.issues.length){const e=document.createElement('div');e.className='error';e.textContent=result.issues.join(' / ');out.prepend(e);}
 const k=kinds.find(k=>k[0]===result.type);about.textContent=(k?k[2]+' · '+k[3]:'پیام ناشناخته')+' — دادهٔ ورودی فقط محلی بررسی می‌شود.';previous=current;
}
function sourceClick(){const i=spans.findIndex(s=>input.selectionStart>=s.start&&input.selectionStart<=s.end);const r=current.find(r=>i>=r.start&&i<r.start+r.size);if(!r)return;const row=Array.from(out.querySelectorAll('.row')).find(el=>el.dataset.path===r.path);if(row)activate(row);}
function load(){previous=null;input.value=sample(kinds[select.value]).map(hex).join(' ');render();about.textContent='نمونهٔ آموزشی، نه دریافت زنده — '+kinds[select.value][2]+' · '+kinds[select.value][3];}
input.addEventListener('input',render);input.addEventListener('click',sourceClick);input.addEventListener('keyup',sourceClick);select.addEventListener('change',load);document.getElementById('example').onclick=load;load();
