#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
make_simple_preview.py - ساخت فایل مستقل سیمولاتور پنل ساده

چرا
     صفحهٔ پنل داخل `simple_panel.h` به‌صورت رشتهٔ PROGMEM است، پس تنها راه
     دیدنش فلش‌کردن ESP یا وصل‌شدن به وای‌فای برد بود. این اسکریپت فایل
     `simple_preview.html` را می‌سازد که مستقیم از روی دیسک باز می‌شود:
     بدون سرور، بدون برد، بدون شبکه.

     فایل «تولید» می‌شود و هرگز دستی ویرایش نمی‌شود: مارک‌آپ عیناً از
     `simple_panel.h` بیرون کشیده می‌شود، پس سیمولاتور نمی‌تواند از خود برنامهٔ
     ESP جدا بیفتد — هر تغییری در پنل، در اجرای بعدی این اسکریپت به سیمولاتور
     هم می‌آید. برنامهٔ فلش‌شده دست‌نخورده می‌ماند: هیچ‌چیز به `simple_panel.h`
     یا `simple_*.h` اضافه نمی‌شود.

کالیبره‌بودن با برنامهٔ ESP (بدون تایپ دوباره)
     - نقشهٔ ۳۱ فیلد قاب تله‌متری از جدول §۱۵ سند `ESP_AGENT_SPEC.md` خوانده
       می‌شود؛ سیمولاتور همان ترتیب و همان واحدها را می‌سازد.
     - ایندکس‌هایی که خود پنل می‌خواند (T_VIN، T_V24، T_VLOW، T_VHIGH،
       T_FAULT، T_STATE1، T_STATE2، T_IMB، T_DEAD) از `simple_panel.h` خوانده
       و با نقشهٔ سند مقابله می‌شود؛ هر اختلاف اجرا را با خطا می‌بندد تا
       سیمولاتورِ ناهم‌خوان ساخته نشود.
     - تعداد فیلد (۳۱) و اندازهٔ قاب (۱۲۸) از `simple_config.h`، نام و رمز
       وای‌فای پیش‌فرض هم از همان‌جا.
     - بیت‌های ماسک خطا و نام حالت‌های ۰..۹ شارژر از همان جدول سند می‌آید.
     - در صفحه، هر عدد مشتق با فرمول‌های خودِ پنل حساب می‌شود
       (`vToPctPack`, `vToPctHalf`, `stateText`) نه با نسخهٔ دوم.

چه چیزی مدل است (نه اندازه‌گیری)
     جریان، duty و شمارش‌های خام مدل کوچکی از برد هستند؛ پنل ساده هیچ‌کدام را
     نشان نمی‌دهد و فقط برای کامل‌بودن قاب ساخته می‌شوند. سرعت و ضریب‌ها با
     کامنت مشخص‌اند.

اجرا:  python3 ESP_USER/make_simple_preview.py
خروجی: ESP_USER/simple_preview.html
تقویم از همان charge_calendar.h نسخهٔ ESP خوانده و برای اجرای آفلاین جاسازی می‌شود.
"""
import json
import re
import sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
SRC = HERE / "simple_panel.h"
CFG = HERE / "simple_config.h"
SPEC = ROOT / "ESP_AGENT_SPEC.md"
BSP = ROOT / "Firmware" / "Bsp" / "Src" / "bsp_measurement.c"
OUT = HERE / "simple_preview.html"
PANEL_INDEX_MAP = {
    "T_VIN": "v_in_mv",
    "T_V24": "v_bat24_mv",
    "T_VLOW": "v_bat_low_mv",
    "T_VHIGH": "v_bat_high_mv",
    "T_FAULT": "fault_mask",
    "T_STATE1": "state1",
    "T_STATE2": "state2",
    "T_IMB": "imb_mv",
    "T_DEAD": "dead_mask",
}
MA_PER_COUNT = 24200.0 / 27573.0
UV_PER_COUNT = 8.774
BOOT_VOLTAGES = {"vin": 24000, "vpack": 25500, "vlow": 12500, "vhigh": 13000}
def die(message):
    """[FA] خطای بلند: سیمولاتور ناقص یا ناهم‌خوان ساخته نشود."""
    sys.exit("make_simple_preview: " + message)
def panel_html():
    """[FA] رشتهٔ خام HTML، عیناً و بدون دست‌کاری."""
    text = SRC.read_text(encoding="utf-8")
    start = text.index('R"rawliteral(') + len('R"rawliteral(')
    end = text.rindex(')rawliteral"')
    html = text[start:end]
    if "</html>" not in html:
        die("simple_panel.h does not look like a complete page")
    return html
def about_json():
    """Read the same editable raw literal that the ESP compiles."""
    text = (HERE / "about_content.h").read_text(encoding="utf-8")
    raw = text.split('R"about(', 1)[1].split(')about"', 1)[0]
    values = json.loads(raw)
    if not isinstance(values, dict) or any(not isinstance(value, str) for value in values.values()):
        die("about_content.h must contain a JSON object with string values")
    return raw
def panel_number_constants():
    """[FA] ثابت‌های عددی پنل که در خطوط `const NAME=12, NAME2=34` هستند.

    سیمولاتور همین‌ها را می‌خواند تا دو نسخهٔ عددی در پروژه ساخته نشود.
    """
    values = {}
    for line in SRC.read_text(encoding="utf-8").splitlines():
        if not line.startswith("const "):
            continue
        for match in re.finditer(r"([A-Z_][A-Z0-9_]*)\s*=\s*(\d+)", line):
            values.setdefault(match.group(1), int(match.group(2)))
    return values
def config_define(name):
    """[FA] یک #define عددی از simple_config.h."""
    match = re.search(r"#define\s+" + name + r"\s+(\d+)u?(?![0-9A-Za-z_])",
                      CFG.read_text(encoding="utf-8"))
    if not match:
        die("could not read %s from simple_config.h" % name)
    return int(match.group(1))
def config_string(name):
    """[FA] یک #define رشته‌ای از simple_config.h (مثل نام اکسس‌پوینت)."""
    match = re.search(r'#define\s+' + name + r'\s+"([^"]*)"',
                      CFG.read_text(encoding="utf-8"))
    if not match:
        die("could not read %s from simple_config.h" % name)
    return match.group(1)
def spec_section(number):
    """[FA] متن یک بخش شماره‌دار سند، از «## number» تا سرفصل بعدی."""
    text = SPEC.read_text(encoding="utf-8")
    start = text.index("\n## %d." % number)
    end = text.index("\n## ", start + 4)
    return text[start:end]
def spec_tlm_fields():
    """[FA] جدول §۱۵: (offset، نوع، نام) هر فیلد قاب تله‌متری.

    اگر فرم‌ور فیلدی را جابه‌جا کند، اینجا خودش می‌شکند؛ کسی با قاب
    به‌هم‌ریخته تست نمی‌کند.
    """
    rows = []
    for line in spec_section(15).splitlines():
        match = re.match(r"\|\s*(\d+)\s*\|\s*(u16|u8|u32)\s*\|\s*([a-z0-9_]+)\s*\|", line)
        if match:
            rows.append((int(match.group(1)), match.group(2), match.group(3)))
    if not rows:
        die("could not read the TLM_LIVE table from ESP_AGENT_SPEC.md section 15")
    return rows
def field_indexes(rows):
    """[FA] نام فیلد u32 -> ایندکس در آرایهٔ t[] پنل (offset 4 + 4*i)."""
    mapping = {}
    for offset, kind, name in rows:
        if kind != "u32":
            continue
        index = (offset - 4) // 4
        if (offset - 4) % 4 != 0:
            die("field %s is not 4-byte aligned" % name)
        if index in mapping.values():
            die("two fields share index %d" % index)
        mapping[name] = index
    return mapping
def spec_fault_bits():
    """[FA] بیت‌های ماسک خطا از ستون توضیح همان جدول."""
    match = re.search(r"\|\s*80\s*\|\s*u32\s*\|\s*fault_mask\s*\|\s*([^|]+)\|",
                      spec_section(15))
    if not match:
        die("could not read the fault_mask row from ESP_AGENT_SPEC.md")
    bits = []
    for part in match.group(1).split(","):
        found = re.match(r"b(\d)\s+(.+)$", part.strip())
        if found:
            bits.append({"bit": int(found.group(1)), "name": found.group(2).strip()})
    if not bits:
        die("fault_mask bits did not parse: " + match.group(1))
    return bits
def spec_charger_states():
    """[FA] نام حالت‌های شارژر از سطر «Charger states» همان سند."""
    match = re.search(r"Charger states:(.*?)\n\n", spec_section(15), re.S)
    if not match:
        die("could not read the charger states from ESP_AGENT_SPEC.md")
    text = match.group(1).replace("`", "").replace("\n", " ").strip()
    states = {}
    for part in text.split(","):
        found = re.match(r"(\d+)\s+([A-Za-z_]+)", part.strip())
        if found:
            states[int(found.group(1))] = found.group(2)
    if len(states) < 5:
        die("charger states did not parse: " + text)
    return states
