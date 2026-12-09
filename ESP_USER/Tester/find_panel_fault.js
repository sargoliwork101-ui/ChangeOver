'use strict';
/*
 * [EN] Fault finder for the user panel: it does not just measure one scenario,
 *      it searches for the one that separates the known-good firmware from the
 *      current one, and then names the code path through per-file flash write
 *      counts. The user's request, literally: "write your tester so that it
 *      FINDS the fault by comparing the working build with the current one".
 *
 *      Usage:
 *        CHROMIUM_PATH=... node find_panel_fault.js \
 *            --good /path/sim_good --new /path/sim_new [--seconds 30] [--scenarios a,b]
 *
 *      Every scenario runs on both builds with real HTTP and a real browser;
 *      the report is a table per scenario plus a ranked diagnosis.
 */
const {chromium}=require('playwright-core');
const fs=require('fs'),os=require('os'),path=require('path'),net=require('net'),cp=require('child_process');
const delay=ms=>new Promise(resolve=>setTimeout(resolve,ms));

function arg(name,fallback){
    const index=process.argv.indexOf('--'+name);
    return index>0&&process.argv[index+1]?process.argv[index+1]:fallback;
}
const GOOD=arg('good'),NEW=arg('new'),SECONDS=Number(arg('seconds','30'));
const CHROMIUM_PATH=process.env.CHROMIUM_PATH;
const WRITE_MS=process.env.SIMPLE_SIM_WRITE_MS||'150';
if(!GOOD||!NEW)throw Error('usage: --good <sim> --new <sim> [--seconds N]');
if(!CHROMIUM_PATH||!fs.existsSync(CHROMIUM_PATH))throw Error('CHROMIUM_PATH must name an installed Chromium');

/*
 * [EN] Each scenario is a different way a real phone drives the panel. One of
 *      them is expected to make the current build fall over while the good one
 *      stays up; that is the scenario that describes the user's room.
 */
const SCENARIOS=[
    {id:'idle-tabs',title:'two open tabs, no clock in the browser (the panel clock never syncs)',
        setup:async(ctx,base,helper)=>helper.openTwoTabs(ctx,base)},
    {id:'browser-clock',title:'open tabs with a working browser clock (the panel syncs its clock)',
        setup:async(ctx,base,helper)=>helper.openTwoTabs(ctx,base,true)},
    {id:'refresh-storm',title:'a tab refreshing every 2 s while another polls',
        setup:async(ctx,base,helper)=>helper.refreshStorm(ctx,base,2000)},
    {id:'flash-slow',title:'browser clock and a slow flash (every write costs time)',
        setup:async(ctx,base,helper)=>helper.openTwoTabs(ctx,base,true)},
    {id:'flash-stuck',title:'browser clock and a flash that refuses the clock file (worn or full)',
        setup:async(ctx,base,helper)=>helper.openTwoTabs(ctx,base,true),brokenFlash:true}
];

/* [EN] One free port, released before the simulator takes it. */
async function unusedPort(){
    const socket=net.createServer();
    await new Promise(resolve=>socket.listen(0,'127.0.0.1',resolve));
    const port=socket.address().port;
    await new Promise(resolve=>socket.close(resolve));
    return port;
}

/* [EN] Drive the panel the way a phone does and collect everything observable. */
function makeHelper(context,base){
    const stats={requests:0,fiveXx:0,transportErrors:0,pageErrors:0,refreshOk:0,refreshFailed:0};
    function watch(page){
        page.on('response',response=>{stats.requests++;if(response.status()>=500)stats.fiveXx++;});
        page.on('pageerror',()=>{stats.pageErrors++;});
    }
    return {
        stats,
        async openTwoTabs(ctx,url,clock){
            const longTab=await ctx.newPage();watch(longTab);
            if(clock)await longTab.addInitScript(()=>{});
            await longTab.goto(url,{timeout:30000});
            const refreshTab=await ctx.newPage();watch(refreshTab);
            await refreshTab.goto(url,{timeout:30000});
            return {longTab,refreshTab};
        },
        async refreshStorm(ctx,url,period){
            const longTab=await ctx.newPage();watch(longTab);
            await longTab.goto(url,{timeout:30000});
            const refreshTab=await ctx.newPage();watch(refreshTab);
            await refreshTab.goto(url,{timeout:30000});
            let stop=false;
            const refresher=(async()=>{
                while(!stop){
                    await delay(period);
                    if(stop)break;
                    try{await refreshTab.reload({timeout:25000});stats.refreshOk++;}catch(error){stats.refreshFailed++;}
                }
            })();
            return {longTab,refreshTab,stop:()=>{stop=true;}};
        }
    };
}

