# ممیزی یکپارچه‌سازی STM32 و پنل‌ها — ۱۰ آبان ۱۴۰۵

> **وضعیت پس از تعیین دامنه توسط کاربر:** اصلاح WIFI-01 فقط در ESP_Calibration نگه داشته شده است؛ [مدرک اصلاح](WIFI_AUTHORITY_FIX.md). تمام تغییرات اخیر ESP_USER (برنامه، تست و راهنما) به وضعیت `b3819f31e` برگردانده شدند و رفتار قبلی آن باقی است. بقیهٔ سند، ممیزی تاریخی پیش از اصلاح است. هارنس کالیبراسیون انتهای سند فقط برای مبنای پیشین است؛ تست دائمی جاری آن `ESP_Calibration/Tester/host_test_wifi_authority.cpp` است. دو خطای سراسری و نیاز به تست برد همچنان باقی‌اند.
## نتیجه و دامنه
مبنای اجرا `a51ee27424ea78a341603620e32c92538648a819` روی `arena/0a2ebaa2-changeover` است. این نوبت کد تولیدی یا تست دائمی را تغییر نمی‌دهد؛ فقط اسناد و نتیجهٔ ممیزی ثبت می‌شوند. انتقال‌های اخیر، مسیرهای تغذیهٔ STM32 و کنترل محلی وای‌فای دو ESP، همگامی پیش‌نمایش، تست‌های موجود و وضعیت مبدأها بررسی شدند؛ این گزارش ممیزی خط‌به‌خط کل مخزن یا تضمین نبود همهٔ خطاها نیست.
**نتیجه:** انتقال ناقص کد در دامنهٔ مقایسه پیدا نشد؛ ولی یک ناهماهنگی واقعی و باز در سیاست محلی رادیوی دو ESP وجود دارد. PASS مجموعه‌های موجود، آن را نفی نمی‌کند. دو گیت سراسری نیز همچنان FAIL هستند.
## یافتهٔ باز WIFI-01 — سیاست محلی ESP با STM32 یکسان نیست
**اولویت پیگیری: بالا برای دسترسی پنل کالیبراسیون روی باتری ضعیف در حالت دستی.**
- مسیر واقعی کاربر: `ESP_USER/simple_link.h:710–754`، تابع `func__Simple_WifiPowerSaveTick`؛ شرط ورودی/حد قطع صفر در ۷۲۱، قفل زیر حد در ۷۲۵، بازگشت `cutoff+2` در ۷۳۱ و خاموشی AP در ۷۵۲. مسیر از `ESP_USER/ESP_USER.ino:105` در حلقه اجرا می‌شود.
- مسیر مشابه کالیبراسیون: `ESP_Calibration/plink_link.h:1324–1372`، تابع `func__Esp_WifiPowerSaveTick`؛ شرط در ۱۳۳۹، بازگشت `cutoff+2` در ۱۳۴۹ و خاموشی AP در ۱۳۷۰. هیچ‌یک در این تصمیم بیت حالت دستی را مستثنا نمی‌کنند.
- سمت STM32: `Firmware/Modules/EspLink/esp_link.c:2884–2935` حالت دستی را استثنای روشن‌ماندن می‌داند؛ بازگشتِ باتری حد زندهٔ `50`، مدت زندهٔ `150` و درصد فعلی ≥ `146` می‌خواهد. در ۲۶۸۵–۲۷۰۵ پنجرهٔ ورودی مستقل از اعتبار دادهٔ باتری و پنجرهٔ باتری وابسته به آن است. بیت حالت دستی `0x20` در `esp_link.h` و ارسال آن در `esp_link.c:1285–1287` تعریف/اعمال می‌شود؛ پس نبود این استثنا در ESP فقط نبود اطلاعات در قرارداد نیست.
### بازتولید مستقل با کد واقعی
هر دو برنامه با هارنس موجود خودشان و بدون تغییر کد تولیدی روی میزبان کامپایل شدند. اعداد کارخانه: نقشهٔ ۲۱۰۰۰..۲۹۰۰۰mV و حد قطع ۲۰٪؛ یک ایستگاه متصل، AP روشن در شروع و بیت‌های اعتبار snapshot/اندازه‌گیری روشن‌اند.
| ورودی کنترل‌شده | نتیجهٔ ESP_USER | نتیجهٔ Calibration |
|---|---|---|
| بدون ورودی، باتری ۲۲۰۰۰mV=۱۲٪، بیت حالت دستی روشن | AP خاموش، قفل بسته | AP خاموش، قفل بسته |
| پس از قطع در ۱۲٪، باتری ۲۲۷۶۰mV=۲۲٪، ۱۰۰ms بعد | AP روشن، قفل باز | AP روشن، قفل باز |
این یک **تفاوت قطعی در تصمیم نرم‌افزاری** است. خاموش‌شدن AP با وجود استثنای دستیِ STM می‌تواند دسترسی پنل را قطع کند؛ اما این هارنس ترکیب فیزیکی دو برد را اجرا نمی‌کند. زود روشن‌شدن AP در هارنس به معنی دورزدن CH_PD خاموش نیست؛ وقتی STM چیپ را بی‌برق کرده باشد ESP کدی اجرا نمی‌کند. بازگشت زودهنگام شبکه، علت عیب بوق یا رفتار فیزیکی دستگاه با این تست اثبات نشده‌اند.
### سابقه و اقدام
`ESP_USER/simple_link.h` عین منبع `20c9c3be` و `ESP_Calibration/plink_link.h` عین مبنای `ad79f5197` است؛ پس این یافته نتیجهٔ واگردانی یا دستکاری ناخواسته در انتقال اخیر نیست. انتقال STM عمداً این دو فایل را تغییر نداده و همگامی کالیبراسیون متن‌محور بوده است.
اصلاح پیشنهادی فقط پس از تأیید کاربر: ابتدا مالکیت تصمیم بین STM و ESP روشن و مسیرهای مشابه هر دو ESP هم‌زمان اصلاح شوند؛ تست مشترک حالت دستی، قفل، دادهٔ معتبر/نامعتبر، حد قطع صفر، ورودی و زمان‌بندی بازگشت لازم است. حذف شتاب‌زدهٔ قفل یا فرض رفع با تغییر متن کافی نیست. فعلاً کد بدون تغییر مانده است.
## کنترل‌های سراسری — همچنان باز
- `tools/check_ai_rules.sh`: **FAIL**؛ ممیزی `tools/audit_consistency.py` در `sec_charge_csv` فایل حذف‌شدهٔ `ESP_USER/index.html` را می‌خواند و `FileNotFoundError` می‌دهد. اجرای بقیهٔ بررسی‌ها نتیجهٔ این خطا را سبز نمی‌کند.
- `tools/check_firmware_syntax.sh`: **FAIL**؛ sweep کامپایل syntax فایل‌های C از مرحلهٔ اول عبور می‌کند و تست‌های کالیبراسیون/UI اجرا می‌شوند؛ سپس `Firmware/Modules/Charger/Tester/host_test_charger.py:1085` با انتظار متنی قدیمی دربارهٔ محل کارت نتیجه در ino متوقف می‌شود. مراحل بعدی در همان گیت اجرا نمی‌شوند؛ runnerهای مستقل زیر جداگانه اجرا شدند.
- هر دو خطا پیش‌تر ثبت شده‌اند. در این ممیزی برای سبزکردن ظاهری تست حذف یا دور زده نشد.
## آزمون‌های تازه
- `ESP_USER/Tester/run_release_tests.sh`: **PASS**، خروج صفر، بدون SKIP؛ میزبان، DOM، مرورگر آفلاین، LittleFS واقعی روی تصویر ۶۴KiB، قطع فرایند هنگام ذخیره و مرورگر HTTP زنده. پایان ثبت‌شده:
```text
ALL 75 LIVE PACK BROWSER CHECKS PASSED
ALL 40 LIVE FACTORY RESET CHECKS PASSED
ALL MANDATORY ESP RELEASE TESTS PASSED (host, DOM, real LittleFS, power cuts, live Chromium)
```
- مجموعهٔ کالیبراسیون که در گیت syntax اجرا شد، کامل پایان یافت: **۶۱۹ بررسی sketch، ۵۷ جداسازی کانال، ۵۳ تراکنش، ۵۸ بازخورد ارسال و ۲۸۸ چیدمان مرورگر**؛ صفر شکست و بدون SKIP. شکست بعدی Charger نتیجهٔ این مجموعه‌ها را تغییر نمی‌دهد، اما کل گیت را FAIL نگه می‌دارد.
- UI Python host: PASS. پانزده runner مستقل STM زیر همگی خروج صفر داشتند؛ self-test سرور پیش‌نمایش هم PASS شد:
```text
0 Firmware/Bsp/Tester/run_host_test_bsp_gpio.sh
0 Firmware/Modules/CalLut/Tester/run_host_test_cal_lut.sh
0 Firmware/Modules/Changeover/Tester/run_host_test_changeover.sh
0 Firmware/Modules/Diag/Tester/run_host_test_diag.sh
0 Firmware/Modules/EspLink/Tester/run_host_test_nvm.sh
0 Firmware/Modules/EspLink/Tester/run_host_test_parser.sh
0 Firmware/Modules/Fault/Tester/run_host_test_fault.sh
0 Firmware/Modules/FlashLock/Tester/run_host_test_flash_lock.sh
0 Firmware/Modules/Imbalance/Tester/run_host_test_battery_swap.sh
0 Firmware/Modules/Imbalance/Tester/run_host_test_imbalance.sh
0 Firmware/Modules/Jitter/Tester/run_host_test_jitter.sh
0 Firmware/Modules/McuPowerPath/Tester/run_host_test_mcu_power_path.sh
0 Firmware/Modules/Measurement/Tester/run_host_test_measurement.sh
0 Firmware/Modules/Protection/Tester/run_host_test_protection.sh
0 Firmware/Modules/Ui/Tester/run_host_test_ui_beep.sh
preview-self=0

```
از جمله EspLink parser ۱۲۴۲، UI beep ۳۱، Changeover ۳۳۸، Fault ۱۲۸، Imbalance ۳۸۸۹، Measurement ۸۹۳، CalLut ۱۹۲، McuPowerPath ۶۷، Protection ۶۱، Jitter ۲۴، GPIO ۲۵ و Diag ۳۱ بررسی، بدون شکست. اعداد، تعداد assertion هستند نه درصد پوشش.
- HTML کالیبراسیون اندازه‌گیری شد: ۴۸۹۶۲۱ بایت بدون NUL، ۴۸۹۶۲۲ با NUL؛ زیر سقف ۴۹۱۵۲۰. بیلد `d7d3125`. اندازه و بیلد قدیمی در README جاری اصلاح شدند.
### محیط اجرا
Linux، GCC/G++ 12.2.0 و Node 22.22.3؛ وابستگی‌های قفل‌شدهٔ تست پنل کاربر و Chromium موجود محیط. LittleFS روی مبنای `6a53d76e90af33f0656333c1db09bd337fa75d23` با کنترل هش چهار فایل.
```sh
LD_LIBRARY_PATH=/tmp/al2023/lib FONTCONFIG_PATH=/tmp/fonts \
CHROMIUM_PATH=/tmp/chromium LITTLEFS_SOURCE=/tmp/changeover-import-littlefs \
bash ESP_USER/Tester/run_release_tests.sh
NODE_PATH=/tmp/cal-channels/deps/node_modules bash tools/check_firmware_syntax.sh
NODE_PATH=/tmp/cal-channels/deps/node_modules bash tools/check_ai_rules.sh
```
مسیرهای /tmp مختص محیط‌اند و لاگ آن‌ها سند دائمی نیست. نتیجه‌های اصلی اینجا ثبت شده‌اند. دو فرمان آخر مطابق بالا FAIL شدند. مدارک تاریخی داخل Testerها بازنویسی نشده‌اند.
## آیا این شاخه به‌روزترین است؟
در زمان fetch این ممیزی:
| دامنه | آخرین مبدأ | تطبیق با شاخهٔ ما |
|---|---|---|
| STM32 | `arena/d30715f3-changeover`، `6c0ce305fe46122bf450b250e144bdb9b84a1f2d` | کد، تست‌ها، CubeIDE/CubeMX و گیت مرتبط یکسان؛ تفاوت READMEها عمدی و مستند است؛ گزارش آخر هم منتقل شده |
| پنل کاربر | `arena/f6158093-changeover`، `20c9c3becf92899fa5807af175c430aa46a68365` | پیش از ویرایش اسناد این نوبت، تمام درخت ESP_USER یکسان؛ پس از آن فقط README محلیِ یافتهٔ باز افزوده شده، کد/تست/دارایی‌ها یکسان‌اند |
| main | `ad79f5197c8e602f73c208938f49c20399768fdf` | مبنای شاخه و نیای HEAD؛ تغییری تازه نداشت |
اصلاح codec در `arena/d8e03b72-changeover` (`b3c243e2f`) نیز بررسی شد: هدر `plink_bench_codec.h` و تست مربوط در شاخهٔ ما همان نسخه‌اند. این به معنی یکسان‌بودن کل شاخه‌ها نیست.
**پاسخ دقیق:** برای دو مبدأ خواسته‌شدهٔ برنامهٔ STM32 و پنل کاربر، عقب‌ماندگی محتوایی در کد/تست‌ها نداریم. ولی «جدیدترین شاخهٔ کل مخزن» عنوان دقیقی نیست: شاخه‌های موازی، کار مستقل دارند. مثلاً `arena/9333fffb-changeover` در `02eba35a0` شبیه‌ساز ترانس/اسنابر (`index.html` و `Documentation/snubber_simulator.html`) دارد که در شاخهٔ ما نیست و خارج از دامنه است. چیزی از سایر شاخه‌ها خودسرانه وارد نشد. شماره/تاریخ commit یا نیابودنِ commitهای cherry-pick‌شده، به‌تنهایی ملاک قدیمی‌بودن محتوای برنامه نیست.
## محدودیت
هیچ ساخت نهایی هدف STM32/ESP8266، فلش، اندازه‌گیری RAM/Flash برد یا رگرسیون فیزیکی انجام نشد. علت سخت‌افزاری بوق/قطع‌ووصل قبلی همچنان اثبات نشده است. ممیزی و PASSها مجوز اعلام «همه‌چیز سالم است» نیستند.
## بازتولید WIFI-01
این هارنس‌ها ابزار موقت ممیزی‌اند، نه کد محصول یا تست دائمی انتشار. خروج صفر یعنی رفتار متفاوت بالا **بازتولید شد**، نه اینکه قرارداد مطلوب PASS شده باشد. از ریشهٔ مخزن اجرا شوند؛ نیازی به اجرای main مجموعهٔ بزرگ ندارند.
### پنل کاربر
کد زیر را در `/tmp/audit_wifi_policy.cpp` ذخیره کنید:
```cpp
#define main original_test_main
#include "ESP_USER/Tester/host_test_latch.cpp"
#undef main
static void prepare(uint8_t flags, uint32_t mv) {
    BOOL__G__TlmSeen=true; UINT8_T__G__TlmFlags=flags;
    UINT32_T__G__TlmField[15]=mv;
    func__Simple_StoreBoardParam(SIMPLE_PARAM_PCT_VMIN_MV,21000u);
    func__Simple_StoreBoardParam(SIMPLE_PARAM_PCT_VMAX_MV,29000u);
    func__Simple_StoreBoardParam(SIMPLE_PARAM_WIFI_BAT_CUTOFF_PCT,20u);
    BOOL__G__WifiBatCutoffLatched=false;
    BOOL__G__WifiApActive=true;
    BOOL__G__WifiLastReportedConnected=false;
    BOOL__G__WifiBatteryIdleTracking=false;
    BOOL__G__BrowserSeen=false; WiFi.setStationNum(1);
    (void)WiFi.softAP(CHAR__G__WifiSsid,CHAR__G__WifiPass);
}
int main() {
    prepare(0x25u,22000u);
    func__Simple_WifiPowerSaveTick(1000u);
    printf("manual=1 battery=%u AP=%d latch=%d\n",func__Simple_ComputeBatteryPercent(),WiFi.isApActive(),BOOL__G__WifiBatCutoffLatched);
    if(WiFi.isApActive() || !BOOL__G__WifiBatCutoffLatched) return 1;
    prepare(0x05u,22000u);
    func__Simple_WifiPowerSaveTick(2000u);
    UINT32_T__G__TlmField[15]=22760u;
    func__Simple_WifiPowerSaveTick(2100u);
    printf("manual=0 recovery percent=%u AP=%d latch=%d after=100ms\n",func__Simple_ComputeBatteryPercent(),WiFi.isApActive(),BOOL__G__WifiBatCutoffLatched);
    if(!WiFi.isApActive() || BOOL__G__WifiBatCutoffLatched) return 2;
    puts("REPRODUCED: ESP local policy lacks manual exemption and still recovers at cutoff+2 without hold; not a hardware test");
    return 0;
}

```
```sh
g++ -std=gnu++17 -O0 -Wall -Wextra -Werror -Wno-unused-function -Wno-unused-variable \
-I . -I ESP_USER/Simulator/stubinc -I ESP_USER/Simulator \
/tmp/audit_wifi_policy.cpp -o /tmp/audit_wifi_policy
/tmp/audit_wifi_policy
```
### کالیبراسیون
کد زیر را در `/tmp/audit_cal_wifi_policy.cpp` ذخیره کنید:
```cpp
#define main original_test_main
#include "ESP_Calibration/Tester/host_test_esp_link.cpp"
#undef main
static void prepare(uint8_t flags, uint32_t mv) {
    BOOL__G__TlmSeen=true; UINT8_T__G__TlmFlags=flags; UINT32_T__G__TlmField[15]=mv;
    for(unsigned id: {74u,75u,143u,144u,145u,146u}) BOOL__G__ParamKnown[id]=false;
    BOOL__G__WifiBatCutoffLatched=false; BOOL__G__WifiApActive=true;
    BOOL__G__WifiLastReportedConnected=false; BOOL__G__WifiBatteryIdleTracking=false;
    BOOL__G__BrowserSeen=false; WiFi.stationNum=1; WiFi.apActive=true;
}
int main() {
    prepare((uint8_t)(ESP_TLM_FLAG_MANUAL_MODE | 0x05u),22000u);
    func__Esp_WifiPowerSaveTick(1000u);
    printf("cal manual=1 battery=%u AP=%d latch=%d\n",func__Esp_ComputeBatteryPercent(),WiFi.apActive,BOOL__G__WifiBatCutoffLatched);
    if(WiFi.apActive || !BOOL__G__WifiBatCutoffLatched) return 1;
    prepare(0x05u,22000u);func__Esp_WifiPowerSaveTick(2000u);
    UINT32_T__G__TlmField[15]=22760u;func__Esp_WifiPowerSaveTick(2100u);
    printf("cal manual=0 recovery percent=%u AP=%d latch=%d after=100ms\n",func__Esp_ComputeBatteryPercent(),WiFi.apActive,BOOL__G__WifiBatCutoffLatched);
    if(!WiFi.apActive || BOOL__G__WifiBatCutoffLatched) return 2;
    puts("REPRODUCED calibration ESP policy mismatch; no physical CH_PD bypass proved"); return 0;
}

```
```sh
g++ -std=gnu++17 -Wall -Wextra -Werror -Wno-unused-function -Wno-unused-variable \
-Wno-unused-parameter -I . -I ESP_Calibration/Tester -I ESP_Calibration/Tester/stubinc \
/tmp/audit_cal_wifi_policy.cpp -o /tmp/audit_cal_wifi_policy
/tmp/audit_cal_wifi_policy
```