def bsp_volt_scales():
    """[FA] میلی‌ولت بر هر شمارش ADC برای نت‌های ۲۴ و ۱۲ ولت و شمارش VREFINT.

    همان محاسبه‌ای که `bsp_measurement.c` انجام می‌دهد، تا شمارش خامِ
    شبیه‌سازی با ولتاژ شبیه‌سازی بخواند. این پوشه به فرم‌ور وابسته نمی‌شود:
    اگر تعریف‌ها نبود، با هشدار و شمارش صفر ادامه می‌دهیم.
    """
    if not BSP.exists():
        print("warning: %s not found - raw counts stay 0" % BSP.name)
        return None
    text = BSP.read_text(encoding="utf-8")
    def value(name):
        found = re.search(r"#define\s+" + name + r"\s+(\d+)u?(?![0-9A-Za-z_])", text)
        return int(found.group(1)) if found else None
    vref = value("BSP_MEASUREMENT_VREF_MV")
    full = value("BSP_MEASUREMENT_ADC_FULL_SCALE")
    bottom = value("BSP_MEASUREMENT_SENSE_SHUNT_OHMS")
    top24 = value("BSP_MEASUREMENT_SENSE_TOP_24V_OHMS")
    top12 = value("BSP_MEASUREMENT_DIV12_TOP_OHMS")
    if None in (vref, full, bottom, top24, top12):
        print("warning: BSP divider defines are incomplete - raw counts stay 0")
        return None
    lsb = vref / full
    return {
        "mv_per_count_24": lsb * (top24 + bottom) / bottom,
        "mv_per_count_12": lsb * (top12 + bottom) / bottom,
        "mv_per_count_adc": lsb,
        "vrefint_counts": round(1200 / vref * full),
        "vdda_mv": vref,
    }
def chart_ranges():
    """[FA] بازه‌های نمودار از simple_config.h: طول سری و گام زمانی هر نقطه."""
    return {
        "1d": {"len": config_define("SIMPLE_CHART_1D_SIZE"), "stepSec": 3600},
        "7d": {"len": config_define("SIMPLE_CHART_7D_SIZE"), "stepSec": 6 * 3600},
        "1m": {"len": config_define("SIMPLE_CHART_1M_SIZE"), "stepSec": 24 * 3600},
        "3m": {"len": config_define("SIMPLE_CHART_3M_SIZE"), "stepSec": 24 * 3600},
    }
