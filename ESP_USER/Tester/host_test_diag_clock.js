'use strict';
const fs = require('fs');
const path = require('path');
const { JSDOM, VirtualConsole } = require('jsdom');
const htmlPath = path.join(__dirname, '..', 'simple_preview.html');
const html = fs.readFileSync(htmlPath, 'utf8');
const vc = new VirtualConsole();
const dom = new JSDOM(html, {
    runScripts: 'dangerously',
    pretendToBeVisual: true,
    url: 'http://localhost/',
    virtualConsole: vc
});
const win = dom.window;
let failures = 0;
function check(cond, msg) {
    if (!cond) { failures++; console.error('FAIL: ' + msg); }
    else { console.log('PASS: ' + msg); }
}
setTimeout(() => {
    try {
        for (let i = 1; i < 10000; i++) { win.clearInterval(i); win.clearTimeout(i); }
        let now = 100000;
        win.Date.now = function () { return now; };
        function advance(ms) { now += ms; }
        function tick() { win.eval('tickDiagClocks()'); }
        function chargeText() { return win.document.getElementById('stChargeTime').textContent; }
        function uptimeText() { return win.document.getElementById('stUptime').textContent; }
        function diag(charge, uptime) {
            const j = { valid: 1, totalChargeSec: charge+90000, uptimeSec: uptime+90000,
                        workPeriod:{valid:1,charge,uptime},
                        chargeCount: 0, resetCount: 0, errors: [], power: [] };
            win.eval('renderDiag(' + JSON.stringify(j) + ')');
        }
        function tlm(charging, on) {
            if (on === undefined) on = true;
            win.eval('lastData={on:' + (!!on) + ',age:0}; g_isCharging=' + (!!charging) + '; g_tlmReceiveAt=Date.now();');
        }
        const warning=win.evtTextFa(win.evtParse('0,0,0,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0'));
        check(warning.txt==='ساعت تنظیم نبود؛ ثبت داده‌های تاریخ‌دار انجام نشد' && warning.lv===2,'هشدار ساعت با متن کوتاه و بدون شرح عددی نمایش داده می‌شود');
        check(win.evtTimeFa(0)==='بی‌ساعت','هشدارِ پیش از بازیابی تاریخ ساختگی ندارد');
        diag(600, 1000);
        tlm(false);
        tick();
        check(chargeText() === '10 دقیقه 0 ثانیه', 'در بی‌کاری، زمان شارژ از آمار دوره شروع می‌شود');
        check(uptimeText() === '16 دقیقه 40 ثانیه', 'کارکرد از آمار دوره شروع می‌شود');
        advance(1000); tlm(false); tick();
        check(chargeText() === '10 دقیقه 0 ثانیه', 'پس از ۱ ثانیه بی‌کاری، زمان شارژ جلو نمی‌رود');
        check(uptimeText() === '16 دقیقه 41 ثانیه', 'پس از ۱ ثانیه بی‌کاری، کارکرد برد جلو می‌رود');
        advance(1000); tlm(false); tick();
        check(chargeText() === '10 دقیقه 0 ثانیه', 'پس از ۲ ثانیه بی‌کاری، زمان شارژ هنوز ثابت است');
        advance(1000); tlm(true); tick();
        check(chargeText() === '10 دقیقه 1 ثانیه', 'با شارژ فعال و داده تازه، زمان شارژ جلو می‌رود');
        advance(1000); tlm(true); tick();
        check(chargeText() === '10 دقیقه 2 ثانیه', 'ادامه شارژ فعال، زمان شارژ را جلو می‌برد');
        diag(605, 1005);
        tlm(true);
        tick();
        check(chargeText() === '10 دقیقه 5 ثانیه', 'دیاگ تازه عدد ذخیره‌شده برد را جایگزین می‌کند');
        advance(3000);
        tick();
        check(chargeText() === '10 دقیقه 5 ثانیه', 'با داده کهنه، زمان شارژ جلو نمی‌رود');
        advance(1000); tlm(true); tick();
        check(chargeText() === '10 دقیقه 6 ثانیه', 'پس از تازه‌شدن داده، شمارش از همان‌جا ادامه می‌یابد');
        advance(1000); tlm(true, false); tick();
        check(chargeText() === '10 دقیقه 6 ثانیه', 'با لینک قطع، زمان شارژ جلو نمی‌رود');
        win.eval('renderDiag({valid:1,totalChargeSec:9999,uptimeSec:99999,workPeriod:{valid:1,charge:0,uptime:0}})');
        check(chargeText()==='0 ثانیه'&&uptimeText()==='0 ثانیه','هر دو زمان دوره از مبنای ذخیره‌شده صفر نمایش داده می‌شوند، نه عدد خام برد');
        check(win.document.getElementById('boardInfo').textContent==='زمان کل شارژ: 0 ثانیهکارکرد: 0 ثانیهساعت برد: --','اطلاعات برد نیز پس از خام‌کردن صفر است، نه کارکرد قدیمی برد');
        win.eval('renderDiag({valid:1,totalChargeSec:9999,uptimeSec:99999,workPeriod:{valid:1,charge:60,uptime:120}})');
        check(chargeText()==='1 دقیقه 0 ثانیه'&&uptimeText()==='2 دقیقه 0 ثانیه','زمان‌های دوره مستقل از مجموع خام نمایش داده می‌شوند');
        check(win.document.getElementById('boardInfo').textContent==='زمان کل شارژ: 1 دقیقه 0 ثانیهکارکرد: 2 دقیقه 0 ثانیهساعت برد: --','اطلاعات برد فقط با کارکرد تازه جلو می‌رود');
        win.eval('renderDiag({valid:1,totalChargeSec:9999,uptimeSec:99999,workPeriod:{valid:0,charge:0,uptime:0}})');
        check(chargeText()==='--'&&uptimeText()==='--','دوره نامعتبر عدد صفر ساختگی نمایش نمی‌دهد');
        check(win.document.getElementById('boardInfo').textContent==='زمان کل شارژ: --کارکرد: --ساعت برد: --','دوره نامعتبر در اطلاعات برد هم عدد قدیمی یا صفر ساختگی ندارد');
        win.eval('renderDiag({valid:1,totalChargeSec:9999,uptimeSec:99999,boardTime:1793836800})');
        check(chargeText()==='--'&&uptimeText()==='--'&&win.document.getElementById('boardInfo').textContent.startsWith('زمان کل شارژ: --کارکرد: --'),'نبود مبنای دوره در هیچ نمایی به عدد مادام‌عمر برنمی‌گردد');
        check(win.document.getElementById('boardInfo').textContent.endsWith('ساعت برد: '+win.fmtTime(1793836800)),'ساعت واقعی برد با آمار کار اشتباه گرفته و صفر نمی‌شود');
        win.eval('renderDiag({valid:1,boardTime:1793836800,clockFix:{count:3,last:1793836800,dates:[1793700000,1793836800]}})');
        check(win.document.getElementById('clockFixInfo').textContent===win.faNum(3)+' بار · آخرین: '+win.fmtJalaliFull(1793836800),'تعداد و تاریخ آخرین اصلاح ساعت کاربر در پنل دیده می‌شود');
        check(win.document.getElementById('clockFixDates').textContent.includes(win.fmtJalali(1793700000))&&
              win.document.getElementById('clockFixDates').textContent.includes(win.fmtJalali(1793836800)),'تاریخ‌های اصلاح‌های قبلی هم در پنل دیده می‌شوند');
        win.eval('renderDiag({valid:1,boardTime:1793836800,clockFix:{count:0,last:0}})');
        check(win.document.getElementById('clockFixInfo').textContent==='هنوز اصلاحی ثبت نشده','نبود اصلاح قبلی با عدد صفرِ ساختگی نمایش داده نمی‌شود');
        win.eval('renderDiag({valid:0})');
        check(chargeText() === '--', 'بدون دیاگ معتبر، زمان شارژ خط تیره می‌شود');
        check(uptimeText() === '--', 'بدون دیاگ معتبر، کارکرد برد خط تیره می‌شود');
    } catch (e) {
        failures++;
        console.error('FAIL: exception ' + e.message);
    }
    if (failures) { console.error(failures + ' FAILURES'); process.exit(1); }
    console.log('ALL ESP_USER DIAG CLOCK TESTS PASSED');
    process.exit(0);
}, 500);
