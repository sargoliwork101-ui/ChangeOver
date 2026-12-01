# -*- coding: utf-8 -*-
"""
[EN] Build Documentation/Overall_Validation.xlsx: the one overall validation
     workbook. It indexes module workbooks and ESP_USER evidence
     (test counts, stage-1 list, status snapshot) with links. Refresh after
     testers change statuses:  python3 tools/make_overall_validation.py
[FA] ساخت فایل ولیدیشن کلی: نمای کلی همهٔ ماژول‌ها با لینک و شمارش وضعیت‌ها.
     تست‌ها اینجا تکرار نمی‌شوند؛ جزئیات و ثبت نتیجه در فایل هر ماژول است.
"""
import pathlib
import hashlib
import re
import openpyxl
from openpyxl.styles import PatternFill, Font, Alignment, Border, Side
from openpyxl.utils import get_column_letter
ROOT = pathlib.Path(__file__).resolve().parents[1]
OUT = ROOT / "Documentation" / "Overall_Validation.xlsx"
FONT = "Vazirmatn"
TITLE, HEAD, BAND, IDCOL = "1F3864", "1F4E79", "F2F6FC", "D9E2F3"
INPUT = "FFF2CC"
THIN = Side(style="thin", color="B4C6E7")
BORDER = Border(left=THIN, right=THIN, top=THIN, bottom=THIN)
STATUSES = ["در انتظار", "انجام شد", "قبول", "رد", "مسدود", "نیاز به تکرار"]
MODULES = [
    ("CalLut", "کالیبراسیون (CalLut)", "CalLut_Validation.xlsx"),
    ("Changeover", "قطع‌ووصل خروجی (Changeover)", "Changeover_Board_Validation.xlsx"),
    ("Charger", "شارژر (Charger)", "Charger_Validation.xlsx"),
    ("Diag", "لاگ تشخیصی (Diag)", "Diag_Validation.xlsx"),
    ("EspLink", "ارتباط با پنل (EspLink)", "EspLink_Validation.xlsx"),
    ("Fault", "تشخیص خطا (Fault)", "Fault_Validation.xlsx"),
    ("FlashLock", "قفل خواندن حافظه (FlashLock)", "FlashLock_Validation.xlsx"),
    ("Imbalance", "عدم‌توازن باتری (Imbalance)", "Imbalance_Validation.xlsx"),
    ("Jitter", "مقایسه‌گر جریان (Jitter)", "Jitter_Validation.xlsx"),
    ("McuPowerPath", "تغذیهٔ میکرو (McuPowerPath)", "McuPowerPath_Board_Validation.xlsx"),
    ("Measurement", "اندازه‌گیری (Measurement)", "Measurement_Board_Validation.xlsx"),
    ("Protection", "حفاظت (Protection)", "Protection_Validation.xlsx"),
    ("Rtos", "سیستم‌عامل و تسک‌ها (Rtos)", "Rtos_Validation.xlsx"),
    ("Ui", "چراغ و بوق (UI)", "UI_Board_Validation.xlsx"),
]
LAYERS = ["برنامه تست", "تست‌های برنامه‌نویسی", "تست‌های آزمایشگاهی"]
def find_header(ws):
    for r in range(1, 8):
        vals = {c.column: (str(c.value).strip() if c.value else "") for c in ws[r]}
        if any("شناسه" in v or v == "ردیف" for v in vals.values()):
            return r, {v: col for col, v in vals.items() if v}
    return None, {}
def sheet_stats(path):
    """counts per layer + priority/status counts of the practical sheet."""
    wb = openpyxl.load_workbook(path, data_only=False)
    counts, top, status = {}, 0, {s: 0 for s in STATUSES}
    for layer in LAYERS:
        n = 0
        if layer in wb.sheetnames:
            ws = wb[layer]
            hdr, heads = find_header(ws)
            if hdr:
                for r in range(hdr + 1, ws.max_row + 1):
                    if ws.cell(r, 1).value is not None:
                        n += 1
                        if layer == "برنامه تست":
                            if heads.get("اولویت") and ws.cell(r, heads["اولویت"]).value == "بالا":
                                top += 1
                            if heads.get("وضعیت"):
                                v = ws.cell(r, heads["وضعیت"]).value
                                if v in status:
                                    status[v] += 1
        counts[layer] = n
    return counts, top, status
