# Simple panel host tests / تست‌های هاست پنل ساده

## اجرای کامل و اجباری پیش از انتشار ESP
روش زیر روی Linux با GCC/G++، Python 3، Node سازگار با نسخهٔ قفل‌شدهٔ jsdom (۲۲٫۲۲٫۲ به بعد در شاخهٔ ۲۲، یا نسخهٔ سازگار جدیدتر)، و Chromium سازگار اجرا می‌شود. نسخه‌های بسته‌ها در `package-lock.json` ثابت‌اند؛ مرورگر داخل این مخزن نیست.
```sh
npm ci --ignore-scripts --prefix ESP_USER/Tester
git clone https://github.com/littlefs-project/littlefs.git /tmp/changeover-littlefs
git -C /tmp/changeover-littlefs checkout 6a53d76e90af33f0656333c1db09bd337fa75d23
CHROMIUM_PATH=/absolute/path/to/chromium \
LITTLEFS_SOURCE=/tmp/changeover-littlefs \
bash ESP_USER/Tester/run_release_tests.sh
```
این checkout فقط مخزن مستقل LittleFS در `/tmp` است؛ شاخهٔ پروژه تغییر نمی‌کند. اگر پوشه از قبل وجود دارد، دوباره clone نکنید؛ نسخه و تغییرنداشتن فایل‌های آن را بررسی کنید. مسیر مرورگر باید فایل اجرایی باشد و کتابخانه‌های سیستمش نصب باشند.
- `run_release_tests.sh`: وابستگی‌ها و هش چهار فایل LittleFS را بررسی می‌کند؛ کل مجموعهٔ میزبان/DOM، مرورگر آفلاین تنظیمات با ورود/خروج واقعیِ مدل، سه مدل ۹۰روزهٔ حافظهٔ واقعی LittleFS روی تصویر ۶۴کیبی‌بایتی، قطع برق هنگام ذخیره و مرورگر واقعی را اجرا می‌کند. نبود وابستگی یا شکست هر مرحله خروج غیرصفر دارد؛ هیچ مرحلهٔ اختیاری حذف نمی‌شود. فقط پیام نهایی `ALL MANDATORY ESP RELEASE TESTS PASSED` به معنی تکمیل همهٔ مراحل است.
- `--preflight` فقط آماده‌بودن وابستگی‌ها را می‌سنجد و صریحاً می‌گوید تست‌ها اجرا نشده‌اند. `host_test_release_preflight.py` چهار حالتِ آماده، نبود مرورگر، نبود منبع حافظه و منبع دستکاری‌شده را آزمایش می‌کند.
- `run_simple_tests.sh` اجرای سبک‌تر قبلی است؛ در نبود Node/jsdom هنوز ممکن است DOM را `SKIP` کند. نتیجهٔ آن به‌تنهایی جای قبولی اجرای اجباری را نمی‌گیرد. بسته‌های محلی `Tester/node_modules` خودکار پیدا می‌شوند.
- خروجی کامپایل و فایل‌های تست در پوشهٔ موقت‌اند؛ تست مرورگر سرور جدا، پورت آزاد و فایل‌سیستم موقت خودش را می‌سازد و حتی هنگام شکست می‌بندد. به سرور یا دادهٔ در حال استفادهٔ کاربر وصل نمی‌شود. `SCREENSHOT_DIR` اختیاری است؛ تصاویر بزرگ را داخل Git نگذارید.
### پوشش افزوده‌شده برای بررسی پک
- `host_test_pack_edges.cpp`: بردار CRC مستقل، بریدن رکورد در تک‌تک بایت‌ها، تغییر هر بیت، ۲۵۶ نمونهٔ قطعی تمام‌بازه، مرزهای یادآور، کانال پایین، گیت‌های دادهٔ تازه، سهم حافظه، نبود جا، خطای جایگزینی فایل، رکورد خالی/بزرگ، غیرفعال‌سازی، نقش فقط‌خواندنی، کوکی، توکن نادرست، پایان نشست، عقب‌بودن ساعت، روش HTTP و سرریز نسخهٔ رکورد.
- `host_test_pack_races.js`: پاسخ دیررس پس از خروج، پاسخ قدیمی قبل از ذخیره، قفل حین ذخیره، پاسخ ۴۰۳ در خواندن/نوشتن/تعویض، خطاهای داده/نسخه/رکورد/حافظه، غیرفعال‌سازی، مهلت هشت‌ثانیه‌ای با AbortSignal و جلوگیری از نوشتن وقتی خواندن تنظیمات شکست خورده است.
- `host_test_pack_powercut.cpp`: روی LittleFS اصلی و تصویر ۶۴کیبی‌بایتی، پس از هر عملیات کامل برنامه‌ریزی/پاک‌کردن فلش در دو ذخیرهٔ تغییر حد و تعویض، فرایند نویسنده ناگهانی قطع می‌شود. پس از مونت دوباره، رکورد فقط باید نسخهٔ کامل قدیم یا جدید باشد؛ رمزها و سوابق باید بمانند. این آزمون قطع برق در مرز عملیات است، نه قطع وسط برنامه‌ریزی یک سلول واقعی یا وسط فرمت.
- `host_test_storage_littlefs.cpp`: ثبت و بازخوانی دوره‌ای تنظیم پک کنار لاگ، نمودار و تاریخچه طی هر مدل ۹۰روزه؛ حفظ مبنا و تاریخ پس از پاک‌کردن تاریخچه‌ها. دادهٔ نمونهٔ شارژ با ساختار فعلی شروع/مدت/وضعیت همگام شده است.
- `host_test_pack_browser.js`: صفحه و دارایی‌های واقعی برنامه بدون افزونهٔ پیش‌نمایش، ورود واقعی، رد نوشتن مهمان، تأیید/لغو تعویض، فایل واقعی ذخیره‌شده، حفظ شمارنده‌ها و سوابق بسته‌شده، رفرش و اجرای دوبارهٔ فرایند با ارتباط قطع، پنج عرض ۳۲۰ تا ۱۲۸۰ و خطاهای مرورگر. لغو عمدی درخواست خواندن هنگام جابه‌جایی صفحه یا بازهٔ نمودار، شکست ذخیره حساب نمی‌شود؛ درخواست نوشتن مستثنا نمی‌شود.
نتیجهٔ اجرای ثبت‌شده، مرز ادعاها و آزمون‌های باقی‌مانده در [TEST_EVIDENCE.md](TEST_EVIDENCE.md) است. این پوشش تضمین بی‌اشکال‌بودن کل برنامه یا اندازه‌گیری ۱۰۰٪ پوشش کد نیست؛ ساخت هدف ESP و آزمایش برد واقعی همچنان لازم است.