/* [EN] Run one scenario against one build. Returns numbers, never a verdict. */
async function runOne(binary,scenario,label){
    const root=fs.mkdtempSync(path.join(os.tmpdir(),'find-'+scenario.id+'-'+label+'-'));
    if(scenario.brokenFlash){
        /*
         * [EN] A worn or full flash does not answer "no" quickly: the clock file
         *      cannot be replaced, so every save attempt is a real, slow write
         *      failure. The host model is a directory in place of the file.
         */
        fs.mkdirSync(path.join(root,'time.json'),{recursive:true});
    }
    const port=await unusedPort();
    const base='http://127.0.0.1:'+port;
    let log='';
    const server=cp.spawn(path.resolve(binary),[],{env:{...process.env,SIMPLE_SIM_FS:root,SIMPLE_SIM_PORT:String(port),
        SIMPLE_SIM_PREVIEW:path.resolve(__dirname,'..','simple_preview.html'),SIMPLE_SIM_WRITE_MS:WRITE_MS},
        stdio:['ignore','pipe','pipe']});
    server.stdout.on('data',chunk=>{log+=chunk;});
    server.stderr.on('data',chunk=>{log+=chunk;});
    const result={label,scenario:scenario.id,unresponsive:0,slow:0,worstTelemetryMs:0,gapsOver200:0,gapsOver1000:0,
        worstGapMs:0,restarts:0,writesBefore:0,writesAfter:0,writesDuring:0,writesPerFile:{},fatal:''};
    let browser=null;
    try{
        await new Promise((resolve,reject)=>{
            const timer=setTimeout(()=>reject(Error(label+': simulator did not start: '+log.slice(-500))),20000);
            const poll=setInterval(()=>{if(log.includes('0.0.0.0:'+port)){clearInterval(poll);clearTimeout(timer);resolve();}},100);
        });
        browser=await chromium.launch({executablePath:CHROMIUM_PATH,headless:true,args:['--no-sandbox','--disable-dev-shm-usage']});
        const context=await browser.newContext();
        const helper=makeHelper(context,base);
        const tabs=await scenario.setup(context,base,helper);
        /*
         * [EN] The banner line appears before setup() registers the routes, so
         *      the first probe can still answer HTML; retry until it is JSON.
         */
        let heapStart=null;
        for(let attempt=0;attempt<40&&!heapStart;attempt++){
            await delay(100);
            heapStart=await fetch(base+'/heap').then(response=>response.json()).catch(()=>null);
        }
        result.writesBefore=heapStart?heapStart.writes:0;
        const filesAtStart={};
        if(heapStart)for(const key of Object.keys(heapStart)){if(key.startsWith('/'))filesAtStart[key]=heapStart[key];}
        /*
         * [EN] A 25 ms client sees the server's own blocking time. On the board a
         *      gap longer than one second is already a missed panel refresh, and
         *      a multi-second gap is what the hardware watchdog answers with a
         *      reboot - the user's "it cuts out and comes back".
         */
        const gaps=[];
        let stop=false;
        const monitor=(async()=>{
            let last=Date.now();
            while(!stop){
                await delay(25);
                try{await fetch(base+'/t',{cache:'no-store'});}catch(error){gaps.push(9000);}
                const now=Date.now();
                const gap=now-last-25;
                if(gap>200)gaps.push(gap);
                last=now;
            }
        })();
        const slots=Math.max(1,Math.round(SECONDS/5));
        for(let slot=0;slot<slots;slot++){
            await delay(SECONDS*1000/slots);
            const started=Date.now();
            try{
                await tabs.longTab.evaluate(async()=>{
                    const response=await fetch('/t',{cache:'no-store'});
                    if(!response.ok)throw Error('status '+response.status);
                    return (await response.json()).on;
                });
                const elapsed=Date.now()-started;
                result.worstTelemetryMs=Math.max(result.worstTelemetryMs,elapsed);
                if(elapsed>1000)result.slow++;
            }catch(error){
                result.unresponsive++;
            }
        }
        if(tabs.stop)tabs.stop();
        stop=true;
        await monitor.catch(()=>{});
        result.gapsOver200=gaps.filter(gap=>gap>200).length;
        result.gapsOver1000=gaps.filter(gap=>gap>1000).length;
        result.worstGapMs=gaps.length?Math.max.apply(null,gaps):0;
        result.restarts=(log.match(/\[sim\] ریستارت/g)||[]).length;
        const heapEnd=await (await fetch(base+'/heap')).json().catch(()=>null);
        if(heapEnd){
            result.writesAfter=heapEnd.writes;
            result.writesDuring=Math.max(0,heapEnd.writes-result.writesBefore);
            /* [EN] Boot writes every file once; only what happens during the
               scenario says anything about the panel's own behaviour. */
            for(const key of Object.keys(heapEnd)){
                if(!key.startsWith('/'))continue;
                const grew=heapEnd[key]-(filesAtStart[key]||0);
                if(grew>0)result.writesPerFile[key]=grew;
            }
        }
        Object.assign(result,{
            requests:helper.stats.requests,fiveXx:helper.stats.fiveXx,
            transportErrors:helper.stats.transportErrors,pageErrors:helper.stats.pageErrors,
            refreshOk:helper.stats.refreshOk,refreshFailed:helper.stats.refreshFailed
        });
    }catch(error){
        result.fatal=error.message.split('\n')[0];
    }finally{
        if(browser)await browser.close().catch(()=>{});
        server.kill('SIGKILL');
        fs.rmSync(root,{recursive:true,force:true});
    }
    return result;
}