SHIM = r"""<!-- SIM_PREVIEW_SHIM_BEGIN - سیمولاتور آفلاین، فایل تولیدشده، دستی ویرایش نشود -->
<style>
#pg3 .simbox{background:var(--cd);border:1px solid var(--ln);border-radius:var(--r);padding:12px}
#pg3 .simrow{display:flex;align-items:center;gap:10px;margin:8px 0;flex-wrap:wrap}
#pg3 .simrow>label{font-size:12px;color:var(--tx2);min-width:104px}
#pg3 input[type=range]{flex:1;min-width:140px}
#pg3 select{background:var(--in);color:var(--tx);border:1px solid var(--ln);border-radius:8px;padding:6px 8px;font-size:12px}
#pg3 .simval{font-size:12px;color:var(--tx);min-width:72px;text-align:left}
#pg3 .simhint{font-size:11px;color:var(--mu);line-height:1.9}
#pg3 .simout{font-size:12px;color:var(--tx2);line-height:2}
#pg3 .fbits{display:flex;flex-wrap:wrap;gap:8px}
#pg3 .fbits label{display:flex;align-items:center;gap:5px;font-size:11px;background:var(--in);border:1px solid var(--ln);border-radius:8px;padding:4px 8px;min-width:auto}
</style>
<script>
/* ==================== سیمولاتور آفلاین پنل ساده - تولیدشده ==================== */
(function () {
  'use strict';

  var IDX = __FIELD_INDEX__;        /* نام فیلد -> ایندکس t[]، از جدول سند */
  var TLM_N = __TLM_N__;            /* تعداد فیلدهای قاب، از simple_config.h */
  var FAULT_BITS = __FAULT_BITS__;  /* بیت‌های ماسک خطا، از سند */
  var STATES = __STATES__;          /* نام حالت‌های ۰..۹ شارژر، از سند */
  var RANGES = __RANGES__;          /* بازه‌های نمودار، از simple_config.h */
  var SCALES = __SCALES__;          /* میلی‌ولت بر شمارش ADC (یا null) */
  var PACK_DEFAULT_LIMIT = __PACK_DEFAULT_LIMIT__;
  var WIFI_SSID = __WIFI_SSID__;
  var WIFI_PASS = __WIFI_PASS__;
  var PANEL = __PANEL__;            /* ثابت‌های عددی خود پنل */
  var BOOT = __BOOT__;              /* نقطهٔ شروع اسلایدرها */
  var MA_PER_COUNT = __MA_PER_COUNT__;
  var UV_PER_COUNT = __UV_PER_COUNT__;

  /* ---------- حالت برد شبیه‌سازی‌شده: همه‌چیز دستی ---------- */
  var sim = {
    linkUp: true,
    vin: BOOT.vin, vpack: BOOT.vpack, vlow: BOOT.vlow, vhigh: BOOT.vhigh,
    state1: 1, state2: 0,
    fault: 0, deadMask: 0, ce: 0, vm: 0
  };
  /* پارامترهای خود برد شبیه‌سازی‌شده - همان‌هایی که چراغ سبز و درصد باتری
     از آن‌ها ساخته می‌شود (۷۴/۷۵ درصد فول/خالی، ۶۶/۶۷ چشمک سبز، ۸۰/۸۱/۸۲
     هیسترزیس و ...). در حالت زنده با /sim روی برد واقعی هم ست می‌شوند. */
  var board = {
    gPer: PANEL.GREEN_PERIOD, gOff: PANEL.GREEN_MIN_OFF,
    yPer: PANEL.YELLOW_PERIOD, yOn: PANEL.YELLOW_MIN_ON,
    vmin: PANEL.BAT_VMIN, vmax: PANEL.BAT_VMAX,
    hEnt: PANEL.FULL_ENTER, hExit: PANEL.FULL_EXIT,
    cHyst: PANEL.CHG_HYST, rHyst: PANEL.RUN_HYST,
    rZero: PANEL.ZERO_EXIT, rOne: PANEL.ONE_EXIT,
    cvmin: PANEL.CHG_VMIN, cvmax: PANEL.CHG_VMAX,
    imin: PANEL.INPUT_CONN_THR, imax: PANEL.INPUT_WINDOW_MAX,
    ihl: PANEL.INPUT_HYST_DEFAULT, ihh: PANEL.INPUT_HYST_DEFAULT,
    ovHyst: PANEL.OV_HYST_DEFAULT
  };
  var inputArmed = false;
  function boardParamsBody() {
    return ',"pvOk":1,"pv":[' + [board.gPer, board.gOff, board.yPer, board.yOn,
      board.vmin, board.vmax, board.hEnt, board.hExit, board.cHyst, board.rHyst,
      board.rZero, board.rOne, board.cvmin, board.cvmax,
      board.imin, board.imax, board.ihl, board.ihh, board.ovHyst].join(',') + ']';
  }
  function changedParamQuery() {
    var query = '';
    if (board.vmin !== PANEL.BAT_VMIN) { query += '&p74=' + board.vmin; }
    if (board.vmax !== PANEL.BAT_VMAX) { query += '&p75=' + board.vmax; }
    if (board.cvmin !== PANEL.CHG_VMIN) { query += '&p119=' + board.cvmin; }
    if (board.cvmax !== PANEL.CHG_VMAX) { query += '&p120=' + board.cvmax; }
    return query;
  }

  var counters = { t0: Date.now(), frames: 0, totalChargeSec: 13718, chargeCount: 42,
                   chargeCountCh1: 21, chargeCountCh2: 21, chargeSecCh1: 7031, chargeSecCh2: 6687,
                   resetCount: 3, boardTime: Math.floor(Date.now() / 1000) };
  var mock = { user: '', role: 0, theme: 0, ssid: WIFI_SSID, pass: WIFI_PASS,
               factoryToken: '', factoryPending: false, token: '', deletedFiles: [], historyClearedAt: 0, userPass: 'admin',   /* Fixed fixture credential, not writable through HTTP. */
               users: [{ name: 'admin', role: 1 }] };
  var mockActive = (location.protocol === 'file:');   /* فقط وقتی فایلی باز شده باشد */
  var originalFetch = window.fetch ? window.fetch.bind(window) : null;
  var controls = [];                /* کنترل‌هایی که خودشان را از sim رنگ می‌کنند */

  /* ==================== مدل کوچک برد ==================== */
  function countsFromMv(mv, mvPerCount) {
    if (!SCALES || !mvPerCount) { return 0; }
    return Math.max(0, Math.round(mv / mvPerCount));
  }
  /* duty و جریان مدل‌شده: برد واقعی حلقهٔ CC/CV دارد؛ اینجا فقط می‌خواهیم
     عددهای کنار حالت شارژر متناسب و زنده دیده شوند */
  function modelDutyPermille(state) {
    if (state === 1) { return 450; }   /* BULK */
    if (state === 2) { return 300; }   /* ABSORB */
    if (state === 3) { return 120; }   /* FLOAT */
    return 0;
  }
  function modelCurrentMa(state) { return Math.round(modelDutyPermille(state) * 1.6); }
  function inputPresent() {
    if (!sim.linkUp) { return false; }
    var cap = Math.max(0, Math.floor((board.imax - board.imin) / 4));
    var hl = Math.min(board.ihl, cap), hh = Math.min(board.ihh, cap);
    if (sim.vin < board.imin || sim.vin > board.imax) { inputArmed = false; }
    else if (!inputArmed) { inputArmed = sim.vin >= board.imin + hl && sim.vin <= board.imax - hh; }
    return inputArmed;
  }
  function uptimeSec() { return Math.floor((Date.now() - counters.t0) / 1000) + 86400; }

  function buildTelemetry() {
    var t = new Array(TLM_N);
    for (var i = 0; i < TLM_N; i++) { t[i] = 0; }
    var duty1 = modelDutyPermille(sim.state1), duty2 = modelDutyPermille(sim.state2);
    var ma1 = modelCurrentMa(sim.state1), ma2 = modelCurrentMa(sim.state2);
    var shunt1 = Math.round(ma1 * MA_PER_COUNT * UV_PER_COUNT);
    var shunt2 = Math.round(ma2 * MA_PER_COUNT * UV_PER_COUNT);
    var flags = 0x01 | 0x04;                       /* snapshot معتبر + اندازه‌گیری معتبر */
    if (inputPresent()) { flags |= 0x02; }         /* b1 = برق ورودی وصل */
    if (sim.state1 === 9) { flags |= 0x20; }       /* b5 = مود تست دستی */

    t[IDX.raw1_counts] = countsFromMv(shunt1 / 1000, SCALES && SCALES.mv_per_count_adc);
    t[IDX.shunt1_uv] = shunt1;
    t[IDX.ma1_unfiltered] = ma1;
    t[IDX.i1_filtered_ma] = ma1;
    t[IDX.iest1_ma] = ma1;
    t[IDX.duty1_permille] = duty1;
    t[IDX.state1] = sim.state1;
    t[IDX.raw2_counts] = countsFromMv(shunt2 / 1000, SCALES && SCALES.mv_per_count_adc);
    t[IDX.shunt2_uv] = shunt2;
    t[IDX.ma2_unfiltered] = ma2;
    t[IDX.i2_filtered_ma] = ma2;
    t[IDX.iest2_ma] = ma2;
    t[IDX.duty2_permille] = duty2;
    t[IDX.state2] = sim.state2;
    t[IDX.v_in_mv] = sim.linkUp ? sim.vin : 0;
    t[IDX.v_bat24_mv] = sim.linkUp ? sim.vpack : 0;
    t[IDX.v_bat12_mv] = sim.linkUp ? sim.vlow : 0;
    t[IDX.v_bat_low_mv] = sim.linkUp ? sim.vlow : 0;
    t[IDX.v_bat_high_mv] = sim.linkUp ? sim.vhigh : 0;
    t[IDX.fault_mask] = sim.linkUp ? sim.fault : 0;
    t[IDX.vin_raw_counts] = countsFromMv(sim.vin, SCALES && SCALES.mv_per_count_24);
    t[IDX.v24_raw_counts] = countsFromMv(sim.vpack, SCALES && SCALES.mv_per_count_24);
    t[IDX.v12_raw_counts] = countsFromMv(sim.vlow, SCALES && SCALES.mv_per_count_12);
    t[IDX.vrefint_counts] = SCALES ? SCALES.vrefint_counts : 0;
    t[IDX.vdda_mv] = SCALES ? SCALES.vdda_mv : 0;
    t[IDX.imb_mv] = Math.abs(sim.vhigh - sim.vlow);
    t[IDX.imb_events] = 2;
    t[IDX.imb_latched_cycles] = 0;
    t[IDX.dead_mask] = sim.deadMask;
    t[IDX.dead_charge1_s] = (sim.state1 === 1 || sim.state1 === 2) ? 240 : 0;
    t[IDX.dead_charge2_s] = (sim.state2 === 1 || sim.state2 === 2) ? 190 : 0;
    return { flags: flags, t: t };
  }

  /* Event-log model: voltage step is derived from the firmware configuration.
     Existing coalescing, minute cooldown and discharge-rise exception are unchanged. */
  var EVT_CHG_BOOT=1, EVT_CHG_MAINS=2, EVT_CHG_CHG1=4, EVT_CHG_CHG2=8,
      EVT_CHG_FAULT=16, EVT_CHG_FLAGS=32, EVT_CHG_BAND=64, EVT_CHG_LINK=128,
      EVT_CHG_MODE=256, EVT_CHG_DEAD=512, EVT_CHG_VSTEP=1024;
  var EVT_NOTE_NONE=0, EVT_NOTE_LOW_STOP=1, EVT_NOTE_LINK_LOST=2,
      EVT_NOTE_LINK_BACK=3, EVT_NOTE_HEARTBEAT=5, EVT_NOTE_MANUAL=6, EVT_NOTE_DAY_START=7;
  var EVT_MIN_MS=2000, EVT_VSTEP_MV=__LOG_VSTEP_MV__, EVT_VSTEP_MIN_MS=60000,
      EVT_LINK_TIMEOUT_MS=5000, EVT_HEARTBEAT_MS=3600000, EVT_MAX_ROWS=__LOG_MAX_ROWS__, EVT_MAX_DAYS=__LOG_MAX_DAYS__;
  var evtRows=[], evtPendingMask=0, evtPendingNote=0, evtLastRowMs=0, evtLastRowOk=false,
      evtLastStepMs=0, evtLastStepOk=false, evtHasPrev=false, evtPrev=null,
      evtPrevV24=0, evtLinkDown=false, evtLastFrameMs=0, evtSeen=false,
      evtSessionMs=Date.now(), evtBooted=false;
  try {
    var evtSaved = window.localStorage && localStorage.getItem('co_evt_rows_v2_18');
    if (evtSaved) { evtRows = JSON.parse(evtSaved) || []; if (evtRows.length) evtLastRowOk = true; }
  } catch (e) { evtRows = []; }
  function evtPersist() {
    try { if (window.localStorage) localStorage.setItem('co_evt_rows_v2_18', JSON.stringify(evtRows)); } catch (e) {}
  }
  function evtNowSec() { return Math.floor(Date.now() / 1000); }
  function evtDayCode(sec) {
    var d = new Date((sec || evtNowSec()) * 1000);
    return d.getFullYear() * 10000 + (d.getMonth() + 1) * 100 + d.getDate();
  }
  function evtWrite(mask, note, flags, fl2, t) {
    var today=evtDayCode(evtNowSec());
    var cutoff=new Date();cutoff.setHours(0,0,0,0);cutoff.setDate(cutoff.getDate()-EVT_MAX_DAYS+1);
    evtRows=evtRows.filter(function(r){return r[0]>=cutoff.getTime()/1000;});
    var dayRows=evtRows.filter(function(r){return evtDayCode(r[0])===today;});
    if (!dayRows.length && note!==EVT_NOTE_DAY_START) evtWrite(0,EVT_NOTE_DAY_START,flags,fl2,t);
    var count=dayRows.filter(function(r){return r[3]!==EVT_NOTE_DAY_START;}).length;
    if (note!==EVT_NOTE_DAY_START && count>=EVT_MAX_ROWS) return;
    if (note!==4 && count===EVT_MAX_ROWS-1) note=4;
    var row = [evtNowSec(), Math.floor((Date.now() - counters.t0) / 1000), mask, note,
               (flags & 0x02) ? 1 : 0, flags & 0x3D,
               t[IDX.state1], t[IDX.state2], t[IDX.fault_mask], fl2,
               t[IDX.v_bat_low_mv], t[IDX.v_bat_high_mv], t[IDX.dead_mask],
               t[IDX.v_in_mv],
               t[IDX.i1_filtered_ma], t[IDX.i2_filtered_ma],
               t[IDX.duty1_permille], t[IDX.duty2_permille]];
    evtRows.push(row);
    if (note===EVT_NOTE_DAY_START) { evtPersist(); return; }
    evtLastRowMs = Date.now(); evtLastRowOk = true;
    if (mask & EVT_CHG_VSTEP) { evtLastStepMs = Date.now(); evtLastStepOk = true; }
    evtPrevV24 = t[IDX.v_bat24_mv];
    evtPendingMask = 0; evtPendingNote = EVT_NOTE_NONE;
    evtPersist();
    if (count===EVT_MAX_ROWS-2 && note!==4) evtWrite(0,4,flags,fl2,t);
  }
  function evtFlush() {
    if (!evtPendingMask && evtPendingNote === EVT_NOTE_NONE) { return; }
    if (!evtLastRowOk || (Date.now() - evtLastRowMs) >= EVT_MIN_MS) {
      evtWrite(evtPendingMask, evtPendingNote, evtLastFlags, evtLastFl2, evtLastT);
    }
  }
  function evtQueue(mask, note) {
    evtPendingMask |= mask;
    if (note !== EVT_NOTE_NONE) { evtPendingNote = note; }
    evtFlush();
  }
  var evtLastFlags = 0, evtLastFl2 = 0, evtLastT = null;
  function evtFrame(linkUp, flags, fl2, t) {
    evtLastFlags = flags; evtLastFl2 = fl2; evtLastT = t;
    if (!evtRows.some(function(r){return evtDayCode(r[0])===evtDayCode(evtNowSec());}))
      evtWrite(0,EVT_NOTE_DAY_START,flags,fl2,t);
    if (!evtBooted) {
      evtBooted = true;
      evtWrite(EVT_CHG_BOOT, EVT_NOTE_NONE, flags, fl2, t);
    }
    if (linkUp) {
      evtLastFrameMs = Date.now(); evtSeen = true;
      if (evtLinkDown) {
        evtLinkDown = false;
        evtQueue(EVT_CHG_LINK, EVT_NOTE_LINK_BACK);
      }
      var mains = (flags & 0x02) ? 1 : 0;
      var chg1 = t[IDX.state1], chg2 = t[IDX.state2];
      var fault = t[IDX.fault_mask], dead = t[IDX.dead_mask];
      var fl = flags & 0x3D;
      var band = (evtPrev && evtPrev.band) ? (t[IDX.v_bat24_mv] > 21400 ? 0 : 1)
                                           : (t[IDX.v_bat24_mv] < 21200 ? 1 : 0);
      if (!evtHasPrev) {
        evtHasPrev = true;
        evtPrev = { mains: mains, chg1: chg1, chg2: chg2, fl2: fl2, fault: fault, band: band, fl: fl, dead: dead };
        evtPrevV24 = t[IDX.v_bat24_mv];
        return;
      }
      var mask = 0;
      if (mains !== evtPrev.mains) mask |= EVT_CHG_MAINS;
      if (chg1 !== evtPrev.chg1) mask |= EVT_CHG_CHG1;
      if (chg2 !== evtPrev.chg2) mask |= EVT_CHG_CHG2;
      if (fault !== evtPrev.fault) mask |= EVT_CHG_FAULT;
      if (fl2 !== evtPrev.fl2) mask |= EVT_CHG_FLAGS;
      if (band !== evtPrev.band) mask |= EVT_CHG_BAND;
      if (fl !== evtPrev.fl) mask |= EVT_CHG_MODE;
      if (dead !== evtPrev.dead) mask |= EVT_CHG_DEAD;
      if (Math.abs(t[IDX.v_bat24_mv] - evtPrevV24) >= EVT_VSTEP_MV) {
        /* v1.109 mirror: while the mains are OFF every RISE is its own row */
        var riseInDischarge = (!mains) && (t[IDX.v_bat24_mv] > evtPrevV24);
        if (mask || riseInDischarge || !evtLastStepOk || (Date.now() - evtLastStepMs) >= EVT_VSTEP_MIN_MS) mask |= EVT_CHG_VSTEP;
      }
      if (mask) { evtQueue(mask, EVT_NOTE_NONE); }
      else { evtFlush(); }
      evtPrev = { mains: mains, chg1: chg1, chg2: chg2, fl2: fl2, fault: fault, band: band, fl: fl, dead: dead };
      return;
    }
    if (!evtLinkDown && evtLastRowOk &&
        (Date.now() - (evtSeen ? evtLastFrameMs : evtSessionMs)) > EVT_LINK_TIMEOUT_MS) {
      evtLinkDown = true;
      evtQueue(EVT_CHG_LINK, EVT_NOTE_LINK_LOST);
    }
    evtFlush();
  }
  if (window.setInterval) {
    setInterval(function () {
      if (evtLastRowOk && (Date.now() - evtLastRowMs) >= EVT_HEARTBEAT_MS) {
        evtQueue(0, EVT_NOTE_HEARTBEAT);
      }
    }, 60000);
  }
  function evtCsvText(rows) {
    var head = '# epoch,uptime_s,change_bits,note,mains,fl,chg1,chg2,fault_mask,flags2,vlow_mv,vhigh_mv,dead_mask,vin_mv,i1_ma,i2_ma,duty1_permille,duty2_permille';
    var lines = rows.map(function (r) { return r.join(','); });
    return [head].concat(lines).join('\n');
  }
  function evtDaysList() {
    var days = [];
    for (var i = 0; i < evtRows.length; i++) {
      var d = String(evtDayCode(evtRows[i][0]));
      if (days.indexOf(d) < 0) { days.push(d); }
    }
    days.sort();
    return days;
  }

  function telemetryJson() {
    var built = buildTelemetry();
    counters.frames++;
    evtFrame(sim.linkUp, built.flags, 0, built.t);
    var body = '{"on":' + (sim.linkUp ? 1 : 0) + ',"ti":' + (sim.linkUp ? 100 : 0) + ',"age":' + (sim.linkUp ? 40 : 9999) +
      ',"seq":' + (counters.frames % 65536) + ',"fl":' + built.flags + ',"fl2":0' +
      ',"n":' + counters.frames + ',"ce":' + sim.ce + ',"vm":' + sim.vm +
      ',"inputPresent":' + (inputPresent() ? 1 : 0) +
      ',"user":"' + mock.user + '","role":' + mock.role + ',"theme":' + mock.theme +
      ',"boardTime":' + counters.boardTime + ',"bt":' + counters.boardTime +
      ',"timeOk":1,"recovery":0,"t":[';
    for (var i = 0; i < TLM_N; i++) { body += (i ? ',' : '') + built.t[i]; }
    return body + ']' + boardParamsBody() + '}';
  }

  function chartJson(range) {
    var conf = RANGES[range] || RANGES['1d'];
    var now = counters.boardTime;
    var pct = [], vin = [], vpack = [], time = [];
    for (var i = 0; i < conf.len; i++) {
      if (mock.historyClearedAt && now - (conf.len - 1 - i) * conf.stepSec < mock.historyClearedAt) continue;
      var phase = (i / conf.len) * Math.PI * 2;
      var wobble = Math.round(Math.sin(phase) * 4);
      pct.push(Math.max(0, Math.min(100,
        Math.round((sim.vpack - board.vmin) * 100 / (board.vmax - board.vmin)) - 6 + wobble)));
      vin.push(sim.vin ? (sim.vin - (i % 3) * 120) : 0);
      vpack.push(sim.vpack - (i % 4) * 90);
      time.push(now - (conf.len - 1 - i) * conf.stepSec);
    }
    return JSON.stringify({ range: range, count: time.length, pct: pct, vin: vin, vpack: vpack, time: time });
  }

  var workBase=null,workRevision=0,packOrigin=null;
  function initPackOrigin(){
    if(sim.linkUp&&!packOrigin)packOrigin={upper:counters.chargeCountCh1,lower:counters.chargeCountCh2};
  }
  function diagJson() {
    initPackOrigin();
    var now = counters.boardTime;
    var workCharge=counters.totalChargeSec+uptimeSec()-86400,workUptime=uptimeSec();
    if(sim.linkUp&&!workBase){workBase={charge:workCharge,uptime:workUptime};workRevision++;}
    return JSON.stringify({
      valid: sim.linkUp ? 1 : 0,
      workPeriod:{valid:sim.linkUp&&workBase?1:0,charge:workBase?workCharge-workBase.charge:0,uptime:workBase?workUptime-workBase.uptime:0,revision:workRevision,reason:sim.linkUp?0:1,packValid:sim.linkUp&&packOrigin?1:0,upper:packOrigin?counters.chargeCountCh1-packOrigin.upper:0,lower:packOrigin?counters.chargeCountCh2-packOrigin.lower:0},
      totalChargeSec: counters.totalChargeSec + uptimeSec() - 86400,
      chargeCount: counters.chargeCount, chargeCountCh1: counters.chargeCountCh1,
      chargeCountCh2: counters.chargeCountCh2, chargeSecCh1: counters.chargeSecCh1,
      chargeSecCh2: counters.chargeSecCh2, uptimeSec: uptimeSec(),
      resetCount: counters.resetCount, boardTime: now, errCount: mock.historyClearedAt?0:2, powerCount: mock.historyClearedAt?0:2,
      errors: mock.historyClearedAt?[]:[
        { ts: now - 7200, fault: 128, vin: 0, vpack: 25900, vlow: 12900, vhigh: 13000, s1: 1, s2: 0 },
        { ts: now - 86400, fault: 64, vin: 24100, vpack: 25200, vlow: 12400, vhigh: 12100, s1: 8, s2: 8 }
      ],
      power: mock.historyClearedAt?[]:[{ off: now - 3600, on: now - 3000, dur: 600 },
              { off: now - 172800, on: now - 171000, dur: 1800 }],
      chargeHistory: mock.historyClearedAt?[]:[{ ts: now - 5400, start: now - 5400 - 3120, ch: 1, dur: 3120 }, { ts: now - 12600, start: now - 12600 - 2400, ch: 2, dur: 2400, status: 'partial' }, { ts: now, start: now - 1200, ch: 2, dur: 1200, status: 'charging' }]
    });
  }

  /* ==================== مسیرهای شبیه‌سازی‌شده (فقط حالت آفلاین) ==================== */
  /* جواب JSON: در مرورگر شیء Response است؛ اگر نبود (محیط تست)، همان قرارداد
     را با یک شیء ساده می‌دهیم تا سیمولاتور بی‌نیاز از Fetch API هم اجرا شود */
  function jsonResponse(text, code) {
    var status = code || 200;
    if (typeof Response === 'function') {
      return new Response(text, { status: status,
        headers: { 'Content-Type': 'application/json', 'Cache-Control': 'no-store' } });
    }
    return { ok: status < 400, status: status,
             json: function () { return Promise.resolve(JSON.parse(text)); },
             text: function () { return Promise.resolve(text); } };
  }
  function bodyJson(options) {
    var body = (options && options.body) || '';
    try { return JSON.parse(body || '{}'); } catch (e) {
      var out = {};
      new URLSearchParams(body).forEach(function (value, key) { out[key] = value; });
      return out;
    }
  }
  function query(url, name) {
    var found = new RegExp('[?&]' + name + '=([^&]*)').exec(url);
    return found ? decodeURIComponent(found[1]) : '';
  }
  function routeName(url) {
    var found = /^\/([a-z/]+)/.exec(url.replace(location.origin || '', ''));
    return found ? found[1] : '';
  }

  var packReview={limit:PACK_DEFAULT_LIMIT,upper:0,lower:0,at:0,revision:0};
  function mockFetch(url, options) {
    var path = routeName(url);
    var method = ((options && options.method) || 'GET').toUpperCase();

    if(path==='factory/status'||path==='factory/restart'){
      if(method!==(path==='factory/status'?'GET':'POST'))return jsonResponse('{"ok":0}',405);
      if(!mock.factoryPending||!options||!options.headers||options.headers['X-Admin-Token']!==mock.factoryToken)return jsonResponse('{"ok":0,"e":"owner"}',403);
      if(path==='factory/status')return jsonResponse('{"ok":1,"erased":1,"waitAck":1}',200);
      if(bodyJson(options).confirm!=='RESTART_ESP')return jsonResponse('{"ok":0,"e":"confirm"}',400);
      mock.factoryPending=false;mock.factoryToken='';
      return jsonResponse('{"ok":1,"restart":1}',200);
    }
    if(mock.factoryPending)return jsonResponse('{"ok":0,"e":"factory_wait"}',503);
    if(path==='work/reset'){
      if(method!=='POST')return jsonResponse('{"ok":0}',405);
      if(mock.role!==1)return jsonResponse('{"ok":0,"e":"admin"}',403);
      var workEdit=bodyJson(options);
      if(workEdit.confirm!=='START_WORK_PERIOD')return jsonResponse('{"ok":0,"e":"confirm"}',400);
      if(String(workEdit.revision)!==String(workRevision))return jsonResponse('{"ok":0,"e":"revision"}',409);
      if(!sim.linkUp)return jsonResponse('{"ok":0,"e":"data"}',409);
      workBase={charge:counters.totalChargeSec+uptimeSec()-86400,uptime:uptimeSec()};workRevision++;
      return jsonResponse('{"ok":1}',200);
    }
    if (path === 'pack') {
      initPackOrigin();
      var origin=packReview.at?packReview:packOrigin||{upper:0,lower:0};
      var up=counters.chargeCountCh1-origin.upper,down=counters.chargeCountCh2-origin.lower;
      var valid=sim.linkUp&&up>=0&&down>=0,count=valid?Math.max(up,down):0;
      var progress=packReview.limit?Math.min(1000,Math.floor(count*1000/packReview.limit)):0;
      return jsonResponse(JSON.stringify({valid:valid?1:0,state:!sim.linkUp?0:!valid?1:!packReview.limit?2:progress>=1000?5:progress>=800?4:3,count:count,progress:progress,replaced:packReview.at?1:0}));
    }
    if(path==='pack/settings'||path==='pack/replace'){
      if(mock.role!==1)return jsonResponse('{"ok":0,"e":"admin"}',403);
      var edit=bodyJson(options);
      if(method==='POST'){
        if(String(edit.revision)!==String(packReview.revision))return jsonResponse('{"ok":0,"e":"revision"}',409);
        if(path==='pack/replace'){
          if(edit.confirm!=='REPLACE_PACK')return jsonResponse('{"ok":0,"e":"confirm"}',400);
          if(!sim.linkUp)return jsonResponse('{"ok":0,"e":"data"}',409);
          packReview.upper=counters.chargeCountCh1;packReview.lower=counters.chargeCountCh2;packReview.at=counters.boardTime;packReview.revision++;
        }else{
          if(!/^\d+$/.test(String(edit.limit))||Number(edit.limit)>100000)return jsonResponse('{"ok":0,"e":"limit"}',400);
          if(packReview.limit!==Number(edit.limit)){packReview.limit=Number(edit.limit);packReview.revision++;}
        }
      }
      return jsonResponse(JSON.stringify({ok:1,invalid:0,limit:packReview.limit,at:packReview.at,revision:packReview.revision}));
    }
    if (path === 'about') return jsonResponse(__ABOUT__);
    if (path === 't') { return jsonResponse(telemetryJson()); }
    if (path === 'charts') { return jsonResponse(chartJson(query(url, 'range') || '1d')); }
    if (path === 'diag') { return jsonResponse(diagJson()); }
    if (path === 'evt') {
      var evDay = query(url, 'day');
      var evDays = evtDaysList();
      var evChosen = evDay || (evDays.length ? evDays[evDays.length - 1] : '');
      var evRows = evtRows.filter(function (r) { return String(evtDayCode(r[0])) === evChosen; });
      return jsonResponse(evtCsvText(evRows.slice(-30)), 200);
    }
    if (path === 'evt/days') { return jsonResponse(evtDaysList().join(' '), 200); }
    if (path === 'evt/dl') {
      var dlDay = query(url, 'day');
      var dlRows = evtRows.filter(function (r) { return String(evtDayCode(r[0])) === dlDay; });
      return jsonResponse(evtCsvText(dlRows), 200);
    }
    if (path === 'evt/clr') {
      if (mock.role !== 1) { return jsonResponse('{"ok":0,"e":"admin"}', 403); }
      var rmDays = evtDaysList().length;
      evtRows = []; evtHasPrev = false; evtLastRowOk = false; evtBooted = false;
      evtPersist();
      return jsonResponse('{"ok":1,"removed":' + rmDays + '}', 200);
    }
    if (path === 'evt/fs') {
      var daysNow = evtDaysList();
      var fsFiles = daysNow.map(function (d) { return { name: '/evt-' + d + '.csv', size: 1024 }; });
      if(mock.deletedFiles.indexOf('/users.json')<0)fsFiles.push({ name: '/users.json', size: 164 });
      if(mock.deletedFiles.indexOf('/wifi.json')<0)fsFiles.push({ name: '/wifi.json', size: 128 });
      var usedSum = fsFiles.reduce(function (s, x) { return s + x.size; }, 0);
      if(mock.role!==1)fsFiles=fsFiles.filter(function(f){return /^\/evt-/.test(f.name);});
      var offset=+(query(url,'offset')||0),count=fsFiles.length,page=fsFiles.slice(offset,offset+32),next=offset+page.length;
      return jsonResponse(JSON.stringify({ fs: 1, mountFail: 0, total: 2097152, used: usedSum, files: page, fileBytes: usedSum, more: Math.max(0,count-next),count:count,next:next<count?next:-1 }), 200);
    }
    if (path === 'evt/file') {
      if(method!=='POST')return jsonResponse('{"ok":0}',405);
      if(mock.role!==1)return jsonResponse('{"ok":0,"e":"admin"}',403);
      if(['/pack_review.txt','/pack_review.txt.tmp'].includes(bodyJson(options).name))return jsonResponse('{"ok":0,"e":"protected"}',409);
      var name=bodyJson(options).name||'',match=/^\/evt-(\d{8})\.csv$/.exec(name);
      if(!/^\/[^/\\\x00-\x1f]+$/.test(name)||name==='/.'||name==='/..')return jsonResponse('{"ok":0,"e":"path"}',400);
      var exists=match?evtDaysList().indexOf(match[1])>=0:(['/users.json','/wifi.json'].indexOf(name)>=0&&mock.deletedFiles.indexOf(name)<0);
      if(!exists)return jsonResponse('{"ok":0,"e":"missing"}',404);
      if(match){evtRows=evtRows.filter(function(r){return String(evtDayCode(r[0]))!==match[1];});evtPersist();}
      else mock.deletedFiles.push(name);
      return jsonResponse('{"ok":1}',200);
    }
    if (path === 'evt/clean') {
      if (mock.role !== 1) { return jsonResponse('{"ok":0,"e":"admin"}', 403); }
      return jsonResponse('{"ok":1,"removed":0,"freed":0}', 200);
    }
    if (path === 'factory/reset') {
      if(method!=='POST')return jsonResponse('{"ok":0}',405);
      if(mock.role!==1)return jsonResponse('{"ok":0,"e":"admin"}',403);
      if(bodyJson(options).confirm!=='ERASE_ESP')return jsonResponse('{"ok":0,"e":"confirm"}',400);
      mock.factoryToken=mock.token;mock.factoryPending=true;
      workBase=null;workRevision=0;packOrigin=null;
      packReview={limit:PACK_DEFAULT_LIMIT,upper:0,lower:0,at:0,revision:0};
      mock.deletedFiles=[];mock.historyClearedAt=counters.boardTime+1;
      evtRows=[];evtHasPrev=false;evtLastRowOk=false;evtBooted=false;evtPersist();
      mock.user='';mock.role=0;mock.token='';mock.userPass='admin';mock.users=[{name:'admin',role:1}];
      mock.ssid=WIFI_SSID;mock.pass=WIFI_PASS;mock.theme=0;
      return jsonResponse('{"ok":1,"erased":1,"waitAck":1}',200);
    }
    if (path === 'evt/format') {
      if (mock.role !== 1) { return jsonResponse('admin', 403); }
      mock.deletedFiles=[];mock.historyClearedAt=counters.boardTime+1;
      evtRows = []; evtHasPrev = false; evtLastRowOk = false; evtBooted = false;
      evtPersist();
      return jsonResponse('ok', 200);
    }
    if (path === 'evt/snap') {
      if (!evtLastT) {
        var snapBuilt = buildTelemetry();
        evtLastFlags = snapBuilt.flags; evtLastT = snapBuilt.t;
      }
      var snapMask = evtPendingMask;
      evtLastRowMs = 0; evtLastRowOk = false;
      evtLastStepMs = 0; evtLastStepOk = false;
      evtSessionMs = Date.now();
      evtPendingMask = 0; evtPendingNote = EVT_NOTE_NONE;
      evtWrite(snapMask, EVT_NOTE_MANUAL, evtLastFlags, evtLastFl2, evtLastT);
      return jsonResponse('{"ok":1}', 200);
    }
    if (path === 'theme') { return jsonResponse('{"theme":' + mock.theme + '}'); }
    if (path === 'settheme') {
      mock.theme = (parseInt(query(url, 'theme') || '0', 10) === 1) ? 1 : 0;   /* فقط تیره/روشن */
      return jsonResponse('{"ok":1}');
    }
    if (path === 'login') {
      var credentials = bodyJson(options);
      var user = credentials.user !== undefined ? credentials.user : query(url, 'user');
      var pass = credentials.pass !== undefined ? credentials.pass : query(url, 'pass');
      var expected = user === 'admin' ? (mock.userPass || 'admin') : null;
      if (expected !== null && pass === expected) {
        var newRole = (user === 'admin') ? 1 : 0;
        /* نشست یکتا: هم‌سطح یا پایین‌تر رد؛ فقط دسترسی بالاتر جایگزین می‌شود */
        if (mock.user && newRole <= mock.role && (!mock.token || !options || !options.headers || options.headers['X-Admin-Token'] !== mock.token)) {
          return jsonResponse('{"ok":0,"e":"busy","msg":"یک ورود فعال هست؛ فقط دسترسی بالاتر می‌تواند جای آن را بگیرد"}', 409);
        }
        mock.user = user; mock.role = newRole;mock.token=mock.token||'f'.repeat(64);
        return jsonResponse('{"ok":1,"user":"' + user + '","role":' + mock.role + ',"token":"'+mock.token+'"}');
      }
      return jsonResponse('{"ok":0,"e":"wrong"}', 401);
    }
    if (path === 'logout') { mock.user = ''; mock.role = 0; mock.token = ''; return jsonResponse('{"ok":1}'); }
    if (path === 'setpass') { return jsonResponse('{"ok":0,"e":"unknown"}', 404); }
    if (path === 'users') {
      if (mock.role !== 1) { return jsonResponse('{"ok":0,"e":"admin"}', 403); }
      if (method === 'POST') {
        var edit = bodyJson(options);
        if (edit.action === 'del') {
          mock.users = mock.users.filter(function (item) { return item.name !== edit.user; });
        } else {
          mock.users.push({ name: edit.user, role: parseInt(edit.role, 10) || 0 });
        }
        return jsonResponse('{"ok":1}');
      }
      return jsonResponse(JSON.stringify({ users: mock.users }));
    }
    if (path === 'adduser' || path === 'deluser') {
      if (mock.role !== 1) { return jsonResponse('{"ok":0,"e":"admin"}', 403); }
      var payload = bodyJson(options);
      if (path === 'adduser') {
        mock.users.push({ name: payload.user, role: parseInt(payload.role, 10) || 0 });
      } else {
        mock.users = mock.users.filter(function (item) { return item.name !== payload.user; });
      }
      return jsonResponse('{"ok":1}');
    }
    if (path === 'wifi') {
      if (mock.role !== 1) { return jsonResponse('{"ok":0,"e":"admin"}', 403); }
      if (method === 'POST') {
        var settings = bodyJson(options);
        if (settings.ssid) { mock.ssid = settings.ssid; }
        if (settings.pass) { mock.pass = settings.pass; }
        return jsonResponse('{"ok":1,"reboot":1}');
      }
      return jsonResponse('{"ssid":"' + mock.ssid + '","pass":"' + mock.pass + '"}');
    }
    if (path === 'setwifi') {
      var wifi = bodyJson(options);
      mock.ssid = wifi.ssid || mock.ssid; mock.pass = wifi.pass || mock.pass;
      return jsonResponse('{"ok":1,"reboot":1}');
    }
    if (path === 'clock') {
      var clock = bodyJson(options), secText = query(url,'sec');
      if (secText === null || secText === '') secText = clock.sec;
      var hasSec = secText !== undefined && secText !== null;
      var tzText = query(url,'tz');
      if (tzText === null || tzText === '') tzText = clock.tz;
      if (!hasSec && mock.role !== 1) return jsonResponse('{"ok":0,"e":"admin"}',403);
      var sec = Number(secText), tz = tzText === undefined || tzText === null ? 0 : Number(tzText);
      if ((hasSec && (!/^[0-9]+$/.test(String(secText)) || sec < 1600000000 || sec > 2147483647)) ||
          !Number.isInteger(tz) || tz < -50400 || tz > 50400) return jsonResponse('{"ok":0,"e":"time"}',400);
      if (hasSec) counters.boardTime = sec;
      return jsonResponse(JSON.stringify({ok:hasSec?1:0,sec:counters.boardTime}));
    }
    if (path === 'latch/reset') {
      if (mock.role !== 1) return jsonResponse('{"ok":0,"e":"admin"}',403);
      var resetN=bodyJson(options).n;
      if (resetN!=='5' && resetN!=='6' && resetN!=='8')
        return jsonResponse('{"ok":0,"e":"reset","allowed":[5,6,8]}',400);
      return jsonResponse(JSON.stringify({ok:1,n:Number(resetN)}));
    }
    if (path === 'time') {
      if (mock.role !== 1) { return jsonResponse('{"ok":0,"e":"admin"}', 403); }
      counters.boardTime = parseInt(query(url, 'ts') || '0', 10) || counters.boardTime;
      return jsonResponse('{"ok":1}');
    }
    if (path === 'clear') { return jsonResponse('{"ok":1}'); }
    if (path === 'sim') {
      /* [FA] در حالت آفلاین هم همان پارامترهای /sim برد شبیه‌سازی‌شده اعمال
         می‌شود تا تب سیمولاتور بیرون از سرور زنده هم اثر داشته باشد */
      var num = function (name) {
        var raw = query(url, name);
        return raw === '' ? null : parseInt(raw, 10);
      };
      var setNumber = function (name, field) { var v = num(name); if (v !== null && !isNaN(v)) { sim[field] = v; } };
      setNumber('vin', 'vin'); setNumber('vpack', 'vpack');
      setNumber('vlow', 'vlow'); setNumber('vhigh', 'vhigh');
      setNumber('s1', 'state1'); setNumber('s2', 'state2');
      setNumber('fault', 'fault'); setNumber('dead', 'deadMask');
      var linkFlag = num('link'); if (linkFlag !== null) { sim.linkUp = (linkFlag === 1); }
      var param = num('p74'); if (param !== null) { board.vmin = param; }
      param = num('p75'); if (param !== null) { board.vmax = param; }
      param = num('p119'); if (param !== null) { board.cvmin = param; }
      param = num('p120'); if (param !== null) { board.cvmax = param; }
      param = num('p66'); if (param !== null) { board.gPer = param; }
      param = num('p67'); if (param !== null) { board.gOff = param; }
      return jsonResponse('{"ok":1}');
    }
    return jsonResponse('{"ok":0,"e":"sim"}', 404);
  }

  /* HTTP previews always use the real server, including after an error. */
  var noMock = (window.__CO_NO_MOCK__ === true);
  window.fetch = function (url, options) {
    if (mockActive && !noMock) return Promise.resolve(mockFetch(String(url), options));
    if (!originalFetch) return Promise.reject(new Error('Network fetch unavailable'));
    return originalFetch(url, options);
  };

  /* دانلود تاریخچه در حالت آفلاین: اگر سرور واقعی فایل را داد همان؛ وگرنه
     از ردیف‌های ذخیره‌شده در حافظهٔ مرورگر. دانلود یک‌جا و پاک‌سازی هم همین‌طور. */
  function evtDownloadFromRows(name, text) {
    var blob = new Blob([text], { type: 'text/csv;charset=utf-8' });
    var a = document.createElement('a');
    a.href = URL.createObjectURL(blob);
    a.download = name;
    a.click();
    URL.revokeObjectURL(a.href);
  }
  var evtOriginalDl = window.evtDl, evtOriginalDlAll = window.evtDlAll, evtOriginalClear = window.evtClear;
  if (evtOriginalDl) {
    window.evtDl = function () {
      var day = '';
      var sel = document.getElementById('evtDay');
      if (sel && sel.value) { day = sel.value; }
      fetch('/evt/dl?day=' + encodeURIComponent(day), { cache: 'no-store' }).then(function (r) {
        if (!r.ok) { throw new Error('missing'); }
        return r.text();
      }).then(function (text) {
        evtDownloadFromRows('history-' + (day || 'today') + '.csv', text);
      }).catch(function () {
        var rows = evtRows.filter(function (x) { return !day || String(evtDayCode(x[0])) === day; });
        if (rows.length) { evtDownloadFromRows('history-' + (day || 'today') + '.csv', evtCsvText(rows)); }
        else if (evtOriginalDl) { evtOriginalDl(); }
      });
    };
  }
  if (evtOriginalDlAll) {
    window.evtDlAll = function () {
      if (evtRows.length) { evtDownloadFromRows('history-all.csv', evtCsvText(evtRows)); return; }
      evtOriginalDlAll();
    };
  }
  if (evtOriginalClear) {
    window.evtClear = function () {
      evtRows = []; evtHasPrev = false; evtLastRowOk = false; evtBooted = false; evtPersist();
      if (evtOriginalClear) { evtOriginalClear(); }
    };
  }

  /* ==================== تب چهارم: کنترل دستی برد ==================== */
  function el(tag, attrs, text) {
    var node = document.createElement(tag);
    for (var key in attrs) { if (Object.prototype.hasOwnProperty.call(attrs, key)) { node.setAttribute(key, attrs[key]); } }
    if (text !== undefined) { node.textContent = text; }
    return node;
  }

  function slider(parent, title, key, max) {
    var row = el('div', { 'class': 'simrow' });
    row.appendChild(el('label', {}, title));
    var input = el('input', { type: 'range', min: 0, max: max, step: 100, value: sim[key] });
    var readout = el('span', { 'class': 'simval' });
    function paint() {
      input.value = sim[key];
      readout.textContent = (sim[key] / 1000).toFixed(2) + ' V';
    }
    input.addEventListener('input', function () {
      sim[key] = Number(input.value);
      readout.textContent = (sim[key] / 1000).toFixed(2) + ' V';
      applySim(); simRefresh();
    });
    controls.push(paint); paint();
    row.appendChild(input); row.appendChild(readout);
    parent.appendChild(row);
  }

  function paramSlider(parent, title, id, min, max) {
    var row = el('div', { 'class': 'simrow' });
    row.appendChild(el('label', {}, title));
    var input = el('input', { type: 'range', min: min, max: max, step: 100, value: board[id] });
    var readout = el('span', { 'class': 'simval' });
    function paint() {
      input.value = board[id];
      readout.textContent = board[id] + ' mV';
    }
    input.addEventListener('input', function () {
      board[id] = Number(input.value);
      readout.textContent = board[id] + ' mV';
      applySim(); simRefresh();
    });
    controls.push(paint); paint();
    row.appendChild(input); row.appendChild(readout);
    parent.appendChild(row);
  }

  function buildSimTab() {
    var tab2 = document.getElementById('tab2');
    var pg2 = document.getElementById('pg2');
    if (!tab2 || !pg2 || document.getElementById('pg3')) { return; }

    var tab3 = el('button', { id: 'tab3', onclick: 'showTab(3)' }, 'سیمولاتور');
    tab2.parentNode.insertBefore(tab3, tab2.nextSibling);
    var page = el('div', { id: 'pg3', 'class': 'pgx' });

    var intro = el('div', { 'class': 'simbox' });
    intro.appendChild(el('div', { 'class': 'simhint' },
      'سیمولاتور آفلاین: برد STM32 همین‌جا دستی کنترل می‌شود و هیچ داده‌ای به برد واقعی نمی‌رود. ' +
      'هر عدد با فرمول‌های خود همین صفحه حساب می‌شود. ورود: admin / admin ' +
      '(برای دیدن نقش ساده: viewer / viewer) - وای‌فای پیش‌فرض: ' + WIFI_SSID));
    page.appendChild(intro);

    var voltageBox = el('div', { 'class': 'simbox' });
    voltageBox.appendChild(el('div', { 'class': 'simhint' }, 'ولتاژها (دستی)'));
    slider(voltageBox, 'ورودی ۲۴ ولت', 'vin', 30000);
    slider(voltageBox, 'پک باتری', 'vpack', 32000);
    slider(voltageBox, 'نیم‌باتری پایین', 'vlow', 16000);
    slider(voltageBox, 'نیم‌باتری بالا', 'vhigh', 16000);
    page.appendChild(voltageBox);

    /* پارامترهای خود برد: همان عددهایی که درصد فول/خالی و چشمک سبز از آن‌ها
       ساخته می‌شود؛ پنل در هر قاب /t همین‌ها را می‌خواند */
    var paramBox = el('div', { 'class': 'simbox' });
    paramBox.appendChild(el('div', { 'class': 'simhint' },
      'پارامترهای خود برد (درصد فول/خالی باتری - همان‌هایی که چراغ سبز با آن‌ها چشمک می‌زند)'));
    paramSlider(paramBox, '۰٪ دشارژ (پارامتر ۷۴)', 'vmin', 15000, 25000);
    paramSlider(paramBox, '۱۰۰٪ دشارژ (پارامتر ۷۵)', 'vmax', 25000, 32000);
    paramSlider(paramBox, '۰٪ شارژ (پارامتر ۱۱۹)', 'cvmin', 15000, 25000);
    paramSlider(paramBox, '۱۰۰٪ شارژ (پارامتر ۱۲۰)', 'cvmax', 25000, 32000);
    page.appendChild(paramBox);

    var stateBox = el('div', { 'class': 'simbox' });
    stateBox.appendChild(el('div', { 'class': 'simhint' }, 'حالت شارژر (همان ۰..۹ برد)'));
    [['state1', 'کانال ۱ (بالا)'], ['state2', 'کانال ۲ (پایین)']].forEach(function (pair) {
      var row = el('div', { 'class': 'simrow' });
      row.appendChild(el('label', {}, pair[1]));
      var select = el('select', {});
      Object.keys(STATES).forEach(function (value) {
        select.appendChild(el('option', { value: value }, value + ' - ' + STATES[value]));
      });
      select.addEventListener('change', function () {
        sim[pair[0]] = parseInt(select.value, 10); applySim(); simRefresh();
      });
      controls.push(function () { select.value = String(sim[pair[0]]); });
      row.appendChild(select);
      stateBox.appendChild(row);
    });
    page.appendChild(stateBox);

    var faultBox = el('div', { 'class': 'simbox' });
    faultBox.appendChild(el('div', { 'class': 'simhint' }, 'ماسک خطا (بیت‌های برد)'));
    var bitRow = el('div', { 'class': 'fbits' });
    FAULT_BITS.forEach(function (bit) {
      var box = el('label', {});
      var input = el('input', { type: 'checkbox', value: bit.bit });
      input.addEventListener('change', function () {
        if (input.checked) { sim.fault |= (1 << bit.bit); } else { sim.fault &= ~(1 << bit.bit); }
        applySim(); simRefresh();
      });
      controls.push(function () { input.checked = (sim.fault & (1 << bit.bit)) !== 0; });
      box.appendChild(input);
      box.appendChild(el('span', {}, 'b' + bit.bit + ' ' + bit.name));
      bitRow.appendChild(box);
    });
    faultBox.appendChild(bitRow);
    page.appendChild(faultBox);

    var linkBox = el('div', { 'class': 'simbox' });
    linkBox.appendChild(el('div', { 'class': 'simhint' }, 'لینک UART و سناریوهای آماده'));
    var linkRow = el('div', { 'class': 'simrow' });
    var linkInput = el('input', { type: 'checkbox' });
    linkInput.addEventListener('change', function () {
      sim.linkUp = linkInput.checked; applySim(); simRefresh();
    });
    controls.push(function () { linkInput.checked = sim.linkUp; });
    linkRow.appendChild(linkInput);
    linkRow.appendChild(el('span', {}, 'لینک وصل است'));
    linkBox.appendChild(linkRow);

    var scenarioRow = el('div', { 'class': 'simrow' });
    [['برق شهر ۲۴ ولت', function () { sim.vin = 24000; }],
     ['قطع برق شهر', function () { sim.vin = 0; }],
     ['شارژ کامل', function () { sim.vpack = 28500; sim.vlow = 14200; sim.vhigh = 14300; sim.state1 = 3; sim.state2 = 3; }],
     ['خطای فنی', function () { sim.fault |= (1 << 7); }],
     ['باتری قطع', function () { sim.fault |= (1 << 6); }],
     ['ریست سیمولاتور', function () {
        sim.vin = BOOT.vin; sim.vpack = BOOT.vpack; sim.vlow = BOOT.vlow; sim.vhigh = BOOT.vhigh;
        sim.state1 = 1; sim.state2 = 0; sim.fault = 0; sim.deadMask = 0; sim.linkUp = true;
        board.vmin = PANEL.BAT_VMIN; board.vmax = PANEL.BAT_VMAX;
        board.cvmin = PANEL.CHG_VMIN; board.cvmax = PANEL.CHG_VMAX;
        board.imin = PANEL.INPUT_CONN_THR; board.imax = PANEL.INPUT_WINDOW_MAX;
        board.ihl = PANEL.INPUT_HYST_DEFAULT; board.ihh = PANEL.INPUT_HYST_DEFAULT;
        board.ovHyst = PANEL.OV_HYST_DEFAULT; inputArmed = false;
     }]
    ].forEach(function (scenario) {
      var button = el('button', { 'class': 'btn sec' }, scenario[0]);
      button.addEventListener('click', function () { scenario[1](); applySim(); simRefresh(); });
      scenarioRow.appendChild(button);
    });
    linkBox.appendChild(scenarioRow);
    page.appendChild(linkBox);

    var outBox = el('div', { 'class': 'simbox' });
    outBox.appendChild(el('div', { 'class': 'simhint' }, 'خوانش مشتق (با فرمول خود پنل)'));
    outBox.appendChild(el('div', { 'class': 'simout', id: 'simOut' }));
    page.appendChild(outBox);

    pg2.parentNode.insertBefore(page, pg2.nextSibling);

    var originalShowTab = window.showTab;
    window.showTab = function (index) {
      var page3 = document.getElementById('pg3');
      var tab3Button = document.getElementById('tab3');
      if (index === 3) {
        for (var i = 0; i < 3; i++) {
          var otherPage = document.getElementById('pg' + i);
          var otherTab = document.getElementById('tab' + i);
          if (otherPage) { otherPage.classList.remove('a'); }
          if (otherTab) { otherTab.classList.remove('a'); }
        }
        if (page3) { page3.classList.add('a'); }
        if (tab3Button) { tab3Button.classList.add('a'); }
        simRefresh();
        return;
      }
      if (page3) { page3.classList.remove('a'); }
      if (tab3Button) { tab3Button.classList.remove('a'); }
      originalShowTab(index);
    };
    simRefresh();
  }

  /* ==================== اعمال روی برد شبیه‌ساز ==================== */
  function applySim() {
    var params = 'vin=' + sim.vin + '&vpack=' + sim.vpack + '&vlow=' + sim.vlow +
      '&vhigh=' + sim.vhigh + '&s1=' + sim.state1 + '&s2=' + sim.state2 +
      '&fault=' + sim.fault + '&link=' + (sim.linkUp ? 1 : 0) + '&dead=' + sim.deadMask +
      changedParamQuery();
    window.fetch('/sim?' + params, { method: 'POST' }).catch(function () {});
  }

  function simRefresh() {
    for (var i = 0; i < controls.length; i++) { controls[i](); }
    var out = document.getElementById('simOut');
    if (out) {
      out.innerHTML =
        'ورودی: ' + (sim.vin / 1000).toFixed(2) + ' V (' +
          (inputPresent() ? 'وصل' : 'قطع') + ')' +
        ' | پک: ' + (sim.vpack / 1000).toFixed(2) + ' V = ' + vToPctPack(sim.vpack) + '٪' +
        '<br>نیم‌باتری پایین: ' + vToPctHalf(sim.vlow) + '٪ | بالا: ' + vToPctHalf(sim.vhigh) +
          '٪ | عدم تعادل: ' + Math.abs(sim.vhigh - sim.vlow) + ' mV' +
        '<br>کانال ۱: ' + stateText(sim.state1) + ' | کانال ۲: ' + stateText(sim.state2) +
        ' | خطا: ' + sim.fault + ' | لینک: ' + (sim.linkUp ? 'وصل' : 'قطع');
    }
    if (typeof poll === 'function') { poll(); }
  }

  if (document.readyState === 'loading') {
    document.addEventListener('DOMContentLoaded', buildSimTab);
  } else {
    buildSimTab();
  }
})();
</script>
"""
PLACEHOLDERS = ("__ABOUT__", "__FIELD_INDEX__", "__TLM_N__", "__FAULT_BITS__", "__STATES__", "__RANGES__",
                "__SCALES__", "__PACK_DEFAULT_LIMIT__", "__WIFI_SSID__", "__WIFI_PASS__", "__PANEL__", "__BOOT__",
                "__MA_PER_COUNT__", "__UV_PER_COUNT__", "__LOG_VSTEP_MV__", "__LOG_MAX_ROWS__", "__LOG_MAX_DAYS__")
