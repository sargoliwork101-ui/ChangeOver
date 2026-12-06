#!/usr/bin/env python3
"""Panel lab - serve the real ESP_USER page against a simulated board.

Why
    The only way to see the user panel today is to flash an ESP or join its
    access point. This server takes the page straight out of
    ``ESP_USER/simple_panel.h`` (the same bytes the firmware ships) and answers
    every endpoint the page calls with a small board model, so the panel can be
    clicked through in a normal browser.

What is real
    * the HTML/JS/CSS: extracted from simple_panel.h, never copied by hand;
    * the endpoint names, arguments and JSON keys: taken from simple_http.h;
    * the finding texts: recorded from the project's own host harness
      (Tester/run_simple_tests.sh builds the same headers with ASan/UBSan).

What is simulated
    * the board: voltages, charger stages, fault bits, power events, CSV rows;
    * the flash: an in-memory list of day rows instead of LittleFS.

Usage
    python3 ESP_USER/Simulator/lab/server.py --port 8090
    python3 ESP_USER/Simulator/lab/server.py --export   # write FINDINGS.md
"""
import datetime
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import threading
import time
import urllib.parse
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
LAB_DIR = os.path.dirname(os.path.abspath(__file__))
SIM_DIR = os.path.dirname(LAB_DIR)
ESP_USER_DIR = os.path.dirname(SIM_DIR)
REPO_DIR = os.path.dirname(ESP_USER_DIR)
PANEL_SOURCE = os.path.join(ESP_USER_DIR, "simple_panel.h")
TESTER_SOURCE = os.path.join(ESP_USER_DIR, "Tester", "host_test_latch.cpp")
PROBE_SOURCE = os.path.join(LAB_DIR, "probe_panel_defects.cpp")
FINDINGS_MD = os.path.join(LAB_DIR, "FINDINGS.md")
SESSION_COOKIE = "co_sess"
SESSION_TOKEN = "0" * 64
SESSION_TIMEOUT_S = 1800
with open(os.path.join(ESP_USER_DIR, "simple_config.h"), encoding="utf-8") as config_file:
    PACK_DEFAULT_LIMIT = int(re.search(r"#define\s+SIMPLE_PACK_DEFAULT_LIMIT\s+(\d+)u", config_file.read())[1])
# ==================== panel page ====================
def panel_literal_bytes():
    """Return the byte length of the panel HTML that the firmware really compiles.

    The offline simple_preview.html includes a simulator shim and shared assets.
    Size checks must use the production literal, not that generated preview.
    """
    text = open(PANEL_SOURCE, encoding="utf-8").read()
    start = text.index('R"rawliteral(') + len('R"rawliteral(')
    end = text.index(')rawliteral"')
    return len(text[start:end].encode("utf-8"))


def load_panel_html():
    """Return the exact HTML string compiled into the firmware."""
    with open(PANEL_SOURCE, encoding="utf-8") as handle:
        text = handle.read()
    start = text.index('R"rawliteral(') + len('R"rawliteral(')
    end = text.rindex(')rawliteral"')
    return text[start:end]
def load_about_json():
    """Serve the same editable company JSON literal as the firmware."""
    with open(os.path.join(SIM_DIR, "..", "about_content.h"), encoding="utf-8") as handle:
        return handle.read().split('R"about(', 1)[1].split(')about"', 1)[0]
def load_about_script():
    """Read the company footer renderer compiled by the ESP sketch."""
    with open(os.path.join(SIM_DIR, "..", "about_footer.h"), encoding="utf-8") as handle:
        return handle.read().split('R"footer(', 1)[1].split(')footer"', 1)[0]
def load_calendar_js():
    """Read the flash asset shared with the ESP sketch."""
    with open(os.path.join(SIM_DIR, "..", "charge_calendar.h"), encoding="utf-8") as handle:
        return handle.read().split('R"calendar(', 1)[1].split(')calendar"', 1)[0]
def load_pack_js():
    """Read the same maintenance asset compiled into the ESP."""
    with open(os.path.join(ESP_USER_DIR, "pack_review_panel.h"), encoding="utf-8") as handle:
        return handle.read().split('R"packjs(', 1)[1].split(')packjs"', 1)[0]
def load_preview_html():
    """Serve the unmodified production page, including its calendar asset URL."""
    return load_panel_html()