def stage1_rows(path, module_fa):
    wb = openpyxl.load_workbook(path)
    out = []
    if "برنامه تست" not in wb.sheetnames:
        return out
    ws = wb["برنامه تست"]
    hdr, heads = find_header(ws)
    if not hdr or "اولویت" not in heads:
        return out
    for r in range(hdr + 1, ws.max_row + 1):
        if ws.cell(r, heads["اولویت"]).value == "بالا":
            out.append((str(ws.cell(r, 1).value), module_fa,
                        str(ws.cell(r, heads.get("دسته", 2)).value or "")))
    return out
def style_title(ws, text, ncols):
    ws.merge_cells(start_row=1, start_column=1, end_row=1, end_column=ncols)
    c = ws.cell(1, 1, text)
    c.font = Font(name=FONT, size=14, bold=True, color="FFFFFF")
    c.fill = PatternFill("solid", fgColor=TITLE)
    c.alignment = Alignment(horizontal="center", vertical="center")
    ws.row_dimensions[1].height = 30
def style_header(ws, row, ncols):
    for col in range(1, ncols + 1):
        c = ws.cell(row, col)
        c.font = Font(name=FONT, size=11, bold=True, color="FFFFFF")
        c.fill = PatternFill("solid", fgColor=HEAD)
        c.alignment = Alignment(horizontal="center", vertical="center", wrap_text=True)
        c.border = BORDER