## پیش‌فرض تعداد شارژ
- پیش‌فرض معتبر برنامه ۳۰۰ است، نه ورودی خالی؛ آزمون میزبان، DOM آفلاین و مرورگر زنده، شروع با حافظهٔ خالی و بازگشت کارخانه را بررسی می‌کنند. بارگذاری پیش‌فرض فایل تازه نمی‌نویسد. حد سفارشی معتبر و غیرفعال‌سازی صریحِ ذخیره‌شده با راه‌اندازی دوباره جایگزین نمی‌شوند.
## بررسی بازگشت کارخانه و ارتباط پیش‌نمایش
- نسخهٔ ۱۲۰: تست میزبان، انتظار بدون ریست پیش از تأیید، بازخوانی نتیجه، مالکیت عملیات، رد تأیید نامعتبر و جلوگیری از نوشتن دادهٔ قدیمی را می‌سنجد. تست صفحه ترتیب نمایش پیام ← تأیید ← درخواست ریست، پاسخ گم‌شده، بازخوانی بدون تکرار فرمت، برگشت ارتباط و تطابق شمارهٔ صفحه با شمارهٔ برنامه را بررسی می‌کند. تست مرورگر HTTP نیز پیام را باز نگه می‌دارد و نبود ریست پیش از بستن آن را می‌سنجد؛ جای آزمون وای‌فای گوشی واقعی نیست.
- `host_test_preview_transport.js`: در پیش‌نمایش HTTP، خطای ارتباط، پاسخ ۴۰۴ و نبود fetch نباید ورود، بازگشت کارخانه، فرمت، حذف لاگ، تغییر وای‌فای یا تنظیم پک را به پاسخ ساختگی تبدیل کند. قطع پاسخ بازنشانی نامشخص می‌ماند؛ حالت مستقل `file:` همچنان در تست ورود آفلاین پوشش دارد.
- `host_test_factory_browser.js`: مرورگر واقعی همراه افزونهٔ پیش‌نمایش، شکست خواندن تله‌متری قبل از ورود و بازگشت کارخانه، وای‌فای سفارشی، فایل عادی/مخفی/پوشه‌دار، پاسخ واقعی HTTP و اجرای دوبارهٔ فرایند را می‌سنجد؛ فایل قدیمی نباید برگردد و شبکهٔ پیش‌فرض باید بازیابی شود. آزمون، نبودن فایل‌های قبلی را پیش از بوت جدا از بازساخته‌شدن همان نام‌ها پس از بوت می‌سنجد؛ تنظیم پک سفارشی و ردیف تاریخچهٔ قدیمی باید حذف شوند، اما حساب و ساعت پیش‌فرض و لاگ تازه باید بتوانند ساخته شوند، حافظه را اشغال کنند و پس از دو رفرش باقی بمانند. رفرش نباید بازگشت کارخانهٔ دیگری اجرا کند.
- `host_test_factory_reset.h`: علاوه بر ورود/تأیید، پاک‌بودن فایل‌های قدیمی سنجیده می‌شود؛ برگشت موفق تابع فرمت بدون پاک‌کردن واقعی، موفقیت محسوب نمی‌شود. خطای بازکردن حافظه نیز ادعای پاک‌شدن یا رمز پیش‌فرض ندارد. سد نوشتن RAM و راه‌اندازی مجدد ESP باقی می‌مانند.
## رگرسیون تولید پیش‌نمایش بدون کپی
`host_test_preview_generation.py` در اجرای سبک و در نتیجه در اجرای کامل نیز اجباری است. ده آزمون، تولید از یک پوشهٔ موقت بدون دو کپی HTML، تکرارپذیری خروجی، یکسانی پیش‌نمایش با خروجی فعلی، دست‌نخوردن ورودی‌های تولیدی، حفظ کامل صفحه به‌جز تزریق مدل، جاسازی دقیق دارایی‌های مشترک، ساخته‌نشدن دوبارهٔ کپی‌ها، متن دقیق سربرگ و ابعاد/سقف حجم هر چهار PNG را بررسی می‌کنند. دو تست DOM و ممیزی ESP اکنون منبع اصلی و پیش‌نمایش لازم را می‌خوانند؛ پوشش رفتارهای باقی‌مانده حذف نشده است. تعداد بررسی‌های طرح مستقل از ۷۰ به ۶۸ رسیده، چون فقط دو بررسیِ روی فایل‌های کپی حذف شده‌اند؛ مدرک اجرای قبلی بازنویسی نشده است.
```sh
python3 ESP_USER/Tester/host_test_preview_generation.py
```
مقایسهٔ قبل/بعد و نتیجهٔ اجرای مجدد در [مدرک حذف کپی‌ها](PREVIEW_DEDUP_EVIDENCE.md) آمده است.

## نشان برنامه و بررسی تکمیلی رابط
- `host_test_preview_generation.py` علاوه بر تولید تکرارپذیر، PNGهای جاسازی‌شدهٔ ۳۲/۱۸۰/۱۹۲ را از صفحه استخراج می‌کند، بایت‌ها و اندازه را با خروجی‌های `assets/` تطبیق می‌دهد و حفظ آن‌ها در پیش‌نمایش را می‌سنجد؛ نشان قدیمی `CO` نباید باقی بماند. دو تست افزوده، نام و زیرنویس دقیق را در منبع و پیش‌نمایش و ابعاد و سقف ۸ کیبی‌بایت برای هر PNG، از جمله خروجی ۵۱۲، بررسی می‌کنند.
- `host_test_pack_browser.js` بارگذاری و اندازهٔ طبیعی لوگوی سربرگ و دو تصویر تب/Apple touch را در Chromium روی صفحهٔ تولیدی و بدون سرور بیرونی تصویر بررسی می‌کند. این آزمون رفتار نصب روی صفحهٔ اصلی همهٔ گوشی‌ها را اثبات نمی‌کند.
- `host_test_panel_actions.js` سقف ۱۷۷٬۰۰۰ بایتِ متن صفحه بدون URI تصویر را حفظ می‌کند و جداگانه حداکثر ۶٬۰۰۰ بایت برای URIهای PNG جاسازی‌شده می‌پذیرد؛ افزایش بودجه فقط مربوط به تصویر است، نه رشد نامحدود کد صفحه.
- `host_test_pack_browser.js` اکنون متن دقیق `ChangeOver` و «مدیریت هوشمند باتری»، دیده‌شدن لوگو، قرارگرفتن سربرگ داخل صفحه و جابه‌جایی واقعی بین هر سه تب عمومی را در HTTP و عرض‌های ۳۲۰/۳۶۰/۳۹۰/۷۶۸/۱۳۶۶ می‌سنجد. این بررسی‌ها دائمی و جزو اجرای اجباری‌اند.
- `host_test_settings_browser.js` به‌جای توکن ساختگی، فرم ورود و دکمه‌های ورود/خروج خود صفحه را به کار می‌گیرد؛ دسترسی به تنظیمات پک پس از ورود باید ۲۰۰ و پس از خروج ۴۰۳ باشد. در پنج عرض، پنهان‌بودن اطلاعات فنی مهمان، نمایش مدیریت پس از ورود، پنهان‌شدن آن پس از خروج، نبود سرریز، اندازهٔ دکمه‌ها، متن/لوگو و سه تب را می‌سنجد. تصویر خروجی ۵۱۲ نیز در Chromium باز می‌شود. آزمون آفلاین است و ماندگاری ESP را اثبات نمی‌کند؛ HTTP واقعی تست جدا دارد.
- شکست قبلیِ تست جانبی با همان اجرای قبل از اصلاح بازتولید شد؛ سپس فقط خود تست اصلاح و به `run_release_tests.sh` اضافه شد. دیگر اجرای اختیاری یا قبولیِ صرفاً تشخیصی نیست؛ شکستش اجرای کامل را متوقف می‌کند. شواهد و محدودیت‌ها در [گزارش آزمون](TEST_EVIDENCE.md) آمده‌اند.
## FA / فارسی

