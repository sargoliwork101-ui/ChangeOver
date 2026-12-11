'use strict';
const fs=require('fs'),vm=require('vm'),assert=require('assert/strict');
const source=fs.readFileSync(require('path').join(__dirname,'../simple_panel.h'),'utf8');
const ctx={};vm.createContext(ctx);
vm.runInContext(source.match(/const EVT_CHG_FA=\[.*?\];/)[0]+'\n'+source.match(/function evtChargeText\([^]*?\n\}/)[0],ctx);
let n=0;
for(const [stage,label] of [[0,'Charge stop'],[1,'Bulk'],[2,'Absorb'],[3,'Float']])for(const channel of ['UP','DOWN']){assert.equal(ctx.evtChargeText(channel,stage),channel+': '+label);n++;}
for(const stage of [4,5,6,7,8,9,10,99]){assert.equal(ctx.evtChargeText('UP',stage),'');n++;}
assert(!source.includes("add('کانال ۱ به مرحلهٔ"));
console.log('ALL '+(n+1)+' CHARGE LABEL CHECKS PASSED');

vm.runInContext(source.slice(source.indexOf('function evtTextFa(r){'),source.indexOf('function evtParse(line){')),ctx);
assert.equal(ctx.evtTextFa({chg:2048}).txt,'Input HIGH');
assert.equal(ctx.evtTextFa({chg:8192}).txt,'Input HIGH cleared');
assert.equal(ctx.evtTextFa({chg:2048|8192}).txt,'Input HIGH · Input HIGH cleared');
assert.equal(ctx.evtTextFa({chg:2048|8192}).lv,3);
console.log('ALL 4 INPUT OV LABEL CHECKS PASSED');

vm.runInContext(source.match(/const EVT_FLAG_FA=\[.*?\];/)[0],ctx);
assert.equal(ctx.evtTextFa({chg:32,flags2:4}).txt,'قفل و وضعیت: Imbalance: Output blocked');
assert.equal(ctx.evtTextFa({chg:32,flags2:8}).txt,'قفل و وضعیت: Imbalance: Charge blocked');
assert.equal(ctx.evtTextFa({chg:32,flags2:12}).txt,'قفل و وضعیت: Imbalance: Output blocked + Imbalance: Charge blocked');
assert(!ctx.evtTextFa({chg:32,flags2:0}).txt.includes('همه پاک شد'));
assert.equal(ctx.evtTextFa({chg:32|2048,flags2:0}).txt,'Input HIGH');
assert.equal(ctx.evtTextFa({chg:32,flags2:4}).lv,2);
console.log('ALL 6 PROTECTION LABEL CHECKS PASSED');

assert.equal(ctx.evtTextFa({chg:128,note:2}).txt,'Disconnected');
assert.equal(ctx.evtTextFa({chg:128,note:3}).txt,'Connected');
assert.equal(ctx.evtTextFa({chg:128,note:2}).lv,2);
assert.equal(ctx.evtTextFa({chg:128,note:3}).lv,1);
console.log('ALL 4 LINK LABEL CHECKS PASSED');

for(const [row,text,level] of [
 [{chg:1,note:0},'Panel started',2],
 [{chg:4096,note:0},'Firmware updated',2],
 [{chg:4097,note:0},'Panel started · Firmware updated',2],
 [{chg:1,note:1},'Panel started · Previous battery LOW',2],
 [{chg:4097,note:1},'Panel started · Firmware updated · Previous battery LOW',2],
 [{chg:2,mains:1},'Input ON',1],
 [{chg:2,mains:0},'Input OFF',2],
 [{chg:2|2048,mains:1},'Input HIGH · Input ON',3]
]){const result=ctx.evtTextFa(row);assert.equal(result.txt,text);assert.equal(result.lv,level);}
assert.equal(ctx.evtTextFa({chg:4097,note:1}).txt.split('Firmware updated').length-1,1);
console.log('ALL 17 BOOT AND INPUT LABEL CHECKS PASSED');