def add_user_panel_validation(wb):
    """Add ESP-only evidence groups; never count software results as board acceptance."""
    report_path = ROOT / "ESP_USER" / "Tester" / "TEST_EVIDENCE.md"
    report = report_path.read_text(encoding="utf-8")
    hashes = re.findall(r"^([a-f0-9]{64})  (ESP_USER/[^\n]+)$", report, re.M)
    current = len(hashes) >= 5 and all(
        (ROOT / name).is_file() and hashlib.sha256((ROOT / name).read_bytes()).hexdigest() == digest
        for digest, name in hashes)
    date = report.splitlines()[0].split("—", 1)[-1].strip()
    rows = [
        ("SW-01", "پیش‌نمایش و PNG", "ده تست؛ متن دقیق نام/زیرنویس، چهار اندازهٔ PNG و تولید تکرارپذیر", "host_test_preview_generation.py", "ده تست تولید پیش‌نمایش", "ده تست Python؛ نتیجه در گزارش ثبت است"),
        ("SW-02", "ثبت نوبت شارژ", "ثبت از تله‌متری، حفظ نوبت باز و حذف زمان بی‌خبری از مدت", "host_test_charge_sessions.cpp", "ALL 845 REAL CHARGE SESSION CHECKS PASSED", "۸۴۵ بررسی"),
        ("SW-03", "حد بررسی و تعویض پک", "پیش‌فرض واقعی ۳۰۰، حفظ مقدار سفارشی/صفر و عدم ریست شمارندهٔ برد", "host_test_pack_review.cpp", "ALL 53 PRODUCTION PACK CHECKS PASSED", "۵۳ بررسی"),
        ("SW-04", "مرزها و خرابی رکورد پک", "CRC، ورودی ناقص، دسترسی، داده/ساعت معتبر و شکست ذخیره", "host_test_pack_edges.cpp", "ALL 608 PACK EDGE CHECKS PASSED", "۶۰۸ بررسی"),
        ("SW-05", "کنترل‌ها و درصد باتری", "قفل دکمه‌ها، نمایش مستقل شارژ/دشارژ و PATH_CUT", "host_test_panel_actions.js", "ALL 130 PANEL ACTION CHECKS PASSED", "۱۳۰ بررسی کنترل؛ ۱۴۵ بررسی درصد در مجموعهٔ کامل"),
        ("SW-06", "نمودار و رفرش", "حفظ رفتار اسکرول عادی، زوم، بازه و جلوگیری از پاسخ دیررس", "host_test_chart_refresh.js", "ALL 56 CHART REFRESH CHECKS PASSED", "۵۶ بررسی"),
        ("SW-07", "ورود و فرمت معمول", "ورود معتبر و حفظ رمز/تنظیمات در فرمت؛ اعلام صادقانهٔ شکست", "host_test_login_format.js", "ALL 56 LOGIN / FORMAT CHECKS PASSED", "۵۶ بررسی"),
        ("SW-08", "ارتباط پیش‌نمایش HTTP", "نبود پاسخ ساختگی پس از خطای شبکه، ۴۰۴ یا نبود fetch", "host_test_preview_transport.js", "ALL 38 PREVIEW TRANSPORT CHECKS PASSED", "۳۸ بررسی"),
        ("SW-09", "تقویم شارژ", "سوابق موجود، بازهٔ ۳۰روزه و نمایش زمان فقط با دادهٔ معتبر", "host_test_charge_calendar.js", "ALL 55 SIMULATOR CALENDAR CHECKS PASSED", "۵۵ بررسی؛ تضمین نگهداری همهٔ نوبت‌ها نیست"),
        ("SW-10", "اطلاعات شرکت و تماس", "پنهان‌بودن فیلد خالی، شماره‌گیر و کپی با نتیجهٔ واقعی", "host_test_about.js", "ALL 35 ABOUT CHECKS PASSED", "۳۵ بررسی"),
        ("SW-11", "پاسخ‌های دیررس پک", "خروج حین درخواست، قفل نوشتن و حفظ داده هنگام خطا", "host_test_pack_races.js", "ALL 28 PACK RACE / FAILURE CHECKS PASSED", "۲۸ بررسی؛ DOM تولیدی نیز ۳۶ بررسی دارد"),
        ("SW-12", "ورود/خروج و ظاهر آفلاین", "فرم و دکمه‌های واقعی، دسترسی ۲۰۰/۴۰۳، سربرگ و سه تب در پنج عرض", "host_test_settings_browser.js", "ALL OFFLINE SETTINGS BROWSER CHECKS PASSED", "پنج عرض ۳۲۰/۳۶۰/۳۹۰/۷۶۸/۱۳۶۶؛ PNG بزرگ نیز باز می‌شود"),
        ("SW-13", "حافظهٔ مشترک ۶۴ کیبی‌بایت", "سه مدل ۹۰روزه روی LittleFS اصلی با حفظ تنظیمات و ادامهٔ ثبت", "host_test_storage_littlefs.cpp", "REAL LITTLEFS 64KiB PASS: profile=2", "هر سه مدل؛ صفر خطای نوشتن؛ سقف تخصیص ثبت‌شده ۵۳۲۴۸ بایت"),
        ("SW-14", "قطع برق شبیه‌سازی‌شده", "پس از قطع فرایند فقط رکورد کامل قبلی یا جدید پذیرفته شود", "host_test_pack_powercut.cpp", "REAL LITTLEFS PACK POWER-CUT PASS: scenarios=2 interrupted_commits=8", "دو سناریو؛ هشت قطع در مرز عملیات کامل"),
        ("SW-15", "مرورگر و HTTP تولیدی", "ورود/ذخیره واقعی در شبیه‌ساز، نام و زیرنویس دقیق، لوگو و تب‌ها", "host_test_pack_browser.js", "ALL 75 LIVE PACK BROWSER CHECKS PASSED", "۷۵ بررسی؛ اطلاعات برد، پنج عرض سربرگ و سه تب"),
        ("SW-16", "بازگشت کارخانهٔ پنل", "پاک‌شدن دادهٔ قبلی پیش از بوت، پیش‌فرض ۳۰۰ و حفظ فایل تازه پس از رفرش", "host_test_factory_browser.js", "ALL 47 LIVE FACTORY RESET CHECKS PASSED", "۴۷ بررسی؛ بازیابی بدون کارخانه، اطلاعات برد تازه، صفر پک/هر دو باتری و فایل تازهٔ هم‌نام نشانهٔ شکست پاک‌کردن نیست"),
        ("SW-17", "اجرای کامل اجباری", "همهٔ مراحل اجرا شوند؛ نبود وابستگی یا شکست، قبولی محسوب نشود", "run_release_tests.sh", "ALL MANDATORY ESP RELEASE TESTS PASSED", "میزبان، DOM، Chromium، LittleFS اصلی و قطع برق شبیه‌سازی‌شده"),
        ("SW-18", "دو زمان آمار کار دوره‌ای", "دو مبنای اتمی، احراز هویت و تازگی، ماندگاری، فرمت عادی و شروع خودکار پس از کارخانه", "host_test_work_period.cpp", "ALL 62 WORK PERIOD CHECKS PASSED", "۶۲ بررسی؛ بدون تغییر اعداد خام برد و سوابق"),
        ("SW-19", "کنترل شروع دوره", "لغو، کلیک تکراری، شکست ذخیره، پاسخ نامشخص، دیاگ دیررس و خروج", "host_test_work_period.js", "ALL 18 WORK PERIOD DOM CHECKS PASSED", "۱۸ بررسی DOM؛ علت خط‌تیره، تأیید محدود و منع صفر یا موفقیت ساختگی پذیرفته نیست"),
        ("SW-20", "قطع برق ذخیرهٔ دو مبنا", "بازیابی فقط جفت کامل قبلی یا جدید روی LittleFS اصلی", "host_test_pack_powercut.cpp", "REAL LITTLEFS WORK PERIOD POWER-CUT PASS: scenarios=1 interrupted_commits=4", "یک سناریو؛ چهار قطع در مرز عملیات کامل فلش"),
        ("SW-21", "صفر پک پس از کارخانه", "مبنای تازهٔ پایدار، رشد مستقل، بدون تغییر شمارنده/تاریخ تعویض، خطای ثبت و ارتقای WP1", "host_test_factory_pack.cpp", "ALL 56 FACTORY PACK CHECKS PASSED", "۵۶ بررسی؛ تست روی نسخهٔ قبل، خطا را بازتولید کرد"),
        ("SW-22", "قطع برق اولین مبنای کارخانه", "نبود رکورد یا رکورد کامل جفت کانال/ساعت؛ نه مبنای نیمه‌کاره", "host_test_pack_powercut.cpp", "REAL LITTLEFS FACTORY ORIGIN POWER-CUT PASS: scenarios=1 interrupted_commits=4", "چهار قطع اضافه روی تصویر ۶۴ کیبی‌بایتی LittleFS اصلی"),
        ("SW-23", "بازیابی آمار بدون کارخانه", "نسخهٔ موقت کامل، اولویت نسخهٔ ثبت‌شده، تلاش دوره‌ای، علت وضعیت و شروع محدود بدون پاک‌سازی", "host_test_work_recovery.cpp", "ALL 18 WORK RECOVERY CHECKS PASSED", "۱۸ بررسی C++؛ مرورگر واقعی حفظ سوابق/وای‌فای/تنظیم پک را تأیید کرد"),
        ("SW-24", "قطع برق هنگام بازیابی آمار", "پس از قطع مجدد بازیابی، همان مبنای کامل و اطلاعات مستقل باقی بمانند", "host_test_pack_powercut.cpp", "REAL LITTLEFS WORK RECOVERY POWER-CUT PASS: scenarios=1 interrupted_commits=2", "دو قطع اضافه روی LittleFS اصلی؛ بدون ساختن دورهٔ حدسی"),
    ]
    ws = wb.create_sheet("پنل کاربر ESP")
    ws.sheet_view.rightToLeft = True
    ws.sheet_properties.tabColor = "008577"
    style_title(ws, "ولیدیشن پنل کاربر ESP — نتیجهٔ نرم‌افزار جدا از تأیید روی برد", 8)
    for row, text in (
        (2, "هر ردیف یک گروه آزمون است، نه تعداد تک‌بررسی‌ها؛ قبولی نرم‌افزار، قبولی سخت‌افزار یا کل مخزن نیست. جزئیات فقط در گزارش آزمون پنل نگهداری می‌شود."),
        (3, f"تاریخ گزارش: {date} | تطابق اثر فایل‌های اصلی با گزارش: {'تأیید شد' if current else 'تأیید نشد؛ نتیجه نیاز به تکرار دارد'} | SHA-256 گزارش: {hashlib.sha256(report_path.read_bytes()).hexdigest()}")):
        ws.merge_cells(start_row=row, start_column=1, end_row=row, end_column=8)
        ws.cell(row, 1, text).alignment = Alignment(horizontal="right", vertical="center", wrap_text=True)
        ws.cell(row, 1).font = Font(name=FONT, size=11)
        ws.row_dimensions[row].height = 38
    heads = ["شناسه", "سطح", "موضوع", "معیار پذیرش", "وضعیت", "مدرک / فایل تست", "نتیجهٔ ثبت‌شده", "محدودیت / اقدام بعدی"]
    ws.append(heads)
    style_header(ws, 4, 8)
    for tid, title, criterion, test, marker, result in rows:
        # The report is evidence, not a live test run; invalidate stale source fingerprints.
        passed = current and marker in report
        if tid == "SW-01":
            passed = passed and "ده تست تولید پیش‌نمایش" in report
        if tid == "SW-05":
            passed = passed and "145 BATTERY PERCENT CHECKS; 0 FAILURES" in report
        if tid == "SW-13":
            passed = passed and all(f"REAL LITTLEFS 64KiB PASS: profile={i}" in report for i in range(3))
        if tid == "SW-11":
            passed = passed and "ALL 36 PRODUCTION PACK DOM CHECKS PASSED" in report
        ws.append([f"ESP-{tid}", "نرم‌افزاری", title, criterion, "قبول" if passed else "نیاز به تکرار", test, result if passed else "مدرک منطبق کافی نیست", "آزمون میزبان/شبیه‌ساز؛ جایگزین ساخت هدف و برد واقعی نیست"])
        ws.cell(ws.max_row, 6).hyperlink = f"../ESP_USER/Tester/{test}"
    for tid, title, criterion in (
        ("HW-01", "ساخت هدف ESP8266/ESP32", "ساخت با تنظیم واقعی برد و بررسی اندازهٔ RAM/Flash و پارتیشن LittleFS"),
        ("HW-02", "قطع برق روی ESP واقعی", "خاموش/روشن هنگام و پس از ذخیره، حافظهٔ نزدیک سقف و بررسی رکورد/رمزها"),
        ("HW-03", "فرمت و کارخانه روی برد", "حفظ رمزها در فرمت، حذف دادهٔ قدیمی در کارخانه، بازگشت پیش‌فرض و نبود فرمان ناخواسته به STM32"),
        ("HW-04", "وای‌فای و گوشی واقعی", "ورود/خروج، قطع و وصل شبکه، نمودار/تقویم، لوگو و نصب نشان روی گوشی"),
        ("HW-05", "شارژ و دادهٔ واقعی", "مقایسهٔ شروع/مدت/پایان مشاهده‌شده، وقفهٔ ESP و نمایش مستقل PATH_CUT با دادهٔ واقعی")):
        ws.append([f"ESP-{tid}", "روی هدف / برد", title, criterion, "در انتظار", "TEST_EVIDENCE.md", "انجام نشده", "روی برد چیزی فلش یا آزمایش نشده؛ نتیجه باید پس از اجرای واقعی ثبت شود"])
        ws.cell(ws.max_row, 6).hyperlink = "../ESP_USER/Tester/TEST_EVIDENCE.md"
    for tid, title in (("GLOBAL-01", "کنترل قواعد مخزن"), ("GLOBAL-02", "کنترل جامع نحو و آزمون‌ها")):
        ws.append([f"ESP-{tid}", "سراسری؛ ثبت قبلی", title, "نبود یافته در کنترل سراسری", "رد", "TEST_EVIDENCE.md", "آخرین ثبت: خروج ۱؛ یافتهٔ شناسهٔ مشتق‌شدهٔ ۷۰", "در مرحلهٔ اصلاح کارخانه دوباره اجرا شد؛ قبولی ESP این خطای قبلی را رفع نمی‌کند"])
        ws.cell(ws.max_row, 6).hyperlink = "../ESP_USER/Tester/TEST_EVIDENCE.md"
    for row in ws.iter_rows(min_row=5):
        ws.row_dimensions[row[0].row].height = 82
        for c in row:
            c.font = Font(name=FONT, size=11)
            c.alignment = Alignment(horizontal="right", vertical="center", wrap_text=True)
            c.border = BORDER
            c.fill = PatternFill("solid", fgColor=BAND if c.row % 2 else "FFFFFF")
        color = {"قبول": "E2F0D9", "در انتظار": INPUT, "رد": "FCE4D6", "نیاز به تکرار": INPUT}[row[4].value]
        row[4].fill = PatternFill("solid", fgColor=color)
        row[5].font = Font(name=FONT, size=11, color="0563C1", underline="single")
    for col, width in enumerate((18, 21, 35, 68, 18, 43, 56, 65), 1):
        ws.column_dimensions[get_column_letter(col)].width = width
    ws.freeze_panes = "D5"
    ws.auto_filter.ref = f"A4:H{ws.max_row}"
    ws.print_title_rows = "1:4"
    ws.sheet_properties.pageSetUpPr.fitToPage = True
    ws.page_setup.orientation = "landscape"
    ws.page_setup.paperSize = ws.PAPERSIZE_A3
    ws.page_setup.fitToWidth = 1
    ws.page_setup.fitToHeight = 0