این مجموعه هم توابع واقعی ESP را روی میزبان اجرا می‌کند، هم صفحهٔ تولیدی را در DOM و مرورگر واقعی می‌آزماید. بررسی متنی، جای اجرای رفتاری را نمی‌گیرد. سرور C++ بدون اجرای تست به‌تنهایی گزارش قبولی نیست؛ تست مرورگر تازه، ورود و ذخیره و راه‌اندازی دوباره را روی همان سرور بررسی می‌کند.

گام ولتاژ لاگ در آزمون واقعی روی ۵۰۰ میلی‌ولت قفل شده است: ۲۰۰ و ۴۹۹ ردیف نمی‌سازند، ۵۰۰ ردیف می‌سازد؛ محدودیت دقیقه‌ای، استثنای بالا آمدن در دشارژ و ثبت مستقل قطع برق نیز بررسی می‌شوند.

این پوشه تست‌هایی را نگه می‌دارد که **همان توابع خود برنامه** را روی PC صدا
می‌زنند (بدون کپی) و روی بایت‌هایی که رد و بدل می‌شود ادعا می‌گذارند.

| فایل | چه چیزی را اثبات می‌کند |
|---|---|
| `host_test_latch.cpp` | صف و فریم ریست قفل‌ها، CRC16، پژواک/NAK، مسیر عادی پارامترها، ترتیب سناریوی ۵ (۲۰۰، ۲۰۱، سپس ۲۰۲)، اینکه پنل فقط با پژواک تازهٔ شناسهٔ هدف و تعداد پاسخ‌های لازم موفقیت می‌گوید، اینکه تله‌متری کهنه فقط در نمودار زنده صفر می‌شود و نمونهٔ جعلی روی فلش نمی‌سازد، و نشست یکتا: ورود هم‌سطح رد، دسترسی بالاتر جایگزین، کوکی صاحب نشست، خروج و پایان مهلت. |
| `host_test_battery_percent.js` | رندر واقعی با حدهای مستقل شارژ/دشارژ برای پک و هر دو باتری، تغییر زندهٔ حدها، تعویض حالت، حذف محدودشدن دشارژ با سقف شارژ و حفظ رفتار FLOAT/پنهان‌شدن عدد حین شارژ. تست C++ نیز دریافت قاب پارامترها، انتشار هر دو جفت حد و استقلال درصد نمودار از سقف شارژ را می‌سنجد. |
| `host_test_ov.js` | آلارم اضافه‌ولتاژ پنل از سقف ورودی برد و هیسترزیس زنده ساخته می‌شود، نه از عدد ثابت. |
| `host_test_diag_clock.js` | ساعت زندهٔ کارت آمار: زمان کل شارژ در بی‌کاری، لینک قطع یا داده کهنه جلو نمی‌رود؛ با شارژ فعال و داده تازه جلو می‌رود؛ کارکرد برد جداست. |
| `host_test_chart_refresh.js` | رفرش صفحه و بازکردن تب، بوم پنهان، آماده‌نبودن context، تغییر اندازه و تراکم پیکسل، حذف درخواست تکراری، پاسخ دیررس بازهٔ قبلی، حفظ داده در خطای شبکه و جلوگیری از بازگشت تاریخچه پس از فرمت. |
| `host_test_log_codec.h` | ذخیره‌سازی فشردهٔ تاریخچه (پورت روش کالیبراسیون): سرصفحهٔ نسخه‌دار، رفت‌وبرگشت متن↔عدد با مقادیر مرزی، چک‌پوینت هر ۱۶ رکورد، بریدن فایل در هر بایت (فقط پیشوند کامل می‌ماند)، برگشت یک بیت (شناسایی، بدون عدد جعلی، بازیابی از چک‌پوینت بعدی)، رد فریم CRC-درستِ بدشکل، نوشتن نیمه‌کاره و فلش پر (بدون ردیف تکراری)، روز متنی قدیمی که متن می‌ماند، و کاهش حجم ذخیره‌شده در برابر CSV. |

تست `host_test_panel_actions.js` خود HTML و اسکریپت فرم‌ویر را بدون لایهٔ
شبیه‌ساز اجرا می‌کند: آیکون محلی، CSS سالم، قفل کلیک تکراری، پاسخ ذخیره،
پایان نشست، خطای شبکه و مهلت خواندن بدنه، دانلود تک‌روز و همهٔ روزها از حافظه، و ورود.
خروجی CSV روی نمودارها حذف شده است؛ تست DOM نبودِ دکمه و کد مخصوص آن را بررسی می‌کند.
اطلاعات فنی فقط داخل مدیریتِ تنظیمات، با برچسب انگلیسی و چیدمان چپ‌به‌راست نمایش داده می‌شود؛ پیش از ورود و پس از خروج مدیر پنهان است.
برای اجرای تست‌های DOM باید `node` و `jsdom` در دسترس باشند؛ اسکریپت در نبودشان
صریحاً `SKIP` چاپ می‌کند.

تست `host_test_settings.js` دسته‌بندی تنظیمات، نام‌گذاری دکمه‌های خطی، حفظ مسیرهای
ریست ۵/۶/۸، تأیید حذف، پاک‌شدن رمز فرم هنگام خروج و بسته‌شدن ورود، و ترتیب پاسخ‌های
فهرست فایل و لاگ را بررسی می‌کند. خواندن دیررس بدنه پس از خروج نباید فایل خصوصی را برگرداند.

تست اختیاری مرورگر واقعی، تنظیمات عمومی و مدیریت را در عرض‌های ۳۲۰، ۳۶۰، ۳۹۰، ۷۶۸ و
۱۳۶۶ پیکسل از نظر سرریز افقی، اندازهٔ دکمه و خطای اسکریپت می‌سنجد. این تست فقط چیدمان
را بررسی می‌کند؛ ورود و عملیات حساس در تست‌های جداگانهٔ بالا پوشش دارند.
با نصب `playwright-core` و یک Chromium سازگار اجرا شود:

```sh
CHROMIUM_PATH=/path/to/chromium node ESP_USER/Tester/host_test_settings_browser.js
```

متغیر اختیاری `SCREENSHOT_DIR` مسیر پوشهٔ موجود برای ذخیرهٔ تصویرهاست؛ تصویرهای آزمون
را داخل Git نگذارید.

تست `host_test_login_format.js` کلیک واقعی روی پیش‌نمایش تولیدشده را می‌سنجد:
ورود با رمز اولیه، رد مسیر تغییر رمز، ورود مجدد، فرمت با تأیید، انصراف، خطای فرمت و پایان نشست.
تست میزبان C++ هم ورود در حافظهٔ بازنشده، منع فرمت بدون مدیر، شکست واقعی فرمت و
حفظ رمز سفارشی پس از فرمت را بررسی می‌کند.

تست نشست بدون کوکی در C++ و DOM اضافه شده است: انتقال شناسه با هدر، رد دستگاه
دوم، ورود مجدد صاحب نشست، تازه‌شدن مهلت، خروج واقعی، حفظ نشست پس از فرمت و پاک‌کردن،
بازیابی پس از تازه‌کردن تب، خطای حافظه و شبکه و نمایش آیکون فرمت فقط برای مدیر.

### چرا وجود دارد