def build_shim(field_map, tlm_n, bits, states, ranges, scales, panel, boot):
    """[FA] جای‌گذاری مقادیر مشتق‌شده در قالب JS سیمولاتور."""
    shim = SHIM
    for token, value in (
            ("__FIELD_INDEX__", json.dumps(field_map, ensure_ascii=False)),
            ("__TLM_N__", str(tlm_n)),
            ("__LOG_VSTEP_MV__", str(config_define("SIMPLE_LOG_VSTEP_MV"))),
            ("__LOG_MAX_ROWS__", str(config_define("SIMPLE_LOG_MAX_ROWS_PER_DAY"))),
            ("__LOG_MAX_DAYS__", str(config_define("SIMPLE_LOG_MAX_DAYS"))),
            ("__FAULT_BITS__", json.dumps(bits, ensure_ascii=False)),
            ("__STATES__", json.dumps(states, ensure_ascii=False)),
            ("__RANGES__", json.dumps(ranges, ensure_ascii=False)),
            ("__SCALES__", json.dumps(scales, ensure_ascii=False) if scales else "null"),
            ("__PACK_DEFAULT_LIMIT__", str(config_define("SIMPLE_PACK_DEFAULT_LIMIT"))),
            ("__WIFI_SSID__", json.dumps(config_string("SIMPLE_WIFI_AP_SSID"))),
            ("__WIFI_PASS__", json.dumps(config_string("SIMPLE_WIFI_AP_PASS"))),
            ("__PANEL__", json.dumps(panel, ensure_ascii=False)),
            ("__BOOT__", json.dumps(boot, ensure_ascii=False)),
            ("__MA_PER_COUNT__", "%.6f" % MA_PER_COUNT),
            ("__UV_PER_COUNT__", "%.3f" % UV_PER_COUNT)):
        shim = shim.replace(token, value)
    shim = shim.replace("__ABOUT__", json.dumps(about_json(), ensure_ascii=False))
    for token in PLACEHOLDERS:
        if token in shim:
            die("placeholder %s was not replaced" % token)
    calendar = (HERE / "charge_calendar.h").read_text(encoding="utf-8").split('R"calendar(', 1)[1].split(')calendar"', 1)[0]
    footer = (HERE / "about_footer.h").read_text(encoding="utf-8").split('R"footer(', 1)[1].split(')footer"', 1)[0]
    pack = (HERE / "pack_review_panel.h").read_text(encoding="utf-8").split('R"packjs(', 1)[1].split(')packjs"', 1)[0]
    return shim + '<script data-pack-review>\n' + pack + '\n</script>\n' + '<script data-charge-calendar>\n' + calendar + '\n</script>\n<script data-company-footer>\n' + footer + '\n</script>\n'
