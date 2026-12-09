'use strict';
/*
 * [EN] Differential stall tester: run the same browser scenario against two
 *      ESP builds (for example the last known-good commit and the current one)
 *      and report which measurements differ. The user's question, answered by
 *      measurement instead of by guess: "does it drop out here, and does the
 *      good build stay up?"
 *      Usage:
 *        CHROMIUM_PATH=... node diff_panel_stall.js \
 *            --good /path/sim_good --new /path/sim_new [--seconds 60]
 *      Both builds are the same Simulator/main.cpp harness, so the only
 *      difference is the firmware under test.
 */
const {chromium}=require('playwright-core');
const fs=require('fs'),os=require('os'),path=require('path'),net=require('net'),cp=require('child_process'),assert=require('assert/strict');
const delay=ms=>new Promise(resolve=>setTimeout(resolve,ms));
function arg(name,fallback){const i=process.argv.indexOf('--'+name);return i>0&&process.argv[i+1]?process.argv[i+1]:fallback;}
const GOOD=arg('good'),NEW=arg('new'),SECONDS=Number(arg('seconds','60')),REFRESH_MS=Number(arg('refresh-ms','2000'));
const CHROMIUM_PATH=process.env.CHROMIUM_PATH;
const WRITE_MS=process.env.SIMPLE_SIM_WRITE_MS||'150';
if(!GOOD||!NEW)throw Error('usage: --good <sim> --new <sim>');
if(!CHROMIUM_PATH||!fs.existsSync(CHROMIUM_PATH))throw Error('CHROMIUM_PATH must name an installed Chromium');
/* One free port per run, closed again before the simulator starts. */
async function unusedPort(){
    const socket=net.createServer();
    await new Promise(resolve=>socket.listen(0,'127.0.0.1',resolve));
    const port=socket.address().port;
    await new Promise(resolve=>socket.close(resolve));
    return port;
}
/*
 * [EN] The scenario the user reports: the panel is open, then the page is
 *      refreshed repeatedly, while a second tab keeps polling. A build "drops
 *      out" when a refresh fails, a request errors, the page throws, the
 *      simulator restarts, or a telemetry answer takes longer than the panel's
 *      own one-second poll.
 */