مسیر «ریست قفل‌ها» یکی از مسیرهای **نوشتن** پنل است و به ترتیب دقیق فریم نیاز دارد: اگر ترتیب بایت‌های مقدار اشتباه شود یا CRC سرِ جایش نباشد، برد فریم را
دور می‌ریزد، پنل «نشد» نشان می‌دهد و کاربر فکر می‌کند قفل پاک شده است. هیچ grep و
هیچ اجرای شبیه‌ساز این را نمی‌گیرد؛ یک تست که خود بایت‌ها را می‌شمارد می‌گیرد.

نکتهٔ طراحی که تست ثبت می‌کند: بازهٔ شناسه‌ها (۲۰۰..۲۰۴) دقیقاً به‌اندازهٔ طول
صف است، پس با ادغام تکراری‌ها صف هرگز سرریز نمی‌شود و شمارندهٔ «صف پر» صفر
می‌ماند. اگر روزی شناسهٔ تازه‌ای اضافه شود، همین بررسی می‌شکند و به روزکردن
طول صف هشدار می‌دهد.

### اجرا

```sh
bash ESP_USER/Tester/run_simple_tests.sh
```

خروجی صفرِ اجرای سبک فقط قبولی مراحل اجراشده است؛ ممکن است بخش‌های اختیاری `SKIP` شده باشند. برای دیدن جزئیات هر بررسی، همان اسکریپت را دستی اجرا کنید؛
هر بررسی یک خط `ok`/`FAIL` چاپ می‌کند و در پایان شمارش می‌دهد.

قبل از کامپایل، خود اسکریپت جاوااسکریپت درون `simple_panel.h` را هم به پارسر
`node` می‌سپارد (همان نگهبان «صفحهٔ سفید» که ممیزی برای پنل فنی دارد). اگر
`node` نصب نباشد این مرحله فقط هشدار می‌دهد و بقیهٔ تست اجرا می‌شود.

### محدودیت‌ها

- این تست «لینک واقعی» ندارد: فریم‌ها با همان مسیر گیرندهٔ برنامه تزریق می‌شوند،
  ولی تایمینگ UART و رفتار برد واقعی اینجا آزمایش نمی‌شود.
- برای دیدن کل زنجیره (پنل → `/latch/reset` → صف → فریم → پژواک شبیه‌برد)
  شبیه‌ساز زنده بالا بیاورید: `bash ESP_USER/Simulator/run_sim.sh`.

فرمت اکنون با خطای نوشتن واقعی، شکست mount، شکست ذخیرهٔ فایل حساب و تلاش مجدد
آزمایش می‌شود. DOM جداگانه پیام هر خطا، نتیجهٔ نامشخص در قطع ارتباط و کنترل
وضعیت نهایی حافظه را بررسی می‌کند. این پوشش، اجرای فرمت روی سخت‌افزار نیست.

تست حذف تکی: مجوز مدیر، فهرست عمومی/خصوصی، رد مسیر خراب و NUL، حذف دقیق فایل،
خطای واقعی remove، فایل ناموجود، حفظ نشست، حفظ فایل‌های دیگر، حذف حساب فقط از فلش،
بازسازی روز جاری، صفحه‌بندی و نام UTF-8/نقل‌قول‌دار. DOM تأیید و انصراف، تزریق
HTML در نام، خطای شبکه و پاسخ دیررس پس از خروج را بررسی می‌کند. کلیک واقعی
پیش‌نمایش آفلاین و درخواست HTTP به کد واقعی C++ نیز بررسی شدند.
ممیزی JSON وای‌فای با نام/رمز نقل‌قول‌دار، بک‌اسلش، کنترل و فارسی پوشش دارد؛
رمز در پاسخ وای‌فای وجود ندارد.

فرمت معمول، تاریخچهٔ ذخیره‌شدهٔ ESP و همهٔ بازه‌های نمودار را از رم و فایل پاک می‌کند؛ رمزها و رکورد بررسی پک حفظ می‌شوند. این عملیات با پاک‌کردن مستقل دیاگ برد یا بازگشت کارخانه یکی نیست.
شکست خود فرمت داده را نگه می‌دارد؛ شکست mount پس از فرمت، رم کهنه را نگه نمی‌دارد.

تست `host_test_credentials.h` از runner اصلی C++ اجرا می‌شود: حفظ حساب موجود و شبکه در
نوشتن ناقص، بازنشدن فایل، شکست خواندن مجدد یا rename، بوت با فایل موقت نیمه، نبود
ریستارت/موفقیت جعلی، ماندگاری پس از ذخیرهٔ موفق، رمزنگاری فایل و محرمانگی لاگ شبیه‌ساز.
استاب `String::toInt` سقف علامت‌دار ۳۲ بیتی ESP را مدل می‌کند تا تفاوت `long` در PC
پنهان نماند. بازکردن فایل‌های معتبر با nonceهای ۰، ۲۱۴۷۴۸۳۶۴۷، ۲۱۴۷۴۸۳۶۴۸ و
۴۲۹۴۹۶۷۲۹۵، و رد nonce خراب/سرریز پوشش داده می‌شوند. آزمون DOM تنظیمات هم پیام
خطای ذخیره و حفظ ورودی برای تلاش دوباره را بررسی می‌کند. این تست‌ها جای آزمون
قطع تغذیه روی LittleFS واقعی نیستند.

## Battery retention regression

`host_test_battery_retention.h` runs inside the existing sanitized C++ suite.
It resets clock/log RAM between boots and feeds CRC-framed DIAG_DATA with the
existing reset counter (and HELLO_ACK for live advancement)
through the production parser. A 540-wake trace advances STM32 uptime by 180 seconds
per cycle, with another reply 58 seconds into each powered session: 97,258 seconds,
two midnight crossings, no browser or valid board epoch, exactly 28 stored rows.
It covers first-frame-before-Tick initialization, empty-new-day restoration,
excluded handshake/mains flags, hourly heartbeats, the 250 ms mains flush,
pending update/event preservation, phone sync before HELLO, silent-boot saves,
delayed saves after a board reply, board reset/re-anchor, and five clock/stamp
storage fault stages. These are accelerated host tests, not elapsed hardware tests.

## Chart journal and trigger regressions

`host_test_chart_journal.h` is included by the existing sanitized host executable.
It covers exact 3599/3600-second and 499/500-mV boundaries on either voltage in both
directions; cumulative changes from the committed (not incoming-frame) baseline;
no percentage-only or per-boot sample; strict clock gate; immediate persistence; replay;
every truncation of a new journal frame; short writes, post-write readback failure,
open/rename/no-space failures and retries; checkpoint-before-journal-removal power
loss; temporary-file isolation; file deletion/recreation; clear/reset; malformed
CRC-valid snapshots/deltas; 64-bit aggregation sums; 288-point HTTP serialization;
540 cold battery wakes; rejection of the former 300-second trigger; and a 90-day
trace of 2,161 hourly samples from 25,921 observations on a 64,000-byte budget
alongside 30 normal log days and 8,000 bytes of other files. The test File shim adds
a binary short-write limit; it is not firmware. The DOM chart tests remain in the
same runner. All timing/power-cut tests are accelerated host models, not hardware.

## Read-only administrator password