def main():
    html = panel_html()
    panel = panel_number_constants()
    rows = spec_tlm_fields()
    field_map = field_indexes(rows)
    bits = spec_fault_bits()
    states = spec_charger_states()
    tlm_n = config_define("SIMPLE_LINK_TLM_FIELD_COUNT")
    tlm_size = config_define("SIMPLE_LINK_TLM_SIZE")
    for index_name, field_name in PANEL_INDEX_MAP.items():
        if index_name not in panel:
            die("%s is not defined in simple_panel.h" % index_name)
        if field_name not in field_map:
            die("field %s is missing from the spec table" % field_name)
        if panel[index_name] != field_map[field_name]:
            die("panel says %s=%d but the spec puts %s at index %d" %
                (index_name, panel[index_name], field_name, field_map[field_name]))
    if len(field_map) != tlm_n:
        die("spec has %d u32 fields but simple_config.h says %d" % (len(field_map), tlm_n))
    if tlm_size != 4 + 4 * tlm_n:
        die("simple_config.h: TLM size %d does not match %d fields" % (tlm_size, tlm_n))
    for needed in ("INPUT_CONN_THR", "INPUT_WINDOW_MAX", "INPUT_HYST_DEFAULT", "OV_HYST_DEFAULT", "BAT_VMIN", "BAT_VMAX"):
        if needed not in panel:
            die("simple_panel.h does not define %s" % needed)
    shim = build_shim(field_map, tlm_n, bits, states, chart_ranges(), bsp_volt_scales(),
                      panel, BOOT_VOLTAGES)
    generated = html.replace('<script src="/calendar.js" defer></script>', '').replace('<script src="/about.js" defer></script>', '').replace('<script src="/pack.js" defer></script>', '').replace("</head>", shim + "</head>", 1)
    if generated == html:
        die("could not inject the shim: </head> not found")
    OUT.write_text(generated, encoding="utf-8")
    print("wrote %s (%d bytes, %d TLM fields, %d fault bits)"
          % (OUT.name, len(generated), tlm_n, len(bits)))
if __name__ == "__main__":
    main()
