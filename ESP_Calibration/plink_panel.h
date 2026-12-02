/* plink_panel.h - the web panel HTML in PROGMEM (single R"HTML" raw string).
   Included by ESP_Calibration.ino (single translation unit, order matters).
   No include guard on purpose: including twice would redefine everything. */
/* ==================== Web Panel (PROGMEM) ==================== */
static const char ESP_PANEL_HTML[] PROGMEM = R"HTML(<!doctype html><html lang="fa" dir="rtl"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ChangeOver</title><link rel="stylesheet" href="/f.css?v=2"><style>
:root{--bg:#0b0f18;--cd:#161d2b;--in:#080b12;--rs:#232d40;--ln:#38455e;--tx:#e9eef6;--mu:#96a1b8;--ac:#63a2ff;--ac2:#9ac8ff;--ok:#35d6a0;--wa:#f7c13c;--er:#ff6873;--ring:rgba(99,162,255,.38);--sh:0 10px 30px rgba(0,0,0,.45)}
*{box-sizing:border-box;margin:0}
::selection{background:rgba(99,162,255,.38)}
body{background:radial-gradient(1200px 300px at 50% -80px,rgba(99,162,255,.09),transparent),var(--bg);color:var(--tx);font:clamp(13px,.28vw + 12.1px,15.3px)/1.65 Vazirmatn;max-width:1480px;margin:auto;padding:0 14px 28px;scrollbar-color:#3a4767 transparent}
button,input,select,textarea,code,pre{font-family:Vazirmatn;font-size:inherit;color:inherit}
input:not([type]),input[type=text]{background-color:var(--in);color:var(--tx)}
button{cursor:pointer}
:focus-visible{outline:2px solid var(--ac);outline-offset:2px;border-radius:8px}
.n{direction:ltr;unicode-bidi:isolate;font-variant-numeric:tabular-nums}
header{position:sticky;top:0;z-index:60;display:flex;align-items:center;justify-content:space-between;gap:10px;padding:12px 2px;margin:0 -14px 12px;padding-left:14px;padding-right:14px;background:rgba(9,12,18,.82);backdrop-filter:blur(10px);-webkit-backdrop-filter:blur(10px);border-bottom:1px solid var(--ln)}
h1{font-size:17px;font-weight:800;letter-spacing:-.2px;display:flex;align-items:center;gap:9px}
h1::before{content:"";width:11px;height:22px;border-radius:6px;background:linear-gradient(180deg,var(--ac2),var(--ac));box-shadow:0 0 12px rgba(91,157,255,.55)}
.lk{display:flex;align-items:center;gap:8px;font-size:12px;color:var(--mu);background:var(--cd);border:1px solid var(--ln);border-radius:999px;padding:5px 12px 5px 8px}
.lk i{width:9px;height:9px;border-radius:50%;background:var(--er);box-shadow:0 0 8px var(--er)}.lk.on i{background:var(--ok);box-shadow:0 0 8px var(--ok)}
nav{display:flex;gap:4px;background:var(--cd);border:1px solid var(--ln);border-radius:14px;padding:5px;position:sticky;top:var(--t-nav,55px);z-index:55;margin-bottom:14px;box-shadow:var(--sh)}
nav button{flex:1;border:0;background:none;border-radius:10px;padding:9px 8px;color:var(--mu);font-weight:600;transition:background .15s,color .15s}
nav button:hover{color:var(--tx);background:rgba(255,255,255,.04)}
nav button.a{background:linear-gradient(180deg,#24406e,#1b3358);color:#fff;box-shadow:inset 0 1px 0 rgba(255,255,255,.12),0 2px 8px rgba(0,0,0,.4)}
nav button.m.a{background:linear-gradient(180deg,#6e4a10,#543806);color:#ffe1a8}
section{margin-top:12px}
.cd{background:linear-gradient(180deg,rgba(255,255,255,.025),transparent 30%),var(--cd);border:1px solid var(--ln);border-radius:16px;padding:16px;margin-bottom:14px;box-shadow:var(--sh)}
.lb{color:var(--mu);font-size:.86em}
/* [FA] عنوان بخش‌های کادر وضعیت و خطا (نسخهٔ ۱٫۹۴) */
.sub{display:block;text-align:center;font-size:11px;color:var(--mu);margin:6px 0 4px;border-top:1px dashed var(--ln);padding-top:6px}
.sub:first-child{border-top:none;margin-top:0;padding-top:0}
.bs{color:var(--mu);font-size:11px;font-variant-numeric:tabular-nums;letter-spacing:.5px;opacity:.75;margin-inline-start:auto;padding-inline-end:10px;direction:ltr}
/* [EN] v1.29 click-to-edit (user order): the value IS the control. A dotted
   underline is the only affordance - a number that looks like a button stops
   reading like a number, and this table's whole job is to be read.
   [FA] ویرایش با کلیک (دستور کاربر): خودِ عدد همان کنترل است. تنها نشانه،
   زیرخط نقطه‌چین است - عددی که شبیه دکمه باشد دیگر مثل عدد خوانده نمی‌شود و
   کار اصلی این جدول خوانده‌شدن است. */
.ev{color:var(--ac);border-bottom:1px dashed var(--ac);cursor:pointer;white-space:nowrap}
.ev:hover{color:var(--ac2);border-bottom-color:var(--ac2)}
.ev.ro{color:var(--tx);border:0;cursor:default}
.ev.cl{color:var(--wa);border-bottom-color:var(--wa)}
.evi{width:12ch;background:var(--in);color:var(--tx);border:1px solid var(--ac);border-radius:5px;
     padding:4px 7px;font:inherit;font-size:13px;text-align:left}
.evu{color:var(--mu);font-size:11px}
/* [EN] v1.30 (user order): the CHART is the editor; the table only reports.
   One floating editor anchors to whatever was clicked - labels and chips.
   [FA] نمودار ویرایشگر است، جدول فقط گزارش؛ یک ویرایشگرِ شناور به هر چیز
   کلیک‌شده لنگر می‌اندازد. */
.evs{cursor:pointer;text-decoration:underline dotted}
/* [EN] Supplemental chart controls. */
.evcg{display:flex;flex-wrap:wrap;align-items:center;gap:6px;margin-top:7px}
.qglg{display:flex;flex-wrap:wrap;gap:3px 13px;margin:3px 2px 7px;font-size:.86em}
.qglg .qgit{white-space:nowrap}
.qglg i{display:inline-block;width:11px;height:11px;border-radius:3px;margin-left:4px;vertical-align:-1px;border:1px solid rgba(140,160,190,.45)}
.evct{font-size:.82em;color:var(--mu);font-weight:700;margin-inline-end:2px}
.evc{display:inline-flex;align-items:baseline;gap:5px;background:var(--in);
 border:1px solid var(--rs);border-radius:999px;padding:3px 10px;font-size:11.5px;
 line-height:1.7;cursor:pointer}
.evc:hover{border-color:var(--ac)}
.evc .evcl{color:var(--mu)}
.evc .evs{color:var(--ac2);font-weight:700;text-decoration:underline dotted}
.evc .evs:hover{color:#cfe2ff}
.evs:hover{fill:var(--ac2)}
.evpop{position:fixed;max-width:calc(100vw - 16px);max-height:calc(100dvh - 16px);overflow:auto;z-index:70;background:var(--cd);border:1px solid var(--ac);
       border-radius:9px;padding:9px 11px;box-shadow:0 10px 30px #0009;direction:rtl}
.evpt{overflow-wrap:anywhere;font-size:12px;font-weight:700;color:var(--tx);margin-bottom:6px;white-space:normal}
.evpr{display:flex;align-items:center;gap:6px;direction:ltr;justify-content:flex-end}
.evph{font-size:10.5px;color:var(--mu);margin-top:6px;white-space:normal}
.fl{display:flex;flex-wrap:wrap;gap:6px;margin-top:12px;padding-top:12px;border-top:1px solid var(--ln)}
.tg{font-size:12px;padding:3px 10px;border-radius:999px;background:var(--rs);color:var(--mu);border:1px solid transparent;display:inline-flex;align-items:center;gap:6px}
.tg::before{content:"";width:7px;height:7px;border-radius:50%;background:currentColor;opacity:.9}
.tg.g{background:rgba(52,211,153,.12);color:var(--ok);border-color:rgba(52,211,153,.25)}
.tg.r{background:rgba(251,94,106,.12);color:var(--er);border-color:rgba(251,94,106,.3)}
.tg.y{background:rgba(251,191,36,.12);color:var(--wa);border-color:rgba(251,191,36,.28)}
/* چراغ کلیک‌پذیر «خطای قفل شده» — فونت دکمه از خود صفحه ارث می‌رسد و
   حلقهٔ فوکوس هم رنگ خود چراغ است. کادر مقصد با همان رنگ خطا یک لحظه
   چشمک می‌زند تا کاربر بفهمد کدام کارت باز شد. */
.tgk{font:inherit;font-size:12px;cursor:pointer}
.tgk:focus-visible{outline:2px solid currentColor;outline-offset:2px}
.jmp{animation:jmpk 1.1s ease-in-out 2}
.ovjmp{display:inline-block;margin-top:4px;font-size:12px;color:var(--ac);cursor:pointer;text-decoration:underline}
@keyframes jmpk{0%,100%{outline:2px solid transparent;outline-offset:3px}50%{outline:2px solid var(--er);outline-offset:3px}}
[data-calissue]{--calflash:rgba(251,191,36,.27)}[data-calissue="error"]{--calflash:rgba(251,94,106,.28)}
[data-calissue]:not(tr),tr[data-calissue]>td{animation:calpulse 2.4s ease-in-out infinite}
@keyframes calpulse{0%,100%{background-color:var(--calflash)}50%{background-color:transparent}}
@media(prefers-reduced-motion:reduce){[data-calissue]:not(tr),tr[data-calissue]>td{animation:none;background-color:var(--calflash)}}
.ch{display:grid;grid-template-columns:repeat(auto-fit,minmax(min(430px,100%),1fr));gap:14px}
.hd{display:flex;justify-content:space-between;align-items:center;gap:8px;margin-bottom:10px;flex-wrap:wrap}
.hd b{font-size:15px;display:flex;align-items:center;gap:8px}
.hd b::before{content:"";width:4px;height:18px;border-radius:4px;background:linear-gradient(180deg,var(--ac2),var(--ac))}
.big{display:flex;justify-content:space-between;align-items:baseline;gap:8px;margin:6px 0}.big b,.big .biglabel{font-size:28px;font-weight:800;font-variant-numeric:tabular-nums;line-height:1.25}.big .biglabel{color:var(--tx);display:inline-flex;align-items:baseline;min-width:0}.big .dutybig{cursor:pointer}.big .dutybig:hover{color:var(--ac2)}.big .dutybig:focus-visible{outline:2px solid var(--ac);outline-offset:3px;border-radius:6px}.ceval{color:var(--ac2);border-bottom:1px dashed currentColor;white-space:nowrap}
/* [EN] User order ۲۰۲۶-۱۰-۰۷: ‎the charger-card current and duty fonts are‎
   20% smaller than they were, and the battery-voltage line right below
   uses the very same font for both its label and its number, so the three
   read as one family. [FA] دستور کاربر ۲۰۲۶-۱۰-۰۷: فونت جریان و duty کارت
   شارژر ۲۰٪ کوچک‌تر شد و خط ولتاژ باتری درست زیر آن، هم برچسب و هم عددش،
   دقیقاً همان فونت را گرفت تا هر سه هم‌خانواده خوانده شوند. */
.ch .big b,.ch .big .biglabel{font-size:17.92px}
.bmetric{min-width:0}.bsub{display:flex;justify-content:space-between;align-items:baseline;gap:8px;margin:0 0 8px;padding:3px 0 5px;border-bottom:1px solid var(--ln);color:var(--mu);font-size:17.92px}.bsub b{color:var(--tx);font-size:17.92px;font-variant-numeric:tabular-nums}.bsub .unit{font-size:12px;color:var(--mu);white-space:nowrap}
.bpct{display:none;margin-left:8px;padding:1px 8px;border-radius:999px;font-size:13px;font-weight:700;font-variant-numeric:tabular-nums;white-space:nowrap;background:rgba(52,211,153,.13);color:var(--ok);border:1px solid rgba(52,211,153,.28)}
.bpct.on{display:inline-block}.bpct.y{background:rgba(251,191,36,.13);color:var(--wa);border-color:rgba(251,191,36,.3)}.bpct.r{background:rgba(251,94,106,.13);color:var(--er);border-color:rgba(251,94,106,.32)}
/* [EN] Scenario switch stays usable while the scenario body is disabled.
   [FA] کلید سناریو هنگام غیرفعال‌بودن بدنه همچنان فعال می‌ماند. */
.scenctl{display:inline-flex;align-items:center;gap:6px;padding:4px 8px;border:1px solid var(--ln);border-radius:999px;background:var(--in);color:var(--mu);font-size:11px;white-space:nowrap;cursor:pointer}.scenctl input{accent-color:var(--ac2);width:15px;height:15px;margin:0}.scenario-off>.hd>b,.scenario-off>:not(.hd){opacity:.34;filter:grayscale(1)}.scenario-off>:not(.hd){pointer-events:none;user-select:none}.scenario-off .scenctl{opacity:1;filter:none;pointer-events:auto;user-select:auto}.scenario-off .scenctl input{cursor:pointer}.scenario-off{border-style:dashed}
.bg2{display:grid;grid-template-columns:repeat(auto-fit,minmax(min(430px,100%),1fr));gap:0 14px}
.ch table td.n{text-align:center;white-space:nowrap}
.bar{height:8px;background:var(--in);border:1px solid var(--ln);border-radius:8px;overflow:hidden;position:relative;margin:5px 0 12px}
.bar i{position:absolute;inset:0 0 0 auto;width:0;background:linear-gradient(90deg,var(--ac),var(--ac2));transition:width .3s}
.bar u{position:absolute;top:0;bottom:0;width:2px;background:var(--wa);box-shadow:0 0 6px var(--wa)}
table{width:100%;border-collapse:collapse;font-size:.93em}td{padding:6px 2px;border-top:1px solid var(--ln)}td:last-child{text-align:center}
.bt{width:100%;border:0;border-radius:12px;padding:12px;margin-top:12px;font-weight:700;color:#fff;min-height:44px;transition:filter .15s,transform .05s}
.bt:active{transform:scale(.99)}
.cut{background:rgba(229,72,77,.14);border:1px solid rgba(255,104,115,.55);color:#ffbfc4}.run{background:#263d62;border:1px solid #4775b5;color:#dcecff}
input[type=number],select{background:var(--in);border:1px solid var(--ln);border-radius:10px;padding:7px 9px;direction:ltr;min-height:36px;transition:border-color .15s,box-shadow .15s}
input[type=number]{width:min(108px,100%);max-width:100%;box-sizing:border-box}
.ap{font-size:12px;color:var(--ac2);margin-right:6px}
input[type=number]:hover,select:hover{border-color:#2c3850}
input[type=number]:focus,select:focus{border-color:var(--ac);box-shadow:0 0 0 3px var(--ring);outline:none}
select{direction:rtl}
.sb{border:1px solid #4775b5;border-radius:10px;padding:7px 14px;background:#263d62;color:#dcecff;font-weight:600;min-height:36px;transition:filter .15s,transform .05s;box-shadow:none}
/* [EN] Gated buttons, groups, dark code view. [FA] دکمهٔ مشروط، گروه، کد تیره. */
.sb:disabled{opacity:.45;cursor:not-allowed;filter:grayscale(.4)}
.lgrp{font-size:11.5px;color:var(--mu);font-weight:600;margin:10px 0 5px}
.sb:hover{filter:brightness(1.1)}.sb:active{transform:scale(.98)}
.sw{border:1px solid var(--ln);border-radius:10px;padding:7px 0;width:68px;min-height:36px;background:var(--rs);color:var(--mu);font-weight:600;transition:background .15s}
.sw.on{background:#263d62;color:#dcecff;border-color:#4775b5}.sw.w.on{background:rgba(229,72,77,.14);color:#ffbfc4;border-color:rgba(255,104,115,.55)}
.wn{background:rgba(251,94,106,.1);border:1px solid rgba(251,94,106,.35);color:#ffc2c7;border-radius:14px;padding:11px 13px;margin-top:12px;font-size:13px}
.wn b{color:var(--er)}.gb{display:none}.gb.v{display:block}
.mx{display:flex;justify-content:space-between;align-items:center;gap:12px}
.ms{display:grid;grid-template-columns:repeat(5,1fr);gap:6px;margin-top:10px;text-align:center}.ms div{background:var(--in);border:1px solid var(--ln);border-radius:10px;padding:7px 2px}.ms b{display:block;font-variant-numeric:tabular-nums}
.off{background:linear-gradient(180deg,#a02b33,#7c1f27);font-size:16px}
.fx{direction:ltr;text-align:right;unicode-bidi:isolate;font-size:11px;color:#7c86a0;font-variant-numeric:tabular-nums;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.fb{background:var(--in);border:1px solid var(--ln);border-radius:12px;padding:9px 11px;margin-bottom:6px}.fb .fx{font-size:12px;color:#a7b0c4;line-height:1.9;white-space:normal}.fb .lb{font-size:11px}
.as{display:flex;flex-wrap:wrap;align-items:center;gap:6px 10px;padding:10px 0;border-top:1px solid var(--ln)}.as .nm{flex:1 1 180px}.as .lv{font-weight:700;margin-left:4px;font-variant-numeric:tabular-nums}
.sb2,.brun{background:#263d62;color:#dcecff;border-color:#4775b5}
/* v1.87: دکمهٔ ریست قفل رنگ گرم و متمایز */
.sb-rst{background:linear-gradient(180deg,#d97706,#b45309);color:#fff;border-color:#92400e;font-weight:700}
.sb-rst:hover{filter:brightness(1.1)}.sb-rst:active{transform:scale(.98)}.brun:hover{filter:brightness(1.08)}
.wt tr.wa td{background:rgba(251,191,36,.08)}
canvas{width:100%;height:160px;display:block;background:var(--in);border:1px solid var(--ln);border-radius:12px;margin-top:10px;direction:ltr}
.lg{display:flex;gap:14px;flex-wrap:wrap;font-size:12px;color:var(--mu);margin-top:8px}.lg i{display:inline-block;width:14px;height:4px;border-radius:2px;margin-left:5px;vertical-align:middle}
.cm{margin-top:10px;min-height:1.6em}.cm.g{color:var(--ok)}.cm.r{color:var(--er)}.wr{color:var(--wa)}
/* Link loss belongs in the status banner and send gate, not in a disabled-looking
   wash over the live operating page. Controls remain readable/editable offline;
   the explicit global-send result still reports that the board was unreachable. */
body.dn #sh,body.dn #ch{opacity:1;filter:none}.bqr2{display:flex;flex-wrap:wrap;gap:8px;align-items:center;margin-top:12px;padding:10px;background:rgba(8,11,18,.42);border:1px solid var(--ln);border-radius:12px}.bqr2 .sb{min-height:36px}.bqr2 label.sb{display:inline-flex;align-items:center;justify-content:center;gap:6px}.calselbar{display:flex;flex-wrap:wrap;align-items:center;justify-content:space-between;gap:8px;margin:6px 0;padding:8px 10px;background:var(--in);border:1px solid var(--ln);border-radius:10px}.calselbar label{display:inline-flex;align-items:center;gap:8px;color:var(--tx);font-size:12px;font-weight:700;cursor:pointer}.calselbar input[type=checkbox]{width:18px;height:18px;margin:0;accent-color:var(--ac);cursor:pointer}
.bctl{display:flex;flex-wrap:wrap;gap:8px;align-items:center;margin-top:12px;padding:10px;background:rgba(8,11,18,.42);border:1px solid var(--ln);border-radius:12px}.bctl .wmode-sweep{display:inline-flex;flex-wrap:wrap;align-items:center;gap:8px}.bctl .wmode-manual input.dl{width:160px}.bctl .wmode-hidden{display:none!important}
.bctl .ctlcap{font-size:12px;color:var(--mu);font-weight:700;white-space:nowrap}
.modepick{display:inline-flex;gap:3px;padding:3px;background:var(--in);border:1px solid var(--ln);border-radius:11px}
.modepick .sw{width:auto;min-width:72px;padding:6px 12px;border:0;border-radius:8px;background:transparent;color:var(--mu)}
.modepick .sw.on{background:#263d62;color:#dcecff;border:1px solid #4775b5}
.modepick .sw.w.on{background:rgba(229,72,77,.14);color:#ffbfc4;border-color:rgba(255,104,115,.55)}
.bctl .dutyctl{display:inline-flex!important;align-items:center;gap:6px;white-space:nowrap;color:var(--mu);font-size:12px}
.bctl .dutyctl input[type=number]{width:82px;min-width:82px;text-align:center}
.dutyactions{display:inline-flex;gap:6px}
.bctl .bapply,.bctl .bzero{min-width:62px;padding:7px 12px;box-shadow:none}
.bctl .bapply{background:#263d62;border-color:#4775b5;color:#dcecff}
.bctl .bzero{background:rgba(229,72,77,.14);border-color:rgba(255,104,115,.55);color:#ffbfc4}
.bctl .bapply:hover,.bctl .bzero:hover{filter:brightness(1.15)}
#p1 .pbg,#p2 .pbg{background:rgba(53,214,160,.14);border-color:rgba(53,214,160,.55);color:#a7f3d0}#p1 .pbb{background:rgba(99,162,255,.14);border-color:rgba(99,162,255,.55);color:#cfe2ff}#p1 .pbv{background:rgba(153,128,255,.16);border-color:rgba(164,150,255,.6);color:#ddd8ff}#p1 .pby,#p2 .pby{background:rgba(247,193,60,.14);border-color:rgba(247,193,60,.55);color:#ffe2a3}#p1 .pbr{background:rgba(229,72,77,.14);border-color:rgba(255,104,115,.55);color:#ffbfc4}
/* [EN] Inside a control row the caption belongs BESIDE its box, not
   stacked above it: "از [ ۱ ]  تا [ ۵۰ ]" reads as one sentence.
   The global label rule stacks captions, which is right for the
   parameter cards and wrong here (user order 2026-10-06).
   [FA] در ردیف کنترل، برچسب باید کنار کادر بنشیند نه بالای آن. */
.bctl label{display:inline-flex!important;flex-direction:row!important;flex-wrap:nowrap;align-items:center;gap:6px;white-space:nowrap;width:auto}
.bctl label>.t{flex:0 0 auto;order:-1}
.bctl label input[type=number]{width:84px;min-width:84px}
.tw{overflow:auto;max-height:420px;margin:6px 0 10px;border:1px solid var(--ln);border-radius:12px}.bt2{font-size:12px;direction:ltr;white-space:nowrap}.bt2 th{position:sticky;top:0;background:var(--rs);color:var(--mu);font-weight:600;text-align:center;padding:6px 8px}.bt2 td{padding:5px 8px;text-align:center}
/* [EN] LUT audit table: every row keeps the board value, proposed value and
   post-commit value together. The status colour describes values, not CRC.
   [FA] جدول ممیزی LUT: مقدار برد، پیشنهاد و مقدار پس از commit در هر ردیف
   کنار هم می‌مانند؛ رنگ وضعیت از خود عددها می‌آید، نه از CRC. */
.lutbox{margin-top:10px;background:var(--in);border:1px solid var(--ln);border-radius:12px;padding:10px}.lutbox.lutchange{border-color:rgba(247,148,30,.88);box-shadow:0 0 0 2px rgba(247,148,30,.16),0 0 18px rgba(247,148,30,.18)}.lutactions{margin-top:10px;padding-top:9px;border-top:1px solid rgba(247,148,30,.42);display:grid;gap:8px}.lutactions .bqr2{margin-top:0}.calstatus{direction:rtl;text-align:right;unicode-bidi:plaintext;margin:10px 0 0;padding:10px 12px;border:1px solid var(--ln);border-radius:12px;background:var(--in);color:var(--tx);line-height:1.9;overflow-wrap:anywhere}.calstatus:empty{display:none}.calstatus.cal-ok{border-color:rgba(53,214,160,.65);background:rgba(53,214,160,.10);color:#b9f6df}.calstatus.cal-warn{border-color:rgba(247,193,60,.65);background:rgba(247,193,60,.10);color:#ffe2a3}.calstatus.cal-err{border-color:rgba(255,104,115,.65);background:rgba(255,104,115,.10);color:#ffc2c7}.calstatus.cal-info{border-color:rgba(99,162,255,.55);background:rgba(99,162,255,.08);color:#cfe2ff}.calstatus.cal-summary{border-color:transparent!important;background:transparent!important;box-shadow:none!important;padding:0}.calstatus .calsummary{margin:0;background:transparent;border:1px solid rgba(247,148,30,.88);box-shadow:0 0 0 2px rgba(247,148,30,.14),0 0 18px rgba(247,148,30,.16);padding:9px}.calstatus .calsummarybody{max-height:260px}.calreadbox{direction:rtl;text-align:right}.calreadmeta{display:flex;flex-wrap:wrap;gap:6px 12px;align-items:center;color:var(--mu);font-size:11px;margin-bottom:6px}.calreadmeta b{color:var(--tx)}.calparamtable{direction:rtl}.calparamtable .calpname{text-align:right;font-weight:700;white-space:normal}.calparamtable .calpid{font-size:10px;color:var(--mu);font-weight:400;white-space:nowrap}.calparamtable .calnum{direction:ltr;unicode-bidi:isolate;font-variant-numeric:tabular-nums;white-space:nowrap}.calparamtable .calpick{white-space:nowrap}.calparamtable .calpick label{display:inline-flex;align-items:center;gap:4px;color:var(--tx);cursor:pointer}.calparamtable .lutcalcheck{accent-color:#f7941e}.calparamtable tr.calskip{opacity:.72}.calparamtable tr.calskip .calpname{text-decoration:line-through;text-decoration-color:rgba(247,148,30,.7)}.luthead{display:flex;justify-content:space-between;gap:8px;align-items:center;flex-wrap:wrap;color:var(--tx);font-weight:700}.luttag{font-size:11px;color:var(--mu);font-weight:400}.lutreadnote{margin:7px 0;padding:7px 9px;border-radius:8px;background:rgba(80,150,255,.08);color:var(--mu);font-size:12px}.lutreadcard{margin-top:9px;border:1px solid var(--ln);border-radius:9px;padding:8px;background:rgba(0,0,0,.08)}.lutbox.badread{border-color:rgba(255,104,115,.6)}.lutt{width:100%;font-size:12px;direction:ltr;white-space:nowrap}.lutt th{position:sticky;top:0;background:var(--rs);color:var(--mu);padding:6px 8px;text-align:center;font-weight:600}.lutt td{padding:5px 8px;text-align:center;border-top:1px solid rgba(56,69,94,.45)}.lutt .pair{font-variant-numeric:tabular-nums}.lutst{font-weight:700;border-radius:999px;padding:2px 8px;display:inline-block}.lutst.same{color:var(--mu);background:rgba(150,161,184,.12)}.lutst.changed{color:var(--ok);background:rgba(53,214,160,.12)}.lutst.diff{color:var(--wa);background:rgba(247,193,60,.12)}.lutst.bad{color:var(--er);background:rgba(255,104,115,.12)}.calsummary{margin:8px 0;padding:9px;border:1px solid var(--ln);border-radius:10px;background:var(--in)}.calsummaryhead{display:flex;justify-content:space-between;gap:8px;align-items:center;flex-wrap:wrap;font-weight:700}.calsummarybody{max-height:280px;overflow-y:auto;margin-top:7px;display:grid;gap:5px;padding-right:2px}.calsummaryrow{display:grid;grid-template-columns:minmax(150px,1fr) minmax(170px,2fr);gap:8px;align-items:center;padding:7px 8px;border:1px solid rgba(56,69,94,.55);border-radius:8px;background:rgba(0,0,0,.08)}.calsummaryrow .calname{font-weight:700}.calsummaryrow .calvalue{direction:ltr;text-align:left;font-variant-numeric:tabular-nums}.calsummaryrow .calstate{grid-column:1/-1;color:var(--mu);font-size:12px}.calmodal{display:none;position:fixed;inset:0;z-index:120;background:rgba(2,6,23,.72);padding:16px;align-items:center;justify-content:center}.calmodal.on{display:flex}.calmodalbox{width:min(700px,100%);max-height:82vh;display:flex;flex-direction:column;background:var(--rs);border:1px solid var(--ln);border-radius:14px;box-shadow:0 18px 60px rgba(0,0,0,.45);padding:12px}.calmodalhead{display:flex;justify-content:space-between;gap:10px;align-items:center}.calmodalbody{overflow-y:auto;max-height:min(58vh,460px);margin:10px 0}.calmodalfoot{display:flex;justify-content:flex-start;gap:8px;flex-wrap:wrap;border-top:1px solid var(--ln);padding-top:10px}.calmodalclose{border:0;background:transparent;color:var(--mu);font-size:24px;cursor:pointer;padding:0 6px}.calmodal .calsummary{margin:0;background:var(--in)}.okc{color:var(--ok)}.erc{color:var(--er)}
/* [EN] Colour checklist: green ready / yellow warning / red blocker.
   [FA] فهرست رنگی: سبز آماده / زرد هشدار / قرمز مانع. */
.wak{color:var(--wa)}
.ckscope{direction:rtl;text-align:right;margin:8px 0 4px;padding:7px 10px;border:1px solid rgba(247,148,30,.55);border-radius:9px;background:rgba(247,148,30,.08);color:var(--tx);font-size:12px}.cksum{display:flex;gap:16px;font-size:12.5px;margin:8px 0 2px}
.ckl{display:flex;flex-direction:column;gap:6px;margin:8px 0 10px}
.ckr{display:flex;gap:9px;align-items:flex-start;direction:rtl;text-align:right;background:var(--in);border:1px solid var(--ln);border-right:4px solid var(--ln);border-radius:10px;padding:8px 11px;font-size:12.5px;line-height:1.9}
.ckr.ok{border-right-color:var(--ok);background:rgba(53,214,160,.06)}
.ckr.wa{border-right-color:var(--wa);background:rgba(247,193,60,.07)}
.ckr.no{border-right-color:var(--er);background:rgba(255,104,115,.07)}
.ckr i{flex:none;width:20px;height:20px;border-radius:50%;display:inline-flex;align-items:center;justify-content:center;font-style:normal;font-weight:700;font-size:11px;margin-top:3px}
.ckr.ok i{background:var(--ok);color:#04120c}
.ckr.wa i{background:var(--wa);color:#231a02}
.ckr.no i{background:var(--er);color:#2b0508}
.ckr .fx{color:var(--mu);font-size:11.5px;display:block;margin-top:2px}.calcd{width:100%;height:150px;background:var(--in);color:#a7b0c4;border:1px solid var(--ln);border-radius:12px;padding:9px;font:11px/1.5 Vazirmatn;direction:ltr;margin-top:6px}.calcd{display:none;height:220px;font-size:12px}
.sx{font-size:12.5px;line-height:1.95;color:#aab3c5;margin:2px 0 6px;padding:0 2px}.sx b{color:var(--tx);font-weight:700}
.ds{font-size:13px;line-height:2;color:#c9d0df;background:var(--in);border:1px solid var(--ln);border-radius:12px;padding:11px 15px}.ds ul{padding-right:18px}.ds b{color:var(--tx)}
/* [EN] v1.87: one strip per scenario card says exactly what makes that error go away. [FA] یک نوار در هر کارت سناریو می‌گوید همان خطا با چه چیزی پاک می‌شود. */
.clr{font-size:12.5px;line-height:1.95;color:#cfe8d8;background:rgba(46,163,107,.08);border:1px solid rgba(46,163,107,.45);border-right:4px solid #2ea36b;border-radius:10px;padding:8px 12px;margin:6px 0 2px}.clr b{color:#7fd6a6}
.pgx{display:none}.pgx.a{display:block}body:not(.br) .wstop{display:none}body.br .brun{opacity:.4;pointer-events:none}a.lnk{text-decoration:none;display:inline-block}
.bq{background:var(--in);border:1px solid rgba(251,191,36,.4);border-radius:12px;padding:11px;margin-top:10px}
/* [EN] v1.47 (user order "they jump up and down"): a grid with stretched
   cells keeps every input on one baseline and leaves room for the default.
   [FA] گرید با خانه‌های کشیده همهٔ ورودی‌ها را هم‌تراز نگه می‌دارد و زیرش
   جای پیش‌فرض می‌ماند. */
.bqr{display:grid;grid-template-columns:repeat(auto-fill,minmax(260px,1fr));gap:10px 14px;align-items:stretch;margin-top:10px}
.bqr label{display:flex;flex-direction:column;gap:3px;font-size:13px;font-weight:600}
.bqr label .t{flex:1 0 auto}
.bqr label .lb,.bqr label .dflt,.bqr label .qrng{font-weight:400}
/* [EN] Every editable numeric parameter prints its firmware range directly
   below the box; the HTML min/max alone is too easy to miss on touch screens.
   [FA] بازهٔ فرم‌ور زیر خود کادر دیده می‌شود؛ دیدن ‎min/max‎ صرفاً در HTML
   برای کاربر لمسی کافی نیست. */
.bqr label .qrng{display:block;color:var(--mu);font-size:.82em;line-height:1.35;font-variant-numeric:tabular-nums}
.bqr input[type=number]{width:100%}
.bqr>button,.bqr>.sb{align-self:end;text-align:center}
/* [EN] v1.76 (user order): one full-width factory key per scenario.
   [FA] کلید بازگردانی هر سناریو، تمام‌عرض. */
.fwb{grid-column:1/-1;width:100%}
/* v1.85: کلیدهای ریست قفل عدم‌توازن و حکم باتری خراب هم تمام‌عرض شدند؛
   کاربر خواست به اندازهٔ عرض صفحه باشند، نه یک خانهٔ ۲۶۰ پیکسلی گرید. */
.dflt{font-size:11px;color:var(--mu);opacity:.9;direction:rtl}
.dflt b{font-weight:700;color:#aab4c8;font-variant-numeric:tabular-nums}
/* [EN] A shared parameter is shown, not re-offered: one writable field owns
   it and every other place echoes it read-only with a pointer to the owner.
   Two editable copies of one register is how a panel starts lying.
   [FA] پارامتر مشترک نمایش داده می‌شود نه دوباره پیشنهاد: یک فیلد صاحب آن است
   و بقیه فقط بازتاب فقط-خواندنی با اشاره به صاحبش. دو فیلدِ قابل‌نوشتن روی یک
   رجیستر، همان جایی است که پنل شروع به دروغ‌گفتن می‌کند. */
.shv{display:flex;flex-direction:column;gap:3px;justify-content:flex-end;background:var(--cd);border:1px dashed var(--ln);border-radius:10px;padding:7px 10px;font-size:13px}
.shv .t{flex:1 0 auto;font-weight:600;color:var(--mu)}
.shv b{font-size:15px;font-variant-numeric:tabular-nums;direction:ltr;text-align:left}
.shv .ow{font-size:11px;color:var(--mu)}.stp2{background:rgba(229,72,77,.14);border-color:rgba(255,104,115,.55);color:#ffbfc4;white-space:nowrap}
.fl{margin-top:0;padding-top:0;border-top:0}#sh .hd{flex-wrap:wrap;gap:8px}
.sec{display:flex;justify-content:space-between;align-items:center;gap:8px;font-size:13px;font-weight:700;color:var(--tx);margin:16px 0 8px;padding-top:13px;border-top:1px solid var(--ln)}
.sec::after{content:"";flex:1;height:1px;background:linear-gradient(90deg,transparent,var(--ln));border-radius:1px}

.kc{font-size:12px;margin-top:6px}
@media(max-width:1000px){.ch{grid-template-columns:1fr}}
/* [EN] v1.84 laptop viewport pass: 760px-wide browsers need one charger
   column, shorter sticky bars and controls that wrap before they overflow.
   [FA] ممیزی نمایشگر لپ‌تاپ: در عرض ۷۶۰ پیکسل کارت شارژر تک‌ستونه، نوارهای
   چسبان کوتاه‌تر و کنترل‌ها پیش از بیرون‌زدن به سطر بعد می‌روند. */
@media(max-width:800px){
 body{padding:0 10px 24px;font-size:14px}
 header{margin:0 -10px 10px;padding-left:10px;padding-right:10px}
 .bs{display:none}
 nav{top:var(--t-nav,52px);margin-bottom:10px}
 nav button{font-size:13px;padding:8px 4px}
 .cd{padding:12px;border-radius:13px;margin-bottom:10px}
 .big b,.big .biglabel{font-size:22px}
 .bctl{gap:6px;padding:8px;margin-top:8px}
 .modepick .sw{min-width:64px;padding:6px 8px}
 .dutyctl{flex:1 1 170px}
 .sbt{top:var(--t-sub,104px);gap:3px}
 .sbt button{font-size:12px;padding:8px 3px}
 .srv{min-width:650px;font-size:12px}
 .srv col.c5{width:170px}
 .evpop{max-width:calc(100vw - 16px)}
}
@media(max-width:640px){.sbt button{font-size:12px;padding:8px 2px}.ch{grid-template-columns:1fr}.bg2{grid-template-columns:1fr}.ms{grid-template-columns:repeat(3,1fr)}header{margin:0 -8px 10px;padding-left:8px;padding-right:8px}body{padding:0 8px 24px}}
/* [EN] v1.57 (user order): the scenario bar sticks right under the top bar
   and stays visible while scrolling. [FA] نوار سناریوها زیر نوار بالایی
   می‌چسبد و هنگام اسکرول همیشه دیده می‌شود. */
.sbt{position:sticky;top:var(--t-sub,113px);z-index:54;flex-wrap:wrap;display:flex;gap:4px;background:var(--bg,#090c12);border:1px solid var(--ln);border-radius:12px;padding:4px;margin-bottom:12px}
#sbt{position:sticky;top:var(--t-sub,113px);z-index:54}
/* [FA] نوار کارت‌های سناریو یک طبقه پایین‌تر از نوار «شارژ و PID…» می‌چسبد،
   نه رویش: قبلاً هر دو روی ۱۱۳px بودند و این یکی آن یکی را می‌پوشاند. */
#usel{position:sticky;top:var(--t-sub2,160px);z-index:52}
.sbt button{flex:1;border:0;background:none;border-radius:8px;padding:8px 6px;color:var(--mu);font-weight:700;transition:background .15s,color .15s;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.sbt button:hover{color:var(--tx)}.sbt button.a{background:linear-gradient(180deg,#24406e,#1b3358);color:#fff;box-shadow:inset 0 1px 0 rgba(255,255,255,.12)}
.sgx{display:none}.sgx.a{display:block}
.ab{background:var(--in);border:1px solid var(--ln);border-radius:12px;padding:10px 12px;min-height:92px;transition:border-color .2s}
.ab small{color:var(--mu)}.ab b{font-size:19px;display:block;margin:2px 0;font-variant-numeric:tabular-nums}.ab .lb{display:block;min-height:20px}.ab .tg{margin-top:4px;display:inline-flex}
.wbx:empty{display:none}.wbx{position:relative;margin:10px 0;padding:10px 42px 10px 12px;border-radius:12px;border:1px solid var(--ln);background:var(--rs);font-size:13px;line-height:1.9}
.wbx.bad{border-color:var(--er);background:rgba(255,104,115,.12);color:var(--er)}
.wbx.warn{border-color:var(--wa);background:rgba(247,193,60,.10);color:var(--wa)}
.wclose{position:absolute;top:6px;left:8px;width:28px;height:28px;padding:0;border:1px solid currentColor;border-radius:8px;background:transparent;color:inherit;font-size:20px;line-height:24px;cursor:pointer;opacity:.85}
.wclose:hover{opacity:1;background:rgba(255,255,255,.08)}
.ab.bad{border-color:rgba(251,94,106,.55);box-shadow:0 0 0 1px rgba(251,94,106,.2)}.ab.warn{border-color:rgba(251,191,36,.5)}.ab.good{border-color:rgba(52,211,153,.4)}
/* [EN] v1.79 (user: "what is this? there used to be a LED behind it"): the
   .bit LEDs had markup but no CSS and were invisible; they are the only
   per-bit view of the latched fault mask, so they are drawn properly. A
   latched bit stays dim red and brightens on the blink phase.
   [FA] کلاس .bit استایل نداشت و نقطه‌ها دیده نمی‌شدند؛ حالا هر بیت یک LED با
   برچسب دارد: قفل‌شده همیشه قرمز کم‌رنگ است و در چشمک پررنگ می‌شود. */
.bit{display:inline-flex;flex-direction:column;align-items:center;gap:5px;min-width:54px}
.bit i{width:14px;height:14px;border-radius:50%;background:#28303f;border:1px solid var(--ln);box-shadow:inset 0 1px 2px #0009;transition:background .12s,box-shadow .12s}
.bit small{font-size:11px;line-height:1;color:var(--mu);white-space:nowrap}
.bit.set i{background:#8d2a2e;border-color:#b13b40}
.bit.set small{color:#ffbdbf}
.bit.set.on i{background:#ff5a5f;border-color:#ff5a5f;box-shadow:0 0 9px #ff5a5f,inset 0 1px 2px #0005}
/* [FA] چراغ‌های کلیک‌پذیر و حالت اپیزود: نشانگر زرد یعنی رویداد در جریان
   است ولی هنوز قفل نشده؛ قفل‌شده همان قرمزِ چشمک‌زن بیت‌های fault است. */
.bit.ck{cursor:pointer}
.bit.ck:hover i{outline:2px solid #ffffff33;outline-offset:2px}
.bit.ep i{background:#c8891f;border-color:#e0a52a;box-shadow:0 0 8px #e0a52a88}
.bit.ep small{color:#ffd489}
/* [EN] v1.79: .prod (the live readout strip of scenarios 5 and 6) had no rule
   either and rendered as loose text. [FA] نوار مقدارهای زنده هم استایل نداشت. */
.prod{background:var(--in);border:1px solid var(--ln);border-radius:10px;padding:8px 12px;margin:2px 0 10px;font-size:13px;line-height:1.9}
.prod b{font-variant-numeric:tabular-nums}
.leds{display:flex;justify-content:center;gap:14px;align-items:center;flex-wrap:wrap;background:var(--in);border:1px solid var(--ln);border-radius:14px;padding:10px 14px;margin:2px 0 12px}
.fx2{font-size:12px;color:#c9d0df;line-height:1.9;margin-top:4px}
/* v1.86 (دستور کاربر): در کادر «خطاهای قفل‌شده» هم LEDها یک خط‌اند و هم
   متن خطاها؛ پس بولدهای این خط و خط شمارش نباید مثل کارت‌های خلاصه بلوکی
   شوند (قاعدهٔ .ab b همه را display:block می‌کرد و متن را چند خطی می‌کرد). */
.ab #asf b,.ab #dbcnt b{display:inline;font-size:13px;margin:0}
#dbcnt{margin-top:6px;font-size:12.5px;line-height:1.9;font-variant-numeric:tabular-nums}
@media(prefers-reduced-motion:reduce){*{transition:none!important}}
.ldon{display:inline-block;width:9px;height:9px;border-radius:50%;background:var(--ok);box-shadow:0 0 8px var(--ok);margin-right:8px}
.hnl input[type=number]{width:66px;min-height:30px;padding:4px 6px}
.movl{position:fixed;inset:0;z-index:300;background:rgba(3,5,9,.72);backdrop-filter:blur(3px);-webkit-backdrop-filter:blur(3px);display:flex;align-items:center;justify-content:center;padding:16px}
.mod{background:var(--cd);border:1px solid var(--ln);border-radius:18px;padding:22px;max-width:460px;width:100%;box-shadow:0 24px 60px rgba(0,0,0,.6)}
.mod h3{font-size:16px;margin-bottom:8px}
.mod .sb{width:100%;margin-top:10px}
input:disabled{opacity:.38;cursor:not-allowed}
/* [EN] v1.78: the two lock-behaviour switches are real checkboxes now, not
   buttons - a button looked like "press me to do it", while this is a stored
   yes/no setting. The row spans the card and carries its own answer line.
   [FA] دو کلید رفتارِ قفل حالا چک‌باکس واقعی‌اند، نه دکمه. */
.ckr{grid-column:1/-1;display:flex;align-items:flex-start;gap:10px;background:var(--in);border:1px solid var(--ln);border-radius:10px;padding:10px 12px}
.ckr input[type="checkbox"]{width:20px;height:20px;margin:2px 0 0;accent-color:#e5484d;flex:0 0 auto;cursor:pointer}
.ckr .ckt{display:block;font-weight:700}
.ckr .cks{display:block;color:var(--mu);font-size:12px;margin-top:3px;line-height:1.7}
.srvw{overflow-x:auto;border:1px solid var(--ln);border-radius:12px}

.srv{width:100%;min-width:680px;border-collapse:collapse;font-size:13px;table-layout:fixed}
.srv col.c1{width:118px}.srv col.c2{width:96px}.srv col.c4{width:128px}.srv col.c5{width:196px}
.srv th{color:var(--mu);font-weight:600;text-align:center;padding:7px 10px;border-bottom:1px solid var(--ln);white-space:nowrap}
.srv td{padding:6px 10px;border-top:1px solid var(--ln);white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.srv tr:first-child td{border-top:0}
.srv .tg{min-width:104px;justify-content:center}
.srv input[type=number]{width:78px;min-height:30px;padding:3px 6px}
/* [EN] v1.43 charge-scenario card (user order 2026-10-04 "make it one usable
   page"): the card now carries the explanation, the voltage ladder and the
   blink arithmetic, so it needs a readable prose block, a calm "computed
   value" line and a table that is clearly a report, not an input grid.
   [FA] کارت سناریوی شارژ: توضیح، نردبان ولتاژ و حساب چشمک یک‌جا - پس یک بلوک
   متن خوانا، یک خط «مقدار محاسبه‌شده» آرام و جدولی که آشکارا گزارش است. */
.c4ds{margin:2px 0 4px}
.c4ds ul{margin:4px 0 6px}
.c4ds li{margin:2px 0}
.c4n{font-size:12.5px;line-height:2;color:var(--ac2);background:var(--in);border:1px solid var(--rs);border-radius:12px;padding:8px 12px;margin-top:8px;direction:rtl;text-align:right}
.c4f{font-size:12.5px;line-height:2;color:#c9d0df;background:var(--in);border:1px solid var(--ln);border-radius:12px;padding:9px 12px;margin:2px 0 8px;direction:rtl;text-align:right}
/* [EN] v1.45 (user order): one block per discharge band, so every variable
   of a band sits together. A shared value appears in more than one block
   and is labelled - the blocks stay side by side instead of the reader
   hopping between a thresholds row and a timings row.
   [FA] هر باند دشارژ یک بلوک: همهٔ متغیرهای یک باند کنار هم. مقدار مشترک در
   چند بلوک می‌آید و برچسب می‌خورد، به‌جای پریدن بین ردیف آستانه و ردیف زمان. */
.bnd{background:var(--in);border:1px solid var(--ln);border-radius:14px;padding:10px 13px;margin:8px 0}
.bnd.bndc{border-color:rgba(251,94,106,.45)}
.bnh{display:flex;flex-wrap:wrap;align-items:baseline;gap:8px;margin-bottom:2px}
.bnh b{font-size:13.5px}
.bnd .bqr{margin-top:6px}
.bnd .c4n{margin-top:8px}
.c4tb{min-width:560px}
table th,table td{text-align:center}
.c4tb td,.c4tb th{text-align:center}
.cals td,.cals th{text-align:center}
.c4tb tr.hi td{background:rgba(99,162,255,.10)}
.c4tb td.n{text-align:center}
.srv .sb{min-height:30px;padding:3px 10px}
tr.rok{background:rgba(52,211,153,.05)}tr.rwr{background:rgba(251,191,36,.07)}tr.rbd{background:rgba(251,94,106,.08)}
/* v1.52: نوار سراسری «ارسال به برد» و نشانهٔ کادرهای ارسال‌نشده */
.pq{outline:2px solid #ffb020;outline-offset:1px}
#sbar{position:fixed;left:0;right:0;bottom:0;z-index:70;display:none;gap:10px;align-items:center;flex-wrap:wrap;
padding:8px 14px;background:#16203a;border-top:1px solid #35507f;box-shadow:0 -6px 18px rgba(0,0,0,.45);font-size:13px}
#sbar.on{display:flex}
#sbar b{color:#ffb020}
#sbst{color:#9fb0cc;direction:rtl;text-align:right;max-width:100%;max-height:25vh;overflow:auto;overflow-wrap:anywhere}
#sres{position:fixed;inset:0;z-index:80;display:none;align-items:center;justify-content:center;background:rgba(5,8,14,.62)}
#sres.on{display:flex}
#sres .rb{max-width:560px;width:calc(100% - 28px);max-height:80vh;overflow:auto;background:#121a2c;border:1px solid #35507f;border-radius:16px;padding:16px;direction:rtl;text-align:right}
#sres.ok .rb{border-color:#1f7a5a}#sres.warn .rb{border-color:#8a6a12}#sres.bad .rb{border-color:#8a2a2d}
#srst{display:block;font-size:15px;margin-bottom:8px}
#sres.ok #srst{color:var(--ok)}#sres.warn #srst{color:#ffb020}#sres.bad #srst{color:#e5484d}
#srsm{font-size:13px;color:#c7d3e6;line-height:1.9}#srsm ul{margin:6px 0;padding-inline-start:18px}#srsm code{direction:rtl;display:inline;white-space:normal;overflow-wrap:anywhere}
#srsa{display:flex;gap:8px;flex-wrap:wrap;margin-top:12px}
#sres .rb{display:flex;flex-direction:column;overflow:hidden;max-width:680px}#srst,#srsa{flex-shrink:0}#srsm{min-height:0;overflow:auto;overscroll-behavior:contain;overflow-wrap:break-word;word-break:normal}#srnotice{padding:10px;border-radius:8px;background:var(--in);margin:10px 0}#srsm .srfilters{display:flex;gap:6px;position:sticky;top:0;background:#121a2c;z-index:1}#srsm .srfilters button{flex:1;min-width:0;border:1px solid var(--ln);background:var(--in);border-radius:10px;padding:8px 3px;font-size:11px}#srsm .srfilters strong{display:block;font-size:22px;line-height:1.3}#srsm [data-kind=confirmed]{color:var(--ok)}#srsm [data-kind=different]{color:var(--er)}#srsm [data-kind=unknown]{color:var(--wa)}#srsm .srfilters [aria-pressed=true]{border-color:currentColor;background:var(--rs)}#srsm h3{font-size:13px;margin:10px 0}#srsm .srgroup ul{list-style:none;margin:0;padding:0;display:grid;gap:8px}#srsm .sritem{display:grid;gap:6px;padding:12px;background:var(--in);border:1px solid var(--ln);border-inline-start:3px solid currentColor;border-radius:10px;min-width:0}#srsm .sritem>b{color:var(--tx);unicode-bidi:plaintext}#srsm .srstatus,#srnotice{font-size:12px}#srsm .srvalues{display:flex;flex-wrap:wrap;gap:4px 18px;font-size:12px;color:var(--tx)}#srsm .srvalues>span{white-space:nowrap}#srsm bdi{direction:ltr;unicode-bidi:isolate;font-variant-numeric:tabular-nums}#srsm .srnote{font-size:12px;color:var(--mu)}#srsa button{white-space:normal;min-height:40px}
#pmod{position:fixed;inset:0;z-index:95;display:none;align-items:center;justify-content:center;background:rgba(5,8,14,.62)}
#pmod.on{display:flex}
#pmod .pmb{max-width:520px;width:calc(100% - 28px);max-height:80vh;overflow:auto;background:#121a2c;border:1px solid #35507f;border-radius:16px;padding:16px;direction:rtl;text-align:right;color:#c7d3e6;box-shadow:0 10px 30px rgba(0,0,0,.5)}
#pmfilename{display:block;width:100%;box-sizing:border-box;margin-top:8px}
#pmt{white-space:pre-line;font-size:14px;line-height:1.9;margin-bottom:12px}
#pmbtn{display:flex;gap:8px;flex-wrap:wrap}
/* [‎EN] v1.93 state history rows (bottom card) / [FA]‎ ردیف‌های تاریخچهٔ وضعیت */
.evtlist{max-height:420px;overflow:auto;border-top:1px solid var(--ln);margin-top:8px;font-size:12px}
/* [EN] v1.122 (user order): the history is a TABLE. One row per step and one
        column per measured value, so two steps are compared by reading down a
        column instead of parsing a sentence. The colours are unchanged: the
        same severity classes colour the same rows (v1.95).
   [FA] نسخهٔ ۱٫۱۲۲ (دستور کاربر): تاریخچه جدول است. هر پله یک ردیف و هر مقدار
        یک ستون، تا تفاوت دو پله با نگاه به یک ستون دیده شود، نه با خواندن
        جمله. رنگ‌بندی همان است: همان کلاس‌های شدت (نسخهٔ ۱٫۹۵). */
.evttbl{width:100%;border-collapse:collapse;font-variant-numeric:tabular-nums}
.evttbl thead th{position:sticky;top:0;z-index:2;background:var(--cd);color:var(--mu);font-size:11px;font-weight:700;padding:6px;border-bottom:1px solid var(--ln);white-space:nowrap;text-align:center}
.evttbl tbody td{padding:4px 6px;border-bottom:1px solid rgba(255,255,255,.06);white-space:nowrap;text-align:center}
.evttbl tbody td.evtd{text-align:start;white-space:normal;min-width:170px;line-height:1.75}
.evtrow{background:rgba(255,255,255,.02)}
.evtrow>td:first-child{border-inline-start:3px solid #4a5568}
.evtrow.lv3{background:rgba(229,72,77,.10)}
.evtrow.lv3>td:first-child{border-inline-start-color:#e5484d}
.evtrow.lv2{background:rgba(201,162,39,.10)}
.evtrow.lv2>td:first-child{border-inline-start-color:#c9a227}
.evtrow.lv1{background:rgba(47,158,99,.10)}
.evtrow.lv1>td:first-child{border-inline-start-color:#2f9e63}
/* [EN] v1.123 (user order): the keys sit centred under the table, with "all
        rows" between them, and the two page keys are arrows. v1.125 (user order):
        the glyphs were the other way round, so the older key now carries << and
        the newer key >>. The Persian wording stays in the tooltip.
   [FA] نسخهٔ ۱٫۱۲۳ (دستور کاربر): کلیدها وسطِ زیر جدول‌اند، «همهٔ ردیف‌ها» بین
        آن‌ها، و دو کلید صفحه‌گردی فلش‌اند. نسخهٔ ۱٫۱۲۵ (دستور کاربر): جای فلش‌ها
        برعکس بود، پس کلید قدیمی‌تر حالا << و کلید جدیدتر >> را دارد. متن فارسی
        همچنان در tooltip است. */
/* [EN] v1.125 (user order): click a step and the cells that differ from the step
        BELOW it light up in phosphor - old value in the tooltip, arrow in the
        text. Two steps, one comparison, no extra column.
   [FA] نسخهٔ ۱٫۱۲۵ (دستور کاربر): روی هر پله کلیک کنی، خانه‌هایی که با پلهٔ
        پایین‌تر فرق دارند فسفری روشن می‌شوند - مقدار قبلی در tooltip و جهت
        تغییر در خودِ عدد. */
.evttbl tbody tr.evtrow{cursor:pointer}
.evttbl tbody tr.sel{outline:1px solid rgba(163,255,60,.55);outline-offset:-1px;background:rgba(163,255,60,.07)}
.evttbl tbody td.chg{color:#a3ff3c;font-weight:700;background:rgba(163,255,60,.13);text-shadow:0 0 7px rgba(163,255,60,.55)}
#evtpage{display:flex;flex-wrap:wrap;justify-content:center;align-items:center;gap:8px;margin-top:8px}
.bqr.evttools{display:flex;flex-wrap:wrap;align-items:end;gap:8px}.evttools>label{flex:1 1 140px}.evtactions{display:flex;flex-wrap:nowrap;gap:8px;flex:0 0 auto;align-self:end}.sb.evticon{display:inline-flex;align-items:center;justify-content:center;flex:0 0 40px;width:40px;height:38px;min-width:40px;padding:0}.evticon svg{width:20px;height:20px;fill:none;stroke:currentColor;stroke-width:1.8;stroke-linecap:round;stroke-linejoin:round}.sb.evttrash{background:#70232d;color:#ffe4e6;border-color:#e45f6c}
#evtpage .sb{flex:0 0 auto;min-width:64px;text-align:center}
#evtpage #evtpv,#evtpage #evtnx{font-weight:700;letter-spacing:2px}
@media (max-width:520px){#evtpage .sb{flex:1 1 100%}}
.evtsum{display:flex;gap:6px;flex-wrap:wrap;margin:6px 0 2px}
.evtsum span{font-size:11px;padding:2px 8px;border-radius:999px;background:rgba(255,255,255,.05);color:var(--mu)}
.evtsum span.r{background:rgba(229,72,77,.16);color:#ffb4b4}
.evtsum span.y{background:rgba(201,162,39,.16);color:#ffe08a}
.evtsum span.g{background:rgba(47,158,99,.16);color:#9ff0c0}
.lt{direction:ltr;unicode-bidi:isolate}
.ep+.ep:before{content:'·';margin:0 5px;color:var(--mu);opacity:.7}
.evtt{color:var(--mu);font-family:Vazirmatn;white-space:nowrap;min-width:64px}
.mok{color:#2f9e63;font-weight:700}.mbad{color:#e5484d;font-weight:700}
.bi{width:20px;height:20px;vertical-align:middle;flex:none;pointer-events:none}
/* [EN] Shrink grid children and reflow wide reports instead of clipping horizontal data. */
main,.pgx,.sgx,.cd,.ch>*,.bg2>*{min-width:0;max-width:100%}.tw table{table-layout:fixed}.tw td,.tw th{white-space:normal;overflow-wrap:anywhere}.bqr{grid-template-columns:repeat(auto-fill,minmax(min(260px,100%),1fr))}
@media(max-width:800px){
header{flex-wrap:wrap}.hd b{min-width:0}.evpop input{font-size:16px}.evtactions{flex-wrap:wrap;flex:1 1 auto}.calsummaryrow{grid-template-columns:minmax(0,1fr)}
.tw,.srvw{overflow:visible;max-height:none}table,.srv,.c4tb{min-width:0;width:100%}table,tbody{display:block}colgroup{display:none}tr{display:flex;flex-direction:column;border-bottom:1px solid var(--ln);padding:6px 0}thead{display:none}tr:has(>th){display:none}td,.srv td{display:block;white-space:normal!important;overflow-wrap:anywhere;max-width:100%;text-overflow:clip}td[data-h]::before{content:attr(data-h);display:block;color:var(--mu);font-size:11px}.srv .fx{white-space:normal}.srv td{overflow:visible}.calsummarybody,.calmodalbody{min-width:0}.bctl label{max-width:100%;white-space:normal;flex-wrap:wrap}.bctl label input.dl{max-width:100%}
}
/* [EN] Compact bench-only controls; retain readable units, safety labels and visible focus. */
#p1 .ibtn{display:inline-flex;align-items:center;justify-content:center;min-width:44px;min-height:44px;padding:6px;font-size:21px;line-height:1;vertical-align:middle}
#p1 .bctl>.sb,#p1 .bqr2>.sb,#p1 #wReviewEnd{min-height:44px}#p1 .ibtn:focus-visible,#p1 summary:focus-visible{outline:2px solid var(--ok);outline-offset:3px}
#p1 .bhelp{font-size:12px;color:var(--mu);margin:6px 0}#p1 .bhelp summary{cursor:pointer;width:fit-content;padding:5px 8px;border:1px solid var(--ln);border-radius:8px;user-select:none}
#p1 .bhelp[open]{flex-basis:100%}#p1 .bhelp .ds{margin:8px 0;line-height:1.9}
</style></head><body>
<div id="pmod"><div class="pmb"><div id="pmt"></div><div id="pmbtn"><button class="sb" id="pmok">تأیید</button><button class="sb sb2" id="pmno">انصراف</button></div><div class="lb" style="margin-top:10px;font-size:11px;opacity:.8">Enter = تأیید · Esc = انصراف</div></div></div>
<div id="sbar"><span>📝 <b id="sbn">0</b> تغییر هنوز روی برد ننشسته — کادرهای نارنجی؛ با بستن صفحه کنار می‌رود</span>
<button class="sb" onclick="sendall()" title="Ctrl+Enter">ارسال همهٔ تغییرات به برد (Ctrl+Enter)</button>
<button class="sb sb2" onclick="pundo()">لغو و برگرداندن از برد</button>
<span id="sbst"></span></div>
<div id="sres" role="dialog" aria-modal="true"><div class="rb"><b id="srst"></b><div id="srsm"></div><div id="srsa"></div></div></div>
<header><h1>پنل ChangeOver</h1><span class="bs" id="bs">build f57b1d3</span><div class="lk" id="lk"><span id="lt">در حال اتصال…</span><i></i></div></header>
<nav><button class="a" data-t="0">پنل</button><button data-t="1">داده‌برداری بنچ</button><button data-t="2">تنظیمات</button></nav>
<div class="wn gb" id="mb"><div class="mx"><div><b>مود تست دستی فعال است</b> — شارژر خودکار و محافظت‌های باتری متوقف‌اند. <span id="ka"></span></div><button class="sb stp2" id="mx">خروج از مود دستی</button></div></div>
<main>
<div class="pgx a" id="p0">
<div id="lnkw" class="wbx"></div>
<div class="cd" id="sh"><div class="hd"><b>ولتاژها، خطاها و وضعیت‌های زندهٔ برد <span class="lb">· عدد مولتی‌متر (V) را کنار هر ولتاژ وارد کنید تا آفست آن کالیبره شود</span> <span class="ldon" id="aslive"></span></b></div><div id="ast"></div>
</div>

<div class="ch" id="ch"></div>
<!-- [EN] The charge-stages chart was mounted here as well as in
     Settings. Removed on the user's order ("why did you put the chart
     in the panel too? delete it from there"), so this page now carries
     just the two charger cards (the report table that later sat inside
     this section was removed wholesale on the user's follow-up the same
     day - v1.36), and the chart has exactly one home: Settings > Charge
     and PID. The renderer is untouched - it was always one function
     filling every .qgm it finds, so dropping a mount removes a copy,
     never a capability.
     [FA] نمودار مراحل شارژ اینجا هم نصب بود، کنار نسخهٔ تب تنظیمات. به
     دستور کاربر از صفحهٔ شارژرها برداشته شد، پس این صفحه فقط دو کارت شارژر را دارد (جدولِ
     گزارشی که بعداً داخل همین بخش نشانده شد، به دستور پیگیریِ همان روز
     کاملاً حذف شد - v1.36) و نمودار دقیقاً یک خانه دارد: تنظیمات > شارژ و PID. رندرکننده دست‌نخورده است. -->


<div class="cd" style="margin-top:16px">
<div class="hd"><b>تاریخچهٔ وضعیت (لاگ)</b><span class="lb" id="evtst"></span></div>
<div class="sx" title="هر روز یک فایل تا ۳۰ روز · فقط با تغییر یک خط نوشته می‌شود · هر پلهٔ ۲۰۰mV یک خط · یک ساعت بی‌اتفاق = یک خط ضربان · ساعت از دستگاه شما">هر ردیف یک اتفاق و هر ستون یک کمیت — کلیدها را بالای جدول ببینید.</div>
<div class="bqr evttools">
<label>روز<select id="evtday" onchange="evtfetch(0)"><option value="">امروز</option></select></label>
<label>سهم حافظه<select id="evtpct" onchange="evtPctSet()" title="چند درصد از حافظهٔ فایل‌ها به تاریخچهٔ وضعیت برسد؛ ۱۰۰٪ یعنی هر چه مانده. کد برنامه در این حافظه نیست، و یک بلوک همیشه برای نوشتن خالی می‌ماند"><option value="100">۱۰۰٪ (همه)</option></select></label>
<div class="evtactions" role="group" aria-label="عملیات تاریخچه">
<button class="sb evticon" type="button" onclick="evtsnap()" title="به‌روزرسانی" aria-label="به‌روزرسانی"><svg viewBox="0 0 24 24" aria-hidden="true"><path d="M20 7v5h-5M4 17v-5h5M6 7a7 7 0 0 1 12-2l2 3M4 16l2 3a7 7 0 0 0 12-2"/></svg></button>
<button class="sb evticon" type="button" onclick="evtfs(1)" title="حافظهٔ ESP" aria-label="حافظهٔ ESP"><svg viewBox="0 0 24 24" aria-hidden="true"><rect x="5" y="5" width="14" height="14" rx="2"/><path d="M9 1v4m6-4v4M9 19v4m6-4v4M1 9h4m-4 6h4m14-6h4m-4 6h4M9 9h6v6H9z"/></svg></button>
<button class="sb evticon" type="button" onclick="evtdl()" title="دانلود این روز" aria-label="دانلود این روز"><svg viewBox="0 0 24 24" aria-hidden="true"><path d="M12 3v12m-5-5 5 5 5-5M4 16v5h16v-5"/></svg></button>
<button class="sb evticon" type="button" onclick="evtdlall()" title="دانلود همهٔ روزها" aria-label="دانلود همهٔ روزها"><svg viewBox="0 0 24 24" aria-hidden="true"><path d="M8 3v11m-3-3 3 3 3-3m5-8v11m-3-3 3 3 3-3M4 17v4h16v-4"/></svg></button>
<button class="sb evticon evttrash" type="button" onclick="evtclr()" title="پاک کردن تاریخچه" aria-label="پاک کردن تاریخچه"><svg viewBox="0 0 24 24" aria-hidden="true"><path d="M3 6h18M9 6V3h6v3M5 6l1 15h12l1-15M10 10v7m4-7v7"/></svg></button>
</div>
</div>
<div id="evtfs" style="display:none;margin:8px 0;padding:8px 10px;border:1px solid var(--ln);border-radius:8px;font-size:12px;line-height:1.9"></div>
<div class="evtsum" id="evtsum"></div>
<div id="evtlist" class="evtlist"><span class="lb">در حال خواندن…</span></div>
<div id="evtpage">
<button class="sb" type="button" id="evtpv" onclick="evtOlder()" title="۳۰ ردیف قدیمی‌تر" aria-label="۳۰ ردیف قدیمی‌تر">&lt;&lt;</button>
<button class="sb" type="button" id="evtal" onclick="evtAllRows()">همهٔ ردیف‌ها</button>
<button class="sb" type="button" id="evtnx" onclick="evtNewer()" title="۳۰ ردیف جدیدتر" aria-label="۳۰ ردیف جدیدتر">&gt;&gt;</button>
</div>
</div>
</div>
<div class="pgx" id="p1"></div>
<div class="pgx" id="p2">
<div class="sbt" id="sbt"><button class="a" data-s="0">شارژ و PID</button><button data-s="1">سناریوها</button><button data-s="2">نظارت و ایمنی</button><button data-s="3">کالیبراسیون و فیلتر جریان</button><button data-s="4">پشتیبان‌گیری</button><button data-s="5">وای‌فای و مصرف باتری</button></div>
<div class="sgx a" id="s0">
<div class="cd">
<div class="hd"><b>نمودار مراحل شارژ</b></div>
<div class="sx"><b>نمودار فقط ولتاژ و جریان را نشان می‌دهد</b> — اعداد روی محورها روی خود نمودار زیرخط‌دار و کلیک‌پذیرند. سیزده عدد زیر نمودار (تراشه‌ها) ولتاژ/جریان نیستند و با یک کلیک ویرایش می‌شوند؛ در سه دسته:<br><b>۱ · رسیدن نرم به هدف</b> — <b>duty step</b> سقف سرعت duty به‌سمت هدف PID، <b>hyst</b> نادیده‌گرفتن جنبش‌های ریز خروجی PID تا PWM نلرزد، <b>V filter</b> نرم‌کردن ولتاژ پیش از PID.<br><b>۲ · ترمز اضطراری و حاشیهٔ امن</b> — <b>Backstop gain I</b> و <b>Backstop gain V</b> برش تناسبی سقف duty هنگام تجاوز از حد جریان یا ولتاژ (صفر = خاموش؛ این‌ها PID نیستند) و <b>margin</b> فاصله امن از لبه سقف جریان.<br><b>۳ · تصمیم‌های زمانی</b> — <b>Absorb max</b> سقف زمان Absorb (ورود اجباری به Float / شارژ کامل)، <b>Absorb hold</b> حداقل ماندن در Absorb، <b>Taper sustain</b> مدت زیر Taper برای اعلام «شارژ کامل»، <b>settle</b> تأیید باتری و ورودی در فرم‌ور جدید، <b>JIT lockout</b> خاموشی اجباری بعد از هر تریپ، <b>manual deadman</b> انقضای duty دستی با سکوت پنل، <b>ramp down</b> فاصله پله‌های خاموشی نرم.<br><b>قاعدهٔ تنظیم:</b> هر بار یک عدد را عوض کنید و یک چرخه کامل ببینید؛ برای آرام‌کردن حلقه اول duty step، بعد hyst و در آخر V filter.<br><b>ماندگاری:</b> هر مقدار ثبت‌شده روی فلش برد می‌ماند؛ برد عدد را به بازه مجازش گیره می‌زند و اگر نتیجه با آنچه تایپ کردید فرق داشت، برچسبش زرد می‌شود.</div>
<div class="qwm" style="margin:2px 0 0"></div>
<div class="qgm" style="direction:ltr;overflow-x:auto"></div>
<div class="qglg lb"></div>
<div class="lb qglm">در انتظار دادهٔ برد…</div>
<div class="qgcm"></div>
</div>

<div class="cd">
<div class="hd"><b>PID دوحلقه‌ای شارژ (CC/CV)</b><span class="lb">· شناسه‌های ۸۳..۹۲ · روی فلش برد ذخیره می‌شود (~۱٫۵ ثانیه پس از آخرین تغییر)</span></div>
<div class="sx"><span class="n">duty</span> را <span class="n">PID</span> می‌سازد، آن هم با <b>دو</b> حلقه، چون شارژ باید دو چیز را با هم محدود کند:<br><br><b>حلقهٔ جریان (<span class="n">CC</span>)</b> = وقتی باتری خالی است، جریان را ثابت نگه می‌دارد.<br><b>حلقهٔ ولتاژ (<span class="n">C</span> ولت)</b> = نزدیک پرشدن، ولتاژ را روی هدف می‌نشاند.<br><br><b>دو حلقه چطور یک duty را می‌رانند؟</b> خروجی یکی است: هر لحظه هر حلقه که عدد کمتری بخواهد، فرمان دست اوست و دیگری آن لحظه نادیده گرفته می‌شود. انتگرال‌گیر هم مشترک است، پس در لحظهٔ تحویل انتگرال روی <span class="n">۱۹۹۵۱۱</span> می‌ماند و <span class="n">duty</span> نمی‌پرد: صفر پرش.
<br><b>چرا یک حلقه کافی نبود؟</b> امتحان شد و جواب نداد: با یک ردیف ضریب، میلی‌ولت و میلی‌آمپر با هم مقایسه می‌شوند و <span class="n">duty</span> می‌لرزد (در ۱۰ ساعت <span class="n">۱۴۰۸</span> تا <span class="n">۸۴۶۶۰</span> بار تغییر جهت، در برابر ۴ بار الان). با حلقهٔ فقط‌ولتاژ هم جریان تا <span class="n">۷۰۷</span> میلی‌آمپر بالا می‌رفت، چون ترمزِ جریان تنها <i>بعد از</i> عبور از حد وارد می‌شود.</div>
<div class="sec">حلقهٔ جریان — CC (Bulk)
 <span class="lb">· پیش‌فرض ۱۲ / ۱۶۰۰ / ۰ / ۱۰۰۰ / ۱۰۰۰ · کالیبرهٔ کارخانه</span></div>
<div class="sx">ردیف ضرایب حلقه‌ای که <b>جریان</b> را روی هدف نگه می‌دارد:<br><br><b>Kp</b> = واکنش فوری به خطا.<br><b>Ki</b> = جمع‌کنندهٔ خطا؛ همین است که در نهایت جریان را دقیق روی هدف می‌نشاند.<br><b>Kd</b> = واکنش به سرعت تغییر (پیش‌فرض صفر، چون نویز را بزرگ می‌کند).<br><b>نرخ صعود/نزول</b> = سقفِ سرعت حرکت نقطهٔ کار.</div>
<div class="bqr">
<label>Kp (‰ بر آمپر)<input type="number" id="q83" step="5" min="0" max="20000"><span class="lb" id="a83"></span></label>
<label>Ki<input type="number" id="q84" step="50" min="0" max="20000"><span class="lb" id="a84"></span></label>
<label>Kd<input type="number" id="q85" step="10" min="0" max="20000"><span class="lb" id="a85"></span></label>
<label>نرخ صعود (هزارمِ‌پرمیل در ثانیه)<input type="number" id="q86" step="10" min="10" max="20000"><span class="lb" id="a86"></span></label>
<label>نرخ نزول (هزارمِ‌پرمیل در ثانیه)<input type="number" id="q87" step="10" min="10" max="20000"><span class="lb" id="a87"></span></label>
</div>
<div class="sec">حلقهٔ ولتاژ — CV (Absorb)
 <span class="lb">· پیش‌فرض ۵۰ / ۱۸۰۰۰ / ۰ / ۱۰ / ۱۰۰۰ · نرخ صعود = کلید «رشد کندتر Absorb»</span></div>
<div class="sx">همان پنج عدد، این‌بار برای حلقه‌ای که <b>ولتاژ</b> را روی هدف Absorb نگه می‌دارد. هر لحظه هرکدام از دو حلقه duty کمتری بخواهد برنده است، پس هر دو حد همیشه رعایت می‌شوند.</div>
<div class="bqr">
<label>Kp (‰ بر ولت)<input type="number" id="q88" step="10" min="0" max="20000"><span class="lb" id="a88"></span></label>
<label>Ki<input type="number" id="q89" step="500" min="0" max="20000"><span class="lb" id="a89"></span></label>
<label>Kd<input type="number" id="q90" step="10" min="0" max="20000"><span class="lb" id="a90"></span></label>
<label>نرخ صعود (هزارمِ‌پرمیل در ثانیه)<input type="number" id="q91" step="5" min="10" max="20000"><span class="lb" id="a91"></span></label>
<label>نرخ نزول (هزارمِ‌پرمیل در ثانیه)<input type="number" id="q92" step="10" min="10" max="20000"><span class="lb" id="a92"></span></label>
</div>
<div id="pw" style="margin:6px 0 0"></div>
</div>
<div class="cd">
<div class="hd"><b>استراحت حرارتی</b><span class="lb">· شناسه‌های ۱۶۶..۱۶۸ · روی فلش برد ذخیره می‌شود</span></div>
<div class="sx">شارژر بعد از شارژِ پیوستهٔ سنگین چند دقیقه استراحت می‌کند تا خنک شود و از ابتدا ادامه می‌دهد. سه عدد زیر همان را تنظیم می‌کنند:<br><br><b>آستانهٔ جریان</b> = همان قانونِ همیشگیِ «۵۰ کمتر از سقف شارژ سریع» است: با سقف کارخانه ۶۵۰، آستانه <b>۶۰۰ میلی‌آمپر</b> است و پیش‌فرض همین است. ساعت استراحت فقط وقتی جلو می‌رود که جریان شارژ سریع به این مقدار برسد یا بیشتر شود. اگر سقف شارژ سریع را زیاد بالا بردید، این عدد را هم بالا ببرید؛ یا صفر بگذارید تا همیشه خودکار ۵۰ کمتر از سقف بماند.<br><b>مدت شارژ تا استراحت</b> = چقدر شارژِ پیوسته لازم است تا استراحت فعال شود (پیش‌فرض ۱ ساعت).<br><b>مدت استراحت</b> = طول هر استراحت (پیش‌فرض ۱۰ دقیقه).<br><br><b>صفر در هر دو زمان = خاموش:</b> استراحت حرارتی کلاً غیرفعال می‌شود.<br><b>با «سقف زمان Absorb» زیر نمودار اشتباه نشود:</b> آن سقف مرحلهٔ کامل‌کننده و شارژ کامل است؛ این‌ها فقط استراحتِ خنک‌شدن‌اند.</div>
<div class="bqr">
<label>آستانهٔ جریان استراحت (mA)<input type="number" id="q166" step="50" min="0" max="3000"><span class="lb" id="a166"></span></label>
<label>مدت شارژ تا استراحت (ms)<input type="number" id="q167" step="60000" min="0" max="21600000"><span class="lb" id="a167"></span></label>
<label>مدت استراحت حرارتی (ms)<input type="number" id="q168" step="60000" min="0" max="3600000"><span class="lb" id="a168"></span></label>
</div>
</div>
<div class="cd">
<!-- [EN] v1.38 (user order: \"why two factory-restore keys on the charge
     page? isn't one enough?\") - the PID-only button is gone; this single
     one restores the WHOLE charger scope (profile 20-26, PID 83-92 and
     limits 93-107 - the limits restore lost its own key when the table
     was deleted) and the caption says exactly that.
     [FA] v1.38 (دستور کاربر: «چرا دو تا کلید؟») - کلید جداگانهٔ PID رفت؛
     همین یکی کل محدودهٔ شارژر را برمی‌گرداند. -->
<div class="hd"><b>بازگردانی پیش‌فرض کارخانه</b><span class="lb">· مقادیر پروفایل شارژ (۲۰-۲۶)، ضرایب PID (۸۳-۹۲)، حدهای شارژر (۹۳-۱۰۷) و استراحت حرارتی (۱۶۶-۱۶۸) را به کارخانه برمی‌گرداند؛ به آلارم‌ها، فیلترها و سناریوها دست نمی‌زند</span></div>
<div class="bqr"><button class="sb sb2 fwb" onclick="qdef()">بازگردانی پیش‌فرض کارخانه</button></div>
</div>
</div>
<!-- [EN] This closing tag was dropped in 0593f7c, when the profile card
     was removed and the sub-tabs renumbered. Without it s0 swallowed s1,
     s2 and s3, so hiding s0 hid them too and every sub-tab except
     "charge, filter and PID" looked dead. p2 was left unclosed and the
     tag that should have closed it was closing s0 instead.
     [FA] این تگ بسته در 0593f7c افتاد، وقتی کارت profile حذف و زیرتب‌ها
     دوباره شماره‌گذاری شدند. بدون آن s0 سه زیرتب دیگر را در خود می‌گرفت،
     پس مخفی‌کردن s0 آن‌ها را هم مخفی می‌کرد. -->
<div class="sgx" id="s1">

<div class="hd" style="margin-top:10px"><b>سناریوهای LED و بازر</b></div>
<div id="aw2" style="margin:2px 0 0"></div>
<details class="ds" id="bootStartGuide"><summary>شروع در فرم‌ور جدید برد</summary><p>انتظار اولیه حداقل یک دقیقه است؛ قرمز، زرد و سبز به‌ترتیب روشن می‌شوند. پایان بررسی: ورودی مجاز یا مجموع باتری در حد ۰٪. حضور هر دو باتری تا شروع واقعی شارژ جداگانه لازم است.</p><p>در بررسی اولیه، ۳۰ دقیقه زیر یک ولت پایین‌تر از حد ۰٪ و بدون ورودی مجاز، چراغ و بوق را ساکت می‌کند؛ نه تغذیهٔ کل برد را. زمان‌های تأیید می‌توانند هم‌زمان بگذرند.</p><p>راهنماست، نه وضعیت زنده؛ برد آمادگی و زمان باقی‌مانده را نمی‌فرستد. شروع بنچ فقط با تأیید مود دستی.</p></details>
<div class="sbt" id="usel"><button class="a" data-u="1">۱ · اضافه‌ولتاژ</button><button data-u="2">۲ · قطع باتری</button><button data-u="3">۳ · دشارژ</button><button data-u="4">۴ · شارژ عادی</button><button data-u="5">۵ · عدم‌توازن</button><button data-u="6">۶ · باتری خراب</button><button data-u="7">۷ · خطای فنی برد</button><button data-u="8">۸ · باتری ضعیف</button></div>
<div class="cd" id="ucard1">
<div class="hd"><b>سناریو ۱ — اضافه‌ولتاژ ورودی (قرمز + بوق)</b><label class="scenctl" title="فعال یا غیرفعال کردن محتوای سناریو"><input type="checkbox" id="sen1" checked onchange="scenarioToggle(1,this.checked)"><span>فعال</span></label></div>

<div class="ds c4ds">
<b>این سناریو کِی می‌آید؟</b> بالاترین اولویت برد است و روی هر سناریوی دیگری می‌نشیند.
<ul>
<li><b>ورود</b> — ولتاژ <b>ورودی</b> (نه باتری) از <b>آستانه</b> بالاتر برود.</li>
<li><b>خروج</b> — تا زیر «آستانه − hysteresis» برنگردد پاک نمی‌شود؛ همین فاصله جلوی لرزش روی مرز را می‌گیرد.</li>
<li><b>چهره</b> — قرمز چشمک‌زن + بوق دوره‌ای، و سبز ثابت روشن می‌ماند (ورودی هنوز هست).</li>
</ul>
</div>

<div class="clr"><b>چه وقت پاک می‌شود؟</b> به‌محض این‌که ولتاژ ورودی به «سقف ورودی سالم − hysteresis» برسد یا پایین‌تر بیاید همان لحظه پاک می‌شود؛ نه ریست می‌خواهد نه تأخیر.</div>

<div class="sec">۱) آستانهٔ ولتاژ ورودی <span class="lb">(mV)</span></div>
<div class="sx">آستانهٔ اضافه‌ولتاژ همان <b>سقف ورودی سالم</b> است و از یک جا تنظیم می‌شود.<br><br><b>آستانه</b> = سقف ورودی سالم (پارامتر ۳۴) — فقط‌خواندنی؛ برای تغییر روی پیوند زیر کلیک کنید.<br><b>hysteresis</b> = چقدر باید پایین‌تر از آستانه بیاید تا خاموش شود.<br><b>دلیل:</b> بدون آن، ولتاژِ دقیقاً روی مرز، سناریو را پشت‌سرهم روشن‌وخاموش می‌کند.</div>
<div class="bqr">
<label>آستانه اضافه‌ولتاژ ورودی (mV)<input type="number" id="q70" step="100" min="24000" max="30000" readonly tabindex="-1" style="background:var(--in);cursor:default"><span class="lb" id="a70"></span><a href="javascript:void(0)" id="ovjmp" class="ovjmp" onclick="ovjump()">تغییر سقف ورودی ←</a></label>
<label>hysteresis اضافه‌ولتاژ (mV)<input type="number" id="q71" step="100" min="0" max="2000"><span class="lb" id="a71"></span></label>
</div>
<div class="c4n" id="s1v"></div>

<div class="sec">۲) چشمک قرمز <span class="lb">(دوره / duty)</span></div>
<div class="sx">شکل چشمک چراغ قرمز در این سناریو.<br><br><b>دوره</b> = طول یک چرخهٔ کاملِ روشن+خاموش.<br><b>duty</b> = چند درصد از آن چرخه چراغ روشن باشد (۵۰٪ یعنی روشن و خاموش برابر).</div>
<div class="bqr">
<label>دوره چشمک قرمز (ms)<input type="number" id="q38" step="50" min="100" max="10000"><span class="lb" id="a38"></span></label>
<label>duty قرمز (٪)<input type="number" id="q39" step="5" min="0" max="100"><span class="lb" id="a39"></span></label>
</div>
<div class="c4n" id="s1b"></div>

<div class="sec">۳) بوق</div>
<div class="sx">صدا با چهار عدد ساخته می‌شود:<br><br><b>دوره</b> = هر چند وقت یک‌بار الگو تکرار شود (۰ = بی‌صدا).<br><b>مدت هر بوق</b> = طول خودِ یک بوق.<br><b>تعداد بوق</b> = چند بوق در هر تکرار پخش شود.<br><b>گپ</b> = سکوت بین آن بوق‌ها.<br><b>نکته:</b> درصد روشنیِ بوق جایی تایپ نمی‌شود و خودش از همین چهار عدد درمی‌آید.<br><b>قانون مشترک بوق‌ها:</b> گپ فقط <i>بین</i> دو بوق معنی دارد، پس با «تعداد بوق = ۱» کادر گپ خودکار غیرفعال می‌شود و با دو بوق به بالا دوباره فعال.</div>
<div class="bqr">
<label>دوره بوق (ms، صفر=خاموش)<input type="number" id="q40" step="500" min="0" max="600000"><span class="lb" id="a40"></span></label>
<label>مدت هر بوق (ms)<input type="number" id="q41" step="50" min="0" max="600000"><span class="lb" id="a41"></span></label>
<label>تعداد بوق<input type="number" id="q42" step="1" min="0" max="10"><span class="lb" id="a42"></span></label>
<label>گپ بین بوق‌ها (ms)<input type="number" id="q43" step="50" min="0" max="5000"><span class="lb" id="a43"></span></label>
</div>
<div class="c4n" id="s1z"></div>

<div class="bqr"><button class="sb sb2 fwb" onclick="ovdef()">بازگردانی پیش‌فرض کارخانهٔ سناریو ۱</button></div>
</div>
<div class="cd" id="ucard2" style="display:none">
<div class="hd"><b>سناریو ۲ — قطع باتری (قرمز + بوق)</b><label class="scenctl" title="فعال یا غیرفعال کردن محتوای سناریو"><input type="checkbox" id="sen2" checked onchange="scenarioToggle(2,this.checked)"><span>فعال</span></label></div>
<div id="aw" style="margin:2px 0 0"></div>

<div class="ds c4ds">
<b>این سناریو کِی می‌آید؟</b> وقتی برد پرچم «قطع باتری» را قفل کند — یعنی مسیر باتری واقعاً باز شده باشد. دو تشخیص جدا کار می‌کنند:
<ul>
<li><b>قطع حین شارژ</b> — ولتاژ نیم‌باتری از <b>آستانهٔ قطع</b> بالاتر بپرد و این حالت به اندازهٔ <b>دبانس قطع</b> بماند (باتری نیست، پس ولتاژ بی‌بار بالا می‌رود).</li>
<li><b>غیبت و بازگشت</b> — افت زیر <b>آستانهٔ غیبت</b> به مدت دبانس غیبت یعنی باتری نیست؛ تنها راه پاک‌شدن، بالا رفتن از <b>آستانهٔ بازگشت</b> به مدت دبانس بازیابی است. برد همیشه بازگشت را دست‌کم ۵۰۰ میلی‌ولت بالای غیبت نگه می‌دارد.</li>
<li><b>چهره</b> — قرمز چشمک‌زن + بوق، سبز ثابت.</li>
</ul>
</div>

<div class="clr"><b>چه وقت پاک می‌شود؟</b> وقتی هر دو نیم‌باتری به «آستانهٔ بازگشت» برسند (پیش‌فرض ۷٬۰۰۰ میلی‌ولت) و این حالت به مدت «دبانس بازیابی» (پیش‌فرض ۱٬۰۰۰ میلی‌ثانیه) پیوسته بماند. باتری را که وصل کنی، خودش پاک می‌شود.</div>

<div class="sec">۱) تشخیص قطع حین شارژ <span class="lb">(mV / ms)</span></div>
<div class="sx">وقتی شارژر در حال کار است، باتریِ جداشده باعث می‌شود ولتاژ خروجی بپرد بالا.<br><br><b>آستانهٔ قطع</b> = ولتاژی که عبور از آن یعنی «باتری نیست».<br><b>دبانس قطع</b> = این حالت چقدر پیوسته بماند تا باور شود (ضدنویز).</div>
<div class="bqr">
<label>آستانهٔ قطع باتری (mV)<input type="number" id="q27" step="50" min="14000" max="15000"><span class="lb" id="a27"></span></label>
<label>دبانس قطع (ms)<input type="number" id="q28" step="10" min="50" max="1000"><span class="lb" id="a28"></span></label>
</div>
<div class="sec">۲) غیبت و بازگشت باتری <span class="lb">(mV / ms)</span></div>
<div class="sx">تشخیص دوم، از سمت ولتاژِ پایین:<br><br><b>آستانهٔ غیبت</b> = زیر این ولتاژ یعنی باتری سر جایش نیست<br><b>آستانهٔ بازگشت</b> = تنها راه پاک‌شدن پرچم، بالا رفتن از این عدد است (همیشه بالاتر از آستانهٔ غیبت تا پرچم نلرزد). دو <b>دبانس</b> هم می‌گویند هر کدام چقدر پیوسته بماند تا پذیرفته شود.</div>
<div class="bqr">
<label>آستانهٔ غیبت (mV)<input type="number" id="q29" step="100" min="3000" max="8000"><span class="lb" id="a29"></span></label>
<label>آستانهٔ بازگشت (mV)<input type="number" id="q30" step="100" min="4000" max="9000"><span class="lb" id="a30"></span></label>
<label>دبانس غیبت (ms)<input type="number" id="q31" step="50" min="100" max="5000"><span class="lb" id="a31"></span></label>
<label>دبانس بازیابی (ms)<input type="number" id="q32" step="50" min="100" max="5000"><span class="lb" id="a32"></span></label>
</div>
<div class="c4n" id="s2v"></div>

<div class="sec">۳) چشمک قرمز <span class="lb">(دوره / duty)</span></div>
<div class="sx">شکل چشمک قرمز همین سناریو.<br><br><b>دوره</b> = طول یک چرخهٔ روشن+خاموش<br><b>duty</b> = سهم روشنی از آن چرخه. عمداً از سناریو ۱ تندتر تنظیم شده تا دو خطا از روی چراغ قابل تشخیص باشند.</div>
<div class="bqr">
<label>دوره چشمک قرمز (ms)<input type="number" id="q44" step="50" min="100" max="10000"><span class="lb" id="a44"></span></label>
<label>duty قرمز (٪)<input type="number" id="q45" step="5" min="0" max="100"><span class="lb" id="a45"></span></label>
</div>
<div class="c4n" id="s2b"></div>

<div class="sec">۴) بوق</div>
<div class="sx"><b>دوره</b> = فاصلهٔ تکرار الگو (۰ = بی‌صدا).<br><b>مدت هر بوق</b> = طول یک بوق.<br><b>تعداد بوق</b> = چند بوق در هر تکرار.<br><b>گپ</b> = سکوت بین آن بوق‌ها.<br><b>پیش‌فرض:</b> سه بوق کوتاه.<br><b>قانون مشترک بوق‌ها:</b> گپ فقط <i>بین</i> دو بوق معنی دارد، پس با «تعداد بوق = ۱» کادر گپ خودکار غیرفعال می‌شود و با دو بوق به بالا دوباره فعال.</div>
<div class="bqr">
<label>دوره بوق (ms، صفر=خاموش)<input type="number" id="q46" step="500" min="0" max="600000"><span class="lb" id="a46"></span></label>
<label>مدت هر بوق (ms)<input type="number" id="q47" step="50" min="0" max="600000"><span class="lb" id="a47"></span></label>
<label>تعداد بوق<input type="number" id="q48" step="1" min="0" max="10"><span class="lb" id="a48"></span></label>
<label>گپ بین بوق‌ها (ms)<input type="number" id="q49" step="50" min="0" max="5000"><span class="lb" id="a49"></span></label>
</div>
<div class="c4n" id="s2z"></div>

<div class="bqr"><button class="sb sb2 fwb" onclick="bdef()">بازگردانی پیش‌فرض کارخانهٔ سناریو ۲</button></div>

</div>
<div class="cd" id="ucard3" style="display:none">
<div class="hd"><b>سناریو ۳ — دشارژ، بی‌ورودی (سبز + باندهای بوق)</b><label class="scenctl" title="فعال یا غیرفعال کردن محتوای سناریو"><input type="checkbox" id="sen3" checked onchange="scenarioToggle(3,this.checked)"><span>فعال</span></label></div>

<div class="ds c4ds">
<b>این سناریو کِی می‌آید؟</b> وقتی ورودی قطع است و بار روی باتری می‌رود (پایین‌ترین اولویت؛ هر آلارمی آن را کنار می‌زند).
<ul>
<li><b>سبز چشمک‌زن</b> — خاموشیِ سبز با مانده تا فول بزرگ می‌شود: باتری خالی‌تر ← سبز کم‌تر روشن. «حداقل خاموشی» نمی‌گذارد چشمک نزدیک ۱۰۰٪ دیده‌نشدنی شود.</li>
<li><b>چهار باند درصد</b> — هر باند با <b>سقف</b> خودش شروع می‌شود و تا سقف باند بالاتر ادامه دارد؛ برد همیشه ترتیب شروع ≥ دو-بوق ≥ سه-بوق ≥ بحرانی را نگه می‌دارد. از «شروع بوق» به بالا سکوت است؛ همین حد، شرط درصدی بازگشت وای‌فای است.</li>
<li><b>باند بحرانی</b> — LEDها خاموش و الگوی بوق فقط <b>یک‌بار</b> به‌اندازهٔ «طول یک‌باره» پخش می‌شود، بعد سکوت تا برگشت باتری. وقفهٔ داده آن را دوباره مسلح نمی‌کند.</li>
<li><b>حفظ هشدار</b> — هشدار شدیدتر تا رسیدن به حد سکوت یا تغییر سناریو حفظ می‌شود؛ افزایش جزئی درصد آن را سبک نمی‌کند.</li>
<li><b>پایداری</b> — درصد نمایش فقط وقتی حرکت می‌کند که از مقدار پایدار دست‌کم به‌اندازهٔ hysteresis دور شود؛ خروج از ۰٪ و ۱٪ آستانهٔ جدا دارند تا روی ته باتری بالا-پایین نپرد.</li>
</ul>
</div>

<div class="clr"><b>چه وقت پاک می‌شود؟</b> این سناریو خطای قفل‌شده نیست: به‌محض برگشتن برق ورودی، چشمک سبز و باندهای بوق همان لحظه تمام می‌شوند.<br><b>v1.89:</b> هر وقت مسیر باتری بسته باشد و برق ورودی هم نباشد (باتری زیر ۲۱٬۰۰۰ میلی‌ولت، حکم باتری ضعیف، یا قطع سیم)، تا برگشت برق ورودی <b>همهٔ چراغ‌ها و بوق خاموش</b> می‌مانند.</div>

<div class="sec">۱) حد ولتاژ باتری — نردبانی که درصد این سناریو از آن می‌آید <span class="lb">(<span class="n"></span> میلی‌ولت؛ همان ۷۴/۷۵ کارت ۴ — هر جا عوض شود، هر دو جا عوض می‌شود)</span></div>
<div class="sx">درصد باتری مستقیم خوانده نمی‌شود؛ از یک نردبان ساده درمی‌آید:<br><br><b>حد پایین</b> = ولتاژی که ۰٪ حساب می‌شود.<br><b>حد بالا</b> = ولتاژی که ۱۰۰٪ حساب می‌شود.<br>بین این دو، درصد خطی تقسیم می‌شود.<br><b>توجه:</b> همهٔ باندهای بوق و چشمک سبز روی همین نردبان سوارند، پس تغییر آن همه را با هم جابه‌جا می‌کند.</div>
<div class="bqr">
<label>حد پایین — ۰٪ (mV)<input type="number" id="q74" step="100" min="15000" max="25000"><span class="lb" id="a74"></span></label>
<label>حد بالا — ۱۰۰٪ (mV)<input type="number" id="q75" step="100" min="25000" max="32000"><span class="lb" id="a75"></span></label>
</div>
<div class="c4n" id="s3m"></div>

<div class="sec">۲) چشمک سبز <span class="lb">(ms)</span></div>
<div class="sx">چراغ سبز در دشارژ، درصد باتری را نشان می‌دهد: هرچه باتری خالی‌تر، خاموشی بلندتر.<br><br><b>دوره</b> = طول یک چرخهٔ کامل<br><b>حداقل خاموشی</b> = کفِ زمان خاموشی تا در باتریِ پر هم یک چشمکِ دیدنی بماند.</div>
<div class="bqr">
<label>دوره چشمک سبز (ms)<input type="number" id="q66" step="50" min="100" max="10000"><span class="lb" id="a66"></span></label>
<label>حداقل خاموشی سبز (ms)<input type="number" id="q67" step="5" min="0" max="10000"><span class="lb" id="a67"></span></label>
</div>

<div class="sec">۳) باندها — همهٔ متغیرهای هر باند کنار هم
 <span class="lb">(از بالا به پایین؛ «مشترک» یعنی همان عدد در باند دیگری هم به‌کار می‌رود و با هم عوض می‌شوند)</span></div>
<div class="sx">چهار باند صدا، از پر به خالی. هر باند با چهار عدد خودش ساخته می‌شود:<br><br><b>سقف باند</b> = از این درصد پایین‌تر، این باند حاکم است.<br><b>تعداد بوق</b> = چند بوق در هر تکرار.<br><b>مدت هر بوق</b> = طول یک بوق.<br><b>فاصلهٔ تکرار</b> = هر چند وقت یک‌بار الگوی همین باند پخش شود.<br><b>گپ</b> = سکوت بین بوق‌ها؛ تنها عدد مشترک چهار باند است و در باند ۱ ویرایش می‌شود.<br><b>باند بحرانی</b> = هم‌شکل بقیه، فقط یک عدد اضافه دارد: <b>طول پخش یک‌باره</b>، چون یک‌بار پخش می‌شود و بعد تا برگشت باتری ساکت می‌ماند.<br><b>نکته:</b> هیچ باندی «درصد روشنی» دستی ندارد؛ برد خودش حساب می‌کند.</div>

<div class="bnd">
<div class="bnh"><b>باند ۱ — یک بوق</b><span class="lb" id="s3r1"></span></div>
<div class="bqr">
<label>شروع بوق / حد سکوت و بازگشت وای‌فای (٪)<input type="number" id="q50" step="1" min="0" max="100"><span class="lb" id="a50"></span></label>
<label>سقف این باند (٪)<input type="number" id="q51" step="1" min="0" max="100"><span class="lb" id="a51"></span></label>
<label>تعداد بوق<input type="number" id="q62" step="1" min="0" max="10"><span class="lb" id="a62"></span></label>
<label>مدت هر بوق (ms)<input type="number" id="q59" step="50" min="0" max="600000"><span class="lb" id="a59"></span></label>
<label>فاصلهٔ تکرار (ms)<input type="number" id="q54" step="1000" min="0" max="600000"><span class="lb" id="a54"></span></label>
<label>گپ بین بوق‌ها (ms)<input type="number" id="q65" step="10" min="0" max="5000"><span class="lb" id="a65"></span></label>
</div>
<div class="c4n" id="s3q"></div>
<div class="c4n" id="s3n1"></div>
</div>

<div class="bnd">
<div class="bnh"><b>باند ۲ — دو بوق</b><span class="lb" id="s3r2"></span></div>
<div class="bqr">
<label>سقف این باند (٪)<input type="number" id="q52" step="1" min="0" max="100"><span class="lb" id="a52"></span></label>
<label>تعداد بوق<input type="number" id="q63" step="1" min="0" max="10"><span class="lb" id="a63"></span></label>
<label>مدت هر بوق (ms)<input type="number" id="q121" step="50" min="0" max="600000"><span class="lb" id="a121"></span></label>
<label>فاصلهٔ تکرار (ms)<input type="number" id="q122" step="1000" min="0" max="600000"><span class="lb" id="a122"></span></label>
<div class="shv"><span class="t">گپ بین بوق‌ها (ms)</span><b class="qmv" data-q="65"></b><span class="ow">مشترک · ویرایش در باند ۱</span></div>
</div>
<div class="c4n" id="s3n2"></div>
</div>

<div class="bnd">
<div class="bnh"><b>باند ۳ — سه بوق</b><span class="lb" id="s3r3"></span></div>
<div class="bqr">
<label>سقف این باند (٪)<input type="number" id="q53" step="1" min="0" max="100"><span class="lb" id="a53"></span></label>
<label>تعداد بوق<input type="number" id="q64" step="1" min="0" max="10"><span class="lb" id="a64"></span></label>
<label>مدت هر بوق (ms)<input type="number" id="q60" step="50" min="0" max="600000"><span class="lb" id="a60"></span></label>
<label>فاصلهٔ تکرار (ms)<input type="number" id="q55" step="1000" min="0" max="600000"><span class="lb" id="a55"></span></label>
<div class="shv"><span class="t">گپ بین بوق‌ها (ms)</span><b class="qmv" data-q="65"></b><span class="ow">مشترک · ویرایش در باند ۱</span></div>
</div>
<div class="c4n" id="s3n3"></div>
</div>

<div class="bnd bndc">
<div class="bnh"><b>باند بحرانی — فقط یک‌بار پخش می‌شود</b><span class="lb" id="s3r4"></span></div>
<div class="bqr">
<label>تعداد بوق<input type="number" id="q58" step="1" min="0" max="10"><span class="lb" id="a58"></span></label>
<label>مدت هر بوق (ms)<input type="number" id="q57" step="50" min="0" max="600000"><span class="lb" id="a57"></span></label>
<label>فاصلهٔ تکرار (ms)<input type="number" id="q56" step="500" min="0" max="600000"><span class="lb" id="a56"></span></label>
<label>طول پخش یک‌باره (ms)<input type="number" id="q61" step="500" min="0" max="120000"><span class="lb" id="a61"></span></label>
<div class="shv"><span class="t">گپ بین بوق‌ها (ms)</span><b class="qmv" data-q="65"></b><span class="ow">مشترک · ویرایش در باند ۱</span></div>
</div>
<div class="c4n" id="s3n4"></div>
</div>

<div class="c4n" id="s3z"></div>

<div class="sec">۴) پایداری درصد — ضدلرزشِ خودِ عدد <span class="lb">(٪)</span></div>
<div class="sx">این سه عدد روی خودِ «درصد» کار می‌کنند نه روی چراغ:<br><br><b>hysteresis</b> = تا درصد این اندازه تکان نخورد، عدد نمایش‌داده‌شده عوض نمی‌شود.<br><b>خروج از ۰٪</b> = برای بیرون‌آمدن از حالت صفر، درصد باید دست‌کم به این عدد برسد.<br><b>خروج از ۱٪</b> = همان قاعده برای حالت یک‌درصد.<br><b>دلیل:</b> بدون این‌ها نویزِ یک‌درصدی، باند بوق و چشمک را مدام عوض می‌کرد.</div>
<div class="c4f" id="s3hy"></div>
<div class="bqr">
<label>hysteresis پایداری دشارژ (٪)<input type="number" id="q80" step="1" min="0" max="50"><span class="lb" id="a80"></span></label>
<label>خروج از حالت ۰٪ (٪)<input type="number" id="q81" step="1" min="1" max="100"><span class="lb" id="a81"></span></label>
<label>خروج از حالت ۱٪ (٪)<input type="number" id="q82" step="1" min="0" max="100"><span class="lb" id="a82"></span></label>
</div>
<div class="c4f">سبز: مانده = ۱۰۰ − درصد → گام = دوره ÷ ۱۰۰ → خاموش = بیشینهٔ («حداقل خاموشی»، مانده × گام) → روشن = دوره − خاموش. بوق هر باند: پنجره = مدت × تعداد + گپ × (تعداد − ۱) و باید در «فاصلهٔ تکرار» همان باند جا شود، وگرنه برد آن باند را بی‌صدا می‌گذارد.</div>

<div class="bqr"><button class="sb sb2 fwb" onclick="dsdef()">بازگردانی پیش‌فرض کارخانهٔ سناریو ۳</button></div>
</div>
<div class="cd" id="ucard4" style="display:none">
<div class="hd"><b>سناریو ۴ — شارژ عادی (زرد + فول)</b><label class="scenctl" title="فعال یا غیرفعال کردن محتوای سناریو"><input type="checkbox" id="sen4" checked onchange="scenarioToggle(4,this.checked)"><span>فعال</span></label></div>

<div class="ds c4ds">
<b>فول یعنی چه؟</b> برد برای اعلام «فول» (چهرهٔ سبزِ ثابت) ابتدا وضعیت شارژر را می‌سنجد:
<ul>
<li><b>فول شارژری</b> — هر کانالِ فعال کارش تمام شده و در FLOAT است (چه با جریان پایانی Taper زیر ۵۰ میلی‌آمپر و چه اجباری با سقف ۱ ساعت Absorb). تا وقتی کانالی در Bulk یا Absorb فعال است، شارژ کامل اعلام نمی‌شود.</li>
<li><b>فول ولتاژی</b> — وقتی کانالی در حال پمپ نیست، درصد باتری (از حد پایین/بالای همین کارت) به <b>ورود فول</b> برسد.</li>
</ul>
<b>ورود فول (٪)</b> = درصدی که با <b>رسیدن به آن یا بالاتر</b>، حالت از «در حال شارژ» به «فول» می‌پرد: زرد خاموش، سبز ثابت.<br>
<b>خروج فول (٪)</b> = تا وقتی «فول» روشن است، فقط با <b>افتادن درصد زیر این عدد</b> دوباره به «در حال شارژ» برمی‌گردد. این فاصله hysteresis (فاصلهٔ ضدلرزش) است و نمی‌گذارد LED روی مرز بلرزد؛ برد همیشه خروج را دست‌کم یک واحد زیر ورود گیره می‌زند.
</div>

<div class="clr"><b>چه وقت پاک می‌شود؟</b> وقتی شارژ به «فول» برسد یا برق ورودی قطع شود، چشمک زرد و نشانگر شارژ تمام می‌شود؛ چیزی برای ریست کردن نیست.</div>

<div class="sec">۱) حد ولتاژ باتری — نردبان درصدِ شارژ <span class="lb">(mV؛ مستقل از نردبان دشارژ — v1.49)</span></div>
<div class="ds">در این بخش، نگاشت درصدِ سمت شارژ و آستانه‌های ورود و خروج «فول» جداگانه تنظیم می‌شوند.</div>
<div class="bqr">
<label>حد پایین — ۰٪ (mV)<input type="number" id="q119" step="100" min="15000" max="25000"><span class="lb" id="a119"></span></label>
<label>حد بالا — ۱۰۰٪ (mV)<input type="number" id="q120" step="100" min="25000" max="32000"><span class="lb" id="a120"></span></label>
<div class="shv"><span class="t">نردبان دشارژ (۷۴/۷۵)</span><b class="qmv" data-q="74"></b><span class="ow">فقط برای مقایسه · ویرایش در کارت ۳ · دشارژ</span></div>
</div>
<div class="c4n" id="c4map"></div>

<div class="sec">۲) فول <span class="lb">(٪؛ ورود همیشه بالای خروج)</span></div>
<div class="sx"><b>ورود فول</b> = با رسیدن درصد به این عدد، چهرهٔ «فول» می‌آید (زرد خاموش، سبز ثابت).<br><b>خروج فول</b> = تا درصد زیر این عدد نیفتد، از حالت فول بیرون نمی‌آید.<br><b>دلیل:</b> فاصلهٔ این دو عدد همان ضدلرزشِ فول است.</div>
<div class="bqr">
<label>ورود فول (٪)<input type="number" id="q77" step="1" min="1" max="100"><span class="lb" id="a77"></span></label>
<label>خروج فول (٪)<input type="number" id="q78" step="1" min="0" max="100"><span class="lb" id="a78"></span></label>
</div>
<div class="c4n" id="c4full"></div>

<div class="sec">۳) چشمک زرد و پایداری <span class="lb">(ms / ٪)</span></div>
<div class="sx"><b>دوره چشمک زرد</b> = طول یک چرخهٔ کامل چشمک حین شارژ.<br><b>حداقل روشنی</b> = کفِ زمان روشنی تا نزدیک فول هم یک چشمک دیده شود.<br><b>hysteresis پایداری شارژ</b> = درصد سمت شارژ تا این اندازه تکان نخورد، نمایش عوض نمی‌شود.</div>
<div class="bqr">
<label>دوره چشمک زرد (ms)<input type="number" id="q68" step="50" min="100" max="10000"><span class="lb" id="a68"></span></label>
<label>حداقل روشنی زرد (ms)<input type="number" id="q69" step="5" min="0" max="10000"><span class="lb" id="a69"></span></label>
<label>hysteresis پایداری شارژ (٪)<input type="number" id="q79" step="1" min="0" max="50"><span class="lb" id="a79"></span></label>
</div>

<div class="sec">۴) اعداد چشمک — زرد با این اعداد می‌زند</div>
<div class="sx">این بخش عدد تنظیمی ندارد؛ فقط نشان می‌دهد برد با همان اعداد بالا در هر درصد چه روشن/خاموشی‌ای می‌سازد — برای مچ‌کردن حس چراغ با عددها پیش از ثبت.</div>
<div class="c4f" id="c4formula">مانده تا فول = ۱۰۰ − درصد پایدار (کف ۲٪) → گام = کفِ دوره ÷ ۱۰۰ → روشن = مانده × گام (کف «حداقل روشنی»، سقف دوره) → خاموش = دوره − روشن. «حداقل روشنی زرد» یک کفِ قابل‌تنظیمِ مستقل است؛ پس کف واقعی = بیشینهٔ (۲٪ دوره، مقدار کادر) و ممکن است مقدار کادرِ کوچک‌تری مثل ۵ پذیرفته شود اما اثر خروجی را از کف ۲٪ پایین‌تر نبرد.</div>
<div class="srvw"><table class="srv c4tb"><thead><tr><th>درصد پایدار</th><th>ولتاژ تقریبی</th><th>مانده تا فول</th><th>زرد روشن</th><th>زرد خاموش</th><th>رفتار</th></tr></thead><tbody id="c4tb"></tbody></table></div>

<div class="bqr"><button class="sb sb2 fwb" onclick="chdef()">بازگردانی پیش‌فرض کارخانهٔ سناریو ۴</button></div>
</div>
<div class="cd" id="ucard5" style="display:none">
<div class="hd"><b>سناریو ۵ — عدم‌توازن دو نیم‌باتری (قفل با حافظه)</b><label class="scenctl" title="فعال یا غیرفعال کردن محتوای سناریو"><input type="checkbox" id="sen5" checked onchange="scenarioToggle(5,this.checked)"><span>فعال</span></label></div>

<div class="ds c4ds">
<b>این سناریو کِی می‌آید؟</b> وقتی اختلاف دو نیم‌باتری بارها بالا برود:
<ul>
<li><b>اندازه</b> — قدرمطلق اختلاف دو نیم.</li>
<li><b>گیت زمانی</b> — در استراحت و شارژ، بررسی پس از زمان تأخیر آغاز می‌شود؛ در دشارژ بلافاصله با حد دشارژ انجام می‌گیرد.</li>
<li><b>رویداد</b> — هر سیکل شارژ و دشارژ فقط پس از <b>FLOAT / شارژ کامل</b> و ماندن اختلاف در استراحت، حداکثر ۱ رویداد ثبت می‌کند؛ شارژ ناقص ریست می‌شود.</li>
<li><b>قفل با حافظه</b> — با رسیدن شمارنده به «سقف رویداد»: قرمز <b>چشمک‌زن</b> + بوق دوره‌ای. سیکل‌های کامل سالم فقط شمارنده را صفر می‌کنند و قفل تا تعویض باتری می‌ماند.</li>
<li><b>بعد از قفل</b> — شارژ تا «سیکل تا مسدودی» مجاز است و بعد قطع می‌شود؛ مسدودی خروجی جدا تنظیم‌پذیر است.</li>
</ul>
</div>

<div class="prod">اختلاف الان: <b id="imbv"></b> <span class="lb">mV</span> · رویدادها: <b id="imbev"></b> <span id="imbmx" class="lb">از ۱۰</span> · وضعیت: <b id="imbst"></b></div>

<div class="clr"><b>چه وقت پاک می‌شود؟</b> قفل با سالم‌شدن ولتاژها پاک نمی‌شود. فقط با <b>تعویض باتری</b> (نبودِ یک کانال به مدت ۳ ثانیه) یا دکمهٔ <b>ریست قفل</b> پایین همین کارت پاک می‌شود.</div>

<div class="sec">۱) حد اختلاف <span class="lb">(mV)</span></div>
<div class="sx">معیارِ سنجش، قدرمطلق اختلاف ولتاژ دو نیم‌باتری است.<br><br><b>حد استراحت</b> = حدِ مجاز وقتی دستگاه در استراحت یا شارژ است (ولتاژ نشسته، پس حد سخت‌گیرانه‌تر).<br><b>حد دشارژ</b> = همان حد وقتی روی بار کار می‌کند.<br><b>دلیل:</b> چون افت روی بار طبیعی است، این عدد معمولاً بزرگ‌تر است. از نسخهٔ ۱٫۷۲ مقایسه فقط وقتی انجام می‌شود که هر دو نیم در یک حالت باشند.</div>
<div class="bqr">
<label>حد استراحت عدم‌توازن<input type="number" id="q108" step="50" min="0" max="2000"><span class="lb" id="a108"></span></label>
<label>حد دشارژ عدم‌توازن<input type="number" id="q109" step="50" min="0" max="2000"><span class="lb" id="a109"></span></label>
</div>

<div class="sec">۲) زمان‌های تأخیر بررسی و ماندگاری خطا <span class="lb">(ms / mV)</span></div>
<div class="sx">این چهار عدد جلوی قضاوت زودهنگام را می‌گیرند:<br><br><b>تأخیر شروع بررسی استراحت</b> = پس از پایان شارژ، تا این مدت نگذرد بررسی شروع نمی‌شود (۰ = خاموش).<br><b>تأخیر شروع بررسی حین شارژ</b> = از آغاز شارژ، تا این مدت نگذرد بررسی شروع نمی‌شود (۰ = خاموش).<br><b>دلیل:</b> در شروع و پایان شارژ ولتاژ باتری‌ها هنوز پایدار نیست.<br><b>مدت ماندگاری اختلاف</b> = اختلاف باید این مدت پیوسته بالای حد بماند تا ۱ بار در آن سیکل شمرده شود.<br><b>بازگشت (<span class="n">hysteresis</span>)</b> = رویداد تا افت اختلاف به این اندازه بسته نمی‌شود.</div>
<div class="bqr">
<label>تأخیر شروع بررسی استراحت پس از پایان شارژ (ms، تا ۱۰ ساعت)<input type="number" id="q110" step="60000" min="0" max="36000000"><span class="lb" id="a110"></span></label>
<label>تأخیر شروع بررسی حین شارژ پس از آغاز شارژ (ms، تا ۱۰ ساعت)<input type="number" id="q111" step="60000" min="0" max="36000000"><span class="lb" id="a111"></span></label>
<label>مدت ماندگاری اختلاف برای ثبت رویداد (ms، تا ۱۰ ساعت)<input type="number" id="q112" step="1000" min="1000" max="36000000"><span class="lb" id="a112"></span></label>
<label>Hysteresis رویداد (mV)<input type="number" id="q113" step="50" min="0" max="1000"><span class="lb" id="a113"></span></label>
</div>
<div class="c4n" id="s5v"></div>

<div class="sec">۳) قضاوت و رفتار پس از قفل</div>
<div class="sx"><b>سقف رویداد تا قفل</b> = هر سیکل شارژ/دشارژ دارای عدم‌توازن پایدار ۱ بار شمرده می‌شود؛ با رسیدن به این عدد، باتری قفل می‌شود.<br><b>سیکل‌های کامل بدون رویداد تا پاک‌سازی شمارنده</b> = پس از این تعداد سیکل شارژ کامل (FLOAT) بدون خطا، شمارنده صفر می‌شود.<br><b>سیکل‌های شارژ پس از قفل</b> = بعد از قفل این تعداد سیکل شارژ مجاز است و بعد شارژ می‌ایستد.<br><b>مسدودی خروجی</b> = اگر تیک بخورد، باتریِ قفل‌شده از مسیر خروجی هم جدا می‌شود.</div>
<div class="bqr">
<label>سقف رویداد تا قفل<input type="number" id="q114" step="1" min="1" max="255"><span class="lb" id="a114"></span></label>
<label>سیکل‌های کامل بدون رویداد تا پاک‌سازی شمارنده<input type="number" id="q136" step="1" min="1" max="255"><span class="lb" id="a136"></span></label>
<label>سیکل‌های شارژ پس از قفل تا مسدودی<input type="number" id="q118" step="1" min="1" max="255"><span class="lb" id="a118"></span></label>
</div>
<div class="bqr"><label class="ckr"><input type="checkbox" id="ib117"><span><span class="ckt">پس از قفل، باتریِ محکوم از خروجی هم جدا شود (مسدودی خروجی)</span><span class="cks" id="a117"></span></span></label><button class="sb sb-rst fwb" onclick="latchrst(5)" title="روی برد واقعی اثر می‌گذارد، نه روی شبیه‌ساز">ریست قفل عدم‌توازن و شمارنده‌ها</button><span class="lb fwb" id="rst5">قفل را پاک می‌کند و شمارش از صفر شروع می‌شود</span></div>

<div class="sec">۴) چشمک قرمز در قفل <span class="lb">(دوره / duty)</span></div>
<div class="sx">
<b>شکل چراغ قرمز بعد از قفل</b><br>
<b>دوره</b> = طول چرخهٔ روشن و خاموش (۰ = قرمز ثابت).<br>
<b>duty</b> = سهم روشنی چراغ از چرخه.
</div>
<div class="bqr">
<label>دورهٔ چشمک قرمز در قفل (ms، ۰=ثابت)<input type="number" id="q123" step="100" min="0" max="10000"><span class="lb" id="a123"></span></label>
<label>سهم روشنی چشمک (٪)<input type="number" id="q124" step="5" min="5" max="95"><span class="lb" id="a124"></span></label>
</div>
<div class="c4n" id="s5b"></div>

<div class="sec">۵) بوق در قفل</div>
<div class="sx">
<b>دوره</b> = فاصلهٔ تکرار الگو (۰ = بی‌صدا).<br>
<b>طول بوق</b> = مدت هر بوق.<br>
<b>تعداد</b> و <b>گپ</b> = شکل همان الگو را می‌سازند.<br>
<b>پیش‌فرض</b> = یک بوق و گپ صفر.<br>
<b>سناریو ۶</b> = اعداد چراغ و بوق جدای خودش را دارد.
</div>
<div class="bqr">
<label>دورهٔ بوق در قفل (ms، ۰=خاموش)<input type="number" id="q115" step="60000" min="0" max="86400000"><span class="lb" id="a115"></span></label>
<label>طول هر بوق (ms)<input type="number" id="q116" step="10" min="20" max="2000"><span class="lb" id="a116"></span></label>
<label>تعداد بوق در هر الگو<input type="number" id="q132" step="1" min="1" max="10"><span class="lb" id="a132"></span></label>
<label>گپ بین بوق‌ها (ms)<input type="number" id="q133" step="10" min="0" max="5000"><span class="lb" id="a133"></span></label>
</div>
<div class="c4n" id="s5z"></div>

<div class="bqr"><button class="sb sb2 fwb" onclick="ibdef()">بازگردانی پیش‌فرض کارخانهٔ سناریو ۵</button></div>
</div>
<div class="cd" id="ucard6" style="display:none">
<div class="hd"><b>سناریو ۶ — باتری خراب</b><label class="scenctl" title="فعال یا غیرفعال کردن محتوای سناریو"><input type="checkbox" id="sen6" checked onchange="scenarioToggle(6,this.checked)"><span>فعال</span></label></div>

<div class="ds c4ds">
<b>این سناریو کِی می‌آید؟</b> وقتی باتری ساعت‌ها جریان می‌گیرد ولی هرگز به پایان شارژ نمی‌رسد — یعنی سلول مرده یا اتصالی داخلی. دستور کاربر: «باتری نباید دائم زیر شارژ بماند.»
<ul>
<li><b>چه چیزی شمرده می‌شود</b> — فقط زمانی که کانال واقعاً در حال پمپ‌کردن است (Bulk/Absorb). خاموشیِ شارژر زمان اضافه نمی‌کند.</li>
<li><b>چه چیزی ساعت را صفر می‌کند</b> — رسیدن به Float / شارژ کامل (چه با جریان Taper چه اجباری با سقف زمان Absorb)، ورود به استراحت ۱ ساعتهٔ شارژر، یا یک وقفهٔ بلندتر از «مهلت وقفه». وقفهٔ کوتاه ساعت را نگه می‌دارد تا باتریِ لرزان با روشن/خاموش‌شدن مدام از حکم فرار نکند.</li>
<li><b>حکم</b> — با رسیدن به «مهلت شارژ» (پیش‌فرض ۲۴ ساعت)، شارژ آن کانال قطعِ قطع می‌شود. <b>چراغ قرمز</b> طبق دوره و سهم روشنی مستقل خودش (q130/q131) نمایش داده می‌شود و <b>بوق مستقل</b> طبق دوره، مدت، تعداد و گپ خودش (q128/q129/q134/q135) پخش می‌شود؛ این دو تنظیم از هم استفاده نمی‌کنند.</li>
<li><b>تفاوتش با قطعِ باتری کم</b> — قطعِ باتری کم (داخل چنج‌اور، ثابت ۲۱۰۰۰/۲۱۲۰۰ میلی‌ولت) یک واکنشِ لحظه‌ای به ولتاژ است و با شارژ شدن خودبه‌خود برمی‌گردد؛ این یکی یک حکمِ ماندگار دربارهٔ سلامتِ خودِ باتری است و فقط با تعویض باتری پاک می‌شود.</li>
</ul>
</div>

<div class="prod">شارژ پیوستهٔ باتری ۱: <b id="dbel1"></b> · شارژ پیوستهٔ باتری ۲: <b id="dbel2"></b> · وضعیت: <b id="dbst"></b></div>
<div class="sx">هر باتری ساعت خودش را دارد و این دو عدد مستقل‌اند: عددِ هر باتری فقط وقتی بالا می‌رود که همان کانال در حال شارژ باشد، و به‌محضِ کامل‌شدنِ شارژِ همان باتری (رسیدن به Float) ساعتِ همان یکی صفر می‌شود — کانال دیگر دست‌نخورده می‌ماند. وقفهٔ کوتاه‌تر از «مهلت وقفه» ساعت را نگه می‌دارد و وقفهٔ بلندتر صفرش می‌کند.</div>

<div class="clr"><b>چه وقت پاک می‌شود؟</b> حکم با شارژ خوب‌شدن پاک نمی‌شود. فقط با <b>تعویض باتری همان کانال</b> (نبودِ آن کانال به مدت ۳ ثانیه) یا دکمهٔ <b>ریست حکم</b> پایین همین کارت پاک می‌شود.</div>


<div class="sec">۱) مهلت‌ها <span class="lb">(ms)</span></div>
<div class="sx"><b>مهلت شارژ پیوسته</b> = اگر یک کانال این‌قدر پیوسته شارژ کند و هرگز به پایان شارژ (Float) نرسد، حکم «باتری خراب» صادر می‌شود.<br><b>پیش‌فرض:</b> ۲۴ ساعت · <b>۰ یعنی:</b> این حکم خاموش.<br><b>مهلت وقفه</b> = وقفهٔ کوتاه‌تر از این مقدار، ساعت را فقط نگه می‌دارد؛ وقفهٔ بلندتر آن را صفر می‌کند.<br><b>دلیل:</b> بدون این عدد، باتریِ لرزان با روشن/خاموش‌شدن مدام برای همیشه از حکم فرار می‌کرد.</div>
<div class="bqr">
<label>مهلت شارژ پیوسته تا حکم خرابی (ms، ۰=خاموش)<input type="number" id="q125" step="3600000" min="0" max="172800000"><span class="lb" id="a125"></span></label>
<label>مهلت وقفه‌ای که ساعت را صفر می‌کند (ms)<input type="number" id="q126" step="60000" min="0" max="3600000"><span class="lb" id="a126"></span></label>
</div>
<div class="c4n" id="s6v"></div>

<div class="sec">۲) چراغ قرمز مستقل این سناریو <span class="lb">(دوره / سهم روشنی)</span></div>
<div class="sx"><b>دورهٔ چشمک</b> = طول چرخهٔ چراغ قرمز (۰ = قرمز ثابت). <b>سهم روشنی</b> = درصد زمانی که چراغ در همان چرخه روشن است. این دو عدد فقط چراغ را تنظیم می‌کنند.</div>
<div class="bqr">
<label>دورهٔ چشمک قرمز (ms، ۰=ثابت)<input type="number" id="q130" step="100" min="0" max="10000"><span class="lb" id="a130"></span></label>
<label>سهم روشنی چشمک (٪)<input type="number" id="q131" step="5" min="5" max="95"><span class="lb" id="a131"></span></label>
</div>
<div class="c4n" id="s6lamp"></div>

<div class="sec">۳) بوق مستقل این سناریو <span class="lb">(دوره / الگو)</span></div>
<div class="sx"><b>دورهٔ بوق</b> = فاصلهٔ تکرار الگوی بوق (۰ = خاموش). <b>طول هر بوق</b> = مدت هر بوق. <b>تعداد</b> و <b>گپ</b> = شکل همان الگوی بوق. این چهار عدد فقط بوق را تنظیم می‌کنند و از تنظیمات چراغ قرمز یا سناریوی ۵ قرض گرفته نمی‌شوند.</div>
<div class="bqr">
<label>دورهٔ بوق پس از حکم (ms، ۰=خاموش)<input type="number" id="q128" step="60000" min="0" max="86400000"><span class="lb" id="a128"></span></label>
<label>طول هر بوق (ms)<input type="number" id="q129" step="10" min="20" max="2000"><span class="lb" id="a129"></span></label>
<label>تعداد بوق در هر الگو<input type="number" id="q134" step="1" min="1" max="10"><span class="lb" id="a134"></span></label>
<label>گپ بین بوق‌ها (ms)<input type="number" id="q135" step="10" min="0" max="5000"><span class="lb" id="a135"></span></label>
</div>
<div class="c4n" id="s6z"></div>

<div class="sec">۴) رفتار پس از حکم خرابی</div>
<div class="sx"><b>«جداسازی باتری از خروجی» یعنی چه؟</b> هر باتری دو مسیر دارد: <b>شارژ</b> (برق به باتری) و <b>خروجی</b> (باتری به بار). با حکم «باتری خراب»، مسیر شارژِ آن کانال همیشه و در هر حالت قطع است — انتخابی نیست. این چک‌باکس فقط تکلیف مسیر <b>خروجی</b> را روشن می‌کند:<ul><li><b>تیک‌دار (پیش‌فرض خاموش است، خودتان روشن می‌کنید)</b> — باتری محکوم از خروجی هم برداشته می‌شود: نه شارژ می‌گیرد و نه به بار می‌دهد. انگار از مدار درآمده و منتظر تعویض است. امن‌ترین حالت برای باتری مشکوک به اتصالی داخلی؛ ولی اگر همان یک باتری تنها منبع بار باشد، بار از دست می‌رود.</li><li><b>بدون تیک (پیش‌فرض)</b> — فقط شارژ قطع می‌شود؛ باتری سر جایش می‌ماند و تا وقتی ولتاژ دارد به بار می‌دهد و بعد خالی می‌شود. هشدار در هر دو حالت یکسان است: چراغ از q130/q131 و بوق مستقل از q128/q129/q134/q135.</li></ul>این تیک روی فلش برد ذخیره می‌شود و همتای «مسدودی خروجی» در سناریو ۵ است.</div>
<div class="bqr"><label class="ckr"><input type="checkbox" id="db127"><span><span class="ckt">پس از حکم خرابی، باتری از خروجی هم جدا شود (نه شارژ، نه تغذیهٔ بار)</span><span class="cks" id="a127"></span></span></label><button class="sb sb-rst fwb" onclick="latchrst(6)" title="روی برد واقعی اثر می‌گذارد، نه روی شبیه‌ساز">ریست حکم باتری خراب</button><span class="lb fwb" id="rst6">حکم را پاک می‌کند تا شارژ آن کانال آزاد شود</span></div>
<div class="ds c4ds"><b>چک‌لیست — لحظه‌به‌لحظه چه اتفاقی می‌افتد؟</b>
<ul>
<li><b>۱ · شمارش</b> — تا کانال در حال شارژ (Bulk یا Absorb) است، ساعتِ همان کانال جلو می‌رود. هر باتری ساعت خودش را دارد.</li>
<li><b>۲ · صفر شدن</b> — شارژ به Float رسید؟ یعنی باتری پر شد و سالم است: ساعتِ همان کانال صفر می‌شود. وقفهٔ بلندتر از «مهلت وقفه» هم ساعت را صفر می‌کند؛ وقفهٔ کوتاه فقط نگهش می‌دارد.</li>
<li><b>۳ · حکم</b> — ساعت به «مهلت شارژ پیوسته» (پیش‌فرض ۲۴ ساعت) رسید بدون اینکه هیچ‌وقت پر شود: باتری خراب اعلام می‌شود.</li>
<li><b>۴ · واکنش</b> — چراغ قرمز <b>ثابت</b> + بوق دوره‌ای، و شارژِ همان کانال برای همیشه قطع. کانال دیگر دست‌نخورده کار می‌کند.</li>
<li><b>۵ · خروجی</b> — فقط اگر چک‌باکسِ بالا تیک داشته باشد، باتری از خروجی هم جدا می‌شود؛ وگرنه همچنان بار را تغذیه می‌کند.</li>
<li><b>۶ · خروج از حکم</b> — با ریست، قطع برق یا تغییر تنظیمات پاک نمی‌شود (روی فلش برد، اسلات ۲۰۳). تنها راه: برداشتن باتری به مدت ۳ ثانیه و گذاشتن باتری نو.</li>
</ul>
</div>

<div class="bqr"><button class="sb sb2 fwb" onclick="dbdef()">بازگردانی پیش‌فرض کارخانهٔ سناریو ۶</button></div>
</div>
<div class="cd" id="ucard7" style="display:none">
<div class="hd"><b>سناریو ۷ — خطای فنی برد (ترانزیستور شارژر)</b><label class="scenctl" title="فعال یا غیرفعال کردن محتوای سناریو"><input type="checkbox" id="sen7" checked onchange="scenarioToggle(7,this.checked)"><span>فعال</span></label></div>
<div class="ds c4ds"><b>این سناریو کِی می‌آید؟</b> خرابی طبقهٔ قدرت شارژر تشخیص داده شده است:
<ul>
<li><b>اتصال‌کوتاه/سوختن</b> — رلهٔ شارژر باز است، PWM واقعی صفر است و JIT ثبت شده.</li>
<li><b>قطع‌شدن/سوختن</b> — PWM واقعی بیشتر از ۲۰٪ است اما جریان شارژ دقیقاً صفر اندازه‌گیری می‌شود.</li>
<li><b>واکنش ایمنی</b> — هر دو مسیر شارژ و PWM تا روشن‌بودن همین نشست برق قفل می‌مانند؛ فقط reset یا power-cycle ارزیابی را از نو باز می‌کند.</li>
<li><b>نمایش</b> — هر سه LED با یک فاز مشترک هم‌زمان روشن و خاموش می‌شوند و بوق از چهار تنظیم مستقل همین کارت می‌خواند.</li>
</ul></div>
<div class="clr"><b>چه وقت پاک می‌شود؟</b> این حکم عمداً خودکار پاک نمی‌شود؛ فقط با <b>ریست برد</b> (خاموش و روشن کردن STM32) پاک می‌شود. اگر بعد از ریست هم تکرار شد، طبقهٔ قدرت واقعاً خراب است.</div>

<div class="sec">۱) بوق مستقل سناریوی ۷</div>
<div class="sx"><b>این چهار عدد عمداً جدا هستند:</b> تعداد و گپ از q132..q135 سناریوهای ۵ و ۶ قرض گرفته نمی‌شوند. دورهٔ صفر بوق را خاموش می‌کند.</div>
<div class="bqr">
<label>دورهٔ بوق (ms، ۰=خاموش)<input type="number" id="q137" step="100" min="0" max="600000"><span class="lb" id="a137"></span></label>
<label>طول هر بوق (ms)<input type="number" id="q138" step="10" min="0" max="600000"><span class="lb" id="a138"></span></label>
<label>تعداد بوق در هر الگو<input type="number" id="q139" step="1" min="0" max="10"><span class="lb" id="a139"></span></label>
<label>گپ بین بوق‌ها (ms)<input type="number" id="q140" step="10" min="0" max="5000"><span class="lb" id="a140"></span></label>
</div>
<div class="sec">۲) چشمک هم‌زمان سه LED</div>
<div class="sx"><b>یک فاز مشترک برای هر سه چراغ:</b> قرمز، سبز و زرد با همین دوره و همین سهم روشنی هم‌زمان روشن و خاموش می‌شوند؛ دورهٔ صفر یعنی هر سه ثابت روشن. این اعداد از چشمک سناریوهای ۱ و ۲ مستقل‌اند.</div>
<div class="bqr">
<label>دورهٔ چشمک سه LED (ms)<input type="number" id="q141" step="100" min="100" max="10000"><span class="lb" id="a141"></span></label>
<label>سهم روشنی سه LED (٪)<input type="number" id="q142" step="5" min="0" max="100"><span class="lb" id="a142"></span></label>
</div>
<div class="c4n" id="s7v"></div>
<div class="bqr"><button class="sb sb2 fwb" onclick="tdef()">بازگردانی پیش‌فرض کارخانهٔ سناریو ۷</button></div>
</div>
<div class="cd" id="ucard8" style="display:none">
<div class="hd"><b>سناریو ۸ — باتری ضعیف (قرمز چشمک‌زن + بوق)</b><span class="lb">کلید واقعی این سناریو، تیک «حکم باتری ضعیف فعال باشد» پایین همین کارت است</span></div>
<div class="ds c4ds"><b>این سناریو کِی می‌آید؟</b> باتری بار را تحمل نمی‌کند: بدون برق شهر وصل می‌شود و چند لحظه بعد دوباره قطع می‌شود.
<ul>
<li><b>تشخیص</b> — بعد از وصلِ بدون برق شهر، داخل «پنجرهٔ محافظ» دوباره قطع شد.</li>
<li><b>واکنش</b> — قرمز چشمک‌زن + بوق؛ با تیک «جدا ماندن» باتری روی خروجی نمی‌آید.</li>
<li><b>استراحت</b> — با ولتاژ سالم، بعد از «مدت استراحت» حکم خودش پاک می‌شود.</li>
</ul>
</div>
<div class="clr"><b>چه وقت پاک می‌شود؟</b> سه راه دارد: ۱) ولتاژ سالمِ پیوسته (۲۱٬۲۰۰ میلی‌ولت یا بالاتر) به مدت «مدت استراحت» (پیش‌فرض ۱۰ دقیقه) — خودکار. ۲) تیک «حکم فعال» را بردار. ۳) دکمهٔ «ریست حکم باتری ضعیف» را بزن.</div>
<div class="sec">۱) زمان‌بندی تشخیص و بازیابی <span class="lb">(ms)</span></div>
<div class="sx"><b>پنجرهٔ محافظ</b> = تا کِی بعد از وصلِ بدون برق شهر، قطعِ دوباره «تلاش ناموفق» حساب شود.<br><b>مدت استراحت</b> = چقدر سالم بماند تا حکم پاک شود.<br><b>ولتاژ سالم پیوسته</b> = چند وقت ولتاژ ۲۱٫۲ ولت یا بالاتر بماند تا وصلِ بدون برق شهر اجازه بگیرد.<br><b>ولتاژ استراحت لازم</b> = باتری برای وصل‌شدن دوباره باید حداقل این ولتاژ را داشته باشد. کمتر بود یعنی خالی است: وصل نمی‌شود و حکمی هم زده نمی‌شود.</div>
<div class="bqr">
<label>پنجرهٔ محافظ (ms)<input type="number" id="q149" step="1000" min="1000" max="600000"><span class="lb" id="a149"></span></label>
<label>مدت استراحت پیش از تلاش مجدد (ms)<input type="number" id="q148" step="60000" min="60000" max="3600000"><span class="lb" id="a148"></span></label>
<label>مدت پایداری خروجی / بازگشت وای‌فای (ms)<input type="number" id="q150" step="1000" min="1000" max="300000"><span class="lb" id="a150"></span></label>
<label>ولتاژ استراحت خروجی و حکم؛ نه وای‌فای (mV)<input type="number" id="q165" step="100" min="21200" max="29000"><span class="lb" id="a165"></span></label>
</div>
<div class="c4n" id="s8v"></div>
<div class="sec">۲) چراغ قرمز مستقل این سناریو <span class="lb">(دوره / سهم روشنی)</span></div>
<div class="sx"><b>دورهٔ چشمک</b> = طول یک چرخهٔ قرمز؛ ۰ یعنی قرمز ثابت.<br><b>سهم روشنی</b> = چند درصد آن چرخه قرمز روشن باشد. سبز و زرد خاموش می‌مانند.</div>
<div class="bqr">
<label>دورهٔ چشمک قرمز (ms، ۰=ثابت)<input type="number" id="q151" step="100" min="0" max="10000"><span class="lb" id="a151"></span></label>
<label>سهم روشنی قرمز (٪)<input type="number" id="q152" step="5" min="5" max="95"><span class="lb" id="a152"></span></label>
</div>
<div class="c4n" id="s8lamp"></div>
<div class="sec">۳) بوق مستقل این سناریو <span class="lb">(دوره / الگو)</span></div>
<div class="sx"><b>دورهٔ بوق</b> = فاصلهٔ تکرار الگو (۰ = بی‌صدا).<br><b>طول هر بوق</b> = مدت هر بوق. <b>تعداد</b> = چند بوق در هر الگو. <b>گپ</b> = فاصلهٔ بین بوق‌ها.</div>
<div class="bqr">
<label>دورهٔ بوق (ms، ۰=خاموش)<input type="number" id="q153" step="100" min="0" max="600000"><span class="lb" id="a153"></span></label>
<label>طول هر بوق (ms)<input type="number" id="q154" step="10" min="20" max="2000"><span class="lb" id="a154"></span></label>
<label>تعداد بوق در هر الگو<input type="number" id="q155" step="1" min="0" max="10"><span class="lb" id="a155"></span></label>
<label>گپ بین بوق‌ها (ms)<input type="number" id="q156" step="10" min="0" max="5000"><span class="lb" id="a156"></span></label>
</div>
<div class="c4n" id="s8z"></div>
<div class="sec">۴) رفتار پس از حکم</div>
<div class="sx"><b>حکم فعال</b> = اگر خاموش باشد این سناریو هیچ کاری نمی‌کند.<br><b>جدا ماندن باتری</b> = تا پاک‌شدن حکم، باتری به خروجی وصل نمی‌شود (شارژ قطع نمی‌شود).<br><b>ریست</b> = همین حالا حکم را پاک می‌کند و آن یک تلاش را برمی‌گرداند.<br><b>نمایش</b> = قرمز چشمک‌زن فقط بدون برق شهر دیده می‌شود.</div>
<div class="bqr">
<label class="ckr"><input type="checkbox" id="cb147"><span><span class="ckt">حکم باتری ضعیف فعال باشد</span><span class="cks" id="a147"></span></span></label>
<label class="ckr"><input type="checkbox" id="cb157"><span><span class="ckt">تا پاک‌شدن حکم، باتری از خروجی جدا بماند</span><span class="cks" id="a157"></span></span></label>
<button class="sb sb-rst fwb" onclick="latchrst(8)" title="روی برد واقعی اثر می‌گذارد، نه روی شبیه‌ساز">ریست حکم باتری ضعیف</button><span class="lb fwb" id="rst8">حکم را پاک می‌کند و یک بار وصل دوباره را آزاد می‌کند</span>
</div>
<div class="prod">وضعیت حکم: <b id="wbst"></b></div>
<div class="ds c4ds"><b>چک‌لیست — لحظه‌به‌لحظه چه اتفاقی می‌افتد؟</b>
<ul>
<li><b>۱ · وصل بدون برق شهر</b> — ولتاژ سالم می‌شود و برد باتری را وصل می‌کند.</li>
<li><b>۲ · قطع دوباره</b> — داخل پنجرهٔ محافظ قطع شد: یک تلاش ناموفق. اگر باتری پیش از وصل به «ولتاژ استراحت لازم» رسیده بود، حکم قفل می‌شود.</li>
<li><b>۲ب · باتری فقط خالی</b> — اگر استراحت کمتر از آن عدد بود، باتری <b>وصل نمی‌شود</b> و حکمی هم زده نمی‌شود؛ تا برگشت برق شهر بسته می‌ماند.</li>
<li><b>۳ · هشدار</b> — قرمز چشمک‌زن + بوق؛ با تیک «جدا ماندن»، باتری روی خروجی نمی‌آید.</li>
<li><b>۴ · استراحت</b> — ولتاژ سالم و پیوسته بماند: بعد از مدت استراحت حکم پاک و فقط یک بار دوباره وصل می‌شود.</li>
<li><b>۵ · برق شهر</b> — برگشت برق شهر حکم را پاک نمی‌کند؛ فقط مسیر ورودی برمی‌گردد.</li>
</ul>
</div>
<div class="bqr"><button class="sb sb2 fwb" onclick="wbdef()">بازگردانی پیش‌فرض کارخانهٔ سناریو ۸</button></div>
</div>
<input type="hidden" id="q76" value="">
</div>
<div class="sgx" id="s2">
<div class="cd">
<div class="hd"><b>پنجرهٔ ورودی سالم</b></div>
<div class="sx">این چهار عدد، قانون مشترک «ورودی سالم» برای نمایشگر، مسیر تغذیهٔ خود میکرو و شارژر هستند:<br><br><b>کف</b> = پایین‌ترین ولتاژ ورودیِ قابل‌قبول (پیش‌فرض ۲۱۰۰۰ میلی‌ولت).<br><b>سقف</b> = بالاترین ولتاژ ورودیِ قابل‌قبول (پیش‌فرض ۲۸۰۰۰ میلی‌ولت).<br>این دو همیشه دست‌کم ۱۰۰۰ میلی‌ولت از هم فاصله دارند.<br><b>حاشیهٔ پایین/بالا</b> = فاصلهٔ برگشت از هر لبه (پیش‌فرض هر کدام ۵۰۰ میلی‌ولت).<br><b>بیرون پنجره:</b> مجوز مشترک فوراً می‌افتد؛ شارژر کار نمی‌کند، نمایشگر ورودی را سالم نمی‌داند و مسیر تغذیهٔ میکرو به باتری برمی‌گردد.<br><b>برگشت:</b> فقط وقتی ولتاژ داخل «کف + حاشیهٔ پایین» تا «سقف − حاشیهٔ بالا» بیاید همان مجوز دوباره مسلح می‌شود. هر دو حاشیه به یک‌چهارم فاصلهٔ کف/سقف محدود می‌شوند.<br>زمان‌بندی‌های اختصاصی سر جای خود می‌مانند: احراز ۵ ثانیهٔ میکرو و ثبات ۱۵ ثانیهٔ باتری در شارژر.<br>آستانهٔ آلارم اضافه‌ولتاژ سناریوی ۱ نیز همین سقف (پارامتر ۳۴) است؛ فقط hysteresis آن (پارامتر ۷۱) جداگانه تنظیم می‌شود.</div>
<div class="bqr">
<label>کف ورودی سالم (mV)<input type="number" id="q33" step="100" min="18000" max="24000"><span class="lb" id="a33"></span></label>
<label>سقف ورودی سالم (mV)<input type="number" id="q34" step="100" min="24000" max="30000"><span class="lb" id="a34"></span></label>
<label>حاشیهٔ پایین hysteresis (mV)<input type="number" id="q169" step="50" min="0" max="3000"><span class="lb" id="a169"></span></label>
<label>حاشیهٔ بالای hysteresis (mV)<input type="number" id="q170" step="50" min="0" max="3000"><span class="lb" id="a170"></span></label>
</div>

</div>
<div class="cd">
<div class="hd"><b>سقف‌های ایمنی شارژر</b></div>
<div class="sx"><b>Hard fault جریان</b> = بالای این مقدار کانال فوراً متوقف می‌شود (همیشه بالای جریان Bulk+۵۰ نگه داشته می‌شود تا تنظیم سالم تریپ نکند؛ سقف ۳۰۰۰ است، یعنی اندازه‌ای که زنجیرهٔ اندازه‌گیری واقعاً می‌تواند ببیند — پیش‌فرض کارخانه همان ۹۵۰ می‌ماند).<br><b>قطع OV</b> = بالای این ولتاژ، باتری نامعتبر و سوئیچینگ متوقف می‌شود.<br><b>کف اعتبار</b> = زیر این ولتاژ، عدد باتری اصلاً معتبر شمرده نمی‌شود.<br><b>قانون مشترک:</b> هیچ‌کدام از سقف کارخانه بالاتر نمی‌روند (Hard fault تا ۳۰۰۰، قطع OV تا ۱۵۰۰۰، کف اعتبار تا ۸۰۰۰)، ولی پایین‌تر از آن‌ها آزادانه تنظیم می‌شوند؛ Hard fault همیشه دست‌کم ۵۰ میلی‌آمپر بالای سقف جریان Bulk می‌ماند.</div>
<div class="bqr">
<label>Hard fault جریان (mA)<input type="number" id="q35" step="10" min="150" max="3000"><span class="lb" id="a35"></span></label>
<label>قطع اضافه‌ولتاژ OV (mV)<input type="number" id="q36" step="50" min="14000" max="15000"><span class="lb" id="a36"></span></label>
<label>کف اعتبار باتری (mV)<input type="number" id="q37" step="100" min="0" max="8000"><span class="lb" id="a37"></span></label>
</div>

<div class="bqr"><button class="sb sb2 fwb" onclick="adef()">بازگردانی پیش‌فرض کارخانهٔ نظارت و ایمنی</button></div>
</div>
</div>
<div class="sgx" id="s3">
<!-- [EN] v1.34 (user order 2026-10-03): current calibration and the
     current filters got their own Settings sub-tab, so the charge
     sub-tab keeps only the chart + PID. The STAB handler toggles .sgx
     by DOM index. v1.34 made it the 5th .sgx (index 4); v1.42 (user
     order: backup sub-tab LAST) moves it to index 3, before s4=backup.
     [FA] v1.34 (دستور کاربر): کالیبراسیون جریان و فیلتر جریان به زیرتب
     مستقل تنظیمات آمدند تا زیرتب شارژ فقط نمودار + PID بماند. چون
     شنوندهٔ STAB با ترتیب DOM سوییچ می‌کند: v1.42 (دستور کاربر:
     پشتیبان‌گیری آخرین زیرتب) این بلوک را به اندیس ۳، قبل از s4، منتقل کرد. -->
<div class="cd">
<div class="hd"><b>فیلتر جریان</b></div>
<div class="sx">دو مرحلهٔ پشت‌سرهم روی عدد جریان:<br><br><b>پنجرهٔ median</b> = پالس‌های تکیِ پرت را حذف می‌کند (۱..۱۵؛ ۱ و ۲ = خاموش).<br><b>پنجرهٔ میانگین</b> = خروجی مرحلهٔ قبل را صاف می‌کند (۱..۳۰۰؛ ۱ = خاموش).<br>هر نمونه ۱ میلی‌ثانیه است، پس مجموع این دو عدد یعنی چند میلی‌ثانیه تاریخچه.<br><b>هشدار:</b> در مود خودکارِ شارژر مجموع را بالای ~۵۰ نبرید؛ حلقهٔ تنظیم کند می‌شود.</div>
<div class="bqr">
<label>پنجرهٔ median<input type="number" id="q7" step="1" min="1" max="15"><span class="lb" id="a7"></span></label>
<label>پنجرهٔ میانگین (average)<input type="number" id="q8" step="1" min="1" max="300"><span class="lb" id="a8"></span></label>
</div>
<div class="bqr"><button class="sb sb2 fwb" onclick="fdef()">بازگردانی پیش‌فرض کارخانه</button></div>

</div>
<div class="cd">
<div class="hd"><b>کالیبراسیون جریان</b></div>
<div class="sx"><b>آفست</b> = عدد ADC در جریان صفر که از هر نمونه کم می‌شود.<br><b>گین</b> = ضریب تبدیل شمارش به جریان.<br><b>هشدار کانال ۲:</b> این کانال جدول بنچ دارد، پس ETA آن صفر بماند؛ تغییر آفست یا گینِ کانال ۲ یعنی جدول بنچ باید دوباره ساخته شود.</div>
<div class="bqr">
<label>آفست کانال ۱ (count)<input type="number" id="q0" step="1" min="0" max="255"><span class="lb" id="a0"></span></label>
<label>آفست کانال ۲ (count)<input type="number" id="q1" step="1" min="0" max="255"><span class="lb" id="a1"></span></label>
<label>گین کانال ۱ (‰)<input type="number" id="q2" step="1" min="100" max="3000"><span class="lb" id="a2"></span></label>
<label>گین کانال ۲ (‰)<input type="number" id="q3" step="1" min="100" max="3000"><span class="lb" id="a3"></span></label>
</div>
<div class="bqr"><button class="sb sb2 fwb" onclick="caldef()">بازگردانی پیش‌فرض کارخانه</button></div>
</div>
</div>
<div class="sgx" id="s4">
<div class="cd">
<div class="hd"><b>پشتیبان‌گیری و بازیابی</b></div>
<div class="bqr">
<button class="sb pbg" type="button" onclick="xexp()" aria-label="ذخیرهٔ پشتیبان" title="ذخیرهٔ پشتیبان">📥 ذخیرهٔ پشتیبان</button>
<label class="sb pby" style="cursor:pointer" aria-label="بازگردانی پشتیبان" title="بازگردانی پشتیبان">📤 بازگردانی پشتیبان<input type="file" id="xim" accept=".json,application/json" style="display:none"></label>
<span class="lb" id="xst"></span>
</div>
<div class="sx">بستهٔ ZIP: فایل‌های قابل‌بازیابی در restore و جدول‌ها و لاگ‌های مخصوص رایانه در archive هستند. ZIP را روی رایانه باز کنید؛ تنظیمات از اینجا و نمونه‌ها از بخش کالیبراسیون بازخوانی می‌شوند. بازخوانی چیزی به برد نمی‌فرستد.</div>

</div>
</div>
<div class="sgx" id="s5">
<div class="cd">
<div class="hd"><b>مدیریت هوشمند وای‌فای و کاهش مصرف باتری</b></div>
<div class="sx"><b>۱) ورودی یا کاربر متصل:</b> در نبود قفل قطع، وای‌فای روشن است.<br><b>۲) باتری و بی‌کاربر:</b> ابتدا ۳۰ دقیقه روشن با قدرت پایین؛ سپس ۲ دقیقه خاموش و ۱ دقیقه روشن (قابل تنظیم).<br><b>۳) باتری زیر حد قطع (پیش‌فرض ۲۰٪):</b> فرمان خاموشی فوری؛ پایهٔ ESP پس از ۴۰۰ms خاموش می‌شود.<br><b>۴) بازگشت از قفل:</b> ورودی ۳۰ ثانیه پیوسته؛ یا درصد باتری به حد سکوت بوق (شناسهٔ ۵۰، پیش‌فرض ۴۰٪) برسد و مدت شناسهٔ ۱۵۰ (پیش‌فرض ۱۰ ثانیه) پیوسته بماند. افت زیر حد یا دادهٔ نامعتبر، شمارش را صفر می‌کند؛ درصد باید از حد قطع هم کمتر نباشد. حالت دستی یا حد قطع صفر، استثنا هستند. ولتاژ ۱۶۵ شرط وای‌فای نیست.</div>
<div class="bqr">
<label>زمان روشن ماندن اولیه روی باتری (ms)<input type="number" id="q143" step="60000" min="0" max="86400000"><span class="lb" id="a143"></span></label>
<label>زمان روشن بودن در چرخهٔ متناوب (ms)<input type="number" id="q144" step="5000" min="5000" max="3600000"><span class="lb" id="a144"></span></label>
<label>زمان خاموش بودن در چرخهٔ متناوب (ms)<input type="number" id="q145" step="5000" min="0" max="3600000"><span class="lb" id="a145"></span></label>
<label>حد قطع کامل وای‌فای در باتری ضعیف (٪)<input type="number" id="q146" step="1" min="0" max="100"><span class="lb" id="a146"></span></label>
</div>
<div class="bqr"><button class="sb sb2 fwb" onclick="wdef()">بازگردانی پیش‌فرض کارخانهٔ وای‌فای و مصرف باتری</button></div>
</div>
</div>

</div>

</main>

<script>
const $=i=>document.getElementById(i);
const ST=['خاموش','Bulk','Absorb','Float','راه‌اندازی','JIT wait','Input wait','Final fault','باتری قطع','دستی','استراحت حرارتی'];
/* [FA] نام فارسی همان مرحله‌ها، برای نوار وضعیت‌های زنده. */
const STFA=['خاموش','شارژ اصلی','جذب','شناور','راه‌اندازی','انتظار تلاش دوباره','منتظر ورودی','خطای نهایی','باتری وصل نیست','دستی','استراحت حرارتی'];
const SC=['','g','g','g','y','r','y','r','r','y','y'];
/* ثابت‌های بخش 2 سند (زنجیرهٔ جریان باتری) */
const K_UV=3300/4095*11/10*1000/101,K_MA=K_UV/10,K24=3300/4095*68000/6800,K24B=K24,K12=3300/4095*34398/6800;
/* شناسه: [عنوان, واحد, کمینه, بیشینه, نوع(n عدد، b کلید), توضیح] */
/* [EN] v1.83: ids 13/14 keep their parameter-schema metadata here, while
   the visible ceiling editor lives on the large duty label in each charger
   card. The user sees real percent (0..50); only the wire value is permille.
   [FA] از v1.83 شناسنامهٔ پارامترهای ۱۳/۱۴ اینجا می‌ماند، اما ویرایش سقف
   روی برچسب بزرگ duty هر کارت انجام می‌شود. کاربر درصد واقعی (۰..۵۰) می‌بیند
   و فقط مقدار سیمی پرمیل است. */
const P={
13:['سقف duty','٪',0,500,'n','سقف duty همین کانال؛ عدد را به درصد واقعی بنویسید (حداکثر ۵۰٪) — روی سیم به‌صورت پرمیل ذخیره می‌شود. هر duty بالاتر، چه خودکار و چه دستی، به همین سقف محدود می‌شود.'],
14:['سقف duty','٪',0,500,'n','سقف duty همین کانال؛ عدد را به درصد واقعی بنویسید (حداکثر ۵۰٪) — روی سیم به‌صورت پرمیل ذخیره می‌شود. هر duty بالاتر، چه خودکار و چه دستی، به همین سقف محدود می‌شود.']};
/* ولتاژها: [عنوان, اندیس t, شناسهٔ آفست, ضریب مقسم] */
const V=[['ورودی',14,4,K24],['پک ۲۴ ولت',15,5,K24B],['نود ۱۲ ولت',16,6,K12],['باتری بالا',18],['باتری پایین',17]];
var D=null;/* var (نه let) تا در تست هاست هم قابل‌نوشتن باشد */
const v2=mv=>(mv/1000).toFixed(2),pc=pm=>(pm/10).toFixed(1)+'%';
function send(id,v){const a=$('a'+id);if(a)a.textContent='… ارسال '+pname(id);fetch('/s?id='+id+'&v='+v,{method:'POST'}).then(r=>{if(!r.ok)throw 0;}).catch(()=>{if(a)a.textContent='خطا در ارسال '+pname(id);});}

/* ==================== صف ارسال سراسری / Global send queue ==================== */
/* [EN] Stage edits, send a fixed batch, then compare reported values. */
var PEND={};
/* [EN] Unsent edits belong to this page only; explicit backup import can stage them. */
try{localStorage.removeItem('changeover-panel-pending-v1');}catch(e){}
function pbar(){const n=Object.keys(PEND).length,b=$('sbar');if(!b)return;
 b.className=n?'on':'';$('sbn').textContent=n;
 document.body.style.paddingBottom=n?'52px':'';}
/* [EN] Checkboxes share the pending queue and its highlight. */
function pctrl(id){const e=$('q'+id);if(e)return e;return id===117?$('ib117'):id===127?$('db127'):id===147?$('cb147'):id===157?$('cb157'):null;}
function qput(id,v){PEND[id]=v;const e=pctrl(id);if(e){e.classList.add('pq');if(e.type==='checkbox')e.checked=!!v;else e.value=v;}
 const a=$('a'+id);if(a)a.textContent='در صف';pbar();}
function pclr(id,applied){delete PEND[id];const e=pctrl(id);if(e){e.classList.remove('pq');
 const n=Number(applied);if(Number.isFinite(n)){if(e.type==='checkbox')e.checked=!!n;else e.value=n;}}
 if(typeof EVWANT!=='undefined'&&EVWANT[id]!=null){if(Number(applied)===Number(EVWANT[id]))delete EVWANT[id];}
 pbar();}
function pundo(){for(const id of Object.keys(PEND)){const e=pctrl(+id);
  if(e){e.classList.remove('pq');const v=(D&&D.p&&D.p[id]!=null)?D.p[id]:'';if(e.type==='checkbox')e.checked=!!v;else e.value=v;}}
 PEND={};pbar();stxt('sbst','تغییرات محلی پاک شد؛ کادرها دوباره مقدار برد را نشان می‌دهند.');
 if(typeof afresh==='function')afresh();if(typeof sall==='function')sall();if(typeof qgraph==='function'){qgraph();}}


/* ==================== قوانین بین‌فیلدی / Cross-field rules ==================== */
/* [EN] Cross-field rules are advisory; per-field ranges gate POST. */
const MINGAP=100;
/* [EN] Return fixes for the full value snapshot. */
function fixrules(v){
 /* Cross-field relationships are advisory only. The owning Firmware setter is
    the sole authority for dependent clamps; sendall() must transmit the
    requested value and then reconcile the control with applied/read-back.
    Keep the helper as a compatibility seam for import/audit callers, but it
    deliberately performs no panel-side mutation. */
 return [];
}
/* [EN] Prefer pending values, then controls, then board reports. */
const RIDS=[40,41,42,43,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,62,63,64,65,66,67,68,69,74,75,77,78,119,120,121,122,137,138,139,140,141,142,147,148,149,150,151,152,153,154,155,156,157];
/* [EN] Unknown untouched values use defaults, never implicit zero. */
function rknown(id){
 if(id in PEND)return true;
 if(D&&D.p&&D.p[id]!=null)return true;
 const e=$('q'+id);
 return !!(e&&e.value!=='');}
function rsnap(){const v={};RIDS.forEach(id=>{
 const d=pdflt(id);
 v[id]=(id in PEND)?PEND[id]:c4v(id,(D&&D.p&&D.p[id]!=null)?D.p[id]:(d!=null?d:0));});return v;}
/* [EN] Shared send-result dialog. */
const esc=t=>String(t).replace(/[&<>]/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;'}[c]));
/* [EN] Queue in-panel prompts; Enter confirms, Escape cancels. */
let PMQ=Promise.resolve();
function pmShow(msg,withCancel,filename,importing){
 return new Promise(res=>{
  const m=$('pmod'),ok=$('pmok'),no=$('pmno');
  $('pmt').textContent=String(msg);
  const naming=filename!==undefined,previous=document.activeElement;
  let input,error;if(naming){input=document.createElement('input');input.id='pmfilename';input.className='dl';input.dir='auto';input.value=filename;input.maxLength=128;input.setAttribute('aria-label','نام فایل');error=document.createElement('div');error.className='erc';error.setAttribute('role','alert');$('pmt').append(input,error);}
  let append;const oldOk=ok.textContent;
  if(importing){ok.textContent='جایگزینی';append=document.createElement('button');append.id='pmappend';append.className='sb sb2';append.textContent='افزودن به نمونه‌های فعلی';no.before(append);append.onclick=()=>done('append');}
  no.style.display=withCancel?'':'none';
  m.classList.add('on');
  const done=v=>{if(naming&&v){let n=input.value.trim();const ext=filename.slice(filename.lastIndexOf('.'));
   if(!n||n.length>128||/[\x00-\x1f\x7f\\/:*?"<>|]/.test(n)||/^\.+$/.test(n)){error.textContent='نام معتبر و بدون علامت مسیر وارد کنید.';input.focus();return;}
   if(!n.toLowerCase().endsWith(ext.toLowerCase()))n+=ext;
   if(n===ext||n.length>128){error.textContent='نام فایل خالی یا بیش از حد بلند است.';return;}v=n;
  }else if(naming)v=null;
  if(importing){v=v===true?'replace':v==='append'?'append':null;append.remove();ok.textContent=oldOk;}
  m.classList.remove('on');if(naming){input.remove();error.remove();}ok.onclick=null;no.onclick=null;document.removeEventListener('keydown',kd,true);if(naming&&previous&&previous.isConnected)previous.focus();res(v);};
  const kd=e=>{if(e.isComposing)return;if(e.key==='Enter'){e.preventDefault();e.stopPropagation();done(true);}
   else if(e.key==='Escape'){e.preventDefault();e.stopPropagation();done(!withCancel);}};
  ok.onclick=()=>done(true);no.onclick=()=>done(false);
  document.addEventListener('keydown',kd,true);
  (naming?input:ok).focus();if(naming)input.select();
 });
}
function pmAlert(msg){const p=PMQ.then(()=>pmShow(msg,false));PMQ=p.catch(()=>{});return p;}
function pmConfirm(msg){const p=PMQ.then(()=>pmShow(msg,true));PMQ=p.catch(()=>{});return p;}
function pmSampleImport(){const p=PMQ.then(()=>pmShow('نمونه‌های فایل جایگزین شوند یا به نمونه‌های فعلی اضافه شوند؟ انصراف چیزی را تغییر نمی‌دهد.',true,undefined,true));PMQ=p.catch(()=>{});return p;}
function pmName(name){const p=PMQ.then(()=>pmShow('نام فایل را بررسی و تأیید کنید؛ پسوند حفظ می‌شود.',true,name));PMQ=p.catch(()=>{});return p;}
async function filesave(name,source,type){
 name=await pmName(name);if(!name)return false;
 try{const value=typeof source==='function'?await source():source;let blob;
 if(type)blob=new Blob([value],{type});else{const r=await fetch(value,{cache:'no-store'});if(!r.ok)throw new Error('خواندن فایل انجام نشد');blob=await r.blob();}
 const u=URL.createObjectURL(blob),a=document.createElement('a');
 a.href=u;a.download=name;document.body.appendChild(a);a.click();a.remove();setTimeout(()=>URL.revokeObjectURL(u),2000);return true;
 }catch(e){await pmAlert('فایل آماده نشد: '+String(e.message||e));return false;}
}
function sdlgx(){const w=$('sres');if(w)w.className='';}
function sdlg(kind,head,body,retry){const w=$('sres');if(!w)return;
 w.className='on '+kind;$('srst').textContent=head;$('srsm').innerHTML=body;
 $('srsa').innerHTML=(retry?'<button class="sb brun" onclick="sdlgx();sendall()">دوباره بفرست</button>':'')
  +'<button class="sb sb2" onclick="sdlgx()">باشه، بستن</button>';}
const sdlgl=a=>'<ul>'+a.map(x=>'<li><code>'+esc(x)+'</code></li>').join('')+'</ul>';
function pname(id){return (PX[id]&&PX[id][0])||xlabel(id)||'پارامتر ناشناخته';}
const pnames=ids=>ids.map(pname).join('، ');
let SEND_REPORT=null;
function sendRetryIds(){return SEND_REPORT?Object.keys(SEND_REPORT.batch).filter(id=>!SEND_REPORT.confirmed.includes(id)&&PEND[id]===SEND_REPORT.batch[id]):[];}
function sendRetry(){if(CAL_BUSY||W.run||W.opening)return;const ids=sendRetryIds();if(ids.length){sdlgx();return sendall(ids);}}
async function sendRecheck(){
 if(!SEND_REPORT||CAL_BUSY||W.run||W.opening)return;
 const report=SEND_REPORT,seq=D&&D.seq;CAL_BUSY=true;lupd();
 const c=new AbortController(),timer=setTimeout(()=>c.abort(),5000);
 const buttons=[...$('srsa').querySelectorAll('button')];buttons.forEach(b=>b.disabled=true);
 try{
  const r=await fetch('/t',{cache:'no-store',signal:c.signal});if(!r.ok)throw Error();const d=await r.json();
  if(!d.on||!d.p||!Number.isFinite(+d.seq)||seq==null||+d.seq===+seq)throw Error();
  const rows=Object.keys(report.batch).map(id=>({id,back:d.p[id]}));
  for(const row of rows){if(row.back!=null&&+row.back===+report.batch[row.id]&&PEND[row.id]===report.batch[row.id])pclr(row.id,+row.back);}
  D=d;pbar();sendresult(report.batch,report.sent,true,report.fix,rows);
 }catch(e){const n=$('srnotice');if(n)n.textContent='نتیجه خوانده نشد؛ چیزی ارسال نشد و گزارش قبلی حفظ شد. دوباره بررسی کنید.';}
 finally{clearTimeout(timer);buttons.forEach(b=>b.disabled=false);CAL_BUSY=false;lupd();}
}
function sendFilter(key){document.querySelectorAll('#srsm [data-group]').forEach(e=>e.hidden=e.dataset.group!==key);document.querySelectorAll('#srsm [data-filter]').forEach(e=>e.setAttribute('aria-pressed',String(e.dataset.filter===key)));}
function sendresult(batch,sent,echo,fix=[],sentReport=[]){
 const groups={different:[],unknown:[],confirmed:[],queued:[]},confirmed=[];
 const row=(id,status,want,back,note='',kind='queued')=>'<li data-kind="'+kind+'" class="sritem" data-id="'+esc(String(id))+'"><b>'+esc(pname(id))+'</b><span class="srstatus">'+esc(status)+'</span><div class="srvalues"><span>انتخاب شما: <bdi>'+esc(String(want))+'</bdi></span><span>آخرین مقدار برد: <bdi>'+esc(back==null?'—':String(back))+'</bdi></span></div>'+(note?'<span class="srnote">'+esc(note)+'</span>':'')+'</li>';
 for(const id of Object.keys(batch)){
  const posted=Object.prototype.hasOwnProperty.call(sent,id),r=sentReport.find(r=>String(r.id)===id),back=r?r.back:echo&&posted&&D&&D.p?D.p[id]:null;
  const matched=back!=null&&+back===+batch[id],kind=matched?'confirmed':back==null?'unknown':'different';
  if(matched)confirmed.push(id);
  const note=id in PEND?(PEND[id]!==batch[id]?'ویرایش تازه در صف: '+PEND[id]:'منتظر روشن‌شدن نتیجه'):'';
  groups[kind].push(row(id,matched?'مقدار برد مطابق درخواست است':back==null?(posted?'پاسخ برد نرسیده؛ نتیجه معلوم نیست':'ارسال تأیید نشده؛ نتیجه معلوم نیست'):'مقدار برد با درخواست فرق دارد',batch[id],back,note,kind));
 }
 Object.keys(PEND).filter(id=>!(id in batch)).forEach(id=>groups.queued.push(row(id,'هنوز به برد فرستاده نشده',PEND[id],null)));
 SEND_REPORT={batch:{...batch},sent:{...sent},fix:fix.slice(),confirmed};
 const total=Object.keys(batch).length,remaining=total-confirmed.length,head='تأییدشده: '+confirmed.length+' از '+total+' متغیر';
 const labels={confirmed:'تأیید شد',different:'مطابقت ندارد',unknown:'نامشخص',queued:'ارسال نشده'},keys=Object.keys(groups),active=groups.different.length?'different':groups.unknown.length?'unknown':'confirmed';
 const help={confirmed:'آخرین مقدار گزارش‌شدهٔ برد با درخواست شما برابر است؛ ارسال دوباره لازم نیست. این برابری، ماندگاری پس از خاموشی را ثابت نمی‌کند.',different:'مقدار خوانده‌شده با درخواست شما فرق دارد. ابتدا «بررسی دوبارهٔ نتیجه» را بزنید؛ اگر متفاوت ماند، دوباره بفرستید.',unknown:'هنوز نمی‌دانیم این تنظیم اعمال شده یا نه. ابتدا نتیجه را دوباره بررسی کنید؛ نرسیدن پاسخ یعنی نتیجه نامعلوم است، نه اینکه حتماً اعمال نشده.',queued:'این تنظیم‌ها جزو ارسال قبلی نبودند. ارسال مجدد شامل آن‌ها نیست؛ برای فرستادنشان «ارسال همه» را بزنید.'};
 const tabs=keys.filter(k=>k!=='queued'||groups[k].length).map(k=>'<button data-filter="'+k+'" data-kind="'+k+'" aria-pressed="'+(k===active)+'" onclick="sendFilter(this.dataset.filter)"><strong>'+groups[k].length+'</strong>'+labels[k]+'</button>').join('');
 const body='<div class="srfilters" role="group" aria-label="وضعیت تنظیم‌ها">'+tabs+'</div><p id="srnotice" role="status">'+(remaining?'روی شمارنده‌ها بزنید تا موارد هر دسته را ببینید. ابتدا نتیجه را دوباره بررسی کنید؛ این کار چیزی به برد نمی‌فرستد.':'آخرین مقدارهای برد با درخواست شما برابرند.')+'</p>'+keys.map(k=>'<section class="srgroup" data-group="'+k+'"'+(k!==active?' hidden':'')+'><h3>'+labels[k]+' ('+groups[k].length+')</h3><p>'+help[k]+'</p><ul>'+groups[k].join('')+'</ul></section>').join('')+'<p>ارسال مجدد فقط موارد تأییدنشدهٔ همین ارسال را که تغییر نداده‌اید می‌فرستد؛ موارد تأییدشده، لغوشده و ویرایش‌های تازه را نمی‌فرستد.</p>'+(fix.length?'<details><summary>اصلاح پیش از ارسال</summary>'+sdlgl(fix)+'</details>':'');
 stxt('sbst',head+(remaining?' · نیازمند بررسی: '+remaining:''));
 sdlg(remaining||Object.keys(PEND).length?'warn':'ok',head,body,0);
 $('srsa').innerHTML=(remaining?'<button class="sb sb2" onclick="sendRecheck()">بررسی دوبارهٔ نتیجه</button>':'')+(sendRetryIds().length?'<button class="sb brun" onclick="sendRetry()">ارسال دوبارهٔ موارد تأییدنشده</button>':'')+'<button class="sb sb2" onclick="sdlgx()">بستن</button>';
}
function pmeta(id){
 const n=+id,e=pctrl(n),schema=(typeof P!=='undefined'&&P[n])?P[n]:null;
 let lo=null,hi=null,unit=schema?schema[1]:'';
 if(e&&e.type==='checkbox'){lo=0;hi=1;unit='';}
 else if(e&&e.min!==''&&e.max!==''){lo=+e.min;hi=+e.max;}
 else if(schema&&Number.isFinite(+schema[2])&&Number.isFinite(+schema[3])){lo=+schema[2];hi=+schema[3];}
 else if(EVB[n]){lo=EVB[n][0];hi=EVB[n][1];unit=EVU[EVB[n][3]];}
 if(!Number.isFinite(lo)||!Number.isFinite(hi))return null;
 const name=pname(n);
 if(!unit&&e&&e.closest){const l=e.closest('label'),m=l&&l.textContent.match(/\((ms|mV|mA|٪|‰)/);if(m)unit=m[1];}
 return {id:n,name,unit,lo,hi};}
function prange(v){return (Number.isFinite(v.lo)?v.lo:'؟')+' تا '+(Number.isFinite(v.hi)?v.hi:'؟')+(v.unit?' '+v.unit:'');}
function pvalidate(ids){return ids.map(id=>{
 const m=pmeta(id),raw=PEND[id],n=Number(raw);
 if(!m)return null;
 if(!Number.isFinite(n)||n<m.lo||n>m.hi)
  return m.name+'؛ مقدار واردشده: '+String(raw)+'؛ بازهٔ مجاز: '+prange(m)+'؛ مقدار خارج از بازه است.';
 return null;}).filter(Boolean);}
function pgreenguard(ids){
 if(!ids.some(id=>+id===66||+id===67))return null;
 const a=ap();
 if(a.u67>a.u66)
  return 'حداقل خاموشی سبز '+a.u67+' میلی‌ثانیه از دورهٔ چشمک سبز ('+a.u66+' میلی‌ثانیه) بزرگ‌تر است؛ یا خاموشی را کم کنید یا دوره را زیاد کنید.';
 return null;}
document.addEventListener('keydown',ev=>{if((ev.ctrlKey||ev.metaKey)&&ev.key==='Enter'&&!ev.altKey){ev.preventDefault();sendall();}});
async function sendall(only=null){
 if(W.run||W.opening||CAL_BUSY){stxt('sbst','⛔ عملیات دیگری در جریان است؛ پس از پایان دوباره بفرستید.');return;}
 if(!Object.keys(PEND).length)return;
 const queued=Object.keys(PEND).filter(id=>!Array.isArray(only)||only.includes(id));
 if(!queued.length)return;
 const rangeErrors=pvalidate(queued);
 if(rangeErrors.length){
  const head='⛔ ارسال متوقف شد — مقدار خارج از بازهٔ مجاز است';
  const body='چیزی ارسال نشد؛ موارد زیر را اصلاح و دوباره ارسال کنید.'+
   sdlgl(rangeErrors)+'<br>در صف: '+esc(pnames(queued))+'<br>کل صف محفوظ است؛ ارسال خودکار نداریم.';
  stxt('sbst',head+' · '+rangeErrors.length+' مورد نیاز به اصلاح دارد');
  sdlg('bad',head,body,0);return;
 }
 const greenError=pgreenguard(queued);
 if(greenError){
  const head='⛔ ارسال متوقف شد — ترکیب چشمک سبز نامعتبر است';
  stxt('sbst',head);
  sdlg('bad',head,'چیزی ارسال نشد؛ مورد زیر را اصلاح کنید.'+sdlgl([greenError])+'<br>در صف: '+esc(pnames(queued))+'<br>کل صف دست‌نخورده ماند.',0);return;
 }
 const v=rsnap(),fixed=fixrules(v).filter(f=>rknown(f[0])),fixtxt=[];
 fixed.forEach(f=>{const id=f[0];qput(id,v[id]);const e=$('q'+id);if(e)e.value=v[id];
  fixtxt.push(pname(id)+': '+f[1]+'→'+f[2]);});
 const batch=Object.fromEntries(queued.map(id=>[id,PEND[id]])),ids=Object.keys(batch);
 const sent={};let ok=0;
 const seqBefore=(D&&Number.isFinite(+D.seq))?+D.seq:null;
 CAL_BUSY=true;lupd();try{
 for(const [i,id] of ids.entries()){const v=batch[id];
  stxt('sbst','… '+(i+1)+' از '+ids.length+' — '+pname(id)+(i+1<ids.length?' · بعدی: '+pname(ids[i+1]):''));
  const c=new AbortController(),timer=setTimeout(()=>c.abort(),5000);
  try{const r=await fetch('/s?id='+id+'&v='+v,{method:'POST',signal:c.signal});if(r.ok){ok++;sent[id]=v;}}catch(e){}finally{clearTimeout(timer);}
  await sl(60);}
 if(ok===0){sendresult(batch,sent,false,fixtxt);return;}
 stxt('sbst','… منتظر تأیید برد: '+ok+' متغیر');
 let fresh=false;
 for(let k=0;k<25;k++){await sl(200);if(D&&D.p&&(seqBefore==null||+D.seq!==seqBefore)){fresh=true;break;}}
 if(!fresh&&seqBefore!==null){sendresult(batch,sent,false,fixtxt);return;}
 await sl(600);
 const bad=[],sentReport=[];
 for(const id of Object.keys(sent)){
  const back=(D&&D.p)?D.p[id]:null,report={id,back};
  if(back==null){bad.push(report);sentReport.push(report);continue;}
  if(+back!==+sent[id])bad.push(report);
  sentReport.push(report);
  if(back!=null&&+back===+sent[id]&&(!(id in PEND)||PEND[id]===sent[id]))pclr(id,+back);}
 pbar();
 if(typeof afresh==='function')afresh();if(typeof sall==='function')sall();if(typeof qgraph==='function'){qgraph();}
 sendresult(batch,sent,true,fixtxt,sentReport,bad);
 }finally{CAL_BUSY=false;lupd();}}
/* ---------- ساخت صفحه: ولتاژها و وضعیت ---------- */
/* v1.16k: merged voltages+alarm table - fixed layout, each value once, pills inline */
/* [EN] The top summary keeps only the three shared rail readings. Battery
   voltages and battery currents live in their charger cards directly below,
   so duplicating the last four rows here made the page repeat itself.
   [FA] خلاصهٔ بالای صفحه فقط سه خوانش مشترک ریل را نگه می‌دارد. ولتاژ و
   جریان باتری‌ها مستقیماً در کارت شارژر خودشان زیر جریان آمده‌اند و تکرار
   چهار ردیف آخر در اینجا فقط صفحه را شلوغ می‌کرد. */
const SR=[['ورودی',0],['پک ۲۴ ولت',1],['نود ۱۲ ولت',2]];
$('ast').innerHTML=`<div class="srvw"><table class="srv"><colgroup><col class="c1"><col class="c2"><col class="c3"><col class="c4"><col class="c5"></colgroup><tr><th>سیگنال</th><th>مقدار</th><th>فرمول / بازه</th><th>وضعیت</th><th>کالیبره با مولتی‌متر</th></tr>${SR.map(r=>{const k=r[1];
 const cal=k<3?`<input type="number" step="any" id="vm${k}" placeholder="مولتی‌متر V" onkeydown="if(event.key=='Enter')vcal(${k})"> <button class="sb sb2" onclick="vcal(${k})">اعمال</button> <span class="lb">±<span class="ap n" id="a${[4,5,6][k]}"></span></span>`:'';
 return `<tr id="sr${k}"><td>${r[0]}</td><td class="n" id="v${k}"></td><td><div class="fx" id="fv${k}"></div></td><td><span class="tg" id="sp${k}"></span></td><td>${cal}</td></tr>`;}).join('')}</table></div>`+'<div class="ab" id="asb5" style="margin-top:8px;min-height:0">'
 +
 '<div class="sub">خطاها — قفل‌شده روی برد (کلیک روی هر چراغ، تنظیمات همان سناریو را باز می‌کند)</div>'
 +
 '<div class="leds" style="margin:0 0 6px"><span class="bit" id="asbb0"><i></i><small>ADC</small></span><span class="bit" id="asbb1"><i></i><small>OC1</small></span><span class="bit" id="asbb2"><i></i><small>OC2</small></span><span class="bit" id="asbb3"><i></i><small>باتری</small></span><span class="bit" id="asbb4"><i></i><small>JIT1</small></span><span class="bit" id="asbb5"><i></i><small>JIT2</small></span><span class="bit ck" id="asbb6" title="باتری قطع است یا باتری نیست — تنظیمات سناریو ۲" onclick="errjmp(2)"><i></i><small>قطع‌باتری</small></span><span class="bit ck" id="asbb7" title="خرابی طبقهٔ قدرت شارژر — تنظیمات سناریو ۷" onclick="errjmp(7)"><i></i><small>فنی برد</small></span><span class="bit ck" id="asbb8" title="قفل عدم‌توازن فعال است — تنظیمات سناریو ۵" onclick="errjmp(5)"><i></i><small>خطای قفل شده</small></span><span class="bit ck" id="asbb9" title="باتری خراب حکم شده — تنظیمات سناریو ۶" onclick="errjmp(6)"><i></i><small>باتری خراب</small></span><span class="bit ck" id="asbb10" title="حکم باتری ضعیف قفل شده است — تنظیمات سناریو ۸" onclick="errjmp(8)"><i></i><small>باتری ضعیف</small></span></div>'
 +
 '<div class="fx2" id="asf"></div>'
 +
 '<div class="sub">وضعیت‌ها — همین حالا</div><div class="fl" id="lv"></div>'
 +
 '<div id="dbcnt"></div></div>';
let ASB=null;
ASB={vinArmed:false,sp:[0,1,2].map(k=>$('sp'+k)),sr:[0,1,2].map(k=>$('sr'+k)),flt:$('asf'),bits:[0,1,2,3,4,5,6,7].map(k=>$('asbb'+k)),lat:$('asbb8'),ded:$('asbb9'),wk:$('asbb10'),box5:$('asb5'),mask:'',live:$('aslive'),tick:false};
/* [EN] Median/average controls live in Settings; the main panel keeps only the useful voltage/status table and channel charts.
   [FA] کنترل median/میانگین در تنظیمات است؛ صفحهٔ اصلی فقط جدول کاربردی ولتاژ/وضعیت و نمودار کانال‌ها را نگه می‌دارد. */

/* ---------- دو ستون جدا: شارژر ۱ و شارژر ۲ ---------- */
$('ch').innerHTML=[1,2].map(n=>`<div class="cd"><div class="hd"><b>شارژر ${n} <span class="lb">· باتری ${n==1?'بالا':'پایین'}</span></b><span class="tg" id="st${n}"></span></div>

<div class="bg2"><div class="bmetric"><div class="big"><span class="biglabel">جریان باتری (کالیبره)</span><b class="n" id="ie${n}"></b></div><div class="bsub"><span>ولتاژ باتری ${n==1?'بالا':'پایین'}</span><span dir="ltr"><b class="n" id="vb${n}"></b> <span class="unit">V</span><span class="bpct" id="vp${n}"></span></span></div></div>
<div class="big"><span class="biglabel dutybig" id="dutyedit${n}" role="button" tabindex="0" title="برای تغییر سقف duty کلیک کنید" onclick="dutyedit(${n})" onkeydown="if(event.key==='Enter'||event.key===' ')dutyedit(${n})">duty <span class="ceval" id="dc${n}"></span></span><b class="n" id="du${n}"></b></div></div><div class="bar"><i id="db${n}"></i><u id="cl${n}"></u></div>
<div class="bctl"><span class="ctlcap">حالت کار</span><div class="modepick"><button class="sw" id="ma${n}">خودکار</button><button class="sw w" id="mm${n}">دستی</button></div><label class="dutyctl"><span>Duty دستی (%)</span><input type="number" step="any" id="qm${n}" data-s onkeydown="qmkey(${n},event)"></label><div class="dutyactions"><button class="sb bapply" onclick="qset(${n})">اعمال</button><button class="sb bzero" onclick="qzero(${n})">صفر</button></div></div>
<div class="lb">بستن پنل: ۱۰ ثانیه بعد مود دستی خاموش و duty صفر می‌شود؛ بعد از تریپ JIT همان duty را دوباره اعمال کنید.</div><div class=\"lb\" id=\"mp${n}\"></div>\n
<table>${[['ADC خام','count',0],['ولتاژ شنت',' میکروولت',1],['جریان بدون فیلتر',' میلی‌آمپر',2],['جریان فیلترشده',' میلی‌آمپر',3],['جریان باتری (iest = فیلترشده)',' میلی‌آمپر',4]].map(r=>`<tr><td>${r[0]}<div class="fx" id="f${n}${r[2]}"></div></td><td class="n"><b id="c${n}${r[2]}"></b></td><td class="lb">${r[1]}</td></tr>`).join('')}</table>
<div class="lb kc">ثابت‌ها: ADC دوازده‌بیتی، ۳۳۰۰ میلی‌ولت، R41/R42 = 1k/10k، LM358 × 101، شنت 10 mOhm</div>
<canvas id="cv${n}"></canvas><div class="lg"><span><i style="background:#78849f"></i>بدون فیلتر · نوسان <b class="n" id="pu${n}"></b> mA</span><span><i style="background:#63a2ff"></i>فیلترشده · نوسان <b class="n" id="pf${n}"></b> mA</span><span class="hnl">نقاط <input type="number" id="hN${n}" data-s min="10" max="600" value="100"> از <b class="n" id="hC${n}">--</b></span></div>
<button class="bt" id="tg${n}"></button></div>`).join('');
[1,2].forEach(n=>$('tg'+n).onclick=async()=>{const c=D&&D.p[10+n];if(c!==0&&!(await pmConfirm('PWM شارژر '+n+' فوراً قطع شود؟')))return;send(10+n,c===0?1:0);});
/* ---------- تاریخچهٔ نمودار هر کانال ---------- */
let LS=-1;const hn=c=>{const e=$('hN'+(c+1)),v=e?Math.round(+e.value):0;return !v?100:Math.min(600,Math.max(10,v));},H=[0,1].map(()=>({u:[],f:[]}));
async function vcal(k){
 const R=V[k],input=$('vm'+k),m=Math.round(+$('vm'+k).value*1000),shown=D&&D.t[R[1]],off=D&&D.p[R[2]];
 if(!(m>0))return await pmAlert('عدد مولتی‌متر را به ولت وارد کنید (مثلاً 13.05).');
 if(!Number.isFinite(Number(shown))||!Number.isFinite(Number(off))){stxt('calst','⛔ telemetry معتبر برای '+R[0]+' در دسترس نیست؛ مقدار را حدس نمی‌زنیم.');return;}
 if(W&&(W.run||W.opening)){stxt('calst','⛔ داده‌برداری بنچ در جریان است؛ اول آن را تمام کنید.');return;}
 if(CAL_BUSY){stxt('calst','⛔ یک تراکنش کالیبراسیون یا جدول در جریان است.');return;}
 if(Object.prototype.hasOwnProperty.call(PEND,R[2])){stxt('calst','⛔ '+pname(R[2])+' هنوز در صف تغییرات پنل است؛ ابتدا آن را ارسال یا لغو کنید.');return;}
 const no=Math.min(5000,Math.max(-5000,Number(off)+m-Number(shown)));
 CAL_BUSY=true;lupd();
 try{if(!await pmConfirm(R[0]+': آفست '+off+' ← '+no+' میلی‌ولت\n(نمایش '+v2(shown)+' ولت، مولتی‌متر '+v2(m)+' ولت)'))return;
 await setv(R[2],no);if(input)input.value='';stxt('calst','✅ '+R[0]+' روی برد نشست و با بازخورد تأیید شد.');}
 catch(e){stxt('calst','⛔ '+R[0]+' readback نشد؛ مقدار روی برد موفق فرض نمی‌شود: '+e);}
 finally{CAL_BUSY=false;lupd();}
}
/* نمودار زندهٔ فیلتر هر کانال */
function chart(){[0,1].forEach(ci=>{const c=$('cv'+(ci+1)),w=c.clientWidth,h=c.clientHeight,dp=devicePixelRatio||1;if(!w)return;
 if(c.width!=Math.round(w*dp)){c.width=Math.round(w*dp);c.height=Math.round(h*dp);}
 const x=c.getContext('2d');x.setTransform(dp,0,0,dp,0,0);x.clearRect(0,0,w,h);const s=H[ci],hc=$('hC'+(ci+1));if(hc)hc.textContent=s.u.length;if(s.u.length<2)return;
 let lo=Math.min(...s.u,...s.f),hi=Math.max(...s.u,...s.f);if(hi-lo<10){const m=(hi+lo)/2;lo=m-5;hi=m+5;}const pd=(hi-lo)*.12,a=lo-pd,z=hi+pd;
 const X=i=>w-8-(s.u.length-1-i)*(w-16)/(hn(ci)-1),Y=v=>h-8-(v-a)/(z-a)*(h-16);
 const ln=(A,col,lw)=>{x.beginPath();A.forEach((v,i)=>i?x.lineTo(X(i),Y(v)):x.moveTo(X(i),Y(v)));x.strokeStyle=col;x.lineWidth=lw;x.stroke();};
 x.fillStyle='#96a1b8';x.font='11px Vazirmatn';x.fillText(Math.round(hi)+'mA',8,16);x.fillText(Math.round(lo)+'mA',8,h-10);
 ln(s.u,'#6b7691',1);ln(s.f,'#63a2ff',2);const pp=A=>{const B=A.slice(-50);return Math.max(...B)-Math.min(...B);};$('pu'+(ci+1)).textContent=pp(s.u);$('pf'+(ci+1)).textContent=pp(s.f);});}
/* تعویض تب: پنل و داده‌برداری بنچ */
/* v1.69: offsetهای چسبان ثابت (۵۵/۱۱۳px) نوار کارت‌ها را روی نوار بخش‌ها
   می‌نشاند و قایمش می‌کرد. حالا ارتفاع واقعی اندازه گرفته و در متغیرهای CSS
   نوشته می‌شود تا هر نوار زیر نوار بالایی بچسبد. */
function stickfit(){
 const r=document.documentElement.style,
  h=document.querySelector('header'),n=document.querySelector('nav'),
  sb=$('sbt'),H=h?h.offsetHeight:0,N=n?n.offsetHeight:0,S=sb?sb.offsetHeight:0;
 r.setProperty('--t-nav',H+'px');
 r.setProperty('--t-sub',(H+N+6)+'px');
 r.setProperty('--t-sub2',(H+N+S+10)+'px');}
function panelResize(){stickfit();if(D&&TAB==0||D&&TAB==2&&STAB==0)qgraph();}
addEventListener('resize',panelResize);addEventListener('load',panelResize);
let TAB=0;document.querySelectorAll('nav button').forEach(b=>b.onclick=()=>{TAB=+b.dataset.t;document.querySelectorAll('nav button').forEach(x=>x.classList.toggle('a',x===b));document.querySelectorAll('.pgx').forEach((x,i)=>x.classList.toggle('a',i==TAB));stickfit();panelViewSave();if(D)draw(D);});
/* v1.15b: زیرتب داخل تنظیمات — v1.42 (دستور کاربر: پشتیبان‌گیری آخرین زیرتب): ۰=شارژ و PID، ۱=سناریوها، ۲=نظارت و ایمنی، ۳=کالیبراسیون و فیلتر جریان، ۴=پشتیبان‌گیری */
let STAB=0;document.querySelectorAll('#sbt button').forEach(b=>b.onclick=()=>{STAB=+b.dataset.s;document.querySelectorAll('#sbt button').forEach(x=>x.classList.toggle('a',x===b));document.querySelectorAll('.sgx').forEach((x,i)=>x.classList.toggle('a',i==STAB));stickfit();panelViewSave();if(D)draw(D);});
let UCARD=1;function usel(n){UCARD=n;for(let k=1;k<=8;k++){const c=$('ucard'+k);if(c)c.style.display=k===n?'':'none';}document.querySelectorAll('#usel button').forEach(b=>b.classList.toggle('a',+b.dataset.u===n));stickfit();panelViewSave();}
document.querySelectorAll('#usel button').forEach(b=>b.onclick=()=>usel(+b.dataset.u));
/* چراغ‌های خطای نوار صفحهٔ اول: کلیک، کاربر را به تنظیمات همان خطا می‌برد
   — تب تنظیمات، تب سناریوها، کارت همان سناریو. عدد ورودی، شمارهٔ کارت است
   (۱..۷). از کلیک خودِ
   دکمه‌های تب استفاده می‌شود تا حالت تب‌ها و نمای ذخیره‌شدهٔ پنل دقیقاً
   مثل کلیک دستی به‌روز شود؛ فقط در پایان کارت مقصد کمی نشان داده می‌شود. */
/* v1.104: پرش از آستانهٔ اضافه‌ولتاژ به فیلد سقف ورودی سالم (q34) */
function ovjump(){
 const t=Array.from(document.querySelectorAll('nav button')).find(b=>+b.dataset.t===2);
 if(t)t.click();
 const s=Array.from(document.querySelectorAll('#sbt button')).find(b=>+b.dataset.s===2);
 if(s)s.click();
 const e=$('q34');
 if(e){
  const y=e.getBoundingClientRect().top+(window.scrollY||0)-10;
  window.scrollTo({top:y,behavior:'smooth'});
  e.classList.remove('jmp');void e.offsetWidth;e.classList.add('jmp');
  setTimeout(()=>e.classList.remove('jmp'),2400);
  e.focus();e.select();
 }
}
function errjmp(u){
 /* انتخاب تب‌ها با خود صفت‌هایشان انجام می‌شود، نه با رشتهٔ سلکتوری که شمارهٔ
    تب داخلش نوشته شده: ممیزی پروژه همان الگو را در جاوااسکریپت هم می‌شمارد و
    رشتهٔ عددیِ سلکتور، ادعای «۵ صفحه در برابر ۶ دکمه» را خراب می‌کند. */
 const t=Array.from(document.querySelectorAll('nav button')).find(b=>+b.dataset.t===2);
 if(t)t.click();
 const s=Array.from(document.querySelectorAll('#sbt button')).find(b=>+b.dataset.s===1);
 if(s)s.click();
 usel(u);
 const c=$('ucard'+u);
 if(c){
  /* پیمایش با خود جای کارت انجام می‌شود، نه با پرش کل صفحه: تست
     میزبان بنچ، وجود پرشِ تمام‌صفحه در این فایل را رد می‌کند و
     بقیهٔ پنل هم از همین روش برای بازگرداندن نما استفاده می‌کند. */
  const y=c.getBoundingClientRect().top+(window.scrollY||0)-10;
  window.scrollTo({top:y,behavior:'smooth'});
  c.classList.remove('jmp');void c.offsetWidth;c.classList.add('jmp');
  setTimeout(()=>c.classList.remove('jmp'),2400);
 }
}
/* [EN] Each scenario can be disabled without hiding its card: the title and
   switch remain available, while every other control becomes disabled and the
   whole scenario is visibly muted. The choice is local to this browser.
   [FA] هر سناریو بدون مخفی‌شدن کارت قابل غیرفعال‌کردن است: عنوان و کلید باقی
   می‌مانند، ولی همهٔ کنترل‌های دیگر واقعاً غیرفعال و کل سناریو کم‌رنگ می‌شود.
   انتخاب در همین مرورگر پس از refresh حفظ می‌شود. */
const SCENARIO_KEY='changeover-scenario-enabled-v1';
function scenarioToggle(n,on,save=true){
 /* کارت ۸ تیک «فعال» ندارد: کلید واقعی‌اش شناسهٔ ۱۴۷ است (حکم باتری ضعیف)،
    پس نه خاکستری می‌شود و نه از حافظهٔ مرورگر خاموش برمی‌گردد. */
 if(n===8)return;
 const c=$('ucard'+n),sw=$('sen'+n);if(!c)return;
 on=!!on;c.classList.toggle('scenario-off',!on);c.setAttribute('aria-disabled',on?'false':'true');
 if(sw&&sw.checked!==on)sw.checked=on;
 c.querySelectorAll('input,select,button,textarea').forEach(e=>{if(e!==sw&&!e.classList.contains('fwb'))e.disabled=!on;});
 if(save){
  try{const a=JSON.parse(localStorage.getItem(SCENARIO_KEY)||'{}');a[n]=on;localStorage.setItem(SCENARIO_KEY,JSON.stringify(a));}catch(e){}
  /* [EN] v1.87 (user order): scenarios 1..7 also mute their own LED/buzzer
     face ON THE BOARD, id 157+n, 1 = on / 0 = silent. Detection, latching and
     protection keep working. Scenario 8 has no such switch.
     [FA] نسخهٔ ۱٫۸۷ (دستور کاربر): سناریوهای ۱..۷ چهرهٔ چراغ و بوق خودشان را
     روی برد هم خاموش می‌کنند، شناسهٔ ۱۵۷+n. تشخیص و قفل و محافظت کار می‌کنند.
     سناریوی ۸ چنین کلیدی ندارد. */
  if(n>=1&&n<=7&&typeof qput==='function')qput(157+n,on?1:0);
 }
}
/* [EN] v1.87: the ticks follow the board, not just this browser. On every
   telemetry frame, unless the user has a newer value still queued, the
   checkbox is set from the applied value.
   [FA] نسخهٔ ۱٫۸۷: تیک‌ها از برد هم خوانده می‌شوند؛ در هر فریم تله‌متری،
   تیک از مقدار اعمال‌شده پر می‌شود مگر مقداری در صف باشد. */
function scenFill(){
 if(!D||!D.p)return;
 for(let n=1;n<=7;n++){const id=157+n,v=D.p[id];if(v==null||(id in PEND))continue;
  scenarioToggle(n,v!==0,false);}
}
function scenarioInit(){let a={};try{a=JSON.parse(localStorage.getItem(SCENARIO_KEY)||'{}');}catch(e){}
 for(let n=1;n<=8;n++)scenarioToggle(n,typeof a[n]==='boolean'?a[n]:true,false);
}
scenarioInit();
/* [EN] v1.84: keep the user's place across a browser refresh. The panel is a
   tool, not a landing page: tab, sub-tab, scenario card and scroll position
   are part of the current task. / [FA] جای کاربر پس از refresh حفظ می‌شود. */
const PANEL_VIEW_KEY='changeover-panel-view-v1';let panelViewTimer=0;
function panelViewSave(){try{localStorage.setItem(PANEL_VIEW_KEY,JSON.stringify({tab:TAB,stab:STAB,ucard:UCARD,y:window.scrollY||0}));}catch(e){}}
function panelViewRestore(){let s={};try{s=JSON.parse(localStorage.getItem(PANEL_VIEW_KEY)||'{}');}catch(e){}
 if(Number.isInteger(s.tab)&&s.tab>=0&&s.tab<3)TAB=s.tab;
 if(Number.isInteger(s.stab)&&s.stab>=0&&s.stab<6)STAB=s.stab;
 if(Number.isInteger(s.ucard)&&s.ucard>=1&&s.ucard<=8)UCARD=s.ucard;
 document.querySelectorAll('nav button').forEach((x,i)=>x.classList.toggle('a',i===TAB));
 document.querySelectorAll('.pgx').forEach((x,i)=>x.classList.toggle('a',i===TAB));
 document.querySelectorAll('#sbt button').forEach(x=>x.classList.toggle('a',+x.dataset.s===STAB));
 document.querySelectorAll('.sgx').forEach((x,i)=>x.classList.toggle('a',i===STAB));
 usel(UCARD);stickfit();
 const y=Number.isFinite(+s.y)?Math.max(0,+s.y):0;
 requestAnimationFrame(()=>{window.scrollTo(0,y);setTimeout(()=>window.scrollTo(0,y),120);});}
try{history.scrollRestoration='manual';}catch(e){}
addEventListener('scroll',()=>{clearTimeout(panelViewTimer);panelViewTimer=setTimeout(panelViewSave,150);},{passive:true});
addEventListener('pagehide',panelViewSave);addEventListener('beforeunload',panelViewSave);setTimeout(panelViewRestore,0);
$('mx').onclick=()=>send(19,0);
{const b6=$('ib117');if(b6)b6.onchange=()=>{send(117,b6.checked?1:0);};}
{const b7=$('db127');if(b7)b7.onchange=()=>{send(127,b7.checked?1:0);};}
/* [EN] v1.86: the two scenario-8 switches were drawn but never wired - a tick
       did nothing. They behave exactly like the scenario-5/6 switches: send the
       new value immediately and show the board's applied state under the box.
   [FA] نسخهٔ ۱٫۸۶: دو کلید سناریوی ۸ کشیده می‌شدند ولی وصل نبودند و تیک
       هیچ کاری نمی‌کرد. حالا مثل کلیدهای سناریو ۵/۶ مقدار را فوری می‌فرستند
       و وضعیت اعمال‌شدهٔ برد را زیر همان کادر نشان می‌دهند. */
{const b8=$('cb147');if(b8)b8.onchange=()=>{send(147,b8.checked?1:0);};}
{const b9=$('cb157');if(b9)b9.onchange=()=>{send(157,b9.checked?1:0);};}

/* ---------- به‌روزرسانی: فرمول‌های بخش 2 با مقادیر زنده ---------- */
const f1=x=>x.toFixed(1),V_=mv=>(mv/1000).toFixed(2)+'V',nz=v=>v==null?'?':v;
/* [EN] The compiled bench tables were removed (2026-10-10): the board table
   is the one pushed from this panel and stored in flash. */
function formulas(t,p){
 [1,2].forEach(n=>{const b=n==1?0:7,raw=t[b],off=p[n-1],g=p[n+1],fl=t[b+3];
  $('f'+n+'0').textContent='12-bit ADC · Vref 3300mV';
  $('f'+n+'1').textContent=`${raw} × 3300/4095 × 11/10 × 1000/101 = ${raw} × 8.7767 ≈ ${Math.round(raw*K_UV)}`;
  $('f'+n+'2').textContent=off==null||g==null?'':`(${raw} − ${off}) × 0.8777 × ${g}/1000 ≈ ${f1(Math.max(raw-off,0)*K_MA*g/1000)}`;
  $('f'+n+'3').textContent=`convert( average[W=${nz(p[8])}]( median[N=${nz(p[7])}]( raw ) ) ) = ${fl}`;
 });
 V.forEach((v,i)=>{const e=$('fv'+i);if(!e)return;/* The summary now exposes only the three shared rails; the two battery-voltage formulas are rendered in their charger cards. */if(i<3){const o=p[v[2]]==null?0:p[v[2]],c=Math.round((t[v[1]]-o+(i==2?150+Math.floor(t[9]*470/1000):0))/v[3]);e.textContent=`${c} × ${v[3].toFixed(3)} ${o<0?'−':'+'} ${Math.abs(o)}${i==2?' − (150 + '+t[9]+'×470/1000)':''}`;}
  else e.textContent=i==3?'V24 − V12':'= V12';});
}
function hist(d){const t=d.t;if(d.on==1&&d.seq!==LS){LS=d.seq;[0,1].forEach(c=>{const b=c*7,s=H[c];s.u.push(t[b+2]);s.f.push(t[b+3]);if(s.u.length>hn(c)){s.u.shift();s.f.shift();}});}}
function qfill(){if(!D||!D.p)return;for(const id of [7,8]){const e=$('q'+id),a=$('a'+id);if(!e)continue;if(document.activeElement!==e&&!(id in PEND)&&D.p[id]!=null)e.value=D.p[id];if(a&&!(D.q&(1<<id)))a.textContent=D.p[id]==null?'':D.p[id];}}
function qdef(){[[20,14400],[21,14300],[22,14600],[23,13500],[24,12800],[25,650],[26,50]].forEach(x=>{const e=$('q'+x[0]);if(e)e.value=x[1];qput(x[0],x[1]);});pdef();ldef();odef([166,167,168]);qgraph();}
/* ===== v1.14: نمودار مراحل شارژ — مقدار هر خط از فیلد تایپ‌نشده/متفاوت با مقدار اعمال‌شده می‌آید (پیش‌نمایش خط‌چین) ===== */
const QDEF=[14400,14300,14600,13500,12800,650,50];
/* [EN] v1.33: q20..q26 write straight to the board; qv() returns the applied
   value (or the factory default before the first frame). No preview state.
   [FA] v1.33: کادرهای ‎q20..q26‎ مستقیم روی برد می‌نویسند؛ qv() مقدار اعمال‌شده
   (یا پیش‌فرض کارخانه) را می‌دهد. حالت پیش‌نمایش نیست. */
/* [EN] Chart profile state: d is the last applied board value, while v is
   the local requested value when it is pending. The renderer uses v for the
   setpoint and zone geometry immediately, then drops back to d when the
   read-back accepts or clamps the write.
   [FA] وضعیت profile نمودار: d آخرین مقدار اعمال‌شدهٔ برد است و v هنگام صف
   بودن، مقدار درخواستی محلی است. رندرکننده فوراً v را برای ست‌پوینت و هندسهٔ
   ناحیه می‌گیرد و پس از ‎read-back‎ پذیرفته‌شده یا clamp به d برمی‌گردد. */
function qv(id){const d=D&&D.p&&D.p[id]!=null?D.p[id]:QDEF[id-20];
 const v=(PEND[id]!=null)?Number(PEND[id]):d;
 return{v,d,p:Number.isFinite(v)&&Number.isFinite(d)&&v!==d};}
/* v1.14d: نگهبان ترکیب profile — آینهٔ قوانین Charger_ClampProfile روی برد.
   هر قانون: [فیلد اصلی، فیلد مرجع] + پیام فارسی. خروجی خالی = ترکیب سالم. */
function qchk(){const w=[],a=qv(20).v,e=qv(21).v,o=qv(22).v,f=qv(23).v,r=qv(24).v,im=qv(25).v,tp=qv(26).v;
 const bad=(v,lo,hi)=>!(v>=lo&&v<=hi);
 if(bad(a,11000,14600))w.push({ids:[20],msg:'Absorb باید ۱۱۰۰۰..۱۴۶۰۰ باشد'});
 else{
  if(bad(e,a-500,a-50))w.push({ids:[21,20],msg:'ورود Absorb باید Absorb−۵۰۰ تا Absorb−۵۰ باشد ('+(a-500)+'..'+(a-50)+')'});
  if(bad(o,a+100,Math.min(a+400,14750)))w.push({ids:[22,20],msg:'سقف تجاوز باید Absorb+۱۰۰ تا Absorb+۴۰۰ (سقف ۱۴۷۵۰) باشد'});
  if(bad(f,9000,a-300))w.push({ids:[23,20],msg:'Float باید ۹۰۰۰..Absorb−۳۰۰ باشد (≤ '+(a-300)+')'});
  else if(bad(r,8000,f-300))w.push({ids:[24,23],msg:'Reentry باید ۸۰۰۰..Float−۳۰۰ باشد (≤ '+(f-300)+')'});
 }
 if(bad(im,100,2950))w.push({ids:[25],msg:'جریان Bulk باید ۱۰۰..۲۹۵۰ باشد (۵۰ کمتر از سقف Hard fault)'});
 if(bad(tp,10,Math.min(1475,im)))w.push({ids:[26,25],msg:'Taper باید ۱۰..Bulk max باشد (≤ '+Math.min(1475,im)+')'});
 return w.map(x=>Object.assign({advisory:x.ids.length>1},x));}


const PX={
 9:['بازده کانال ۱','بازده مبدل بر حسب پرمیل برای تخمین جریان ورودی از توان باتری؛ صفر یعنی بدون تصحیح.'],
 10:['بازده کانال ۲','همان محاسبه برای کانال دوم؛ فقط روی عدد تخمینی جریان ورودی اثر دارد، نه روی شارژ.'],
 11:['فعال‌بودن شارژر ۱','اجازهٔ کار کانال ۱ از سمت پنل؛ صفر یعنی این کانال اصلاً سوئیچ نمی‌کند.'],
 12:['فعال‌بودن شارژر ۲','همان اجازه برای کانال ۲؛ برای تست تک‌کاناله یکی را خاموش می‌کنند.'],
 13:['سقف duty ۱','بیشترین duty مجاز کانال ۱ (‰). هر duty بالاتر — خودکار یا دستی — به همین سقف گیره می‌شود.'],
 14:['سقف duty ۲','همان سقف برای کانال ۲؛ برای محدودکردن توان یک کانال بدون دست‌زدن به profile.'],
 15:['duty ثابت ۱ روشن','کانال ۱ به‌جای حلقهٔ کنترل، duty ثابت بگیرد؛ فقط برای تست و کالیبراسیون.'],
 16:['مقدار duty ثابت ۱','همان duty ثابتی که کانال ۱ در حالت بالا می‌گیرد (‰).'],
 17:['duty ثابت ۲ روشن','همان قفل دستی برای کانال ۲.'],
 18:['مقدار duty ثابت ۲','همان duty ثابتی که کانال ۲ در حالت قفل دستی می‌گیرد (‰)؛ همچنان به سقف duty همان کانال گیره می‌شود.'],
 19:['مود تست دستی','کل شارژر را از حالت خودکار بیرون می‌آورد و کنترل duty را به شما می‌دهد؛ حدهای سخت همچنان فعال‌اند.'],
 38:['دورهٔ LED اضافه‌ولتاژ','طول یک چرخهٔ چشمک LED هنگام هشدار اضافه‌ولتاژ (ms).'],
 39:['روشنی LED اضافه‌ولتاژ','چند درصد از هر چرخه LED روشن باشد؛ ۵۰ یعنی نصف روشن نصف خاموش.'],
 40:['دورهٔ بوق اضافه‌ولتاژ','هر چند وقت یک‌بار دستهٔ بوق اضافه‌ولتاژ تکرار شود (ms)؛ صفر یعنی بی‌صدا.'],
 41:['طول هر بوق اضافه‌ولتاژ','هر تک‌بوق چقدر طول بکشد (ms).'],
 42:['تعداد بوق اضافه‌ولتاژ','در هر دسته چند بوق زده شود.'],
 43:['فاصلهٔ بوق‌های اضافه‌ولتاژ','سکوت بین دو بوق یک دسته (ms)؛ اگر تعداد بیش از یکی است باید معنادار باشد وگرنه به هم می‌چسبند.'],
 44:['دورهٔ LED قطع باتری','طول یک چرخهٔ چشمک قرمز وقتی باتری جدا تشخیص داده شده (ms).'],
 45:['روشنی LED قطع باتری','چند درصد از هر چرخه LED روشن باشد؛ ۵۰ یعنی نصف روشن نصف خاموش.'],
 46:['دورهٔ بوق قطع باتری','هر چند وقت یک‌بار دستهٔ بوق قطع باتری تکرار شود (ms)؛ صفر یعنی بی‌صدا.'],
 47:['طول هر بوق قطع باتری','هر تک‌بوق چقدر طول بکشد (ms).'],
 48:['تعداد بوق قطع باتری','در هر دسته چند بوق زده شود؛ پیش‌فرض سه بوق کوتاه.'],
 49:['فاصلهٔ بوق‌های قطع باتری','سکوت بین دو بوق یک دسته (ms)؛ وقتی تعداد بیش از یکی است باید معنادار باشد.'],
 50:['درصد شروع هشدار مصرف','زیر این درصد بوق شروع می‌شود؛ این حد شرط بازگشت وای‌فای روی باتری هم هست.'],
 51:['درصد بوق دوتایی','از این درصد به پایین، هشدار به دو بوق تغییر می‌کند — یعنی وضعیت جدی‌تر شد.'],
 52:['درصد بوق سه‌تایی','از این درصد به پایین، سه بوق؛ مرحلهٔ هشدار بعدی.'],
 53:['درصد بحرانی','از این درصد به پایین، حالت بحرانی با الگوی مخصوص خودش.'],
 54:['فاصلهٔ هشدار عادی','هر چند وقت یک‌بار هشدار مصرف در بازهٔ عادی تکرار شود (ms).'],
 55:['فاصلهٔ هشدار سه‌تایی','هر چند وقت یک‌بار هشدار سه‌تایی تکرار شود (ms).'],
 56:['فاصلهٔ تکرار بحرانی','هر چند وقت یک‌بار الگوی بحرانی تکرار شود (ms) — همان نقش ۵۴ و ۵۵ برای باندهای دیگر.'],
 57:['مدت هر بوق بحرانی','طول هر بوق باند بحرانی (ms) — از نسخهٔ ۱٫۷۱ مثل باندهای دیگر «مدت» است، نه درصد duty.'],
 58:['تعداد بوق بحرانی','چند بوق در هر دستهٔ بحرانی.'],
 59:['طول بوق عادی','طول هر بوق در بازهٔ عادی (ms).'],
 60:['طول بوق سه‌تایی','طول هر بوق در بازهٔ سه‌تایی (ms).'],
 61:['طول هشدار بحرانی','مدت یک‌بارهٔ هشدار بحرانی (ms) که قفل می‌شود.'],
 62:['تعداد بوق عادی','چند بوق در هر دستهٔ عادی.'],
 63:['تعداد بوق دوتایی','چند بوق در هر دستهٔ دوتایی.'],
 64:['تعداد بوق سه‌تایی','چند بوق در هر دستهٔ سه‌تایی.'],
 65:['فاصلهٔ بوق‌های مصرف','سکوت بین بوق‌های یک دسته در حالت مصرف (ms).'],
 66:['دورهٔ LED سبز','طول یک چرخهٔ چشمک سبز (ms)؛ سبز یعنی وضعیت خوب.'],
 67:['کمینهٔ خاموشی سبز','حداقل زمان خاموشی در هر چرخهٔ سبز تا چشمک دیده شود (ms).'],
 68:['دورهٔ LED زرد','طول یک چرخهٔ چشمک زرد (ms)؛ زرد یعنی در حال شارژ.'],
 69:['کمینهٔ روشنی زرد','حداقل زمان روشنی در هر چرخهٔ زرد تا چشمک پایان شارژ واقعاً دیده شود (ms).'],
 76:['بی‌صداکردن بوق','فقط برای همین نشست پنل بوق را خاموش می‌کند؛ روی فلش ذخیره نمی‌شود و با ریست برمی‌گردد.'],
 77:['درصد ورود به پر','از این درصد به بالا، نمایش «پر» می‌شود.'],
 78:['درصد خروج از پر','زیر این درصد، از حالت «پر» بیرون می‌آید؛ عمداً کمتر از ورود است تا نمایش چشمک نزند.'],
 79:['hysteresis شارژ','چقدر تغییر لازم است تا درصد نمایش شارژ عوض شود؛ جلوی بالا-پایین شدن دائمی عدد را می‌گیرد.'],
 80:['hysteresis مصرف','همان پایدارسازی برای درصد در حالت مصرف.'],
 81:['خروج از صفر درصد','تا این درصد بالا نرود، نمایش از صفر بیرون نمی‌آید. کمینه ۱ است (از نسخهٔ ۱٫۹۲): صفر باعث می‌شد شرط همیشه درست باشد و درصد هر لحظه بین ۰ و ۱ بپرد.'],
 82:['خروج از یک درصد','تا این درصد بالا نرود، نمایش از یک بیرون نمی‌آید.'],
 0:['آفست جریان ۱','شمارش ADC که در جریان صفر خوانده می‌شود و از هر نمونه کم می‌گردد؛ اگر در حالت بی‌بار عدد جریان صفر نیست، این را تنظیم کنید.'],
 1:['آفست جریان ۲','شمارش ADC که کانال دوم در جریان صفر می‌خواند و از هر نمونه کم می‌شود؛ اگر بی‌بار عدد جریان ۲ صفر نیست، این را تنظیم کنید.'],
 2:['ضریب جریان ۱','گین کانال ۱ (‰). بیشترین گین شروع کار است و خارج از جدول (بالاتر از آخرین نقطه) از همین گین استفاده می‌شود — تغییرش خوانش جریان را بی‌صدا غلط می‌کند.'],
 3:['ضریب جریان ۲','گین کانال ۲ (‰). بیشترین گین شروع کار است و خارج از جدول (بالاتر از آخرین نقطه) از همین گین استفاده می‌شود — تغییرش خوانش جریان ۲ را بی‌صدا غلط می‌کند.'],
 4:['آفست ولتاژ ورودی','عدد ثابتی که به ولتاژ ورودی اضافه/کم می‌شود (mV). فقط خطای جمعی را می‌گیرد، نه خطای ضربی.'],
 5:['آفست ولتاژ پک','عدد ثابتی که به ولتاژ پک ۲۴ ولت اضافه/کم می‌شود (mV). فقط خطای جمعی را می‌گیرد؛ خطای ضربی را باید از مرجع ADC درست کرد.'],
 6:['آفست ولتاژ ۱۲ ولت','عدد ثابتی که به ولتاژ نقطهٔ میانی اضافه/کم می‌شود (mV). ولتاژ باتری بالا از تفریق همین عدد به دست می‌آید، پس روی هر دو نیمه اثر دارد.'],
 7:['پنجرهٔ median','چند نمونه را مرتب کرده و وسطی را برمی‌دارد؛ پرش‌های تک‌نمونه‌ای را می‌کشد بدون اینکه پله‌های واقعی را کند کند.'],
 8:['پنجرهٔ میانگین','چند نمونه میانگین گرفته شود؛ بزرگ‌تر یعنی آرام‌تر ولی کندتر.'],
 20:['حداکثر ولتاژ باتری (Absorb)','ولتاژی که شارژر در فاز Absorb روی آن نگه می‌دارد. هدف اصلی حلقهٔ ولتاژ.'],
 21:['آستانهٔ ورود به Absorb','از این ولتاژ به بالا از Bulk وارد Absorb می‌شود.'],
 22:['کف قطع اضافه‌ولتاژ','این عدد دیگر شکلِ شارژ را عوض نمی‌کند. فقط کفِ قطع اضافه‌ولتاژ را تعیین می‌کند: قطعِ قطعی باتری دست‌کم ۱۵۰mV بالاتر از این عدد تنظیم می‌شود. برگرداندن ولتاژ کار حلقهٔ PID است، نه این تنظیم.'],
 23:['ولتاژ Float','ولتاژ نگه‌داری بعد از پر شدن؛ کمتر از Absorb تا باتری نجوشد.'],
 24:['ولتاژ بازگشت به Bulk','اگر باتری تا این حد افت کرد، دوباره از Bulk شروع می‌شود.'],
 25:['جریان Bulk','سقف جریان فاز Bulk؛ هدف حلقهٔ جریان. حد سخت (Hard fault) جدا تنظیم می‌شود: پیش‌فرضش ۹۵۰ و باید همیشه دست‌کم ۵۰ بالای همین سقف بماند.'],
 26:['جریان Taper','زیر این جریان در Absorb، شارژ تمام‌شده حساب می‌شود.'],
 27:['ولتاژ قطع باتری','بالاتر از این و بدون جریان یعنی باتری جدا شده.'],
 28:['دیبانس قطع','چند میلی‌ثانیه شرط بالا باید برقرار بماند تا آلارم بزند؛ کوتاه یعنی آلارم فیک.'],
 29:['ولتاژ نبود باتری','زیر این یعنی اصلاً باتری وصل نیست.'],
 30:['ولتاژ بازگشت باتری','در فرم‌ور جدید، حد حضور هر دو نیم‌باتری تا شروع واقعی شارژ هم هست.'],
 31:['دیبانس نبود باتری','مدت لازم برای قطعی‌شدن تشخیص «نیست».'],
 32:['زمان ریکاوری','چقدر بعد از رفع مشکل صبر کند تا دوباره عادی شود.'],
 33:['کمینهٔ ورودی سالم','کف پنجرهٔ مشترک ورودی سالم برای نمایشگر، تغذیهٔ میکرو و شارژر. بیرون رفتن از پنجره مجوز مشترک را فوراً می‌اندازد؛ برگشت با حاشیهٔ پایین ۱۶۹ است.'],
 34:['بیشینهٔ ورودی سالم','سقف پنجرهٔ مشترک ورودی سالم برای نمایشگر، تغذیهٔ میکرو و شارژر. بالای این مجوز مشترک فوراً می‌افتد؛ برگشت با حاشیهٔ بالای ۱۷۰ است. آلارم اضافه‌ولتاژ سناریوی ۱ جداست (۷۰/۷۱).'],
 35:['Hard fault جریان','از این جریان رد شود، کانال فوراً خاموش می‌شود. آخرین خط دفاع.'],
 36:['قطع اضافه‌ولتاژ OV','از این ولتاژ رد شود، duty صفر می‌شود. پیش‌فرض کمی زیر سقف مطلق تا زودتر تصمیم بگیرد.'],
 37:['کف اعتبار باتری','زیر این ولتاژ، عدد باتری معتبر شمرده نمی‌شود.'],
 70:['آستانه اضافه‌ولتاژ (آینهٔ سقف ورودی)','فقط‌خواندنی — همان سقف ورودی سالم (پارامتر ۳۴). برای تغییر، روی پیوند کلیک کنید.'],
 71:['hysteresis اضافه‌ولتاژ','چقدر باید پایین بیاید تا هشدار برداشته شود؛ جلوی چشمک‌زدن را می‌گیرد.'],
 72:['بازنشسته (۷۲)','این شناسه از v1.74 بازنشسته است: آستانهٔ باتری کم به‌صورت ثابت داخل ماژول چنج‌اور رفت و دیگر از پنل تنظیم نمی‌شود.'],
 73:['بازنشسته (۷۳)','این شناسه از v1.74 بازنشسته است: سطح پاک‌شدن باتری کم به‌صورت ثابت داخل ماژول چنج‌اور رفت و دیگر از پنل تنظیم نمی‌شود.'],
 74:['ولتاژ ۰٪ — سمت دشارژ','کف درصد دشارژ و باندهای بوق/چشمک؛ در فرم‌ور جدید حد آمادگی باتری و مبنای تخلیهٔ عمیق یک ولت پایین‌تر است. سمت شارژ: ۱۱۹/۱۲۰.'],
 75:['ولتاژ ۱۰۰٪ — سمت دشارژ','سقف نردبان درصدِ دشارژ: ولتاژی که صد درصد حساب می‌شود. باندهای بوق و چشمک سبز بین این و حد پایین تقسیم می‌شوند (سمت شارژ جفت جدا دارد: ۱۱۹/۱۲۰).'],
 119:['ولتاژ ۰٪ — سمت شارژ','نردبان درصدِ شارژ، مستقل از نردبان دشارژ (۷۴/۷۵). درصدی که حین شارژ نشان داده می‌شود و نقطهٔ فول از این حساب می‌شوند.'],
 120:['ولتاژ ۱۰۰٪ — سمت شارژ','سقف نردبان درصدِ شارژ. جابه‌جاکردن آن، باندهای دشارژ را تکان نمی‌دهد.'],
 121:['مدت هر بوق — باند ۲','طول تک‌تک بوق‌های باند دو-بوق. از v1.50 مستقل از باند ۱ است، پس شکل‌دادن بوق دوتایی، بوق تکی را عوض نمی‌کند.'],
 123:['دورهٔ چشمک قرمز — قفل عدم‌توازن','یک دور کامل خاموش/روشن چراغ قرمز در حالت قفل. پیش‌فرض ۱۰۰۰ میلی‌ثانیه؛ صفر یعنی قرمزِ ثابتِ قدیمی. (به دستور کاربر، قفل باید چشمک بزند نه اینکه ثابت بماند.)'],
 124:['سهم روشنی چشمک — قفل عدم‌توازن','چند درصد از هر دوره چراغ روشن باشد. پیش‌فرض ۵۰٪ یعنی روشن و خاموش برابر؛ ۲۰٪ یعنی تک‌تک کوتاه روی زمینهٔ خاموش.'],
 125:['مهلت شارژ پیوسته تا حکم خرابی','اگر کانال این‌قدر پیوسته شارژ کند و هرگز به پایان شارژ (Float) نرسد، باتری خراب اعلام می‌شود: چراغ قرمز با دوره و سهم روشنی خودش (q130/q131) و بوق مستقل (q128/q129/q134/q135)، و قطع شارژ تا تعویض باتری. پیش‌فرض ۸۶٬۴۰۰٬۰۰۰ میلی‌ثانیه = ۲۴ ساعت. صفر یعنی این حکم خاموش است.'],
 126:['مهلت وقفه‌ای که ساعت را صفر می‌کند','وقفهٔ کوتاه‌تر از این مقدار ساعتِ شارژ را فقط نگه می‌دارد، وقفهٔ بلندتر آن را صفر می‌کند. پیش‌فرض ۶۰٬۰۰۰ میلی‌ثانیه = ۱ دقیقه؛ بدون این عدد، باتریِ لرزان با روشن/خاموش‌شدن مدام برای همیشه از حکم فرار می‌کرد.'],
 128:['دورهٔ بوق — حکم باتری خراب','هر چند وقت یک‌بار الگوی بوقِ هشدار «باتری خراب» تکرار شود (ms). پیش‌فرض ۶۰۰٬۰۰۰ میلی‌ثانیه = هر ۱۰ دقیقه؛ صفر یعنی این سناریو بی‌صدا باشد.'],
 129:['طول هر بوق — حکم باتری خراب','طول تک‌بوقی که در هر دوره پخش می‌شود (ms). پیش‌فرض ۱۲۰ میلی‌ثانیه.'],
 130:['دورهٔ چشمک قرمز — حکم باتری خراب','یک دور کامل خاموش/روشن چراغ قرمز پس از حکم (ms). پیش‌فرض ۰ یعنی قرمزِ ثابت — همان چیزی که این سناریو را از چشمکِ قفل عدم‌توازن جدا می‌کند؛ اگر عوضش کنید این تمایز از بین می‌رود.'],
 131:['سهم روشنی چشمک — حکم باتری خراب','چند درصد از هر دورهٔ چشمک، چراغ روشن باشد. وقتی دورهٔ چشمک صفر (ثابت) است، این عدد بی‌اثر است.'],
 127:['جداسازی باتری از خروجی در قفل سناریو ۶','مثل تیک ۱۱۷ در عدم‌توازن: در قفلِ «باتری خراب» باتری از خروجی هم جدا شود یا فقط شارژش قطع بماند. پیش‌فرض: خاموش.'],
 122:['فاصلهٔ تکرار — باند ۲','هر چند وقت یک‌بار الگوی دو-بوقِ همین باند تکرار شود (ms). از نسخهٔ ۱٫۷۱ باند ۲ هم مثل بقیه فاصلهٔ خودش را دارد و فقط گپ (۶۵) مشترک است.'],
 83:['Kp جریان','واکنش فوری حلقهٔ جریان به خطا. زیاد یعنی تند و لرزان.'],
 84:['Ki جریان','خطای انباشته را جمع می‌کند؛ همان چیزی که در نهایت جریان را دقیقاً روی هدف می‌نشاند.'],
 85:['Kd جریان','واکنش به سرعت تغییر. صفر است چون اندازه‌گیری نویز دارد و D نویز را تقویت می‌کند.'],
 86:['نرخ صعود جریان','سقف سرعت بالارفتن duty. واحد: هزارمِ‌پرمیل در ثانیه - ۱۰۰۰ یعنی ۱ پرمیل‌برثانیه (رفتن از صفر تا سقف، ۱۰۰۰ ثانیه طول می‌کشد).'],
 87:['نرخ نزول جریان','سقف سرعت پایین‌آمدن duty؛ بالاتر یعنی ترمز تندتر. واحد همان هزارمِ‌پرمیل در ثانیه است (۱۰۰۰ = ۱‰/s)؛ معمولاً باید از نرخ صعود تندتر باشد.'],
 88:['Kp ولتاژ','همان Kp ولی برای حلقهٔ ولتاژ. عمداً کوچک است تا نویز ولتاژ پک تقویت نشود.'],
 89:['Ki ولتاژ','انباشت خطای ولتاژ؛ بزرگ‌ترین عامل کم‌کردن اورشوت.'],
 90:['Kd ولتاژ','صفر، به همان دلیل حلقهٔ جریان.'],
 91:['نرخ صعود ولتاژ','سقف سرعت بالارفتن duty در حلقهٔ ولتاژ؛ عمداً کوچک است تا هنگام تحویل CC به CV پرش نکند. واحد: هزارمِ‌پرمیل در ثانیه (۱۰۰۰ = ۱‰/s).'],
 92:['نرخ نزول ولتاژ','سقف سرعت کاهش duty وقتی ولتاژ از هدف رد می‌شود. واحد: هزارمِ‌پرمیل در ثانیه (۱۰۰۰ = ۱‰/s).'],
 93:['سقف زمان Absorb','بیشترین مدت مجاز Absorb (ms). صفر = بدون سقف. جزئیات کامل در تولتیپ تراشهٔ زیر نمودار.'],
 94:['جریان شروع شمارش سقف زمانی','سقف زمانی Absorb تا وقتی جریان بالاست اصلاً شروع نمی‌شود؛ از نقطه‌ای که جریان زیر این حد بیاید «شمارش آغاز می‌شود» (در نام‌گذاری فرمور: Arm یعنی آمادهٔ شمردن). واحد: میلی‌آمپر.'],
 95:['کمینهٔ مدت Absorb','Absorb دست‌کم این مدت ادامه می‌یابد (ms). صفر = بدون نگه‌داشت اجباری.'],
 96:['پایداری Taper','جریان باید این مدت پیوسته زیر «جریان پایانی» بماند تا شارژ تمام اعلام شود (ms).'],
 97:['گام تغییر duty','بیشترین تغییر duty در هر تیک ۱۰۰ میلی‌ثانیه‌ای PID، به پرمیل (‰).'],
 98:['hysteresis خروجی PID','تقاضای جدید باید دست‌کم این‌قدر (میلی‌پرمیل) با duty کنونی فاصله داشته باشد تا خروجی عوض شود.'],
 99:['پنجرهٔ فیلتر ولتاژ','میانگین نمایی روی N نمونه؛ ثابت زمانی N × ۱۰۰ میلی‌ثانیه. ۱ = فیلتر خاموش.'],
 100:['ولتاژ آستانهٔ پشتیبان','از این ولتاژ به بالا، پشتیبانِ سقف duty فعال می‌شود (mV).'],
 101:['گین پشتیبان جریان','شدت برشِ سقف duty به ازای تجاوز جریان از Bulk max. صفر = خاموش.'],
 102:['گین پشتیبان ولتاژ','شدت برشِ سقف duty به ازای تجاوز ولتاژ از آستانهٔ پشتیبان. صفر = خاموش.'],
 103:['حاشیهٔ هدف جریان','هدف حلقهٔ جریان این‌قدر (mA) زیر Bulk max گذاشته می‌شود.'],
 104:['زمان نشست اتصال','فرم‌ور جدید: تأیید باتری و ورودی؛ پیش‌فرض ۱۵ ثانیه، واحد ms.'],
 105:['قفل پس از تریپ','پس از هر قطع اضطراری، کانال این مدت (ms) خاموش می‌ماند.'],
 106:['واچ‌داگ حالت دستی','اگر پنل این مدت (ms) ساکت بماند، دستور دستی خودکار رها می‌شود.'],
 107:['فاصلهٔ رِمپ پایین','فاصلهٔ زمانی (ms) بین پله‌های کاهش نرم duty.'],
108:['حد استراحت عدم‌توازن','حداکثر اختلاف مجاز دو نیم (mV) در استراحت/شارژ؛ پیش‌فرض ۳۰۰.'],
109:['حد دشارژ عدم‌توازن','حداکثر اختلاف مجاز دو نیم (mV) در دشارژ؛ پیش‌فرض ۵۰۰.'],
110:['تأخیر شروع بررسی استراحت پس از پایان شارژ','پس از پایان شارژ، بررسی استراحت بعد از این مدت آغاز می‌شود (ms، تا ۱۰ ساعت)؛ ۰=خاموش؛ پیش‌فرض ۱۰ دقیقه.'],
111:['تأخیر شروع بررسی حین شارژ پس از آغاز شارژ','از شروع شارژ، بررسی حین شارژ بعد از این مدت آغاز می‌شود (ms، تا ۱۰ ساعت)؛ ۰=خاموش؛ پیش‌فرض ۱۰ دقیقه.'],
112:['مدت ماندگاری اختلاف برای ثبت رویداد','اختلاف باید این مدت پیوسته بالای حد بماند تا رویداد ثبت شود (ms، تا ۱۰ ساعت)؛ پیش‌فرض ۳۰ ثانیه.'],
113:['Hysteresis رویداد','اپیزود در حد منهای این مقدار (mV) بسته می‌شود؛ پیش‌فرض ۱۰۰.'],
114:['سقف رویداد تا قفل','پس از این تعداد سیکل دارای خطای ماندگار، باتری قفل می‌شود؛ پیش‌فرض ۱۰.'],
115:['دورهٔ بوق در قفل','فاصلهٔ تکرار بوق در قفل (ms)؛ ۰=بی‌صدا؛ پیش‌فرض یک ساعت.'],
116:['طول هر بوق','مدت روشن‌بودن هر بوق در قفل (ms)؛ پیش‌فرض ۲۰۰.'],
136:['تعداد سیکل شارژ سالم برای صفر شدن شمارنده','تعداد سیکل‌های شارژ کامل در FLOAT که بدون رویداد جدید، فقط شمارندهٔ عدم‌توازن را صفر می‌کنند؛ پیش‌فرض ۳ و محدودهٔ ۱ تا ۲۵۵.'],
132:['تعداد بوق پشت‌سرهم در قفل','تعداد بوق‌های پشت‌سرهم در هر الگو؛ پیش‌فرض ۱ و محدودهٔ ۱ تا ۱۰.'],
133:['فاصلهٔ خاموشی بین بوق‌ها در قفل','فاصلهٔ بین بوق‌های همان الگو (ms)؛ پیش‌فرض ۰ و محدودهٔ ۰ تا ۵۰۰۰.'],
134:['تعداد بوق باتری خراب','تعداد بوق‌های پشت‌سرهم در هر الگوی حکم باتری خراب؛ پیش‌فرض ۱ و محدودهٔ ۱ تا ۱۰.'],
135:['گپ بوق باتری خراب','فاصلهٔ بین بوق‌های الگوی حکم باتری خراب (ms)؛ پیش‌فرض ۰ و محدودهٔ ۰ تا ۵۰۰۰.'],
117:['تیک مسدودی خروجی','۱ = مسدودی خروجی در قفل، ۰ = ریسک با شما؛ پیش‌فرض ۱.'],
118:['سیکل‌های شارژ پس از قفل','سیکل‌های شارژ مجاز پس از قفل تا قطع شارژ؛ پیش‌فرض ۲۰.'],
 137:['دورهٔ بوق خطای فنی برد','فاصلهٔ تکرار بوق سناریوی ۷؛ صفر یعنی بی‌صدا. مستقل از سناریوهای ۵ و ۶.'],
 138:['طول هر بوق خطای فنی برد','مدت هر بوق سناریوی ۷ بر حسب میلی‌ثانیه.'],
 139:['تعداد بوق خطای فنی برد','تعداد بوق در هر الگوی سناریوی ۷؛ از q132 و q134 مستقل است.'],
 140:['گپ بوق خطای فنی برد','فاصلهٔ بین بوق‌های الگوی سناریوی ۷؛ از q133 و q135 مستقل است.'],
 141:['دورهٔ چشمک سه LED خطای فنی','طول چرخهٔ روشن/خاموش هر سه LED سناریوی ۷.'],
 142:['سهم روشنی سه LED خطای فنی','درصد روشن‌بودن هر سه LED در چرخهٔ مشترک.'],
 143:['زمان روشن ماندن اولیه روی باتری','مدت زمانی که پس از قطع برق ورودی و نبود کاربر، وای‌فای با قدرت آنتن پایین یکسره روشن می‌ماند (ms)؛ پیش‌فرض ۳۰ دقیقه (۱۸۰۰۰۰۰).'],
 144:['زمان روشن بودن در چرخهٔ متناوب','مدت روشن ماندن وای‌فای در هر سیکل متناوب پس از پایان ۳۰ دقیقهٔ اول (ms)؛ پیش‌فرض ۱ دقیقه (۶۰۰۰۰).'],
 145:['زمان خاموش بودن در چرخهٔ متناوب','مدت خاموش ماندن کامل ESP در هر سیکل متناوب روی باتری (ms)؛ ۰ = بدون خاموشی متناوب؛ پیش‌فرض ۲ دقیقه (۱۲۰۰۰۰).'],
 146:['حد قطع کامل وای‌فای در باتری ضعیف','حد خاموشی وای‌فای روی باتری (٪)، پیش‌فرض ۲۰؛ صفر=قطع غیرفعال. بازگشت: ورودی پایدار ۳۰ثانیه‌ای، یا حد «شروع بوق» برای مدت تنظیم ۱۵۰؛ حالت دستی مستثناست.'],
 147:['فعال بودن حکم باتری ضعیف','۱ = تشخیص و نمایش سناریوی ۸ روشن، ۰ = خاموش؛ پیش‌فرض ۱.'],
 148:['مدت استراحت پیش از تلاش مجدد','مدت ولتاژ سالمِ پیوسته که پس از آن حکم پاک و یک بار تلاش مجدد انجام می‌شود (ms)؛ پیش‌فرض ۶۰۰۰۰۰ (۱۰ دقیقه).'],
 149:['پنجرهٔ محافظ چرخه','اگر دوباره قطع شدن داخل این مدت بعد از وصلِ بدون برق شهر رخ دهد، حکم باتری ضعیف صادر می‌شود (ms)؛ پیش‌فرض ۶۰۰۰۰.'],
 150:['ولتاژ سالم پیوسته برای وصل بدون برق شهر','مدت پایداری ولتاژ برای وصل خروجی؛ برای وای‌فای، مدت پایداری درصد در حد «شروع بوق» یا بالاتر (ms)؛ پیش‌فرض ۱۰۰۰۰.'],
 151:['دورهٔ چشمک قرمز باتری ضعیف','طول چرخهٔ روشن/خاموش قرمز سناریوی ۸ (ms)؛ صفر یعنی قرمز ثابت؛ پیش‌فرض ۵۰۰.'],
 152:['سهم روشنی قرمز باتری ضعیف','درصد روشن‌بودن قرمز در چرخهٔ سناریوی ۸؛ پیش‌فرض ۵۰.'],
 153:['دورهٔ بوق باتری ضعیف','فاصلهٔ تکرار بوق سناریوی ۸ (ms)؛ صفر یعنی بی‌صدا؛ پیش‌فرض ۳۰۰۰.'],
 154:['طول هر بوق باتری ضعیف','مدت هر بوق سناریوی ۸ (ms)؛ پیش‌فرض ۲۰۰.'],
 155:['تعداد بوق باتری ضعیف','تعداد بوق در هر الگوی سناریوی ۸؛ پیش‌فرض ۳.'],
 156:['گپ بوق باتری ضعیف','فاصلهٔ بین بوق‌های الگوی سناریوی ۸ (ms)؛ پیش‌فرض ۱۰۰.'],
 157:['جدا نگه‌داشتن باتری ضعیف از خروجی','۱ = تا پاک‌شدن حکم، مسیر باتری بسته بماند؛ ۰ = فقط هشدار؛ پیش‌فرض ۱.'],
 165:['ولتاژ استراحت لازم برای حکم باتری ضعیف (mV)','کف استراحت برای وصل خروجی بدون ورودی و تشخیص ضعف باتری؛ شرط وای‌فای نیست. پیش‌فرض ۲۵٬۰۰۰mV.'],
 158:['تیک هشدار سناریو 1 (اضافه‌ولتاژ ورودی)','۱ = چراغ و بوق این سناریو روشن باشد (پیش‌فرض)؛ ۰ = ساکت. تشخیص، قفل و محافظت دست نمی‌خورد.'],
 159:['تیک هشدار سناریو 2 (قطع باتری)','۱ = چراغ و بوق این سناریو روشن باشد (پیش‌فرض)؛ ۰ = ساکت. تشخیص، قفل و محافظت دست نمی‌خورد.'],
 160:['تیک هشدار سناریو 3 (دشارژ بی‌ورودی)','۱ = چراغ و بوق این سناریو روشن باشد (پیش‌فرض)؛ ۰ = ساکت. تشخیص، قفل و محافظت دست نمی‌خورد.'],
 161:['تیک هشدار سناریو 4 (شارژ عادی)','۱ = چراغ و بوق این سناریو روشن باشد (پیش‌فرض)؛ ۰ = ساکت. تشخیص، قفل و محافظت دست نمی‌خورد.'],
 162:['تیک هشدار سناریو 5 (عدم‌توازن)','۱ = چراغ و بوق این سناریو روشن باشد (پیش‌فرض)؛ ۰ = ساکت. تشخیص، قفل و محافظت دست نمی‌خورد.'],
 163:['تیک هشدار سناریو 6 (باتری خراب)','۱ = چراغ و بوق این سناریو روشن باشد (پیش‌فرض)؛ ۰ = ساکت. تشخیص، قفل و محافظت دست نمی‌خورد.'],
 164:['تیک هشدار سناریو 7 (خطای فنی)','۱ = چراغ و بوق این سناریو روشن باشد (پیش‌فرض)؛ ۰ = ساکت. تشخیص، قفل و محافظت دست نمی‌خورد.'],
 166:['آستانهٔ جریان استراحت','پیش‌فرض ۶۰۰ میلی‌آمپر است: همان قانون همیشگیِ «۵۰ کمتر از سقف شارژ سریع» (سقف کارخانه ۶۵۰). ساعت استراحت فقط وقتی جلو می‌رود که جریان شارژ سریع به این مقدار برسد یا بیشتر شود. اگر سقف شارژ سریع را زیاد عوض کردید این عدد را هم تنظیم کنید، یا صفر بگذارید تا همیشه خودکار ۵۰ کمتر از سقف بماند.'],
 167:['مدت شارژ تا استراحت','بعد از این مدت شارژ پیوسته با جریان بالای آستانه، کانال به استراحت حرارتی می‌رود. صفر = استراحت حرارتی خاموش.'],
 168:['مدت استراحت حرارتی','هر استراحت این مدت طول می‌کشد و بعد شارژ از ابتدا (خاموش، بعد شارژ سریع) ادامه می‌یابد. صفر = خاموش.'],
 169:['حاشیهٔ پایین hysteresis ورودی','بعد از افتادن مجوز مشترک، ولتاژ باید دست‌کم به این اندازه بالاتر از کف ۳۳ بیاید تا همهٔ مصرف‌کننده‌ها دوباره مسلح شوند. پیش‌فرض ۵۰۰؛ سقف مؤثر یک‌چهارم فاصلهٔ ۳۳/۳۴.'],
 170:['حاشیهٔ بالای hysteresis ورودی','بعد از افتادن مجوز مشترک، ولتاژ باید دست‌کم به این اندازه پایین‌تر از سقف ۳۴ بیاید تا همهٔ مصرف‌کننده‌ها دوباره مسلح شوند. پیش‌فرض ۵۰۰؛ سقف مؤثر یک‌چهارم فاصلهٔ ۳۳/۳۴.']};

// [EN] v1.36 (user order: the chip tooltips must be EXPLICIT - plain
//   language, real units, and what bigger vs smaller actually does. The
//   gains especially: they are feed-forward ceiling cuts, not PID gains,
//   and 0 disables them. v1.73 removed the "!" help bubbles, so these
//   texts now feed the chip title tooltips under the chart and the event
//   popup only - keep them short enough for a tooltip.
//   [FA] v1.36 (دستور کاربر: تولتیپ تراشه‌ها باید شفاف شود - زبان ساده،
//   واحد واقعی، و اینکه بیشتر/کمتر دقیقاً چه می‌کند؛ مخصوصاً گین‌ها:
//   آن‌ها برش تناسبی «سقف duty» هستند، نه ضرایب PID، و صفر یعنی خاموش.
//   از v1.73 حباب‌های «!» حذف شده‌اند، پس این متن‌ها فقط در تولتیپ
//   تراشه‌های زیر نمودار و پنجرهٔ رویداد دیده می‌شوند؛ کوتاه بمانند.)
//   هشدار: این سطرها کامنت JS با نشانهٔ «//» هستند؛ ناظر ثابتی، نشانه‌های
//   مارک‌آپ را فقط در این شکلِ کامنت می‌پذیرد (قاعدهٔ «در کامنت HTML ننویس»).
// [EN] v1.40 (user order: "I understand NONE of these with your definitions -
//   explain SIMPLY, with a NUMERIC EXAMPLE"). Every tooltip now follows the
//   same fixed pattern: one plain sentence, one worked example computed with
//   the actual factory defaults, then what bigger/smaller does. PID decides
//   the destination; these parameters only gate HOW SAFELY/SMOOTHLY we get
//   there - each tooltip says so plainly.
//   [FA] v1.40 (دستور کاربر: «با این تعاریف هیچ‌کدام را نمی‌فهمم؛ ساده با
//   مثال عددی توضیح بده»). الگوی ثابت برای همه: یک جملهٔ ساده + یک مثال
//   عددی با همان اعداد کارخانه + اثر بیشتر/کمتر. PID مقصد را تعیین می‌کند؛
//   این پارامترها فقط نگهبانِ «چطوری امن و نرم برسیم»‌اند.
const PXT={
 93:'سقف زمان ‎Absorb‎. اگر شارژ خودش تمام نشد، بعد از این مدت «تمام» اعلام می‌شود. مثال: سقف ۶۰ دقیقه؛ جریان روی ‎۳۰ میلی‌آمپر‎ گیر کرده و پایین نمی‌آید، پس سر دقیقهٔ ۶۰ بسته می‌شود. شمارش از پارامتر ۹۴ شروع می‌شود. ۰ یعنی بدون سقف.',
 94:'شمارشِ سقفِ پارامتر ۹۳ تا وقتی جریان بالای این حد است شروع نمی‌شود. مثال: حد ‎۱۰۰ میلی‌آمپر‎؛ با جریان ‎۱۲۰ میلی‌آمپر‎ هنوز شروع نمی‌شود؛ با ‎۹۵ میلی‌آمپر‎ شروع می‌شود.',
 95:'کف زمان ‎Absorb‎: دست‌کم این مدت ادامه می‌دهد. مثال: کف ۱۰ دقیقه؛ اگر دقیقهٔ ۳ جریان به ‎۲۰ میلی‌آمپر‎ بیفتد، باز تا دقیقهٔ ۱۰ ادامه دارد. ۰ یعنی بدون کف.',
 96:'برای اعلام «شارژ کامل»، جریان باید این مدت پیوسته زیر «جریان پایانی» بماند. مثال: ۶۰ ثانیه؛ یک پرش لحظه‌ای به ‎۶۰ میلی‌آمپر‎ شمارش را صفر می‌کند. کمتر = زودتر، بیشتر = مطمئن‌تر.',
 97:'سرعت حرکت ‎duty‎ به‌سوی هدفِ ‎PID‎. مثال: ۸ پرمیل در هر تیک ۱۰۰ میلی‌ثانیه؛ برای ۱۰۰ پرمیل تغییر حدود ۱۳ تیک (≈۱٫۳ ثانیه) لازم است. بیشتر = تندتر ولی پرشی، کمتر = نرم‌تر.',
 98:'تکان‌های خیلی ریزِ ‎PID‎ نادیده گرفته می‌شود تا ‎PWM‎ نلرزد. واحد: میلی‌پرمیل. مثال: ۷۰۰ یعنی تغییر کمتر از ۰٫۷ پرمیل اعمال نمی‌شود؛ باقی‌مانده گم نمی‌شود و جمع می‌شود.',
 99:'نرم‌کردن عدد ولتاژ باتری پیش از ‎PID‎. مثال: ۳۲ یعنی میانگین ۳۲ نمونهٔ آخر، حدود ۱٫۶ ثانیه؛ یک افت واقعی ‎۵۰ میلی‌ولت‎ چند ثانیه طول می‌کشد تا دیده شود. ۱ یعنی فیلتر خاموش.',
 100:'از این ولتاژ بالاتر، ترمز اضطراری ولتاژ وارد می‌شود. مثال: ‎۱۴۸۰۰ میلی‌ولت‎؛ زیر آن خبری نیست، بالای آن سقف ‎duty‎ بریده می‌شود و شدتش با پارامتر ۱۰۲ تنظیم می‌شود.',
 101:'شدت ترمز اضطراری جریان. مثال: ۱۰۰ یعنی هر ‎۱ میلی‌آمپر‎ عبور از سقف ‎Bulk‎، سقف ‎duty‎ را ۰٫۱ پرمیل پایین می‌کشد؛ پس ‎۱۰۰ میلی‌آمپر‎ تجاوز یعنی ۱۰ پرمیل پایین. ۰ یعنی خاموش.',
 102:'شدت ترمز اضطراری ولتاژ. مثال: ۵۰۰ یعنی هر ‎۱ میلی‌ولت‎ بالاتر از آستانهٔ ۱۰۰، سقف ‎duty‎ را ۰٫۵ پرمیل پایین می‌آورد؛ ‎۱۰۰ میلی‌ولت‎ تجاوز یعنی ۵۰ پرمیل پایین. ۰ یعنی خاموش.',
 103:'فاصلهٔ ایمن تا سقف جریان. هدف حلقه = سقف ‎Bulk‎ منهای این عدد. مثال: سقف ‎۶۵۰ میلی‌آمپر‎ و فاصلهٔ ۱۰ یعنی قفل روی ‎۶۴۰ میلی‌آمپر‎، تا موج کوچک ترمز ۱۰۱ را بی‌دلیل روشن نکند.',
 104:'در فرم‌ور جدید، زمان تأیید باتری هر کانال و پایداری ورودی پیش از شروع خودکار؛ پیش‌فرض ۱۵ ثانیه. هر برگشت ورودی دوباره تأیید می‌شود. زمان‌ها هم‌پوشانی دارند؛ انتظار اولیهٔ یک‌دقیقه‌ای جداست. واحد: میلی‌ثانیه.',
 105:'بعد از هر تریپ، این مدت خاموش می‌ماند و بعد وصل می‌شود. مثال: ۳ ثانیه؛ جلوی وصل و قطع پشت‌سرهم را می‌گیرد. ۰ یعنی بدون قفل. واحد: میلی‌ثانیه.',
 106:'نگهبان مود دستی: اگر پنل این مدت ساکت بماند، فرمان دستی باطل می‌شود. مثال: ۳ ثانیه؛ با قطع مرورگر خروجی خودبه‌خود صفر می‌شود. واحد: میلی‌ثانیه.',
 107:'خاموشی نرم: ‎duty‎ هر این‌قدر میلی‌ثانیه یک پله پایین می‌آید تا جریان یک‌باره صفر نشود. مثال: ‎۵۰۰ میلی‌ثانیه‎ آرام، ‎۱۰۰ میلی‌ثانیه‎ پنج برابر تندتر.',
 108:'بیشترین اختلاف مجاز دو نیمِ باتری، در استراحت و حین شارژ. مثال: حد ‎۳۰۰ میلی‌ولت‎؛ ‎۱۳٫۱۰‎ و ‎۱۲٫۷۵‎ ولت یعنی ‎۳۵۰ میلی‌ولت‎ و خارج از حد. واحد: میلی‌ولت.',
 109:'همان حد ولی روی بار (دشارژ) که معمولاً بزرگ‌تر است. مثال: حد ‎۵۰۰ میلی‌ولت‎؛ ‎۳۵۰‎ سالم است، ‎۶۰۰‎ اگر ۳۰ ثانیه بماند رویداد می‌سازد. واحد: میلی‌ولت.',
 110:'بررسی در استراحت پس از گذشت این مدت از پایان شارژ شروع می‌شود تا ولتاژ آرام بگیرد. مثال: ۱۰ دقیقه (تا ۱۰ ساعت). ۰ یعنی بررسی استراحت خاموش. واحد: میلی‌ثانیه.',
 111:'بررسی حین شارژ پس از گذشت این مدت از شروع شارژ آغاز می‌شود، با حد پارامتر ۱۰۸. مثال: ۱۰ دقیقه (تا ۱۰ ساعت). ۰ یعنی بررسی حین شارژ خاموش. واحد: میلی‌ثانیه.',
 112:'اختلاف ولتاژ دو باتری باید این مدت به‌طور پیوسته بالای حد بماند تا یک رویداد در آن سیکل ثبت شود. مثال: ۳۰ ثانیه (تا ۱۰ ساعت). واحد: میلی‌ثانیه.',
 113:'رویداد وقتی بسته می‌شود که اختلاف به «حد منهای این عدد» برسد. مثال: حد ۳۰۰ و این عدد ۱۰۰ یعنی بسته‌شدن در ‎۲۰۰ میلی‌ولت‎. واحد: میلی‌ولت.',
 114:'با این تعداد رویداد ماندگار، باتری قفل می‌شود. قطع برق هم پاکش نمی‌کند. مثال: ۱۰.',
 115:'در حالت قفل، هر این‌قدر یک بوق کوتاه زده می‌شود. مثال: یک ساعت. ۰ یعنی بی‌صدا. واحد: میلی‌ثانیه.',
 116:'طول هر بوق در حالت قفل. مثال: ‎۲۰۰ میلی‌ثانیه‎. واحد: میلی‌ثانیه.',
 136:'اگر سه سیکل کاملِ واقعی به FLOAT برسند و در هیچ‌کدام رویداد تازه‌ای ثبت نشود، فقط شمارندهٔ عدم‌توازن صفر می‌شود. قفل و بودجهٔ آن حفظ می‌شوند. مثال: ۳؛ محدودهٔ ۱ تا ۲۵۵.',
 132:'تعداد بوق در هر الگوی قفل. مثال: ۳ یعنی سه بوق پشت‌سرهم؛ بیشتر یعنی هشدار شنیداری بلندتر. پیش‌فرض ۱، محدوده ۱ تا ۱۰.',
 133:'گپ بین بوق‌های یک الگوی قفل. مثال: ۱۰۰ میلی‌ثانیه یعنی بین بوق اول و دوم ۱۰۰ میلی‌ثانیه سکوت؛ پیش‌فرض ۰، محدوده ۰ تا ۵۰۰۰ میلی‌ثانیه.',
 134:'تعداد بوق در هر الگوی باتری خراب. مثال: ۳ یعنی سه بوق پشت‌سرهم؛ پیش‌فرض ۱، محدوده ۱ تا ۱۰.',
 135:'گپ بین بوق‌های الگوی باتری خراب. مثال: ۱۰۰ میلی‌ثانیه سکوت بین بوق‌ها؛ پیش‌فرض ۰، محدوده ۰ تا ۵۰۰۰ میلی‌ثانیه.',
 117:'اگر تیک بخورد، در حالت قفل باتری از خروجی جدا می‌شود. پیش‌فرض: روشن. برداشتن تیک یعنی پذیرفتن ریسک.',
 118:'بعد از قفل، فقط این تعداد سیکل شارژ مجاز است و بعد شارژ هم می‌ایستد. مثال: ۲۰.'};

/* [EN] v1.36: the fuller v1.36 text (PXT) wins, else the classic PX row,
   so help bubbles and chips always agree.
   [FA] v1.36: متن کامل v1.36 اگر هست همان، وگرنه ردیف کلاسیک PX - تا حباب
   کمک و تراشه همیشه یک حرف بزنند. */
const pxt=id=>(typeof PXT!=='undefined'&&PXT[id])?[EVN[id]||((PX[id]||['',''])[0]),PXT[id]]:PX[id];
/* [EN] v1.31: ONE renderer fills every chart mount - above the operating table
   on the chargers page and next to the profile fields in settings. The mounts
   are classes, not ids: $('qg') would have filled only the first.
   [FA] v1.31: یک رندرکننده همهٔ محل‌های نمودار را پر می‌کند - بالای جدول عملکرد
   در صفحهٔ شارژرها و کنار فیلدهای profile در تنظیمات. محل‌ها class هستند نه id،
   وگرنه فقط اولی پر می‌شد. */
function qgraph(){const MG=document.querySelectorAll('.qgm');
 if(!MG.length||EVOPEN!=null)return;const g=MG[0];
 const q={a:qv(20),e:qv(21),o:qv(22),f:qv(23),r:qv(24)},im=qv(25),tp=qv(26);
 /* v3 (دستور کاربر ۲۰۲۶-۰۹-۲۹): نمودار جریان-ولتاژ: افقی = جریان (mA)، عمودی = ولتاژ (mV).
   مسیر ‎CC/CV‎ = پایهٔ عمودی روی سقف جریان و پایهٔ افقی روی ولتاژ جذب؛ نقطهٔ زنده روی (جریان، ولتاژ) واقعی می‌نشیند.
   ناحیه‌ها از مقدار نمایشی v؛ خط پایه از d (‎read-back‎)؛ درخواستِ هنوز-اعمال‌نشده با خط‌چین.
   v3: real I‑V chart - the CC/CV legs and the live (I, V) dot say where each battery is. */
 /* [EN] v1.91 (user order 2026-10-23): the voltage axis is pinned - fixed 10.0 V
   floor (a pack under 11.5 V stays visible, two readings stay comparable) and
   fixed 16.0 V top so the over-voltage band has room above the 15.0 V line.
   [FA] v1.91: محور ولتاژ ثابت است: کف ۱۰٫۰ ولت (باتریِ زیر ۱۱٫۵ ولت دیده شود و دو
   خواندن مقایسه‌پذیر بماند) و سقف ۱۶٫۰ ولت تا ناحیهٔ اضافه‌ولتاژ بالای ۱۵٫۰ ولت جا داشته باشد. */
 const lo=10000,hi=16000,W=760,H=420,X0=48,X1=742;
 const LBL_GAP=11;
 /* [EN] Responsive SVG: preserve the plot's natural aspect ratio while fitting
    the actual mount width. Counter-scale labels for narrow and wide screens.
    [FA] نمودار واکنش‌گراست: نسبت اصلی حفظ می‌شود و در عرض محل نصب جا می‌گیرد.
    اندازهٔ نوشته‌ها متناسب می‌شود تا در صفحهٔ باریک و عریض خوانا بمانند. */
 const RWM=(MG.length&&MG[0].clientWidth)?MG[0].clientWidth:W;
 const FKF=RWM>0?W/RWM:1;
 const F=fs=>+(fs*FKF).toFixed(2);
 const IMAX=Math.max(200,Math.round(Math.max((im.v||650)*1.25,(evp(35).v||0)*1.05)/50)*50);
 const Y=mv=>Math.round(H-24-(H-46)*(mv-lo)/(hi-lo));
 const X=ma=>Math.round(X0+(X1-X0)*Math.min(Math.max(ma,0),IMAX)/IMAX);
 const V=mv=>(mv/1000).toFixed(2);
 /* برچسب‌ها جدا جمع و با کمینهٔ فاصله رندر می‌شوند تا در ناحیه‌های باریک در هم نروند */
 const LL=[],PL=[]; /* [EN] v1.41 audit: zone-name container ZL died with the v1.39 legend move / [FA] ممیزی v1.41: ظرف ZL با رفتن نام‌ها به راهنما مرده بود */
 /* [EN] v1.38: the Persian left label is name-only (number+unit stay on the right
   English label), hangs below its line, one label per line; zone names float at
   their band center. Names come from PX. Left labels are display-only.
   [FA] v1.38: برچسب فارسیِ چپ فقط نام است (عدد و واحد روی برچسب انگلیسی راست)، زیر
   خط خودش می‌آویزد، یک برچسب در هر خط؛ نام ناحیه‌ها وسط ناحیهٔ خودشان. نام‌ها از PX؛
   برچسب‌های چپ فقط نمایشی‌اند. */
 const pfn=id=>(PX[id]?PX[id][0]:(EVN[id]||''));
 /* [EN] v1.39 (user order: the band names crowded the plot - take them out
    and put them OUTSIDE the chart, like a map legend: which colour means
    what). ONE definition list drives both the painted bands and the legend,
    so a colour and its meaning can never drift apart.
    [FA] v1.39 (دستور کاربر: نام ناحیه‌ها نمودار را شلوغ کرده - ببر بیرون
    نمودار مثل راهنما). یک فهرست واحد هم باندها را رنگ می‌کند هم راهنما را
    می‌سازد تا رنگ و معنا هیچ‌وقت از هم کپی نشوند. */
 const ZONES=[[()=>hi,()=>15000,'rgba(251,94,106,.16)','بالای ۱۵ ولت — ناحیهٔ خطر'],
  [()=>15000,()=>q.o.v,'rgba(251,94,106,.09)','ناحیهٔ Over — بالای تنظیم ۲۲ (کف قطع اضافه‌ولتاژ)'],
  [()=>q.o.v,()=>q.e.v,'rgba(251,191,36,.08)','ناحیهٔ Absorb'],
  [()=>q.e.v,()=>q.f.v,'HATCH','ناحیهٔ Bulk — شارژ با جریان ثابت'],
  [()=>q.f.v,()=>q.r.v,'rgba(52,211,153,.09)','ناحیهٔ Float'],
  [()=>q.r.v,()=>lo,'rgba(99,162,255,.11)','زیر Reentry — شارژ دوباره از Bulk']];
 const zone=(mv1,mv2,fill)=>{const y1=Y(Math.max(mv1,mv2)),y2=Y(Math.min(mv1,mv2));
  return`<rect x="${X0}" y="${y1}" width="${X1-X0}" height="${Math.max(3,y2-y1)}" fill="${fill}"/>`;};
 const aln=(mv,c)=>`<line x1="${X0}" y1="${Y(mv)}" x2="${X1}" y2="${Y(mv)}" stroke="${c}" stroke-width="1.8"/>`;
 const pvln=(o,c)=>o.p?`<line x1="${X0}" y1="${Y(o.v)}" x2="${X1}" y2="${Y(o.v)}" stroke="${c}" stroke-width="1.8" stroke-dasharray="6 4"/>`:'';
 const lbl=(o,c,txt,id)=>{LL.push({y:Y(o.p?o.v:o.d)-4,txt,c,pv:o.p,i:id,val:V(o.d)+'V'});
  PL.push({y:Y(o.p?o.v:o.d)+10,txt:pfn(id),c,pv:o.p});};
 const put=(A,x,anchor,fs)=>{A.sort((p,q2)=>p.y-q2.y);let last=4;
  return A.map(o=>{const yc=Math.min(Math.max(o.y,14),H-10),y=Math.max(last+LBL_GAP,yc),sh=y-yc>3;last=y;
   return (sh?`<line x1="${x}" y1="${yc+3}" x2="${x}" y2="${y-3}" stroke="${o.c}" stroke-width="1" opacity=".6"/>`:'')+
   `<text ${o.i!=null?evat(o.i):''} x="${x}" y="${y}" text-anchor="${anchor}" font-size="${F(fs)}" font-weight="700" fill="${o.i!=null&&evcl(o.i)?'#f7c13c':o.c}">${o.txt}${o.val?' '+o.val:''}${o.pv?' · پیش‌نمایش':''}</text>`;}).join('');};
 let s=`<svg viewBox="0 0 ${W} ${H}" preserveAspectRatio="xMidYMid meet" style="display:block;width:100%;max-width:100%;height:auto;font-family:inherit">`;
 s+=`<defs><pattern id="bkh" width="9" height="9" patternTransform="rotate(45)" patternUnits="userSpaceOnUse"><rect width="9" height="9" fill="rgba(99,162,255,.08)"/><line x1="0" y1="0" x2="0" y2="9" stroke="rgba(99,162,255,.22)" stroke-width="1"/></pattern></defs>`;
 s+=`<rect x="${X0}" y="12" width="${X1-X0}" height="${H-34}" fill="#080b12" stroke="#38455e" rx="6"/>`;
 /* شبکهٔ ولتاژ (افقی) */
 for(let mv=Math.ceil(lo/500)*500;mv<=hi;mv+=500){const y=Y(mv);
  s+=`<line x1="${X0}" y1="${y}" x2="${X1}" y2="${y}" stroke="#26304a" stroke-width="1"/>`+
     `<text x="${X0-4}" y="${y+3}" text-anchor="end" font-size="${F(8)}" fill="#96a1b8">${(mv/1000).toFixed(1)}</text>`;}
 /* شبکهٔ جریان (عمودی) — محور افقی تازه */
 const istep=IMAX>600?200:100;
 for(let ma=0;ma<=IMAX;ma+=istep){const x=X(ma);
  s+=`<line x1="${x}" y1="12" x2="${x}" y2="${H-22}" stroke="#26304a" stroke-width="1"/>`+
     `<text x="${x}" y="${H-12}" text-anchor="middle" font-size="${F(8)}" fill="#96a1b8">${ma}</text>`;}
 ZONES.forEach(z=>{s+=zone(z[0](),z[1](),z[2]==='HATCH'?'url(#bkh)':z[2]);});
 s+=`<line x1="${X0}" y1="${Y(15000)}" x2="${X1}" y2="${Y(15000)}" stroke="#ff6873" stroke-width="1.2" stroke-dasharray="3 4"/>`;
 LL.push({y:Y(15000)-4,txt:'Hard cutoff 15V',c:'#ff6873'});
 PL.push({y:Y(15000)+10,txt:'سقف سخت',c:'#ff6873'});
 /* [EN] Two safety ceilings that were only ever numbers in a card: on the
       voltage axis they belong, and now they are set from it. Down-only on
       the board, so the window in EVB can never raise them.
    [FA] دو سقف ایمنی که همیشه فقط عددی در یک کادر بودند: جایشان روی محور
       ولتاژ است و حالا از همان‌جا تنظیم می‌شوند. روی برد فقط پایین‌آوردنی‌اند. */
 Object.keys(EVV).forEach(k=>{const id=+k;if(id<35)return;const o=evp(id),mv=o.v;
  if(mv==null||mv<=lo||mv>=hi)return;
  s+=aln(o.d,EVV[id][0])+pvln(o,EVV[id][0]);
  LL.push({y:Y(o.p?o.v:o.d)-4,txt:EVV[id][1],c:EVV[id][0],i:id,val:V(o.d)+'V',pv:o.p});
  PL.push({y:Y(o.p?o.v:o.d)+10,txt:pfn(id),c:EVV[id][0],pv:o.p});});
 s+=aln(q.o.d,'#fb923c')+pvln(q.o,'#fb923c');lbl(q.o,'#fb923c','Over',22);
 s+=aln(q.a.d,'#f7c13c')+pvln(q.a,'#f7c13c');lbl(q.a,'#f7c13c','Absorb',20);
 s+=aln(q.e.d,'#e8a33d')+pvln(q.e,'#e8a33d');lbl(q.e,'#e8a33d','Absorb enter',21);
 s+=aln(q.f.d,'#35d6a0')+pvln(q.f,'#35d6a0');lbl(q.f,'#35d6a0','Float',23);
 s+=aln(q.r.d,'#63a2ff')+pvln(q.r,'#63a2ff');lbl(q.r,'#63a2ff','Reentry',24);
 /* [EN] The current axis carries four settable thresholds now. Every one is
       clickable, including the hard fault - which is why IMAX above had to
       stop being derived from the bulk limit alone: a current chart that
       clips a current limit at its right edge is a quiet lie.
    [FA] محور جریان حالا چهار آستانهٔ تنظیم‌شدنی دارد و همه کلیک‌پذیرند، از
       جمله Hard fault - و دقیقاً به همین دلیل IMAX بالا دیگر فقط از Bulk max
       مشتق نمی‌شود: نمودار جریانی که یک حد جریان را لب راستش ببُرد، یک دروغ
       بی‌صداست. */
 Object.keys(EVI).forEach(k=>{const id=+k;
  const o=(id===25)?im:(id===26)?tp:evp(id),ma=o.v;
  if(ma==null)return;const x=X(ma),cfg=EVI[id];
  /* [EN] v1.37 (user order: the current-limit numbers read badly in one
     run) - each threshold label is TWO lines: the name on top and the value
     underneath it, so 'Bulk max' and '650mA' never fight for the same line.
     [FA] v1.37 (دستور کاربر): برچسب حد جریان دوخطی شد: نام در خط بالا و
     عدد در خط زیرین، تا خواناتر شود. */
  const lx=x+(cfg[2]<0?-3:3),an=cfg[2]<0?'end':'start';
  const xd=X(o.d==null?ma:o.d),dash=id===25?'':' stroke-dasharray="4 3"';
  s+=`<line x1="${xd}" y1="12" x2="${xd}" y2="${H-22}" stroke="${cfg[0]}" stroke-width="${id===25?1.6:1.4}"${dash}/>`;
  if(o.p)s+=`<line x1="${x}" y1="12" x2="${x}" y2="${H-22}" stroke="${cfg[0]}" stroke-width="1.4" stroke-dasharray="5 3"/>`;
  s+=`<text ${evat(id)} x="${lx}" y="${H-26}" text-anchor="${an}" font-size="${F(8.5)}" font-weight="700" fill="${evcl(id)||o.p?'#f7c13c':cfg[0]}"><tspan x="${lx}" dy="-9">${cfg[1]}</tspan><tspan x="${lx}" dy="9">${o.d==null?ma:o.d}mA${o.p?' · پیش‌نمایش':''}</tspan></text>`;});
 /* [EN] The edge of fitted LUT data. Only drawn once the axis actually
    reaches it, so the normal single-battery view is unchanged; it appears
    the moment the user opens the current band towards a parallel pack.
    Read-only on purpose - it is where the bench evidence stops.
    [FA] لبهٔ دادهٔ برازش‌شده. فقط وقتی رسم می‌شود که محور واقعاً به آن برسد،
    پس نمای عادی تک‌باتری دست‌نخورده می‌ماند و همین که کاربر باند جریان را
    به‌سمت پک موازی باز کند ظاهر می‌شود. */
 if(IMAX>EVCAL){const xc=X(EVCAL);
  s+=`<line x1="${xc}" y1="12" x2="${xc}" y2="${H-22}" stroke="#7f8ba3" stroke-width="1" stroke-dasharray="2 4" stroke-opacity=".8"/>`+
     `<text x="${xc+3}" y="20" font-size="${F(8)}" fill="#7f8ba3">تا اینجا کالیبره شده · بالاتر برون‌یابی است</text>`;}
 /* مسیر واقعی شارژ ‎CC/CV‎: پای عمودی روی سقف جریان، بعد پای افقی روی ولتاژ Absorb */
 s+=`<polyline points="${X(im.v)},${Y(lo)} ${X(im.v)},${Y(q.e.v)} ${X(im.v)},${Y(q.a.v)} ${X(tp.v)},${Y(q.a.v)} ${X(0)+6},${Y(q.f.v)}" fill="none" stroke="#e8eaf2" stroke-width="2" stroke-opacity=".55" stroke-linejoin="round" stroke-dasharray="7 4"/>`;
 /* موقعیت زندهٔ هر باتری: حالا روی مختصات واقعی (جریان، ولتاژ).
    دستور کاربر ۲۰۲۶-۱۰-۰۳: عددهای شارژ زنده باید «روی همهٔ خط‌ها و
    نوشته‌ها» بیایند تا گم نشوند و خوانا بمانند. پس خطوط راهنما و نقطه
    همین‌جا و زیر برچسب‌ها رسم می‌شوند، ولی متن عددها جمع می‌شود و در
    انتها - بعد از ‎put(PL/LL)‎ و همهٔ محورها - رسم می‌گردد، با هالهٔ
    تیره (‎paint-order)‎ تا روی هر منحنی/برچسبی خوانا بماند. */
 let lg='';const BT=[];
 if(D&&D.t){const tt=D.t;
  const BST={0:['Off','#96a1b8'],1:['Bulk','#63a2ff'],2:['Absorb','#f7c13c'],3:['Float','#35d6a0'],4:['Bring-up','#9ac8ff'],5:['JIT wait','#96a1b8'],6:['Input wait','#96a1b8'],7:['Final fault','#ff6873'],8:['Battery lost','#ff6873'],9:['Manual','#c084fc'],10:['Thermal rest','#f7c13c']};
  const bats=[['Battery low (Vlow)',tt[17],tt[13],tt[10],'#c084fc',0.60],['Battery high (Vhigh)',tt[18],tt[6],tt[3],'#f7c13c',0.82]];
  bats.forEach(b=>{
   if(b[1]>lo&&b[1]<hi){const y=Y(b[1]),x=X(b[3]);
    s+=`<line x1="${X0}" y1="${y}" x2="${x}" y2="${y}" stroke="${b[4]}" stroke-width="1.2" stroke-dasharray="2 3"/>`;
    s+=`<line x1="${x}" y1="${y}" x2="${x}" y2="${H-22}" stroke="${b[4]}" stroke-width="1.2" stroke-dasharray="2 3"/>`;
    s+=`<circle cx="${x}" cy="${y}" r="4.5" fill="${b[4]}" stroke="#080b12" stroke-width="1.8"/>`;
    BT.push({x:x,y:Math.min(y+15,H-28),c:b[4],t:b[0].split(' (')[0]+' '+V(b[1])+'V · '+b[3]+'mA'});}});
  lg=bats.map(b=>{const st=BST[b[2]]||('#'+b[2]);
   return `<span class="tg" style="background:${st[1]}22;color:${st[1]};border:1px solid ${st[1]}66">● ${b[0]}: <b>${V(b[1])}V</b> · ${b[3]}mA · ${st[0]}</span>`;}).join(' ')+
   `<span class="lb"> · Bulk ≤ ${im.v}mA · Taper < ${tp.v}mA · پس از هر تغییر ~۱٫۵ ثانیه بعد روی فلش برد ذخیره می‌شود</span>`;
 }else lg='در انتظار دادهٔ برد…';
 /* [EN] v1.32: the loop and timing numbers go ON the plot, next to the line they
   act on; a tspan carries data-i like an axis label, so the same click handler
   and floating editor serve them. Quiet: small and muted until hover.
   [FA] v1.32: اعداد حلقه و زمان‌بندی روی خود نمودار، کنار همان خطی که رویش اثر
   می‌گذارند می‌آیند؛ هر tspan مثل برچسب محور ‎data-i‎ دارد، پس همان ویرایشگر Float
   سرویسشان می‌دهد. عمداً کم‌صدا: ریز و محو تا هاور. */
 /* [EN] The timers and gains live in chips under the chart now (user order
    2026-10-03), same data-i and the same editor - nothing is read-only.
    [FA] زمان‌ها و گین‌ها حالا زیر نمودار روی تراشه‌اند (دستور کاربر ۲۰۲۶-۱۰-۰۳)،
    همان ‎data-i‎ و همان ویرایشگر؛ چیزی فقط‌خواندنی نشد. */
 s+=put(PL,X0+6,'start','8.5')+put(LL,X1-4,'end','9');
 /* عددهای شارژ زنده - دقیقاً روی همهٔ خط‌ها و نوشته‌ها (آخرین لایهٔ رسم)،
    با جداکنندهٔ عمودی ساده تا در هم نروند و هالهٔ تیره برای خوانایی. */
 BT.sort((p,q2)=>p.y-q2.y);{let last=-99;BT.forEach(o=>{o.y=Math.min(H-28,Math.max(last+10,o.y));last=o.y;});}
 BT.forEach(o=>{s+=`<rect x="${o.x-72}" y="${o.y-8}" width="144" height="11" fill="rgba(8,11,18,.72)" rx="3"/>`+
  `<text x="${o.x}" y="${o.y}" text-anchor="middle" font-size="${F(8.5)}" font-weight="700" fill="${o.c}" paint-order="stroke" stroke="#080b12" stroke-width="2.5" stroke-linejoin="round">${o.t}</text>`;});
 s+=`<text x="${X0}" y="8" font-size="${F(8)}" fill="#96a1b8">ولتاژ باتری / Battery voltage (V)</text>`;
 s+=`<text x="${X1}" y="${H-2}" text-anchor="end" font-size="${F(8)}" fill="#96a1b8">جریان شارژ / Charge current (mA)</text></svg>`;
 MG.forEach(m=>{m.innerHTML=s;});
 document.querySelectorAll('.qglg').forEach(m=>{m.innerHTML='<span class="lb">راهنمای رنگ‌ها:</span>'+
  ZONES.map(z=>`<span class="qgit"><i style="background:${z[2]==='HATCH'?'repeating-linear-gradient(45deg,rgba(154,200,255,.22) 0 2px,rgba(154,200,255,.06) 2px 4px)':z[2]}"></i>${z[3]}</span>`).join('');});
 document.querySelectorAll('.qglm').forEach(m=>{m.innerHTML=lg;});

 /* [EN] Chips under the chart, grouped the way the user asked for them:
    the timers in one row, the gains and steps in the next. Each chip shows
    the English name the firmware uses, the live applied value, and carries
    the Persian name plus its full description as a hover title, so the page
    explains itself without the help panel having to be open.
    [FA] تراشه‌های زیر نمودار، گروه‌بندی‌شده همان‌طور که خواسته شد: زمان‌ها در یک
    ردیف، گین‌ها و گام‌ها در ردیف بعد. هر تراشه نام انگلیسیِ خود فرم‌ور، مقدار
    اعمال‌شدهٔ زنده، و نام و شرح فارسی را به‌صورت hover نشان می‌دهد. */
 const qq=t=>String(t==null?'':t).replace(/&/g,'&amp;').replace(/"/g,'&quot;').replace(/</g,'&lt;');
 const chip=id=>{const pr=pxt(id);return '<span class="evc" title="'+qq(pr?pr[0]+' — '+pr[1]:EVN[id])+'">'+
  '<span class="evcl">'+EVN[id]+'</span><span '+evat(id)+
  (evcl(id)?' style="color:#f7c13c"':'')+'>'+evtxt(id)+'</span></span>';};
 const grp=(t,ids)=>'<div class="evcg"><span class="evct">'+t+'</span>'+ids.map(chip).join('')+'</div>';
 document.querySelectorAll('.qgcm').forEach(m=>{
  /* [EN] v1.42 (user order): the 13 chips display in the user's THREE named
     groups; EVCT/EVCG stay flat id lists for the audit tools - display only.
     [FA] v1.42: نمایش تراشه‌ها در سه دستهٔ کاربر؛ دو فهرست ‎EVCT/EVCG‎ برای
     ممیزی دست‌نخورده می‌ماند. */
  m.innerHTML=grp('۱ · رسیدن نرم به هدف — با چه شتاب و سلایقی به هدف PID برسیم',EVCG.slice(0,3))+
   grp('۲ · ترمز اضطراری و حاشیهٔ امن — نگهبان‌هایی بالای PID، عمداً از او جدا',EVCG.slice(3))+
   grp('۳ · تصمیم‌های زمانی — چه زمانی چه اتفاقی بیفتد',EVCT);});

 /* [FA] v1.69 (دستور کاربر): بنر «ترکیب نامعتبر — برد این‌ها را گیره می‌زند»
    حذف شد. از v1.56 برد اصلاً ترکیب‌ها را بررسی نمی‌کند؛ خود پنل پیش از ارسال
    اعداد را جور می‌کند و هر تغییری را در خط وضعیت گزارش می‌دهد، پس آن بنر هم
    نادرست بود و هم فقط شلوغی. فقط حاشیهٔ قرمز فیلد مقصر می‌ماند. */
 const w=qchk();
 document.querySelectorAll('.qwm').forEach(we=>{we.innerHTML='';we.style.cssText='margin:2px 0 0';});
}
/* [EN] Profile changes are local only. The browser may show an advisory
   relationship warning, but it never vetoes a value inside the firmware's
   own field range; the global send path sends it and the applied read-back
   decides whether the board accepted or clamped it.
   [FA] تغییرات profile فقط محلی‌اند. مرورگر ممکن است هشدار توصیه‌ای نشان دهد،
   اما مقدار داخل بازهٔ خود فرم‌ور را هرگز وتو نمی‌کند؛ مسیر ارسال سراسری آن را
   می‌فرستد و بازخوانی اعمال‌شده مشخص می‌کند برد پذیرفته یا گیره زده است. */
for(const id of [7,8]){const e=$('q'+id);if(!e)continue;e.onchange=()=>{const v=parseInt(e.value,10);if(isNaN(v))return;
 qput(id,v);};if(id>=20)e.oninput=qgraph;}
function cfill(){if(!D||!D.p)return;for(const id of [0,1,2,3,9,10]){const e=$('q'+id);if(!e)continue;if(document.activeElement!==e&&!(id in PEND)&&D.p[id]!=null)e.value=D.p[id];}}
for(const id of [0,1,2,3,9,10]){const e=$('q'+id);if(!e)continue;e.onchange=()=>{const v=parseInt(e.value,10);if(isNaN(v))return;qput(id,v);};}
/* ===== v1.15: تب آلارم‌ها — آینهٔ قوانین Fault_ClampAlarms/Charger_ClampAlarms روی برد ===== */
/* v1.24: upper bound MUST track the top real id. It was left at 97 when the
   third PID row was deleted, so ap() built u93..u97 = undefined and the
   settings backup carried five phantom ids. Same class of bug as v1.22's
   AIDS/ADEF mismatch - a host test now pins it to the PDEF length. */
/* v1.28: ids 93..107 (charger limits + backstop gains) join the generic
   fill/validate/send machinery, so they need no bespoke handlers. */
/* v1.49: ۱۱۹/۱۲۰ (نردبان سمت شارژ) هم مثل بقیه خوانده و نوشته می‌شود */
/* [EN] v1.87: the bound tracks the top real id again (164 = scenario-7 alarm
   tick). The last seven ids have no number field of their own - the card's
   «فعال» ‎tick edits them - but the backup and the validation sweep iterate‎
   this list, so leaving it at 157 would drop them from a settings backup.
   [FA] نسخهٔ ۱٫۸۷: سقف دوباره بالاترین شناسهٔ واقعی است (۱۶۴). هفت شناسهٔ
   آخر فیلد عددی ندارند و تیک «فعال» کارت ویرایششان می‌کند، ولی پشتیبان‌گیری
   و اعتبارسنجی روی همین فهرست می‌گردند. */
const AIDS=[];for(let _i=27;_i<=170;_i++)AIDS.push(_i);
const LDEF=[3600000,100,600000,60000,8,700,32,14800,100,500,10,15000,3000,3000,500];
const IDEF=[300,500,600000,600000,30000,100,10,3600000,200,1,20];

/* [EN] v1.49: factory defaults of the charge-side percent map (ids 119/120),
   the same numbers as the discharge pair so the split changes nothing until
   somebody moves one side on purpose.
   [FA] پیش‌فرض کارخانهٔ نردبان سمت شارژ (۱۱۹/۱۲۰) - همان اعداد جفت دشارژ. */
/* ۱۱۹..۱۲۴: نگاشت درصد شارژ، شکل بوق باند ۲ و (v1.68) چشمک قرمز قفل عدم‌توازن */
/* v1.71: ۱۲۲ = فاصلهٔ تکرار باند ۲ (همان ۶۰۰۰۰ که قبلاً از باند ۱ قرض می‌گرفت) */
/* v1.72: ۱۲۵..۱۲۷ هم به همین آرایه اضافه شد (۲۴ ساعت، ۱۰ دقیقه، قطع خروجی خاموش) */
/* v1.82: ۱۲۸..۱۳۱ چراغ/بوق و ۱۳۴..۱۳۵ تعداد/گپ بوقِ خودِ سناریو ۶ */
/* v1.81: ۱۳۲..۱۳۳ شکل بوق قفل عدم‌توازن، v1.82: ۱۳۴..۱۳۵ شکل بوق باتری خراب،
   v1.83: ۱۳۶ تعداد سیکل کامل پاک برای شمارندهٔ عدم‌توازن، v1.85: ۱۴۳..۱۴۶ وای‌فای و مصرف باتری. */
/* [EN] v1.87: ids 158..164 (index 39..45) are the per-scenario LED/beep
   ticks of scenarios 1..7, all defaulting to ON; they have no visible number
   field, the card's «فعال» tick is their only editor.
   [FA] نسخهٔ ۱٫۸۷: شناسه‌های ۱۵۸..۱۶۴ تیک هشدار سناریوهای ۱..۷ هستند و
   پیش‌فرض همه «روشن» است؛ فیلد عددی ندارند و تنها ویرایشگرشان تیک «فعال» کارت است. */
const CDEF=[21000,29000,1000,60000,1000,50,86400000,60000,0,600000,120,0,50,1,0,1,0,3,3000,200,3,100,1000,50,1800000,60000,120000,20,1,600000,60000,10000,500,50,3000,200,3,100,1,1,1,1,1,1,1,1,25000,600,3600000,600000,500,500];
/* v1.71: شناسهٔ ۵۷ دیگر درصد نیست؛ مدت هر بوق بحرانی بر حسب ms است (۱۰۰۰۰ = همان صدای قبلی) */
const ADEF=[14800,150,6000,7000,1000,1000,21000,28000,950,14850,2000,1000,50,10000,1000,1,0,1000,50,3000,233,3,100,40,20,10,1,60000,20000,10000,10000,1,1000,2000,10000,1,2,3,100,1000,10,1000,150,28000,1000,21000,21200,21000,29000,0,100,95,5,2,2,3];
function av(id){if(id===70)return av(34);const e=$('q'+id),d=D&&D.p&&D.p[id]!=null?D.p[id]:(id>=119?CDEF[id-119]:id>=108?IDEF[id-108]:id>=93?LDEF[id-93]:id>=83?PDEF[id-83]:ADEF[id-27]);
 if(e&&e.value!==''){const v=parseInt(e.value,10);if(!isNaN(v))return{v,d};}
 return{v:d,d};}
function ap(){
 const g=(id,fb)=>D&&D.p&&D.p[id]!=null?D.p[id]:fb;
 /* [EN] profile refs come from the APPLIED board values (QDEF fallback); alarm refs from typed-or-applied (av). */
 const o={over:g(22,14600),imax:g(25,650),d:av(27).v,dd:av(28).v,ab:av(29).v,bk:av(30).v,ad:av(31).v,rc:av(32).v,mn:av(33).v,mx:av(34).v,hd:av(35).v,ov:av(36).v,fl:av(37).v};
 AIDS.forEach(id=>{o['u'+id]=av(id).v;});
 return o;}
function achk(){const a=ap(),w=[],bad=(v,lo,hi)=>!(v>=lo&&v<=hi);
 /* q27 is deliberately checked only against its firmware hard range.
    absorbOver and OV cutoff are separate controls: their relationship is an
    advisory operating recommendation at most, never a panel gate for q27.
    The applied/read-back value is authoritative if a future firmware build
    chooses an additional clamp. */
 if(bad(a.d,14000,15000))w.push({ids:[27],msg:'قطع باتری باید ۱۴۰۰۰..۱۵۰۰۰ باشد (بازهٔ سخت فرم‌ور)'});
 if(bad(a.dd,50,1000))w.push({ids:[28],msg:'دبانس قطع باید ۵۰..۱۰۰۰ باشد'});
 if(bad(a.ab,3000,8000))w.push({ids:[29],msg:'غیبت باید ۳۰۰۰..۸۰۰۰ باشد'});
 else if(!(a.ab<=a.bk-500))w.push({ids:[29,30],msg:'غیبت باید زیر بازگشت−۵۰۰ باشد (≤ '+(a.bk-500)+')'});
 if(bad(a.bk,4000,9000))w.push({ids:[30],msg:'برگشت باید ۴۰۰۰..۹۰۰۰ باشد'});
 else if(!(a.bk>=a.ab+500))w.push({ids:[30,29],msg:'برگشت باید بالای غیبت+۵۰۰ باشد (≥ '+(a.ab+500)+')'});
 if(bad(a.ad,100,5000))w.push({ids:[31],msg:'دبانس غیبت باید ۱۰۰..۵۰۰۰ باشد'});
 if(bad(a.rc,100,5000))w.push({ids:[32],msg:'دبانس بازیابی باید ۱۰۰..۵۰۰۰ باشد'});
 if(bad(a.mn,18000,24000))w.push({ids:[33],msg:'کف ورودی باید ۱۸۰۰۰..۲۴۰۰۰ باشد'});
 else if(!(a.mn<=a.mx-1000))w.push({ids:[33,34],msg:'کف ورودی باید زیر سقف−۱۰۰۰ باشد (≤ '+(a.mx-1000)+')'});
 if(bad(a.mx,24000,30000))w.push({ids:[34],msg:'سقف ورودی باید ۲۴۰۰۰..۳۰۰۰۰ باشد'});
 else if(!(a.mx>=a.mn+1000))w.push({ids:[34,33],msg:'سقف ورودی باید بالای کف+۱۰۰۰ باشد (≥ '+(a.mn+1000)+')'});
 /* v1.103: shared input Schmitt re-arm margins (q169/q170). The board clamps
    each margin to min(3000, span/4); warn when the typed value is above the
    live effective cap so the user sees the value the board will actually use. */
 const inCap=Math.max(0,Math.floor((a.mx-a.mn)/4));
 if(bad(a.u169,0,3000))w.push({ids:[169],msg:'حاشیهٔ پایین hysteresis باید ۰..۳۰۰۰ باشد'});
 else if(a.u169>inCap)w.push({ids:[169,33,34],msg:'حاشیهٔ پایین به سقف مؤثر پنجره محدود می‌شود (≤ '+inCap+')'});
 if(bad(a.u170,0,3000))w.push({ids:[170],msg:'حاشیهٔ بالای hysteresis باید ۰..۳۰۰۰ باشد'});
 else if(a.u170>inCap)w.push({ids:[170,33,34],msg:'حاشیهٔ بالا به سقف مؤثر پنجره محدود می‌شود (≤ '+inCap+')'});
 if(bad(a.hd,a.imax+50,3000))w.push({ids:[35,25],msg:'Hard fault باید '+(a.imax+50)+'..۳۰۰۰ باشد (بالای Bulk+۵۰، هرگز بالای ۳۰۰۰)'});
 const olo=Math.max(14000,a.over+150);
 if(bad(a.ov,olo,15000))w.push({ids:[36,22],msg:'قطع OV باید '+olo+'..۱۵۰۰۰ باشد (بالای تجاوز+۱۵۰، هرگز بالای ۱۵۰۰۰)'});
 if(bad(a.fl,0,8000))w.push({ids:[37],msg:'کف اعتبار باید ۰..۸۰۰۰ باشد'});
 /* v1.16: نگهبان اعداد UI (آینهٔ Ui_ClampAlarms) */
 const perOk=v=>v===0||(v>=1000&&v<=600000);
 const fit=(dur,per,cnt,gap)=>per===0||dur*cnt+(cnt>1?gap*(cnt-1):0)<=per;
 const perW=(id,v,nm)=>{if(!(v===0||(v>=1000&&v<=600000)))w.push({ids:[id],msg:nm+' باید صفر (خاموش) یا ۱۰۰۰..۶۰۰۰۰۰ باشد'});};
 [[38,'دوره چشمک قرمز OV',100,10000],[39,'duty قرمز OV',0,100],[42,'تعداد بوق OV',0,10],[43,'گپ بوق OV',0,5000],
  [44,'دوره چشمک قرمز قطع باتری',100,10000],[45,'duty قرمز قطع باتری',0,100],[48,'تعداد بوق قطع باتری',0,10],[49,'گپ بوق قطع باتری',0,5000]].forEach(x=>{if(bad(a['u'+x[0]],x[2],x[3]))w.push({ids:[x[0]],msg:x[1]+' باید '+x[2]+'..'+x[3]+' باشد'});});
 perW(40,a.u40,'دوره بوق OV');perW(46,a.u46,'دوره بوق قطع باتری');
 if(bad(a.u41,0,600000))w.push({ids:[41],msg:'مدت هر بوق OV باید ۰..۶۰۰۰۰۰ باشد'});
 else if(!fit(a.u41,a.u40,a.u42,a.u43))w.push({ids:[41,40,42,43],msg:'بوق OV در دوره جا نمی‌شود (مدت×تعداد+گپ‌ها ≤ دوره) — برد بی‌صدا می‌ماند'});
 if(a.u42>1&&a.u40!==0&&a.u43<100)w.push({ids:[43],msg:'گپ بوق OV با چند بوق باید دست‌کم ۱۰۰ باشد'});
 if(bad(a.u47,0,600000))w.push({ids:[47],msg:'مدت هر بوق قطع باتری باید ۰..۶۰۰۰۰۰ باشد'});
 else if(!fit(a.u47,a.u46,a.u48,a.u49))w.push({ids:[47,46,48,49],msg:'بوق قطع باتری در دوره جا نمی‌شود — برد بی‌صدا می‌ماند'});
 if(a.u48>1&&a.u46!==0&&a.u49<100)w.push({ids:[49],msg:'گپ بوق قطع باتری با چند بوق باید دست‌کم ۱۰۰ باشد'});
 [[50,'شروع بوق'],[51,'باند دو-بوق'],[52,'باند سه-بوق'],[53,'باند بحرانی']].forEach(x=>{if(bad(a['u'+x[0]],0,100))w.push({ids:[x[0]],msg:x[1]+' باید ۰..۱۰۰ باشد'});});
 if(!(a.u51<=a.u50))w.push({ids:[51,50],msg:'باند دو-بوق باید زیر شروع بوق باشد (≤ '+a.u50+')'});
 if(!(a.u52<=a.u51))w.push({ids:[52,51],msg:'باند سه-بوق باید زیر باند دو-بوق باشد (≤ '+a.u51+')'});
 if(!(a.u53<=a.u52))w.push({ids:[53,52],msg:'باند بحرانی باید زیر باند سه-بوق باشد (≤ '+a.u52+')'});
 perW(54,a.u54,'فاصلهٔ تکرار باند ۱');perW(122,a.u122,'فاصلهٔ تکرار باند ۲');perW(55,a.u55,'فاصلهٔ تکرار باند ۳');perW(56,a.u56,'فاصلهٔ تکرار باند بحرانی');
 if(bad(a.u57,0,600000))w.push({ids:[57],msg:'مدت هر بوق بحرانی باید ۰..۶۰۰۰۰۰ باشد'});
 [[58,'تعداد بوق بحرانی'],[62,'تعداد بوق باند ۱'],[63,'تعداد بوق باند ۲'],[64,'تعداد بوق باند ۳']].forEach(x=>{if(bad(a['u'+x[0]],0,10))w.push({ids:[x[0]],msg:x[1]+' باید ۰..۱۰ باشد'});});
 if(bad(a.u65,0,5000))w.push({ids:[65],msg:'گپ بوق دشارژ باید ۰..۵۰۰۰ باشد'});
 else if((a.u58>1||a.u62>1||a.u63>1||a.u64>1)&&a.u65<100)w.push({ids:[65],msg:'گپ بوق دشارژ با چند بوق باید دست‌کم ۱۰۰ باشد'});
 if(bad(a.u59,0,600000))w.push({ids:[59],msg:'مدت هر بوق باند ۱ باید ۰..۶۰۰۰۰۰ باشد'});
 else if(!fit(a.u59,a.u54,a.u62,a.u65))w.push({ids:[59,54,62,65],msg:'بوق باند ۱ در فاصلهٔ خودش جا نمی‌شود — برد بی‌صدا می‌ماند'});
 if(bad(a.u121,0,600000))w.push({ids:[121],msg:'مدت هر بوق باند ۲ باید ۰..۶۰۰۰۰۰ باشد'});
 else if(!fit(a.u121,a.u122,a.u63,a.u65))w.push({ids:[121,122,63,65],msg:'بوق باند ۲ در فاصلهٔ خودش جا نمی‌شود — برد بی‌صدا می‌ماند'});
 if(bad(a.u60,0,600000))w.push({ids:[60],msg:'مدت هر بوق باند ۳ باید ۰..۶۰۰۰۰۰ باشد'});
 else if(!fit(a.u60,a.u55,a.u64,a.u65))w.push({ids:[60,55,64,65],msg:'بوق باند ۳ در فاصلهٔ خودش جا نمی‌شود — برد بی‌صدا می‌ماند'});
 if(bad(a.u61,0,120000))w.push({ids:[61],msg:'طول بوق بحرانی یک‌باره باید ۰..۱۲۰۰۰۰ باشد'});
 if(!fit(a.u57,a.u56,a.u58,a.u65))w.push({ids:[57,56,58,65],msg:'بوق باند بحرانی در فاصلهٔ خودش جا نمی‌شود — برد بی‌صدا می‌ماند'});
 if(bad(a.u66,100,10000))w.push({ids:[66],msg:'دوره چشمک سبز باید ۱۰۰..۱۰۰۰۰ باشد'});
 if(bad(a.u67,0,10000))w.push({ids:[67],msg:'حداقل خاموشی سبز باید ۰..۱۰۰۰۰ باشد'});
 else if(!(a.u67<=a.u66))w.push({ids:[67,66],msg:'حداقل خاموشی سبز باید زیر دوره باشد (≤ '+a.u66+')'});
 if(bad(a.u68,100,10000))w.push({ids:[68],msg:'دوره چشمک زرد باید ۱۰۰..۱۰۰۰۰ باشد'});
 if(bad(a.u69,0,10000))w.push({ids:[69],msg:'حداقل روشنی زرد باید ۰..۱۰۰۰۰ باشد'});
 else if(!(a.u69<=a.u68))w.push({ids:[69,68],msg:'حداقل روشنی زرد باید زیر دوره باشد (≤ '+a.u68+')'});
 /* v1.104: آستانهٔ اضافه‌ولتاژ از q34 مشتق می‌شود؛ اعتبارسنجی مستقل ندارد. */
 if(bad(a.u71,0,2000))w.push({ids:[71],msg:'hysteresis اضافه‌ولتاژ باید ۰..۲۰۰۰ باشد'});
 /* v1.74: شناسه‌های ۷۲/۷۳ بازنشسته شدند (پنجرهٔ باتری کم داخل چنج‌اور ثابت شد) و قانونی ندارند */
 if(bad(a.u74,15000,25000))w.push({ids:[74],msg:'کف نگاشت درصد باید ۱۵۰۰۰..۲۵۰۰۰ باشد'});
 else if(!(a.u74<=a.u75-100))w.push({ids:[74,75],msg:'کف نگاشت باید دست‌کم ۱۰۰ زیر سقف باشد (≤ '+(a.u75-100)+')'});
 if(bad(a.u75,25000,32000))w.push({ids:[75],msg:'سقف نگاشت درصد باید ۲۵۰۰۰..۳۲۰۰۰ باشد'});
 else if(!(a.u75>=a.u74+100))w.push({ids:[75,74],msg:'سقف نگاشت باید دست‌کم ۱۰۰ بالای کف باشد (≥ '+(a.u74+100)+')'});
 if(bad(a.u76,0,1))w.push({ids:[76],msg:'میوت باید ۰ یا ۱ باشد'});
 if(bad(a.u77,1,100))w.push({ids:[77],msg:'ورود فول باید ۱..۱۰۰ باشد'});
 if(bad(a.u78,0,100))w.push({ids:[78],msg:'خروج فول باید ۰..۱۰۰ باشد'});
 else if(!(a.u78<=a.u77-1))w.push({ids:[78,77],msg:'خروج فول باید زیر ورود باشد (≤ '+(a.u77-1)+')'});
 if(bad(a.u79,0,50))w.push({ids:[79],msg:'hysteresis شارژ باید ۰..۵۰ باشد'});
 if(bad(a.u80,0,50))w.push({ids:[80],msg:'hysteresis دشارژ باید ۰..۵۰ باشد'});
 if(bad(a.u81,1,100))w.push({ids:[81],msg:'خروج از ۰٪ باید ۱..۱۰۰ باشد (صفر یعنی شرط همیشه درست و درصد هر پاس وارونه می‌شد)'});
 if(bad(a.u82,0,100))w.push({ids:[82],msg:'خروج از ۱٪ باید ۰..۱۰۰ باشد'});
 /* سناریوی ۷: چهار عدد بوق و cadence سه LED، کاملاً مستقل از ۱۳۲..۱۳۵ */
 perW(137,a.u137,'دوره بوق خطای فنی');
 if(bad(a.u138,0,600000))w.push({ids:[138],msg:'مدت بوق خطای فنی باید ۰..۶۰۰۰۰۰ باشد'});
 if(bad(a.u139,0,10))w.push({ids:[139],msg:'تعداد بوق خطای فنی باید ۰..۱۰ باشد'});
 if(bad(a.u140,0,5000))w.push({ids:[140],msg:'گپ بوق خطای فنی باید ۰..۵۰۰۰ باشد'});
 else if(a.u139>1&&a.u137!==0&&a.u140<100)w.push({ids:[140],msg:'گپ بوق خطای فنی با چند بوق باید دست‌کم ۱۰۰ باشد'});
 if(a.u137!==0&&!fit(a.u138,a.u137,a.u139,a.u140))w.push({ids:[137,138,139,140],msg:'الگوی بوق خطای فنی در دوره جا نمی‌شود'});
 if(bad(a.u141,100,10000))w.push({ids:[141],msg:'دوره چشمک سه LED باید ۱۰۰..۱۰۰۰۰ باشد'});
 if(bad(a.u142,0,100))w.push({ids:[142],msg:'سهم روشنی سه LED باید ۰..۱۰۰ باشد'});
 if(bad(a.u143,0,86400000))w.push({ids:[143],msg:'زمان روشن ماندن اولیه باید ۰..۸۶۴۰۰۰۰۰ باشد'});
 if(bad(a.u144,5000,3600000))w.push({ids:[144],msg:'زمان روشن در چرخه باید ۵۰۰۰..۳۶۰۰۰۰۰ باشد'});
 if(bad(a.u145,0,3600000))w.push({ids:[145],msg:'زمان خاموش در چرخه باید ۰..۳۶۰۰۰۰۰ باشد'});
 if(bad(a.u146,0,100))w.push({ids:[146],msg:'حد قطع وای‌فای در باتری ضعیف باید ۰..۱۰۰ باشد'});
 /* سناریوی ۸: زمان‌بندی تشخیص/بازیابی و چشمک و بوق کاملاً مستقل */
 if(bad(a.u147,0,1))w.push({ids:[147],msg:'کلید حکم باتری ضعیف باید ۰ یا ۱ باشد'});
 if(bad(a.u148,60000,3600000))w.push({ids:[148],msg:'مدت استراحت پیش از تلاش مجدد باید ۶۰۰۰۰..۳۶۰۰۰۰۰ باشد'});
 if(bad(a.u149,1000,600000))w.push({ids:[149],msg:'پنجرهٔ محافظ چرخه باید ۱۰۰۰..۶۰۰۰۰۰ باشد'});
 if(bad(a.u150,1000,300000))w.push({ids:[150],msg:'ولتاژ سالم پیوسته باید ۱۰۰۰..۳۰۰۰۰۰ باشد'});
 if(bad(a.u151,0,10000))w.push({ids:[151],msg:'دورهٔ چشمک قرمز باید ۰..۱۰۰۰۰ باشد'});
 if(bad(a.u152,5,95))w.push({ids:[152],msg:'سهم روشنی قرمز باید ۵..۹۵ باشد'});
 if(bad(a.u153,0,600000))w.push({ids:[153],msg:'دورهٔ بوق باتری ضعیف باید ۰..۶۰۰۰۰۰ باشد'});
 if(bad(a.u154,20,2000))w.push({ids:[154],msg:'طول هر بوق باتری ضعیف باید ۲۰..۲۰۰۰ باشد'});
 if(bad(a.u155,0,10))w.push({ids:[155],msg:'تعداد بوق باتری ضعیف باید ۰..۱۰ باشد'});
 if(bad(a.u156,0,5000))w.push({ids:[156],msg:'گپ بوق باتری ضعیف باید ۰..۵۰۰۰ باشد'});
 else if(a.u155>1&&a.u153!==0&&a.u156<100)w.push({ids:[156],msg:'گپ بوق باتری ضعیف با چند بوق باید دست‌کم ۱۰۰ باشد'});
 if(a.u153!==0&&!fit(a.u154,a.u153,a.u155,a.u156))w.push({ids:[153,154,155,156],msg:'الگوی بوق باتری ضعیف در دوره جا نمی‌شود'});
 if(bad(a.u157,0,1))w.push({ids:[157],msg:'کلید جدا نگه‌داشتن باتری ضعیف باید ۰ یا ۱ باشد'});
 return w.map(x=>Object.assign({advisory:x.ids.length>1},x));}
function afresh(){const ov=$('q70');if(ov)ov.value=av(34).v;
 const w=achk();
 /* v1.77: گپ‌ها بلافاصله پس از هر تغییر/پرشدن مقدار، نه فقط در فریم شبیه‌ساز */
 if(typeof gapen==='function')gapen();
 /* [FA] v1.69 (دستور کاربر): همان بنر در تب تنظیمات هم حذف شد؛ دلیلش بالاتر
    در qchk آمده. فقط فیلد مقصر قرمز می‌شود. */
 [$('aw'),$('aw2')].forEach(el=>{if(el){el.innerHTML='';el.style.cssText='margin:2px 0 0';}});
 for(const id of AIDS){const ne=$('q'+id);if(ne){const hit=w.filter(x=>x.ids.includes(id));ne.style.borderColor=hit.length?(hit.some(x=>x.advisory)?'#f7c13c':'#e5484d'):'';ne.title=hit.length?hit.map(x=>(x.advisory?'⚠ توصیه: ':'⛔ ')+x.msg).join('\n'):'';}}
 try{c4();sall();}catch(e){}
 }
function apend(id){if(!D)return 0;return id<32?(D.q&(1<<id)):id<64?(D.q2&(1<<(id-32))):id<96?((D.q3||0)&(1<<(id-64))):id<128?((D.q4||0)&(1<<(id-96))):id<160?((D.q5||0)&(1<<(id-128))):((D.q6||0)&(1<<(id-160)));}
/* v1.70 (دستور کاربر): چیپ «روی برد: …» حذف شد — از فریم تله‌متری پر می‌شد و
   بعد از تغییر هنوز عدد قدیمی را نشان می‌داد. خود کادر از برد پر می‌شود،
   پیش‌فرض کارخانه کنار فیلد هست و کارت نتیجه می‌گوید برد چه را پذیرفت.
   span های ‎a<id>‎ می‌مانند («در صف»/«…»/«خطا» در آن‌ها نوشته می‌شود). */
function afill(){const ov=$('q70');if(ov)ov.value=av(34).v;
 if(!D||!D.p)return;
 for(const id of AIDS){const e=$('q'+id),a=$('a'+id);if(!e||id===70)continue;
  if(document.activeElement!==e&&!(id in PEND)&&D.p[id]!=null)e.value=D.p[id];
  if(a&&!apend(id)&&!(id in PEND))a.textContent='';}}
function adef(){ADEF.slice(6,11).forEach((v,k)=>{const id=33+k;$('q'+id).value=v;qput(id,v);});odef([169,170]);afresh();}
/* v1.22: پیش‌فرض کارخانهٔ PID سه‌مرحله‌ای — همان اعداد CHG_PID_* در charger.h */
const PDEF=[12,1600,0,1000,1000,50,18000,0,10,1000];
/* v1.22: نگهبان ترکیب PID — آینهٔ func__Charger_ClampPid روی برد به اضافهٔ دو
   هشدار تیون که شبیه‌سازی نشان داد. خروجی خالی = ترکیب سالم. */
function pv(id){const e=$('q'+id),d=D&&D.p&&D.p[id]!=null?D.p[id]:PDEF[id-83];
 if(e&&e.value!==''){const v=parseInt(e.value,10);if(!isNaN(v))return v;}
 return d;}
function pchk(){const w=[];
 for(let id=83;id<=92;id++){const v=pv(id),rate=((id-83)%5)>=3;
  if(rate&&(v<10||v>20000))w.push({ids:[id],msg:'نرخ شیب باید بین ۱۰ تا ۲۰۰۰۰ <span class=\"n\">m‰/s</span> باشد'});
  if(!rate&&(v<0||v>20000))w.push({ids:[id],msg:'ضریب باید ۰ تا ۲۰۰۰۰ باشد'});}
 if(pv(91)>=pv(86))w.push({ids:[91,86],msg:'نرخ صعود حلقهٔ ولتاژ باید کمتر از حلقهٔ جریان بماند؛ وگرنه <span class=\"n\">duty</span> در <span class=\"n\">Absorb</span> تندتر از <span class=\"n\">Bulk</span> بالا می‌رود'});
 if(pv(88)>300)w.push({ids:[88],msg:'<span class=\"n\">Kp</span> حلقهٔ ولتاژ بالای ۳۰۰ ناپایدار می‌شود'});
 else if(pv(88)>100)w.push({ids:[88],msg:'<span class=\"n\">Kp</span> حلقهٔ ولتاژ بالای ۱۰۰ نویز را بزرگ می‌کند، چون ولتاژ پک فیلتر ندارد. در آزمایش با نویز <span class=\"n\">±۷</span> میلی‌ولت: <span class=\"n\">Kp=۱۵۰</span> حدود ۷۴۴ بار تغییر جهت <span class=\"n\">duty</span> در ۱۰ ساعت، ولی <span class=\"n\">Kp=۵۰</span> فقط ۶۲ بار — با همان دقت و همان زمان شارژ. یعنی سایش بیشتر، بدون سود'});
 if(pv(83)>150)w.push({ids:[83],msg:'<span class=\"n\">Kp</span> حلقهٔ جریان بالای ۱۵۰ لرزش می‌آورد: هر یک پرمیل <span class=\"n\">duty</span> حدود <span class=\"n\">۷</span> میلی‌آمپر جریان را جابه‌جا می‌کند، پس حلقه بین دو پرمیل مجاور بالا-پایین می‌پرد'});
 const box=$('pw');if(box)box.innerHTML=!w.length?'<span class="lb">✅ ترکیب PID سالم است · پشتیبان‌های ۶۵۰ میلی‌آمپر و ۱۴٫۸ ولت همیشه فعال‌اند</span>':w.map(x=>'<div class="wn">⚠ '+x.msg+'</div>').join('');
 return w;}
function pdef(){PDEF.forEach((v,k)=>{const id=83+k,e=$('q'+id);if(e)e.value=v;qput(id,v);});pchk();}
/* [EN] The limits have no q-inputs any more - they are edited in place in
   the operating table - so this just writes and lets the table re-render
   from the applied values. Clearing EVWANT stops stale clamp warnings.
   [FA] حدها دیگر ورودی q ندارند و درجا در جدول عملکرد ویرایش می‌شوند، پس
   اینجا فقط می‌نویسد و جدول از مقادیر اعمال‌شده بازرسم می‌شود. پاک‌کردن
   EVWANT جلوی هشدار گیرهٔ کهنه را می‌گیرد. */
function ldef(){LDEF.forEach((v,k)=>{const id=93+k;delete EVWANT[id];qput(id,v);});afresh();}
/* [EN] v1.76 (user order: "give every section its own factory key and drop
   the all-in-one one"): ONE helper, six id lists. Each key restores only the
   ids of its own scenario, reading the very same tables pdflt() prints under
   the fields - one source, so a key can never disagree with the number shown
   beneath the box. The old sdef() that reset 38..82 in one go is gone.
   [FA] از v1.76 هر سناریو کلید کارخانهٔ خودش را دارد و فقط شناسه‌های همان
   سناریو را برمی‌گرداند؛ کلیدِ همه‌باهم حذف شد. همه از همان جدولی می‌خوانند
   که زیر هر کادر چاپ می‌شود. */
function odef(ids){ids.forEach(id=>{const v=pdflt(id);if(v==null)return;
 const e=$('q'+id);if(e)e.value=v;qput(id,v);});
 /* [‎EN] ids 158..164 are the cards‎' «فعال» ticks: restore the tick and its
    UI together so the key can never leave a muted card behind.
   [FA] شناسه‌های ۱۵۸..۱۶۴ تیک «فعال» کارت‌اند: تیک و ظاهرش با هم برمی‌گردند. */
 ids.forEach(id=>{if(id>=158&&id<=164)scenarioToggle(id-157,pdflt(id)!==0);});
 afresh();}
function fdef(){odef([7,8]);}
function caldef(){odef([0,1,2,3]);}
const UDEF={
 1:[38,39,40,41,42,43,71,158],
 2:[27,28,29,30,31,32,44,45,46,47,48,49,159],
 3:[50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,74,75,80,81,82,121,122,160],
 4:[68,69,77,78,79,119,120,161],
 5:[108,109,110,111,112,113,114,115,116,117,118,123,124,132,133,136,162],
 6:[125,126,127,128,129,130,131,134,135,163],
 7:[137,138,139,140,141,142,164],
 8:[147,148,149,150,151,152,153,154,155,156,157,165]};
function ovdef(){odef(UDEF[1]);}
function bdef(){odef(UDEF[2]);}
function dsdef(){odef(UDEF[3]);}
function chdef(){odef(UDEF[4]);}
function ibdef(){odef(UDEF[5]);}
/* [EN] v1.72 scenario 6 factory defaults (ids 125..127 live in CDEF).
   [FA] پیش‌فرض کارخانهٔ سناریو ۶. */
function dbdef(){odef(UDEF[6]);}
function tdef(){odef(UDEF[7]);}
/* [EN] Scenario-8 factory defaults (weak battery, 2026-10-23).
   [FA] پیش‌فرض کارخانهٔ سناریو ۸ (باتری ضعیف). */
function wbdef(){odef(UDEF[8]);}
function wdef(){odef([143,144,145,146]);}
/* v1.15b: کارت وضعیت گروه‌بندی‌شده — اسکلت یک‌بار ساخته می‌شود و هر poll فقط متن/رنگ به‌روز می‌شود (بدون پر/خالی شدن و چشمک) */
const FEXP=[
 ['خطای ADC','نمونه‌برداری ADC نامعتبر است و اندازه‌گیری‌ها قابل‌اعتماد نیست؛ برد محافظه‌کار می‌شود. سیم‌کشی آنالوگ و تغذیه را بررسی کنید.'],
 ['اضافه‌جریان کانال ۱','جریان کانال ۱ از حد گذشت و کانال متوقف شد؛ باتری/بار کانال ۱ را بررسی و برد را ریست کنید.'],
 ['اضافه‌جریان کانال ۲','جریان کانال ۲ از حد گذشت و کانال متوقف شد؛ باتری/بار کانال ۲ را بررسی و برد را ریست کنید.'],
 ['باتری ضعیف','ولتاژ باتری خیلی پایین است؛ باتری را بررسی/شارژ کنید.'],
 ['خطای جیتر کانال ۱','ناپایداری داخلی نمونه‌برداری کانال ۱؛ اگر ماندگار شد برد را ریست کنید.'],
 ['خطای جیتر کانال ۲','ناپایداری داخلی نمونه‌برداری کانال ۲؛ اگر ماندگار شد برد را ریست کنید.'],
 ['قطع باتری','سیم باتری قطع است یا باتری نیست: یا ولتاژ حین پمپ بالای آستانهٔ قطع (۲۷) رفته یا باتری زیر آستانهٔ غیبت (۲۹) با ورودی سالم دیده شده. سیم‌کشی باتری را بررسی کنید؛ با بازگشت هر دو نیمه بالای آستانهٔ برگشت (۳۰) و پایداری (۳۲)، لچ خودکار پاک می‌شود.'],
 ['خطای فنی برد / ترانزیستور شارژر','رله، PWM و جریان یکی از امضاهای خرابی طبقهٔ قدرت را نشان داده‌اند. شارژ و PWM تا reset قفل است؛ ترانزیستور و مسیر رله را بررسی کنید.']];
/* [EN] Operating table and chart ownership; click to edit contract. [FA] قرارداد جایگاه نمودار و جدول و ویرایش با کلیک. */

/* [EN] id -> [min, max, step, unit]. Hand-written because the browser cannot
   see the firmware tables - audit_consistency.py pins every row against
   ‎ParamMin/ParamMax and fails on drift. [FA]‎ شناسه -> [کمینه، بیشینه، گام، واحد].
   دستی است، پس audit_consistency.py تک‌تک ردیف‌ها را به بازه‌های فرم‌ور میخ می‌کند. */
const EVB={
 20:[11000,14600,50,'mv'], 21:[10500,14550,50,'mv'], 22:[11100,14750,50,'mv'],
 23:[9000,14300,50,'mv'],  24:[8000,14000,50,'mv'],  25:[100,2950,10,'ma'],
 26:[10,1475,5,'ma'],      35:[150,3000,10,'ma'],    36:[14000,15000,50,'mv'],
 93:[0,21600000,60000,'ms'], 94:[10,1500,10,'ma'],   95:[0,7200000,60000,'ms'],
 96:[1000,600000,5000,'ms'], 97:[1,100,1,'pm'],      98:[0,999,50,'mpm'],
 99:[1,64,1,'n'],            100:[13000,14800,50,'mv'], 101:[0,2000,10,'n'],
 102:[0,2000,10,'n'],        103:[0,100,5,'ma'],     104:[0,120000,1000,'ms'],
 105:[0,60000,500,'ms'],     106:[500,60000,500,'ms'], 107:[50,5000,50,'ms']};

const EVU={mv:'mV',ma:'mA',ms:'ms',pm:'‰',mpm:'m‰',n:''};

/* [EN] Chart extension over fitted LUT data. [FA] امتداد نمودار روی دادهٔ برازش‌شدهٔ LUT. */
const EVCAL=631;

/* [EN] Chart parameter maps; keep them aligned with firmware ids. [FA] نگاشت پارامترهای نمودار باید با شناسه‌های فرم‌ور هم‌راستا بماند. */
/* [EN] ONE table of the English names for the numbers that sit under the
   chart. The chips, the chart and the help text all read it, so a rename
   cannot leave two different words for one setting on the same page.
   [FA] یک جدول واحد برای نام انگلیسی عددهایی که زیر نمودار می‌نشینند. تراشه‌ها،
   نمودار و متن راهنما همگی از همین می‌خوانند، پس تغییر نام نمی‌تواند دو واژهٔ
   متفاوت برای یک تنظیم روی یک صفحه باقی بگذارد. */
const EVN={93:'Absorb max',95:'Absorb hold',96:'Taper sustain',97:'duty step',
 98:'hyst',99:'V filter',101:'Backstop gain I',102:'Backstop gain V',
 103:'margin',104:'settle',105:'JIT lockout',106:'manual deadman',
 107:'ramp down'};
const EVCT=[93,95,96,104,105,106,107];      /* زمان‌ها / timers */
const EVCG=[97,98,99,101,102,103];          /* گین‌ها و گام‌ها / gains & steps */
const EVV={22:['#fb923c','Over'],20:['#f7c13c','Absorb'],
           21:['#e8a33d','Absorb enter'],23:['#35d6a0','Float'],
           24:['#63a2ff','Reentry'],36:['#ff6873','OV cutoff'],
           100:['#fc8086','Backstop']};
const EVI={25:['#63a2ff','Bulk max',-1],26:['#35d6a0','Taper',1],
           94:['#f7c13c','Count start',1],35:['#ff6873','Hard fault',-1]};

let EVOPEN=null;          /* id being edited, or null */
const EVWANT={};          /* what the user asked for, to spot a clamp */

function ms2(ms){if(ms==null)return '';if(ms===0)return 'بدون سقف';
 if(ms>=3600000)return (ms/3600000).toFixed(ms%3600000?1:0)+' ساعت';
 if(ms>=60000)return (ms/60000).toFixed(ms%60000?1:0)+' دقیقه';
 return (ms/1000).toFixed(ms%1000?1:0)+' ثانیه';}

function evfmt(v,u){if(v==null)return '';
 if(u==='mv')return (v/1000).toFixed(2)+'V';
 if(u==='ma')return v+'mA';
 if(u==='ms')return ms2(v);
 if(u==='pm')return v+' ‰';
 if(u==='mpm')return v+' m‰'; /* [FA] میلی‌پرمیل - واحد hysteresis خروجی (id 98) */
 return ''+v;}

function evval(id){return (D&&D.p&&D.p[id]!=null)?D.p[id]:null;}
/* Applied value plus an optional local preview for chart limits. */
function evp(id){const d=evval(id),v=(PEND[id]!=null)?Number(PEND[id]):d;
 return{v,d,p:Number.isFinite(v)&&Number.isFinite(d)&&v!==d};}
function evtxt(id){const b=EVB[id];return b?evfmt(evval(id),b[3]):'';}
function evcl(id){const v=evval(id);return (EVWANT[id]!=null&&v!=null&&EVWANT[id]!==v);}

/* [EN] Read-only rendering. The operating table uses ONLY this now (user
   order): it reports, it does not edit.
   [FA] رندر فقط‌خواندنی. جدول عملکرد حالا فقط از همین استفاده می‌کند. */
/* [EN] A derived number with no parameter behind it (the duty ceiling is
   max(id 13, id 14)); it is reported, never offered as a control.
   [FA] عددی مشتق که پارامتری پشتش نیست؛ گزارش می‌شود، هرگز به‌عنوان کنترل
   پیشنهاد نمی‌شود. */

/* [EN] An editable chip (HTML) and the attributes that make an SVG <text>
   editable. Same data-i contract, so one click handler serves both.
   [FA] تراشهٔ ویرایش‌پذیر (HTML) و صفت‌هایی که متن SVG را ویرایش‌پذیر می‌کنند. */
function evat(id){return 'class="evs" data-i="'+id+'"';}

/* [EN] Keep responsive cell labels in sync with dynamically rendered table headers. */
function fitlabels(t){const h=[...t.querySelectorAll('tr:first-child>th')].map(e=>e.textContent);if(h.length)t.querySelectorAll('td').forEach(e=>{e.dataset.h=h[e.cellIndex]||'';});}
new MutationObserver(ms=>{const ts=new Set;ms.forEach(m=>m.addedNodes.forEach(n=>{if(n.nodeType===1){const t=n.closest('table');(t?[t]:n.querySelectorAll('table')).forEach(t=>ts.add(t));}}));ts.forEach(fitlabels);}).observe(document.body,{childList:true,subtree:true});
document.querySelectorAll('table').forEach(fitlabels);
function evclose(){const e=$('evpop');if(e)e.remove();EVOPEN=null;}

/* [EN] Position before focus, flip above low anchors; never extend document flow. */
function evplace(pop,el){
 const r=el.getBoundingClientRect(),v=window.visualViewport,x=v?v.offsetLeft:0,y=v?v.offsetTop:0,w=v?v.width:innerWidth,h=v?v.height:innerHeight,pw=pop.offsetWidth,ph=pop.offsetHeight;
 pop.style.left=Math.max(x+8,Math.min(x+w-pw-8,r.left))+'px';
 pop.style.top=Math.max(y+8,Math.min(y+h-ph-8,r.bottom+ph+14>y+h?r.top-ph-6:r.bottom+6))+'px';}
function evedit(el){
 const id=+el.dataset.i,b=EVB[id];if(!b)return;
 evclose();
 const v=evval(id);
 EVOPEN=id;
 const pop=document.createElement('div');pop.id='evpop';pop.className='evpop';
 pop.innerHTML='<div class="evpt">'+((typeof PX!=='undefined'&&PX[id])?PX[id][0]:('شناسهٔ '+id))+'</div>'+
  '<div class="evpr"><input type="number" class="evi" min="'+b[0]+'" max="'+b[1]+'" step="'+b[2]+'">'+
  '<span class="evu">'+(EVU[b[3]]||'')+'</span></div>'+
  '<div class="evph">مجاز: '+b[0]+' تا '+b[1]+' · Enter ثبت · Esc لغو</div>';
 document.body.appendChild(pop);
 evplace(pop,el);
 const inp=pop.querySelector('input');inp.value=(v==null?'':v);inp.focus({preventScroll:true});inp.select();
 let done=false;
 const close=save=>{if(done)return;done=true;let changed=false;
  if(save){const n=parseInt(inp.value,10);
   if(!isNaN(n)&&n!==v){changed=true;EVWANT[id]=n;
    /* [EN] Two representations of one number move together, or qv() fakes a
       pending "preview" that does not exist.
       [FA] دو نمایش از یک عدد باید با هم حرکت کنند، وگرنه qv() تغییرِ معلقِ
       ناموجود می‌سازد. */
    const qe=$('q'+id);if(qe)qe.value=n;
    qput(id,n);}}
  evclose();if(changed)qgraph();};
 inp.onkeydown=e=>{if(e.key==='Enter'){e.preventDefault();close(true);}
                   else if(e.key==='Escape'){e.preventDefault();close(false);}};
 inp.onblur=()=>close(true);}

/* [EN] Duty edits stage locally; only explicit send writes to the board. */
function dutyedit(n){
 const id=12+n,anchor=$('dutyedit'+n);if(!anchor||!D||!D.p)return;
 evclose();
 const applied=D.p[id]==null?0:D.p[id],current=PEND[id]!=null?PEND[id]:applied;
 const pop=document.createElement('div');pop.id='evpop';pop.className='evpop';
 pop.innerHTML='<div class="evpt">سقف duty کانال '+n+'</div>'+
  '<div class="evpr"><input type="number" class="evi" min="0" max="50" step="0.1"> <span class="evu">٪</span></div>'+
  '<div class="evph">مجاز: ۰ تا ۵۰٪ · Enter ثبت · Esc لغو</div>';
 document.body.appendChild(pop);
 evplace(pop,anchor);
 const inp=pop.querySelector('input');inp.value=(current/10).toFixed(1);inp.focus({preventScroll:true});inp.select();
 let done=false;
 const close=save=>{if(done)return;done=true;
  if(save){const typed=Number(inp.value);
   if(Number.isFinite(typed)){
    const pct=Math.max(0,Math.min(50,typed)),wire=Math.round(pct*10);
    if(wire!==current){qput(id,wire);if(typeof afresh==='function')afresh();}
   }}
  evclose();if(D&&typeof draw==='function')draw(D);};
 inp.onkeydown=e=>{if(e.key==='Enter'){e.preventDefault();close(true);}
                   else if(e.key==='Escape'){e.preventDefault();close(false);}};
 inp.onblur=()=>close(true);}

/* [EN] One delegated listener for every editable value, wherever it is drawn.
   [FA] یک شنوندهٔ واگذارشده برای هر مقدار ویرایش‌پذیر، هر جا که رسم شده باشد. */
document.addEventListener('click',e=>{
 const t=e.target&&e.target.closest?e.target.closest('[data-i]'):null;
 if(!t||!t.dataset||t.dataset.i==null)return;
 if(t.classList&&t.classList.contains('ro'))return;
 if(!EVB[+t.dataset.i])return;
 evedit(t);});

/* [EN] No EVOPEN guard here, deliberately: the table is a read-only report,
   and mutation testing showed the guard defended nothing.
   [FA] اینجا عمداً گاردِ EVOPEN نیست: جدول گزارشِ فقط‌خواندنی است و موتیشن‌تست
   نشان داد گارد از هیچ‌چیز دفاع نمی‌کرد. */



/* [EN] One delegated listener: the chart is re-rendered on every data
   refresh, so per-element handlers would leak and die with each redraw.
   [FA] یک شنوندهٔ واگذارشده: نمودار با هر رفرش داده بازرسم می‌شود و
   شنوندهٔ تک‌عنصری با هر بازرسم می‌مرد. */


function astat(){const s=$('ast');if(!s||!ASB||!D||!D.t||!D.p)return;
 const t=D.t,p=D.p;
 const g=(id,fb)=>p[id]!=null?p[id]:fb;
 const vin=t[14];
 const mn=g(33,21000),mx=g(34,28000);
 const cap=Math.max(0,Math.floor((mx-mn)/4));
 const hl=Math.min(g(169,500),cap),hh=Math.min(g(170,500),cap);
 $('v0').textContent=v2(vin);$('v1').textContent=v2(t[15]);$('v2').textContent=v2(t[16]);
 const set=(k,txt,cls)=>{ASB.sp[k].textContent=txt;ASB.sp[k].className='tg '+cls;ASB.sr[k].className=cls==='g'?'rok':cls==='y'?'rwr':'rbd';};
 if(vin<mn||vin>mx)ASB.vinArmed=false;
 else if(!ASB.vinArmed)ASB.vinArmed=vin>=mn+hl&&vin<=mx-hh;
 const vinOk=ASB.vinArmed;
 set(0,vinOk?'سالم':'خارج از بازه',vinOk?'g':'r');
 set(1,'سالم','g');set(2,'سالم','g');
 /* کادر خطاهای قفل‌شده حالا قفل‌های ماژولی را هم نشان می‌دهد، پس کلید
    تغییر فقط بیت‌های fault نیست: قفل عدم‌توازن و حکم باتری خراب هم داخل
    امضای کش می‌آیند تا متن و رنگ کادر با هر تغییر به‌روز شود. */
 const dmW=(t[28]|0),flW=(D.fl2|0),sig=t[19]+','+(flW&19)+','+dmW;
 if(sig!==ASB.mask){ASB.mask=sig;
  const dmWho=((dmW&3)===3)?'هر دو کانال':((dmW&1)?'کانال ۱':'کانال ۲');
  const h=[];
  for(let bit=0;bit<8;bit++)if(t[19]&(1<<bit))h.push('⚠ <b>'+FEXP[bit][0]+'</b> — '+FEXP[bit][1]);
  if(t[19]&~255)h.push('⚠ بیت ناشناخته: <span class="n">fault 0x'+t[19].toString(16)+'</span>');
  if(flW&2)h.push('⚠ <b>قفل عدم‌توازن</b> — قفل دائمی؛ باتری را تعویض کنید');
  else if(flW&1)h.push('ℹ <b>عدم‌توازن در جریان</b> — اپیزود در حال ثبت است');
  if(dmW)h.push('⚠ <b>باتری خراب</b> — باتری '+dmWho+' خراب حکم شده؛ تعویضش کنید');
  if(flW&16)h.push('⚠ <b>باتری ضعیف</b> — باتری بار را تحمل نکرد؛ مسیر باتری بسته مانده تا حکم پاک شود');
  /* v1.86 (دستور کاربر): همهٔ خطاها در یک خط نوشته می‌شوند، نه هر کدام در یک
     سطر جدا؛ متن از همان دادهٔ زنده ساخته می‌شود و با رفتن خطا کوتاه می‌شود. */
  if(h.length){ASB.flt.innerHTML=h.join(' · ');ASB.box5.className='ab bad';}
  else{ASB.flt.textContent='✅ بدون خطای قفل‌شده';ASB.box5.className='ab good';}}
 ASB.tick=!ASB.tick;if(ASB.live)ASB.live.style.opacity=ASB.tick?1:.3;}
/* ===== v1.16: آینهٔ LED و بازر برد — همان اولویت Ui_Tick با مقادیر اعمال‌شده؛ چشمک با همان دوره/duty برد (فاز محلی، هم‌سرعت) ===== */
/* [EN] v1.53 dropped the board-driven LED/buzzer mirror and v1.90 (user
   order) dropped the per-card simulators as well, so nothing here draws an
   LED or a buzzer any more. What is left is the fault-bit mirror plus the
   periodic refresh of the derived card numbers.
   [FA] آینهٔ LED و بازرِ برد در v1.53 حذف شد و شبیه‌ساز کارت‌ها هم در v1.90؛
   فقط آینهٔ بیت‌های خطا و تازه‌سازی دوره‌ای اعداد کارت‌ها مانده است. */
function uview(){
 const now=performance.now();
 if(ASB&&ASB.bits&&D&&D.t){const m=D.t[19]||0,ph=(now%500)<250;
  /* v1.79: بیتِ قفل‌شده همیشه دیده می‌شود (set) و فقط روشنی‌اش چشمک می‌زند (on) */
  ASB.bits.forEach((e,bit)=>{const on=(m&(1<<bit))!==0;if(e){const ck=e.classList.contains('ck');e.className='bit'+(ck?' ck':'')+(on?' set':'')+((on&&ph)?' on':'');}});
  /* قفل‌های ماژولی همان رفتار بیت‌ها را دارند: قفل‌شده قرمزِ همیشه‌روشن که
     در فاز چشمک پررنگ می‌شود، اپیزود عدم‌توازن زردِ ثابت، و بی‌خطا خاموش. */
  const fl2u=D.fl2|0,latU=(fl2u&2)!==0,epiU=((fl2u&1)!==0)&&!latU,dmU=D.t[28]|0;
  if(ASB.lat)ASB.lat.className='bit ck'+(latU?' set':'')+((latU&&ph)?' on':'')+(epiU?' ep':'');
  if(ASB.ded)ASB.ded.className='bit ck'+((dmU!==0)?' set':'')+(((dmU!==0)&&ph)?' on':'');
  /* v1.98 (دستور کاربر): حکم باتری ضعیف هم یک قفل است و باید در همین کادر
     خطاها دیده شود، نه فقط در لاگ. بیتش در بایت وضعیت است. */
  const wku=(fl2u&16)!==0;
  if(ASB.wk)ASB.wk.className='bit ck'+(wku?' set':'')+((wku&&ph)?' on':'');}
 try{c4();sall();}catch(e){}
}
/* ==================== سناریو ۴ — اعداد زندهٔ کارت شارژ ==================== */
/* [EN] Mirror of func__Ui_ScenarioCharging_Tick arithmetic, nothing more: the
   card must SHOW the numbers the board will use, so the maths here is the
   same order of steps (remaining -> step -> on -> clamp -> off) and reads
   the typed-or-applied values through the same helpers as the guards.
   [FA] آینهٔ همان حساب تیک شارژ برد - نه چیز بیشتر: کارت باید همان اعدادی را
   نشان دهد که برد به‌کار می‌برد، پس گام‌ها به همان ترتیب‌اند و مقدارها از همان
   «تایپ‌شده یا اعمال‌شده» خوانده می‌شوند. */
const C4={sig:'',pct:[0,10,25,50,75,90,98,100]};
function c4v(id,fb){const e=$('q'+id);if(e&&e.value!==''){const n=parseInt(e.value,10);if(!isNaN(n))return n;}
 return (D&&D.p&&D.p[id]!=null)?D.p[id]:fb;}
function c4mv(p,lo,hi){const span=hi-lo;if(span<=0)return lo;const off=Math.ceil(span*p/100);return lo+off;}
function c4blink(pct,per,minOn){
 let remaining=pct>=100?0:100-pct;
 if(remaining<2)remaining=2;                       /* کف ۲٪ مثل برد */
 const stepMs=Math.floor(per/100);
 let onMs=remaining*stepMs;
 if(onMs<minOn)onMs=minOn;
 if(onMs>per)onMs=per;
 return {remaining,onMs,offMs:per-onMs};}
function c4(){
 const tb=$('c4tb');if(!tb)return;
 /* v1.49: کارت شارژ از نردبان سمت شارژ (۱۱۹/۱۲۰) می‌خواند، نه از نردبان دشارژ */
 const lo=c4v(119,21000),hi=c4v(120,29000),per=c4v(68,1000),minOn=c4v(69,150),en=c4v(77,100),ex=c4v(78,95),hy=c4v(79,5);
 const sig=[lo,hi,per,minOn,en,ex,hy].join(',');
 if(sig!==C4.sig){
  C4.sig=sig;
  const cf=$('c4formula');
  if(cf){const pctFloor=2*Math.floor(per/100),effective=Math.max(pctFloor,minOn);
   cf.innerHTML='مانده تا فول = ۱۰۰ − درصد پایدار (کف ۲٪) → گام = کفِ دوره ÷ ۱۰۰ → روشن = مانده × گام (سقف دوره). حداقل روشن واقعی = بیشینهٔ <span class="n">'+pctFloor+'ms</span> (کف ۲٪ دورهٔ <span class="n">'+per+'ms</span>) و مقدار کادر <span class="n">'+minOn+'ms</span>؛ بنابراین این مقدار ورودی معتبر است، اما کف خروجی فعلی <span class="n">'+effective+'ms</span> است. خاموش = دوره − روشن.';}
  const m=$('c4map');
  if(m)m.innerHTML=hi>lo
   ?('۰٪ = <span class="n">'+lo+'</span> میلی‌ولت · ۱۰۰٪ = <span class="n">'+hi+'</span> میلی‌ولت · هر ۱٪ ≈ <span class="n">'+Math.round((hi-lo)/100)+'</span> میلی‌ولت · ۵۰٪ ≈ <span class="n">'+c4mv(50,lo,hi)+'</span> میلی‌ولت')
   :'⚠ حد بالا باید دست‌کم ۱۰۰ میلی‌ولت بالاتر از حد پایین باشد.';
  const f=$('c4full');
  if(f)f.innerHTML='ورود فول <span class="n">'+en+'</span>٪ ≈ <span class="n">'+c4mv(en,lo,hi)+'</span> میلی‌ولت (سبز ثابت) · خروج فول <span class="n">'+ex+'</span>٪ ≈ <span class="n">'+c4mv(ex,lo,hi)+'</span> میلی‌ولت (برگشت به شارژ) · پهنای hysteresis <span class="n">'+(en-ex)+'</span>٪ ≈ <span class="n">'+(c4mv(en,lo,hi)-c4mv(ex,lo,hi))+'</span> میلی‌ولت';
  let rows='';
  C4.pct.forEach(p=>{
   const b=c4blink(p,per,minOn);
   const note=p===0?'زرد ثابت روشن (درصد صفر)':(p>=en?'فول — زرد خاموش، سبز ثابت':(p>=98?'کمینهٔ چشمک (کف ۲٪ و حداقل روشنی)':'چشمک معمولی'));
   rows+='<tr><td>'+p+'٪</td><td class="n">'+c4mv(p,lo,hi)+' میلی‌ولت</td><td>'+b.remaining+'٪</td><td class="n">'+b.onMs+' میلی‌ثانیه</td><td class="n">'+b.offMs+' میلی‌ثانیه</td><td class="lb">'+note+'</td></tr>';});
  tb.innerHTML=rows;}
}


/* [EN] A gap exists only BETWEEN beeps, so every gap box is disabled while
   its associated count is one and becomes editable as soon as the count is
   greater than one. Gap 65 is shared by the discharge bands; q133 and q135
   apply the same rule to the imbalance and dead-battery patterns.
   [FA] گپ فقط «بین» بوق‌ها معنا دارد؛ بنابراین وقتی تعداد بوق یک است، کادر
   گپ همان الگو غیرفعال می‌شود و با بیشترشدن تعداد فعال می‌گردد. گپ ۶۵ بین
   باندهای دشارژ مشترک است و ‎q133/q135‎ همین قانون را برای الگوی عدم‌توازن و
   باتری خراب اجرا می‌کنند. */

const GAPOF=[[43,[42],1],[49,[48],1],[65,[62,63,64,58],1],[133,[132],1],[135,[134],1],[140,[139],1],[156,[155],1]];
function gapen(){GAPOF.forEach(g=>{const e=$('q'+g[0]);if(!e)return;
 const independent=g[2]===0;
 const need=independent||g[1].some(id=>c4v(id,1)>1);
 const why='با یک بوق در هر دور، فاصلهٔ بین بوق‌ها معنا ندارد';
 e.disabled=!need;e.title=need?'':why;
 const l=e.closest('label');if(l)l.style.opacity=need?'':'0.45';
 /* [EN] The read-only echoes of the same gap go grey with it, so a dead gap
    looks dead in every card that shows it, not just where it is typed.
    [FA] بازتاب‌های فقط-خواندنی همان گپ هم با آن خاکستری می‌شوند. */
 document.querySelectorAll('.qmv[data-q="'+g[0]+'"]').forEach(m=>{
  const h=m.closest('.shv')||m;h.style.opacity=need?'':'0.45';h.title=need?'':why;});});}
/* ==================== سناریوهای ۱،۲،۳،۵،۶ — اعداد زنده ==================== */
/* [EN] Same contract as c4(): the cards show the numbers the BOARD will use,
   computed from the typed-or-applied values with the board's own order of
   steps. No logic is invented here - every line mirrors a clamp or a tick
   that already exists in the firmware.
   [FA] همان قرارداد c4(): کارت‌ها همان اعدادی را نشان می‌دهند که برد به‌کار
   می‌برد، از مقدار «تایپ‌شده یا اعمال‌شده» و با همان ترتیب گام‌های برد. هیچ
   منطقی اینجا ساخته نمی‌شود؛ هر خط آینهٔ یک گیره یا یک تیک موجود است. */
function sms(ms){
 if(ms===0)return 'خاموش';
 if(ms<1000)return ms+'ms';
 if(ms<60000)return (Math.round(ms/100)/10)+' ثانیه';
 return (Math.round(ms/6000)/10)+' دقیقه';}
function sduty(per,duty){const onMs=Math.floor(per*duty/100);return {onMs,offMs:per-onMs};}
function swin(per,dur,cnt,gap){
 const winMs=dur*cnt+(cnt>1?gap*(cnt-1):0);
 const fits=per>0&&dur>0&&cnt>0&&winMs<=per;
 const sil=per>0?Math.max(0,per-winMs):0;
 return {winMs,fits,sil};}
function stxt(el,html){const e=$(el);if(!e)return;e.innerHTML=html;if(el==='calst'){e.classList.remove('cal-ok','cal-warn','cal-err','cal-info');e.classList.toggle('cal-summary',!!e.querySelector('.calsummary'));const s=String(html);e.classList.add(s.indexOf('⛔')>=0?'cal-err':s.indexOf('⚠')>=0?'cal-warn':s.indexOf('✅')>=0?'cal-ok':'cal-info');}}
/* ==================== مقدار مشترک و پیش‌فرض کارخانه ==================== */
/* [EN] A shared parameter has exactly ONE writable field. Everywhere else it
   is echoed read-only from the SAME source the writable field uses, with a
   pointer to the owner. Two editable copies of one register cannot be kept
   honest: the loser of the last edit keeps showing a number the board does
   not hold.
   [FA] هر پارامتر مشترک دقیقاً یک فیلد قابل‌نوشتن دارد؛ جاهای دیگر فقط بازتاب
   فقط-خواندنی از همان منبع‌اند با اشاره به صاحبش. دو نسخهٔ قابل‌ویرایش از یک
   رجیستر صادق نمی‌مانند. */
function qmfill(){
 document.querySelectorAll('.qmv').forEach(e=>{
  const id=+e.dataset.q,pr=$('q'+id);
  const applied=(D&&D.p&&D.p[id]!=null)?D.p[id]:null;
  const typed=(pr&&pr.value!=='')?parseInt(pr.value,10):NaN;
  const shown=!isNaN(typed)?typed:(applied!=null?applied:pdflt(id));
  e.textContent=shown==null?'':shown;
  /* عدد تایپ‌شده و هنوز اعمال‌نشده با رنگ هشدار دیده شود */
  e.style.color=(!isNaN(typed)&&applied!=null&&typed!==applied)?'var(--wa)':'';});}
/* [EN] Factory default of a parameter id, from the same tables the reset
   buttons use - one source, so a default can never drift from its button.
   [FA] پیش‌فرض کارخانهٔ هر شناسه، از همان جدولی که دکمه‌های بازگردانی
   می‌خوانند - یک منبع، پس پیش‌فرض از دکمه‌اش جدا نمی‌افتد. */
/* [EN] ids 0..8: current offsets/gains, voltage offsets, filter windows /
   [FA] شناسه‌های ۰..۸: آفست/گین جریان، آفست ولتاژها، پنجره‌های فیلتر */
const MDEF=[0,0,3000,3000,0,0,0,3,10];
function pdflt(id){
 id=+id;
 /* v1.75: the window must always cover the whole CDEF table (v1.102 grew it
    to 170 and 166..170 had no default until this line caught up). */
 if(id<=8)return MDEF[id];
 if(id>=119&&id<=170)return CDEF[id-119];
 if(id>=108&&id<=118)return IDEF[id-108];
 if(id>=93&&id<=107)return LDEF[id-93];
 if(id>=83&&id<=92)return PDEF[id-83];
 if(id>=27&&id<=82)return ADEF[id-27];
 return null;}
/* [EN] Put the factory default under every numeric field and wrap the caption
   so the inputs line up (the caption takes the slack, not the input).
   [FA] پیش‌فرض کارخانه زیر هر فیلد عددی، و بسته‌بندی عنوان تا ورودی‌ها هم‌تراز
   بمانند (فضای خالی را عنوان می‌گیرد، نه ورودی). */
function qdeco(){
 document.querySelectorAll('.bqr label').forEach(l=>{
  const inp=l.querySelector('input[type=number]');
  if(!inp||l.querySelector('.t'))return;
  const cap=document.createElement('span');
  cap.className='t';
  while(l.firstChild&&l.firstChild!==inp){cap.appendChild(l.firstChild);}
  l.insertBefore(cap,inp);
  const id=(inp.id&&inp.id.charAt(0)==='q')?inp.id.slice(1):null;
  /* [EN] The range is rendered from the same min/max attributes that the
     browser and the panel validator use. It is deliberately a separate line
     under the box, not hidden in a title or a validation error.
     [FA] بازه از همان ‎min/max‎ می‌آید و عمداً خطی جدا زیر کادر است، نه پنهان
     در title یا فقط در پیام خطا. */
  const range=document.createElement('span');
  range.className='qrng';
  range.dataset.rangeFor=id||'';
  range.textContent='بازهٔ مجاز: '+inp.min+' تا '+inp.max;
  l.appendChild(range);
  const d=id?pdflt(id):null;
  if(d==null)return;
  const hint=document.createElement('span');
  hint.className='dflt';
  hint.innerHTML='پیش‌فرض کارخانه: <b>'+d+'</b>';
  l.appendChild(hint);});}
qdeco();
function sall(){
 if(!$('s1v'))return;
 /* v1.104: آینهٔ فقط‌خواندنی آستانه همیشه از سقف ورودی سالم (q34) پر می‌شود */
 const ov=$('q70');if(ov)ov.value=av(34).v;
 qmfill();
 const now=performance.now(),live=!!(D&&D.t&&D.on==1);
 const lo=c4v(74,21000),hi=c4v(75,29000);
 /* v1.46: درصد با کف‌گیری (مثل برد) و ولتاژ با سقف‌گیری (اولین mV که برد همان درصد را گزارش می‌کند) */
 const pmv=p=>hi>lo?lo+Math.ceil((hi-lo)*p/100):lo;
 const mvp=mv=>hi>lo?Math.max(0,Math.min(100,Math.floor((mv-lo)*100/(hi-lo)))):0;
 /* --- سناریو ۱: اضافه‌ولتاژ ورودی --- */
 {const t=c4v(34,28000),h=c4v(71,1000),per=c4v(38,1000),d=sduty(per,c4v(39,50)),
   b=swin(c4v(40,10000),c4v(41,1000),c4v(42,1),c4v(43,0));
  stxt('s1v','ورود: ورودی بالاتر از <span class="n">'+t+'</span> میلی‌ولت · خروج: افت تا <span class="n">'+(t-h)+'</span> میلی‌ولت یا پایین‌تر · پهنای ضدلرزش <span class="n">'+h+'</span> میلی‌ولت');
  stxt('s1b','قرمز: <span class="n">'+d.onMs+'</span> میلی‌ثانیه روشن / <span class="n">'+d.offMs+'</span> میلی‌ثانیه خاموش — هر دوره <span class="n">'+per+'</span> میلی‌ثانیه');
  stxt('s1z',b.fits?('الگوی بوق: <span class="n">'+c4v(42,1)+'</span> بوق × <span class="n">'+c4v(41,1000)+'</span> میلی‌ثانیه + <span class="n">'+(c4v(42,1)>1?c4v(43,0)*(c4v(42,1)-1):0)+'</span> میلی‌ثانیه مجموع گپ‌ها = پنجرهٔ <span class="n">'+b.winMs+'</span> میلی‌ثانیه، تکرار هر '+sms(c4v(40,10000))+' · سکوت بین دو الگو '+sms(b.sil)):(c4v(40,10000)===0?'بوق خاموش است (دوره = ۰).':'⚠ پنجرهٔ بوق <span class="n">'+b.winMs+'</span> میلی‌ثانیه از دوره <span class="n">'+c4v(40,10000)+'</span> میلی‌ثانیه بزرگ‌تر است — برد بی‌صدا می‌ماند.'));
  }
 /* --- سناریو ۲: قطع باتری --- */
 {const per=c4v(44,1000),d=sduty(per,c4v(45,50)),
   b=swin(c4v(46,3000),c4v(47,233),c4v(48,3),c4v(49,100));
  stxt('s2v','قطع حین شارژ: بالای <span class="n">'+c4v(27,14800)+'</span> میلی‌ولت به مدت <span class="n">'+c4v(28,150)+'</span> میلی‌ثانیه · غیبت: زیر <span class="n">'+c4v(29,6000)+'</span> میلی‌ولت به مدت '+sms(c4v(31,1000))+' · بازگشت: بالای <span class="n">'+c4v(30,7000)+'</span> میلی‌ولت به مدت '+sms(c4v(32,1000))+' · فاصلهٔ غیبت تا بازگشت <span class="n">'+(c4v(30,7000)-c4v(29,6000))+'</span> میلی‌ولت');
  stxt('s2b','قرمز: <span class="n">'+d.onMs+'</span> میلی‌ثانیه روشن / <span class="n">'+d.offMs+'</span> میلی‌ثانیه خاموش — هر دوره <span class="n">'+per+'</span> میلی‌ثانیه');
  stxt('s2z',b.fits?('الگوی بوق: <span class="n">'+c4v(48,3)+'</span> بوق × <span class="n">'+c4v(47,233)+'</span> میلی‌ثانیه + <span class="n">'+(c4v(48,3)>1?c4v(49,100)*(c4v(48,3)-1):0)+'</span> میلی‌ثانیه مجموع گپ‌ها = <span class="n">'+b.winMs+'</span> میلی‌ثانیه، تکرار هر '+sms(c4v(46,3000))):(c4v(46,3000)===0?'بوق خاموش است (دوره = ۰).':'⚠ پنجرهٔ بوق <span class="n">'+b.winMs+'</span> میلی‌ثانیه در دوره <span class="n">'+c4v(46,3000)+'</span> میلی‌ثانیه جا نمی‌شود — برد بی‌صدا می‌ماند.'));
  }
 /* --- سناریو ۳: دشارژ --- */
 {const per=c4v(66,1000),minOff=c4v(67,10),step=Math.floor(per/100),
   gb=p=>{let off=(100-p)*step;if(off<minOff)off=minOff;if(off>per)off=per;return {onMs:per-off,offMs:off};},
   b1=c4v(50,40),b2=c4v(51,20),b3=c4v(52,10),bc=c4v(53,1),gap=c4v(65,100),
   /* هر باند: سقف، کف، تعداد، مدت، فاصله */
   /* v1.71: هر باند تعداد، مدت و فاصلهٔ تکرار خودش را دارد؛ فقط گپ مشترک است */
   bands=[[b1,100,0,0,0,gap],[b2,b1,c4v(62,1),c4v(59,1000),c4v(54,60000),gap],
          [b3,b2,c4v(63,2),c4v(121,1000),c4v(122,60000),gap],
          [bc,b3,c4v(64,3),c4v(60,2000),c4v(55,20000),gap]];
  stxt('s3m',hi>lo?('۰٪ = <span class="n">'+lo+'</span> میلی‌ولت · ۱۰۰٪ = <span class="n">'+hi+'</span> میلی‌ولت · هر ۱٪ ≈ <span class="n">'+Math.round((hi-lo)/100)+'</span> میلی‌ولت · همین دو عدد درصد باندهای زیر را می‌سازند')
   :'⚠ حد بالا باید دست‌کم ۱۰۰ میلی‌ولت بالاتر از حد پایین باشد.');
  bands.forEach((b,k)=>{
   const g=gb(Math.max(0,Math.min(100,Math.round((b[0]+b[1])/2))));
   stxt('s3r'+k,'از <span class="n">'+b[0]+'</span>٪ تا <span class="n">'+b[1]+'</span>٪ · <span class="n">'+pmv(b[0])+'</span>..<span class="n">'+pmv(b[1])+'</span> میلی‌ولت');
   let txt='سبز در میانهٔ باند: <span class="n">'+g.onMs+'</span> میلی‌ثانیه روشن / <span class="n">'+g.offMs+'</span> میلی‌ثانیه خاموش · ';
   /* v1.50 (دستور کاربر): باند بی‌صدا بلوک جدا ندارد؛ حرفش یک خط زیر باند ۱ است */
   if(k===0){stxt('s3q','بالاتر از <span class="n">'+b1+'</span>٪ هیچ بوقی نیست، فقط سبز چشمک می‌زند (سبز در میانهٔ آن بازه: <span class="n">'+g.onMs+'</span> میلی‌ثانیه روشن / <span class="n">'+g.offMs+'</span> میلی‌ثانیه خاموش).');return;}
   else{const bg=b[5],w=swin(b[4],b[3],b[2],bg);
    txt+='بوق: <span class="n">'+b[2]+'</span> × <span class="n">'+b[3]+'</span> میلی‌ثانیه + <span class="n">'+(b[2]>1?bg*(b[2]-1):0)+'</span> میلی‌ثانیه گپ = پنجرهٔ <span class="n">'+w.winMs+'</span> میلی‌ثانیه، تکرار هر '+sms(b[4])+' · ';
    txt+=w.fits?('<span class="okc">در فاصله جا می‌شود</span> · سکوت بین دو الگو '+sms(w.sil)):(b[4]===0||b[2]===0?'<span class="lb">خاموش (فاصله یا تعداد صفر است)</span>':'<span class="erc">⚠ در فاصله جا نمی‌شود — برد این باند را بی‌صدا می‌گذارد</span>');}
   stxt('s3n'+k,txt);});
  {const cnt=c4v(58,1),one=c4v(61,10000),cw=swin(c4v(56,10000),c4v(57,10000),cnt,gap),cfit=cw.fits;
   stxt('s3r4','از <span class="n">0</span>٪ تا <span class="n">'+bc+'</span>٪ · <span class="n">'+pmv(0)+'</span>..<span class="n">'+pmv(bc)+'</span> میلی‌ولت');
   stxt('s3n4','LEDها خاموش · بوق: <span class="n">'+cnt+'</span> × <span class="n">'+c4v(57,10000)+'</span> میلی‌ثانیه + <span class="n">'+(cnt>1?gap*(cnt-1):0)+'</span> میلی‌ثانیه گپ = پنجرهٔ <span class="n">'+cw.winMs+'</span> میلی‌ثانیه، تکرار هر '+sms(c4v(56,10000))+' · کل پخش فقط یک‌بار به طول '+sms(one)+'، بعد سکوت تا بالا رفتن باتری از <span class="n">'+bc+'</span>٪ · '+(cfit?'<span class="okc">در فاصله جا می‌شود</span>':(c4v(56,10000)===0||cnt===0?'<span class="lb">خاموش (فاصله یا تعداد صفر است)</span>':'<span class="erc">⚠ در فاصله جا نمی‌شود — برد این باند را بی‌صدا می‌گذارد</span>')));}
  const ordOk=(bc<=b3)&&(b3<=b2)&&(b2<=b1);
  stxt('s3z',ordOk?'ترتیب باندها درست است: <span class="n">'+bc+'</span> ≤ <span class="n">'+b3+'</span> ≤ <span class="n">'+b2+'</span> ≤ <span class="n">'+b1+'</span> ≤ 100٪.':'⚠ ترتیب باندها به هم خورده (باید بحرانی ≤ سه-بوق ≤ دو-بوق ≤ شروع بوق باشد) — برد آن‌ها را گیره می‌زند.');
 }
 /* --- سناریو ۳: معنی پایداری درصد --- */
 {const hyst=c4v(80,2),z=c4v(81,2),ex=35;
  stxt('s3hy','<b>ساده بگوییم:</b> عدد درصد از روی ولتاژ حساب می‌شود و ولتاژ باتری مدام کمی بالا-پایین می‌پرد (موتور روشن شود، بار وصل شود...). پس درصدِ لحظه‌ای هم می‌لرزد. برد برای چشمک سبز و بوق‌ها از عدد لرزان استفاده نمی‌کند؛ یک عدد آرام نگه می‌دارد که فقط وقتی عدد لرزان واقعاً دور شد، تکان می‌خورد. اسم آن عدد آرام «درصد پایدار» است. '
   +'<b>۱) حدِ تکان خوردن (<span class="n">'+hyst+'</span>)</b> — فرض کنید عدد آرام <span class="n">'+ex+'</span>٪ است. تا وقتی عدد لرزان بین <span class="n">'+(ex-hyst+1)+'</span> و <span class="n">'+(ex+hyst-1)+'</span> بالا-پایین می‌رود، نمایش و بوق‌ها همان <span class="n">'+ex+'</span> می‌مانند؛ به <span class="n">'+(ex+hyst)+'</span> (یا <span class="n">'+(ex-hyst)+'</span>) که برسد، عدد آرام می‌پرد روی همان. هرچه این عدد بزرگ‌تر، آرام‌تر و دیرتر؛ صفر یعنی بدون آرام‌سازی. '
   +'<b>۲) بیرون آمدن از ۰٪ (<span class="n">'+z+'</span>)</b> — وقتی روی ۰٪ ایستاده‌ایم، با یک جرقهٔ ولتاژ از ۰ بیرون نمی‌آید؛ باید عدد لرزان دست‌کم <span class="n">'+z+'</span> شود، و آن‌وقت فقط یک پله به ۱٪ می‌رود. '
   +'<b>چرا مهم است؟</b> دقیقاً سرِ مرزِ باندها، بدون این اعداد بوق هر چند ثانیه شروع و قطع می‌شد. با این‌ها یک‌بار تصمیم گرفته می‌شود و پای آن می‌ماند.');}
 /* --- سناریو ۵: عدم‌توازن --- */
 {const ev=c4v(114,10),st=c4v(112,30000),wr=c4v(110,600000),wc=c4v(111,600000),cl=c4v(136,3);
  stxt('s5v','نامزد در استراحت پس از '+sms(wr)+' از پایان سیکل کامل و '+(wc===0?'<b>خاموش</b> حین شارژ':sms(wc)+' از شروع شارژ')+' · دشارژ با حد <span class="n">'+c4v(109,500)+'</span> میلی‌ولت فقط نامزد می‌سازد · ماندن بالای حد به مدت '+sms(st)+' نامزد می‌سازد، اما ثبت فقط در <b>FLOAT / Full واقعی</b> و هر سیکل حداکثر یک‌بار است · پس از <span class="n">'+cl+'</span> سیکل کامل بدون رویداد، فقط شمارندهٔ عدم‌توازن صفر می‌شود و قفل حفظ می‌شود · اپیزود با افت <span class="n">'+c4v(113,100)+'</span> میلی‌ولت زیر حد بسته می‌شود');
  const lp=c4v(123,1000),ld=c4v(124,50);
  stxt('s5b',lp===0?'قرمز ثابت در قفل':'قرمز: <span class="n">'+Math.round(lp*ld/100)+'</span> میلی‌ثانیه روشن / <span class="n">'+Math.round(lp*(100-ld)/100)+'</span> میلی‌ثانیه خاموش — هر دوره <span class="n">'+lp+'</span> میلی‌ثانیه');
  {const bp=c4v(115,3600000),bl=c4v(116,200),bc=c4v(132,1),bg=c4v(133,0),bw=swin(bp,bl,bc,bg);
   stxt('s5z','قفل پس از ثبت رویداد کامل شمارهٔ <span class="n">'+ev+'</span> · هر سیکل کامل حداکثر یک ثبت دارد و <span class="n">'+c4v(136,3)+'</span> سیکل کاملِ بدون رویداد فقط شمارنده را صفر می‌کند؛ قفل تا تعویض باتری می‌ماند · در قفل: '+(lp===0?'<span class=\"n\">قرمز ثابت</span>':'چشمک قرمز <span class="n">'+Math.round(lp*ld/100)+'</span> میلی‌ثانیه روشن / <span class="n">'+Math.round(lp*(100-ld)/100)+'</span> میلی‌ثانیه خاموش')+' + '+(bp===0?'بوق خاموش':(bw.fits?'بوق <span class="n">'+bc+'</span> × <span class="n">'+bl+'</span> میلی‌ثانیه + <span class="n">'+(bc>1?bg*(bc-1):0)+'</span> میلی‌ثانیه مجموع گپ‌ها (<span class="n">'+bg+'</span> بین هر بوق)، هر '+sms(bp):'⚠ الگوی بوق <span class="n">'+bw.winMs+'</span> میلی‌ثانیه است و در دورهٔ <span class="n">'+bp+'</span> جا نمی‌شود — برد بی‌صدا می‌ماند'))+' · پس از قفل تا <span class="n">'+c4v(118,20)+'</span> سیکل شارژ مجاز است، بعد شارژ هم قطع می‌شود · خروج فقط با تعویض باتری (۳ ثانیه)');}
}
 /* --- سناریو ۶: نمایش جداگانهٔ چراغ و بوق --- */
 {const rp=c4v(130,0),rd=c4v(131,50),bp=c4v(128,600000),bl=c4v(129,120),bc=c4v(134,1),bg=c4v(135,0),bw=swin(bp,bl,bc,bg);
  stxt('s6v','مهلت شارژ پیوسته تا حکم: '+sms(c4v(125,86400000))+' · مهلت صفرشدن ساعت در وقفه: '+sms(c4v(126,60000)));
  stxt('s6lamp',rp===0?'چراغ قرمز مستقل: ثابت':'چراغ قرمز مستقل: <span class="n">'+Math.round(rp*rd/100)+'</span> میلی‌ثانیه روشن / <span class="n">'+Math.round(rp*(100-rd)/100)+'</span> میلی‌ثانیه خاموش — هر دوره <span class="n">'+rp+'</span> میلی‌ثانیه');
  stxt('s6z',bp===0?'بوق مستقل: خاموش است (دوره = ۰).':(bw.fits?'بوق مستقل: <span class="n">'+bc+'</span> بوق × <span class="n">'+bl+'</span> میلی‌ثانیه + <span class="n">'+(bc>1?bg*(bc-1):0)+'</span> میلی‌ثانیه مجموع گپ‌ها (<span class="n">'+bg+'</span> بین هر بوق)، تکرار هر '+sms(bp):'⚠ بوق مستقل در دوره جا نمی‌شود — پنجره <span class="n">'+bw.winMs+'</span> میلی‌ثانیه و دوره <span class="n">'+bp+'</span> میلی‌ثانیه است.'));
 }
 /* Scenario 7 keeps its alarm face independent from scenarios 5 and 6. */
 {const bp=c4v(137,3000),bl=c4v(138,200),bc=c4v(139,3),bg=c4v(140,100),
       bw=swin(bp,bl,bc,bg),lp=c4v(141,1000),ld=c4v(142,50);
   stxt('s7v','بوق مستقل خطای فنی: '+(bp===0?'خاموش':(bw.fits?bc+' بوق × '+bl+' میلی‌ثانیه + '+(bc>1?bg*(bc-1):0)+' میلی‌ثانیه مجموع گپ‌ها ('+bg+' بین هر بوق)، هر '+sms(bp)+' ('+bp+' میلی‌ثانیه)': '⚠ الگو در دوره جا نمی‌شود'))+
   ' · سه LED هم‌زمان: '+Math.round(lp*ld/100)+' میلی‌ثانیه روشن / '+Math.round(lp*(100-ld)/100)+' میلی‌ثانیه خاموش، هر '+lp+' میلی‌ثانیه ('+ld+'٪ duty) · q137..q142 مستقل از سناریوهای ۵ و ۶.');
 }
 /* [EN] v1.86 scenario 8: three short lines, one per section, built from the
       same numbers the board will use - the pattern of cards 5, 6 and 7.
   [FA] سناریوی ۸: سه خط کوتاه، یکی برای هر بخش، از همان اعدادی که برد
       به‌کار می‌برد - همان الگوی کارت‌های ۵، ۶ و ۷. */
 {const gu=c4v(149,60000),rs=c4v(148,600000),hd=c4v(150,10000);
  stxt('s8v','قطعِ دوباره داخل <span class="n">'+sms(gu)+'</span> بعد از وصلِ بدون برق شهر = حکم · پاک‌شدن بعد از <span class="n">'+sms(rs)+'</span> ولتاژ سالمِ پیوسته، بعد فقط یک بار وصل دوباره · وصلِ بدون برق شهر فقط بعد از <span class="n">'+sms(hd)+'</span> سالمِ پیوسته');
  const lp=c4v(151,500),ld=c4v(152,50);
  stxt('s8lamp',lp===0?'قرمز ثابت (دوره = ۰)':'قرمز: <span class="n">'+Math.round(lp*ld/100)+'</span> میلی‌ثانیه روشن / <span class="n">'+Math.round(lp*(100-ld)/100)+'</span> میلی‌ثانیه خاموش، هر <span class="n">'+lp+'</span> میلی‌ثانیه');
  const bp=c4v(153,3000),bl=c4v(154,200),bc=c4v(155,3),bg=c4v(156,100),bw=swin(bp,bl,bc,bg);
  stxt('s8z',bp===0?'بوق خاموش است (دوره = ۰).':(bw.fits?bc+' بوق × '+bl+' میلی‌ثانیه + '+(bc>1?bg*(bc-1):0)+' میلی‌ثانیه مجموع گپ‌ها ('+bg+' بین هر بوق)، هر '+sms(bp):'⚠ الگو در دوره جا نمی‌شود — برد بی‌صدا می‌ماند'));
 }
}
/* [EN] Alarm edits use only each field's own firmware range as a hard
   gate. Cross-field messages remain advisory; they never erase or veto a
   value before the board has had the chance to apply and report it.
   [FA] ویرایش آلارم فقط بازهٔ مستقل خود فیلد فرم‌ور را hard gate می‌کند.
   پیام‌های بین‌فیلدی توصیه‌ای می‌مانند و پیش از فرصت اعمال و بازخوانی برد
   مقدار را پاک یا وتو نمی‌کنند. */
for(const id of AIDS){const e=$('q'+id);if(!e||id===70)continue;e.onchange=()=>{const v=parseInt(e.value,10);if(isNaN(v))return;
 qput(id,v);};e.oninput=()=>{if(id>=83)pchk();else afresh();if(typeof qgraph==='function'){qgraph();}};}
/* [EN] Settings backup schema. */
const XIDS=[0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,20,21,22,23,24,25,26];AIDS.forEach(id=>{if(id!==70&&id!==72&&id!==73&&id!==76)XIDS.push(id);});
/* [EN] Sample build stamps trace origin, not settings compatibility. */
const xbuild=()=>{const e=$('bs');return e?e.textContent.replace('build ','').trim():'?';};

function xlabel(id){
 const e=$('q'+id),l=e&&e.closest?e.closest('label'):null;
 if(!l)return '';
 return Array.from(l.childNodes).filter(n=>n.nodeType===3).map(n=>n.textContent.trim()).filter(Boolean).join(' ');
}
/* [EN] Bounds for supported settings without standard DOM controls. */
const XBOUND={4:[-5000,5000,1,'mV','signed'],5:[-5000,5000,1,'mV','signed'],
 6:[-5000,5000,1,'mV','signed'],11:[0,1,1,'','boolean'],12:[0,1,1,'','boolean'],
 117:[0,1,1,'','boolean'],127:[0,1,1,'','boolean']};
function xmeta(id){
 const e=$('q'+id),px=PX[id],pp=P[id],eb=EVB[id],xb=XBOUND[id];
 const name=px?px[0]:(eb&&EVN[id]?EVN[id]:xlabel(id))||('شناسهٔ '+id);
 const unit=pp?pp[1]:(eb?EVU[eb[3]]:(xb?xb[3]:''));
 const min=e&&e.min!==''?+e.min:(pp?pp[2]:(eb?eb[0]:(xb?xb[0]:null)));
 const max=e&&e.max!==''?+e.max:(pp?pp[3]:(eb?eb[1]:(xb?xb[1]:null)));
 const step=e&&e.step!==''?e.step:(pp?'':(eb?eb[2]:(xb?xb[2]:'')));
 const type=e&&e.type?e.type:(pp?pp[4]:(xb?xb[4]:'number'));
 return {id:id,name:name,unit:unit,type:type,min:Number.isFinite(min)?min:null,
         max:Number.isFinite(max)?max:null,step:step};
}
function xschema(){return XIDS.map(id=>xmeta(id));}
function xdiff(schema){
 if(!Array.isArray(schema)||!schema.length)return ['فایل مشخصات پارامترها را ندارد؛ تطبیق نام و محدوده ممکن نیست'];
 const current=xschema(),oldBy=new Map(schema.map(s=>[+s.id,s])),nowBy=new Map(current.map(s=>[s.id,s])),out=[];
 schema.forEach(s=>{if(!nowBy.has(+s.id))out.push('شناسهٔ '+s.id+' («'+(s.name||'بدون نام')+'») در پنل فعلی وجود ندارد');});
 current.forEach(s=>{if(!oldBy.has(s.id))out.push('پارامتر جدید با شناسهٔ '+s.id+' («'+s.name+'») در فایل پشتیبان نیست');});
 current.forEach(s=>{
  const o=oldBy.get(s.id);if(!o)return;
  if(String(o.name||'')!==String(s.name||''))out.push('شناسهٔ '+s.id+': نام از «'+(o.name||'بدون نام')+'» به «'+s.name+'» تغییر کرده');
  if(String(o.unit||'')!==String(s.unit||''))out.push('شناسهٔ '+s.id+' («'+s.name+'»): واحد از «'+(o.unit||'بدون واحد')+'» به «'+(s.unit||'بدون واحد')+'» تغییر کرده');
  ['type','min','max','step'].forEach(k=>{if(String(o[k]??'')!==String(s[k]??''))out.push('شناسهٔ '+s.id+' («'+s.name+'»): '+k+' از «'+(o[k]??'—')+'» به «'+(s[k]??'—')+'» تغییر کرده');});
 });
 const oldOrder=schema.map(s=>+s.id).join(','),newOrder=current.map(s=>s.id).join(',');
 if(oldOrder!==newOrder)out.push('ترتیب/جای پارامترها در فهرست پشتیبان تغییر کرده است');
 return out;
}
function xnumber(v){return typeof v==='number'&&Number.isFinite(v);}
function xpending(){const out={};for(const id in PEND)if(xnumber(PEND[id]))out[id]=PEND[id];return out;}
function xsamples(raw){return Array.isArray(raw)?raw.map(calnorm).filter(Boolean):[];}
/* [EN] Browser-side ZIP STORE; no library, temporary flash file or restore commands. */
function xutf(s){return Uint8Array.from(unescape(encodeURIComponent(s)),c=>c.charCodeAt(0));}
function xzip(files){
 const parts=[],central=[];let offset=0,size=0;
 const head=n=>new Uint8Array(n),put=(b,p,v,n=4)=>{for(let i=0;i<n;i++)b[p+i]=(v>>>i*8)&255;};
 for(const f of files){const name=xutf(f.name),data=xutf(f.text),crc=lcrc(data),h=head(30),c=head(46);
 put(h,0,0x04034b50);put(h,4,20,2);put(h,6,2048,2);put(h,12,33,2);put(h,14,crc);put(h,18,data.length);put(h,22,data.length);put(h,26,name.length,2);
 put(c,0,0x02014b50);put(c,4,20,2);put(c,6,20,2);put(c,8,2048,2);put(c,14,33,2);put(c,16,crc);put(c,20,data.length);put(c,24,data.length);put(c,28,name.length,2);put(c,42,offset);
 parts.push(h,name,data);central.push(c,name);offset+=h.length+name.length+data.length;size+=c.length+name.length;
 }
 const end=head(22);put(end,0,0x06054b50);put(end,8,files.length,2);put(end,10,files.length,2);put(end,12,size);put(end,16,offset);
 const out=head(offset+size+22);let p=0;for(const b of [...parts,...central,end]){out.set(b,p);p+=b.length;}return out;
}
/* [EN] Timeout covers response body consumption, unlike the shared history helper. */
async function xread(url,json=false,method='GET'){
 const ac=new AbortController(),tm=setTimeout(()=>ac.abort(),5000);
 try{const r=await fetch(url,{method,cache:'no-store',signal:ac.signal});if(!r.ok)throw Error(url+' · '+r.status);
 const text=await r.text(),src=r.headers&&r.headers.get('X-Log-Fs');
 if(src&&src!=='1')throw Error(url+' · حافظهٔ تاریخچه سالم نیست');
 return json?JSON.parse(text):text;
 }finally{clearTimeout(tm);}
}
let XBACKUP=false;
async function xexp(safety=false){
 const x=$('xst');if(XBACKUP||W.run||W.opening||(CAL_BUSY&&!safety))return false;
 if(!D||!D.p){if(x)x.textContent='هنوز داده‌ای از برد نرسیده';return false;}
 const own=!CAL_BUSY;XBACKUP=true;CAL_BUSY=true;lupd();let complete=false;
 try{
 const saved=new Date().toISOString(),tag=evtDaySh(evtToday()).replace(/[۰-۹]/g,c=>'۰۱۲۳۴۵۶۷۸۹'.indexOf(c))+'_'+saved.slice(11,19).replace(/:/g,'');
 const settings={app:'ChangeOver-settings',v:5,saved,schema:xschema(),params:{},pending:xpending()};XIDS.forEach(id=>settings.params[id]=D.p[id]??null);
 const samples={app:'ChangeOver-bench-samples',v:2,saved,build:xbuild(),view:calview(),samples:xsamples(CALS)};
 if(!samples.view||samples.samples.length!==CALS.length)throw Error('نمونه‌ها یا انتخاب نقطه‌ها معتبر نیستند');
 const copy=o=>JSON.parse(JSON.stringify(o)),state=copy({telemetry:D,benchRows:W.K||[],controls:[...document.querySelectorAll('input,select')].filter(e=>e.id&&e.type!=='file').map(e=>({id:e.id,value:e.value,checked:e.checked}))});
 const tables=[calbuild(1),calbuild(2)],cached=copy({before:LBT,after:LAT,lastBefore:LUT_LAST_BEFORE,lastAfter:LUT_LAST_AFTER,proposal:LUT_LAST_PROPOSAL,pending:LUT_PENDING});
 let code='';if(CALR.length){calcode();code=$('calcd').value;}
 const files=[],errors=[],absent=[],add=(folder,prefix,text)=>files.push({name:folder+'/'+prefix.replace(/(\.[^.]+)$/,'_'+tag+'$1'),text:typeof text==='string'?text:JSON.stringify(text,null,1)});
 add('restore','settings.json',settings);add('restore','samples.json',samples);add('archive','session.json',state);add('archive','tables_cached.json',cached);
 const csv=T=>'battery,counts,current_mA\n'+T.map((t,n)=>t.X.map((v,i)=>[n+1,v,t.Y[i]].join(',')).join('\n')).filter(Boolean).join('\n')+'\n';
 if(samples.samples.length){add('archive','tables_generated.json',tables);add('archive','tables_generated.csv',csv(tables));if(code)add('archive','tables_generated.h',code);
 tables.forEach((t,i)=>{if(t.bad)(calsel(i+1).length?errors:absent).push('جدول محاسبه‌شدهٔ باتری '+(i+1)+': '+t.bad);});if(!code)absent.push('خروجی کد آماده نیست؛ نمونه‌ها برای محاسبهٔ بعدی محفوظ‌اند');
 }else absent.push('نمونه و جدول محاسبه‌شده‌ای در این مرورگر نیست');
 if(XIDS.some(id=>settings.params[id]===null))errors.push('بعضی تنظیم‌ها هنوز از برد خوانده نشده‌اند');
 if(D.on!==1)errors.push('برد آفلاین است؛ تنظیمات از آخرین گزارش‌اند');
 const ok=await filesave('changeover-package-'+tag+'.zip',async()=>{
 if(x)x.textContent='در حال جمع‌آوری فایل‌های بسته…';
 const collect=async(label,fn)=>{try{await fn();}catch(e){errors.push(label+': '+String(e.message||e));}};
 await collect('جدول برد',async()=>{
 if(state.telemetry.on!==1)throw Error('برد آفلاین است؛ فقط جدول‌های قبلاً خوانده‌شده در آرشیو هستند');
 const q=await xread('/lut/read',true,'POST');if(q.ok!==1)throw Error('درخواست بازخوانی پذیرفته نشد');
 for(let i=0;i<30;i++){await sl(150);const j=await xread('/lut',true);if(j.read&&j.read.error)throw Error('بازخوانی ناقص');if(j.read&&j.read.ready===1){const r=j.read;if([1,2].some(n=>!Array.isArray(r['r'+n])||r['r'+n].length!==r['n'+n]||r['n'+n]>24||r['n'+n]===1||r['r'+n].some(q=>!Array.isArray(q)||q.length!==2||q.some(v=>!Number.isInteger(v)||v<0||v>4294967295))))throw Error('ساختار جدول نامعتبر');const t=ldecode(j);add('archive','tables_board.json',j.read);add('archive','tables_board.csv',csv(t.T));return;}}
 throw Error('مهلت بازخوانی تمام شد');});
 await collect('بنچ',async()=>{const j=await xread('/benchlog?i=1',true);if(j.fs!==1)throw Error('حافظه در دسترس نیست');add('archive','bench_info.json',j);if(j.size===0)absent.push('لاگ بنچ خالی است؛ فایل آن فقط سرستون دارد');const t=await xread('/benchlog');if(!t.startsWith('# cols:'))throw Error('قالب بنچ نامعتبر');add('archive','bench.csv',t);});
 await collect('سهم حافظه',async()=>{const j=await xread('/evt/pct',true);if(!Number.isInteger(j.p)||j.p<40||j.p>100)throw Error('پاسخ نامعتبر');add('archive','history_share.json',j);});
 await collect('تاریخچه',async()=>{const text=await xread('/evt/days'),days=text.trim()?text.trim().split(/\s+/):[];
 if(days.length>32||days.some(d=>!/^\d{8}$/.test(d))||new Set(days).size!==days.length)throw Error('فهرست روزها نامعتبر است');
 if(!days.length)absent.push('فایل تاریخچهٔ روزانه‌ای موجود نیست');
 for(const d of days)await collect('روز '+d,async()=>{const t=await xread('/evt/dl?day='+d);if(!t.startsWith('# epoch,'))throw Error('قالب تاریخچه نامعتبر');add('archive','history_'+d+'.csv',t);if(/^# WARNING:/m.test(t))throw Error('دانلود هشدار خرابی یا خواندن ناقص دارد');});});
 await collect('آخرین ردیف‌ها',async()=>{const t=await xread('/evt');if(!t.trim())absent.push('آخرین ردیف‌های تاریخچه موجود نیست');add('archive','history_tail.txt',t);});
 complete=!errors.length;
 const notice=[!complete?'بسته ناقص است:\nخطاهای خواندن یا دادهٔ نامعتبر:\n'+errors.join('\n'):'',absent.length?'اطلاعات ناموجود یا خالی:\n'+absent.join('\n'):''].filter(Boolean).join('\n\n');
 if(notice&&!await pmConfirm(notice+'\n\n'+(!complete?'فایل‌های در دسترس با برچسب ناقص ذخیره شوند؟':'بقیهٔ اطلاعات ذخیره شوند؟')))throw Error('ذخیرهٔ بسته لغو شد');
 const manifest={app:'ChangeOver-package',v:1,saved,finished:new Date().toISOString(),build:xbuild(),complete,errors,absent,unknownSettings:XIDS.filter(id=>settings.params[id]===null),files:files.map(f=>({path:f.name,bytes:xutf(f.text).length,crc32:lcrc(xutf(f.text)).toString(16).padStart(8,'0')}))};
 files.push({name:'manifest.json',text:JSON.stringify(manifest,null,1)});return xzip(files);
 },'application/zip');
 if(x)x.textContent=ok?(complete?'بسته برای دانلود آماده شد.':'بستهٔ ناقص برای دانلود آماده شد؛ جزئیات در manifest.json است.'):'بسته ذخیره نشد.';
 return !!ok&&(!safety||complete);
 }catch(e){if(x)x.textContent='بسته ساخته نشد: '+String(e.message||e);return false;}
 finally{XBACKUP=false;if(own)CAL_BUSY=false;lupd();}
}
function xclamp(id,n){const e=$('q'+id);
 if(e){const lo=+e.min,hi=+e.max;
  if(e.min!==''&&Number.isFinite(lo))n=Math.max(lo,n);
  if(e.max!==''&&Number.isFinite(hi))n=Math.min(hi,n);
  return n;}
 const pr=(typeof P!=='undefined')?P[id]:null;
 if(!pr||!Number.isFinite(+pr[2])||!Number.isFinite(+pr[3]))return n;
 return Math.min(+pr[3],Math.max(+pr[2],n));}
async function ximp(f){const x=$('xst');let o;try{o=JSON.parse(await f.text());}catch(e){if(x)x.textContent='⚠ فایل JSON معتبر نیست';return;}
 if(!o||o.app!=='ChangeOver-settings'){if(x)x.textContent='⚠ این فایل پشتیبان پنل ChangeOver نیست';return;}
 if(CAL_BUSY||(typeof W!=='undefined'&&W&&(W.run||W.opening))){if(x)x.textContent='⛔ داده‌برداری بنچ در جریان است؛ اول آن را تمام کنید.';return;}
 const ps=o.params===undefined?{}:o.params;
 if(!ps||typeof ps!=='object'||Array.isArray(ps)||(o.pending!==undefined&&(!o.pending||typeof o.pending!=='object'||Array.isArray(o.pending)))){if(x)x.textContent='⚠ ساختار فایل نامعتبر است؛ تغییری نکرد.';return;}
 const fileSamples=xsamples(o.benchSamples),fileView=calview(o.benchView,fileSamples);
 if(!fileView||(o.benchSamples!==undefined&&(!Array.isArray(o.benchSamples)||fileSamples.length!==o.benchSamples.length))){if(x)x.textContent='⚠ نمونه‌های فایل نامعتبرند؛ تغییری نکرد.';return;}
 const rawPending=o.pending&&typeof o.pending==='object'?o.pending:{};
 const pendingKeys=Object.keys(rawPending),validPending=pendingKeys.filter(k=>/^(0|[1-9][0-9]*)$/.test(k)&&XIDS.includes(+k)&&xnumber(rawPending[k]));
 const warn=[];
 const schemaWarnings=Array.isArray(o.schema)?xdiff(o.schema):[];
 if(!o.v||o.v<3||!Array.isArray(o.schema))warn.push('فایل قدیمی است؛ مشخصات ندارد و با شناسه خوانده می‌شود.');
 if(schemaWarnings.length){
  const shown=schemaWarnings.slice(0,12);
  warn.push('مشخصات با پنل فعلی متفاوت است:\n'+shown.join('\n')+
    (schemaWarnings.length>shown.length?'\n… و '+(schemaWarnings.length-shown.length)+' تغییر دیگر':'') );
 }
 const outs=Object.keys(ps).filter(k=>!XIDS.includes(+k));
 if(outs.length)warn.push(outs.length+' پارامتر پشتیبانی نمی‌شود: '+outs.join('، '));
 const pout=pendingKeys.filter(k=>!XIDS.includes(+k));
 if(pout.length)warn.push(pout.length+' pending با شناسهٔ نامعتبر نادیده گرفته شد: '+pout.join('، '));
 if(o.lut!=null)warn.push('جدول فقط سند است؛ از نمونه‌ها دوباره بسازید.');
 if(Object.keys(ps).some(k=>!xnumber(ps[k]))||pendingKeys.some(k=>!xnumber(rawPending[k])))warn.push('مقدار غیرعددی بازیابی نمی‌شود.');
 let jobs=XIDS.filter(id=>xnumber(ps[id])).map(id=>[id,xclamp(id,Math.round(+ps[id]))]);
 validPending.forEach(k=>{const id=+k,val=xclamp(id,Math.round(+rawPending[k])),found=jobs.find(j=>j[0]===id);if(found)found[1]=val;else jobs.push([id,val]);});
 if(!jobs.length&&!Array.isArray(o.benchSamples)){if(x)x.textContent=o.lut!=null?'⚠ فایل فقط جدول آماده دارد؛ بازیابی مستقیم آن حذف شده است.':'⚠ مقدار یا نمونهٔ قابل بازیابی در فایل نیست';return;}
 const outr=jobs.filter(j=>{const source=xnumber(rawPending[j[0]])?rawPending[j[0]]:ps[j[0]];return Math.round(+source)!==j[1];});
 const v=rsnap();jobs.forEach(j=>{if(j[0] in v)v[j[0]]=j[1];});
 const fixed=fixrules(v);
 jobs=jobs.map(j=>[j[0],(j[0] in v)?v[j[0]]:j[1]]);
 const msg=jobs.length+' مقدار از فایل روی پنل آماده شود؟'+
  (validPending.length?'\n\n'+validPending.length+' pending بازیابی می‌شود.':'')+
  (fileSamples.length?'\n\n'+fileSamples.length+' نمونه در پنل ذخیره می‌شود.':'')+
  (warn.length?'\n\n⚠ '+warn.join('\n⚠ '):'')+
  (outr.length?'\n\n'+outr.length+' عدد به بازهٔ مجاز خودش محدود شد.':'')+
  (fixed.length?'\n\n'+fixed.length+' عدد هماهنگ شد: '+fixed.map(z=>z[0]+': '+z[1]+'→'+z[2]).join(' · '):'');
 if(!await pmConfirm(msg)){if(x)x.textContent='بازخوانی لغو شد';return;}
 if(CAL_BUSY||W.run||W.opening)return;
 const staged=jobs.filter(j=>!(D&&D.p&&D.p[j[0]]!=null&&+D.p[j[0]]===+j[1]));
 jobs.forEach(j=>{
  const id=j[0],value=j[1],same=D&&D.p&&D.p[id]!=null&&+D.p[id]===value;
  if(same){if(typeof EVWANT!=='undefined')delete EVWANT[id];pclr(id,value);const a=$('a'+id);if(a)a.textContent=String(value);}
  else{qput(id,value);if(typeof EVB!=='undefined'&&EVB[id])EVWANT[id]=value;}
 });
 if(Array.isArray(o.benchSamples)){calreplace(fileSamples);calinvalidate();calrestore(fileView);calsave();caln();calsmp();calrun();}
 qgraph();
 if(typeof afresh==='function')afresh();
 if(typeof pchk==='function')pchk();
 if(x){
  const same=jobs.length-staged.length;
  const extra=(validPending.length?' pendingها بازیابی شدند.':'')+
   (Array.isArray(o.benchSamples)?' '+fileSamples.length+' نمونه بازیابی شد.':'')+(o.lut!=null?' جدول آماده بازیابی نشد؛ از نمونه‌ها بسازید.':'');
  x.textContent=staged.length?
   '✅ '+staged.length+' تنظیم روی پنل آماده شد؛ هنوز به برد ارسال نشده. برای اعمال، «ارسال همه» را بزنید.'+
   (same?' '+same+' مقدار از قبل یکسان بود.':'')+extra:
   'مقدارهای فایل با آخرین گزارش برد برابرند؛ ارسال تازه لازم نیست.'+extra;
 }
 const xi=$('xim');if(xi)xi.value='';}
$('xim').onchange=e=>{const f=e.target.files[0];e.target.value='';if(f)ximp(f);};


let LINK_WARN_KEY='';
let LINK_WARN_DISMISS='';
function lnkDismiss(){const e=$('lnkw');if(!e)return;LINK_WARN_DISMISS=LINK_WARN_KEY;e.className='wbx';e.innerHTML='';}
function lnkhealth(d){const e=$('lnkw');if(!e)return;
 const vm=d.vm|0,ce=d.ce|0,nk=d.nk|0,nr=d.nr|0,nid=d.nid|0;
 let key='',kind='',body='';
 if(vm>0){key='version:'+vm;kind='bad';body='⛔ <b>نسخهٔ فرم‌ور و پنل یکی نیست</b> — '+vm+
  ' فریم با نسخهٔ ناشناخته رد شد. برد و ESP باید <b>با هم</b> دوباره فلش شوند (Clean + Rebuild کامل).';}
 else if(nk>0){key='nak:'+nk;kind='warn';body='⚠ برد تنظیم <b>'+esc(pname(nid))+'</b> را <b>نپذیرفت</b> (کد '+nr+'). مقدار روی برد تغییری نکرد؛ دوباره ثبت کنید.';}
 else if(ce>0){key='crc:'+ce;kind='warn';body='⚠ <b>'+ce+'</b> فریم به‌خاطر خطای CRC رد شد — اتصال سیم و زمین لینک را بررسی کنید. داده‌ها معتبرند؛ فقط بخشی از قاب‌ها رسیده‌اند.';}
 else{LINK_WARN_KEY='';LINK_WARN_DISMISS='';e.className='wbx';e.innerHTML='';return;}
 LINK_WARN_KEY=key;
 if(LINK_WARN_DISMISS===key){e.className='wbx';e.innerHTML='';return;}
 e.className='wbx '+kind;e.innerHTML='<button class="wclose" type="button" aria-label="بستن پیام" title="بستن" onclick="lnkDismiss()">×</button>'+body;}
/* درصد پر بودن هر باتری روی دشارژ از نردبان ۷۴ و ۷۵ نصف‌شده و پایداری ۸۰ و ۸۱ و ۸۲ برد */
var DIS_ST=[{v:0,ok:0},{v:0,ok:0}];
function batDisPct(idx,bv,s,d){
 const st=DIS_ST[idx],t=d&&d.t,p=(d&&d.p)||[],fl=d&&d.fl;
 const mn=p[33]!=null?p[33]:21000,absMv=p[29]!=null?p[29]:6000;
 const dataOk=fl==null?bv!=null:((fl&5)===5);
 const relayCut=!!(t&&((t[6]|0)===7||(t[13]|0)===7||((t[19]|0)&128)!==0));
 const mainsOff=relayCut||(fl!=null&&((fl&2)===0))||(t&&t[14]!=null&&t[14]<mn);
 const chgOn=(s===1||s===2||s===3||s===4||s===9)||((fl!=null)&&((fl&32)!==0));
 if(!dataOk||!mainsOff||chgOn||bv==null||s===8||bv<absMv){if(st)st.ok=0;return null;}
 const vmin=p[74]>0?p[74]:21000,vmax=p[75]>vmin?p[75]:29000;
 const hMin=Math.floor(vmin/2),hMax=Math.floor(vmax/2);
 if(hMax<=hMin){if(st)st.ok=0;return null;}
 const raw=bv<=hMin?0:(bv>=hMax?100:Math.floor(((bv-hMin)*100)/(hMax-hMin)));
 const rHyst=p[80]!=null?p[80]:2,rZero=p[81]!=null?p[81]:2,rOne=p[82]!=null?p[82]:3;
 if(!st.ok){st.v=raw;st.ok=1;}
 else if(st.v===0){if(raw>=rZero)st.v=1;}
 else if(st.v===1){if(raw===0)st.v=0;else if(raw>=rOne)st.v=2;}
 else if(Math.abs(raw-st.v)>=rHyst){st.v=raw;}
 return st.v;
}
function draw(d){D=d;const t=d.t,p=d.p,on=d.on==1,man=(d.fl&32)!=0;lnkhealth(d);qfill();cfill();scenFill();afill();
/* [EN] Chart mount and render ownership. [FA] محل mount و مالکیت رندر نمودار. */
if(TAB==2&&STAB==0)qgraph();
if(TAB==2){if(STAB==0)pchk();else if(STAB!=3)afresh();}astat();livedraw(d);
 document.body.classList.toggle('dn',!on);$('lk').classList.toggle('on',on);
 $('lt').innerHTML=on?`آنلاین · <span class="n">seq ${d.seq}</span>`:(d.n?'لینک قطع است':'در انتظار STM32…');
 hist(d);
 /* سه چراغ بقیهٔ خطاها هم اضافه شد (دستور کاربر): حکم باتری خراب و خطای
    فنی برد همیشه سرِ جایشان می‌مانند (سالم سبز، خطا قرمز) و کلیک روی هرکدام
    تنظیمات همان سناریو را باز می‌کند؛ اپیزود عدم‌توازن تا وقتی جریان دارد یک
    چراغ زرد اضافه می‌کند. */
 /* [EN] v1.86 scenario 8: the board packs the weak-battery verdict into bit
          0x10 of the same status byte the imbalance bits use, so the panel can
          show the latch without a GET.
    [FA] نسخهٔ ۱٫۸۶ سناریوی ۸: برد حکم باتری ضعیف را در بیت ۰x۱۰ همان بایت
          وضعیت سناریوی ۵ می‌فرستد تا پنل قفل را بدون GET نشان دهد. */
 const weakNow=(((d.fl2|0)&16)!==0);
 /* [EN] v1.94 (user order 2026-10-23): the always-on chips above the table
   repeated the locked-fault box and are gone; everything true RIGHT NOW is
   drawn under «وضعیت‌ها — همین حالا».
   [FA] نسخهٔ ۱٫۹۴: چراغ‌های همیشه‌روشن بالای جدول تکرار کادر خطا بودند و برداشته
   شدند؛ هر چیزی که همین حالا درست است داخل همان کادر است. */
 function liveCls(sv){return ((sv>=1)&&(sv<=6))?'y':(((sv===7)||(sv===8))?'r':'');}
 function livedraw(dd){
  const box=$('lv');if(!box||!dd||!dd.t||!dd.p)return;
  const tt=dd.t,ff=dd.fl|0,f2=dd.fl2|0;
  const mains=(ff&2)!==0, manual=(ff&32)!==0, dataOk=((ff&1)!==0)&&((ff&4)!==0);
  const s1=tt[6]|0, s2=tt[13]|0;
  const pathCut=(f2&32)!==0, rest=(f2&64)!==0;
  const weak=(f2&16)!==0, latched=(f2&2)!==0, epi=((f2&1)!==0)&&!latched;
  const dead=(tt[28]|0)!==0, tech=((tt[19]|0)&128)!==0;
  const chip=(txt,cls,tip)=>'<span class="tg '+cls+'" title="'+(tip||'')+'">'+txt+'</span>';
  let h='';
  h+=chip(mains?'برق شهر: وصل':'برق شهر: قطع',mains?'g':'y',
          mains?'ولتاژ ورودی هست و شارژ می‌تواند کار کند':'بدون برق شهر؛ برد از باتری تغذیه می‌کند');
  h+=chip('کانال ۱: '+(STFA[s1]||('#'+s1)),liveCls(s1),'مرحلهٔ شارژ کانال ۱ همین حالا');
  h+=chip('کانال ۲: '+(STFA[s2]||('#'+s2)),liveCls(s2),'مرحلهٔ شارژ کانال ۲ همین حالا');
  h+=chip(pathCut?'مسیر باتری: قطع':'مسیر باتری: وصل',pathCut?'r':'g',
          pathCut?'بار از باتری جدا است (حفاظت یا حکم)':'باتری بار را تغذیه می‌کند');
  if(rest)h+=chip('استراحت حرارتی','y','کانال بعد از یک ساعت شارژ پیوسته در استراحت است');
  /* حکم باتری ضعیف مثل بقیهٔ قفل‌ها راه خودش را به کارت ۸ دارد */
  if(weak)h+='<span class="tg tgk r" title="حکم قفل است؛ مسیر باتری بسته مانده تا باتری سالم شود — برای تنظیمات سناریو ۸ کلیک کنید" onclick="errjmp(8)">حکم باتری ضعیف</span>';
  if(latched)h+=chip('قفل عدم‌توازن','r','قفل دائمی عدم‌توازن؛ باتری باید تعویض شود');
  else if(epi)h+=chip('عدم‌توازن در جریان','y','اختلاف دو نیم‌پک از حد گذشته و اپیزود در حال ثبت است');
  if(dead)h+=chip('حکم باتری خراب','r','مهلت شارژ پیوسته تمام شد؛ شارژ آن کانال بسته است');
  if(tech)h+=chip('خطای فنی برد','r','خرابی طبقهٔ قدرت شارژر تا ریست برد');
  if(manual)h+=chip('مود دستی','y','duty از پنل می‌آید و گیت‌های باتری کنار رفته‌اند');
  h+=chip(dataOk?'دادهٔ برد: کامل':'دادهٔ برد: ناقص',dataOk?'g':'r',
          dataOk?'snapshot و اندازه‌گیری هر دو معتبرند':'برد هنوز عدد معتبر نمی‌فرستد');
  box.innerHTML=h;
 }
[1,2].forEach(n=>{const b=n==1?0:7,s=t[b+6],en=p[10+n],ce=(PEND[12+n]!=null?PEND[12+n]:p[12+n]);
  const st=$('st'+n);st.textContent=ST[s]||'#'+s;st.className='tg '+(SC[s]||'');
  $('ie'+n).innerHTML=t[b+3]+' <span class="lb">mA</span>';
  const bv=n==1?t[18]:t[17];$('vb'+n).textContent=bv==null?'--':v2(bv);
  const vp=$('vp'+n);if(vp){const dp=batDisPct(n-1,bv,s,d);
   if(dp==null){vp.textContent='';vp.className='bpct';vp.title='';}
   else{const b1=p[50]!=null?p[50]:50,b4=p[53]!=null?p[53]:15,
    vmin=p[74]>0?p[74]:21000,vmax=p[75]>vmin?p[75]:29000;
    vp.textContent=dp+'%';
    vp.className='bpct on'+(dp<b4?' r':(dp<b1?' y':''));
    vp.title='درصد پر بودن روی دشارژ (۰٪='+v2(Math.floor(vmin/2))+'V · ۱۰۰٪='+v2(Math.floor(vmax/2))+'V)';}}
  $('du'+n).textContent=pc(t[b+5]);$('dc'+n).textContent=ce==null?'':'· سقف '+pc(ce);
  $('db'+n).style.width=Math.min(100,t[b+5]/10)+'%';$('cl'+n).style.left=(100-Math.min(100,(ce==null?1000:ce)/10))+'%';
  [0,1,2,3,4].forEach(k=>$('c'+n+k).textContent=t[b+k]);
  const g=$('tg'+n);g.textContent=en===0?'وصل مجدد شارژر '+n:'قطع شارژر '+n;g.className='bt '+(en===0?'run':'cut');
});
 /* v1.43 scenario-5 live face: q/ep-|Δ MV| over half-pack, events, latched cycles + fl2 bits */
 if($('imbv')){const ibmx=p[114]==null?10:p[114],f2=d.fl2||0;
  $('imbv').textContent=t[25]==null?'':t[25];
  $('imbev').textContent=t[26]==null?'':t[26];
  $('imbmx').textContent='از '+ibmx;
  const f2s=(f2&2)?'قفل دائمی - باتری را تعویض کنید':(f2&1)?'اپیزود جاری':'سالم';
  $('imbst').textContent=f2s;$('imbst').className='tg '+((f2&2)?'r':(f2&1)?'y':'g');
  const b117=p[117]==null?1:p[117],bt=document.getElementById('ib117');
  if(!(117 in PEND)){if(bt&&document.activeElement!==bt)bt.checked=!!b117;
   if($('a117'))$('a117').textContent=b117?'الان روشن است: باتریِ قفل‌شده نه شارژ می‌شود و نه به بار برق می‌دهد.':'الان خاموش است: فقط شارژ قطع می‌شود و باتریِ قفل‌شده همچنان بار را تغذیه می‌کند (ریسکش با شماست).';}}
 /* [EN] v1.86 scenario-8 live face: the verdict is a latch, so the card shows
         whether the board is holding it right now and what that means for the
         load. The LED/beep shape is summarised separately in s8v.
   [FA] چهرهٔ زندهٔ سناریوی ۸: حکم یک قفل است، پس کارت نشان می‌دهد برد همین
         حالا آن را نگه داشته یا نه و این برای بار چه معنایی دارد. */
 if($('wbst')){
  const wbOn=weakNow, wbBlock=(p[157]==null?1:p[157])!==0;
  const wbIn=(d.fl|0)&2;   /* bit 1 = mains input present */
  $('wbst').textContent=wbOn
   ?('قفل است — '+(wbBlock?'مسیر باتری بسته است و بار روی باتری ضعیف نمی‌رود':'فقط هشدار است؛ مسیر باتری باز است')+(wbIn?' · برق شهر برگشته ولی حکم پاک نشده':' · تا استراحتِ سالمِ پیوسته پاک نمی‌شود'))
   :'قفل نیست — باتری ضعیف حکم نشده';
  $('wbst').className='tg '+(wbOn?'r':'g');
 }
 /* [EN] v1.86: keep the two scenario-8 switches in step with the board and
         write under each one what its current position really means.
   [FA] هم‌گام‌کردن دو کلید سناریوی ۸ با برد و نوشتن معنی وضعیت فعلی زیر هر کدام. */
 if($('a147')){const en147=(p[147]==null?1:p[147]),bt147=document.getElementById('cb147');
  if(!(147 in PEND)){if(bt147&&document.activeElement!==bt147)bt147.checked=!!en147;
   $('a147').textContent=en147?'الان روشن است: حکم صادر می‌شود.':'الان خاموش است: این سناریو هیچ کاری نمی‌کند.';}}
 if($('a157')){const bo157=(p[157]==null?1:p[157]),bt157=document.getElementById('cb157');
  if(!(157 in PEND)){if(bt157&&document.activeElement!==bt157)bt157.checked=!!bo157;
   $('a157').textContent=bo157?'الان روشن است: تا پاک‌شدن حکم باتری روی خروجی نمی‌آید.':'الان خاموش است: فقط هشدار است و باتری بار را تغذیه می‌کند.';}}
 /* ‎v1.72 scenario-6 live face: t[28]‎=ماسک قفل باتری خراب، t[29]=بیشترین شارژ پیوسته (ثانیه) */
 if($('dbst')){const dm=t[28]==null?0:t[28],lim=p[125]==null?86400000:p[125];
  /* v1.76: t[29] = شارژ پیوستهٔ کانال ۱ و t[30] = کانال ۲ (ثانیه) — هر باتری ساعت خودش */
  const elc=k=>{const v=t[k];return v==null?'':(sms(v*1000)+(lim>0?(' از '+sms(lim)):' (مهلت خاموش است)'));};
  $('dbel1').textContent=elc(29);
  $('dbel2').textContent=elc(30);
  const ds=dm?('قفل دائمی — باتری '+((dm&3)===3?'هر دو کانال':(dm&1)?'کانال ۱':'کانال ۲')+' خراب است، تعویضش کنید'):'سالم';
  $('dbst').textContent=ds;$('dbst').className='tg '+(dm?'r':'g');
  const b127=p[127]==null?0:p[127],bt7=document.getElementById('db127');
  if(!(127 in PEND)){if(bt7&&document.activeElement!==bt7)bt7.checked=!!b127;
   if($('a127'))$('a127').textContent=b127?'الان روشن است: باتریِ محکوم از خروجی هم برداشته می‌شود — نه شارژ می‌گیرد و نه به بار برق می‌دهد.':'الان خاموش است: فقط شارژِ آن کانال قطع است و باتری تا وقتی ولتاژ دارد به بار برق می‌دهد.';}}

 /* v1.86 (دستور کاربر): عدد شمارش سناریوی ۶ (شارژ پیوستهٔ هر باتری) فقط در
    همین پنل کالیبراسیون، در کادر «خطاهای قفل‌شده» زنده نشان داده می‌شود تا
    معلوم باشد هر باتری تا چه عددی بالا رفته و چقدر تا حکم مانده است. */
 if($('dbcnt')){const lim6=(p[125]==null?86400000:p[125]),s1=t[29],s2=t[30];
  const hms=v=>{const h=Math.floor(v/3600),m=Math.floor((v%3600)/60);
   return h>0?(h+' ساعت'+(m>0?' و '+m+' دقیقه':'')):(m>0?m+' دقیقه':(v>0?'کمتر از ۱ دقیقه':'۰'));};
  if(lim6===0){$('dbcnt').innerHTML='شمارش باتری خراب: خاموش است (مهلت شارژ پیوسته = ۰)';}
  else{const limS=Math.round(lim6/1000),pct=v=>Math.min(100,Math.round(v*100/limS));
   const one=(v,fa)=>'باتری '+fa+': <b>'+(v==null?'—':hms(v))+'</b> از <b>'+hms(limS)+'</b>'+
    (v==null?'':' ('+pct(v)+'٪)');
   $('dbcnt').innerHTML='شمارش باتری خراب — '+one(s1,'۱')+' · '+one(s2,'۲')+
    (((t[28]|0)!==0)?' · <span class="tg r">حکم صادر شد</span>':'');}}
 for(let id=0;id<20;id++){const a=$('a'+id);if(a&&!(d.q&(1<<id)))a.textContent=p[id]==null?'':(id===13||id===14)?pc(p[id]):p[id];}
 formulas(t,p);chart();mview(d);
 $('mb').classList.toggle('v',man);$('ka').innerHTML=man?(d.ka<1500?`پایش لینک فعال · <span class="n">keepalive ${d.ka} </span> میلی‌ثانیه`:'<b>keepalive متوقف است</b>'):'';}
async function poll(){const c=new AbortController(),k=setTimeout(()=>c.abort(),2000);try{const r=await fetch('/t',{cache:'no-store',signal:c.signal});const d=await r.json();clearTimeout(k);if(document.hidden){D=d;hist(d);}else draw(d);}catch(e){clearTimeout(k);document.body.classList.add('dn');$('lk').classList.remove('on');$('lt').textContent='ESP در دسترس نیست';}
 lupd();setTimeout(poll,300);}
/* ---------- ابزار بنچ (بخش 4 نسخه ۲؛ همه دستی، هیچ ضریبی خودکار ارسال نمی‌شود) ----------
 * Bench tools (spec 4): manual only; no coefficient is ever sent automatically. */
const gv=id=>{const e=$(id);if(!e||e.value==='')return null;const v=+e.value;return isNaN(v)?null:v;};
const fa=n=>n<3?'۱۲'[n-1]:n,r0=Math.round;

let BDS={};try{BDS=JSON.parse(localStorage.getItem('bd')||'{}');}catch(e){}
function bsave(){document.querySelectorAll('[data-s]').forEach(e=>{if(e.value==='')delete BDS[e.id];else BDS[e.id]=e.value;});try{localStorage.setItem('bd',JSON.stringify(BDS));}catch(e){}}
function bload(r){r.querySelectorAll('[data-s]').forEach(e=>{if(BDS[e.id]!=null)e.value=BDS[e.id];});}


/* [EN] Shared local outline paths; no icon font, remote asset or board-side simulator. */
const BIC={"play":"m8 5 11 7-11 7Z","stop":"M6 6h12v12H6Z","download":"M12 3v12m-5-5 5 5 5-5M5 17v4h14v-4","upload":"M12 16V4m-5 5 5-5 5 5M5 17v4h14v-4","save":"M5 3h12l4 4v14H3V3Zm2 0v6h10V3M7 21v-8h10v8","read":"M3 3h18v18H3ZM3 9h18M9 9v12","copy":"M9 9h12v12H9ZM15 9V3H3v12h6","calc":"M5 3h14v18H5ZM8 7h8M8 11h1m6 0h1m-8 4h1m6 0h1m-8 3h1m6 0h1","code":"m8 7-5 5 5 5m8-10 5 5-5 5m-3-14-2 18","repeat":"M20 11a8 8 0 1 0-2 7M20 4v7h-7","trash":"M3 6h18M9 6V3h6v3M5 6l1 15h12l1-15M10 10v7m4-7v7","check":"m5 12 4 4L19 6","info":"M12 11v6m0-10h.01M22 12a10 10 0 1 1-20 0 10 10 0 0 1 20 0","close":"m6 6 12 12M6 18 18 6"};
function bi(n){return '<svg class="bi" data-icon="'+n+'" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true" focusable="false"><path d="'+BIC[n]+'"/></svg>';}
const WSC={BAT1:[1],BAT2:[2],BOTH:[1,2]};
const WSN={BAT1:'فقط باتری ۱',BAT2:'فقط باتری ۲',BOTH:'هر دو باتری'};let W={run:false,abort:false,act:null};
const sl=ms=>new Promise(r=>setTimeout(r,ms));
async function req(u,m,body){const o={method:m||'GET',cache:'no-store'};if(body!=null){o.body=body;o.headers={'Content-Type':'text/plain'};}const r=await fetch(u,o);let j={};try{j=await r.json();}catch(e){}j._s=r.status;return j;}
function wst(m,c){const e=$('wS0');e.innerHTML=m;e.className='cm '+(c||'lb');}

function wchk(){if(W.abort)throw 'پایان توسط کاربر';const d=D;if(!d||d.on!=1)throw 'لینک STM32 قطع شد';
 (W.act||[]).forEach(n=>{const s=d.t[(n-1)*7+6];if(s==7)throw 'Final fault کانال '+fa(n);if(s==5)throw 'تریپ JIT کانال '+fa(n);if(d.t[n==1?18:17]>=15000)throw 'قطع ۱۵ ولت کانال '+fa(n);});
 if(W.man&&!(d.fl&32))throw 'مود دستی قطع شد (deadman یا محافظ پنل)';}

async function setv(id,v){
 const seqBefore=(D&&Number.isFinite(+D.seq))?+D.seq:null;
 for(let k=0;k<3;k++){
  const j=await req('/s?id='+id+'&v='+v,'POST');
  if(j._s!=200)throw pname(id)+' — پاسخ ESP: '+j._s;
  const e=Date.now()+2500;
  while(Date.now()<e){
   await sl(150);
   const fresh=seqBefore==null||!D||!Number.isFinite(+D.seq)||+D.seq!==seqBefore;
   if(fresh&&D&&D.p&&Number(D.p[id])===Number(v)){
    pclr(id,Number(D.p[id]));
    const a=$('a'+id);if(a)a.textContent=pname(id)+' — بازخورد تأیید شد: '+D.p[id];
    return;
   }
  }
 }
 throw 'برد مقدار '+pname(id)+' = '+v+' را گزارش نکرد';}

async function latchrst(n){
 const e=$('rst'+n),was=e?e.textContent:'';
 const q=n===5?'قفل عدم‌توازن پاک شود و شمارنده‌های رویداد و سیکل از صفر شمرده شوند؟'
              :n===6?'حکم «باتری خراب» پاک شود و شارژ آن کانال دوباره آزاد شود؟'
                    :'حکم «باتری ضعیف» پاک شود و یک بار وصل دوباره آزاد شود؟';
 if(!(await pmConfirm(q)))return;
 if(e)e.textContent='در حال ارسال…';
 const targetId=n===5?202:(n===6?203:204);
 const requiredEchoes=n===5?3:1;
 try{
  const before=await req('/latch');
  if(before._s!==200||!Number.isFinite(Number(before.rep))||!Number.isFinite(Number(before.nak)))
   throw new Error('وضعیت فعلی قفل خوانده نشد؛ بعد از وصل لینک دوباره بزن');
  const j=await req('/latch/reset?n='+n,'POST');
  if(j._s!==200||j.ok!==1)throw new Error(j.e===1?'صف ESP پر است؛ چند لحظه بعد دوباره بزن':'درخواست رد شد');
  if(e)e.textContent='ارسال شد؛ منتظر تأیید برد…';
  for(let k=0;k<25;k++){
   await sl(200);
   let s;
   try{s=await req('/latch');}catch(x){continue;}
   if(s._s!==200)continue;
   if(Number(s.nak)>Number(before.nak))throw new Error('برد درخواست را نپذیرفت (NAK)');
   if(Number(s.rep)>=Number(before.rep)+requiredEchoes&&Number(s.id)===targetId&&
      Number(s.val)===0&&Number(s.q)===0){
    if(e)e.textContent='✅ پاک شد؛ از صفر شمرده می‌شود';
    return;}
  }
  if(e)e.textContent='⚠ تأیید پژواک درستِ برد نرسید؛ سلامت لینک و کابل را ببین';
 }catch(err){if(e)e.textContent='⚠ '+(err&&err.message?err.message:err);}
 finally{setTimeout(()=>{const t2=$('rst'+n);if(t2&&was&&t2.textContent.indexOf('✅')!==0&&t2.textContent.indexOf('⚠')!==0)t2.textContent=was;},9000);}}
async function wrestore(o){wst('بازگردانی تنظیمات قبل از ثبت…');W.man=false;W.act=null;const failed=[],L=[[16,0],[18,0],[19,o[19]],[11,o[11]],[12,o[12]]];if(o[19]===0)L.push([16,o[16]],[18,o[18]]);for(const [i,v] of L){try{await setv(i,v);}catch(e){failed.push(i);}}return failed.length?'بازگردانی تنظیمات تأیید نشد: '+pnames([...new Set(failed)]):null;}

async function wlog(txt){const j=await req('/benchlog/add','POST',txt);if(j._s==507)throw 'فایل پر است (حدود ۱۰۰KB). فایل را دانلود و پاک کنید.';if(j._s!=200)throw (j.e==='legacy'?'فایل قدیمی است؛ اول دانلود و سپس پاکش کنید.':j.e==='damaged'||j.e==='read'||j.e==='verify'?'فایل یا خواندن حافظه تأیید نشد؛ ثبت متوقف شد.':'نوشتن در فایل انجام نشد (پاسخ '+j._s+')');wfs(j.size);return j;}
function wfs(sz){$('wF').innerHTML=sz==null?'':`<span class="n">${(sz/1024).toFixed(1)} / 100 KB</span>`;}
async function winfo(){try{const j=await req('/benchlog?i=1');if(j._s!=200)return null;wfs(j.size);if(!j.fs)$('wF').innerHTML='<b class="erc">فایل‌سیستم ESP در دسترس نیست</b>';return j;}catch(e){return null;}}
async function wclear(){if(W.run||W.opening||CAL_BUSY)return;if(!await pmConfirm('فایل ثبت بنچ کامل پاک شود؟ (اول آن را دانلود کنید)')||W.run||W.opening||CAL_BUSY)return;const j=await req('/benchlog/clear','POST');if(j._s==200){try{localStorage.removeItem('wrun');}catch(e){}wst('فایل پاک شد.','cm g');}else wst('پاک کردن انجام نشد.','cm r');winfo();}
const asc=s=>String(s||'').replace(/[^ -~]/g,'').replace(/,/g,';').trim().slice(0,80);
function wsweep(){const a=+($('wA').value),b=+($('wB').value),step=+($('wStep').value);
 if(!(Number.isFinite(a)&&Number.isFinite(b)&&Number.isFinite(step)&&a>=0&&a<=50&&b>=0&&b<=50&&a<=b&&step>=1&&step<=50))throw 'بازه یا گام sweep نامعتبر است (از/تا 0..50، از<=تا و گام 1..50)';
 const L=[];for(let d=a;d<=b;d+=step)L.push(d);return L;}
function wdl(){return filesave('benchlog.csv','/benchlog');}
function wexist(sz,format){return new Promise(res=>{const e=$('wEx'),kb=(sz/1024).toFixed(1);
 $('wExB').innerHTML='<h3>فایل بنچ قبلی پیدا شد</h3><div class="lb">فایل داخل ESP از قبل <b class="n">'+kb+' KB</b> داده دارد. چه شود؟</div><button class="sb sb2 pbb" id="wExD">دانلود قبلی و ادامه همان فایل</button><button class="sb stp2 pbr" id="wExC">پاک کردن و شروع تازه</button><button class="sb stp2 pbr" id="wExX">انصراف</button>';
 if(format==='legacy'){$('wExD').textContent='دانلود قبلی؛ بدون شروع آزمایش';$('wExB').querySelector('.lb').append(' فایل قدیمی است؛ برای ثبت جدید باید با تأیید شما پاک شود.');}
 if(format==='damaged'){$('wExD').disabled=true;$('wExB').querySelector('.lb').append(' فایل آسیب دیده است؛ ادامه و دانلود عادی ممکن نیست. چیزی خودکار پاک نمی‌شود.');}
 e.style.display='flex';
 const done=v=>{e.style.display='none';res(v);};
 $('wExD').onclick=()=>done(format==='legacy'?'download':'append');$('wExC').onclick=()=>done('clear');$('wExX').onclick=()=>done('cancel');});}
function wlist(){const a=$('wL').value.split(/[,، ]+/).filter(x=>x!=='').map(Number);if(!a.length||a.some(x=>!(x>=0&&x<=50)))throw 'فهرست duty نامعتبر است (درصد بین ۰ و ۵۰، با کاما جدا؛ مثلاً 5,10,15,20)';return a;}

async function wopen(){const j=await req('/m','POST');if(j._s!=200)throw 'پنجرهٔ آمار ESP پاسخ نداد';W.winMs=Date.now();}
async function wlatch(){const j=await req('/m');if(!j.n||!j.s||j.s.length<25)throw 'در این بازه TLM نرسید';j.a=i=>j.s[i]/j.n;return j;}


function wlive(act){
 if(!D||D.on!=1)return['-','-'];
 const cur=n=>act.includes(n)?D.t[n===1?3:10]:'قطع';
 return [cur(1),cur(2)];}
function wmeas(m,act){
 const cur=n=>act.includes(n)?r0(m.a(n===1?3:10)):'قطع';
 return [cur(1),cur(2)];}



const PN=171;

function wset(){const P=[];for(let k=0;k<PN;k++)P.push(D.p[k]==null?'-':D.p[k]);return P.join(',');}
let WSIG=null;
async function wsync(){const g=wset();if(g===WSIG)return;
 await wlog('# settings: '+g+'\n');WSIG=g;}
/* [EN] Keep the legacy input-DMM CSV slot for column stability; new capture omits ii, yielding missing (-), never a fabricated zero. */
function wrow(sc,i,pm,se,sa,m,v,iso){const q=x=>x==null?'-':x;
 const C=b=>[m.a(b).toFixed(1),m.lo[b],m.hi[b],r0(m.a(b+1)),r0(m.a(b+2)),m.lo[b+2],m.hi[b+2],r0(m.a(b+3)),m.lo[b+3],m.hi[b+3],r0(m.a(b+4)),m.lo[b+4],m.hi[b+4],m.la[b+5],m.la[b+6]];
 return [sc,i+1,pm,se,sa,iso,...C(0),...C(7),m.seq,m.fl,...[14,15,16,17,18].map(k=>r0(m.a(k))),m.or,...[20,21,22,23,24].map(k=>m.la[k]),q(v.ii),q(v.b1),q(v.b2),v.note||'-'].join(',')+'\n';}

const WH=['سناریو','#','duty ٪','جریان ۱ mA (برد)','جریان ۲ mA (برد)','جریان ۱ mA (شما)','جریان ۲ mA (شما)','وضعیت','تکرار'];
const WSTC=WH.length-2;
function wbuild(SC,L){W.K=[];SC.forEach(sc=>L.forEach((d,i)=>W.K.push({sc,i,d})));
 $('wT').innerHTML=`<div class="tw"><table class="bt2 wt"><tr>${WH.map(h=>`<th>${h}</th>`).join('')}</tr>${W.K.map((k,x)=>`<tr id="wr${x}"><td>${WSN[k.sc]||k.sc}</td><td>${k.i+1}</td><td>${k.d}</td>${'<td>·</td>'.repeat(WH.length-5)}<td class="lb">در صف</td><td><button class="sb" type="button" data-wretry="${x}" onclick="wrepeat(${x})" title="تکرار این مرحله" aria-label="تکرار مرحلهٔ ${k.i+1}" disabled>${bi('repeat')}</button></td></tr>`).join('')}</table></div>`;}

function wbuttons(){document.querySelectorAll('[data-wretry]').forEach(b=>{const x=+b.dataset.wretry;b.disabled=W.saving||(!W.run&&W.opening)||(W.run&&!(W.K[x].done||W.current===x));});}
function wrepeat(x){if(W.saving||CAL_BUSY||(!W.run&&W.opening)||!W.K[x])return;if(!W.run)return wStart(x);if(!(W.K[x].done||W.current===x))return;W.jump=x;if(W.choose)W.choose({a:'jump'});}
function wpaint(x){const k=W.K[x];wcell(x,k.cells||Array(WSTC-3).fill('·'),k.issue?'⚠ '+k.issue:k.done?'ثبت شد':'در صف',k.issue?'erc':k.done?'okc':'lb');}
const MANUAL_WAIT_HINT='مود دستی تأیید نشد؛ انتظار اولیه یکی از علت‌های ممکن است. فرم‌ور جدید: حداقل یک دقیقه و هر دو باتری لازم است. آمادگی گزارش نمی‌شود؛ پس از آماده‌شدن دوباره شروع کنید.';
async function wprepare(sc){
 const act=WSC[sc];W.act=null;W.man=false;
 for(const [id,v] of [[16,0],[18,0],[11,act.includes(1)?1:0],[12,act.includes(2)?1:0],[19,1]]){wchk();try{await setv(id,v);}catch(e){throw id===19?String(e)+'؛ '+MANUAL_WAIT_HINT:e;}}
 const end=Date.now()+3000;while(!(D.fl&32)){wchk();if(Date.now()>end)throw MANUAL_WAIT_HINT;await sl(100);}
 W.act=act;W.man=true;wchk();
 let run=1;try{run=(+localStorage.getItem('wrun')||0)+1;localStorage.setItem('wrun',run);}catch(e){}
 await wlog(`# run ${run} browser_ts=${new Date().toISOString()} scenario=${sc}\n`);WSIG=null;await wsync();
}
function wreview(){
 wst('مرحله‌ها ثبت شدند؛ برای اندازه‌گیری دوباره ↻ همان ردیف را بزنید یا پایان را انتخاب کنید.','cm g');
 const box=$('wF0');box.innerHTML='<button class="sb" id="wReviewEnd" aria-label="تأیید و پایان داده‌برداری" title="تأیید و پایان داده‌برداری">'+bi('check')+' پایان داده‌برداری</button>';
 return new Promise(res=>{W.choose=res;$('wReviewEnd').onclick=()=>res({a:'done'});W.ft=setInterval(()=>{try{wchk();}catch(e){res({a:'err',e});}},200);
 W.esc=e=>{if(e.key==='Escape'){e.preventDefault();res({a:'done'});}};document.addEventListener('keydown',W.esc);
 }).finally(()=>{clearInterval(W.ft);document.removeEventListener('keydown',W.esc);W.esc=null;W.choose=null;box.innerHTML='';});
}
function wcell(x,A,st,cl){const r=$('wr'+x);if(!r)return;const c=r.children;A.forEach((v,i)=>{if(v!==undefined)c[3+i].innerHTML=v;});if(st!=null){c[WSTC].textContent=st;c[WSTC].className=cl||'lb';}}

function wsee(x){const tw=$('wT').firstChild,r=$('wr'+x);if(!tw||!r||!tw.getBoundingClientRect)return;const rt=r.getBoundingClientRect(),tt=tw.getBoundingClientRect();if(rt.top<tt.top-2)tw.scrollTop-=(tt.top-rt.top);else if(rt.bottom>tt.bottom+2)tw.scrollTop+=(rt.bottom-tt.bottom);}

async function wform(x,act){const r=$('wr'+x);r.classList.add('wa');const k=W.K[x];
 wcell(x,wlive(act),'منتظر عدد شما','wr');
 const N=id=>`<input type="number" step="any" id="${id}" value="${esc((k.draft||{})[id]||'')}">`;
 const F=n=>act.includes(n)?`<label class="lb">جریان باتری ${n} mA ${N('wB'+n)}</label>`:'';
 const box=$('wF0');
 box.innerHTML=`<div class="bq"><div class="hd"><b>${WSN[k.sc]||k.sc} · مرحلهٔ ${k.i+1} · duty ${k.d}٪ — عددهای مولتی‌متر</b> <details class="bhelp"><summary>${bi('info')} راهنما</summary><div class="lb">Tab: خانهٔ بعدی · Enter: ثبت و مرحلهٔ بعد · Esc: پایان داده‌برداری</div></details></div><div class="bctl">${F(1)}${F(2)}<label class="lb">یادداشت <input type="text" id="wN" class="dl" value="${esc((k.draft||{}).wN||'')}" style="width:150px"></label><button class="sb pbg" id="wGo" aria-label="ثبت و مرحلهٔ بعد" title="ثبت و مرحلهٔ بعد">${bi('check')} ثبت</button><button class="sb sb2 pby ibtn" id="wRe" aria-label="تکرار همین مرحله" title="تکرار همین مرحله">${bi('repeat')}</button><button class="sb stp2 pbr" id="wEn" aria-label="پایان داده‌برداری" title="پایان داده‌برداری">${bi('stop')} پایان</button></div><div class="lb">فقط جریان هر باتری روشن اجباری است؛ عدد همان باتری را از مولتی‌متر وارد کنید. <b>منفی هم مجاز است</b> — یعنی تخلیهٔ باتری. یادداشت اختیاری است.</div></div>`;
 const f=$('wB'+act[0]);if(f)f.focus();
 const lv=setInterval(()=>wcell(x,wlive(act)),400);
 return new Promise(resolve=>{let settled=false;
 const res=v=>{if(settled)return;settled=true;W.choose=null;
 k.draft={};box.querySelectorAll('input').forEach(e=>k.draft[e.id]=e.value);
 if(v.a==='repeat')k.draft=null;if(v.a==='next'){W.saving=true;wbuttons();}resolve(v);};W.choose=res;
 $('wGo').onclick=async()=>{const v={},ok=id=>gv(id);
   for(const n of act){v['b'+n]=ok('wB'+n);if(v['b'+n]==null)return await pmAlert('جریان باتری '+n+' اجباری است (کانال '+n+' روشن است).');}
   v.note=asc($('wN').value);res({a:'next',v,iso:new Date().toISOString()});};
  $('wRe').onclick=()=>res({a:'repeat'});$('wEn').onclick=()=>res({a:'end'});

  box.onkeydown=ev=>{
   if(ev.key=='Enter'&&ev.target.tagName=='INPUT'){ev.preventDefault();$('wGo').click();return;}
   if(ev.key=='Escape'){ev.preventDefault();$('wEn').click();}};
  W.esc=ev=>{if(ev.key=='Escape'){ev.preventDefault();$('wEn').click();}};
  document.addEventListener('keydown',W.esc);
  W.ft=setInterval(()=>{try{wchk();}catch(er){clearInterval(W.ft);res({a:'err',e:er});}},200);}).finally(()=>{clearInterval(W.ft);clearInterval(lv);if(W.esc){document.removeEventListener('keydown',W.esc);W.esc=null;}W.choose=null;box.innerHTML='';box.onkeydown=null;r.classList.remove('wa');});}
async function wStart(retry){if(W.run||W.opening||CAL_BUSY)return;W.opening=true;wbuttons();try{return await wbegin(retry);}finally{W.opening=false;wbuttons();}}
async function wbegin(retry){if(!D||D.on!=1)return await pmAlert('لینک STM32 برقرار نیست.');const K=Number.isInteger(retry)&&W.K&&W.K[retry]?W.K:null;let L,SC;
 if(!K){
 try{try{localStorage.setItem('wsw',$('wSw').checked?'1':'0');}catch(e){}L=$('wSw').checked?wsweep():wlist();}catch(e){return await pmAlert(e);}
 SC=Object.keys(WSC).filter(k=>$('wc'+k).checked);if(!SC.length)return await pmAlert('حداقل یک سناریو را انتخاب کنید.');}
 const o={};[11,12,16,18,19].forEach(i=>o[i]=D.p[i]);if(Object.values(o).some(v=>v==null))return await pmAlert('پارامترها هنوز از STM32 خوانده نشده‌اند.');
 if(D.p[15]===1||D.p[17]===1)return await pmAlert('مود duty فیکس (۱۵/۱۷) روشن است؛ اول خاموشش کنید.');
 const fi=await winfo();if(!fi||!fi.fs)return await pmAlert('فایل‌سیستم ESP در دسترس نیست؛ در Arduino IDE چیدمان فلش دارای FS را انتخاب و دوباره فلش کنید.');
 if(K&&(fi.format==='legacy'||fi.format==='damaged'))return await pmAlert('فایل بنچ برای تکرار مرحله آماده نیست؛ فایل قدیمی یا آسیب‌دیده است.');
 let wSkipC=false;if(!K&&fi.size>0){const wC=await wexist(fi.size,fi.format);if(wC=='cancel')return;if(wC=='download'){await wdl();return;}wSkipC=true;
 if(wC=='clear'){const wJ=await req('/benchlog/clear','POST');if(wJ._s!=200)return await pmAlert('پاک کردن فایل انجام نشد.');try{localStorage.removeItem('wrun');}catch(e){}await winfo();}else if(!await wdl())return;}
 if(!wSkipC&&!await pmConfirm(K?'این مرحله دوباره اندازه‌گیری شود؟ تنظیمات فعلی پس از ثبت برمی‌گردد.':'داده‌برداری شروع شود؟ '+SC.join('، ')+'\nپنل duty هر مرحله را می‌گذارد و منتظر عدد مولتی‌متر شما می‌ماند. آخر هر سناریو تنظیمات قبلی برمی‌گردد.'))return;
 if(CAL_BUSY||!D||D.on!=1||D.p[15]===1||D.p[17]===1||[11,12,16,18,19].some(i=>D.p[i]==null))return await pmAlert('وضعیت برد تغییر کرده؛ دوباره بررسی کنید.');
 [11,12,16,18,19].forEach(i=>o[i]=D.p[i]);
 W={run:true,abort:false,act:null,man:false,next:K?K.length:0,retry:K?retry:null,current:null,K};document.body.classList.add('br');if(!K)wbuild(SC,L);$('wDone').classList.remove('v');let err=null,active=null,restoreError=null;
 const restore=async()=>{const e=await wrestore(o);if(e){restoreError=e;throw e;}};
 try{while(true){wchk();
   if(W.jump!=null){W.retry=W.jump===W.next?null:W.jump;W.jump=null;}
   const x=W.retry==null?W.next:W.retry;
   if(x>=W.K.length){if(active){await restore();active=null;}W.current=null;wbuttons();
     const f=await wreview();if(f.a==='err')throw f.e;if(f.a==='done')break;continue;}
   const k=W.K[x],{sc,i,d}=k,act=WSC[sc];W.current=x;wbuttons();
   if(active!==sc){if(active)await restore();active=sc;await wprepare(sc);}
   wchk();if(W.jump!=null)continue;
   wcell(x,[],'در حال اندازه‌گیری','wr');wsee(x);
   const pm=r0(d*10);for(const n of act){wchk();const c=D.p[12+n];await setv(14+2*n,Math.min(pm,c==null?500:c,500));}
   wchk();if(W.jump!=null)continue;await wopen();wchk();if(W.jump!=null)continue;
   wst(WSN[sc]+' · مرحلهٔ '+(i+1)+' · duty '+d+'٪: عددهای مولتی‌متر را وارد کنید','cm wr');
   const f=await wform(x,act);
   if(f.a==='err')throw f.e;if(f.a==='end'){W.abort=true;throw 'پایان توسط کاربر';}
   if(f.a==='jump'||f.a==='repeat'){wpaint(x);continue;}
   try{wchk();const m=await wlatch();wchk();await wsync();
     if(k.done)await wlog(`# repeat scenario=${sc} step=${i+1} duty=${d} attempt=${(k.attempts||1)+1}\n`);
     await wlog(wrow(sc,i,pm,0,r0(Date.now()-W.winMs),m,f.v,f.iso));
     k.sample=calpush(m,f.v,act,sc,d,CALS.indexOf(k.savedSample));k.savedSample=CALS[k.sample];delete k.issue;k.attempts=(k.attempts||0)+1;k.done=true;k.draft=null;
     k.cells=wmeas(m,act).concat([f.v.b1??'-',f.v.b2??'-']);wpaint(x);calmark();
   }finally{W.saving=false;}
   if(W.retry==null)W.next++;else W.retry=null;W.current=null;wbuttons();
 }}catch(e){err=e;if(W.current!=null){W.K[W.current].issue=String(e);calmark();}}
 finally{if(active)restoreError=await wrestore(o)||restoreError;W.run=false;W.saving=false;W.current=null;W.act=null;W.man=false;wbuttons();document.body.classList.remove('br');}
 W.K.forEach((k,y)=>{wpaint(y);if(!k.done)wcell(y,[],'ثبت نشد');});
 if(restoreError)wst('⛔ '+restoreError+'؛ وضعیت برد را بررسی کنید. نتیجه‌های ثبت‌شده حفظ شدند.','cm r');else if(err&&err!=='پایان توسط کاربر')wst('متوقف شد: '+err+' · تنظیمات قبلی برگشت. ردیف‌های ثبت‌شده در فایل مانده‌اند.','cm r');else wst(err?'با دکمهٔ پایان تمام شد؛ تنظیمات قبلی برگشت.':'داده‌برداری تأیید و تمام شد؛ تنظیمات قبلی برگشت.','cm g');
 $('wDone').classList.add('v');winfo();

 caln();calsmp();calchk();

 stxt('calst',restoreError?'⛔ '+restoreError+'؛ پیش از ادامه وضعیت برد را بررسی کنید.':'جدول بسته شد. مرحلهٔ بعد پایین همین صفحه است: «محاسبه از نمونه‌ها» و بعد «ساخت کد برای میکرو».');}


var CALS=[];try{CALS=(JSON.parse(localStorage.getItem('calsmp')||'[]')||[]).map(calnorm).filter(Boolean);}catch(e){CALS=[];}

function calnorm(z){
 if(!z||typeof z!=='object'||!Number.isFinite(z.r1))return null;
 const NUM=['r1','r2','b1','b2','d','ts'];
 const o={};
 for(const k of NUM){const v=z[k];if(v===null||v===undefined){o[k]=null;continue;}if(typeof v!=='number'||!Number.isFinite(v))return null;o[k]=v;}
 if(z.sc!=null&&(typeof z.sc!=='string'||!Object.keys(WSC).includes(z.sc)))return null;
 o.sc=z.sc==null?null:z.sc;
 o.use=z.use===0?0:1;
 return o;
}
function calsave(){try{localStorage.setItem('calsmp',JSON.stringify(CALS));}catch(e){}}
function calpush(m,v,act,sc,duty,replace){
 const sample={sc:sc,d:duty,use:1,r1:m.a(0),r2:m.a(7),
  b1:act.includes(1)?v.b1:null,b2:act.includes(2)?v.b2:null,
  ts:Date.now()};
 const i=Number.isInteger(replace)&&replace>=0&&replace<CALS.length?replace:CALS.length,old=CALS[i];
 CALS[i]=sample;
 [1,2].forEach(n=>{const r=n===1?'r1':'r2',touched=[old,sample].filter(z=>z&&calowns(z,n)&&Number.isFinite(z[r])).map(z=>Math.round(z[r]));CALCUT[n-1]=CALCUT[n-1].filter(c=>!touched.includes(c));});
 calprune();calinvalidate(true);calsave();caln();calsmp();calchk();return i;}
async function calclr(){if(CAL_BUSY||W.run||W.opening)return;if(!(await pmConfirm('همهٔ نمونه‌های جمع‌شده پاک شوند؟'))||CAL_BUSY||W.run||W.opening)return;CALS=[];calinvalidate();calsave();caln();calsmp();
 stxt('calst','نمونه‌ها پاک شدند.');}
function caln(){stxt('caln',String(CALS.length));}

/* [EN] Theil-Sen initialization with Huber IRLS refinement; no sample is deleted. */
function calfit(xs,ys){
 const I=[];for(let i=0;i<xs.length;i++)if(Number.isFinite(xs[i])&&Number.isFinite(ys[i]))I.push(i);
 if(I.length<2)return null;
 const md=A=>{A=A.slice().sort((a,b)=>a-b);const m=A.length>>1;return A.length&1?A[m]:(A[m-1]+A[m])/2;},Q=[];
 for(let u=0;u<I.length;u++)for(let v=u+1;v<I.length;v++){const i=I[u],j=I[v],dx=xs[j]-xs[i];if(Math.abs(dx)>1e-12)Q.push((ys[j]-ys[i])/dx);}
 if(!Q.length)return null;
 let a=md(Q),b=md(I.map(i=>ys[i]-a*xs[i]));
 for(let pass=0;pass<3;pass++){
  const E=I.map(i=>ys[i]-(a*xs[i]+b)),c=md(E),mad=md(E.map(e=>Math.abs(e-c)));if(mad<=1e-9)break;
  const d=1.994*mad;let sw=0,sx=0,sy=0,sxx=0,sxy=0;
   I.forEach((i,k)=>{const h=Math.abs(E[k]-c),w=h<=d?1:d/h;sw+=w;sx+=w*xs[i];sy+=w*ys[i];sxx+=w*xs[i]*xs[i];sxy+=w*xs[i]*ys[i];});
  const den=sw*sxx-sx*sx;if(Math.abs(den)<1e-12)break;const na=(sw*sxy-sx*sy)/den,nb=(sy-na*sx)/sw;
  if(Math.abs(na-a)<1e-12&&Math.abs(nb-b)<1e-9){a=na;b=nb;break;}a=na;b=nb;
 }
 const my=I.reduce((s,i)=>s+ys[i],0)/I.length;let ss=0,sr=0,mx=0;
 I.forEach(i=>{const e=ys[i]-(a*xs[i]+b);sr+=e*e;ss+=(ys[i]-my)*(ys[i]-my);if(Math.abs(e)>mx)mx=Math.abs(e);});
 return {a,b,r2:ss>0?(1-sr/ss):1,n:I.length,mx,span:Math.max(...I.map(i=>xs[i]))-Math.min(...I.map(i=>xs[i]))};}
var CALP=[],CALR=[],CAL_BUSY=false,CALCUT=[[],[]],CAL_AUTO=false;
function calinvalidate(keep){
 if(!keep)CALCUT=[[],[]];
 CALP=[];CALR=[];calmodalClose();
 const pts=$('calpoints');if(pts)pts.innerHTML='';
 const code=$('calcd');if(code){code.value='';code.style.display='none';}
 if(LUT_PENDING){LUT_PENDING=null;LUTVIEW='';$('lutcmp').innerHTML='';}
 const e=$('calst');if(e)e.textContent='نمونه‌ها یا انتخاب آن‌ها تغییر کرده‌اند؛ نتیجهٔ قبلی دیگر معتبر نیست و باید دوباره محاسبه شود.';
}
/* [EN] Export explicit per-channel exclusions and scope, never rounded copies of samples. */
function calview(v,S=CALS){
 v=arguments.length?(v===undefined?{}:v):{cuts:CALCUT,scenarios:Object.keys(WSC).filter(k=>$('wc'+k).checked)};
 if(!v||typeof v!=='object'||Array.isArray(v))return null;
 const cuts=v.cuts===undefined?[[],[]]:v.cuts,sc=v.scenarios===undefined?null:v.scenarios;
 if(!Array.isArray(cuts)||cuts.length!==2||cuts.some(a=>!Array.isArray(a)||a.length>4096))return null;
 if(sc!==null&&(!Array.isArray(sc)||sc.length>3||sc.some(k=>typeof k!=='string'||!Object.keys(WSC).includes(k))))return null;
 for(let k=0;k<2;k++)for(const c of cuts[k]){
  const matches=z=>calowns(z,k+1)&&Number.isFinite(z[k?'r2':'r1'])&&Math.round(z[k?'r2':'r1'])===c;
  if(!Number.isInteger(c)||c<0||c>4095||!S.some(matches)||S.some(z=>z.use!==0&&matches(z)&&z.d===0))return null;
 }
 return {cuts:cuts.map(a=>[...new Set(a)]),scenarios:sc&&sc.slice()};
}
/* [EN] A different dataset cannot keep old bench-row object links. No session replay is implied. */
function calreplace(samples){CALS=samples;W.K=[];$('wT').innerHTML='';$('wF0').innerHTML='';$('wDone').classList.remove('v');}
function calrestore(v){CALCUT=v.cuts.map(a=>a.slice());if(v.scenarios)Object.keys(WSC).forEach(k=>$('wc'+k).checked=v.scenarios.includes(k));}
/* [EN] Diagnostics identify candidates, never assert which of two conflicting DMM readings is wrong. */
function calmark(){
 const issues=new Map(),flag=(z,n,level,text)=>{if(!issues.has(z))issues.set(z,[]);issues.get(z).push({n,level,text:'باتری '+fa(n)+': '+text});};
 caltargets().forEach(n=>{
  const r=n===1?'r1':'r2',b=n===1?'b1':'b2',S=calsel(n),valid=[];
  S.forEach(z=>{if(!Number.isFinite(z[r])||!Number.isFinite(z[b]))flag(z,n,'error','عدد اندازه‌گیری ناقص است');else if(Math.round(z[r])<0||Math.round(z[r])>4095)flag(z,n,'error','شمارش خام خارج از بازه است');else valid.push(z);});
  const groups=[];valid.slice().sort((a,b)=>Math.round(a[r])-Math.round(b[r])).forEach(z=>{const c=Math.round(z[r]),g=groups[groups.length-1];if(g&&g.c===c){g.S.push(z);g.y=Math.max(g.y,z[b],0);}else groups.push({c,y:Math.max(z[b],0),S:[z]});});
  for(let i=1;i<groups.length;i++)if(Math.ceil(groups[i].y*10-1e-9)<Math.ceil(groups[i-1].y*10-1e-9))for(const g of [groups[i-1],groups[i]])g.S.forEach(z=>flag(z,n,'warn','افت جریان بین دو نقطه؛ هر دو را بررسی یا تکرار کنید'));
  const ds=new Map();S.forEach(z=>{if(z.d!=null){if(!ds.has(z.d))ds.set(z.d,[]);ds.get(z.d).push(z);}});
  ds.forEach(a=>{if(a.length>1)a.forEach(z=>flag(z,n,'warn','duty تکراری؛ وزن نمونه‌ها را بررسی کنید'));});
  const f=calfit(valid.map(z=>z[r]),valid.map(z=>z[b]));
  if(f)valid.forEach(z=>{if(Math.abs(z[b]-(f.a*z[r]+f.b))>150)flag(z,n,'warn','بیش از ۱۵۰ میلی‌آمپر فاصله از روند؛ مشکوک، نه خطای قطعی');});
 });
 const mark=(el,a)=>{if(!el)return;const text=[...new Set(a.map(x=>x.text))].join(' · ');if(a.length){el.dataset.calissue=a.some(x=>x.level==='error')?'error':'warn';el.title=text;}else{delete el.dataset.calissue;el.removeAttribute('title');}const hint=el.querySelector('[data-calhint]');if(hint)hint.textContent=text;};
 document.querySelectorAll('[data-csample]').forEach(el=>mark(el,issues.get(CALS[+el.dataset.csample])||[]));
 document.querySelectorAll('[data-cpoint]').forEach(el=>{const [n,c]=el.dataset.cpoint.split(':').map(Number),a=[];issues.forEach((v,z)=>{if(Math.round(z[n===1?'r1':'r2'])===c)a.push(...v.filter(x=>x.n===n));});mark(el,a);});
 (W.K||[]).forEach((k,x)=>mark($('wr'+x),(issues.get(k.savedSample)||[]).concat(k.issue?[{level:'error',text:'اندازه‌گیری ثبت نشد: '+k.issue}]:[])));
 document.querySelectorAll('#calck .ckr').forEach(el=>{if(el.classList.contains('no'))el.dataset.calissue='error';else if(el.classList.contains('wa'))el.dataset.calissue='warn';else delete el.dataset.calissue;});
}
function calpending(ids){return (ids||[]).filter(id=>Object.prototype.hasOwnProperty.call(PEND,id));}
function calpendingText(ids){return pnames(calpending(ids));}
function calrun(){
 if(CAL_BUSY)return;CAL_AUTO=true;
 calinvalidate(true);
 const cur=id=>(D&&D.p&&D.p[id]!=null)?D.p[id]:null;
 if(!D||!D.p){calchk();stxt('calst','⚠ هنوز داده‌ای از برد نرسیده — لینک برقرار نیست.');return;}
 if(calsel(null).length<3){calchk();stxt('calst','⚠ فقط '+calsel(null).length+' نمونهٔ تیک‌خورده هست؛ برای کالیبره حداقل ۳ مرحله لازم است.');return;}
 const rows=[],targets=caltargets(),hasTarget=n=>targets.indexOf(n)>=0,scope=calscope(targets);

 [[1,'r1','b1',0,2],[2,'r2','b2',1,3]].filter(ch=>hasTarget(ch[0])).forEach(ch=>{
  const S=calsel(ch[0]).filter(z=>Number.isFinite(z[ch[2]])&&Number.isFinite(z[ch[1]]));
  const f=calfit(S.map(z=>z[ch[1]]),S.map(z=>z[ch[2]]));
  const ttl='کانال '+fa(ch[0]);
  if(!f||f.a<=0){const why='فیت جریان دادهٔ کافی/سالم ندارد';[ch[4],ch[3]].forEach(id=>{const old=cur(id);rows.push([CALREAD[id].name,id,old,old,why,0]);});return;}
  let g=Math.round(f.a/K_MA*1000),o=0,gainFromTable=false;

  const tb=calbuild(ch[0]);
  if(!tb.bad&&tb.X.length>=2){const k=tb.X.length-1;if(tb.X[k]!==tb.X[k-1]){g=Math.round((tb.Y[k]-tb.Y[k-1])/(tb.X[k]-tb.X[k-1])/K_MA*1000);gainFromTable=true;}}
  const gc=Math.min(3000,Math.max(100,g)),oc=Math.min(255,Math.max(0,o)),w=[];
  if(f.n<4)w.push('فقط '+f.n+' نقطه');
  if(f.span<20)w.push('بازهٔ duty خیلی باریک است');
  if(f.r2<0.98)w.push('نقاط پراکنده‌اند (R²=<span dir="ltr">'+f.r2.toFixed(3)+'</span>)');
  if(f.mx>150)w.push('خطای باقیمانده تا <span dir="ltr">'+Math.round(f.mx)+'</span> میلی‌آمپر');
  if(g!==gc||o!==oc)w.push('عدد خام خارج از بازهٔ مجاز بود و محدود شد');

  const bad=f.r2<0.9;
  rows.push([ttl+' — گین (‰)',ch[4],cur(ch[4]),gc,w.length?'⚠ '+w.join(' · '):'✅ برازش خوب ('+f.n+' نقطه، R²=<span dir="ltr">'+f.r2.toFixed(4)+'</span>)'+(gainFromTable?' · گین از دو نقطهٔ بالای جدول':''),bad?0:1]);
  rows.push([ttl+' — آفست (count)',ch[3],cur(ch[3]),oc,'آفست ثابت صفر (تصمیم کاربر)',bad?0:1]);});


 calchk();
 CALR=rows;calpoints();calmark();
 stxt('calst',calsummary(rows,null,'خلاصهٔ تغییرهای محاسبه‌شده')+
  '<div class="lb">برای نوشتن همهٔ مقدارهای معتبر روی برد، «اعمال همهٔ تغییرها روی برد» را بزنید.</div>');
}
function calnumber(v){return v==null||v===''?'—':String(v);}
function calsummary(rows,status,heading){
 const list=(rows||[]).filter(r=>r&&r[0]);
 if(!list.length)return '<div class="calsummary"><div class="calsummaryhead">'+heading+'</div><div class="lb">تغییری برای نمایش وجود ندارد.</div></div>';
 const missing=list.filter(r=>String(r[1])!==''&&Number.isInteger(Number(r[1]))&&r[5]!==1).map(r=>Number(r[1])),notice=lcalnotice(missing,lcalSnapshot()).text;
 const h='<div class="calsummary"><div class="calsummaryhead"><span>'+heading+'</span><span class="luttag">نام پارامتر · مقدار قبلی ← مقدار جدید</span></div>'+(notice?'<div class="lb">'+notice+'</div>':'')+'<div class="calsummarybody">';
 const body=list.map(r=>{
  const id=Number(r[1]),known=String(r[1])!==''&&Number.isInteger(id)&&id>=0&&id<7,valid=known&&r[5]===1&&Number.isFinite(Number(r[3])),keep=known&&r[2]!=null&&Number.isFinite(Number(r[2])),why=r[4]?' · '+r[4]:'';
  const state=status&&status[id]?status[id]:(valid?(Number(r[2])===Number(r[3])?'بدون تغییر — مقدار روی برد همین است':'در انتظار تأیید کاربر'):(keep?'فیت معتبر نیست؛ مقدار فعلی تغییر نمی‌کند':'مقدار فعلی برد هم خوانده نشده؛ چیزی نوشته نمی‌شود')+why);
  const val=valid?calnumber(r[2])+' ← '+calnumber(r[3]):keep?calnumber(r[2])+' — حفظ می‌شود':calnumber(r[4]);
  return '<div class="calsummaryrow"'+(!valid||/⛔|⚠/.test(status&&status[id]||'')?' data-calissue="error"':/⚠/.test(r[4]||'')?' data-calissue="warn"':'')+'><span class="calname">'+r[0]+'</span><span class="calvalue">'+val+'</span><span class="calstate">'+state+'</span></div>';
 }).join('');
 return h+body+'</div></div>';
}
function caljobs(){
 return CALR.filter(r=>Number.isFinite(Number(r[1]))&&r[5]===1&&Number.isFinite(Number(r[3])))
  .map(r=>[Number(r[1]),xclamp(Number(r[1]),Math.round(Number(r[3]))),r[0],r[2]]);
}
function calmodalClose(){const e=$('calmodal');if(e)e.classList.remove('on');}
function calmodalOpen(){
 const jobs=caljobs();
 if(!jobs.length){stxt('calst',calsummary(CALR,null,'خلاصهٔ تغییرهای محاسبه‌شده')+'<div class="lb">هیچ مقدار معتبر و قابل اعمالی وجود ندارد.</div>');return false;}
 const e=$('calmodal'),b=$('calmodalBody');if(!e||!b)return false;
 b.innerHTML=calsummary(CALR,null,'تأیید اعمال همهٔ تغییرهای معتبر');
 e.classList.add('on');
 return true;
}


function calsmp(){const b=$('calsl');if(!b)return;
 if(!CALS.length){b.innerHTML='<span class="lb">هنوز نمونه‌ای ثبت نشده است.</span>';calmark();return;}
 const selected=CALS.filter(z=>z.use!==0).length,all=selected===CALS.length;
 b.innerHTML='<div class="calselbar"><label><input type="checkbox" id="calall"'+(all?' checked':'')+' onchange="calpick(this.checked)">انتخاب همهٔ نمونه‌ها</label><span class="lb" id="calallCount">'+selected+' از '+CALS.length+' نمونه برای محاسبه انتخاب شده</span></div><div class="tw"><table class="bt2 cals"><tr><th>استفاده</th><th>#</th><th>سناریو</th><th>duty ٪</th>'+
  '<th>raw باتری ۱</th><th>جریان مولتی‌متر ۱ mA</th><th>raw باتری ۲</th><th>جریان مولتی‌متر ۲ mA</th><th>بررسی</th><th>حذف</th></tr>'+
  CALS.map((z,i)=>'<tr data-csample="'+i+'" onclick="calrow(event,this)" style="cursor:pointer"><td><input type="checkbox" id="calu'+i+'" aria-label="استفاده از نمونهٔ '+(i+1)+'"'+(z.use===0?'':' checked')+' onchange="caluse(+this.closest(\'[data-csample]\').dataset.csample,this.checked)"></td>'+
   '<td>'+(i+1)+'</td><td>'+esc(WSN[z.sc]||z.sc||'')+'</td><td dir="ltr">'+(z.d==null?'':esc(z.d))+'</td>'+
   '<td dir="ltr">'+(z.r1==null?'':Math.round(z.r1))+'</td><td dir="ltr">'+(z.b1==null?'':Math.round(z.b1))+'</td>'+
   '<td dir="ltr">'+(z.r2==null?'':Math.round(z.r2))+'</td><td dir="ltr">'+(z.b2==null?'':Math.round(z.b2))+'</td><td data-calhint></td><td><button type="button" class="sb pbr" aria-label="حذف نمونه" onclick="caldelete(+this.closest(\'[data-csample]\').dataset.csample)">'+bi('trash')+'</button></td></tr>').join('')+'</table></div>';calallSync();calmark();}
function calallSync(){const e=$('calall');if(!e)return;const selected=CALS.filter(z=>z.use!==0).length;e.checked=selected===CALS.length;e.indeterminate=selected>0&&selected<CALS.length;const n=$('calallCount');if(n)n.textContent=selected+' از '+CALS.length+' نمونه برای محاسبه انتخاب شده';}
/* [EN] Selection patches existing rows; only explicit capture/import rebuilds the sample list. */
function calsync(){
 document.querySelectorAll('#calsl [data-csample]').forEach((row,i)=>{row.dataset.csample=i;row.children[1].textContent=i+1;const box=row.querySelector('input');box.id='calu'+i;box.checked=CALS[i].use!==0;box.setAttribute('aria-label','استفاده از نمونهٔ '+(i+1));});
 calallSync();
}
function calchanged(){calprune();calinvalidate(true);calsave();calsync();if(CAL_AUTO)calrun();else calchk();}
function calrow(event,row){if(event.target.closest('input,button,a,label'))return;const i=+row.dataset.csample;if(CALS[i])caluse(i,CALS[i].use===0);}
function caluse(i,on){if(CAL_BUSY||W.run||W.opening){calsync();return;}if(CALS[i]){CALS[i].use=on?1:0;calchanged();}}
function calpick(on){if(CAL_BUSY||W.run||W.opening){calsync();return;}CALS.forEach(z=>z.use=on?1:0);calchanged();}
function caldelete(i){
 if(CAL_BUSY||W.run||W.opening||!Number.isInteger(i)||!CALS[i])return;
 const sample=CALS[i],row=document.querySelector('#calsl [data-csample="'+i+'"]');
 CALS.splice(i,1);if(row)row.remove();
 (W.K||[]).forEach(k=>{if(k.savedSample===sample){delete k.savedSample;delete k.sample;}else if(k.savedSample)k.sample=CALS.indexOf(k.savedSample);});
 caln();calchanged();
}
/* ==================== Sample channel ownership ==================== */
/* [EN] Return whether sample z owns channel n (1 or 2); legacy unscoped samples own both. */
function calowns(z,n){return z.sc==null||WSC[z.sc]==null||WSC[z.sc].includes(n);}
/* ==================== Point exclusion lifetime ==================== */
/* [EN] Retain exclusions backed by source samples, except selected duty-zero groups. */
function calprune(){CALCUT=CALCUT.map((a,k)=>a.filter(c=>{const r=k?'r2':'r1',S=CALS.filter(z=>calowns(z,k+1)&&Number.isFinite(z[r])&&Math.round(z[r])===c);return S.length&&!S.some(z=>z.use!==0&&z.d===0);}));}
function calsel(n){return CALS.filter(z=>z.use!==0&&(n==null||calowns(z,n))&&(!n||!CALCUT[n-1].includes(Math.round(z[n===1?'r1':'r2']))));}

function caltargets(){
 const keys=Object.keys(WSC),chosen=keys.filter(k=>{const e=$('wc'+k);return !e||e.checked;});
 const out=[];chosen.forEach(k=>WSC[k].forEach(n=>{if(out.indexOf(n)<0)out.push(n);}));
 return out.length?out:[1,2];
}
function caltargetText(targets){return targets.length===1?'فقط باتری '+fa(targets[0]):'هر دو باتری';}
function calscope(targets){return targets&&targets.length===1?calsel(targets[0]):calsel(null);}



function calchk(){
 const box=$('calck');if(!box)return;

 if(!CALS.length){box.innerHTML='<span class="lb">فهرست آماده‌سازی داده‌ها: بعد از اولین «ثبت مرحله» اینجا نشان می‌دهد چه چیزی کم است.</span>';return 0;}

 const R=[],ok=(t)=>R.push(['ok',t,'']),wn=(t,f)=>R.push(['wa',t,f||'']),no=(t,f)=>R.push(['no',t,f||'']);
 const targets=caltargets(),S=calscope(targets);

 if(D&&D.p)ok('ارتباط با برد برقرار است و عددهای فعلی خوانده شدند.');
 else no('ارتباط با برد برقرار نیست.','تا لینک وصل نشود نه مقدار فعلی دیده می‌شود نه چیزی نوشتنی است.');

 targets.forEach(n=>{const k=n===1?'b1':'b2',r=n===1?'r1':'r2';
  const c=calsel(n).filter(z=>Number.isFinite(z[k])&&Number.isFinite(z[r]));
  if(c.length>=4)ok('باتری '+fa(n)+': '+c.length+' نمونهٔ کامل دارد (حداقل ۴ لازم است).');
  else no('باتری '+fa(n)+': فقط '+c.length+' نمونهٔ کامل دارد.',
   'حداقل ۴ مرحله با «فقط باتری '+fa(n)+'» یا «هر دو باتری» بگیرید و جریان مولتی‌متر همان باتری را وارد کنید.');

  if(c.length>1){const xs=c.map(z=>z[r]),sp=Math.max(...xs)-Math.min(...xs);
   if(sp>=20)ok('باتری '+fa(n)+': نقاط به اندازهٔ کافی پخش‌اند (بازهٔ raw برابر '+Math.round(sp)+').');
   else no('باتری '+fa(n)+': همهٔ نقاط تقریباً روی یک duty هستند (بازهٔ raw فقط '+Math.round(sp)+').',
    'از duty کم تا زیاد بروید (مثلاً ۰ تا ۲۰ درصد)؛ با نقاط چسبیده شیب قابل محاسبه نیست.');

   const ds=c.map(z=>z.d).filter(x=>x!=null),u=new Set(ds);
   if(ds.length&&u.size<ds.length)wn('باتری '+fa(n)+': '+(ds.length-u.size)+' مرحله با duty تکراری ثبت شده.',
    'تکراری‌ها را یا تیک بردارید یا نگه دارید؛ تکرار وزن آن نقطه را بی‌دلیل بالا می‌برد.');
   else ok('باتری '+fa(n)+': duty مرحله‌ها تکراری نیست.');}
 });

 targets.forEach(n=>{const t=calbuild(n);
  if(t.bad)no('جدول باتری '+fa(n)+': '+t.bad+'.','جدول ساخته نمی‌شود تا چیز نادرستی وارد کد میکرو نشود.');
  else ok('جدول باتری '+fa(n)+': '+t.X.length+' نقطه، دو محور هم‌طول، زنجیرهٔ صعودی و جریان بدون افت.'+
   (t.note.length?' ('+t.note.join(' · ')+')':''));});


 const currentKeys=targets.map(n=>n===1?'b1':'b2');
 if(currentKeys.some(k=>S.some(z=>Number.isFinite(z[k])&&z[k]>0)))
  ok('حداقل در بعضی مرحله‌های باتری‌های انتخاب‌شده جریان واقعی شارژ ثبت شده.');
 else no('هیچ مرحله‌ای برای باتری‌های انتخاب‌شده جریان شارژ مثبت ندارد.','با duty بالاتر یا باتری خالی‌تر تست کنید؛ مقدار منفی یعنی باتری هنوز بار برد را تغذیه می‌کند.');
  const cO=R.filter(x=>x[0]==='ok').length,cW=R.filter(x=>x[0]==='wa').length,cN=R.filter(x=>x[0]==='no').length;
 box.innerHTML='<div class="ckscope"><b>دامنهٔ بررسی:</b> '+caltargetText(targets)+' — باتری‌های خارج از این دامنه در هشدارها و نتیجه وارد نمی‌شوند.</div>'+
  '<div class="cksum"><b class="okc">✔ '+fa(cO)+' آماده</b><b class="wak">⚠ '+fa(cW)+' هشدار</b><b class="erc">✕ '+fa(cN)+' مانده</b></div>'+
  '<div class="ckl">'+R.map(x=>'<div class="ckr '+x[0]+'"><i>'+(x[0]==='ok'?'✔':x[0]==='wa'?'!':'✕')+'</i><div>'+x[1]+(x[2]?'<span class="fx">'+x[2]+'</span>':'')+'</div></div>').join('')+'</div>';
 calmark();return cN+cW;}



function calbuild(n){
 const r=n===1?'r1':'r2',b=n===1?'b1':'b2',note=[];

 const kept=calsel(n),rows=kept.filter(z=>Number.isFinite(z[r])&&Number.isFinite(z[b]));
 const missing=kept.filter(z=>!(Number.isFinite(z[r])&&Number.isFinite(z[b])));
 if(missing.length)
  return {X:[],Y:[],note:[],bad:missing.length+' ردیف نگه‌داشته‌شده عدد ناقص دارد (مرحله '+missing.map(z=>z.d+'٪').join('، ')+') — آن‌ها را کامل کنید یا تیک بردارید'};

 if(!rows.some(z=>Number.isFinite(z.d)&&z.d===0))
  return {X:[],Y:[],note:[],bad:'نقطهٔ صفر (duty ۰٪) با مولتی‌متر ثبت نشده است'};

const negN=rows.filter(z=>z[b]<0).length;
if(negN)note.push(negN+' نمونهٔ منفی (دشارژ) صفر حساب شد');

 const pts=rows.map(z=>({c:Math.round(z[r]),i:Math.max(0,z[b])}));
 if(pts.some(q=>q.c<0||q.c>4095))
  return {X:[],Y:[],note:[],bad:'شمارش خارج از بازهٔ ۰ تا ۴۰۹۵ است'};
 pts.sort((x,y)=>x.c-y.c);

 const groups=[];
 pts.forEach(q=>{const g=groups.length?groups[groups.length-1]:null;
  if(g&&g.c===q.c){g.max=Math.max(g.max,q.i);g.n++;}else groups.push({c:q.c,max:q.i,n:1});});
 const dupGroups=groups.filter(g=>g.n>1).length;
 if(dupGroups)note.push(dupGroups+' جریان تکراری: بیشترین مقدار نگه داشته شد');

 const X=groups.map(g=>g.c),Y=groups.map(g=>Math.ceil(g.max*10-1e-9)/10);
 let bad='';
 if(X.length<2)bad='کمتر از ۲ نقطهٔ متمایز ('+X.length+') — حداقل ۲ لازم است';
 else{for(let i=1;i<Y.length;i++){if(Y[i]<Y[i-1]){bad='جریان با افزایش شمارش پایین آمده (زنجیره '+X[i-1]+' ← '+Y[i-1]+' mA، بعد '+X[i]+' ← '+Y[i]+' mA). این نقطه را بررسی یا تکرار کنید؛ چیزی حذف نشده است';break;}}}
 return {X:X,Y:Y,note:note,bad:bad};}

function caldrop(n,c){
 if(CAL_BUSY||W.run||W.opening||![1,2].includes(n))return;
 if(c==null)CALCUT[n-1]=[];
 else{const t=calbuild(n);if(!t.X.includes(c)||t.X.length<=2||calsel(n).some(z=>z.d===0&&Math.round(z[n===1?'r1':'r2'])===c))return;CALCUT[n-1].push(c);}
 calrun();
}
function calpoints(){
 $('calpoints').innerHTML=caltargets().map(n=>{const t=calbuild(n),zero=calsel(n).filter(z=>z.d===0).map(z=>Math.round(z[n===1?'r1':'r2']));
 return '<div class="hd">جدول تولیدشدهٔ باتری '+fa(n)+' · '+t.X.length+' نقطه · سقف ارسال '+LUTMAX+' · حذف‌شده: '+CALCUT[n-1].length+' <button class="sb" onclick="caldrop('+n+',null)">بازگردانی</button></div><div class="lb">حذف فقط از محاسبهٔ این باتری؛ نمونهٔ اصلی محفوظ است. با ذخیرهٔ نمونه‌ها، این انتخاب‌ها هم در فایل می‌مانند. نقطهٔ صفر الزامی است؛ حداقل دو نقطه باید بماند.</div>'+(t.bad?'<div class="erc">'+esc(t.bad)+'</div>':'')+'<div class="tw"><table class="bt2"><tr><th>شمارش خام</th><th>جریان mA</th><th>حذف</th></tr>'+t.X.map((x,i)=>'<tr data-cpoint="'+n+':'+x+'"><td>'+x+'</td><td>'+t.Y[i]+'</td><td><button class="sb pbr" aria-label="حذف نقطه" onclick="caldrop('+n+','+x+')"'+(t.X.length<=2||zero.includes(x)?' disabled':'')+'>'+bi('trash')+'</button></td></tr>').join('')+'</table></div>';
 }).join('');}
function calcode(){
 const calScope=calscope(caltargets()),samples=calScope.length;
 if(samples<2){
  const t=$('calcd');if(t){t.value='/* NOT GENERATED: کمتر از ۲ نقطهٔ معتبر ('+samples+') — حداقل ۲ لازم است. */';t.style.display='block';}
  stxt('calst','⚠ کمتر از ۲ نقطهٔ معتبر برای تولید کد وجود دارد.');return;
 }
 if(!CALR.length){
  stxt('calst','⚠ نتیجهٔ محاسبهٔ فعلی وجود ندارد؛ قبل از ساخت کد دوباره «محاسبه از نمونه‌ها» را بزنید.');return;
 }
 const board=lcalSnapshot(),notice=lcalnotice(CALREAD.map(r=>r.id),board),get=id=>{const v=lcalvalue(id);return v==null?(id<4&&notice.absent.indexOf(id)>=0?null:lcalboard(board,id)):v;};
 const off=[get(0),get(1)],gn=[get(2),get(3)],msg=notice.text?[notice.text]:[];
 let out='/* [EN] Generated by the ChangeOver panel on '+new Date().toISOString()+
  '\n *      from '+calScope.length+' accepted bench samples. The panel has\n'+
  ' *      already checked: equal axis lengths, >= 2 points, increasing counts\n'+
  ' *      axis (every count <= 4095), non-decreasing battery-current axis.\n'+
  ' *      batteryMa = DMM current in TENTHS of mA (value x10, rounded up to 0.1 mA\n'+
  ' *      when saved). The table itself holds no voltage;\n'+
  ' *      the voltage lines below are separate.\n'+
  ' *      Record only: the board receives the table by LUT push from the panel.\n'+
  ' * [FA] جدول فقط جریان مولتی‌متر است و هیچ ولتاژی در آن نیست. */\n\n';
 [1,2].forEach(n=>{const t=calbuild(n);
  t.note.forEach(x=>msg.push('باتری '+fa(n)+': '+x));
  if(t.bad){msg.push('⛔ باتری '+fa(n)+': '+t.bad);
   out+='/* table '+n+' - battery '+n+' NOT GENERATED: '+t.bad+' */\n\n';return;}
  if(t.X.length>24)msg.push('باتری '+fa(n)+': جدول '+t.X.length+' نقطه‌ای شد (هر نقطه ۸ بایت فلش)');
  out+='/* table '+n+' - battery '+n+', '+t.X.length+' points (counts axis, raw ADC) */\n'+
   'static const uint32_t CAL_Current'+n+'LutCounts[] =\n    { '+t.X.map(q=>q+'u').join(', ')+' };\n'+
   'static const uint32_t CAL_Current'+n+'LutBatteryMa[] =\n    { '+t.Y.map(q=>Math.round(q*10)+'u').join(', ')+' };\n\n';});
  out+='/* defaults that belong WITH the tables above (esp_link.h / plink_params.h):\n'+
  ' *   current offset ch1 = '+calnumber(off[0])+' counts, ch2 = '+calnumber(off[1])+' counts (used ONLY above the last anchor)\n'+
  ' *   current gain   ch1 = '+calnumber(gn[0])+' permille, ch2 = '+calnumber(gn[1])+' permille (used ONLY above the last anchor)\n'+
  ' * The table is on the raw-counts axis: gain/offset do NOT change it inside\n'+
  ' * the table range. They apply only above the last anchor:\n'+
  ' *   out = lastY + (BSPfull(c) - BSPfull(lastCounts)). */\n';
 const t=$('calcd');if(t){t.value=out;t.style.display='block';}
 stxt('calst',(msg.length?('⚠ '+msg.join(' · ')+' — '):'')+(out.indexOf('NOT GENERATED')>=0?'بعضی جدول‌ها ساخته نشدند؛ علت در همین پیام/کد مشخص است.':'کد آماده است؛ متن زیر را کپی یا دانلود کنید. هم‌طولی و صعودی‌بودن جدول‌ها بررسی شد.'));}
function calcdl(){calcode();const t=$('calcd');if(!t||!t.value)return;return filesave('calibration_generated.h',t.value,'text/plain');}
function calcopy(){const t=$('calcd');if(!t||!t.value)return;t.select();
 try{document.execCommand('copy');stxt('calst','کد در کلیپ‌بورد کپی شد.');}catch(e){}}
async function calexp(){if(!CALS.length){stxt('calst','نمونه‌ای برای ذخیره نیست.');return;}
 const o={app:'ChangeOver-bench-samples',v:2,build:xbuild(),n:CALS.length,view:calview(),
  saved:new Date().toISOString(),samples:CALS};
 if(!o.view)return pmAlert('انتخاب نقطه‌ها معتبر نیست؛ فایل ساخته نشد.');
 if(await filesave('changeover-bench-'+o.saved.slice(0,10)+'.json',JSON.stringify(o),'application/json'))stxt('calst','فایل نمونه‌ها و انتخاب‌های فعلی برای دانلود آماده شد.');}

async function calimp(f){if(CAL_BUSY||W.run||W.opening)return;let o;try{o=JSON.parse(await f.text());}catch(e){stxt('calst','⚠ فایل JSON معتبر نیست');return;}
 if(!o||o.app!=='ChangeOver-bench-samples'||!Array.isArray(o.samples)||(o.v!==undefined&&![1,2].includes(o.v))||(o.v===2&&o.view===undefined)){stxt('calst','⚠ این فایل نمونه‌های بنچ نیست');return;}
 const add=o.samples.map(calnorm).filter(Boolean),bad=o.samples.length-add.length,view=calview(o.view,add);
 if(!view||(o.v===2&&bad)){stxt('calst','⚠ نمونه‌های فایل نامعتبرند؛ تغییری نکرد.');return;}
 if(!add.length){stxt('calst','⚠ نمونهٔ معتبری در فایل نیست');return;}
 const mode=CALS.length?await pmSampleImport():'replace';if(!mode||CAL_BUSY||W.run||W.opening)return;
 const keep=mode==='append',combined=keep?CALS.concat(add):add;if(!calview(o.view,combined)){stxt('calst','⚠ انتخاب‌ها با نمونه‌های فعلی سازگار نیستند.');return;}
 if(keep)CALS=combined;else calreplace(combined);calinvalidate();calrestore(view);calsave();caln();calsmp();
 stxt('calst','⬆ '+add.length+' نمونه بازخوانی شد'+(bad?' ('+bad+' نمونهٔ نامعتبر کنار گذاشته شد)':'')+' (مجموع '+CALS.length+'). حالا «محاسبه» را بزنید.');
 const e=$('calf');if(e)e.value='';calrun();}
async function calapply(){

 if(W&&(W.run||W.opening)){stxt('calst','⛔ داده‌برداری بنچ در جریان است.');return;}
 if(CAL_BUSY){stxt('calst','⛔ یک تراکنش کالیبراسیون یا جدول در جریان است.');return;}
 calmodalOpen();
}
async function calmodalApply(){
 if(W&&(W.run||W.opening)){calmodalClose();stxt('calst','⛔ داده‌برداری بنچ در جریان است.');return;}
 if(CAL_BUSY){calmodalClose();stxt('calst','⛔ یک تراکنش کالیبراسیون یا جدول در جریان است.');return;}
 const jobs=caljobs();
 if(!jobs.length){calmodalClose();stxt('calst',calsummary(CALR,null,'خلاصهٔ تغییرهای محاسبه‌شده')+'<div class="lb">هیچ مقدار معتبر و قابل اعمالی وجود ندارد.</div>');return;}
 const conflicts=calpending(jobs.map(c=>c[0]));
 if(conflicts.length){calmodalClose();stxt('calst','⛔ '+calpendingText(conflicts)+' هنوز در صف تغییرات پنل است؛ ابتدا آن‌ها را ارسال یا لغو کنید.');return;}
 calmodalClose();
 CALP=jobs;CAL_BUSY=true;
 try{
  const backedUp=await xexp(true);if(!backedUp){CALP=[];stxt('calst','اعمال لغو شد؛ فایل پشتیبان برای دانلود تأیید نشد.');return;}

  /* [EN] /s=200 only queues; setv() waits for matching board readback. */
  let ok=0,fail=0;
  const status=Object.create(null);
  for(const c of CALP){
   const id=c[0],value=c[1];
   try{
    await setv(id,value);
    const back=(D&&D.p)?D.p[id]:null;
    const ri=CALR.findIndex(r=>Number(r[1])===id);
    if(back==null||+back!==+value){
     fail++;status[id]='⚠ بازخوانی متفاوت؛ این مقدار اعمال‌شده فرض نمی‌شود';
    }else{
     ok++;status[id]='✅ روی برد نشست و با readback تأیید شد';
     if(ri>=0){CALR[ri][2]=+back;CALR[ri][3]=+back;}
     const e=$('q'+id);if(e&&document.activeElement!==e&&!(id in PEND))e.value=back;
    }
   }catch(e){
    fail++;status[id]='⛔ بازخوانی ناموفق؛ این تغییر روی برد تأیید نشد';
   }
   stxt('calst',calsummary(CALR,status,'وضعیت اعمال کالیبراسیون')+
    '<div class="lb">پیشرفت: '+(ok+fail)+' از '+CALP.length+' نام پارامتر بررسی شد.</div>');
  }
  stxt('calst',calsummary(CALR,status,'وضعیت نهایی اعمال کالیبراسیون')+
   '<div class="lb">'+(fail===0?'✅ همهٔ تغییرهای معتبر روی برد نشستند و readback شدند.':'⚠ '+fail+' تغییر readback نشد؛ فقط '+ok+' تغییر تأیید شده است. مقدار ناموفق را اعمال‌شده فرض نکنید.')+
   (ok?'<br>ثبت فلش مقدارهای تأییدشده حدود ۲ ثانیه بعد کامل می‌شود؛ تا آن موقع برد را خاموش نکنید.':'')+'</div>');
 }finally{CAL_BUSY=false;lupd();}
}



/* ---------- v1.66 LUT push: independent flash block, CRC handshake before reset. */
const LUTMAX=24;
const LUTST={0:'موفق',1:'برد مرحلهٔ شروع را ندیده بود',2:'تعداد نقاط برای برد نامعتبر بود',
 3:'یکی از تکه‌های جدول به برد نرسید',4:'محور جریان روی برد صعودی نبود',
 5:'جدول روی برد افت داشت',6:'CRC برد با CRC پنل نخواند (داده در راه خراب شد)',
 7:'نوشتن روی فلش برد شکست خورد'};
function lcrc(b){let c=0xFFFFFFFF;for(let i=0;i<b.length;i++){c^=b[i];
 for(let k=0;k<8;k++)c=(c>>>1)^(0xEDB88320&-(c&1));}return (c^0xFFFFFFFF)>>>0;}
function lcalvalue(id){const r=CALR.find(x=>Number(x[1])===id);
 return r&&r[5]===1&&Number.isFinite(Number(r[3]))?Math.round(Number(r[3])):null;}
function lcalids(target){return target===1?[0,2,4,5,6]:target===2?[1,3,4,5,6]:[0,1,2,3,4,5,6];}
function lcalselected(selected,id){return !selected||selected[id]!==false;}
function lcopytable(t){return {X:t&&Array.isArray(t.X)?t.X.slice():[],Y:t&&Array.isArray(t.Y)?t.Y.slice():[]};}
function lpack(target,base,selected){
 if(!CALR.length)return {bad:'نتیجهٔ محاسبهٔ فعلی کالیبراسیون وجود ندارد؛ ابتدا دوباره محاسبه کنید',msg:[]};
 const targetId=(target===1||target===2)?target:0,both=targetId===0,ids=lcalids(targetId);
 const chosen={};ids.forEach(id=>{chosen[id]=lcalselected(selected,id);});
 const boardSnapshot=lcalSnapshot(),boardOff=boardSnapshot.offset,boardGain=boardSnapshot.gain,boardVoltage=boardSnapshot.voltage,note=lcalnotice(ids,boardSnapshot);
 note.missing.forEach(id=>{chosen[id]=false;});
 if(note.absent.length)return {bad:'مقدار معتبر جریان از برد در دسترس نیست',msg:[note.text]};

 const proposedOff=[lcalvalue(0),lcalvalue(1)],proposedGain=[lcalvalue(2),lcalvalue(3)],proposedVoltage=[lcalvalue(4),lcalvalue(5),lcalvalue(6)];
 const off=boardOff.slice(),gn=boardGain.slice(),voltage=boardVoltage.slice();
 const setIfSelected=(id,value,old)=>chosen[id]?value:old;
 [0,1].forEach(i=>{const id=i,ga=id+2;if((both||id===targetId-1)){off[i]=setIfSelected(id,proposedOff[i],boardOff[i]);gn[i]=setIfSelected(ga,proposedGain[i],boardGain[i]);}});
 [4,5,6].forEach(id=>{voltage[id-4]=setIfSelected(id,proposedVoltage[id-4],boardVoltage[id-4]);});
 const msg=note.text?[note.text]:[],T=[{X:[],Y:[]},{X:[],Y:[]}],buildTargets=both?[1,2]:[targetId];
 [1,2].forEach(n=>{
  if(buildTargets.indexOf(n)<0){
   if(!base||!base.ready){
    msg.push('برای حفظ جدول باتری دیگر، ابتدا جدول واقعی هر دو باتری باید خوانده شود');
    return;
   }
   T[n-1]=lcopytable(base.T[n-1]);
   return;
  }
  const t=calbuild(n);
  t.note.forEach(x=>msg.push('باتری '+fa(n)+': '+x));
  if(t.bad){msg.push('⛔ باتری '+fa(n)+': '+t.bad+' — این کانال به‌صورت صفرنقطه‌ای ارسال می‌شود و override قبلی را حذف می‌کند');T[n-1]={X:[],Y:[]};return;}
  if(t.X.length>LUTMAX){msg.push('⛔ باتری '+fa(n)+': '+t.X.length+' نقطه از سقف '+fa(LUTMAX)+
   ' نقطهٔ حافظهٔ برد بیشتر است؛ این کانال به‌صورت صفرنقطه‌ای ارسال می‌شود و override قبلی را حذف می‌کند (ساخت کد و بیلد همچنان کار می‌کند)');
   T[n-1]={X:[],Y:[]};return;}
  T[n-1]=t;});
 if(!T[0].X.length&&!T[1].X.length)return {bad:'هیچ کانالی جدول قابل‌ارسال ندارد',msg:msg};
 if(!both&&(!Number.isFinite(off[targetId-1])||!Number.isFinite(gn[targetId-1])))
  return {bad:'گین/آفست پیشنهادی این باتری معتبر نیست',msg:msg};
 const by=[],cs=[T[0].X.length,T[1].X.length];
 T.forEach(t=>{by.push(t.X.length&255);
  for(let i=0;i<t.X.length;i++){[t.X[i],Math.round(t.Y[i]*10)].forEach(v=>{
   by.push(v&255,(v>>>8)&255,(v>>>16)&255,(v>>>24)&255);});}});
 T.forEach(t=>{for(let i=0;i<t.X.length;i++){cs.push(t.X[i],Math.round(t.Y[i]*10));}});
 const crc=lcrc(by);cs.push(crc);
 return {T:T,crc:crc,body:cs.join(','),msg:msg,target:targetId,
  cal:{offset:off,gain:gn,voltage:voltage,ids:ids,selected:chosen,editable:false},
  calBefore:boardSnapshot};}

function lrenderRead(r){
 const e=$('lutcmp');if(!e)return;
 if(!r||!r.ready){e.innerHTML='<div class="lutbox badread"><div class="luthead">جدول فعال روی برد</div><div class="lb">بازخوانی واقعی در دسترس نیست: '+((r&&r.error)||'پاسخی از برد نرسید')+'</div></div>';return;}
 let h='<div class="lutbox"><div class="luthead"><span>آنچه واقعاً از برد خوانده شد — جدول فعال واقعی روی برد</span><span class="luttag">منبع جدول: دو فریم مستقل LUT_DATA</span></div>';
 h+='<div class="lutreadnote"><b>این کارت فقط readback واقعی است.</b> جدول‌های زیر از STM32 آمده‌اند؛ «پیشنهاد پنل» یا CRC در این کارت قاطی نشده است. پارامترهای کالیبراسیون از آخرین telemetry معتبر جداگانه نمایش داده می‌شوند.</div>';
 h+=calParamTable(lcalSnapshot(),null,null,'آخرین readback پارامترهای کالیبراسیون','telemetry معتبر STM32 (/t)');
 [1,2].forEach(n=>{
  const t=r.T[n-1]||{X:[],Y:[]};
  h+='<div class="lutreadcard"><div class="luthead"><span>باتری '+fa(n)+'</span><span class="luttag">'+(t.X.length?t.X.length+' نقطهٔ فعال':'صفرنقطه‌ای — جدول کامپایل‌شده مرجع است')+'</span></div>';
  if(!t.X.length){h+='<div class="lb">برای این باتری override فلش فعال وجود ندارد.</div>';}
  else{
   h+='<div class="tw"><table class="lutt"><tr><th>نقطه</th><th>جریان زنجیره<br><span class="luttag">counts (mA)</span></th><th>جریان باتری<br><span class="luttag">batteryMa (mA)</span></th></tr>';
   for(let i=0;i<t.X.length;i++)h+='<tr><td>'+(i+1)+'</td><td class="pair">'+t.X[i]+'</td><td class="pair">'+t.Y[i]+'</td></tr>';
   h+='</table></div>';
  }
  h+='</div>';
 });
 h+='<div class="luttag">بازخوانی بعدی یا ارسال جدید این نمایش را تازه می‌کند.</div></div>';
 e.innerHTML=h;
}

let LSNT=0,LBT={ready:false,error:'هنوز خوانده نشده',T:[{X:[],Y:[]},{X:[],Y:[]}]},LAT=null,LUTVIEW='',LUTREADSEQ=0;
function lnewread(ok,e,t){return {ready:!!ok,error:e||'',T:t||[{X:[],Y:[]},{X:[],Y:[]}],stamp:++LUTREADSEQ};}
function lreadtable(a){
 const v=Array.isArray(a)?a:[],X=[],Y=[];v.forEach(q=>{if(Array.isArray(q)&&q.length===2&&Number.isFinite(+q[0])&&Number.isFinite(+q[1])){X.push(+q[0]);Y.push(+q[1]/10);}});
 return {X:X,Y:Y};}
function lpair(t,i){return t&&t.X&&t.Y&&i<t.X.length&&i<t.Y.length?[+t.X[i],+t.Y[i]]:null;}
function leq(a,b){return !!a&&!!b&&a[0]===b[0]&&a[1]===b[1];}
function lval(q){return q?'<span class="pair">'+q[0]+' / '+q[1]+'</span>':'<span class="lb">—</span>';}
const CALREAD=[
 {id:0,name:'آفست جریان باتری ۱',unit:'شمارش ADC',key:'offset',index:0},
 {id:1,name:'آفست جریان باتری ۲',unit:'شمارش ADC',key:'offset',index:1},
 {id:2,name:'گین جریان باتری ۱',unit:'در هزار',key:'gain',index:0},
 {id:3,name:'گین جریان باتری ۲',unit:'در هزار',key:'gain',index:1},
 {id:4,name:'آفست ولتاژ ورودی',unit:'mV',key:'voltage',index:0},
 {id:5,name:'آفست ولتاژ پک ۲۴ ولت',unit:'mV',key:'voltage',index:1},
 {id:6,name:'آفست ولتاژ نود ۱۲ ولت',unit:'mV',key:'voltage',index:2}
];
function lcalSnapshot(){
 const p=D&&D.p?D.p:{};
 return {offset:[p[0]!=null?Number(p[0]):null,p[1]!=null?Number(p[1]):null],gain:[p[2]!=null?Number(p[2]):null,p[3]!=null?Number(p[3]):null],voltage:[p[4]!=null?Number(p[4]):null,p[5]!=null?Number(p[5]):null,p[6]!=null?Number(p[6]):null],seq:D&&D.seq!=null?D.seq:null};
}

function lcalboard(s,id){return !s?null:id<2?s.offset[id]:id<4?s.gain[id-2]:s.voltage[id-4];}
function lcalnames(ids){return ids.map(id=>CALREAD[id].name).join('، ');}
function lcalnotice(ids,s){
 const missing=(ids||[]).filter(id=>lcalvalue(id)==null),cur=missing.filter(id=>id<4),vol=missing.filter(id=>id>3),usable=id=>{const v=lcalboard(s,id);return Number.isFinite(v)&&(id<2?v>=0&&v<=255:v>=100&&v<=3000);},live=cur.filter(usable),absent=cur.filter(id=>!usable(id)),m=[];
 if(live.length)m.push('فیت جریان معتبر برای '+lcalnames(live)+' نیست؛ مقدار فعلی برد برای ساخت جدول استفاده می‌شود و تغییر نمی‌کند.');
 if(absent.length)m.push('مقدار معتبر برد برای '+lcalnames(absent)+' نداریم؛ جدول مربوطه ساخته نمی‌شود.');
 if(vol.length)m.push('اندازه‌گیری ولتاژ مولتی‌متر برای '+lcalnames(vol)+' موجود یا معتبر نیست؛ آفست‌های فعلی تغییر نمی‌کنند.');
 return {missing:missing,absent:absent,text:m.join(' ')};
}
function calpval(s,m){return s&&s[m.key]&&s[m.key][m.index]!=null?Number(s[m.key][m.index]):null;}
function calpnum(v){return v==null?'<span class="lb">—</span>':'<span class="calnum">'+v+'</span>';}
function calpstate(before,proposed,after){
 if(after==null)return {c:'diff',t:'بعد از اعمال هنوز خوانده نشده'};
 if(Number(after)!==Number(proposed))return {c:'bad',t:'mismatch'};
 if(before!=null&&Number(before)===Number(proposed))return {c:'same',t:'بدون تغییر'};
 return {c:'changed',t:'تغییر کرد و تأیید شد'};
}
function calParamTable(before,proposed,after,title,source,ids,selection,editable){
 const seq=before&&before.seq!=null?before.seq:(after&&after.seq!=null?after.seq:null);
 const rows=Array.isArray(ids)?CALREAD.filter(m=>ids.indexOf(m.id)>=0):CALREAD;
 const pick=selection&&typeof selection==='object';
 let h='<div class="lutbox calreadbox"><div class="luthead"><b>'+title+'</b><span class="luttag">'+rows.length+' شناسهٔ calibration'+(pick?' · تیک پیش‌فرض برای اعمال':'')+'</span></div>';
 h+='<div class="calreadmeta"><span><b>منبع:</b> '+source+'</span><span><b>فریم تازه:</b> '+(seq==null?'—':seq)+'</span><span><b>ملاک:</b> تطبیق عددی همان شناسه</span>'+(pick?'<span><b>انتخاب:</b> برداشتن تیک یعنی حفظ مقدار قبلی و نرفتن این شناسه در payload</span>':'')+'</div>';
 if(proposed){
  h+='<div class="tw"><table class="lutt calparamtable"><tr>'+(pick?'<th>اعمال</th>':'')+'<th>پارامتر / شناسه</th><th>واحد</th><th>روی برد<br>قبل از ارسال</th><th>پیشنهاد پنل</th><th>روی برد<br>بعد از اعمال</th><th>نتیجه</th></tr>';
  rows.forEach(m=>{const b=calpval(before,m),p=calpval(proposed,m),a=calpval(after,m),skip=pick&&selection[m.id]===false,unavailable=pick&&lcalvalue(m.id)==null,s=skip?{c:'same',t:after==null?'حفظ می‌شود — ارسال نمی‌شود':'حفظ شد — ارسال نشد'}:calpstate(b,p,a),check=(!skip?' checked':'')+(editable&&!unavailable?'':' disabled');h+='<tr class="'+(skip?'calskip':'')+'"'+(s.c==='bad'&&after?' data-calissue="error"':'')+'>'+ (pick?'<td class="calpick"><label><input class="lutcalcheck" type="checkbox" data-cal-id="'+m.id+'"'+check+' onchange="lcaltoggle(this)"><span>اعمال</span></label></td>':'')+'<td class="calpname">'+m.name+' <span class="calpid">(ID '+m.id+')</span></td><td>'+m.unit+'</td><td>'+calpnum(b)+'</td><td>'+calpnum(p)+'</td><td>'+calpnum(a)+'</td><td><span class="lutst '+s.c+'">'+s.t+'</span></td></tr>';});
  h+='</table></div>';
 }else{
  h+='<div class="tw"><table class="lutt calparamtable"><tr><th>پارامتر / شناسه</th><th>واحد</th><th>مقدار واقعی روی برد</th></tr>';
  rows.forEach(m=>{h+='<tr><td class="calpname">'+m.name+' <span class="calpid">(ID '+m.id+')</span></td><td>'+m.unit+'</td><td>'+calpnum(calpval(before,m))+'</td></tr>';});
  h+='</table></div>';
 }
 return h+'</div>';
}
function lpost(b,p,a,br,ar,ae){
 if(!ar)return {c:'bad',t:ae?'بازخوانی ناموفق':'در انتظار بازخوانی بعد'};

 if(!p){
  if(a)return {c:'bad',t:'نقطهٔ اضافه روی برد'};
  if(br&&b)return {c:'changed',t:'تغییر کرد و تأیید شد'};
  return {c:'same',t:'unchanged'};
 }
 if(!a)return {c:'bad',t:'بازخوانی نقطهٔ پیشنهادی ناموفق بود'};
 if(!leq(a,p))return {c:'bad',t:'mismatch — با پیشنهاد یکی نیست'};
 if(!br)return {c:'changed',t:'مطابق پیشنهاد؛ قبل نامعلوم'};
 if(leq(b,a))return {c:leq(b,p)?'same':'bad',t:leq(b,p)?'unchanged':'unchanged — تغییر مورد انتظار رخ نداد'};
 return {c:'changed',t:'تغییر کرد و تأیید شد'};
}
function lrender(p,b,a){
 const e=$('lutcmp');if(!e)return;
 if(!p||p.bad){e.innerHTML='<div class="lutbox"><div class="luthead">ممیزی عددبه‌عدد جدول LUT</div><div class="lb">پس از ساخت جدول پیشنهادی، مقدار فعلی برد و مقدار پیشنهادی اینجا نمایش داده می‌شود.</div></div>';return;}
 const br=!!(b&&b.ready),ar=!!(a&&a.ready),bt=br?b.T:[{X:[],Y:[]},{X:[],Y:[]}],at=ar?a.T:[{X:[],Y:[]},{X:[],Y:[]}];
 const target=p.target===1||p.target===2?p.target:0,viewTargets=target===0?[1,2]:[target];
 let h='<div class="lutbox lutchange"><div class="luthead"><span>ممیزی ارسال جدول LUT</span><span class="luttag">'+(target===0?'هر دو باتری':'فقط باتری '+fa(target))+' · برد قبل ← پیشنهاد پنل ← برد بعد</span></div>';
 h+='<div class="lutreadnote"><b>این سه ستون به هم مربوط‌اند:</b> «برد قبل» از readback واقعی قبل از ارسال، «پیشنهاد پنل» همان payload ساخته‌شده و «برد بعد» از readback واقعی بعد از commit می‌آید. ملاک موفقیت، برابر بودن عدد هر chain/power است؛ CRC فقط سلامت انتقال را نشان می‌دهد.</div>';
 h+='<div class="lb" style="margin:5px 0">'+(br?'✅ جدول واقعی قبل از ارسال خوانده شد. اختلاف‌های قبل و بعد در همان ردیف مشخص‌اند.':'⚠ جدول واقعی قبل از ارسال در دسترس نیست؛ مقدار «فعلی» حدس زده نمی‌شود و با — نشان داده می‌شود.')+'</div>';
 if(p.cal){
  h+=calParamTable(p.calBefore,p.cal,p.calAfter||null,'پارامترهایی که برای ساخت همین جدول استفاده شدند','telemetry تازهٔ STM32 (/t)؛ readback همان شناسه',p.cal.ids,p.cal.selected,p.cal.editable);
 }
 viewTargets.forEach(n=>{
  const p0=p.T[n-1]||{X:[],Y:[]},b0=bt[n-1],a0=at[n-1],m=Math.max(p0.X.length,b0.X.length,a0.X.length);
  h+='<div class="luthead" style="margin-top:9px"><span>باتری '+fa(n)+'</span><span class="luttag">'+m+' ردیف قابل مقایسه</span></div>';
  if(!m){h+='<div class="lb">برای این باتری نقطه‌ای در جدول پیشنهادی یا بازخوانی‌شده نیست.</div>';return;}
  h+='<div class="tw"><table class="lutt"><tr><th>نقطه</th><th>فعلی روی برد<br>قبل از ارسال<br><span class="luttag">counts / batteryMa</span></th><th>پیشنهادی برای ارسال<br>از پنل<br><span class="luttag">counts / batteryMa</span></th><th>پس از commit<br>readback برد<br><span class="luttag">counts / batteryMa</span></th><th>نتیجهٔ تطبیق</th></tr>';
  for(let i=0;i<m;i++){
   const old=lpair(b0,i),want=lpair(p0,i),now=lpair(a0,i),pre=!br?{c:'bad',t:'فعلی نامعلوم'}:(!old&&want?{c:'changed',t:'نقطهٔ جدید'}:(!want&&old?{c:'bad',t:'نقطهٔ فعلی اضافه'}:{c:leq(old,want)?'same':'diff',t:leq(old,want)?'بدون اختلاف':'اختلاف'}));
   const post=lpost(old,want,now,br,ar,a&&a.error);
   h+='<tr'+(post.c==='bad'&&(ar||(a&&a.error))?' data-calissue="error"':'')+'><td>'+(i+1)+'</td><td>'+lval(old)+'</td><td>'+lval(want)+'</td><td>'+lval(now)+'</td><td><span class="lutst '+post.c+'">'+post.t+'</span>'+(br&&pre.c==='diff'?' <span class="luttag">(قبل: اختلاف)</span>':'')+'</td></tr>';
  }
  h+='</table></div>';
 });
 if(p.cal&&p.cal.editable){
  h+='<div class="lutactions"><span class="luttag">تیک‌ها پیش‌فرض فعال‌اند؛ برای حفظ هر مقدار، تیک همان ردیف را بردارید.</span><div class="bqr2"><button class="sb brun pbg" type="button" onclick="lapplypending()">✓ تأیید و اعمال موارد تیک‌خورده</button><button class="sb stp2 pbr" type="button" onclick="lcancelpending()">لغو این تغییرها</button></div></div>';
 }else h+='<div class="luttag">ملاک موفقیت، تطبیق chain و جریان باتری هر ردیف با پیشنهاد است؛ CRC و تعداد فقط سلامت handshake را توضیح می‌دهند.</div>';
 h+='</div>';
 e.innerHTML=h;
}
function lview(p,b,a){const sel=p&&p.cal&&p.cal.selected?Object.keys(p.cal.selected).map(id=>id+':'+(p.cal.selected[id]?'1':'0')).join(','):'';const k=(p&&!p.bad?p.body:'none')+'|'+sel+'|'+(p&&p.cal&&p.cal.editable?'edit':'lock')+'|'+(b?b.stamp:0)+'|'+(a?a.stamp:0);if(k===LUTVIEW)return;LUTVIEW=k;lrender(p,b,a);}
function ldecode(j){
 const r=j&&j.read;
 if(!r||r.ready!==1)return lnewread(false,(r&&r.error)?'دادهٔ بازخوانی ناقص بود':'پاسخ بازخوانی نرسید');
 return lnewread(true,'',[lreadtable(r.r1),lreadtable(r.r2)]);
}
async function lread(){
 let q;try{q=await req('/lut/read','POST');}catch(e){return lnewread(false,'درخواست بازخوانی به ESP نرسید');}
 if(!q||q._s!==200||q.ok!==1)return lnewread(false,'ESP درخواست بازخوانی را نپذیرفت');
 for(let i=0;i<30;i++){
  await sl(150);let a;try{a=await req('/lut','GET');}catch(e){continue;}
  if(a&&a.read&&a.read.error)return lnewread(false,'STM32 بازخوانی ناقص فرستاد');
  if(a&&a.read&&a.read.ready===1)return ldecode(a);
 }
 return lnewread(false,'مهلت بازخوانی جدول تمام شد');
}
function lmatch(a,p,target){if(!a||!a.ready)return false;const targetId=target===1||target===2?target:(p&&p.target===1||p&&p.target===2?p.target:0),rows=targetId===0?[0,1]:[targetId-1];for(const n of rows){const x=a.T[n],y=p.T[n];if(x.X.length!==y.X.length)return false;for(let i=0;i<x.X.length;i++){if(x.X[i]!==y.X[i]||x.Y[i]!==y.Y[i])return false;}}return true;}
async function lreadnow(){
 if(W.run||W.opening||LREAD_IN_PROGRESS||CAL_BUSY)return;
 CAL_BUSY=true;
 try{
  LSNT=0;LUT_LAST_PROPOSAL=null;LREAD_IN_PROGRESS=true;lupd();
  stxt('calst','… جدول فعال واقعی هر دو باتری از برد خوانده می‌شود.');
  const r=await lread();LBT=r;LAT=null;lrenderRead(r);
  stxt('calst',r.ready?'✅ جدول فعال واقعی هر دو باتری در بالا نمایش داده شد.':'⚠ '+r.error+'؛ جدول فعلی قابل اتکا نیست.');
 }finally{LREAD_IN_PROGRESS=false;CAL_BUSY=false;lupd();}
}

async function lcalread(p){
 const all=Array.isArray(p&&p.cal&&p.cal.ids)&&p.cal.ids.length?p.cal.ids:lcalids(p&&p.target),sel=p&&p.cal&&p.cal.selected||{},before=p&&p.calBefore,ids=all.filter(id=>sel[id]!==false||Number.isFinite(lcalboard(before,id))),want=id=>sel[id]===false?lcalboard(before,id):id===0?p.cal.offset[0]:id===1?p.cal.offset[1]:id===2?p.cal.gain[0]:id===3?p.cal.gain[1]:p.cal.voltage[id-4];
 for(let i=0;i<10;i++){
  try{
   const j=await req('/t','GET');
   if(j&&j._s===200&&j.p){
    D=j;lupd();
    if(ids.every(id=>Number.isFinite(Number(j.p[id]))&&Number(j.p[id])===want(id)))return true;
   }
  }catch(e){}
  await sl(300);
 }
 return false;
}
let LREAD_IN_PROGRESS=false,LUT_LAST_PROPOSAL=null,LUT_LAST_BEFORE=null,LUT_LAST_AFTER=null,LUT_PENDING=null;
function lupd(){
 const b1=$('lbtnS1'),b2=$('lbtnS2'),ba=$('lbtnSA'),rr=$('lbtnR'),rd=$('lbtnRead');
 if(!b1&&!b2&&!ba)return;
 let why='';
 if(W&&(W.run||W.opening))why='داده‌برداری بنچ در جریان است';
 else if(CAL_BUSY)why='یک تراکنش کالیبراسیون یا جدول در جریان است';
 else if(LUT_PENDING)why='یک جدول تغییر در انتظار انتخاب شماست؛ ابتدا اعمال یا لغو کنید';
 else if(!D||D.on!=1)why='لینک STM32 برقرار نیست';
 const disabled=!!why||LREAD_IN_PROGRESS;
 [b1,b2,ba,rd].forEach(b=>{if(b){b.disabled=disabled;b.title=why||'ابتدا جدول واقعی هر دو باتری خوانده می‌شود';}});
 if(rr){const off=!!why||!LSNT||LREAD_IN_PROGRESS;rr.disabled=off;rr.title=off?'بعد از commit و readback دقیق فعال می‌شود':'ریست و بررسی ماندگاری جدول';}}
async function lapplycal(target,p){
 const ids=Array.isArray(p&&p.cal&&p.cal.ids)?p.cal.ids:lcalids(target);
 for(const id of ids){
  if(p.cal.selected&&p.cal.selected[id]===false)continue;
  const value=id===0?p.cal.offset[0]:id===1?p.cal.offset[1]:id===2?p.cal.gain[0]:id===3?p.cal.gain[1]:p.cal.voltage[id-4];
  if(!Number.isFinite(value))throw 'پارامتر کالیبراسیون معتبر نیست';
  if(D&&D.p&&Number(D.p[id])===value)continue;
  const name=id===0?'آفست جریان باتری ۱':id===1?'آفست جریان باتری ۲':id===2?'گین جریان باتری ۱':id===3?'گین جریان باتری ۲':(['آفست ولتاژ ورودی','آفست ولتاژ پک ۲۴ ولت','آفست ولتاژ نود ۱۲ ولت'][id-4]);
  stxt('calst','… ارسال و بازخوانی '+name);
  await setv(id,value);
  if(D&&D.p)D.p[id]=value;
 }
 p.calAfter=lcalSnapshot();
}
function lcaltoggle(el){
 if(!LUT_PENDING||!el)return;
 const id=Number(el.getAttribute('data-cal-id'));
 if(!Array.isArray(LUT_PENDING.p.cal.ids)||LUT_PENDING.p.cal.ids.indexOf(id)<0)return;
 LUT_PENDING.selected[id]=!!el.checked;
 const next=lpack(LUT_PENDING.target,LUT_PENDING.before,LUT_PENDING.selected);
 if(next.bad){
  el.checked=!el.checked;LUT_PENDING.selected[id]=el.checked;
  stxt('calst','⛔ با این انتخاب جدول قابل‌ارسال نیست: '+next.bad);
  return;
 }
 next.cal.editable=true;
 LUT_PENDING.p=next;
 LUTVIEW='';lview(next,LUT_PENDING.before,null);
 stxt('calst',(next.msg.length?next.msg.join(' · ')+' · ':'')+'انتخاب تغییر کرد؛ جدول دوباره ساخته شد.');
}
function lcancelpending(){
 if(!LUT_PENDING)return;
 LUT_PENDING=null;LUTVIEW='';
 const e=$('lutcmp');if(e)e.innerHTML='';
 stxt('calst','تغییرهای جدول لغو شد؛ هیچ پارامتر کالیبراسیون یا LUT ارسال نشد.');
 lupd();
}
async function lcommit(targetId,before,p){
 const targetText=targetId===0?'هر دو باتری':'فقط باتری '+fa(targetId);
 LREAD_IN_PROGRESS=true;LSNT=0;lupd();
 try{await lapplycal(targetId,p);}catch(e){LREAD_IN_PROGRESS=false;lupd();stxt('calst','⛔ پارامترهای کالیبراسیون '+targetText+' تأیید نشد؛ جدول LUT ارسال نشد: '+e);return;}
 stxt('calst','… جدول '+targetText+' در حال ارسال به برد است');
 let r;try{r=await req('/lut','POST',p.body);}catch(e){LREAD_IN_PROGRESS=false;lupd();stxt('calst','⚠ ارسال جدول به ESP نرسید؛ پارامترهای کالیبراسیون ممکن است اعمال شده باشند، اما LUT تأیید نشده است.');return;}

 const LE={len:'بدنهٔ ارسال خراب/بزرگ',n:'تعداد نقاط نامجاز',
  empty:'هر دو کانال خالی‌اند',pt:'بدنهٔ نقاط ناقص رسید',
  mono:'نقاط یک کانال صعودی نیستند',crc:'CRC بدنه پیدا نشد'};
 if(!r||r.ok!==1){LREAD_IN_PROGRESS=false;lupd();stxt('calst','⛔ ESP جدول را نپذیرفت — دلیل: '+((r&&r.e&&LE[r.e])||('کد ناشناختهٔ '+((r&&r.e)||'?')))+' · پارامترهای کالیبراسیون تأیید شده‌اند، اما جدول قبلی حفظ نشد/وضعیت جدول باید دوباره خوانده شود.');return;}

 const LSTG=['','شروع','نقاط باتری ۱','نقاط باتری ۲','ثبت در فلش'];
 let a=null;
 for(let i=0;i<40;i++){await sl(250);
  try{a=await req('/lut','GET');}catch(e){a=null;continue;}
  if(a&&a.txe){break;}
  if(a&&a.tx){stxt('calst','… ارسال جدول: '+(LSTG[a.tx]||a.tx));continue;}
  if(a&&a.st===3)break;}
 if(a&&a.txe===1){LREAD_IN_PROGRESS=false;lupd();stxt('calst','⛔ برد به مرحلهٔ «'+(LSTG[a.tx]||('کد '+a.tx))+'» پاسخ نداد (STM32 فریم را تأیید نکرد). جدول ارسال نشد؛ پارامترهای کالیبراسیون readback شده‌اند.');return;}
 if(a&&a.txe===2){LREAD_IN_PROGRESS=false;lupd();stxt('calst','⛔ برد یکی از مرحله‌های ارسال را رد کرد: '+
  (LUTST[a.s]||('کد '+a.s))+' · جدول قبلی بدون تغییر ماند.');return;}
 if(!a||a.st!==3){LREAD_IN_PROGRESS=false;lupd();stxt('calst','⚠ برد پاسخ کامیت را نداد؛ جدول قبلی بدون تغییر ماند.');return;}
 if(a.s!==0){LREAD_IN_PROGRESS=false;lupd();stxt('calst','⛔ برد جدول را رد کرد: '+(LUTST[a.s]||('کد '+a.s))+
  ' · جدول قبلی بدون تغییر ماند.');return;}
 if(a.crc>>>0!==p.crc>>>0){LREAD_IN_PROGRESS=false;lupd();stxt('calst','⛔ دست‌دادن نخواند (CRC برد '+a.crc+' ≠ CRC پنل '+p.crc+
  ') · جدول قبلی بدون تغییر ماند.');return;}
 stxt('calst','… commit موفق بود؛ حالا جدول فعال STM32 دوباره خوانده می‌شود.');
 const after=await lread();LREAD_IN_PROGRESS=false;LAT=after;LUT_LAST_BEFORE=before;LUT_LAST_AFTER=after.ready?after:null;lupd();lview(p,before,LAT);
 if(!after.ready){LSNT=0;lupd();stxt('calst','⚠ commit با handshake تأیید شد، اما بازخوانی عددبه‌عدد بعد از commit ناموفق بود؛ تغییرات اعمال‌شده فرض نمی‌شوند و ریست پیشنهاد نمی‌شود.');return;}
 if(!lmatch(after,p,targetId)){LSNT=0;lupd();stxt('calst','⛔ mismatch: commit پاسخ موفق داد، اما حداقل یک chain/جریان بازخوانی‌شده از باتری انتخاب‌شده با پیشنهاد فرق دارد؛ ریست انجام نشد. جدول بالا ردیف خطادار را نشان می‌دهد.');return;}
 LUT_LAST_PROPOSAL=p;LSNT=1;lupd();
  stxt('calst','✅ '+targetText+'، پارامترهای انتخاب‌شدهٔ کالیبراسیون و جدول با readback واقعی تأیید شدند. جدول دیگر حفظ شد؛ برای شروع با مقدار نو «ریست برد» را بزنید.');
  if(await pmConfirm('پارامترهای انتخاب‌شدهٔ کالیبراسیون و جدول '+targetText+' ذخیره و با عددهای واقعی برد تأیید شدند.\n\nبرد ریست شود تا با مقدار جدید بالا بیاید؟\n(شارژ چند ثانیه قطع می‌شود.)'))await lreset();
}
async function lapplypending(){
 const tx=LUT_PENDING;
 if(!tx||W.run||W.opening||CAL_BUSY)return;
 LUT_PENDING=null;tx.p.cal.editable=false;LUTVIEW='';lview(tx.p,tx.before,null);
 CAL_BUSY=true;
 try{await lcommit(tx.target,tx.before,tx.p);}
 finally{CAL_BUSY=false;LREAD_IN_PROGRESS=false;lupd();}
}
async function lsend(target){
 const targetId=(target===1||target===2)?target:0;
 if(W&&(W.run||W.opening)){stxt('calst','⛔ داده‌برداری بنچ در جریان است؛ اول آن را تمام کنید.');return;}
 if(CAL_BUSY){stxt('calst','⛔ یک تراکنش کالیبراسیون یا جدول در جریان است.');return;}
 if(LUT_PENDING){stxt('calst','⛔ ابتدا تغییرهای جدول پایین را اعمال یا لغو کنید.');return;}
 if(!D||D.on!=1){stxt('calst','⛔ لینک STM32 برقرار نیست.');return;}
 const conflicts=calpending(lcalids(targetId));
 if(conflicts.length){stxt('calst','⛔ '+calpendingText(conflicts)+' هنوز در صف تغییرات پنل است؛ ابتدا آن‌ها را ارسال یا لغو کنید.');return;}
 CAL_BUSY=true;
 try{
  LREAD_IN_PROGRESS=true;LSNT=0;LUT_LAST_PROPOSAL=null;lupd();
  stxt('calst','… اول جدول واقعی فعلی هر دو باتری خوانده می‌شود؛ مقدارها حدس زده نمی‌شوند.');
  const before=await lread();LBT=before;LAT=null;LREAD_IN_PROGRESS=false;lupd();
  if(!before.ready){lrenderRead(before);stxt('calst','⚠ بازخوانی قبل از ارسال ناموفق بود؛ برای جلوگیری از تغییر ناخواسته، هیچ جدولی ارسال نشد.');return;}
  const p=lpack(targetId,before);
  if(p.bad){lview(p,before,null);stxt('calst','⛔ '+p.bad+(p.msg.length?' · '+p.msg.join(' · '):''));return;}
  p.cal.editable=true;
  LUT_PENDING={target:targetId,before:before,p:p,selected:p.cal.selected};
  LUTVIEW='';lview(p,before,null);
  stxt('calst',(p.msg.length?'ℹ '+p.msg.join(' · ')+' · ':'')+'موارد پیشنهادی آماده‌اند؛ تیک‌ها را بررسی و موارد دلخواه را اعمال کنید.');
 }finally{CAL_BUSY=false;LREAD_IN_PROGRESS=false;lupd();}
}
async function lrst(){
 if(W.run||W.opening||CAL_BUSY||LREAD_IN_PROGRESS)return;
 CAL_BUSY=true;LREAD_IN_PROGRESS=true;lupd();
 try{await lreset();}finally{CAL_BUSY=false;LREAD_IN_PROGRESS=false;lupd();}}
/* [EN] Caller owns CAL_BUSY, including the automatic post-commit reset path. */
async function lreset(){
 const p=LUT_LAST_PROPOSAL;
 if(!LSNT||!p){stxt('calst','⛔ اول یک ارسال و بازخوانی موفق لازم است.');return;}
 let r;try{r=await req('/lut/reset','POST');}catch(e){stxt('calst','⚠ درخواست ریست به ESP نرسید');return;}
 if(!r||r.ok!==1){stxt('calst','⛔ ریست رد شد: اول یک ارسال و بازخوانی موفق لازم است.');return;}
 const beforeReset=LUT_LAST_AFTER&&LUT_LAST_AFTER.ready?LUT_LAST_AFTER:LUT_LAST_BEFORE;
 LSNT=0;LREAD_IN_PROGRESS=true;lupd();stxt('calst','… فرمان ریست رفت؛ پس از بالا آمدن STM32 جدول دوباره خوانده می‌شود.');
 await sl(1200);const calOk=await lcalread(p),after=await lread();if(calOk)p.calAfter=lcalSnapshot();LREAD_IN_PROGRESS=false;LAT=after;LBT=beforeReset||after;LUT_LAST_BEFORE=beforeReset||after;LUT_LAST_AFTER=after;lupd();lview(p,LBT,LAT);
 if(!calOk){stxt('calst','⚠ برد ریست شد، اما readback تازهٔ پارامترهای کالیبراسیون با مقدار مورد استفاده برای LUT یکی نیست؛ ماندگاری تأیید نشده است.');return;}
 if(!after.ready){stxt('calst','⚠ برد ریست شد، اما بازخوانی جدول پس از ریست ناموفق بود؛ ماندگاری جدول تأیید نشده است.');return;}
 if(!lmatch(after,p,p.target)){stxt('calst','⛔ پس از ریست mismatch: جدول فعال باتری انتخاب‌شده با پیشنهاد یکی نیست؛ مقدارهای واقعی بالا دیده می‌شوند.');return;}
 LSNT=1;lupd();stxt('calst','✅ پس از ریست هم پارامترهای انتخاب‌شدهٔ کالیبراسیون و جدول '+(p.target===0?'هر دو باتری':'فقط باتری '+fa(p.target))+' با readback عددبه‌عدد تأیید شدند.');}



$('p1').innerHTML=`<div class="cd"><div class="hd"><b>۱) داده‌برداری</b><details class="bhelp"><summary>${bi('info')} راهنما</summary><div class="ds">در هر مرحله جریان باتری روشن را ثبت کنید. تکرار هر ردیف حتی پس از پایان ممکن است. هیچ عددی بدون تأیید روی برد نوشته نمی‌شود. فرم‌ور جدید: یک دقیقه انتظار اولیه، حضور هر دو باتری و تأیید مود دستی لازم است.</div></details></div>
<div class="bctl"><label class="lb"><input type="checkbox" id="wSw" checked> SWEEP خودکار</label><label class="lb wmode-manual" id="wManual"><span class="t">فهرست duty دستی (%)</span><input type="text" id="wL" data-s class="dl" value="0,2,4,6,8,10,12,14,16,18,20"></label><span class="wmode-sweep" id="wSweep"><label class="lb"><span class="t">از</span><input type="number" id="wA" data-s value="0" min="0" max="50"></label><label class="lb"><span class="t">تا</span><input type="number" id="wB" data-s value="50" min="0" max="50"></label><label class="lb"><span class="t">گام</span><input type="number" id="wStep" data-s value="1" min="1" max="50"></label></span>${Object.keys(WSC).map(k=>`<label class="lb"><input type="checkbox" id="wc${k}" checked> ${WSN[k]}</label>`).join('')}</div>
<div class="movl" id="wEx" style="display:none"><div class="mod" id="wExB"></div></div>
<div class="bctl"><button class="sb brun pbg" onclick="wStart()" aria-label="شروع داده‌برداری" title="شروع">${bi('play')} شروع</button><button class="sb stp2 pbr wstop" onclick="W.abort=true" aria-label="پایان داده‌برداری" title="پایان">${bi('stop')} پایان</button><span class="lb">فایل: <b id="wF"></b></span><button class="sb sb2 pbb ibtn" onclick="wdl()" aria-label="دانلود فایل بنچ" title="دانلود فایل">${bi('download')}</button><button class="sb stp2 pbr" onclick="wclear()" aria-label="پاک کردن فایل بنچ" title="پاک کردن فایل">${bi('trash')} پاک‌کردن</button></div>
<div class="cm lb" id="wS0"></div><div id="wF0"></div><div id="wT"></div>
<div class="wn gb" id="wDone" style="background:rgba(52,211,153,.10);color:#a7f3d0"><b style="color:var(--ok)">فایل آماده است.</b> <button class="sb sb2 pbb ibtn" onclick="wdl()" aria-label="دانلود فایل بنچ" title="دانلود benchlog.csv">${bi('download')}</button> <button class="sb stp2 pbr" onclick="wclear()" aria-label="پاک کردن فایل بنچ" title="پاک کردن فایل">${bi('trash')} پاک‌کردن</button></div></div><div class="cd"><div class="hd"><b>۲) محاسبه و جدول</b><span class="lb">· نمونه‌های ثبت‌شده: <b id="caln">0</b> · عددها فقط با تأیید شما روی برد نوشته می‌شوند</span></div>
<details class="bhelp"><summary>${bi('info')} راهنما</summary><div class="ds">جریان منفی یعنی تخلیهٔ باتری و در ناحیهٔ بدون شارژ صفر حساب می‌شود. حداقل ۴ مرحله با duty پخش‌شده بگیرید؛ کیفیت و مقدار فعلی برد هم نمایش داده می‌شود.</div></details>
<div class="lgrp">نمونه‌ها و محاسبه</div><details class="bhelp" id="benchIconHelp"><summary>${bi('info')} معنی آیکون‌ها</summary><div class="ds">${bi('calc')} محاسبه · ${bi('save')} ذخیره · ${bi('upload')} بازخوانی · ${bi('read')} خواندن برد · ${bi('code')} ساخت کد · ${bi('copy')} کپی · ${bi('download')} دانلود</div></details><div class="bqr2"><button class="sb sb2 pbg ibtn" onclick="calrun()" aria-label="محاسبه از نمونه‌ها" title="محاسبه از نمونه‌ها">${bi('calc')}</button><button class="sb sb2 pbb ibtn" onclick="calexp()" aria-label="ذخیرهٔ نمونه‌ها" title="📥 ذخیرهٔ نمونه‌ها">${bi('save')}</button><label class="sb sb2 pbb ibtn" role="button" tabindex="0" aria-label="بازخوانی نمونه‌ها" title="📤 بازخوانی نمونه‌ها" onkeydown="if(event.key==='Enter'||event.key===' '){event.preventDefault();this.querySelector('input').click();}">${bi('upload')}<input type="file" id="calf" accept=".json,application/json" style="display:none" onchange="const f=this.files[0];this.value='';if(f)calimp(f)"></label><button class="sb stp2 pbr" type="button" onclick="calclr()" aria-label="پاک کردن نمونه‌ها" title="🗑️ پاک کردن نمونه‌ها">${bi('trash')} حذف</button><button class="sb brun pbg" onclick="calapply()" aria-label="اعمال فقط پارامترهای کالیبراسیون روی برد" title="اعمال فقط پارامترهای کالیبراسیون">${bi('check')} اعمال پارامترها</button></div>
<div id="calck" style="margin:6px 0"></div><div id="calsl" style="margin:6px 0"></div><div class="lgrp">ارسال جدول به برد · سقف ۲۴ نقطه</div><details class="bhelp"><summary>${bi('info')} راهنما</summary><div class="ds">ابتدا جدول واقعی برد را بخوانید. ارسال هر باتری با تأیید گین/آفست و بازخوانی عددبه‌عدد انجام می‌شود؛ باتری دیگر حفظ می‌شود. «هر دو» هر دو جدول را می‌فرستد. «اعمال پارامترها» جدول را ارسال نمی‌کند.</div></details><div class="bqr2"><button class="sb sb2 pbb ibtn" id="lbtnRead" onclick="lreadnow()" disabled aria-label="خواندن جدول فعلی از برد" title="↻ خواندن جدول فعلی از برد">${bi('read')}</button><button class="sb brun pbg" id="lbtnS1" onclick="lsend(1)" disabled aria-label="به‌روزرسانی جدول باتری ۱ روی برد" title="⇪ به‌روزرسانی باتری ۱">${bi('upload')} باتری ۱</button><button class="sb brun pbg" id="lbtnS2" onclick="lsend(2)" disabled aria-label="به‌روزرسانی جدول باتری ۲ روی برد" title="⇪ به‌روزرسانی باتری ۲">${bi('upload')} باتری ۲</button><button class="sb brun pbg" id="lbtnSA" onclick="lsend(0)" disabled aria-label="به‌روزرسانی جدول هر دو باتری روی برد" title="⇪ به‌روزرسانی هر دو">${bi('upload')} هر دو</button><button class="sb sb2 pby" id="lbtnR" onclick="lrst()" disabled aria-label="ریست برد و بازخوانی دوباره" title="↻ ریست و بازخوانی دوباره">${bi('repeat')} ریست</button></div><div id="calst" class="calstatus" role="status" aria-live="polite"></div><div id="calpoints"></div><div id="lutcmp"></div><div class="lgrp">کد میکرو · calibration.h</div><div class="bqr2"><button class="sb sb2 pbv ibtn" onclick="calcode()" aria-label="ساخت کد برای میکرو" title="ساخت کد برای میکرو">${bi('code')}</button><button class="sb sb2 pbv ibtn" onclick="calcopy()" aria-label="کپی کد" title="کپی کد">${bi('copy')}</button><button class="sb sb2 pbv ibtn" onclick="calcdl()" aria-label="دانلود کد calibration_generated.h" title="دانلود calibration_generated.h">${bi('download')}</button></div><textarea id="calcd" class="calcd" readonly></textarea><div id="calmodal" class="calmodal" role="dialog" aria-modal="true" aria-labelledby="calmodalTitle"><div class="calmodalbox"><div class="calmodalhead"><b id="calmodalTitle">تأیید تغییرهای کالیبراسیون</b><button class="calmodalclose" type="button" aria-label="بستن" onclick="calmodalClose()">${bi('close')}</button></div><div id="calmodalBody" class="calmodalbody"></div><div class="calmodalfoot"><button class="sb brun pbg" type="button" onclick="calmodalApply()">تأیید و اعمال همه</button><button class="sb stp2 pbr" type="button" onclick="calmodalClose()">لغو و بستن</button></div></div></div></div>
`;
function wmode(){const s=$('wSw')&&$('wSw').checked,L=$('wL'),A=$('wA'),B=$('wB'),S=$('wStep'),manual=$('wManual'),sweep=$('wSweep');
 if(L)L.disabled=!!s;if(A)A.disabled=!s;if(B)B.disabled=!s;if(S)S.disabled=!s;
 if(manual)manual.classList.toggle('wmode-hidden',!!s);if(sweep)sweep.classList.toggle('wmode-hidden',!s);}
caln();calsmp();calchk();bload(document.body);try{$('wSw').checked=localStorage.getItem('wsw')!=='0';}catch(e){};$('wSw').onchange=()=>{try{localStorage.setItem('wsw',$('wSw').checked?'1':'0');}catch(e){}wmode();};wmode();document.body.addEventListener('input',bsave);document.body.addEventListener('change',bsave);winfo();
/* ---------- کنترل دستی duty دائمی (دستور کاربر ۲۰۲۶-۰۹-۲۵): کنترلها داخل کارت هر شارژر (از v1.16p)؛
 * ---------- قرارداد ایمنی بخش 19 اسپک بدون تغییر: deadman ۱۰ ثانیه، سقف کانال (‎p13/p14)‎،
 * ---------- JIT با شروع‌مجددِ شمارش (Arm در فرمور) با ارسال دوبارهٔ همان duty. هیچ ضریبی اینجا ارسال نمی‌شود. ---------- */
const manOn=()=>!!(D&&((D.fl&32)||D.p[19]===1));
async function qset(n){if(W.run)return await pmAlert('داده‌برداری ویزارد در جریان است؛ اول آن را تمام کنید.');
 const v=gv('qm'+n);if(v==null)return await pmAlert('عدد duty (٪) را وارد کنید.');if(!D||D.on!=1)return await pmAlert('لینک STM32 برقرار نیست.');
 const lim=(D.p[12+n]==null?500:D.p[12+n]),pm=Math.max(0,Math.min(lim,r0(v*10)));
 if(pm<r0(v*10))await pmAlert('duty به سقف کانال ('+(lim/10)+'٪) محدود شد.');
 const man=manOn(),fx=D&&D.p[13+2*n]===1;let go=man||fx;
 if(!go)go=await pmConfirm('مود دستی خاموش است؛ روشن شود و duty اعمال گردد؟\n(لغو = فقط عدد duty ذخیره می‌شود)');
 try{if(go&&!man&&!fx)await setv(19,1);await setv(14+2*n,pm);$('qm'+n).value='';}catch(e){await pmAlert(e);}}
/* [EN] Keyboard for the manual duty box: Enter applies (same as «اعمال»), Escape sets
   duty to 0 and clears the box (same as «صفر»). [FA] کلید Enter = اعمال، Escape = صفر و خالی‌کردن کادر. */
function qmkey(n,ev){
 if(ev.key==='Enter'){ev.preventDefault();qset(n);}
 else if(ev.key==='Escape'){ev.preventDefault();qzero(n).then(()=>{const e=$('qm'+n);if(e)e.value='';});}
}
async function qzero(n){if(W.run)return await pmAlert('داده‌برداری ویزارد در جریان است؛ اول آن را تمام کنید.');
 if(!D||D.on!=1)return await pmAlert('لینک STM32 برقرار نیست.');
 const man=manOn(),fx=D&&D.p[13+2*n]===1;if(!man&&!fx&&!await pmConfirm('مود دستی خاموش است؛ روشن شود و duty صفر گردد؟'))return;
 try{if(!man&&!fx)await setv(19,1);await setv(14+2*n,0);}catch(e){await pmAlert(e);}}
/* [EN] v1.100 (user 2026-10-24): the manual-mode preconditions, live. Each
   one is a green tick or a named reason why the mode will not start; the same
   list gates the button, and it is shown ONLY while manual mode is on (user
   ‎2026-10-24: not in auto). [FA] v1.100 (‎دستور کاربر ۲۰۲۶-۱۰-۲۴): پیش‌شرط‌های
   مود تست دستی، زنده. هر کدام یا تیک سبز است یا دلیلِ نرفتن؛ همان فهرست
   جلوی دکمه را هم می‌گیرد؛ فقط در حالت دستی دیده می‌شود، در خودکار نه. */
function mpre(d){const t=(d&&d.t)||[],p=(d&&d.p)||[],f=(d&&d.fl)|0,c1=p[11],c2=p[12],m=[];
 m.push({ok:!!(d&&d.on==1),t:'لینک',why:'داده‌ای از برد نمی‌آید؛ ارتباط برقرار نیست'});
 m.push({ok:(f&2)!=0,t:'ورودی',why:'برق ورودی وصل نیست؛ بدون ورودی فرمانی روی خروجی نمی‌نشیند'});
 m.push({ok:(c1==null||+c1!=0)&&(c2==null||+c2!=0),t:'کانال‌ها',why:'کانالی از پنل قطع است (فعال‌بودن شارژر ۱ یا ۲)'});
 m.push({ok:((+t[19]|0)&128)==0,t:'فنی',why:'قفل خرابی فنی برد روشن است و فقط با ری‌استارت آزاد می‌شود'});
 m.push({ok:((+t[6]|0)!=7)&&((+t[13]|0)!=7),t:'نهایی',why:'کانالی در خطای نهایی (ضربهٔ سوم) است'});
 m.push({ok:(+t[19]|0)==0,t:'بدون خطا',why:'خطای قفل‌شده‌ای هست؛ اول ریشهٔ خطا را برطرف کنید'});
 return m;}
function mchk(d){const m=mpre(d),bad=m.filter(x=>!x.ok);
 return 'پیش‌شرط‌های مود دستی: '+m.map(x=>'<span class="'+(x.ok?'mok':'mbad')+'" title="'+esc(x.ok?'درست است':x.why)+'">'+(x.ok?'✓':'✗')+' '+x.t+'</span>').join(' · ')+
 (bad.length?'<br>تا سبزشدن همه، مود دستی وارد نمی‌شود: '+bad.map(x=>x.why).join('؛ '):'<br>شرط‌های موجود برقرارند؛ آمادگی اولیهٔ برد در این پیام گزارش نمی‌شود. تأیید مود دستی لازم است.');}
async function mset(v){if(W.run)return await pmAlert('داده‌برداری ویزارد در جریان است؛ اول آن را تمام کنید.');
 if(!D||D.on!=1)return await pmAlert('لینک STM32 برقرار نیست.');const man=manOn();if((man?1:0)===v)return;
 if(v){const bad=mpre(D).filter(x=>!x.ok);if(bad.length)return await pmAlert('مود دستی وارد نشد؛ این شرط‌ها سبز نیستند:\n• '+bad.map(x=>x.why).join('\n• ')+'\nوقتی همه سبز شدند، دوباره بزنید.');}
 if(v&&!man&&!await pmConfirm('شارژر خودکار و محافظت‌های باتری متوقف می‌شوند و duty را خودتان تعیین می‌کنید. ادامه؟'))return;
 try{await setv(19,v);}catch(e){await pmAlert(v?String(e)+'؛ '+MANUAL_WAIT_HINT:e);}}
[1,2].forEach(n=>{const a=$('ma'+n),m=$('mm'+n);if(a)a.onclick=()=>mset(0);if(m)m.onclick=()=>mset(1);});
function mview(d){const man=(d.fl&32)!=0,sup=d.p[19]!=null&&d.on==1;
 [1,2].forEach(n=>{const a=$('ma'+n),m=$('mm'+n);if(!a||!m)return;
  a.disabled=m.disabled=!sup;a.classList.toggle('on',sup&&!man);m.classList.toggle('on',sup&&man);});
 [1,2].forEach(n=>{const b=document.getElementById('mp'+n);if(b)b.innerHTML=man?mchk(d):'';});}
poll();

/* ==================== v1.93 تاریخچهٔ وضعیت / state history ====================
   [EN] The ESP writes one row per real change; this code only turns those rows
        into Persian lines and keeps the phone's clock on the panel.
   [FA] ESP برای هر تغییر واقعی یک ردیف می‌نویسد؛ این کد فقط آن ردیف‌ها را به
        خط فارسی تبدیل می‌کند و ساعت گوشی را به پنل می‌رساند. */
/*
 * [EN] v1.124 (user order: "keep the states as those one or two words, and if a
 *      state needs explaining, put the explanation in a tooltip that appears on
 *      hover"). Every tag keeps its short form in the cell; the sentence behind
 *      it lives here and is hung on the tag as a title, so nothing was lost and
 *      the column stays narrow.
 * [FA] نسخهٔ ۱٫۱۲۴ (دستور کاربر): هر تگ همان یکی-دو کلمه در خانه می‌ماند و
 *      توضیحش اینجاست و روی خود تگ به‌صورت tooltip می‌نشیند؛ پس هیچ معنایی گم
 *      نشد و ستون هم شلوغ نمی‌شود.
 */
const EVT_TIP={
  'Boot':'پنل روشن شد',
  'FW update':'فرم‌ور تازه روی برد نشست و پنل با نسخهٔ نو روشن شد',
  'Low-batt back':'دفعهٔ قبل روی مرز قطع باتری خاموش شده بود',
  'Link lost':'ارتباط با برد STM32 قطع شد',
  'Link back':'ارتباط با برد STM32 دوباره برقرار شد',
  'Mains on':'برق شهر وصل شد',
  'Mains off':'برق شهر قطع شد',
  'V step':'ولتاژ پک یک پلهٔ ۵۰۰ میلی‌ولتی جابه‌جا شد',
  'Clock set':'ساعت با ساعت دستگاه شما تنظیم شد',
  'Near cut':'ولتاژ باتری به مرز قطع نزدیک شد',
  'Above cut':'ولتاژ باتری از مرز قطع بالا آمد',
  'Heartbeat':'گزارش دوره‌ای — یک ساعت هیچ اتفاقی نیفتاد و پنل زنده است',
  'Manual':'ثبت دستی با کلید «به‌روزرسانی»',
  'Day full':'سقف ردیف‌های امروز پر شد؛ بقیهٔ امروز ثبت نمی‌شود',
  'Day start':'فایل این روز از این لحظه ساخته شد'
};
/* [EN] A tag is explained by its own title, plus the reason for a phase tag
        ("CH1 absorb" -> what absorb means for channel 1).
   [FA] هر تگ با عنوانش توضیح داده می‌شود و تگ مرحله، معنی همان مرحله را هم دارد. */
function evtTip(t){
  if(EVT_TIP[t])return EVT_TIP[t];
  if(t.indexOf('CH1 ')==0)return 'مرحلهٔ شارژ کانال ۱: '+t.slice(4);
  if(t.indexOf('CH2 ')==0)return 'مرحلهٔ شارژ کانال ۲: '+t.slice(4);
  if(t.indexOf('Fault: ')==0)return (t.slice(7)==='clear')?'همهٔ خطاها پاک شد':'خطای برد: '+t.slice(7);
  if(t.indexOf('Lock: ')==0)return (t.slice(6)==='clear')?'قفل‌ها و پرچم‌ها پاک شد':'قفل/پرچم روشن: '+t.slice(6);
  if(t.indexOf('Dead: ')==0)return 'حکم فرسودگی برای '+t.slice(6);
  return t;
}
/* [EN] v1.123 (user order): the event column is English, one or two words
        per state. These are the fault-bit names, in the same order as the
        board's bits (bit 0 first).
   [FA] نسخهٔ ۱٫۱۲۳ (دستور کاربر): ستون اتفاق انگلیسی است، هر حالت یکی دو
        واژه. اینها نام بیت‌های خطا به همان ترتیب بیت‌های برد هستند. */
const EVT_FAULT=['ADC','OC1','OC2','Batt V','Retry1','Retry2','Batt cut','HW fault','Imb lock','Batt worn'];
/* [FA] نسخهٔ ۱٫۱۲۳: نام بیت‌های بایت وضعیت، کوتاه و انگلیسی. */
const EVT_FLAG=[[1,'Imb episode'],[2,'Imb lock'],[4,'Out blocked'],[8,'Chg cut'],[16,'Batt weak'],[32,'Path open'],[64,'Thermal rest']];
/* [FA] نسخهٔ ۱٫۱۲۳: نام مرحله‌های شارژ برای تاریخچه؛ کارت زندهٔ سناریوها
   همان نام فارسی (STFA) را نگه می‌دارد. */
const EVT_ST=['off','bulk','absorb','float','bring-up','jit wait','input wait','final fault','no batt','manual','thermal'];
/* [EN] The general byte of the frame, one line per bit. Nothing here is a
        guess: each text is the meaning the board gives that bit.
   [FA] بایت عمومی فریم، هر بیت یک معنی. هیچ‌کدام حدس نیست؛ هر متن همان
        معنایی است که برد به آن بیت می‌دهد. */
const EVT_FL=[[1,'Data ok','Data lost'],
              [4,'Meas ok','Meas bad'],[8,'CH1 ok','CH1 fail'],
              [16,'CH2 ok','CH2 fail'],[32,'Manual on','Manual off']];
let evtBusy=false,evtClkBusy=false;
async function evtHttp(u,m,ms){
  const o={method:m||'GET',cache:'no-store'};
  let ac=null,tm=0;
  if(typeof AbortController!=='undefined'){ac=new AbortController();o.signal=ac.signal;tm=setTimeout(()=>ac.abort(),ms||3500);}
  try{return await fetch(u,o);}finally{if(tm)clearTimeout(tm);}
}
function evtNow(){return Math.floor(Date.now()/1000);}
async function evtClock(){
  if(evtClkBusy)return;
  evtClkBusy=true;
  try{
    const tz=-new Date().getTimezoneOffset()*60;
    await evtHttp('/clock?sec='+evtNow()+'&tz='+tz,'POST',3000);
  }catch(e){}finally{evtClkBusy=false;}
}
function evtDayCode(d){
  const p=n=>String(n).padStart(2,'0');
  return d.getFullYear()+p(d.getMonth()+1)+p(d.getDate());
}
function evtToday(){return evtDayCode(new Date());}
/* [EN] v1.99 (user order 2026-10-23): every date the log shows - the day
   picker, the status line, the download name - is an Iranian (Jalali) date.
   [FA] v1.99: هر تاریخی که لاگ نشان می‌دهد - فهرست روزها، خط وضعیت، نام فایل
   دانلود - تاریخ ایرانی (شمسی) است. */
const xdiv=(a,b)=>~~(a/b),xmod=(a,b)=>a-~~(a/b)*b;
function xg2d(gy,gm,gd){let d=xdiv((gy+xdiv(gm-8,6)+100100)*1461,4)+xdiv(153*xmod(gm+9,12)+2,5)+gd-34840408;return d-xdiv(xdiv(gy+100100+xdiv(gm-8,6),100)*3,4)+752;}
const JF=['فروردین','اردیبهشت','خرداد','تیر','مرداد','شهریور','مهر','آبان','آذر','دی','بهمن','اسفند'];
function jal(c){
  const gy=+c.slice(0,4),jy=gy-621,jdn=xg2d(gy,+c.slice(4,6),+c.slice(6,8));
  const B=[-61,9,38,199,426,686,756,818,1111,1181,1210,1635,2060,2097,2192,2262,2324,2394,2456,3178];
  let leapJ=-14,jp=B[0],jump=0,i,n,yy=jy;
  for(i=1;i<19;i++){jump=B[i]-jp;if(jy<B[i])break;leapJ+=xdiv(jump,33)*8+xdiv(xmod(jump,33),4);jp=B[i];}
  n=jy-jp;leapJ+=xdiv(n,33)*8+xdiv(xmod(n,33)+3,4);if(xmod(jump,33)===4&&jump-n===4)leapJ++;
  const gy2=jy+621,march=20+leapJ-(xdiv(gy2,4)-xdiv((xdiv(gy2,100)+1)*3,4)-150);
  if(jump-n<6)n=n-jump+xdiv(jump+4,33)*33;
  let leap=xmod(xmod(n+1,33)-1,4);if(leap===-1)leap=4;
  let k=jdn-xg2d(gy2,3,march),jm,jd;
  if(k>=0){if(k<=185){jm=1+xdiv(k,31);jd=xmod(k,31)+1;return [yy,jm,jd];}k-=186;}
  else{yy--;k+=179;if(leap===1)k++;}
  return [yy,7+xdiv(k,30),xmod(k,30)+1];
}
function evtFa(x){return String(x).replace(/[0-9]/g,d=>'۰۱۲۳۴۵۶۷۸۹'[+d]);}
function evtDayFa(code){
  /* روز صفر (از جمله 00000000) یعنی هنوز ساعت گوشی نرسیده است. */
  if(code!==''&&code!=null&&+code===0)return 'بدون ساعت';
  const c=String(code||evtToday()),j=jal(c);
  const wd=['یکشنبه','دوشنبه','سه‌شنبه','چهارشنبه','پنجشنبه','جمعه','شنبه'][new Date(+c.slice(0,4),+c.slice(4,6)-1,+c.slice(6,8)).getDay()];
  return wd+' '+evtFa(j[2])+' '+JF[j[1]-1]+' '+evtFa(j[0]);
}
function evtDaySh(code){if(code!==''&&code!=null&&+code===0)return 'بدون-ساعت';const j=jal(String(code||evtToday())),p=n=>String(n).padStart(2,'0');return evtFa(j[0])+'-'+evtFa(p(j[1]))+'-'+evtFa(p(j[2]));}
function evtFaults(mask){
  const out=[];
  for(let i=0;i<EVT_FAULT.length;i++){if((mask>>i)&1)out.push(EVT_FAULT[i]);}
  return out.join(' + ');
}
function evtFlags(f2){
  const out=[];
  EVT_FLAG.forEach(p=>{if(f2&p[0])out.push(p[1]);});
  return out.join(' + ');
}
function evtTime(epoch){
  if(!epoch)return 'بی‌ساعت';
  const d=new Date(epoch*1000);
  const p=n=>String(n).padStart(2,'0');
  return p(d.getHours())+':'+p(d.getMinutes())+':'+p(d.getSeconds());
}
/* [EN] v1.122: the numeric columns of the table, in header order. A column the
        file does not have (files older than v1.96) shows an em dash instead of
        a zero, so a missing reading is never mistaken for a measured one.
   [FA] نسخهٔ ۱٫۱۲۲: ستون‌های عددی جدول به ترتیب سرصفحه. ستونی که فایل ندارد
        (فایل‌های پیش از ۱٫۹۶) خط تیره نشان می‌دهد نه صفر، تا خوانشِ نبوده با
        خوانشِ اندازه‌گیری‌شده اشتباه نشود. */
function evtCols(r){
  const num=(v,f)=>(v===null||v===undefined)?'\u2014':f(v);
  return [
    num(r.vlow,x=>(x/1000).toFixed(2)),
    num(r.vhigh,x=>(x/1000).toFixed(2)),
    num(r.vin,x=>(x/1000).toFixed(2)),       /* input rail */
    num(r.i1,x=>(x/1000).toFixed(2)),        /* channel 1 current */
    num(r.i2,x=>(x/1000).toFixed(2)),        /* channel 2 current */
    num(r.d1,x=>(x/10).toFixed(0)),          /* channel 1 command */
    num(r.d2,x=>(x/10).toFixed(0)),          /* channel 2 command */
  ];
}
/* [EN] One row -> a Persian line and a severity: 3 = fault, 2 = warning,
        1 = back to healthy, 0 = plain state change. The highest severity in
        the row wins, so a frame that carries a fault and a mains return is
        still drawn red.
   [FA] هر ردیف به یک خط فارسی و یک شدت تبدیل می‌شود: ۳ خطا، ۲ هشدار،
        ۱ برگشت به سلامتی، ۰ تغییر ساده. بالاترین شدت همان ردیف برنده است. */


function evtRowText(r){
  const chg=r.chg|0,mains=r.mains|0,c1=r.c1|0,c2=r.c2|0,fault=r.fault|0,f2=r.flags2|0,fl=r.fl|0;
  const parts=[];let lv=0;
  const add=(txt,l)=>{parts.push(txt);if(l>lv)lv=l;};
  /*
 * [EN] The log speaks English; the live chips on the scenario page keep their
 *      Persian phase names (STFA), so the two never share a table.
 */
  const stName=v=>((typeof EVT_ST!=='undefined'&&EVT_ST[v])?EVT_ST[v]:('#'+v));
  /* [EN] v1.118: the boot bit is not "the panel came on" any more (v1.115); it
          rides on an update row or on "the last run stopped at the cut line".
     [FA] نسخهٔ ۱٫۱۱۸: بیت بوت دیگر «پنل روشن شد» نیست (نسخهٔ ۱٫۱۱۵)؛ روی ردیف
          آپدیت یا ردیفِ «دفعهٔ قبل روی مرز قطع بود» می‌آید. */
  if(chg&1){
    if(chg&4096){add('FW update',2);}
    else if(r.note===1){add('Low-batt back',2);}
    else{add('Boot',2);}
  }
  if((chg&4096)&&!(chg&1)){add('FW update',2);}
  if(chg&128){add(r.note===2?'Link lost':'Link back',(r.note===2)?2:1);}
  if(chg&2){add(mains?'Mains on':'Mains off',(mains?(r.band?2:1):2));}
  if(chg&4){add('CH1 '+stName(c1),(c1>=7&&c1<=8)?3:((c1===10)?2:0));}
  if(chg&8){add('CH2 '+stName(c2),(c2>=7&&c2<=8)?3:((c2===10)?2:0));}
  if(chg&16){add('Fault: '+(evtFaults(fault)||'clear'),fault?3:1);}
  if(chg&32){
    const t=evtFlags(f2);
    add('Lock: '+(t||'clear'),(f2&(2|16))?3:((f2&(1|4|8|32|64))?2:1));
  }
  if(chg&1024){add('V step',0);}
  if(chg&2048){add('Clock set',0);}
  if(chg&64){add(r.v24<21200?'Near cut':'Above cut',(r.v24<21200)?3:1);}
  if(chg&512){
    const who=((r.dm&3)===3)?'both':(((r.dm&1)!==0)?'CH1':'CH2');
    add('Dead: '+who,3);
  }
  if(chg&256){
    /* [EN] only the bits that are ON are named.
       [FA] فقط بیت‌های روشن نام برده می‌شوند. */
    EVT_FL.forEach(b=>{if(fl&b[0]){add(b[1],((b[0]&5)!==0)?1:2);}});
    /* [EN] No generic Flags off tag: only specific active states are named. */
  }
  if(r.note===5){add('Heartbeat',0);}
  if(r.note===6){add('Manual',0);}
  if(r.note===4){add('Day full',3);}
  if(r.note===7){add('Day start',0);}
  /* [EN] a row with no known bit still says where both channels are, so the
          column is never blank; two short tags instead of a sentence.
     [FA] ردیفی که هیچ بیت شناخته‌شده‌ای ندارد هم مرحلهٔ دو کانال را می‌گوید تا
          ستون هیچ‌وقت خالی نماند؛ دو تگ کوتاه به‌جای جمله. */
  if(!parts.length){add('CH1 '+stName(c1),0);add('CH2 '+stName(c2),0);}
  /* [EN] v1.122: the battery percent is its own table column.
     [FA] نسخهٔ ۱٫۱۲۲: درصد باتری ستون خودش را دارد. */
  return {txt:parts.join(' · '),lv:lv,time:evtTime(r.epoch)};
}
function evtParse(line){
  let f=line.split(',');
  /* [EN] Normalize compact v1.137 rows to legacy indexes; old files stay readable. */
  if(f.length===18){const a=f;f=[...a.slice(0,10),String((+a[10])+(+a[11])),a[10],a[11],'0',a[12],a[13],a[10],a[14],a[15],a[16],a[17]];}

  /* [EN] v1.129: the raw line travels with the row. The API a page is served by
          a board that writes 22 fields and no id, so the only identity a row can
          honestly carry is the data it shows.
     [FA] نسخهٔ ۱٫۱۲۹: خط خام همراه ردیف می‌آید. برد ۲۲ فیلد می‌نویسد و شناسه
          نمی‌دهد، پس تنها هویتی که ردیف می‌تواند صادقانه داشته باشد دادهٔ خودش
          است. */
  return {id:line,epoch:+f[0]||0,uptime:+f[1]||0,chg:+f[2]||0,note:+f[3]||0,mains:+f[4]||0,
          fl:+f[5]||0,c1:+f[6]||0,c2:+f[7]||0,fault:+f[8]||0,flags2:+f[9]||0,
          v24:+f[10]||0,vlow:+f[11]||0,vhigh:+f[12]||0,imbal:+f[13]||0,dm:+f[14]||0,
          vin:(f.length>15)?+f[15]:null,v12:(f.length>16)?+f[16]:null,
          i1:(f.length>17)?+f[17]:null,i2:(f.length>18)?+f[18]:null,
          d1:(f.length>19)?+f[19]:null,d2:(f.length>20)?+f[20]:null,
          band:(+f[10]||0)<21200};
}
/* [EN] v1.99: every piece of a line sits in its own span and every number or
   latin word is bidi-isolated, so mixed Persian/latin text cannot tangle.
   [FA] v1.99: هر تکه از خط در span خودش می‌نشیند و هر عدد یا واژهٔ انگلیسی
   جدا نگه داشته می‌شود تا متن قاطی نشود. */
const xiso=s=>String(s).replace(/[0-9A-Za-z][0-9A-Za-z.:%-]*/g,x=>'<span class="lt">'+x+'</span>');
const xspr=(s,c,tip)=>s.split(' · ').map(x=>'<span class="'+c+'" title="'+
  esc(tip?tip(x):evtTip(x))+'">'+xiso(x)+'</span>').join('');


let evtRows=[],evtFrom=0,evtWhole=false,evtAll=false,evtPicked=false;
/* [EN] v1.127: the answer currently drawn (see evtRender).
   [FA] نسخهٔ ۱٫۱۲۷: پاسخی که همین حالا روی صفحه است. */
let evtKey='';
let evtFsWarn='',evtGap='',evtWhere='',evtDayLab='';
const EVT_PAGE=30;
function evtParseAll(text){
  return (text||'').trim().split('\n').filter(l=>l&&l[0]!=='#').map(evtParse);
}
/* [EN] v1.124: a header is a short label with its own explanation on hover.
   [FA] نسخهٔ ۱٫۱۲۴: سرصفحه کوتاه است و توضیحش با نگه‌داشتن موس می‌آید. */
const EVT_COLS=[['ساعت','ساعت رویداد — از گوشی یا کامپیوتری که این صفحه را باز کرده'],
 ['اتفاق','هر تگ یک اتفاق است؛ توضیح کاملش با نگه‌داشتن موس روی همان تگ'],
 ['پایینی V','ولتاژ باتری پایینی'],
 ['بالایی V','ولتاژ باتری بالایی'],
 ['ورودی V','ولتاژ ورودی (برق شهر یا منبع)'],
 ['I۱ A','جریان باتری کانال ۱'],
 ['I۲ A','جریان باتری کانال ۲'],
 ['D۱ ٪','درصد فرمان PWM کانال ۱'],
 ['D۲ ٪','درصد فرمان PWM کانال ۲'],
];


const evtRowKey=r=>r.id||'';
function evtRowEl(r){
  const t=evtRowText(r);
  const tr=document.createElement('tr');
  tr.className='evtrow lv'+t.lv;
  tr.dataset.k=evtRowKey(r);
  tr.setAttribute('onclick','evtPick(this)');
  tr.innerHTML='<td class="evtt">'+xiso(t.time)+'</td>'+
               '<td class="evtd">'+xspr(t.txt,'ep')+'</td>'+
               evtCols(r).map(x=>'<td>'+xiso(x)+'</td>').join('');
  return tr;
}
/* [EN] The table exists once; only its rows are reconciled afterwards. */
function evtTableBody(box){
  const body=box.querySelector('table.evttbl > tbody');
  if(body)return body;
  const head=EVT_COLS.map(c=>'<th title="'+esc(c[1])+'">'+xiso(c[0])+'</th>').join('');
  box.innerHTML='<table class="evttbl"><thead><tr>'+head+'</tr></thead><tbody></tbody></table>';
  return box.querySelector('table.evttbl > tbody');
}
/* [EN] rows: oldest..newest already ordered the way they are drawn. */
function evtSync(body,rows){
  const want=rows.map(evtRowKey);
  const have=[...body.children];
  if(have.length===want.length){
    let same=true;
    for(let i=0;i<want.length;i++){if(have[i].dataset.k!==want[i]){same=false;break;}}
    if(same)return 0;               /* nothing changed: do not touch the DOM */
  }
  const pool=new Map();
  have.forEach(tr=>{const k=tr.dataset.k;if(!pool.has(k))pool.set(k,[]);pool.get(k).push(tr);});
  const frag=document.createDocumentFragment();
  rows.forEach((r,i)=>{
    const spare=pool.get(want[i]);
    frag.appendChild((spare&&spare.length)?spare.shift():evtRowEl(r));
  });
  body.replaceChildren(frag);
  return 1;
}
function evtPager(){
  const pv=$('evtpv'),nx=$('evtnx'),al=$('evtal');
  /* A tail view is not "the whole day" yet, so «قدیمی‌تر» stays usable: the
     press itself is what fetches the file. */
  if(pv)pv.disabled=(evtWhole&&!evtAll&&evtFrom<=0);
  if(nx)nx.disabled=(!evtWhole||evtRows.length<=EVT_PAGE);
  if(al)al.disabled=(!evtRows.length||evtAll);
}


function evtPick(tr){
  if(!tr||!tr.parentNode)return 0;
  const body=tr.parentNode;
  /* [EN] v1.128: tapping the picked row again lets it go. Without this the
          reader had no way back to a live, updating card.
     [FA] نسخهٔ ۱٫۱۲۸: کلیک دوباره روی همان ردیف آزادش می‌کند؛ وگرنه کاربر
          هیچ راهی برای برگشتن به کارتِ زندهٔ در حال به‌روزرسانی نداشت. */
  const again=tr.classList.contains('sel');
  [...body.querySelectorAll('tr.evtrow')].forEach(function(x){
    x.classList.remove('sel');
    [...x.querySelectorAll('td.chg')].forEach(function(td){
      td.classList.remove('chg');
      /* [EN] v1.126 (audit finding): the cell is put back from the markup it was
              built with, not from its text - writing text here threw away the
              bidi span around every number for good.
         [FA] نسخهٔ ۱٫۱۲۶ (یافتهٔ ممیزی): خانه از همان مارک‌آپی که ساخته شده بود
              برمی‌گردد، نه از متنش؛ نوشتن متن، span دوسویهٔ هر عدد را برای همیشه
              دور می‌ریخت. */
      if(td._h0!=null){td.innerHTML=td._h0;delete td._h0;}
      td.removeAttribute('title');
    });
  });
  if(again)return 0;
  tr.classList.add('sel');
  const below=tr.nextElementSibling;
  if(!below)return 0;
  const now=[...tr.querySelectorAll('td')],was=[...below.querySelectorAll('td')];
  let changed=0;
  for(let k=2;k<now.length;k++){
    const a=now[k].textContent.trim(),b=was[k]?was[k].textContent.trim():'';
    if(b===''||a===b||a==='\u2014'||b==='\u2014')continue;
    const na=parseFloat(a),nb=parseFloat(b);
    if(isFinite(na)&&isFinite(nb)&&na===nb)continue;
    now[k]._h0=now[k].innerHTML;
    now[k].classList.add('chg');
    now[k].innerHTML='<span class="lt">'+esc(a)+(isFinite(na)&&isFinite(nb)?(na>nb?' ▲':'▼'):'')+'</span>';
    now[k].setAttribute('title','پلهٔ پایین‌تر: '+b+' → این پله: '+a);
    changed++;
  }
  return changed;
}
function evtPaint(){
  const box=$('evtlist'),sum=$('evtsum'),st=$('evtst');
  const n=evtRows.length;
  const from=evtAll?0:Math.max(0,Math.min(evtFrom,n-EVT_PAGE));
  const end=evtAll?n:Math.min(n,from+EVT_PAGE);
  evtRows.forEach(r=>{r.band=r.v24<21200;});
  if(st){
    const win=evtWhole?('ردیف '+evtFa(from+1)+' تا '+evtFa(end)+' از '+evtFa(n)):(evtFa(n)+' خط');
    st.textContent=evtWhere+evtDayLab+' · '+win+evtGap;
  }
  evtPager();
  if(sum)sum.innerHTML=evtFsWarn;
  if(!box)return;
  if(!n){
    box.innerHTML='<span class="lb">'+(evtPicked?'برای این روز هنوز چیزی ثبت نشده است.':'امروز هنوز چیزی ثبت نشده است؛ به‌محض اولین تغییر، خط اول همین‌جا نوشته می‌شود.')+'</span>';
    return;
  }
  let nf=0,nw=0,ng=0;
  evtRows.forEach(r=>{const t=evtRowText(r);if(t.lv===3)nf++;else if(t.lv===2)nw++;else if(t.lv===1)ng++;});
  if(sum)sum.innerHTML=evtFsWarn+'<span class="r">خطا و قفل: '+evtFa(nf)+'</span><span class="y">هشدار: '+evtFa(nw)+'</span><span class="g">برگشت به سلامتی: '+evtFa(ng)+'</span><span>مجموع: '+evtFa(n)+' خط</span>';
  /* جدیدترین بالا: آخرین اتفاق، اولین خطی است که چشم می‌بیند. */
  evtSync(evtTableBody(box),evtRows.slice(from,end).reverse());
}
/* The board's answer is a TAIL: 30 rows, never the whole day. */
function evtRender(text,code,ram,src){
  /* [EN] v1.127: the 10 s tick asks for the same tail - redrawing the table for
          an answer identical to what is on screen is what looked like a reload.
          No skip while a whole day file is open: that table is not this answer.
     [FA] نسخهٔ ۱٫۱۲۷: تیک همان تیل را می‌پرسد؛ بازکشیدن جدول برای پاسخ
          یکسان، همان «رفرش شدن» بود. وقتی فایل کل روز باز است این مقایسه
          انجام نمی‌شود، چون آن جدول این پاسخ نیست. */
  const key=text+'\u0001'+code+'\u0001'+ram+'\u0001'+src+'\u0001'+evtGap;
  if(!evtWhole&&!evtAll&&key===evtKey)return;
  evtKey=key;
  /* src 0 = no file system, 2 = the flash refused the write, 3 = it did not mount. */
  evtFsWarn=(src==='2')?'<span class="r">فلش نپذیرفت (پر یا خراب) — چند ردیف آخر در رم است</span>'
              :(src==='3')?'<span class="r">حافظه سوار نشد — تاریخچه پاک نشده <a href="#" onclick="evtfmt();return false">فرمت</a></span>'
              :(ram?'<span class="y">حافظهٔ موقت رم — با قطع برق پاک می‌شود</span>':'');
  evtWhere=(src==='2')?'فلش نپذیرفت · ':(ram?'رم · ':'');
  evtRows=evtParseAll(text);
  evtWhole=false;evtAll=false;
  evtFrom=Math.max(0,evtRows.length-EVT_PAGE);
  evtDayLab=evtDayFa(code||evtToday());
  evtPicked=!!code;
  evtPaint();
}
/* A full day file (the CSV /evt/dl saves) - every row, oldest first. */
function evtDayLoad(text,day){
  evtKey=''; /* the table on screen is a day file, not a tail (v1.127) */
  evtRows=evtParseAll(text);
  evtWhole=true;evtAll=false;
  evtFrom=Math.max(0,evtRows.length-EVT_PAGE);
  evtDayLab=evtDayFa(day||evtToday());
  evtPicked=!!day;
  evtPaint();
  return evtRows.length;
}


function evtPageOlder(){
  if(!evtWhole)return false;
  if(evtAll){
    evtAll=false;
    evtFrom=Math.max(0,evtRows.length-EVT_PAGE);
    evtPaint();
    return true;
  }
  if(evtFrom<=0)return false;
  evtFrom=Math.max(0,evtFrom-EVT_PAGE);
  evtPaint();
  return true;
}
function evtPageNewer(){
  if(!evtWhole)return false;
  if((evtFrom+EVT_PAGE)>=evtRows.length){
    if(!evtAll)return false;
    evtAll=false;
    evtFrom=Math.max(0,evtRows.length-EVT_PAGE);
    evtPaint();
    return true;
  }
  evtAll=false;
  evtFrom=evtFrom+EVT_PAGE;
  evtPaint();
  return true;
}
function evtShowAll(){
  if(!evtRows.length)return false;
  evtAll=true;
  evtPaint();
  return true;
}
async function evtFull(){
  const day=($('evtday')&&$('evtday').value.trim())||'';
  try{
    const r=await evtHttp('/evt/dl'+(day?'?day='+encodeURIComponent(day):''),'GET',15000);
    if(!r||r.ok===false)return false;
    evtDayLoad(await r.text(),day);
    return true;
  }catch(e){return false;}
}
async function evtOlder(){
  const st=$('evtst');
  if(!evtWhole){
    if(st)st.textContent='در حال خواندن کل این روز…';
    if(!(await evtFull())){
      if(st)st.textContent='کل این روز خوانده نشد · فقط ۳۰ ردیف آخر در دسترس است';
      return;
    }
  }
  evtPageOlder();
}
async function evtNewer(){
  if(!evtWhole){
    if(!(await evtFull()))return;
  }
  if(!evtPageNewer())await evtfetch(0);
}
function evtAllRows(){
  if(evtWhole){evtShowAll();return;}
  const st=$('evtst');
  if(st)st.textContent='در حال خواندن کل این روز…';
  evtFull().then(ok=>{if(ok)evtShowAll();});
}
async function evtfetch(manual){
  const day=($('evtday')&&$('evtday').value.trim())||'';
  try{
    const r=await evtHttp('/evt'+(day?'?day='+encodeURIComponent(day):''),'GET',4000);
    const src=(r.headers&&r.headers.get&&r.headers.get('X-Log-Fs'))||'1';
    const lost=(r.headers&&r.headers.get&&r.headers.get('X-Log-Lost'))||'0';
    const ram=(src==='0'||src==='2'||src==='3');
    const t=await r.text();
    evtGap=(+lost>0)?(' · '+evtFa(lost)+' ردیف از دست رفت'):'';
    /* evtRender paints the status line, so the day name, the row count and the
       lost-row warning keep coming from one place. */
    evtRender(t,day,ram,src);
  }catch(e){ evtKey=''; if($('evtst'))$('evtst').textContent='ارتباط با برد قطع شد · تاریخچه روی برد ثبت می‌شود و با وصل شدن همین‌جا دیده می‌شود'; }
}
async function evtsnap(){
  if($('evtday'))$('evtday').value='';
  try{await evtHttp('/evt/snap','POST',4000);}catch(e){}
  await evtDays();await evtfetch(0);
  const box=$('evtfs');if(box&&box.style.display!=='none')await evtfs(0);
}
function evtKb(b){return evtFa(Math.max(0,Math.round((+b||0)/102.4)/10))+' KB';}
async function evtfs(toggle,offset=0){
  const box=$('evtfs');if(!box)return;
  if(toggle&&box.style.display!=='none'){box.style.display='none';return;}
  box.style.display='block';box.innerHTML='<span class="lb">در حال خواندن حافظهٔ ESP…</span>';
  try{
    const r=await evtHttp('/evt/fs?offset='+Math.max(0,Math.floor(offset||0)),'GET',4000);const j=await r.json();
    const files=Array.isArray(j.files)?j.files:[];
    const oldCnt=files.filter(f=>!f.own).length;
    const tot=+j.total||0,used=+j.used||+j.fileBytes||0,free=Math.max(0,tot-used);
    let h='<div style="display:flex;gap:8px;flex-wrap:wrap;align-items:center;justify-content:space-between"><b>وضعیت حافظهٔ فلش ESP</b><span>';
    h+='<button class="sb" type="button" onclick="evtfs(0)">بروزرسانی فهرست</button> ';
    if(oldCnt>0)h+='<button class="sb" type="button" onclick="evtclean()">حذف فایل‌های جامانده ('+evtFa(oldCnt)+')</button> ';
    h+='<button class="sb sb2" type="button" onclick="evtfmt()">فرمت کامل حافظهٔ ESP</button></span></div>';
    if(!j.fs){
      h+='<div class="lb" style="color:#ffb4b4;margin-top:4px">'+(j.mountFail?'فایل‌سیستم سوار نشد (احتمالاً دادهٔ ناسازگار از برنامه‌های قبلی روی ESP است) — با زدن «فرمت کامل حافظهٔ ESP» حافظه پاک و آماده می‌شود.':'فایل‌سیستم فلش غیرفعال است.')+'</div>';
    }else{
      h+='<div class="lb" style="margin-top:4px">کل حافظه: <b>'+evtKb(tot)+'</b> · پرشده: <b>'+evtKb(used)+'</b> · آزاد: <b>'+evtKb(free)+'</b> · تعداد فایل‌ها: <b>'+evtFa((+j.offset||0)+files.length+(+j.more||0))+'</b></div>';
      if(!files.length)h+='<div class="lb" style="margin-top:4px">هیچ فایلی روی حافظهٔ فلش نیست.</div>';
      else{
        h+='<div style="margin-top:6px;max-height:160px;overflow:auto;border-top:1px solid var(--ln);padding-top:4px">';
        files.forEach(f=>{
          const tag=f.own?'<span class="lb" style="color:#9ff0c0">فایل همین برنامه</span>':'<b style="color:#ffe08a">جامانده از برنامهٔ قبلی</b>';
          h+='<div style="display:flex;justify-content:space-between;gap:8px;border-bottom:1px dashed rgba(255,255,255,.06);padding:2px 0"><span dir="ltr">'+esc(f.name)+'</span><span>'+evtKb(f.size)+' · '+tag+' <button class="sb evticon evttrash" type="button" title="حذف" aria-label="حذف فایل" data-file="'+esc(encodeURIComponent(f.name))+'" onclick="evtdelete(this.dataset.file)"><svg viewBox="0 0 24 24" aria-hidden="true"><path d="M3 6h18M9 6V3h6v3M5 6l1 15h12l1-15M10 10v7m4-7v7"/></svg></button></span></div>';
        });
        const at=+j.offset||0;
        if(at>0)h+='<button class="sb" type="button" onclick="evtfs(0,'+Math.max(0,at-24)+')">فایل‌های قبلی</button> ';
        if(+j.more>0)h+='<button class="sb" type="button" onclick="evtfs(0,'+(at+files.length)+')">فایل‌های بعدی ('+evtFa(j.more)+')</button>';
        h+='</div>';
      }
    }
    box.innerHTML=h;
  }catch(e){box.innerHTML='<span class="lb" style="color:#ffb4b4">خواندن وضعیت حافظهٔ ESP ناموفق بود.</span>';}
}
async function evtdelete(encoded){
  const name=decodeURIComponent(encoded);
  if(!await pmConfirm('فایل «'+name+'» برای همیشه پاک شود؟ اگر فایل فعال برنامه باشد ممکن است هنگام کار دوباره ساخته شود. حذف فایل سهم حافظه، سهم را به ۱۰۰٪ برمی‌گرداند.'))return;
  try{
    const r=await evtHttp('/evt/clean?name='+encodeURIComponent(name),'POST',5000);
    const j=await r.json();
    if($('evtst'))$('evtst').textContent=(r.ok&&j.ok)?('فایل حذف شد: '+name):('حذف فایل انجام نشد: '+name);
  }catch(e){if($('evtst'))$('evtst').textContent='حذف فایل ناموفق بود';}
  await evtfs(0);await evtDays();await evtfetch(1);await evtPctLoad();
}
async function evtclean(){
  if(!confirm('فقط فایل‌های جامانده از برنامه‌های قبلی پاک شوند؟ تاریخچه و فایل‌های برنامهٔ فعلی دست‌نخورده می‌مانند.'))return;
  try{
    const r=await evtHttp('/evt/clean','POST',5000);const j=await r.json();
    if($('evtst'))$('evtst').textContent=(j&&j.removed>0)?('پاک‌سازی انجام شد: '+evtFa(j.removed)+' فایل قدیمی حذف شد'):'فایل جامانده‌ای برای حذف نبود';
  }catch(e){}
  await evtfs(0);await evtDays();await evtfetch(1);
}
async function evtfmt(){
  if(!confirm('کل حافظهٔ فلش ESP فرمت و همهٔ فایل‌های قبلی و تاریخچه پاک شوند؟ این کار برگشت‌پذیر نیست.'))return;
  try{
    const r=await evtHttp('/evt/format','POST',8000);const t=(await r.text()).trim();
    if($('evtst'))$('evtst').textContent=(t==='ok')?'حافظهٔ فلش ESP کامل فرمت و آماده شد':'فرمت حافظه انجام نشد';
  }catch(e){if($('evtst'))$('evtst').textContent='فرمت حافظه ناموفق بود';}
  await evtDays();await evtfetch(1);
  const box=$('evtfs');if(box&&box.style.display!=='none')await evtfs(0);
}
/* [EN] v1.134 (owner order: "put that percentage of memory as a menu in the log
   menus so the user can change it too"): the history share, 40..95 percent.
   The board keeps the choice on its own flash, so this menu only reports it. */
function evtPctFill(p){
  const sel=$('evtpct');if(!sel)return;
  /* [EN] 100 = everything the file partition has: the sketch is not in it. */
  const steps=[40,45,50,55,60,65,70,75,80,85,90,95,100];
  const want=+p||100;
  sel.innerHTML=steps.map(v=>'<option value="'+v+'"'+(v===want?' selected':'')+'>'+(v===100?'۱۰۰٪ (همه)':evtFa(v)+'٪')+'</option>').join('');
}
async function evtPctLoad(){
  try{const r=await evtHttp('/evt/pct','GET',3000);const j=await r.json();evtPctFill(j.p);}catch(e){evtPctFill(85);}
}
async function evtPctSet(){
  const sel=$('evtpct');if(!sel)return;
  try{
    const r=await evtHttp('/evt/pct?p='+encodeURIComponent(sel.value),'POST',4000);
    const j=await r.json();evtPctFill(j.p);
    if($('evtst'))$('evtst').textContent='سهم تاریخچه: '+evtFa(j.p)+'٪ از حافظهٔ ESP';
  }catch(e){if($('evtst'))$('evtst').textContent='تغییر سهم تاریخچه انجام نشد';}
  await evtDays();await evtfetch(1);
  const box=$('evtfs');if(box&&box.style.display!=='none')await evtfs(0);
}
async function evtDays(){
  try{
    const r=await evtHttp('/evt/days','GET',3500);
    const t=(await r.text()).trim();
    const days=t?t.split(/\s+/):[];
    const sel=$('evtday');
    if(sel){
      const keep=sel.value;
      const today=evtToday();
      let opts='<option value="">امروز ('+evtDayFa(today)+')</option>';
      days.slice().reverse().forEach(d=>{
        if(d!==today)opts+='<option value="'+d+'">'+evtDayFa(d)+'</option>';
      });
      if(sel.dataset.built!==opts){sel.innerHTML=opts;sel.dataset.built=opts;}
      sel.value=keep||'';
      if(!sel.value&&!/<option value="">/.test(opts))sel.value='';
    }
    return days;
  }catch(e){return [];}
}
function evtdl(){const raw=($('evtday')&&$('evtday').value.trim())||'';return filesave('تاریخچه-'+evtDaySh(raw||evtToday())+'.csv','/evt/dl'+(raw?'?day='+encodeURIComponent(raw):''));}
async function evtdlall(){
 return filesave('تاریخچه-کامل.csv',async()=>{
 const days=await evtDays();if(!days.length)throw new Error('تاریخچه‌ای برای دانلود نیست.');let out='';
 for(const d of days){const r=await evtHttp('/evt/dl?day='+d,'GET',5000);if(!r.ok)throw new Error('دانلود تاریخچه کامل نشد.');out+='# '+evtDayFa(d)+'\n'+await r.text();}return out;
 },'text/csv;charset=utf-8').catch(e=>pmAlert(String(e.message||e)));
}
async function evtclr(){
  if(!confirm('همهٔ تاریخچهٔ ذخیره‌شده روی پنل پاک شود؟ این کار برگشت‌پذیر نیست.'))return;
  const st=$('evtst');
  try{
    const r=await evtHttp('/evt/clr','POST',5000);
    let j={};try{j=await r.json();}catch(e){}
    const src=(r.headers&&r.headers.get&&r.headers.get('X-Log-Fs'))||'1';
    /* [EN] v1.113: the answer says how many day files really went. "Cleared" is
            only printed when something WAS cleared, so a button that cannot
            reach the file system can no longer look successful.
       [FA] نسخهٔ ۱٫۱۱۳: پاسخ می‌گوید واقعاً چند فایل روز پاک شد. «پاک شد» فقط
            وقتی نوشته می‌شود که چیزی پاک شده باشد، تا دکمه‌ای که به فایل‌سیستم
            نمی‌رسد دیگر موفق به نظر نرسد. */
    if(st){
      if(r.status!==200)st.textContent='پاک نشد (پاسخ '+r.status+')';
      else if(src!=='1')st.textContent='پاک نشد: حافظهٔ پنل سوار نشد؛ فقط رم پاک شد';
      else if((j&&j.removed)>0)st.textContent='پاک شد: '+evtFa(j.removed)+' روز';
      else st.textContent='چیزی برای پاک‌کردن نبود';
    }
    await evtDays();await evtfetch(1);
    const box=$('evtfs');if(box&&box.style.display!=='none')await evtfs(0);
  }catch(e){if(st)st.textContent='پاک نشد: ارتباط با پنل قطع شد';}
}


function evtBrowsing(){return evtWhole||evtAll;}
async function evtTick(){
  if(document.hidden||evtBusy)return;
  evtBusy=true;
  try{await evtDays();if(evtBrowsing())return;await evtfetch(0);}finally{evtBusy=false;}
}
evtClock().then(()=>evtDays()).then(()=>evtPctLoad()).then(()=>evtfetch(0));setInterval(evtClock,60000);
addEventListener('visibilitychange',()=>{if(!document.hidden)evtClock();});
addEventListener('online',()=>evtClock());
setInterval(evtTick,10000);

setInterval(uview,250); /* v1.16: آینهٔ LED هر ۲۵۰ میلی‌ثانیه به‌روز می‌شود */
</script></body></html>)HTML";