The credential fixture seeds a previously provisioned encrypted password without
using a firmware password setter. Regressions cover 540 credential reloads with a
legacy recovery marker, byte-for-byte unchanged account files, custom-password
login, 404 for guest/admin password-edit requests, unchanged active sessions and
custom-password retention through full format. Source checks cover the actual
sketch startup/loop as well as removal of the production setter/recovery code.
Direct account-save fault tests remain; only tests of the removed editing feature
were replaced. DOM tests assert editing controls/handlers are absent while the
login, Wi-Fi controls, password clearing, reset actions and format still work.

## Delayed verified clock / durable warning

`host_test_clock_gap.h` uses the real parser, clock, chart and log code. It covers
8-second rejection, no deadline-based trust, 39/40-second warning boundaries,
undated public log/CSV output, pending-marker survival across boots, delayed
same-reset recovery across midnight without a browser, one dated warning and a
fresh chart sample (no backfill). It also covers misleading larger uptimes after
changed reset identity, rejection of old retained board epochs, initial missing
clock, adjacent local fault/power histories, marker staging failures at all five
stages, retries, failed dated append retention, explicit format, and recovery
before 40 seconds without a spurious warning. DOM tests render the exact Persian
message and the unknown-time label.

`host_test_clock_loop.cpp` includes the real simulator entry/sketch and runs its
actual `setup()` and `loop()`. Advancing host milliseconds through 40 seconds
without board responses verifies repeated existing DIAG requests, no stale
TIME_SYNC even with stored diagnostics and live telemetry, no dated samples,
a durable warning, and recovery via a later CRC-framed UART response without any
browser clock request. Both C++ executables run under ASan/UBSan in the existing
runner. Time is accelerated; these are not hardware elapsed-time measurements.

## Shared 64 KiB storage regressions
`host_test_storage64.h` runs with the existing ASan/UBSan host suite: snapshot
failures, unchanged dirty flags, payload ceilings, durable clear/replay, current-day
compaction and honest deletion failures. Previous byte-count-only assertions are
not physical flash-fit proofs.
`host_test_storage_littlefs.cpp` runs production storage code on real LittleFS
with 16 erase blocks of 4096 bytes, 64-byte read/program/cache, block_cycles=16.
The in-memory NOR enforces erase-before-program; GNU stdio wrappers adapt the
existing File shim without copying production storage code. No network is used
by the runner. Supply upstream LittleFS sources at ESP8266's pinned commit:
`6a53d76e90af33f0656333c1db09bd337fa75d23`.
Run `LITTLEFS_SOURCE=/path/to/littlefs bash ESP_USER/Tester/run_storage_littlefs.sh`.
Three independent 90-day workloads run at one-minute observation intervals:
steady mains, one daily 2-hour outage, two daily 2-hour outages. Each includes
clock writes, hourly/voltage chart persistence, snapshots, final replay/clear and
1000 within-day burst rows. Assertions require zero ENOSPC writes, no pending
chart/dirty history, no RAM log loss, bounded day files and unchanged account
bytes. This is software validation, not physical power-cut or endurance testing.

## 18-column user log

Current log policy is today plus the preceding 29 local calendar days (at most 30 day files) and 200 ordinary rows, with the
4-KiB minimally trimmed day limit and 28-KiB total budget. Chart range remains 90
days. Schema tests verify the calibration column order without battery percent.
Day-start note 7 is not an event slot; clock-gap warning is note 8. Battery-wake
and midnight regressions ensure day markers do not reset hourly scheduling.
The old 22-column logs must be cleared before deploying; they are not migrated.

Row-cap regression: production RAM drain retains exactly events 8..207 from a
191+16 burst, preserving the start marker outside the 200-event cap. It also
checks a previously overfull day, temporary-file open/read/write/rename failure,
short writes, retry without duplicates, reopening and a cross-midnight drain.
Byte-limit eviction now measures successive re-encoded suffixes and commits only
the minimum necessary deletion together with the incoming event. The ordinary
day-full stop is unchanged.

Recovery/retention regressions cover every header/start-marker cut boundary,
verified-clock gating, 29/30/60-day age boundaries, local midnight/leap/year
transitions, expiration failure/retry and protection of account/Wi-Fi/chart files.
High-entropy byte-pressure rows verify the exact newest suffix, that one more
old event would not fit after re-encoding, and atomic failure preservation.

Audited retry regressions also check calendar cleanup/recount after failed day
initialization; cached and uncached 9-byte appends into a 4082-byte day without
staging/rename; exact full/delta size previews; and a stable clock-warning intent
before append. Warning delivery is tested across staging failure, append failure,
marker-removal failure, reboot, local-day/timezone changes and a later distinct
incident. The pending file remains in place on unreadable intent data. The
owner explicitly left the previous-day RAM start-marker behavior unchanged.

Factory reset coverage: admin plus explicit erase token; format/mount failures;
all ESP files removed without credential re-save; session revocation; default
admin/Wi-Fi/theme on reload; zero outgoing board commands and unchanged board
counters. The real setup/loop harness checks the post-erase barrier with dirty
RAM and the deferred ESP restart. Offline native clicks and Python lab checks
mirror the destructive route independently of ordinary credential-preserving format.
Chart DOM coverage includes untouched normal wheel, Ctrl-wheel, two-pointer
pinch, horizontal drag, bounds, full-view/range reset, polling/resize retention,
visible-sample tooltips, original-array preservation, and empty/single samples.

The shared calendar test checks production/offline asset consistency, Jalali month/leap lengths and Saturday-first placement, native
day/month controls, per-channel recorded counts, chronological daily detail,
unknown days, polling/focus retention, erase invalidation and malformed records.
The Python test verifies that the lab serves the exact production page and the
same calendar flash asset. Calendar/pack behavior is documented in the module
[README](../README.md); these checks do not establish battery health.

Calendar duration checks cover supplied seconds in Persian hours/minutes/seconds,
unknown zero/missing/invalid/out-of-range values, duration-only poll updates,
completion-time stability, original-data preservation and erase invalidation.
No duration is inferred from adjacent completions or cumulative board counters.

Start-time tests cover explicit source timestamps, prior-day date labels,
start-only polling changes, invalid/missing values without duration-based guesses,
input preservation and erase invalidation. Python fixtures expose separate start
and completion timestamps and never report an in-progress cycle as completed.

## زوم دو‌محوره و بازهٔ تقویم
- زوم ولتاژ با Ctrl+اسکرول یا دو انگشت، هر دو محور را تغییر می‌دهد؛ کشیدن نمودار در هر دو راستا کار می‌کند. محور عمودی از مقیاس کامل همان داده‌ها ساخته می‌شود و با پاسخ تکراری سرور جابه‌جا نمی‌شود. برچسب‌های ولتاژ تا میلی‌ولت دقیق‌اند و خطوط بیرون بازه بریده می‌شوند، نه اینکه به لبه بچسبند.
- آیکون خطی «نمایش کامل» در بالا چپ نمودار، هر دو محور را برمی‌گرداند؛ تغییر بازه و پاک‌کردن تاریخچه نیز زوم را بازنشانی می‌کنند.
- تقویم فقط امروز و ۲۹ روز قبل را قابل انتخاب می‌کند؛ ماه‌های خارج بازه بسته‌اند و داده‌های قدیمی‌تر یا روزهای آینده در شمارش نمی‌آیند. تست‌ها مرز نیمه‌شب، ماه‌های کبیسه، حفظ انتخاب و غیرفعال‌بودن روزهای خارج بازه را می‌سنجند. سوابق منقضی روی ESP نیز فقط پس از تأیید ساعت حذف می‌شوند؛ سهم حافظه ثابت است و نگهداری همهٔ نوبت‌های ۳۰ روز تضمین نیست.

