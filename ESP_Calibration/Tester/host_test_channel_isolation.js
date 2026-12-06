/* [EN] Real-panel channel isolation, edit lifetime and sequential LUT commits; hardware replies are fixtures. */
'use strict';
const fs=require('fs'),path=require('path'),assert=require('assert');
let JSDOM;try{({JSDOM}=require('jsdom'));}catch(e){console.log('SKIP: jsdom missing; channel-isolation tests did not run.');process.exit(0);}
const html=fs.readFileSync(process.env.PANEL_CHANNEL_BASELINE||path.join(__dirname,'../panel_preview.html'),'utf8');
let checks=0,failures=0;
const check=(ok,text)=>{++checks;try{assert.ok(ok,text);console.log('  ok   '+text);}catch(e){++failures;console.error('  FAIL '+text);}};
const plain=v=>JSON.parse(JSON.stringify(v)),same=(a,b)=>JSON.stringify(a)===JSON.stringify(b);
const watchdog=setTimeout(()=>{console.error('FAIL: channel-isolation watchdog');process.exit(1);},60000);
(async()=>{
 const dom=new JSDOM(html,{runScripts:'dangerously',pretendToBeVisual:true,url:'http://localhost/',beforeParse(w){w.scrollTo=()=>{};w.setInterval=()=>0;const timeout=w.setTimeout.bind(w);w.setTimeout=(f,ms,...args)=>f?.name==='poll'?0:timeout(f,ms,...args);}});
 const w=dom.window,d=w.document;
 try{
 await new Promise(r=>setTimeout(r,60));
 const scope=n=>['BAT1','BAT2','BOTH'].forEach(k=>d.getElementById('wc'+k).checked=k===(n?'BAT'+n:'BOTH'));
 const reset=()=>{w.D={on:1,seq:10,fl:7,p:Array(171).fill(0),t:Array(31).fill(0)};w.D.p[2]=w.D.p[3]=1000;w.D.p[13]=w.D.p[14]=500;w.eval('CALS=[];W={run:false,opening:false,K:[]};PEND={};LUT_PENDING=null;CAL_BUSY=false;');w.calinvalidate();scope(0);};
 const capture=(n,i,{bad=false,replace,raw=80+i*20,sc='BAT'+n}={})=>w.calpush({a:k=>k===0||k===7?raw:0},{b1:bad?700:i*30,b2:bad?700:i*31},sc==='BOTH'?[1,2]:[n],sc,i*5,replace);
 const seed=n=>{reset();scope(n);for(let i=0;i<5;i++)capture(n,i,{bad:i===2});w.calrun();w.caldrop(n,120);};
 for(const n of [1,2]){
  const other=3-n;seed(n);const edited=plain(w.calbuild(n)),source=JSON.stringify(w.CALS);
  check(!edited.bad&&w.eval('CALCUT['+(n-1)+'].includes(120)'),'explicit correction repairs only channel '+n);
  scope(other);for(let i=0;i<5;i++)capture(other,i);
  check(same(w.calbuild(n),edited),'recording channel '+other+' does not restore excluded bad points in channel '+n);
  check(w.CALS.slice(0,5).every((s,i)=>JSON.stringify(s)===JSON.stringify(JSON.parse(source)[i])),'recording the other channel leaves original source samples byte-for-byte unchanged');
  check(w.calsel(n).length===4&&w.calsel(other).length===5,'same raw counts and duties on distinct channels are not duplicates in one dataset');
  check(!!w.calview()&&!w.calbuild(other).bad,'separate-channel exclusions remain exportable and the new channel is valid');
  w.calrun();check(!d.getElementById('calck').textContent.includes('duty تکراری'),'independent channels do not produce duplicate-duty warnings');
  if(!w.eval('CALCUT['+(n-1)+'].includes(120)'))w.caldrop(n,120);
  const frozen=plain(w.eval('CALCUT['+(n-1)+']'));capture(other,1,{replace:6});
  check(same(w.eval('CALCUT['+(n-1)+']'),frozen),'repeating the other channel does not clear channel '+n+' edits');
  const filtered=w.CALS.filter(s=>s.sc==='BAT'+n);w.CALS=filtered;scope(n);w.calinvalidate(true);w.caldrop(n,140);
  const target=2;capture(n,2,{replace:target});
  check(!w.eval('CALCUT['+(n-1)+'].includes(120)')&&w.eval('CALCUT['+(n-1)+'].includes(140)'),'remeasuring a corrected point restores only that count, not unrelated exclusions');
  check(!w.calbuild(n).bad,'a successful remeasurement repairs the actual source without a page refresh');
 }
 reset();for(let i=0;i<5;i++)capture(1,i,{sc:'BOTH'});w.calrun();w.caldrop(1,120);w.caldrop(2,140);
 capture(1,2,{sc:'BOTH',replace:2});
 check(w.eval('CALCUT[0].length===0&&CALCUT[1].includes(140)'),'BOTH remeasurement invalidates touched counts independently on both channels');
 w.calrun();w.caldrop(1,140);w.caldelete(3);
 check(w.eval('CALCUT[0].length===0&&CALCUT[1].length===0')&&!!w.calview(),'deleting the last source of an excluded count removes orphan exclusions and permits export');
 reset();for(let i=0;i<5;i++)capture(1,i);scope(1);w.calrun();w.caldrop(1,120);
 w.CALS.push({...plain(w.CALS[2]),d:0,use:0});w.calsmp();w.caluse(5,true);
 check(!w.eval('CALCUT[0].includes(120)'),'reselecting a duty-zero source cannot leave its group excluded');
 reset();for(let i=0;i<5;i++)capture(1,i,{bad:i===2});scope(1);w.calrun();
 check(!!w.calbuild(1).bad,'real descending current still fails validation; channel isolation does not suppress it');
 w.CALS[2].b1=60;w.CALS.push(plain(w.CALS[1]));w.calrun();
 check(d.getElementById('calck').textContent.includes('duty تکراری'),'real same-channel duplicate duty still produces a warning');
 // [EN] Execute production prepare/apply/readback twice without replacing the page or LUT functions.
 for(const order of [[1,2],[2,1]]){
  reset();let board=[{X:[],Y:[]},{X:[],Y:[]}],crc=0,posts=0;const commands=[];
  w.sl=async()=>{};w.pmConfirm=async()=>false;
  const response=()=>({_s:200,ok:1,tx:0,txe:0,st:3,s:0,crc,read:{ready:1,error:0,n1:board[0].X.length,n2:board[1].X.length,r1:board[0].X.map((x,i)=>[x,Math.round(board[0].Y[i]*10)]),r2:board[1].X.map((x,i)=>[x,Math.round(board[1].Y[i]*10)])}});
  w.req=async(url,method='GET',body)=>{
   commands.push([url,method]);
   if(url==='/lut/read')return {_s:200,ok:1};
   if(url==='/lut'&&method==='POST'){
    ++posts;const nums=body.split(',').map(Number),counts=nums.slice(0,2);let at=2;
    board=counts.map(count=>{const X=[],Y=[];for(let i=0;i<count;i++){X.push(nums[at++]);Y.push(nums[at++]/10);}return {X,Y};});crc=nums[at];return {_s:200,ok:1};
   }
   if(url==='/lut')return response();
   if(url==='/t')return {...plain(w.D),_s:200,seq:w.D.seq+1};
   throw Error('unexpected route '+url);
  };
  w.setv=async(id,value)=>{commands.push(['param',id]);w.D.p[id]=value;if(id===19)w.D.fl=value?w.D.fl|32:w.D.fl&~32;};
  const logged=[];w.winfo=async()=>({fs:1,size:0,format:'empty'});w.wlog=async text=>logged.push(text);
  w.wopen=async()=>{w.eval('W.winMs=Date.now()');};
  w.wlatch=async()=>{const i=w.eval('W.K[W.current].i'),raw=80+i*20;return {n:1,seq:i,fl:32,or:0,lo:Array(31).fill(raw),hi:Array(31).fill(raw),la:Array(31).fill(raw),a:()=>raw};};
  const wait=async(pred,label)=>{const end=Date.now()+2500;while(!pred()){if(Date.now()>end)throw Error('timeout '+label+': '+d.getElementById('wS0').textContent);await new Promise(r=>setTimeout(r,5));}};
  for(const n of order){
   scope(n);d.getElementById('wSw').checked=false;d.getElementById('wL').value='0,5,10,15,20';
   w.pmConfirm=async()=>true;const run=w.wStart();
   for(let i=0;i<5;i++){
    await wait(()=>w.eval('W.current')===i&&w.eval('!!W.choose')&&d.getElementById('wGo'),'capture '+n+'/'+i);
    d.getElementById('wB'+n).value=String(i===2?700:i*(n===1?30:31));d.getElementById('wGo').click();
   }
   await wait(()=>d.getElementById('wReviewEnd'),'final capture review');d.getElementById('wReviewEnd').click();await run;w.pmConfirm=async()=>false;
   check(w.eval('W.K.every(k=>k.done&&CALS.includes(k.savedSample))')&&!w.eval('W.run||W.opening'),'real capture forms finish with distinct source links for channel '+n);
   check(logged.filter(t=>t.startsWith('BAT'+n+',')).length===5,'append-only bench log keeps all five source rows for channel '+n);
   w.calrun();w.caldrop(n,120);
   check(!w.calbuild(n).bad,'channel '+n+' corrected before sequential commit '+order.join('→'));
   const other=plain(board[2-n]),before=posts,mark=commands.length;
   await w.lsend(n);
   check(!!w.eval('LUT_PENDING')&&posts===before,'prepare target '+n+' reads board and requires explicit approval without posting LUT');
   await w.lapplypending();
   check(posts===before+1&&w.eval('LSNT===1&&!CAL_BUSY&&!LREAD_IN_PROGRESS&&!LUT_PENDING'),'channel '+n+' commits and verifies without refresh in order '+order.join('→'));
   check(same(board[2-n],other),'commit '+n+' preserves the other board table exactly');
   check(!commands.slice(mark).some(c=>c[0]==='param'&&[2-n,4-n].includes(c[1])),'commit '+n+' never writes the other current gain/offset');
   check(same(board[n-1],{X:plain(w.calbuild(n).X),Y:plain(w.calbuild(n).Y)}),'board readback equals edited target table rather than a stale cached proposal');
  }
  check(posts===2&&w.eval('CALCUT[0].includes(120)&&CALCUT[1].includes(120)'),'two sequential commits retain both independent corrections without refresh');
 }
 console.log(checks+' CHANNEL ISOLATION CHECKS; '+failures+' FAILURE(S)');
 if(failures)process.exitCode=1;
 }finally{dom.window.close();}
})().catch(e=>{console.error(e);process.exitCode=1;}).finally(()=>clearTimeout(watchdog));