async function runScenario(binary,label,slowFlash){
    const root=fs.mkdtempSync(path.join(os.tmpdir(),'stall-'+label+'-'));
    if(slowFlash){
        /*
         * [EN] A board whose filesystem is worn or nearly full does not reject
         *      a write; it keeps retrying it. The closest host model is a file
         *      that cannot be replaced, which makes every clock save fail and
         *      therefore be attempted again on the next poll.
         */
        fs.mkdirSync(path.join(root,'time.json.tmp'),{recursive:true});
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
    let browser=null;
    const result={label,binary,port,refreshesOk:0,refreshesFailed:0,requests:0,http5xx:0,httpErrors:0,
        pageErrors:0,simRestarts:0,slowTelemetry:0,worstTelemetryMs:0,worstRefreshMs:0,unresponsiveSamples:0,fatal:'',failReasons:{}};
    try{
        await new Promise((resolve,reject)=>{
            const timer=setTimeout(()=>reject(Error(label+': simulator did not start: '+log.slice(-400))),20000);
            const poll=setInterval(()=>{if(log.includes('0.0.0.0:'+port)){clearInterval(poll);clearTimeout(timer);resolve();}},100);
        });
        browser=await chromium.launch({executablePath:CHROMIUM_PATH,headless:true,args:['--no-sandbox','--disable-dev-shm-usage']});
        const context=await browser.newContext();
        const longTab=await context.newPage();
        longTab.on('pageerror',()=>{result.pageErrors++;});
        longTab.on('requestfailed',request=>{const reason=request.failure()?.errorText||'';if(new URL(request.url()).pathname==='/t'&&!reason.includes('ERR_ABORTED')){result.httpErrors++;result.failReasons[reason]=(result.failReasons[reason]||0)+1;}});
        longTab.on('response',response=>{result.requests++;if(response.status()>=500)result.http5xx++;});
        await longTab.goto(base,{timeout:30000});
        const refreshTab=await context.newPage();
        refreshTab.on('pageerror',()=>{result.pageErrors++;});
        refreshTab.on('requestfailed',request=>{const reason=request.failure()?.errorText||'';if(new URL(request.url()).pathname==='/t'&&!reason.includes('ERR_ABORTED')){result.httpErrors++;result.failReasons[reason]=(result.failReasons[reason]||0)+1;}});
        refreshTab.on('response',response=>{result.requests++;if(response.status()>=500)result.http5xx++;});
        await refreshTab.goto(base,{timeout:30000});
        /*
         * [EN] Server stall monitor: on a local socket a fast client sees the
         *      server's own blocking time. A gap over 3 s is what the ESP8266
         *      watchdog answers with a reboot, which the user sees as "it cut
         *      out and came back".
         */
        let stop=false;
        const gaps=[];
        let heapStart='';
        try{heapStart=await (await fetch(base+'/heap')).text();}catch(error){heapStart='';}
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
        const refresher=(async()=>{
            while(!stop){
                await delay(REFRESH_MS);
                const started=Date.now();
                try{
                    await refreshTab.reload({timeout:30000});
                    result.refreshesOk++;
                    result.worstRefreshMs=Math.max(result.worstRefreshMs,Date.now()-started);
                }catch(error){
                    result.refreshesFailed++;
                }
            }
        })();
        const slots=Math.max(1,Math.round(SECONDS/5));
        for(let slot=0;slot<slots;slot++){
            await delay(SECONDS*1000/slots);
            const started=Date.now();
            try{
                await longTab.evaluate(async()=>{const response=await fetch('/t',{cache:'no-store'});if(!response.ok)throw Error('status '+response.status);return (await response.json()).on;});
                const elapsed=Date.now()-started;
                result.worstTelemetryMs=Math.max(result.worstTelemetryMs,elapsed);
                if(elapsed>1000)result.slowTelemetry++;
            }catch(error){
                result.unresponsiveSamples++;
            }
        }
        stop=true;
        await refresher.catch(()=>{});
        await monitor.catch(()=>{});
        result.gaps300=gaps.filter(gap=>gap>200).length;
        result.gaps1000=gaps.filter(gap=>gap>1000).length;
        result.gaps3000=gaps.filter(gap=>gap>3000).length;
        result.worstGapMs=gaps.length?Math.max.apply(null,gaps):0;
        result.heapStart=heapStart;
        result.simRestarts=(log.match(/\[sim\] ریستارت/g)||[]).length;
        result.heap=await (await fetch(base+'/heap')).text().catch(()=>'unavailable');
    }catch(error){
        result.fatal=error.message.split('\n')[0];
    }finally{
        if(browser)await browser.close().catch(()=>{});
        server.kill('SIGKILL');
        fs.rmSync(root,{recursive:true,force:true});
    }
    return result;
}
/* [EN] A build "drops out" on any of these; the verdict names them one by one. */
function verdictOf(result){
    const faults=[];
    if(result.fatal)faults.push('fatal: '+result.fatal);
    if(result.refreshesFailed>0)faults.push(result.refreshesFailed+' refresh(es) failed');
    if(result.unresponsiveSamples>0)faults.push(result.unresponsiveSamples+' telemetry sample(s) got no answer');
    if(result.slowTelemetry>0)faults.push(result.slowTelemetry+' telemetry answer(s) slower than 1 s');
    if(result.http5xx>0)faults.push(result.http5xx+' HTTP 5xx');
    if(result.httpErrors>0)faults.push(result.httpErrors+' /t transport error(s)');
    if(result.pageErrors>0)faults.push(result.pageErrors+' page script error(s)');
    if(result.simRestarts>0)faults.push(result.simRestarts+' simulator restart(s)');
    if(result.gaps3000>0)faults.push(result.gaps3000+' server stall(s) over 3 s - a real board would reboot here');
    return faults;
}
(async()=>{
    const slowFlash=process.argv.includes('--slow-flash');
    if(slowFlash)console.log('scenario: clock file cannot be written on this run (worn or full flash model)\n');
    const good=await runScenario(GOOD,'good',slowFlash);
    const fresh=await runScenario(NEW,'new',slowFlash);
    const width=26;
    const rows=[['refreshes ok',good.refreshesOk,fresh.refreshesOk],['refreshes failed',good.refreshesFailed,fresh.refreshesFailed],
        ['requests',good.requests,fresh.requests],['HTTP 5xx',good.http5xx,fresh.http5xx],['/t transport errors',good.httpErrors,fresh.httpErrors],
        ['page script errors',good.pageErrors,fresh.pageErrors],['simulator restarts',good.simRestarts,fresh.simRestarts],
        ['telemetry no answer',good.unresponsiveSamples,fresh.unresponsiveSamples],
        ['telemetry slower than 1 s',good.slowTelemetry,fresh.slowTelemetry],
        ['worst telemetry (ms)',good.worstTelemetryMs,fresh.worstTelemetryMs],
        ['worst refresh (ms)',good.worstRefreshMs,fresh.worstRefreshMs],
        ['server gaps over 200 ms',good.gaps300,fresh.gaps300],
        ['server gaps over 1 s',good.gaps1000,fresh.gaps1000],
        ['server gaps over 3 s',good.gaps3000,fresh.gaps3000],
        ['worst server gap (ms)',good.worstGapMs,fresh.worstGapMs]];
    console.log('measurement'.padEnd(width)+'good'.padStart(12)+'new'.padStart(12)+'   difference');
    for(const [name,a,b] of rows)console.log(name.padEnd(width)+String(a).padStart(12)+String(b).padStart(12)+(a===b?'':'   <= DIFFERENT'));
    const goodFaults=verdictOf(good),newFaults=verdictOf(fresh);
    console.log('\ndropped out?');
    console.log('  good: '+(goodFaults.length?goodFaults.join('; '):'no - it stayed up'));
    console.log('  new : '+(newFaults.length?newFaults.join('; '):'no - it stayed up'));
    console.log('\ntransport failure reasons (good): '+JSON.stringify(good.failReasons));
    console.log('transport failure reasons (new ): '+JSON.stringify(fresh.failReasons));
    console.log('\nheap at start: good='+(good.heapStart||'-')+'  new='+(fresh.heapStart||'-'));
    console.log('heap at end  : good='+(good.heap||'-')+'  new='+(fresh.heap||'-'));
    if(newFaults.length&&!goodFaults.length){
        console.log('\nVERDICT: the new build drops out where the known-good build does not.');
        process.exitCode=1;
    }else if(newFaults.length&&goodFaults.length){
        console.log('\nVERDICT: both builds drop out - the scenario is not specific to the new build.');
        process.exitCode=1;
    }else if(!newFaults.length&&goodFaults.length){
        console.log('\nVERDICT: the new build survives where the known-good one drops out.');
    }else{
        console.log('\nVERDICT: neither build dropped out in this scenario.');
    }
})().catch(error=>{console.error('FAILED: '+error.message);process.exitCode=2;});