## درباره ما و وضعیت نوبت‌های شارژ
- `host_test_about.js`: فوتر دائمی و مشترک همهٔ تب‌ها، دریافت خودکار از منبع مستقل، پنهان‌شدن عنوان/آیکون/ردیف خالی، شماره‌گیر و کپی (Clipboard و جایگزین HTTP)، شکست واقعی کپی، اعداد فارسی/عربی، معرفی اختیاری بدون متن ساختگی، لینک‌های ایمیل/واتس‌اپ/سایت و شبکهٔ اجتماعی، منع اجرای HTML/آدرس ناامن، جلوگیری از درخواست تکراری و تلاش دوباره، و منبع یکسان در پیش‌نمایش آفلاین.
- `host_test_clock_loop.cpp`: مسیرهای واقعی و عمومی `/about` و `/about.js` دقیقاً JSON اطلاعات `about_content.h` و کد `about_footer.h` را با `no-store` برمی‌گردانند.
- تقویم: وضعیت‌های کامل، نیمه‌تمام و جاری جدا هستند؛ زمان پایانِ نیمه‌تمام، آخرین ثبتِ جاری، مدتِ گذشته، شمارش همهٔ نوبت‌ها، تغییر وضعیت بدون ردیف تکراری، حفظ دادهٔ ورودی و متن تأییدشده بررسی می‌شوند. تولید سابقهٔ روی ESP از تله‌متری مشاهده‌شده است؛ تست مستقل C++ همین مسیر را می‌سنجد.

## ثبت واقعی نوبت شارژ در ESP
- `host_test_charge_sessions.cpp` همان کد برنامه را با ASan/UBSan اجرا می‌کند: شروع دو کانال، تغییر BULK/ABSORB بدون ردیف تکراری، تکمیل و نیمه‌تمام، توقف حرارتی/تلاش دوباره بدون احتساب مدت توقف، شروع مشاهده از وسط شارژ، وقفهٔ UART، تغییر ساعت، نبود ساعت، ریست/بازخوانی نوبت زنده، نوشتن ناموفق و تلاش دوباره، پاک‌کردن ماندگار، قالب ناقص/قدیمی/سرریز، سقف حافظه بدون حذف نوبت زندهٔ دیگر، مرز نیمه‌شب محلی و منع حذف با ساعت تأییدنشده، استقلال شمارنده‌های برد، خروجی HTTP و دریافت قاب CRC-درست از UART.
- مرورگر باید صفحه و دارایی تولیدی را در دو سرور، چیدمان ۳۲۰/۳۹۰/۶۴۰/۱۲۸۰، هم‌جواری راهنمای ولتاژ و آیکون، عدد/واحد یک‌خطی، خلاصهٔ کوچک و سادهٔ بدون بولد/کادر و حذف متن محور بررسی کند. تست روی میزبان جایگزین کامپایل هدف و آزمایش ESP فیزیکی نیست.

تست فوتر دو جای مستقل شماره، تماس و کپی مستقل، مخفی‌شدن شمارهٔ خالی و آیکون کپیِ بدون نوشته را می‌سنجد. راهنمای بازه و انتخاب روز در تست تقویم یک پاراگراف واحد است.
تست `host_test_battery_wear_preview.js` خروجی واقعی مولد مستقل را اجرا می‌کند: یک کادر پک زیر آمار، مبنای بیشترین شمارنده، متن‌های روشن و بدون ادعای سلامت، تنظیم حد فقط پس از ورود مدیر، ذخیره و بازخوانی در مرورگر، حد نامعتبر و شکست ذخیره، خروج و حذف ویرایش ذخیره‌نشده، مخفی‌شدن ثبت لحظه، سه گروه تنظیمات، حذف کنترل‌های تکراری، حفظ تأییدهای حذف و فرمان‌های ریست ۵/۶/۸، و نبود کنترل‌های نمایشی در فایل‌های تولیدی ESP بررسی می‌شوند. درخواست‌های مدل مستقل نباید به شبکه یا دستگاه بروند. این تست جزو `run_simple_tests.sh` است؛ آزمایش سلامت باتری یا ذخیره روی ESP نیست.

ثبت تعویض در پیش‌نمایش با تأیید و لغو، دوبار کلیک، خط مبنای مستقل هر کانال، افزایش ۰→۱، ماندگاری تاریخ و مبنا، حفظ حد و سوابق/شمارندهٔ برد، شکست ذخیره و رکورد ناقص، دادهٔ قطع و شمارندهٔ عقب‌رفته تست می‌شود. پیام ذخیره نباید جزئیات مرورگر یا ادعای نادرست نوشتن روی برد داشته باشد؛ توضیحات توسعه از صفحه حذف و هشدارهای ضروری حفظ می‌شوند.

## انتقال بررسی پک به برنامهٔ ESP
- `host_test_pack_review.cpp` مسیر واقعی اسکچ، ذخیره و بازخوانی، احراز هویت، ورودی نامعتبر، تاریخ تأییدنشده، شمارندهٔ ذخیره‌شده/بستهٔ کوتاه/دادهٔ کهنه، مبنای مستقل و ۰→۱، حفظ حد و سوابق، خطای نوشتن و فایل موقت، درخواست تکراری، عقب‌رفتن شمارنده، مرز ۸۰٪ و حد بررسی، منع حذف، حفظ تنظیمات در فرمت و پاک‌شدن در بازگشت کارخانه را می‌سنجد.
- `host_test_pack_review.js` خود دارایی تولیدی را با ورود واقعی پیش‌نمایش اجرا می‌کند: نبود کنترل آزمایشی و ذخیرهٔ مرورگر، نمایش عمومی، تنظیم مدیر، پیام ذخیره فقط بعد از پاسخ موفق، لغو/دوبارکلیک، خطای حافظه/قطع پاسخ، پاک‌شدن اطلاعات خصوصی با خروج و حالت خنثی در قطع شبکه. مدل مستقل قدیمی فقط برای مرجع طرح نگه داشته شده و از دارایی تولیدی جدا می‌شود.
- آزمایشگاه پایتون همان دارایی را سرو می‌کند؛ وضعیت نگهداری آن و پیش‌نمایش آفلاین فقط مدل حافظهٔ موقت است. تأیید ماندگاری واقعی از مسیر C++ و فایل شبیه‌سازی‌شده می‌آید، نه مدل پایتون یا مرورگر.

