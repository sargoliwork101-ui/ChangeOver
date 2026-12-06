/**
 * @file    Firmware/Modules/Ui/Tester/README.md
 * @brief   [EN] What the Ui module's test tool is, why it exists and how to run it.
 *          [FA] ابزار تست ماژول UI: چیست، چرا نوشته شد و چطور اجرا می‌شود.
 */

# Ui — Tester / پوشهٔ تست ماژول UI

[EN] Everything in this folder tests **the Ui module only** (LED patterns and
the buzzer). It is kept next to the code it tests so a change to `ui_led.*` /
`ui_buzzer.*` and the test that guards it are never separated.

[FA] هرچه در این پوشه است فقط **ماژول UI** را تست می‌کند (الگوهای LED و بازر).
کنار همان کدی گذاشته شده که تستش می‌کند تا تغییر `ui_led.*`/`ui_buzzer.*` و
تستی که از آن محافظت می‌کند از هم جدا نیفتند.

---

## 1. Files / فایل‌ها

| File | What it is |
|---|---|
| `host_test_ui.py` | Host test for the buzzer duty/period rules and the LED percentage bands |
| `host_test_ui_beep.c` | Host test that compiles the **production** `ui_led.c` + `ui_buzzer.c` and measures how long the buzzer pin stays high on an almost empty pack |
| `run_host_test_ui_beep.sh` | Builds and runs the C test with a stub world (fake kernel clock, GPIO recorder, module faces) |
| `README.md` | This file |

---

## 2. Running it / اجرا

```bash
python3 Firmware/Modules/Ui/Tester/host_test_ui.py
# expected: ALL HOST TESTS PASSED (buzzer + BatteryRun 2%+0/1 + Charging 5% + Full 100/95 + phase)

bash Firmware/Modules/Ui/Tester/run_host_test_ui_beep.sh
# expected: checks: 31, failures: 0  ->  UI BEEP HOST TEST: PASS
```

[EN] The C test is the one that runs the real code: `ui_led.c`, `ui_buzzer.c`
and `rtos_time.c` are compiled for the host against test stubs, driven by a
fake kernel clock at the real 10 ms task tick, while a GPIO recorder measures
how many milliseconds the buzzer pin stayed high and the longest unbroken high
run. It exists because of the 2026-11-20 bench report of an endless beep on an
almost empty pack; see the module README for the three routes that re-armed the
one-shot announcement and the numbers before and after the fix.

[FA] تست C همان است که کد واقعی را اجرا می‌کند: `ui_led.c` و `ui_buzzer.c` و
`rtos_time.c` برای میزبان و با جایگزین‌های آزمایشی وابستگی‌ها کامپایل می‌شوند، با ساعت ساختگی روی همان
تیک ۱۰ میلی‌ثانیه‌ایِ تسک، و یک ثبت‌کنندهٔ GPIO اندازه می‌گیرد که پایهٔ بوق چند
میلی‌ثانیه بالا مانده و طولانی‌ترین بالابودنِ پیوسته چقدر بوده. علت نوشتنش گزارش
۲۰۲۶-۱۱-۲۰ از بوق ممتد روی باتری تقریباً خالی است؛ سه راهِ مسلح‌شدنِ دوبارهٔ
اعلام و عددهای پیش و پس از اصلاح در README ماژول هست.

[EN] It runs on a PC with no board attached. It reads the real constants out of
`../ui_buzzer.h` and `../ui_led.h` (one level up, in the module root) rather
than hard-coding them, so the test follows the firmware when a threshold moves.

[FA] روی PC و بدون برد اجرا می‌شود. ثابت‌ها را از `../ui_buzzer.h` و
`../ui_led.h` (یک سطح بالاتر، در ریشهٔ ماژول) می‌خواند و hard-code نمی‌کند، پس
با جابه‌جا شدن یک آستانه در فرم‌ور، تست هم با آن جابه‌جا می‌شود.

---

## 3. What it covers / چه چیزی را پوشش می‌دهد

| Area | Rule under test |
|---|---|
| Buzzer | duty / period / gap validity, the off and invalid results |
| BatteryRun | the 2 % step, and the 0 % / 1 % edge cases |
| Charging | the 5 % step across the 53..61 band |
| Full | the 100 / 95 latch pair (enter at 100, leave below 95) |
| Phase | LED phase relationship |
| Beep (C, real code) | the empty-pack announcement stays ONE bounded tone: a wobble across a band edge, a missing measurement frame, a compressed 25 V percent map and a direct pattern alternation must not hold the buzzer pin high, while a steady empty pack still sounds exactly 10 s and a real recovery (the pack reading above the whole ladder) still re-arms it. Also holds the band ladder one-way: shedding the Wi-Fi load for 60 s lifts the pack 300 mV, which must NOT quiet the three-beep pattern, because that lift is a load the firmware shed and not a recovered pack |

[EN] The 100/95 pair is the one worth knowing about: **entering** the full face
needs 100 %, **leaving** it needs to drop below 95 %. That gap is deliberate
hysteresis — without it the display flickers between full and not-full on a
pack sitting right at the boundary.

[FA] جفت ۱۰۰/۹۵ ارزش دانستن دارد: **ورود** به حالت پر ۱۰۰٪ می‌خواهد و **خروج**
افت به زیر ۹۵٪. این فاصله عمداً هیسترزیس است — بدون آن، پکی که دقیقاً روی مرز
نشسته باعث چشمک‌زدن نمایش بین پر و ناپر می‌شود.

---

## 4. Limits / محدودیت‌ها

[EN] This is a host test: it checks the **rules**, not the hardware. It cannot
see LED brightness, real buzzer loudness, or RTOS timing. Board behaviour still
has to be confirmed on the bench.

[FA] این تست host است: **قواعد** را می‌سنجد نه سخت‌افزار را. روشنایی واقعی LED،
بلندی واقعی بازر و زمان‌بندی RTOS را نمی‌بیند. رفتار برد باید سر بنچ تأیید شود.
