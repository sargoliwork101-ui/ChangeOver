'use strict';
// Native clicks against the generated offline panel, including its fetch adapter.
const fs=require('fs'),path=require('path'),assert=require('assert/strict');
const {JSDOM,VirtualConsole}=require('jsdom');
const html=fs.readFileSync(path.join(__dirname,'..','simple_preview.html'),'utf8');
const errors=[];
const vc=new VirtualConsole();vc.on('jsdomError',e=>errors.push(e.message));
const dom=new JSDOM(html,{runScripts:'dangerously',url:'file:///panel.html',virtualConsole:vc,
    beforeParse(w){w.HTMLCanvasElement.prototype.getContext=()=>null;w.setInterval=()=>0;}});
const w=dom.window,d=w.document;
const flush=async()=>{for(let i=0;i<6;i++)await new Promise(r=>setImmediate(r));};
let checks=0;
function check(ok,msg){assert.ok(ok,msg);checks++;console.log('PASS: '+msg);}
async function login(password){
    w.admOpen();d.getElementById('admPass').value=password;
    d.getElementById('admLoginBtn').click();await flush();
}
(async()=>{
    await flush();
    const initialClock=await (await w.fetch('/diag')).json();
    check(Math.abs(initialClock.boardTime-Date.now()/1000)<3,'offline startup automatically syncs the browser clock without login');
    check((await w.fetch('/clock',{method:'POST'})).status===403,'public time sync does not unlock the admin session probe');
    check((await w.fetch('/clock?sec=1793793600&tz=12600',{method:'POST'})).status===200,'offline automatic clock route accepts an unsigned browser');
    check((await (await w.fetch('/diag')).json()).boardTime===1793793600,'offline clock sync updates diagnostics, not just its response');
    check((await w.fetch('/clock?sec=-1&tz=0',{method:'POST'})).status===400,'offline clock rejects invalid time');
    const format=d.getElementById('admFormat');
    check(format && format.closest('#adminCard').hidden,'format lives only in hidden admin card');
    check((await w.fetch('/evt/format',{method:'POST'})).status===403,'offline format requires authentication');
    check((await w.fetch('/latch/reset',{method:'POST',body:'n=5'})).status===403,'offline reset requires administrator authentication');
    await login('wrong');
    check(!d.getElementById('admGate').hidden && d.getElementById('admMsg').textContent.includes('نادرست'),'wrong password still refused');
    await login('admin');
    check(d.getElementById('admGate').hidden && !d.getElementById('adminCard').hidden,'admin password accepted through actual click and form encoding');
    check(d.getElementById('resetHelp').textContent.includes('ریست ضعف باتری'),'permitted reset choices are explained in the panel');
    const recovery=d.getElementById('resetHelp').closest('details');
    check(['قفل خطا','باتری خراب','باتری ضعیف'].every(x=>recovery.textContent.includes(x))&&(recovery.textContent.match(/با کلیک:/g)||[]).length===3,'each recovery button explains its error and click result in plain language');
    check(!recovery.textContent.includes('ماسک'),'recovery explanations avoid internal technical terms');
    for(const n of ['','5junk','6junk','8junk','05','+5',' 5','5 ','5.0','7','۵']){
        const r=await w.fetch('/latch/reset',{method:'POST',body:new w.URLSearchParams({n}).toString()});
        const j=await r.json();
        check(r.status===400 && j.e==='reset' && j.allowed.join(',')==='5,6,8','offline reset refuses noncanonical command '+JSON.stringify(n));
    }
    for(const n of ['5','6','8']){
        const r=await w.fetch('/latch/reset',{method:'POST',body:'n='+n});
        const j=await r.json();
        check(r.status===200 && j.ok===1 && j.n===Number(n),'offline reset accepts canonical command '+n);
    }
    check(w.admWhy({status:400,body:{e:'reset'}}).includes('۵') && w.admWhy({status:400,body:{e:'reset'}}).includes('۸'),'reset error explains permitted values');
    const originalFetch=w.fetch;let formatCalls=0;
    w.fetch=(u,o)=>{if(u==='/evt/format')formatCalls++;return originalFetch(u,o);};
    w.confirm=()=>true;await w.evtFs(0);
    const removeWifi=[...d.querySelectorAll('#evtFs [data-file]')].find(b=>b.dataset.file==='/wifi.json');
    check(!!removeWifi,'offline admin sees an exact-path delete control for settings');
    removeWifi.click();await flush();
    const afterDelete=await (await w.fetch('/evt/fs')).json();
    check(!afterDelete.files.some(f=>f.name==='/wifi.json') && !d.getElementById('adminCard').hidden,'native offline click deletes selected settings file without logging admin out');
    await originalFetch('/evt/format',{method:'POST'});
    await w.fetch('/evt/snap',{method:'POST'});
    check((await (await w.fetch('/evt/days')).text()).trim().length>0,'history exists before format');
    w.confirm=()=>false;format.click();await flush();
    check(formatCalls===0,'cancelled confirmation never sends format');
    w.confirm=()=>true;format.click();format.click();await flush();
    check(formatCalls===1 && !format.disabled,'confirmed format sends once and unlocks');
    check((await (await w.fetch('/evt/days')).text()).trim()==='','format actually clears offline history');
    check(d.getElementById('admCardMsg').textContent.includes('فرمت شد'),'success shown only for plain ok response');
    const clearedDiag=await (await w.fetch('/diag')).json(),clearedChart=await (await w.fetch('/charts?range=1d')).json();
    check(!clearedDiag.errors.length && !clearedDiag.power.length && !clearedDiag.chargeHistory.length,'offline format clears diagnostic and charge-history records too');
    check(!clearedChart.vin.length && clearedChart.count===0,'offline format clears chart samples');
    check(d.getElementById('diagErrors').textContent.includes('خطایی ثبت نشده') && !d.querySelector('#chargeHistoryList .row'),'successful format refreshes visible diagnostics immediately');
    // A failed or denied format must not be called a success.
    w.fetch=async()=>({ok:false,status:500,text:async()=>'fail'});
    format.click();await flush();
    check(!format.disabled && d.getElementById('admCardMsg').textContent.includes('انجام نشد'),'format failure is visible and retryable');
    w.fetch=async()=>({ok:false,status:403,text:async()=>'admin'});
    format.click();await flush();
    check(d.getElementById('adminCard').hidden && !format.disabled,'expired session locks admin without losing button state');
    w.fetch=originalFetch;
    await w.admLogout();await login('admin');
    check(!d.querySelector('#admOld,#admNew,#admNew2,#admPassBtn'),'password editing is absent from the generated panel');
    check((await originalFetch('/setpass',{method:'POST',body:'old=admin&new=changed-password'})).status===404,'direct offline password mutation is unavailable even to admin');
    await w.admLogout();await login('admin');
    check(d.getElementById('admGate').hidden,'original password still works after rejected mutation and logout');
    const factory=d.getElementById('admFactoryReset');
    check(factory && factory.closest('#adminCard'),'factory reset has a separate admin-only control');
    check((await originalFetch('/factory/reset',{method:'GET'})).status===405,'offline factory reset rejects GET');
    check((await originalFetch('/factory/reset',{method:'POST'})).status===400,'offline factory reset requires erase confirmation');
    let factoryCalls=0,warning='',notice='';
    w.fetch=(url,options)=>{if(url==='/factory/reset'){factoryCalls++;check(options.body==='confirm=ERASE_ESP','confirmed UI sends explicit panel erase token');}return originalFetch(url,options);};
    w.confirm=text=>{warning=text;return false;};factory.click();await flush();
    check(factoryCalls===0 && warning.includes('کالیبراسیون') && warning.includes('رمز') && warning.includes('وای‌فای') && warning.includes('admin'),'cancel sends nothing and warning explains erased data, scope and reconnection');
    w.confirm=()=>true;w.alert=text=>{notice=text;};
    w.fetch=async()=>({ok:false,status:500,text:async()=>'{"ok":0,"e":"format"}'});
    factory.click();await flush();
    check(!notice && d.getElementById('admCardMsg').textContent.includes('تأیید نشد'),'factory failure never claims successful erasure');
    w.fetch=async()=>{throw Error('connection lost');};factory.click();await flush();
    check(!notice && d.getElementById('admCardMsg').textContent.includes('نامشخص'),'lost reset response reports unknown outcome');
    w.fetch=(url,options)=>{if(url==='/factory/reset'){factoryCalls++;check(options.body==='confirm=ERASE_ESP','confirmed UI sends explicit panel erase token');}return originalFetch(url,options);};
    await originalFetch('/wifi',{method:'POST',body:'ssid=custom-network&pass=custom-secret'});
    const beforeFactory=await (await originalFetch('/diag')).json();
    factory.click();factory.click();await flush();
    check(factoryCalls===1 && !factory.disabled && d.getElementById('adminCard').hidden,'confirmed factory reset runs once and locks the panel session');
    check(notice.includes('123456789') && notice.includes('admin') && notice.includes('کالیبراسیون'),'completion explains default Wi-Fi and admin reconnection');
    check((await originalFetch('/factory/reset',{method:'POST',body:'confirm=ERASE_ESP'})).status===403,'factory reset revokes old offline session');
    await login('admin');
    const afterFactory=await (await originalFetch('/diag')).json(),wifi=await (await originalFetch('/wifi')).json();
    check(wifi.ssid==='changeover_userpannel' && !afterFactory.chargeHistory.length,'factory reset restores default Wi-Fi and clears saved history');
    check(afterFactory.chargeCountCh1===beforeFactory.chargeCountCh1 && afterFactory.chargeCountCh2===beforeFactory.chargeCountCh2,'factory reset does not reset live board counters');
    notice='';
    w.fetch=async()=>({ok:false,status:500,text:async()=>'{"ok":0,"e":"verify","erased":0,"restart":1}'});
    factory.click();await flush();
    check(notice.includes('تأیید نشد') && !notice.includes('پنل پاک شد') && !notice.includes('123456789'),'unverified erase never announces success or promises default credentials');
    check(d.getElementById('adminCard').hidden && !factory.disabled,'unverified erase explains pending reboot and locks the revoked session');
    check(errors.length===0,'no script or stylesheet errors during native clicks');
    console.log(`ALL ${checks} LOGIN / FORMAT CHECKS PASSED`);
})().then(()=>w.close()).catch(e=>{console.error(e);w.close();process.exitCode=1;});