## صفرکردن دو زمان آمار کار
- `host_test_work_period.cpp`: مسیر واقعی اسکچ، مهمان/مدیر/تأیید، تازگی دیاگ و تله‌متری، شروع خودکار اولیه/پس از کارخانه، دو اختلاف مستقل، بازخوانی، منع تکرار نسخه، خطای نوشتن/حافظه، حفاظت از حذف عمومی، حفظ در فرمت معمول، خرابی/بریدگی/سرریز رکورد، عقب‌رفتن شمارنده، استقلال UART/سوابق/اعداد خام و تلاش دوباره با مبنای اولیه را با ASan/UBSan بررسی می‌کند؛ در اجرای سبک و کامل اجباری است.
- `host_test_work_period.js`: کنترل اصلی صفحه را برای لغو، کلیک تکراری، پاسخ موفق، شکست ذخیره، قطع پاسخ، دیاگ دیررس و خروج هنگام خواندن اجرا می‌کند؛ پیام یا صفر ساختگی پذیرفته نمی‌شود. `host_test_diag_clock.js` نیز دو زمان دوره را مستقل از عدد خام و حالت نامعلوم می‌سنجد.
- مرورگر HTTP تولیدی: مهمان رد می‌شود؛ لغو/تأیید از دکمهٔ واقعی، فایل واقعی، حفظ شمارنده‌های خام، رفرش و شروع مجددِ بدون UART بررسی می‌شوند. مرورگر کارخانه نبود فایل قدیمی پیش از بوت، ثبت خودکار دورهٔ تازه و جلوگیری از صفرشدن دوباره با رفرش را می‌سنجد. `host_test_preview_transport.js` منع موفقیت ساختگیِ `/work/reset` را نیز دارد.
- هر سه فشار ۹۰روزهٔ LittleFS واقعی، رکورد دوره را کنار تنظیم پک/لاگ/نمودار نگه می‌دارند. تست قطع برق یک ذخیرهٔ جفت مبنای دوره را هم در چهار مرز عملیات فلش قطع و بازخوانی کامل قدیم یا جدید را بررسی می‌کند؛ این چهار قطع جدا از هشت قطعِ دو سناریوی پک‌اند.
- بودجهٔ متن صفحه برای کنترل و بازخورد دوره از ۱۷۵٬۰۰۰ به ۱۷۷٬۰۰۰ بایت افزایش یافته؛ سقف URIهای PNG همان ۶٬۰۰۰ بایت است. این بودجهٔ تست میزبان است، نه اندازه‌گیری Flash خروجی هدف.

## صفر کارکرد پک پس از بازگشت کارخانه
- `host_test_factory_pack.cpp` مسیر واقعی کارخانه، مبنای ۲۷۰/۳۳۰ و نمایش صفر، رشد ۲/۱، بازخوانی/شروع دوباره، حفظ مبنا در شروع دوره و فرمت معمول، بستهٔ کوتاه/دیررس/کهنه، عقب‌رفتن شمارنده، شکست ذخیره و حفظ نمونهٔ اول در تلاش دوباره، بریدگی/خرابی و ارتقای WP1 را می‌سنجد. این تست با ASan/UBSan به اجرای اجباری وصل است؛ شمارنده‌های واقعی و تاریخ تعویض نباید تغییر کنند.
- مرورگر کارخانه علاوه بر حذف واقعی، پاسخ عمومی پک، نوار صفر، شمارندهٔ هر کارت و دو رفرش را روی برنامهٔ واقعی بررسی می‌کند. تست مرورگر پک پس از رفرش با اختلاف واقعی شمارنده مقایسه می‌کند، نه با صفر ثابت؛ برد شبیه‌ساز ممکن است در مدت بررسی ظاهر یک شارژ تازه کامل کند.
- قطع برق LittleFS اصلی، افزودن اتمی مبنای پک به رکورد دوره و نخستین ایجاد روی حافظهٔ خالی را نیز در همهٔ مرزهای عملیات فلش می‌سنجد. اولی فقط نسخهٔ کامل قبلی/جدید و دومی فقط نبود رکورد/رکورد کامل را می‌پذیرد. فشار سه‌گانهٔ ۹۰روزه از رکورد کامل WP2 استفاده می‌کند.
- مدل آفلاین و آزمایشگاه پایتون نیز مبنای اولیهٔ جدا از تعویض دارند؛ این مدل‌های موقت، مدرک ماندگاری روی ESP نیستند. نتیجه و تعداد نهایی در TEST_EVIDENCE.md آمده است.

## حالت روز اول در اطلاعات برد
- `host_test_diag_clock.js` علاوه بر دو زمان عمومی، صفرشدن اطلاعات برد با مجموع خام غیرصفر، رشد فقط با آمار تازه، نامعلوم‌ماندن هنگام نبود/خرابی دوره و حفظ ساعت واقعی را می‌سنجد. چهار بررسی جدید روی نسخهٔ قبل از اصلاح شکست خوردند و پس از اصلاح همگی پاس شدند.
- `host_test_factory_browser.js` زمان‌های داخل اطلاعات برد را پس از دکمهٔ واقعی کارخانه و هر دو رفرش با مبنای تازه مقایسه می‌کند. `host_test_pack_browser.js` همان تطابق را پس از شروع دوره و نامعلوم‌ماندن پس از راه‌اندازی مجددِ بدون ارتباط بررسی می‌کند. عددهای خام برای عبور از تست تغییر نمی‌کنند.

## بازیابی آمار بدون خام‌کردن پنل
- `host_test_work_recovery.cpp`: بازیابی فایل موقت کامل از کنار فایل خراب/گم‌شده، حفظ پیشرفت و مبنای باتری، اولویت نسخهٔ ثبت‌شده، تلاش خواندنِ دوره‌ای پس از خطای اولیه، علت مجزای نبود داده/حافظه/مبنا/ناسازگاری و عقب‌رفتن شمارنده، شروع دورهٔ تأییدشده بدون پاک‌سازی و ماندگاری آن؛ ۱۸ بررسی روی کد واقعی با ASan/UBSan در اجرای اجباری. تست اصلی روی نسخهٔ قبل با شکست بازتولید شد. این بازتولید اثبات علتِ دستگاه کاربر نیست.
- `host_test_work_period.js`: ۱۸ بررسی شامل هفت پیام علت، تأیید محدود به دو زمان و بسته‌شدن پیام پس از شروع دوره. سقف متن صفحه برای توضیح وضعیت از ۱۷۷٬۰۰۰ به ۱۸۰٬۰۰۰ بایت تنظیم شد؛ سقف PNG همان ۶٬۰۰۰ بایت و HTML بدون فشرده‌سازی باقی است. این سقف تست است، نه اندازه‌گیری خروجی هدف.
- مرورگر HTTP: پیش از تست کارخانه، فایل اصلی آمار عمداً خراب و نسخهٔ موقت کامل نگه داشته می‌شود؛ شروع مجدد باید همان مبنا و تاریخچه را بدون کارخانه برگرداند. سپس نبودِ نسخهٔ قابل بازیابی، پیام روشن، لغو/تأیید از دکمهٔ واقعی و حفظ وای‌فای، تاریخچه و بایت‌های تنظیم تعویض بررسی می‌شوند.
- LittleFS اصلی: دو قطع اضافه در مرز عملیات فلش هنگام بازیابی اتمیِ فایل موقت؛ پس از شروع مجدد، همان رکورد کامل و داده‌های مستقل باید باقی بمانند. فشارهای ۹۰روزه و سناریوهای قطع برق قبلی نیز اجرا می‌شوند. دادهٔ ناقص بدون فایل اصلی نباید با صفر ساختگی پوشانده شود.