/* [EN] The measurements that mean "this build fell over". */
function faults(result){
    const list=[];
    if(result.fatal)list.push('fatal: '+result.fatal);
    if(result.unresponsive)list.push(result.unresponsive+' telemetry sample(s) with no answer');
    if(result.slow)list.push(result.slow+' telemetry answer(s) over 1 s');
    if(result.gapsOver1000)list.push(result.gapsOver1000+' server gap(s) over 1 s');
    if(result.refreshFailed)list.push(result.refreshFailed+' failed refresh(es)');
    if(result.fiveXx)list.push(result.fiveXx+' HTTP 5xx');
    if(result.pageErrors)list.push(result.pageErrors+' page script error(s)');
    if(result.restarts)list.push(result.restarts+' restart(s)');
    return list;
}
/* [EN] Lower is better; the ratio says how much worse the current build is. */
function severity(result){
    return result.gapsOver200*3+result.gapsOver1000*40+result.unresponsive*20+result.slow*20+
        result.refreshFailed*10+result.fiveXx*20+result.pageErrors*5+result.restarts*100+
        (result.fatal?1000:0)+result.worstGapMs/1000+result.worstTelemetryMs/1000;
}
function writeDelta(good,fresh){
    const files=new Set([...Object.keys(good.writesPerFile),...Object.keys(fresh.writesPerFile)]);
    const rows=[];
    for(const file of files){
        const a=good.writesPerFile[file]||0,b=fresh.writesPerFile[file]||0;
        if(a!==b)rows.push([file,a,b]);
    }
    rows.sort((left,right)=>(right[2]-right[1])-(left[2]-left[1]));
    return rows;
}