# ==================== board model ====================
class Board:
    """Just enough of the board to feed every field the panel reads."""
    def __init__(self):
        self.lock = threading.Lock()
        self.started = time.time()
        self.tick = 0
        self.mains = True
        self.stage1 = 0
        self.stage2 = 0
        self.vpack = 24800
        self.imbalance = 40
        self.dead = 0
        self.fault = 0
        self.fault_until = 0.0
        self.charge_count = 12
        self.reset_count = 3
        self.total_charge_s = 5 * 3600 + 17 * 60
        self.board_uptime = 9 * 3600
        self.board_time = int(time.time())
        self.rows = {}
        self.pack_review = dict(limit=PACK_DEFAULT_LIMIT, upper=0, lower=0, at=0, revision=0)
        self.deleted_files = set()
        self.chart = {"1d": [], "7d": [], "1m": [], "3m": []}
        self.errors = []
        self.power = []
        self.charge_history = []
        self.latch = {"id": 200, "val": 0, "known": 1, "rep": 7, "req": 7, "nak": 0, "busy": 0, "q": 0}
        self.wifi = {"ssid": "changeover_userpannel", "pass": "123456789"}
        self.theme = 0
        self.users = [{"name": "admin", "role": 1, "pass": "admin"}]
        self.session = None
        self.session_start = 0.0
        self.reclaimed = 0
        self.logs_seeded = False
        self.single_session = False
        self.seed()
        self.panel_origin()
    def panel_origin(self):
        """Start the illustrative panel clocks and pack origin without altering model board counts."""
        self.work_period = dict(charge=self.total_charge_s, uptime=self.board_uptime, revision=1,
                                upper=self.charge_counts[0], lower=self.charge_counts[1])

    def work_public(self):
        """Return independent panel-period deltas; the lab is always connected and has no real flash."""
        origin = self.work_period
        return dict(valid=1, charge=self.total_charge_s-origin["charge"], uptime=self.board_uptime-origin["uptime"],
                    revision=origin["revision"], reason=0, packValid=1, upper=self.charge_counts[0]-origin["upper"],
                    lower=self.charge_counts[1]-origin["lower"])

    # ==================== 3 months of history ====================
    # The owner asked to see the panel with a long series of data. Everything
    # below is deterministic: the same day always shows the same numbers, so a
    # screenshot today matches a screenshot tomorrow.
    MAX_DAYS = 30             # mirrors SIMPLE_LOG_MAX_DAYS in simple_config.h
    CYCLE_HOURS = 48          # 8 h charging, 40 h running on the battery
    CHARGE_HOURS = 8
    SEED_DAYS = 90

    def state_at(self, stamp):
        """Pack percent, input voltage and pack voltage at one moment."""
        hours = int(stamp // 3600)
        phase = hours % self.CYCLE_HOURS
        if phase < self.CHARGE_HOURS:
            pct = 30 + int((phase + 1) * 70 / self.CHARGE_HOURS)
            vin = 24100 + (hours % 7) * 15
        else:
            pct = 100 - int((phase - self.CHARGE_HOURS) * 70 / (self.CYCLE_HOURS - self.CHARGE_HOURS))
            vin = 0
        pct = max(5, min(100, pct))
        return pct, vin, 21000 + pct * 80

    def row_at(self, stamp, uptime_s, chg, note, fault, pct, vin, vpack):
        """One CSV row with the same 18 columns the firmware writes."""
        # both packs hang on the same charger, so they always charge together:
        # one stage for both channels and both currents non-zero at the same time
        stage = 0 if vin == 0 else 1 + min(8, max(0, pct - 30) * 8 // 70)
        i1 = 0 if stage == 0 else 1150 + (pct % 7) * 10
        i2 = 0 if stage == 0 else 1120 + (pct % 5) * 10
        return ",".join(str(v) for v in [
            stamp, uptime_s, chg, note, 1 if vin else 0,
            1 if vin else 0, stage, stage,
            fault, 0, (vpack-self.imbalance)//2, vpack-(vpack-self.imbalance)//2, self.dead,
            vin, i1, i2, 500, 500,
        ])

    def make_day_rows(self, midnight, day_index):
        """A believable day: boot, mains in/out, charge stages, a few notes."""
        pct, vin, vpack = self.state_at(midnight)
        rows = [self.row_at(midnight, 0, 0, 7, 0, pct, vin, vpack)]
        for hour in range(24):
            stamp = midnight + hour * 3600
            pct, vin, vpack = self.state_at(stamp)
            phase = int(stamp // 3600) % self.CYCLE_HOURS
            bits = 0
            note = 0
            fault = 0
            if hour == 0:
                bits |= 0x0001                      # panel powered on
            if phase < self.CHARGE_HOURS:
                bits |= 0x000C                     # channel 1 and 2 charging together
                if phase == 0:
                    bits |= 0x0002                  # mains came back
            elif phase == self.CHARGE_HOURS:
                bits |= 0x0002                     # mains gone
            if hour % 6 == 0:
                note = 5                            # heartbeat
            if day_index in (3, 11, 23) and hour == 14:
                bits |= 0x0010                      # fault bit with its mask
                fault = 0x00000201
            if day_index == 17 and hour == 9:
                bits |= 0x0080
                note = 2                            # link lost
            if day_index == 17 and hour == 10:
                bits |= 0x0080
                note = 3                            # link back
            # the firmware also writes a row whenever the pack voltage moves
            # by 500 mV; these illustrative fixtures are not a firmware timing test
            if (bits or note) or (hour % 2 == 0):
                rows.append(self.row_at(stamp, (day_index + 1) * 3600 + hour * 60,
                                        bits, note, fault, pct, vin, vpack))
        return rows

    @staticmethod
    def varint_len(value):
        """Bytes SimpleLogCodec::put() would use for one field."""
        size = 1
        while value >= 128:
            value >>= 7
            size += 1
        return size
    def encoded_day_bytes(self, rows):
        """Size of the compact day file the firmware writes for these rows."""
        total = 8                            # EVTD header
        previous = None
        since_full = 0
        for row in rows:
            values = [int(field) for field in row.split(",")]
            full = sum(self.varint_len(value) for value in values)
            payload = full
            if previous is not None:
                delta = 3                    # change bitmap
                for index, value in enumerate(values):
                    if value != previous[index]:
                        diff = value - previous[index]
                        delta += self.varint_len(diff * 2 if diff >= 0 else -diff * 2 - 1)
                use_delta = (since_full + 1) < 16 and delta < full
                if use_delta:
                    payload = delta
            use_delta = payload != full
            total += payload + 6             # sync + length + kind + CRC16
            since_full = since_full + 1 if use_delta else 0
            previous = values
        return total
    def chart_file_bytes(self):
        """Version-2 checkpoint size for this illustrative seeded fixture, not a flash test."""
        total = 12
        for points in self.chart.values():
            total += self.varint_len(len(points))
            previous = [0, 0, 0, 0]
            for point in points:
                for field, value in enumerate((point["time"], point["pct"],
                                               point["vin"], point["vpack"])):
                    diff = value - previous[field]
                    total += self.varint_len(diff * 2 if diff >= 0 else -diff * 2 - 1)
                    previous[field] = value
        for bucket in self.chart_buckets:
            total += sum(self.varint_len(value) for value in bucket)
        return total + 2
    def seed_charts(self, now):
        """One shared hourly fixture source, with UTC six-hour/daily sample means."""
        source = self.chart_points(now, 3600, self.SEED_DAYS * 24)
        self.chart["1d"] = source[-24:]
        self.chart_buckets = []
        for key, period, capacity in (("7d", 21600, 28), ("1m", 86400, 30), ("3m", 86400, 90)):
            buckets = {}
            for point in source:
                bucket = point["time"] // period
                values = buckets.setdefault(bucket, [0, 0, 0, 0, 0])
                values[0] += 1
                for i, field in enumerate(("pct", "vin", "vpack"), 1):
                    values[i] += point[field]
                values[4] = point["time"]
            kept = list(buckets.items())[-capacity:]
            self.chart[key] = [dict(time=v[4], pct=v[1] // v[0], vin=v[2] // v[0],
                                    vpack=v[3] // v[0]) for _, v in kept]
            bucket, values = kept[-1]
            self.chart_buckets.append([bucket] + values[:4])
    def chart_points(self, now, step, count):
        out = []
        for i in range(count):
            stamp = now - (count - 1 - i) * step
            pct, vin, vpack = self.state_at(stamp)
            out.append({"pct": pct, "vin": vin, "vpack": vpack, "time": stamp})
        return out

    def make_charges(self, now):
        """One record per channel for every charging window in the seeded range."""
        events = []
        start = now - self.SEED_DAYS * 86400
        hour = int(start // 3600)
        end_hour = int(now // 3600)
        while hour <= end_hour:
            if hour % self.CYCLE_HOURS == 0:
                stamp = hour * 3600
                partial = (hour // self.CYCLE_HOURS) % 3 == 0
                duration = 2400 if partial else self.CHARGE_HOURS * 3600
                complete = stamp + duration
                for channel in (1, 2):
                    active = complete > now
                    end = now if active else complete
                    events.append({"ts": end, "start": stamp, "ch": channel,
                                   "dur": end - stamp, "status": "charging" if active else "partial" if partial else "complete",
                                   "from": 30, "to": None if active else 45 if partial else 100})
            hour += 1
        return events

    def seed(self):
        """Three months of rows, charts, charge events and a few recorded errors."""
        now = int(time.time())
        for day_index in range(self.MAX_DAYS - 1, -1, -1):
            day_start = now - day_index * 86400
            midnight = int(day_start // 86400) * 86400
            key = time.strftime("%Y%m%d", time.localtime(midnight))
            self.rows[key] = self.make_day_rows(midnight, day_index)
        self.seed_charts(now)
        self.charge_history = self.make_charges(now)
        self.charge_count = sum(e["status"] == "complete" for e in self.charge_history)
        per_channel = [sum(1 for e in self.charge_history if e["ch"] == n and e["status"] == "complete") for n in (1, 2)]
        self.charge_counts = per_channel
        self.charge_secs = [sum(e["dur"] for e in self.charge_history if e["ch"] == n) for n in (1, 2)]
        self.total_charge_s = sum(e["dur"] for e in self.charge_history)
        self.errors = [
            {"ts": now - 84 * 86400, "fault": 0x00000201, "vin": 24100, "vpack": 25400,
             "vlow": 12600, "vhigh": 12900, "s1": 7, "s2": 0},
            {"ts": now - 41 * 86400, "fault": 0x00000040, "vin": 0, "vpack": 24800,
             "vlow": 12400, "vhigh": 12800, "s1": 0, "s2": 3},
            {"ts": now - 2 * 86400, "fault": 0x00000201, "vin": 24000, "vpack": 25200,
             "vlow": 12500, "vhigh": 12850, "s1": 5, "s2": 0},
        ]
        self.power = [
            {"off": now - 84 * 86400 + 2100, "on": now - 84 * 86400 + 2220, "dur": 120},
            {"off": now - 33 * 86400 + 6400, "on": now - 33 * 86400 + 6550, "dur": 150},
            {"off": now - 3600, "on": now - 3000, "dur": 600},
        ]
        self.logs_seeded = True

    def make_chart(self, now, rng):
        step = {"1d": 3600, "7d": 21600, "1m": 86400, "3m": 86400}[rng]
        count = {"1d": 24, "7d": 28, "1m": 30, "3m": 90}[rng]
        out = []
        for i in range(count):
            stamp = now - (count - 1 - i) * step
            pct = 42 + (i * 2) % 30
            out.append({"pct": pct, "vin": 24000 + (i % 5) * 40,
                        "vpack": 21000 + pct * 80, "time": stamp})
        return out
    def row(self, stamp, chg, note, fault=0):
        """One CSV row, same 18 columns the firmware writes."""
        return ",".join(str(v) for v in [
            stamp, 3600 + (self.tick % 600), chg, note, 1 if self.mains else 0,
            1 if self.mains else 0, self.stage1, self.stage2, fault, 0,
            (self.vpack-self.imbalance)//2, self.vpack-(self.vpack-self.imbalance)//2, self.dead,
            24100, 1200, 900, 500, 500,
        ])
    def trim_logs(self):
        """Mirror calendar age and minimum oldest-event eviction; this is not a flash model."""
        first = (datetime.date.fromtimestamp(time.time()) -
                 datetime.timedelta(days=self.MAX_DAYS - 1)).strftime("%Y%m%d")
        for day in list(self.rows):
            if day != "00000000" and day < first:
                del self.rows[day]
                continue
            rows = self.rows[day]
            events = sum(row.split(",")[3] != "7" for row in rows)
            while events > 200 or self.encoded_day_bytes(rows) > 4096:
                oldest = next((i for i, row in enumerate(rows) if row.split(",")[3] != "7"), None)
                if oldest is None:
                    break
                rows.pop(oldest)
                events -= 1
    def append_log(self, change, note):
        """Keep the ordinary day-full stop and create one start marker for a new day."""
        now = int(time.time())
        rows = self.rows.setdefault(self.today(), [])
        if not rows:
            rows.append(self.row(now, 0, 7))
        if sum(row.split(",")[3] != "7" for row in rows) < 200:
            rows.append(self.row(now, change, note))
        self.trim_logs()
    def advance(self):
        """Move the simulated board forward by roughly one second."""
        with self.lock:
            self.tick += 1
            self.board_uptime += 1
            self.trim_logs()
            cycle = self.tick % 120
            if cycle == 0:
                self.mains = not self.mains
                self.append_log(2, 0)
                if self.mains:
                    self.power.insert(0, {"off": int(time.time()) - 90,
                                          "on": int(time.time()), "dur": 90})
                    self.power = self.power[:20]
            if self.mains:
                self.vpack = min(28800, self.vpack + 6)
                self.stage1 = 1 + (self.tick // 40) % 9
                self.stage2 = (self.tick // 55) % 10
            else:
                self.vpack = max(21000, self.vpack - 4)
                self.stage1 = 0
                self.stage2 = 0
            self.imbalance = 20 + (self.tick * 7) % 260
            if self.tick % 90 == 0:
                self.fault = 0x00000201
                self.fault_until = time.time() + 20
            elif self.fault and time.time() > self.fault_until:
                self.fault = 0
                self.append_log(16, 0)
    def today(self):
        return time.strftime("%Y%m%d", time.localtime(time.time() + 0))
    def telemetry(self):
        with self.lock:
            t = [0] * 31
            t[3] = 42
            t[5] = 1234
            t[6] = self.stage1
            t[10] = 77
            t[12] = 4321
            t[13] = self.stage2
            t[14] = 24100 if self.mains else 0
            t[15] = self.vpack
            t[16] = 12000
            t[17] = 12600
            t[18] = 12900
            t[19] = self.fault
            t[25] = self.imbalance
            t[28] = self.dead
            now_s = int(time.time())
            return {
                "on": 1, "age": 400, "seq": self.tick & 0xFFFF,
                "fl": 3 if self.mains else 2, "fl2": 0,
                "n": self.tick, "ce": 0, "vm": 0,
                "inputPresent": 1 if self.mains else 0,
                "user": self.current_user(), "role": self.current_role(),
                "theme": self.theme,
                "boardTime": self.board_time + self.tick,
                "bt": self.board_time + self.tick,
                "timeOk": 1, "pvOk": 1, "recovery": 0, "lko": 1,
                "bpv": 2, "bfw": 118, "bfl": 1, "brx": 51234,
                "bce": 0, "bvm": 0, "bpc": 171, "bpr": 1000,
                "hac": 812, "hls": 0, "lac": 1000,
                "t": t,
                "pv": [1000, 10, 1000, 150, 21000, 29000, 100, 95,
                       5, 2, 2, 3, 21000, 29000, 21000, 28000, 500, 500, 1000],
            }
    def current_user(self):
        return self.session["user"] if self.session else ""
    def current_role(self):
        return self.session["role"] if self.session else 0
BOARD = Board()
# ==================== findings text ====================
def findings_data():
    """Every reviewed defect: summary, one measured example, one suggestion."""
    return [
        {
            "id": 1, "sev": "critical", "proof": "measured",
            "title": "بازیابی خودکار رمز حذف شد؛ رمز موجود در بیداری باتری حفظ می‌شود",
            "summary": "مسیر ساخت و اعمال پرچم بازیابی حذف شده است؛ پرچم قدیمی رمز را تغییر نمی‌دهد. فرم و مسیر تغییر رمز نیز حذف شده‌اند.",
            "example": "آزمون رمز سفارشی ذخیره‌شده: ۵۴۰ بار بارگذاری همراه با پرچم قدیمی، بدون تغییر فایل حساب یا پذیرش رمز پیش‌فرض.",
            "fix": "انجام شد؛ ورود و خروج و نشست مدیر باقی‌اند. رفتار خرابی یا حذف صریح فایل حساب موضوع جداست.",
        },
        {
            "id": 2, "sev": "critical", "proof": "measured",
            "title": "فایل کاربران خراب یا دست‌کاری‌شده، بی‌صدا رمز را به admin/admin برمی‌گرداند",
            "summary": "اگر رمزگشایی فایل کاربران شکست بخورد (قطع برق در لحظهٔ نوشتن، بیت خراب، ویرایش دستی)، پنل به‌جای «قفل امن» رمزهای پیش‌فرض را می‌سازد و ذخیره می‌کند.",
            "example": "در همان هارنس: فایل کاربران را با محتوای ناقص بازنویسی کردم → بدون هیچ پیامی، رمز تازه باطل و admin/admin معتبر شد (تعداد کاربر ۱).",
            "fix": "در حالت خرابی دسترسی بسته شود و پیام واضح روی پنل بیاید؛ بازگردانی فقط با تأیید مالک و همراه با ثبت رویداد.",
        },
        {
            "id": 3, "sev": "critical", "proof": "measured",
            "title": "قواعد ساخت کاربر دور زده می‌شود: رمز یک‌حرفی و نقش بی‌معنا - در این نسخه برطرف شد (مسیر افزودن کاربر حذف شد)",
            "summary": "مسیر «افزودن کاربر» فقط طول صفر را رد می‌کند؛ حداقل ۴ کاراکترِ مسیر تغییر رمز اینجا اعمال نمی‌شود و نقش هم هر عددی پذیرفته می‌شود، در حالی که همه‌جای دیگر فقط ۰ (ساده) و ۱ (ادمین) معنا دارد.",
            "example": "AddUser(bob, «1») قبول شد و bob با همان رمز یک‌حرفی وارد شد؛ AddUser(eve, «1234», نقش ۹) هم قبول شد.",
            "fix": "برطرف شد: تنها کاربر admin می‌ماند و مسیرهای افزودن/حذف کاربر از فرم‌ور حذف شده‌اند؛ فایل چندکاربری قدیمی هم فقط admin را نگه می‌دارد.",
        },
        {
            "id": 4, "sev": "high", "proof": "measured",
            "title": "از رکورد نهم خطا به بعد، داده از جای اشتباه خوانده می‌شود",
            "summary": "در پیام «دادهٔ عیب» آفست هر رکورد ۳۲ بایت جلو می‌رود ولی به عدد ۸ بیتی تبدیل می‌شود؛ از رکورد هشتم به بعد آفست از ۲۵۵ می‌گذرد و برمی‌گردد، پس تاریخچهٔ خطاها می‌تواند بی‌سروصدا غلط ذخیره شود.",
            "example": "یک بستهٔ ۱۰ رکوردی به همان پارسر پنل دادم: رکورد ۸ و ۹ به‌جای ۱۷۰۰۰۰۸۰۰۰ و ۱۷۰۰۰۰۹۰۰۰، زمانِ رکورد ۱ و ۲ (۱۷۰۰۰۰۰۰۰۰ و ۱۷۰۰۰۰۱۰۰۰) را گرفتند.",
            "fix": "آفست ۱۶ بیتی شود؛ رکوردهای قطعی برق در امنیت هستند و فقط مسیر خطا خراب است.",
        },
        {
            "id": 5, "sev": "high", "proof": "code",
            "title": "قفل ورود فقط ظاهری است؛ خواندن داده و ست‌کردن ساعت بدون ورود ممکن است",
            "summary": "صفحه از لحظهٔ باز شدن بدون ورود داده می‌گیرد و لایهٔ ورود فقط گرافیکی است. روی سرور، تله‌متری، نمودارها، عیب‌ها، تاریخچهٔ رویداد و دانلود CSV بدون بررسی نشست پاسخ می‌دهند و «ست‌کردن ساعت» هم بدون ورود نوشته می‌شود. روی ورود هم هیچ تأخیر یا قفلِ بعد از چند تلاش اشتباه نیست و حداقل رمز ۴ کاراکتر است.",
            "example": "در همین شبیه‌ساز: در مرورگر یک تب دیگر آدرس /t و /diag و /evt را باز کن بدون ورود — همان داده‌ای را می‌بینی که پنل بعد از ورود نشان می‌دهد؛ و /clock بدون ورود جواب ok می‌دهد (در شبیه‌ساز هم عمداً همین رفتار بازتولید شده تا ببینی).",
            "fix": "بررسی نشست برای مسیرهای خواندن حساس (دانلود و عیب‌ها)، تأخیر فزاینده روی ورود، حداقل رمز ۸، و ست‌کردن ساعت فقط با ورود یا با بازهٔ مجاز.",
        },
        {
            "id": 6, "sev": "medium", "proof": "measured",
            "title": "روی فلش ۶۴ کیلوبایتی، سه ماه جا می‌شود؛ بودجه هم از خود فلش حساب می‌شود",
            "summary": "بودجهٔ ثابت ۱۲۰ کیلوبایتی از کل فلش ۶۴ کیلوبایتی بزرگ‌تر بود، پس تریم هرگز کار نمی‌کرد. حالا بودجه = کل فلش منهای ۲۰ کیلوبایتِ فایل‌های دیگر (روی ۶۴ کیلوبایت یعنی ۴۴ کیلوبایت)، و نمودارها هم فقط تغییر هر نمونه را ذخیره می‌کنند.",
            "example": "۹۰ روز شبیه‌سازی‌شده: تاریخچه ۲۵٬۶۸۴ بایت + نمودارها ۱٬۴۶۵ بایت (در برابر ۴٬۲۶۰ بایت JSON) + بقیهٔ فایل‌ها ۸٬۲۶۹ بایت = ۳۳٬۹۵۳ بایت از ۶۵٬۵۳۶ (۵۲٪).",
            "fix": "برای روزهای عادی (۱۴ ردیف) کاری لازم نیست؛ فقط اگر روزها به سقف ۴۰۰ ردیف نزدیک شدند پارتیشن بزرگ‌تر لازم است.",
        },
        {
            "id": 7, "sev": "high", "proof": "measured",
            "title": "حجم صفحهٔ پنل از سقف خودش گذشته و هیچ‌جا چک نمی‌شود",
            "summary": "سقف ۱۷۵٬۰۰۰ بایت تعریف شده بود و صفحه از آن جلو زده بود. با حذف کارت کاربران، تم روشن و همهٔ ورودی‌های تغییر (پنل فقط‌خواندنی شد) اندازه به ۱۵۴٬۸۴۱ بایت رسید، ولی هنوز هیچ بررسی زمان کامپایل یا تستی جلوی رشد بعدی را نمی‌گیرد.",
            "example": "اندازهٔ بایتِ رشتهٔ فرم‌ور: ۱۵۴٬۸۴۱ بایت (سقف: ۱۷۵٬۰۰۰) — ۲۰٬۱۵۹ بایت جا مانده. پیش از این تغییرها ۱۷۹٬۷۸۹ بایت و در ابتدا ۱۸۲٬۸۳۶ بایت بود.",
            "fix": "یک بررسی کامپایل‌زمان مثل ماژول کالیبراسیون اضافه شود و صفحه واقعاً زیر سقف بیاید یا سقف واقعی‌تر شود.",
        },
        {
            "id": 8, "sev": "medium", "proof": "measured",
            "title": "فقط یک نفر می‌تواند وارد شود",
            "summary": "پنل یک توکن نشست سراسری دارد؛ با ورود ادمین، حتی همان ادمین از گوشی دوم «مشغول» می‌گیرد و کاربر ساده هم تا پایان مهلت ۳۰ دقیقه‌ای نمی‌تواند وارد شود.",
            "example": "ورود ادمین = ۱؛ همان ادمین از دستگاه دوم = −۱ (مشغول)؛ کاربر ساده در همان حال = −۱.",
            "fix": "چند نشست هم‌زمان، یا حداقل ورود دوبارهٔ همان کاربر نشست قبلی را آزاد کند.",
        },
        {
            "id": 9, "sev": "medium", "proof": "code",
            "title": "شمارنده‌های عیب و قطعی برق فقط بالا می‌روند",
            "summary": "شاخهٔ «برگشت شمارندهٔ برد به صفر» خالی است؛ اگر برد شمارنده‌اش را صفر کند، پنل صفر شدن را نمی‌پذیرد و خطاهای قدیمی تا پاک‌سازی دستی می‌مانند.",
            "example": "در کد، شرط «تعداد جدید صفر است و پنل چیزی دارد» بدنهٔ خالی دارد؛ تنها راه پاک شدن، دکمهٔ پاک‌سازی است که پرچم جدا می‌فرستد.",
            "fix": "یا کاهش شمارنده پذیرفته شود، یا «تاریخچهٔ محلی» از «شمارندهٔ برد» جدا و در متن هم مشخص شود.",
        },
        {
            "id": 10, "sev": "medium", "proof": "code",
            "title": "مقایسهٔ امضای رمزنگاری با حافظهٔ مقدارنگرفته",
            "summary": "اگر محتوای هگز یک فایل ذخیره‌شده خراب باشد، تابع امضا پیش از پایان کار برمی‌گردد و بافر امضا پر نشده می‌ماند؛ بعد همان حافظه با مقدار ذخیره‌شده مقایسه می‌شود (رفتار تعریف‌نشده و خلاف قاعدهٔ MISRA).",
            "example": "در مسیر باز شدن فایل کاربران/وای‌فای، اگر یک جفت کاراکتر هگز نامعتبر باشد، خروجی تابع امضا کامل نوشته نمی‌شود ولی مقایسهٔ ۱۶ بایتی انجام می‌شود.",
            "fix": "تابع امضا در خطا هم بافر را صفر کند و وضعیت خطا برگرداند تا مقایسه انجام نشود.",
        },
        {
            "id": 11, "sev": "medium", "proof": "code",
            "title": "فریم نیمه‌کاره می‌تواند پارسر را معطل کند",
            "summary": "اگر وسط یک فریم یک بایت گم شود، پارسر تا رسیدن به طول اعلام‌شده منتظر می‌ماند و تا آن موقع فریم‌های سالم بعدی را به‌عنوان ادامهٔ همان فریم می‌خورد. تایم‌اوت «فریم نیمه‌کاره» وجود ندارد.",
            "example": "بایت گم‌شده + طول اعلام‌شدهٔ ۵۱۲ → پارسر در حالت انتظارِ بدنه می‌ماند تا ۵۱۲ بایت برسد؛ در این فاصله دادهٔ زنده از دست می‌رود.",
            "fix": "تایم‌اوت کوتاه برای هر فریم (مثلاً ۲۰۰ میلی‌ثانیه) و برگشت به حالت جست‌وجوی شروع فریم.",
        },
        {
            "id": 12, "sev": "medium", "proof": "code",
            "title": "رمزنگاری فایل‌ها در عمل پنهان‌سازی است",
            "summary": "کلید رمزنگاری از نمک ثابت داخل کد + شناسهٔ تراشه ساخته می‌شود، و رمزها با یک دور SHA-256 و یک نمک ثابت مشترک بین همهٔ دستگاه‌ها ذخیره می‌شوند. هر کس فلش را بخواند یا نسخهٔ پشتیبان فایل‌ها را داشته باشد، می‌تواند رمزها را برگرداند.",
            "example": "کلید = SHA256(«ChangeOver_FS_2026_v1» + شناسه تراشه)؛ رمز ذخیره‌شده = SHA256(«ChangeOver2026_Salt_» + رمز) بدون نمک اختصاصی هر کاربر.",
            "fix": "حداقل چند هزار دور کشش کلید با نمک تصادفی برای هر کاربر، یا اگر سطح امنیت همین است، در مستندات صریح گفته شود.",
        },
    ]
SEV_LABEL = {"critical": "بحرانی", "high": "مهم", "medium": "متوسط"}
PROOF_LABEL = {"measured": "اندازه‌گیری‌شده", "code": "از خواندن کد"}
# ==================== HTML: lab page ====================
LAB_CSS = """
:root { color-scheme: dark; }
* { box-sizing: border-box; }
body { margin:0; background:#0b1220; color:#e6edf7;
  font:14px/1.9 Tahoma, Vazirmatn, sans-serif; }
a { color:#7dd3fc; }
header { padding:22px 26px 10px; }
h1 { margin:0 0 6px; font-size:20px; }
.sub { color:#94a3b8; font-size:13px; max-width:900px; }
.wrap { display:grid; gap:14px; padding:16px 26px 60px; max-width:1100px; }
.card { background:#111a2e; border:1px solid #1f2b45; border-radius:14px; padding:16px 18px; }
.card h2 { margin:0 0 10px; font-size:15px; display:flex; gap:10px; align-items:center; flex-wrap:wrap; }
.chip { font-size:11px; padding:2px 9px; border-radius:999px; border:1px solid; white-space:nowrap; }
.c-critical { color:#ffb4b4; border-color:#7f1d1d; background:#3b0d0d; }
.c-high { color:#ffd08a; border-color:#7c4a03; background:#3a2404; }
.c-medium { color:#bfe0ff; border-color:#1e3a5f; background:#0e2238; }
.c-proof { color:#a7f3d0; border-color:#065f46; background:#04291f; }
.c-code { color:#cbd5e1; border-color:#334155; background:#151f31; }
p { margin:6px 0; }
.lbl { color:#94a3b8; font-size:12px; display:block; margin-top:10px; }
pre { background:#0a1020; border:1px solid #1f2b45; border-radius:10px;
  padding:10px 12px; overflow:auto; direction:ltr; text-align:left;
  font:12px/1.7 ui-monospace, Consolas, monospace; color:#cfe3ff; }
.fix { border-inline-start:3px solid #22c55e; padding-inline-start:10px; }
button { font:inherit; background:#1d4ed8; color:#fff; border:0; border-radius:10px;
  padding:8px 14px; cursor:pointer; }
button:hover { background:#2563eb; }
button.ghost { background:#1e293b; }
.row { display:flex; gap:10px; flex-wrap:wrap; align-items:center; }
.note { color:#94a3b8; font-size:12px; }
#out { min-height:60px; white-space:pre-wrap; }
"""
def render_lab_page():
    cards = []
    for f in findings_data():
        cards.append(
            '<section class="card" id="f%d">'
            '<h2>%d. %s'
            '<span class="chip c-%s">%s</span>'
            '<span class="chip %s">%s</span></h2>'
            '<span class="lbl">\u062e\u0644\u0627\u0635\u0647</span><p>%s</p>'
            '<span class="lbl">\u0645\u062b\u0627\u0644 \u0648\u0627\u0642\u0639\u06cc</span><p>%s</p>'
            '<span class="lbl">\u067e\u06cc\u0634\u0646\u0647\u0627\u062f</span>'
            '<p class="fix">%s</p></section>'
            % (f["id"], f["id"], f["title"], f["sev"], SEV_LABEL[f["sev"]],
               "c-proof" if f["proof"] == "measured" else "c-code",
               PROOF_LABEL[f["proof"]], f["summary"], f["example"], f["fix"]))
    return (
        '<!doctype html><html lang="fa" dir="rtl"><head><meta charset="utf-8">'
        '<meta name="viewport" content="width=device-width,initial-scale=1">'
        '<title>\u06cc\u0627\u0641\u062a\u0647\u200c\u0647\u0627\u06cc \u067e\u0646\u0644 ESP</title>'
        '<style>' + LAB_CSS + '</style></head><body>'
        '<header><h1>\u06cc\u0627\u0641\u062a\u0647\u200c\u0647\u0627\u06cc \u067e\u0646\u0644 \u06a9\u0627\u0631\u0628\u0631\u06cc ESP</h1>'
        '<div class="sub">\u062f\u0648\u0627\u0632\u062f\u0647 \u0645\u0648\u0631\u062f\u060c '
        '\u0647\u0631 \u06a9\u062f\u0627\u0645 \u0628\u0627 \u06cc\u06a9 \u0645\u062b\u0627\u0644 \u0648 \u06cc\u06a9 \u067e\u06cc\u0634\u0646\u0647\u0627\u062f. '
        '\u0628\u0631\u0686\u0633\u0628 \u00ab\u0627\u0646\u062f\u0627\u0632\u0647\u200c\u06af\u06cc\u0631\u06cc\u200c\u0634\u062f\u0647\u00bb '
        '\u06cc\u0639\u0646\u06cc \u062e\u0631\u0648\u062c\u06cc \u0647\u0627\u0631\u0646\u0633 \u062e\u0648\u062f \u067e\u0631\u0648\u0698\u0647 \u0627\u0633\u062a \u0648 \u067e\u0627\u06cc\u06cc\u0646 \u0645\u06cc\u200c\u062a\u0648\u0627\u0646\u06cc '
        '\u0645\u062c\u062f\u062f\u0627\u064b \u0627\u062c\u0631\u0627\u0634 \u06a9\u0646\u06cc. '
        '<a href="/">\u0628\u0627\u0632\u06af\u0634\u062a \u0628\u0647 \u067e\u0646\u0644</a></div></header>'
        '<div class="wrap">'
        '<section class="card" id="now"><h2>وضعیت همین حالا در این نسخه</h2>'
        '<p>پنل فقط‌خواندنی است: هیچ دکمه یا ورودی‌ای برای تغییر در صفحه نیست. تغییر رمز، وای‌فای، ساعت، '
        'پاک‌کردن قفل و تاریخچه از مرورگر ممکن نیست و مسیرهایشان در فرم‌ور پشت رمز ادمین مانده‌اند.</p>'
        '<p>فهرست لاگ فقط پیام کوتاه هر رخداد را نشان می‌دهد (مثل «خطا: اندازه‌گیری + باتری فرسوده»)؛ '
        'شماره‌ها و جزئیات همچنان در فایل همان روز ذخیره می‌شوند ولی نمایش داده نمی‌شوند.</p>'
        '<p>تنها کاربر پنل <b>admin</b> است؛ مسیرهای افزودن/حذف کاربر حذف شده و فایل چندکاربری قدیمی روی برد فقط admin را نگه می‌دارد. '
        'رمز وای‌فای ذخیره‌شده بدون ورود مدیر فرستاده نمی‌شود.</p></section>'
        + "".join(cards) +
        '<section class="card" id="tools"><h2>ابزار شیمیولیتور</h2>'
        '<p>بدون ورود همین آدرس‌ها را باز کن (ایراد ۵): '
        '<a href="/t" target="_blank">/t</a> · '
        '<a href="/diag" target="_blank">/diag</a> · '
        '<a href="/charts?range=1d" target="_blank">/charts</a> · '
        '<a href="/evt" target="_blank">/evt</a> · '
        '<a href="/evt/dl" target="_blank">/evt/dl</a></p>'
        '<div class="row"><button class="ghost" onclick="single(true)">'
        'روشن کردن قفل نشست تکی (ایراد ۸)</button>'
        '<button class="ghost" onclick="single(false)">خاموش کردن</button>'
        '<button class="ghost" onclick="resetSess()">آزاد کردن نشست</button>'
        '<span class="note" id="toolMsg"></span></div></section>'
        '<section class="card" id="harness"><h2>\u0627\u062c\u0631\u0627\u06cc \u0647\u0627\u0631\u0646\u0633 \u0631\u0648\u06cc \u06a9\u062f \u0648\u0627\u0642\u0639\u06cc</h2>'
        '<p>\u0647\u0645\u06cc\u0646 \u0647\u062f\u0631\u0647\u0627\u06cc \u067e\u0646\u0644 \u0628\u0627 \u0634\u06cc\u0645\u200c\u0647\u0627\u06cc \u0645\u0648\u062c\u0648\u062f '
        '\u06a9\u0627\u0645\u067e\u0627\u06cc\u0644 \u0648 \u0627\u062c\u0631\u0627 \u0645\u06cc\u200c\u0634\u0648\u062f (\u0628\u0627\u0631 \u0627\u0648\u0644 \u06a9\u0645\u06cc \u0637\u0648\u0644 \u0645\u06cc\u200c\u06a9\u0634\u062f).</p>'
        '<div class="row"><button onclick="runHarness()">\u0627\u062c\u0631\u0627</button>'
        '<span class="note">\u0647\u06cc\u0686 \u0641\u0627\u06cc\u0644\u06cc \u062f\u0631 \u067e\u0648\u0634\u0647\u0654 \u067e\u0646\u0644 \u062a\u063a\u06cc\u06cc\u0631 \u0646\u0645\u06cc\u200c\u06a9\u0646\u062f\u061b '
        '\u062e\u0631\u0648\u062c\u06cc \u062e\u0627\u0645 \u0627\u0633\u062a.</span></div>'
        '<pre id="out">-</pre></section>'
        '</div><script>'
        'async function single(on){const r=await fetch("/lab/api/single?on="+(on?1:0),{method:"POST"});'
        'const j=await r.json();document.getElementById("toolMsg").textContent='
        'j.single?"\u0642\u0641\u0644 \u062aک\u06cc \u0631وش\u0646 \u0634\u062f: \u0628ا\u0631 \u062fو\u0645 \u0645ی\u200c\u06af\u06cc\u0631ی \u0645ش\u063a\u0648\u0644":"\u0642\u0641\u0644 \u062aک\u06cc \u062eا\u0645\u0648ش \u0634\u062f";}'
        'async function resetSess(){await fetch("/lab/api/reset",{method:"POST"});document.getElementById("toolMsg").textContent="\u0646\u0634\u0633\u062a \u0622\u0632\u0627\u062f \u0634\u062f";}'
        'async function runHarness(){const o=document.getElementById("out");'
        'o.textContent="\\u062f\u0631 \u062d\u0627\u0644 \u06a9\u0627\u0645\u067e\u0627\u06cc\u0644...";'
        'try{const r=await fetch("/lab/harness",{method:"POST"});'
        'o.textContent=await r.text();}catch(e){o.textContent="error: "+e;}}'
        '</script></body></html>'
    )
def render_findings_md():
    lines = ["# \u06cc\u0627\u0641\u062a\u0647\u200c\u0647\u0627\u06cc \u067e\u0646\u0644 \u06a9\u0627\u0631\u0628\u0631\u06cc ESP", ""]
    for f in findings_data():
        lines.append("## %d. %s" % (f["id"], f["title"]))
        lines.append("")
        lines.append("- **\u0634\u062f\u062a:** %s \u00b7 **\u0645\u062f\u0631\u06a9:** %s"
                     % (SEV_LABEL[f["sev"]], PROOF_LABEL[f["proof"]]))
        lines.append("- **\u062e\u0644\u0627\u0635\u0647:** %s" % f["summary"])
        lines.append("- **\u0645\u062b\u0627\u0644 \u0648\u0627\u0642\u0639\u06cc:** %s" % f["example"])
        lines.append("- **\u067e\u06cc\u0634\u0646\u0647\u0627\u062f:** %s" % f["fix"])
        lines.append("")
    return "\n".join(lines)
# ==================== harness ====================
HARNESS_LOCK = threading.Lock()
HARNESS_LAST = {"text": ""}
def build_and_run_harness():
    """Compile the probe against the real panel headers and return its output."""
    with HARNESS_LOCK:
        test_text = open(TESTER_SOURCE, encoding="utf-8").read().splitlines()
        try:
            start = next(i for i, l in enumerate(test_text) if l.startswith('#include "stub_arduino.h"'))
            stop = next(i for i, l in enumerate(test_text) if l.startswith("static uint32_t UINT32_T__G__Checks"))
        except StopIteration:
            return "harness: the stub block of host_test_latch.cpp was not found"
        stub_block = "\n".join(test_text[start:stop])
        probe_body = open(PROBE_SOURCE, encoding="utf-8").read()
        work = tempfile.mkdtemp(prefix=".lab_build_", dir=SIM_DIR)
        try:
            source = os.path.join(work, "probe.cpp")
            binary = os.path.join(work, "probe")
            with open(source, "w", encoding="utf-8") as handle:
                handle.write(stub_block + "\n" + probe_body)
            build = subprocess.run(
                ["g++", "-std=gnu++17", "-Wall", "-Wextra", "-Wno-unused-function",
                 "-DPANEL_LITERAL_BYTES=%d" % panel_literal_bytes(),
                 "-Wno-unused-variable", "-fsanitize=address,undefined",
                 "-fno-omit-frame-pointer", "-g",
                 "-I", os.path.join(SIM_DIR, "stubinc"), "-I", SIM_DIR,
                 "-o", binary, source],
                capture_output=True, text=True, timeout=300)
            if build.returncode != 0:
                return "BUILD FAILED\n" + build.stderr[-4000:]
            run = subprocess.run([binary], capture_output=True, text=True, timeout=120,
                                 env=dict(os.environ, ASAN_OPTIONS="detect_leaks=0",
                                          UBSAN_OPTIONS="print_stacktrace=1"))
            text = run.stdout + ("\n" + run.stderr if run.stderr.strip() else "")
            HARNESS_LAST["text"] = text
            return text or "(no output)"
        except subprocess.TimeoutExpired:
            return "harness: timeout"
        finally:
            shutil.rmtree(work, ignore_errors=True)
# ==================== HTTP ====================
def json_bytes(payload, status=200):
    return status, "application/json", json.dumps(payload).encode("utf-8")
def text_bytes(text, status=200, mime="text/plain; charset=utf-8"):
    return status, mime, text.encode("utf-8")
class Handler(BaseHTTPRequestHandler):
    server_version = "PanelLab"
    protocol_version = "HTTP/1.1"
    def log_message(self, fmt, *args):
        return
    def body_args(self):
        length = int(self.headers.get("Content-Length") or 0)
        raw = self.rfile.read(length) if length else b""
        args = {}
        if not raw:
            return args
        text = raw.decode("utf-8", "replace")
        try:
            parsed = json.loads(text)
            if isinstance(parsed, dict):
                return {k: str(v) for k, v in parsed.items()}
        except ValueError:
            pass
        for key, value in urllib.parse.parse_qsl(text):
            args[key] = value
        return args
    def do_GET(self):
        self.route("GET")
    def do_POST(self):
        self.route("POST")
    def session_ok(self):
        # مثل خود برد: پس از خروج یا پایان نشست، توکن پاک می‌شود و کوکی قدیمی
        # دیگر پذیرفته نیست (وگرنه پس از «خروج» هم کارهای مدیر اجرا می‌شد).
        if BOARD.session is None:
            return False
        if time.time() - BOARD.session_start > SESSION_TIMEOUT_S:
            BOARD.session = None
            return False
        token = self.headers.get("X-Admin-Token")
        if token:
            valid = token == SESSION_TOKEN
            if valid and self.command == "POST":
                BOARD.session_start = time.time()
            return valid
        cookie = self.headers.get("Cookie") or ""
        for part in cookie.split(";"):
            name, _, value = part.strip().partition("=")
            if name == SESSION_COOKIE and value == SESSION_TOKEN:
                if self.command == "POST":
                    BOARD.session_start = time.time()
                return True
        return False
    def send(self, result):
        status, mime, payload = result
        self.send_response(status)
        self.send_header("Content-Type", mime)
        self.send_header("Content-Length", str(len(payload)))
        self.send_header("Cache-Control", "no-store")
        for key, value in getattr(self, "extra_headers", []):
            self.send_header(key, value)
        self.extra_headers = []
        self.end_headers()
        self.wfile.write(payload)
    def route(self, method):
        parsed = urllib.parse.urlparse(self.path)
        path = parsed.path
        query = dict(urllib.parse.parse_qsl(parsed.query))
        args = dict(query)
        if method == "POST":
            args.update(self.body_args())
        self.extra_headers = []
        BOARD.advance()
        if path == "/":
            html = load_preview_html()
            return self.send(text_bytes(html, mime="text/html; charset=utf-8"))
        if path == "/pack.js" and method == "GET":
            return self.send(text_bytes(load_pack_js(), mime="application/javascript; charset=utf-8"))
        if path == "/pack" and method == "GET":
            record = BOARD.pack_review
            origin = record if record["at"] else BOARD.work_period
            upper = BOARD.charge_counts[0] - origin["upper"]
            lower = BOARD.charge_counts[1] - origin["lower"]
            valid = upper >= 0 and lower >= 0
            count = max(upper, lower) if valid else 0
            progress = min(1000, count * 1000 // record["limit"]) if record["limit"] else 0
            state = 1 if not valid else 2 if not record["limit"] else 5 if progress >= 1000 else 4 if progress >= 800 else 3
            return self.send(json_bytes(dict(valid=int(valid), state=state, count=count, progress=progress, replaced=int(bool(record["at"])))))
        if path == "/work/reset" and method == "POST":
            if not self.session_ok():
                return self.send(json_bytes({"ok": 0, "e": "admin"}, 403))
            if args.get("confirm") != "START_WORK_PERIOD":
                return self.send(json_bytes({"ok": 0, "e": "confirm"}, 400))
            if args.get("revision") != str(BOARD.work_period["revision"]):
                return self.send(json_bytes({"ok": 0, "e": "revision"}, 409))
            BOARD.work_period.update(charge=BOARD.total_charge_s, uptime=BOARD.board_uptime,
                                     revision=BOARD.work_period["revision"]+1)
            return self.send(json_bytes({"ok": 1}))
        if path in ("/pack/settings", "/pack/replace"):
            if not self.session_ok():
                return self.send(json_bytes({"ok": 0, "e": "admin"}, 403))
            record = BOARD.pack_review
            if method == "POST":
                if args.get("revision") != str(record["revision"]):
                    return self.send(json_bytes({"ok": 0, "e": "revision"}, 409))
                if path == "/pack/replace":
                    if args.get("confirm") != "REPLACE_PACK":
                        return self.send(json_bytes({"ok": 0, "e": "confirm"}, 400))
                    record.update(upper=BOARD.charge_counts[0], lower=BOARD.charge_counts[1], at=BOARD.board_time + BOARD.tick, revision=record["revision"] + 1)
                else:
                    value = args.get("limit", "")
                    if not re.fullmatch(r"0|[1-9][0-9]{0,5}", value) or int(value) > 100000:
                        return self.send(json_bytes({"ok": 0, "e": "limit"}, 400))
                    if record["limit"] != int(value):
                        record.update(limit=int(value), revision=record["revision"] + 1)
            elif method != "GET" or path != "/pack/settings":
                return self.send(json_bytes({"ok": 0}, 405))
            return self.send(json_bytes(dict(ok=1, invalid=0, limit=record["limit"], at=record["at"], revision=record["revision"])))
        if path == "/calendar.js" and method == "GET":
            return self.send(text_bytes(load_calendar_js(), mime="application/javascript; charset=utf-8"))
        if path == "/about.js" and method == "GET":
            return self.send(text_bytes(load_about_script(), mime="application/javascript; charset=utf-8"))
        if path == "/about" and method == "GET":
            return self.send(text_bytes(load_about_json(), mime="application/json; charset=utf-8"))
        if path == "/lab":
            return self.send(text_bytes(render_lab_page(), mime="text/html; charset=utf-8"))
        if path == "/lab/api/single":
            BOARD.single_session = args.get("on", "0") == "1"
            return self.send(json_bytes({"ok": 1, "single": BOARD.single_session}))
        if path == "/lab/api/reset":
            BOARD.session = None
            self.extra_headers.append((
                "Set-Cookie", "%s=; Path=/; HttpOnly; Max-Age=0" % SESSION_COOKIE))
            return self.send(json_bytes({"ok": 1}))
        if path == "/lab/harness" and method == "POST":
            return self.send(text_bytes(build_and_run_harness()))
        if path == "/favicon.ico":
            return self.send((204, "text/plain", b""))
        if path == "/t":
            return self.send(json_bytes(BOARD.telemetry()))
        if path == "/charts":
            rng = args.get("range", "1d")
            data = BOARD.chart.get(rng) or BOARD.chart["1d"]
            return self.send(json_bytes({
                "range": rng, "count": len(data),
                "pct": [d["pct"] for d in data],
                "vin": [d["vin"] for d in data],
                "vpack": [d["vpack"] for d in data],
                "time": [d["time"] for d in data],
            }))
        if path == "/diag":
            return self.send(json_bytes({
                "valid": 1, "workPeriod": BOARD.work_public(), "totalChargeSec": BOARD.total_charge_s,
                "chargeCount": BOARD.charge_count,
                "chargeCountCh1": BOARD.charge_counts[0], "chargeCountCh2": BOARD.charge_counts[1],
                "chargeSecCh1": BOARD.charge_secs[0], "chargeSecCh2": BOARD.charge_secs[1],
                "uptimeSec": BOARD.board_uptime, "resetCount": BOARD.reset_count,
                "boardTime": BOARD.board_time + BOARD.tick, "panelTime": BOARD.board_time + BOARD.tick,
                "timeOk": 1, "errCount": len(BOARD.errors),
                "powerCount": len(BOARD.power),
                "errors": BOARD.errors, "power": BOARD.power,
                "chargeHistory": BOARD.charge_history,
            }))
        if path == "/login" and method == "POST":
            user = args.get("user", "")
            password = args.get("pass", "")
            found = next((u for u in BOARD.users if u["name"] == user and u["pass"] == password), None)
            if found is None:
                return self.send(json_bytes({"ok": 0, "e": "wrong"}, 401))
            owner = self.session_ok()
            if BOARD.single_session and BOARD.session and found["role"] <= BOARD.session["role"] and not owner:
                return self.send(json_bytes({"ok": 0, "e": "busy",
                                             "msg": "\u06cc\u06a9 \u0648\u0631\u0648\u062f \u0641\u0639\u0627\u0644 \u0627\u0633\u062a"}, 409))
            BOARD.session = {"user": found["name"], "role": found["role"]}
            BOARD.session_start = time.time()
            self.extra_headers.append((
                "Set-Cookie",
                "%s=%s; Path=/; HttpOnly; SameSite=Strict"
                % (SESSION_COOKIE, SESSION_TOKEN)))
            return self.send(json_bytes({"ok": 1, "user": found["name"], "role": found["role"], "token": SESSION_TOKEN}))
        if path == "/logout":
            if self.session_ok():
                BOARD.session = None
            self.extra_headers.append((
                "Set-Cookie", "%s=; Path=/; HttpOnly; Max-Age=0" % SESSION_COOKIE))
            return self.send(json_bytes({"ok": 1}))
        if path == "/wifi" and method == "GET":
            # the saved password never leaves the board
            return self.send(json_bytes({"ssid": BOARD.wifi["ssid"], "passSet": 1}))
        if path in ("/wifi", "/setwifi") and method == "POST":
            if not self.session_ok():
                return self.send(json_bytes({"ok": 0, "e": "admin"}, 403))
            BOARD.wifi = {"ssid": args.get("ssid", BOARD.wifi["ssid"]),
                          "pass": args.get("pass", BOARD.wifi["pass"])}
            return self.send(json_bytes({"ok": 1, "reboot": 1}))
        if path == "/latch":
            return self.send(json_bytes(dict(BOARD.latch, ok=1)))
        if path == "/latch/reset" and method == "POST":
            if not self.session_ok():
                return self.send(json_bytes({"ok": 0, "e": "admin"}, 403))
            # مثل خود برد: بدون n (یا n بیرون از ۵/۶/۸) درخواست رد می‌شود.
            n = str(args.get("n", ""))
            if n not in ("5", "6", "8"):
                return self.send(json_bytes({"ok": 0, "e": "reset", "allowed": [5, 6, 8]}, 400))
            if n == "5":
                BOARD.latch["rep"] += 1
                BOARD.latch["val"] = 0
                BOARD.latch["known"] = 1
            return self.send(json_bytes({"ok": 1, "n": int(n)}))
        if path == "/clock" and method == "POST":
            has_sec = "sec" in args
            if not has_sec and not self.session_ok():
                return self.send(json_bytes({"ok": 0, "e": "admin"}, 403))
            try:
                sec = int(args["sec"]) if has_sec else 0
                tz = int(args.get("tz", "0"))
                if (has_sec and not 1600000000 <= sec <= 2147483647) or not -50400 <= tz <= 50400:
                    raise ValueError("time")
            except ValueError:
                return self.send(json_bytes({"ok": 0, "e": "time"}, 400))
            if has_sec:
                BOARD.board_time = sec - BOARD.tick
            return self.send(json_bytes({"ok": int(has_sec), "sec": BOARD.board_time + BOARD.tick}))
        if path == "/time" and method == "POST":
            if not self.session_ok():
                return self.send(json_bytes({"ok": 0, "e": "admin"}, 403))
            return self.send(json_bytes({"ok": 1}))
        if path == "/clear" and method == "POST":
            if not self.session_ok():
                return self.send(json_bytes({"ok": 0, "e": "admin"}, 403))
            return self.send(json_bytes({"ok": 1}))
        if path == "/evt":
            return self.send(text_bytes(self.event_text(args.get("day")),
                                        mime="text/plain; charset=utf-8"))
        if path == "/evt/days":
            days = sorted(BOARD.rows.keys())
            return self.send(text_bytes(" ".join(days[-BOARD.MAX_DAYS:])))
        if path == "/evt/dl":
            if args.get("all") not in (None, "", "0"):
                return self.send(text_bytes(self.event_text_all(),
                                            mime="text/csv; charset=utf-8"))
            return self.send(text_bytes(self.event_text(args.get("day")),
                                        mime="text/csv; charset=utf-8"))
        if path == "/evt/fs":
            sizes = [(d, BOARD.encoded_day_bytes(rows))
                     for d, rows in sorted(BOARD.rows.items())]
            used = sum(size for _day, size in sizes)
            files = [{"name": "/evt-%s.csv" % d, "size": size} for d, size in sizes]
            extra = [("/users.json", 180), ("/wifi.json", 120),
                     ("/time.json", 42), ("/params.json", 2040),
                     ("/diag.json", 1180),
                     ("/charts.bin", BOARD.chart_file_bytes()),
                     ("/charts.jrn", 0),  # seeded fixture is a full checkpoint
                     ("/charge_hist.json", 2 + len(BOARD.charge_history) * 36)]
            for name, size in extra:
                if name not in BOARD.deleted_files:
                    used += size
                    if self.session_ok() and BOARD.session.get("role") == 1:
                        files.append({"name": name, "size": size})
            offset_text = args.get("offset", "0")
            if not re.fullmatch(r"[0-9]+", offset_text) or int(offset_text) > 65535:
                return self.send(json_bytes({"ok": 0, "e": "offset"}, 400))
            offset = int(offset_text)
            count = len(files)
            page = files[offset:offset + 32]
            next_offset = offset + len(page)
            return self.send(json_bytes({"fs": 1, "mountFail": 0, "total": 65536,
                                         "used": used, "reclaimed": BOARD.reclaimed,
                                         "files": page, "fileBytes": used, "count": count,
                                         "next": next_offset if next_offset < count else -1,
                                         "more": max(0, count - next_offset), "free": max(0, 65536 - used)}))
        if path == "/evt/file" and method == "POST":
            if not self.session_ok() or BOARD.session.get("role") != 1:
                return self.send(json_bytes({"ok": 0, "e": "admin"}, 403))
            name = args.get("name", "")
            if name in {"/pack_review.txt", "/pack_review.txt.tmp", "/work_period.txt", "/work_period.txt.tmp"}:
                return self.send(json_bytes({"ok": 0, "e": "protected"}, 409))
            if (len(name.encode()) > 255 or not re.fullmatch(r"/[^/\\\x00-\x1f]+", name)
                    or name in ("/.", "/..")):
                return self.send(json_bytes({"ok": 0, "e": "path"}, 400))
            match = re.fullmatch(r"/evt-([0-9]{8})\.csv", name)
            if match and match[1] in BOARD.rows:
                del BOARD.rows[match[1]]
            elif name in {"/users.json", "/wifi.json", "/time.json", "/params.json", "/diag.json", "/charts.bin", "/charts.jrn", "/charge_hist.json"} and name not in BOARD.deleted_files:
                BOARD.deleted_files.add(name)
            else:
                return self.send(json_bytes({"ok": 0, "e": "missing"}, 404))
            return self.send(json_bytes({"ok": 1}))
        if path == "/factory/reset" and method == "POST":
            if not self.session_ok():
                return self.send(json_bytes({"ok": 0, "e": "admin"}, 403))
            if args.get("confirm") != "ERASE_ESP":
                return self.send(json_bytes({"ok": 0, "e": "confirm"}, 400))
            # Erase panel state only; live board values and calibration stay untouched.
            BOARD.rows = {}
            BOARD.deleted_files.clear()
            BOARD.pack_review = dict(limit=PACK_DEFAULT_LIMIT, upper=0, lower=0, at=0, revision=0)
            BOARD.panel_origin()
            BOARD.errors = []
            BOARD.power = []
            BOARD.charge_history = []
            BOARD.chart = {key: [] for key in BOARD.chart}
            BOARD.chart_buckets = []
            BOARD.users = [{"name": "admin", "role": 1, "pass": "admin"}]
            BOARD.wifi = {"ssid": "changeover_userpannel", "pass": "123456789"}
            BOARD.theme = 0
            BOARD.session = None
            BOARD.session_start = 0.0
            return self.send(json_bytes({"ok": 1, "erased": 1, "restart": 1}))
        if path in ("/evt/clr", "/evt/format") and method == "POST":
            if not self.session_ok():
                return self.send(json_bytes({"ok": 0, "e": "admin"}, 403))
            BOARD.rows = {}
            if path == "/evt/format":
                BOARD.deleted_files.clear()
                BOARD.errors = []
                BOARD.power = []
                BOARD.charge_history = []
                BOARD.chart = {key: [] for key in BOARD.chart}
                BOARD.chart_buckets = []
                return self.send(text_bytes("ok"))
            return self.send(json_bytes({"ok": 1, "removed": 1, "freed": 1024}))
        if path == "/evt/snap" and method == "POST":
            if not self.session_ok():
                return self.send(json_bytes({"ok": 0, "e": "admin"}, 403))
            BOARD.rows.setdefault(BOARD.today(), []).append(
                BOARD.row(int(time.time()), 0, 6))
            return self.send(json_bytes({"ok": 1}))
        return self.send(json_bytes({"ok": 0, "e": "unknown", "path": path}, 404))
    def event_text_all(self):
        """Every stored day behind one legend, oldest first (mirrors /evt/dl?all=1)."""
        one = self.event_text(BOARD.today())
        header = "".join(line + "\n" for line in one.splitlines() if line.startswith("#"))
        rows = []
        for day in sorted(BOARD.rows):
            rows.extend(BOARD.rows[day])
        return header + "\n".join(rows) + "\n"
    def event_text(self, day):
        header = (
            "# \u062a\u0627\u0631\u06cc\u062e\u0686\u0647\u0654 \u0648\u0636\u0639\u06cc\u062a / state history\n"
            "# epoch,uptime_s,change_bits,note,mains,fl,chg1,chg2,fault_mask,flags2,"
            "vlow_mv,vhigh_mv,dead_mask,vin_mv,i1_ma,i2_ma,"
            "duty1_permille,duty2_permille\n")
        chosen = day if day and day in BOARD.rows else BOARD.today()
        rows = BOARD.rows.get(chosen) or []
        return header + "\n".join(rows[-40:]) + "\n"
def main(argv):
    if "--export" in argv:
        with open(FINDINGS_MD, "w", encoding="utf-8") as handle:
            handle.write(render_findings_md())
        print("written:", FINDINGS_MD)
        return 0
    port = 8090
    if "--port" in argv:
        port = int(argv[argv.index("--port") + 1])
    server = ThreadingHTTPServer(("0.0.0.0", port), Handler)
    print("panel lab on http://0.0.0.0:%d  (panel: / , findings: /lab)" % port)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass
    return 0
if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