def build():
    wb = openpyxl.Workbook()
    ws = wb.active
    ws.title = "نمای کلی"
    ws.sheet_view.rightToLeft = True
    ws.sheet_properties.tabColor = "1F4E79"
    heads = ["ردیف", "ماژول", "فایل ولیدیشن", "عملی", "برنامه‌نویسی", "آزمایشگاهی",
             "«بالا» در عملی"] + STATUSES + ["فایل ماشین حالت"]
    style_title(ws, "نمای کلی ولیدیشن همهٔ ماژول‌ها — جزئیات و ثبت نتیجه در فایل هر ماژول است", len(heads))
    for i, h in enumerate(heads, start=1):
        ws.cell(2, i, h)
    style_header(ws, 2, len(heads))
    r = 3
    totals_from = r
    stage1 = []
    for mod, fa, fname in MODULES:
        path = ROOT / "Firmware" / "Modules" / mod / fname
        counts, top, status = sheet_stats(path)
        stage1 += [(tid, fa, cat, fname) for tid, fa2, cat in
                   [(t[0], t[1], t[2]) for t in stage1_rows(path, fa)]]
        link = f"../Firmware/Modules/{mod}/{fname}"
        sm = f"../Firmware/Modules/{mod}/{mod}_State_Machine.xlsx"
        if mod == "Ui":
            sm = "../Firmware/Modules/Ui/Ui_State_Machine.xlsx"
        row = [r - 2, fa, "باز کردن فایل", counts["برنامه تست"], counts["تست‌های برنامه‌نویسی"],
               counts["تست‌های آزمایشگاهی"], top] + [status[s] for s in STATUSES] + ["ماشین حالت"]
        for i, v in enumerate(row, start=1):
            c = ws.cell(r, i, v)
            c.font = Font(name=FONT, size=11)
            c.alignment = Alignment(horizontal="center", vertical="center", wrap_text=True)
            c.border = BORDER
            c.fill = PatternFill("solid", fgColor=IDCOL if i == 2 else (BAND if r % 2 == 1 else "FFFFFF"))
        lc = ws.cell(r, 3)
        lc.hyperlink = link
        lc.font = Font(name=FONT, size=11, color="0563C1", underline="single")
        sc = ws.cell(r, len(heads))
        if (OUT.parent / sm).is_file():
            sc.hyperlink = sm
            sc.font = Font(name=FONT, size=11, color="0563C1", underline="single")
        else:
            sc.value = "موجود نیست"
        r += 1
    # system row
    spath = ROOT / "Documentation" / "System_State_Scenarios.xlsx"
    swb = openpyxl.load_workbook(spath)
    tc = swb["Test_Cases"]
    n_sys = sum(1 for row in range(4, tc.max_row + 1) if tc.cell(row, 1).value)
    sstat = {s: 0 for s in STATUSES}
    for row in range(4, tc.max_row + 1):
        v = tc.cell(row, 8).value
        if v in sstat:
            sstat[v] += 1
    row = [r - 2, "تست‌های سطح سیستم", "باز کردن فایل", n_sys, 0, 0, 0] + \
          [sstat[s] for s in STATUSES] + ["—"]
    for i, v in enumerate(row, start=1):
        c = ws.cell(r, i, v)
        c.font = Font(name=FONT, size=11)
        c.alignment = Alignment(horizontal="center", vertical="center", wrap_text=True)
        c.border = BORDER
        c.fill = PatternFill("solid", fgColor=IDCOL if i == 2 else (BAND if r % 2 == 1 else "FFFFFF"))
    lc = ws.cell(r, 3)
    lc.hyperlink = "System_State_Scenarios.xlsx"
    lc.font = Font(name=FONT, size=11, color="0563C1", underline="single")
    r += 1
    # totals (live SUM)
    ws.cell(r, 2, "جمع").font = Font(name=FONT, size=11, bold=True)
    for col in list(range(4, 8)) + list(range(8, 14)):
        L = get_column_letter(col)
        c = ws.cell(r, col, f"=SUM({L}{totals_from}:{L}{r - 1})")
        c.font = Font(name=FONT, size=11, bold=True)
        c.alignment = Alignment(horizontal="center")
        c.border = BORDER
    widths = [6, 30, 16, 9, 13, 13, 12] + [11] * 6 + [14]
    for i, w in enumerate(widths, start=1):
        ws.column_dimensions[get_column_letter(i)].width = w
    ws2 = wb.create_sheet("مرحله اول")
    ws2.sheet_view.rightToLeft = True
    ws2.sheet_properties.tabColor = "C00000"
    style_title(ws2, "تست‌های مرحلهٔ اول (اولویت «بالا») — اول همین‌ها روی برد انجام می‌شود", 5)
    for i, h in enumerate(["ردیف", "شناسه", "ماژول", "دسته", "فایل ولیدیشن"], start=1):
        ws2.cell(2, i, h)
    style_header(ws2, 2, 5)
    r = 3
    for tid, fa, cat, fname in stage1:
        mod = next(m for m, f2, fn in MODULES if fn == fname)
        vals = [r - 2, tid, fa, cat, "باز کردن فایل"]
        for i, v in enumerate(vals, start=1):
            c = ws2.cell(r, i, v)
            c.font = Font(name=FONT, size=11)
            c.alignment = Alignment(horizontal="center" if i != 4 else "right",
                                    vertical="center", wrap_text=True)
            c.border = BORDER
            c.fill = PatternFill("solid", fgColor=IDCOL if i == 2 else (BAND if r % 2 == 1 else "FFFFFF"))
        lc = ws2.cell(r, 5)
        lc.hyperlink = f"../Firmware/Modules/{mod}/{fname}"
        lc.font = Font(name=FONT, size=11, color="0563C1", underline="single")
        r += 1
    for i, w in enumerate([6, 12, 30, 44, 16], start=1):
        ws2.column_dimensions[get_column_letter(i)].width = w
    ws3 = wb.create_sheet("راهنما", 0)
    ws3.sheet_view.rightToLeft = True
    ws3.sheet_properties.tabColor = "7F7F7F"
    style_title(ws3, "فایل ولیدیشن کلی — راهنما", 2)
    lines = [
        ("این فایل چیست؟", "این فایل، نمای کلی همهٔ ولیدیشن‌هاست. از اینجا می‌بینی هر ماژول چند تست دارد و چندتایش انجام شده است."),
        ("تست‌ها کجاست؟", "تست‌ها اینجا تکرار نشده‌اند. هر تست فقط در فایل ولیدیشن ماژول خودش است. نتیجه را هم همان‌جا ثبت کن."),
        ("از کجا شروع کنم؟", "اول شیت «مرحله اول» را انجام بده. آن‌ها تست‌های راه‌اندازی اولیهٔ دستگاه‌اند (اولویت «بالا»). بعد بقیه را در فایل هر ماژول ادامه بده."),
        ("عددها تازه نیست؟", "عددهای «نمای کلی» لحظه‌ای‌اند. هر وقت وضعیت‌ها در فایل‌های ماژول عوض شد، این دستور را بزن تا این فایل تازه شود:"),
        ("دستور تازه‌سازی", "python3 tools/make_overall_validation.py"),
        ("رنگ‌ها", "همهٔ اکسل‌های پروژه یک رنگ‌بندی دارند: عنوان سرمه‌ای (1F3864)، سرستون آبی (1F4E79)، ستون شناسه آبی روشن (D9E2F3) و خانه‌های زرد (FFF2CC) یعنی «اینجا را تو پر کن / عوض کن». سبز یعنی سالم و قبول، زرد یعنی هشدار یا در انتظار، قرمز یعنی خطا یا رد."),
        ("تست‌های سیستمی", "چند تست سطح سیستم (روشن‌شدن کلی و صف احیا و پایه‌های ممنوعه) در فایل Documentation/System_State_Scenarios.xlsx است و در «نمای کلی» ردیف جدا دارد."),
    ]
    r = 3
    for k, v in lines:
        a = ws3.cell(r, 1, k)
        a.font = Font(name=FONT, size=11, bold=True, color="FFFFFF")
        a.fill = PatternFill("solid", fgColor=HEAD)
        a.alignment = Alignment(horizontal="right", vertical="center", wrap_text=True)
        a.border = BORDER
        b = ws3.cell(r, 2, v)
        b.font = Font(name=FONT, size=11)
        b.alignment = Alignment(horizontal="right", vertical="center", wrap_text=True)
        b.border = BORDER
        ws3.row_dimensions[r].height = 42
        r += 1
    ws3.column_dimensions["A"].width = 20
    ws3.column_dimensions["B"].width = 95
    add_user_panel_validation(wb)
    guide_row = ws3.max_row + 1
    for col, value in ((1, "پنل کاربر ESP"), (2, "نتیجهٔ تست‌های پنل و آزمایش‌های باقی‌مانده در برگهٔ جداست؛ تعداد گروه‌های آن با آمار عملی ماژول‌های برد جمع نمی‌شود. برای بازکردن برگه اینجا بزنید.")):
        cell = ws3.cell(guide_row, col, value)
        cell.font = Font(name=FONT, size=11, bold=(col == 1), color="FFFFFF" if col == 1 else "0563C1")
        cell.alignment = Alignment(horizontal="right", vertical="center", wrap_text=True)
        cell.border = BORDER
        if col == 1:
            cell.fill = PatternFill("solid", fgColor=HEAD)
        else:
            cell.hyperlink = "#'پنل کاربر ESP'!A1"
    ws3.row_dimensions[guide_row].height = 56
    link = ws.cell(ws.max_row + 2, 2, "پنل کاربر ESP — نتیجهٔ نرم‌افزاری و موارد باقی‌مانده روی برد")
    link.hyperlink = "#'پنل کاربر ESP'!A1"
    link.font = Font(name=FONT, size=11, color="0563C1", underline="single")
    wb.calculation.fullCalcOnLoad = True
    wb.save(OUT)
    print("wrote", OUT.relative_to(ROOT), "| stage1:", len(stage1))
if __name__ == "__main__":
    build()