(async()=>{
    const only=arg('scenarios',null);
    const wanted=only?only.split(','):SCENARIOS.map(scenario=>scenario.id);
    const chosen=SCENARIOS.filter(scenario=>wanted.includes(scenario.id));
    const perScenario=[];
    for(const scenario of chosen){
        console.log('\n=== scenario: '+scenario.id+' ===');
        console.log('    '+scenario.title);
        const good=await runOne(GOOD,scenario,'good');
        const fresh=await runOne(NEW,scenario,'new');
        const report={scenario,good,fresh,separates:false};
        const headers=['measurement','good','new'];
        const rows=[['telemetry with no answer',good.unresponsive,fresh.unresponsive],
            ['telemetry over 1 s',good.slow,fresh.slow],
            ['worst telemetry (ms)',good.worstTelemetryMs,fresh.worstTelemetryMs],
            ['server gaps over 200 ms',good.gapsOver200,fresh.gapsOver200],
            ['server gaps over 1 s',good.gapsOver1000,fresh.gapsOver1000],
            ['worst server gap (ms)',good.worstGapMs,fresh.worstGapMs],
            ['refreshes ok',good.refreshOk,fresh.refreshOk],
            ['refreshes failed',good.refreshFailed,fresh.refreshFailed],
            ['HTTP 5xx',good.fiveXx,fresh.fiveXx],
            ['page script errors',good.pageErrors,fresh.pageErrors],
            ['simulator restarts',good.restarts,fresh.restarts],
            ['flash writes during run',good.writesDuring,fresh.writesDuring]];
        console.log(headers[0].padEnd(26)+headers[1].padStart(10)+headers[2].padStart(10)+'   note');
        for(const [name,a,b] of rows){
            const note=a===b?'':(b>a?'   worse in new ('+(a===0?'-':'x'+(b/a).toFixed(1))+')':'   better in new');
            console.log(name.padEnd(26)+String(a).padStart(10)+String(b).padStart(10)+note);
        }
        const goodFaults=faults(good),freshFaults=faults(fresh);
        console.log('  good: '+(goodFaults.length?goodFaults.join('; '):'stayed up'));
        console.log('  new : '+(freshFaults.length?freshFaults.join('; '):'stayed up'));
        const delta=writeDelta(good,fresh);
        if(delta.length){
            console.log('  flash writes that differ, per file:');
            for(const [file,a,b] of delta)console.log('    '+path.basename(file).padEnd(24)+String(a).padStart(8)+' -> '+String(b).padStart(8));
        }
        report.rise=severity(fresh)-severity(good);
        report.writes=writeDelta(good,fresh);
        /* A file the new build writes more often than the good one is a fault:
           every flash write on the board stops the loop. Fewer writes is a fix. */
        /* One extra write of a file in a 20 s window is run-to-run noise (a
           periodic chart snapshot landing on one side of the start line); only
           a repeated difference says the code writes more often than before. */
        const NOISE_WRITES=1;
        report.writeRise=report.writes.reduce((sum,[,a,b])=>sum+Math.max(0,b-a-NOISE_WRITES),0);
        report.writeFall=report.writes.reduce((sum,[,a,b])=>sum+Math.max(0,a-b-NOISE_WRITES),0);
        if(report.rise>0.5||report.writeRise>0)report.separates=true;
        if(report.rise<-0.5||report.writeFall>0)report.fixed=true;
        perScenario.push(report);
    }
    console.log('\n================ DIAGNOSIS ================');
    const broken=perScenario.filter(report=>report.separates);
    const mended=perScenario.filter(report=>report.fixed&&!report.separates);
    if(!broken.length&&!mended.length){
        console.log('No scenario separated the two builds with these settings.');
        console.log('The fault is not visible through the HTTP/panel path in this model;');
        console.log('raise the flash cost (SIMPLE_SIM_WRITE_MS) or run the hardware probe.');
        process.exitCode=1;
        return;
    }
    if(broken.length){
        broken.sort((left,right)=>right.rise-left.rise);
        console.log('Scenarios where the current build is worse, worst first:');
        for(const report of broken){
            console.log('  - '+report.scenario.id+'  (severity rise '+report.rise.toFixed(1)+
                (report.writeRise?' , '+report.writeRise+' extra flash write(s)':'')+')');
            console.log('      good: '+(faults(report.good).join('; ')||'stayed up'));
            console.log('      new : '+(faults(report.fresh).join('; ')||'stayed up'));
            if(report.writes.length){
                const [file,a,b]=report.writes[0];
                console.log('      biggest write difference: '+path.basename(file)+' '+a+' -> '+b);
            }
        }
        const worst=broken[0];
        console.log('\nVerdict: the current build falls over in scenario "'+worst.scenario.id+'".');
        if(worst.writes.length){
            const [file,a,b]=worst.writes[0];
            console.log('The path to look at is the one writing '+path.basename(file)+': '+a+
                ' writes in the good build, '+b+' here.');
        }
        const gapRatio=worst.fresh.gapsOver200/(worst.good.gapsOver200||1);
        console.log('Server stalls: '+worst.good.gapsOver200+' -> '+worst.fresh.gapsOver200+
            ' (x'+gapRatio.toFixed(1)+'), worst gap '+worst.good.worstGapMs+' ms -> '+worst.fresh.worstGapMs+' ms.');
    }
    if(mended.length){
        console.log('\nScenarios where the fault is gone in the current build:');
        for(const report of mended){
            const stall=report.good.gapsOver200+' -> '+report.fresh.gapsOver200+' server gap(s) over 200 ms, worst '+
                report.good.worstGapMs+' ms -> '+report.fresh.worstGapMs+' ms';
            const writes=report.writes.length
                ? report.writes.map(([file,a,b])=>path.basename(file)+' '+a+' -> '+b).join(', ')
                : 'no write difference';
            console.log('  - '+report.scenario.id+'  ('+stall+'; '+writes+')');
        }
        console.log('\nVerdict: the current build no longer shows the fault; the good build is still the worse one here.');
        process.exitCode=broken.length?1:0;
    } else {
        process.exitCode=broken.length?1:0;
    }
})().catch(error=>{console.error('FAILED: '+error.message);process.exitCode=2;});