## حذف قفل درصدی محلی وای‌فای
- `host_test_latch.cpp` همان تابع واقعی `func__Simple_WifiPowerSaveTick` را فراخوانی می‌کند؛ ۲۰۳ بررسی افزوده، شش حد قطع، سه نگاشت ولتاژ و یازده ولتاژ شامل مرزهای قدیمی ۲۰/۲۲٪، صفر و بیشینهٔ ۳۲بیتی را پوشش می‌دهند. چرخهٔ خاموش/روشن، توقف و شروع DNS روی پورت ۵۳، بیداری با اتصال کاربر در باتری ضعیف و شروع بدون تله‌متری نیز بررسی می‌شوند. تست قدیمیِ قطع محلی با انتظار جدید جایگزین شده؛ تست‌های زمان‌بندی، گزارش UART و پنجرهٔ توان تماشاگر حفظ شده‌اند. هیچ تستی فعال‌کردن مود دستی را لازم نمی‌داند.
- میزبان، اتصال واقعی CH_PD، رفتار رادیو یا رفع ایراد سخت‌افزاری را اثبات نمی‌کند.

## پایداری و حذف تکرار مرحلهٔ شارژ
- `host_test_log_stability.cpp` با فریم واقعی CRC از پارسر تولیدی و فایل روز CRCدار می‌گذرد؛ ۱۴ بررسی شامل لغزش پی‌درپی، لغو تغییر با برگشت به مبنا، مرز قبل/بعد از ۱۰ ثانیه، نساختن ردیف مجدد پس از ماندن در همان وضعیت، استقلال باتری‌ها، قطع داده، بازیابی مبنا، ثبت فوری خطا/قطع برق و عدم نشت مرحلهٔ گذرا داخل ردیف خطا است. در `run_simple_tests.sh` و در نتیجه اجرای کامل، با ASan/UBSan اجباری است. نتیجهٔ کد قبل، شکست سناریوی لغزش بود؛ نسخهٔ اصلاح‌شده تمام ۱۴ بررسی را پاس کرد.

## نشان دریافت داده — نسخهٔ ۱۲۱
- تست هاست قاب‌های UART واقعی را به گیرنده تزریق می‌کند: قاب اول، فاصلهٔ اندازه‌گیری‌شده، قاب ناقص، کهنگی و شروع دوباره پس از قطع. `ti` در JSON باید مقدار اندازه‌گیری‌شده را بدهد، نه دورهٔ تنظیم‌شده یا فاصلهٔ درخواست HTTP.
- تست صفحه، عدد فارسی، چراغ سبز/قرمز، نامعلوم بودن فاصله در قاب اول، قطع برد با HTTP سالم، قطع HTTP، منقضی‌شدن نشان بدون پاسخ جدید و حذف ردیف تکراری تب وضعیت را می‌سنجد.

## اجرای مرورگر نسخهٔ ۱۲۲
- تست پاک‌سازی، پیام نتیجه را عمداً باز نگه می‌دارد؛ نتیجه و وضعیت انتظار را با HTTP مستقل می‌سنجد و سپس پیام را می‌بندد. هنگام بازبودن پیام بومی نباید منتظر فرمان‌های معطل مرورگر یا بدنهٔ پاسخ آن ماند. حد پیشرفت آمارِ پس از ریست، تابع زمان گذشته از تأیید است تا زمان واقعیِ تازه‌شدن خودکار، شکست کاذب نسازد.
- اجرای کامل این نوبت، شامل Chromium و LittleFS و قطع برق شبیه‌سازی‌شده، در `TEST_EVIDENCE.md` ثبت شده است؛ با آزمایش سخت‌افزار واقعی یکی نیست.

## عنوان بخش باتری — نسخهٔ ۱۲۳
- تست رفتار صفحه وجود عنوان «وضعیت باتری بالا و پایین» و نبود عبارت قدیمی «طراحی خطی + شمارنده» را می‌سنجد. این بررسی داخل مجموعهٔ کامل انتشار اجرا می‌شود؛ قواعد الزام اجرای دوبارهٔ کل تست‌ها در `AI_AGENT_RULES.md` نگهداری می‌شوند.

## متن وضعیت زیر چراغ‌ها — نسخهٔ ۱۲۴
- تست صفحه، مکان دو خط زیر چراغ‌ها، شارژ مستقل، شارژ کامل، انتظار، دستی، حرارتی، قطع ورودی/مسیر باتری، همهٔ خطاهای هم‌زمان، علت ناشناخته و پاک‌شدن حالت کهنه را بررسی می‌کند. سقف متن صفحه بدون PNG از ۱۸۰۰۰۰ به ۱۸۴۰۰۰ بایت برای این قابلیت اضافه افزایش یافت؛ سقف ۶۰۰۰ بایتی تصاویر ثابت ماند. این سقف، اندازه‌گیری RAM/Flash هدف نیست.

## راهنمای لاگ — نسخهٔ ۱ سند
- `host_test_log_guide.js` هر چهار جدول نام‌های تولیدی را با راهنمای HTML تطبیق می‌دهد و جست‌وجو، دسته‌بندی، حالت بدون نتیجه، توضیح‌های بسته و نبود درخواست شبکه را بررسی می‌کند. در اجرای سبک و کامل اجباریِ ESP اجرا می‌شود؛ این راهنما برنامهٔ فلش‌شده نیست.

- راهنمای لاگ نسخهٔ ۳: بنا به درخواست کاربر ظاهر و متن‌های نسخهٔ ۱ بازگردانده شد؛ آزمون راهنما نیز با همان رفتار تک‌حالته همگام شد.

## نسخهٔ ۱۲۵
- تست مراحل لاگ پیش از تغییر منطق گسترش یافت: توقف یک‌باره، سکوت راه‌اندازی، حفظ مرحله در استراحت حرارتی، بازگشت بدون تکرار، بازیابی و استقلال کانال‌ها. `host_test_charge_labels.js` متن‌های دقیق انگلیسی و پنهان‌شدن حالت‌های داخلی را می‌سنجد. راهنمای نسخهٔ ۴ نیز با پیام‌های تازه تطبیق داده می‌شود.

## نسخهٔ ۱۲۶
- تستر فریم واقعی لاگ پیش از تغییر تولید با مرز دقیق HIGH، هیسترزیس، عدم تکرار، بازیابی، حد و هیسترزیس سفارشی گسترش یافت. متن دو رویداد و تجمیع هم‌زمان تست می‌شود؛ راهنمای ۵۱ ردیفی نسخهٔ ۵ همگام است.

## نسخهٔ ۱۲۷
- تست پیش از تغییر تولید: ثبت پرچم‌های خروجی و شارژ، عدم تکرار، سکوت رفع همهٔ پرچم‌ها و ثبت رخداد مجدد؛ متن‌های دو عنوان، اجتماع آن‌ها و حفظ پیام مستقل ورودی بررسی می‌شوند. راهنمای نسخهٔ ۶، ۵۰ ردیف دارد.

## نسخهٔ ۱۲۸
- پیش از اصلاح تولید، چهار بررسی متن و سطح دو رویداد Connected/Disconnected به تست برچسب‌ها اضافه شد. راهنمای مستقل نسخهٔ ۷ همگام شد؛ منطق ارتباط تغییر نکرد.

## نسخهٔ ۱۲۹
- پیش از اصلاح تولید، ۱۷ بررسی متن/سطح برای روشن‌شدن، تغییر نسخه، ترکیب هر دو با یادداشت ولتاژ قبلی، عدم تکرار نسخه و Input ON/OFF همراه اضافه‌ولتاژ اضافه شد. راهنمای مستقل نسخهٔ ۸ همگام شد.
