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
    w.fetch=originalFetch;
    await originalFetch('/wifi',{method:'POST',body:'ssid=custom-network&pass=custom-secret'});
    const beforeFactory=await (await originalFetch('/diag')).json();
    let ackCalls=0;
    w.alert=text=>{
        notice=text;
        check(ackCalls===0,'result is displayed before any restart acknowledgement');
        check(text.includes('با زدن تأیید'),'result explains that OK requests restart');
    };
    w.fetch=(url,options)=>{
        if(url==='/factory/reset')factoryCalls++;
        if(url==='/factory/restart'){ackCalls++;check(options.body==='confirm=RESTART_ESP','restart uses separate explicit confirmation');}
        return originalFetch(url,options);
    };
    factory.click();factory.click();await flush();
    check(factoryCalls===1&&ackCalls===1&&d.getElementById('adminCard').hidden,'one erase then one acknowledged restart locks the session');
    check(notice.includes('با موفقیت پاک شد')&&notice.includes('123456789'),'verified result explains erasure and default credentials');
    await login('admin');
    const afterFactory=await (await originalFetch('/diag')).json(),wifi=await (await originalFetch('/wifi')).json();
    check(wifi.ssid==='changeover_userpannel'&&!afterFactory.chargeHistory.length,'acknowledged offline reset restores defaults and clears history');
    check(afterFactory.chargeCountCh1===beforeFactory.chargeCountCh1,'factory reset never changes board lifetime counters');
    check(errors.length===0,'no script or stylesheet errors during native clicks');
    const vm=require('vm');
    const source=fs.readFileSync(path.join(__dirname,'..','simple_panel.h'),'utf8');
    const recovery=source.slice(source.indexOf('let g_factoryWaiting=false;'),source.indexOf('async function evtfmt(){'));
    const config=fs.readFileSync(path.join(__dirname,'..','simple_config.h'),'utf8');
    const version=/SIMPLE_ESP_FW_VERSION\s+(\d+)u/.exec(config)[1];
    check(source.includes('نسخهٔ '+version.replace(/\d/g,n=>'۰۱۲۳۴۵۶۷۸۹'[n])+'</span>'),'visible footer matches actual firmware version');
    async function recoveryCase(reply){
        const timers=[],calls=[],alerts=[];let reloads=0,clears=0,locks=0;
        let probeReply='offline',statusLost=true;
        const result={ok:reply===500?0:1,erased:reply===500?0:1,waitAck:1};
        const ctx={location:{protocol:'http:',reload(){reloads++;}},admReady:true,
            admOpen(){},confirm:()=>true,admSay(){},admLock(){locks++;ctx.admReady=false;},
            showToast(){},resetHistoryView(){clears++;},alert:t=>{
                alerts.push(t);
                check(!calls.some(c=>c[0]==='/factory/restart'),'no restart until user dismisses result dialog');
            },
            setTimeout:(fn,ms)=>{timers.push({fn,ms});return timers.length;},
            evtHttp:async(url,method)=>{calls.push([url,method]);
                if(url==='/factory/reset'){if(reply==='lost')throw Error('lost');return {ok:reply!==403,status:reply,json:async()=>reply===403?{}:result};}
                if(url==='/factory/status'){if(statusLost)throw Error('status lost');return {ok:true,json:async()=>result};}
                if(url==='/factory/restart')return {ok:true};
                if(probeReply==='offline')throw Error('disconnected');
                return {ok:true,json:async()=>({t:probeReply==='invalid'?[]:Array(31).fill(0)})};
            }};
        vm.createContext(ctx);vm.runInContext(recovery,ctx);
        await ctx.factoryResetPanel();
        if(reply===403){check(!timers.length&&!reloads,'denied erase never starts recovery');return;}
        if(reply==='lost'){
            check(!alerts.length&&!calls.some(c=>c[0]==='/factory/restart'),'lost response neither announces success nor restarts');
            await timers.shift().fn();
            check(!alerts.length,'lost readback continues waiting without guessing');
            await ctx.factoryResetPanel();
            statusLost=false;await timers.shift().fn();
            check(calls.filter(c=>c[0]==='/factory/reset').length===1,'lost response reads status without repeating erase');
        }
        check(calls.filter(c=>c[0]==='/factory/restart').length===1&&locks===1,'restart requested exactly once after dialog acknowledgement');
        check(clears===(reply===500?0:1),'only verified erasure clears local history');
        if(reply===500)check(!alerts[0].includes('123456789')&&!alerts[0].includes('با موفقیت'),'verification failure never promises success or default credentials');
        check(timers[0].ms===6000,'reconnection waits beyond restart grace');
        await timers.shift().fn();check(!reloads,'offline telemetry cannot reload');
        probeReply='invalid';await timers.shift().fn();check(!reloads,'invalid telemetry cannot reload');
        probeReply='valid';await timers.shift().fn();check(reloads===1,'valid returning telemetry refreshes page');
    }
    for(const reply of [200,500,'lost',403])await recoveryCase(reply);
    console.log(`ALL ${checks} LOGIN / FORMAT CHECKS PASSED`);
})().then(()=>w.close()).catch(e=>{console.error(e);w.close();process.exitCode=1;});
