<!--
  ======================================================================
   VD INFOS  ::  method debugger
   Read every device info by every method, then compare.

   Copyright (C) 2026  VD171
   SPDX-License-Identifier: AGPL-3.0-or-later

   Free software under the GNU AGPL v3 or later. NETWORK COPYLEFT: run a
   modified version, even as a service, and you MUST offer its source.

   Site           : https://vd171.ru
   Site           : https://vd.priv8.ru
   Site           : https://vd171.github.io/VD-Modules/
   Source         : https://github.com/VD171/VD-Infos
   GitHub         : @VD171 https://github.com/VD171
   XDA-Developers : @VD171 https://xdaforums.com/m/vd171.4699873/
   XDA thread     : https://xdaforums.com/t/VD-Infos.4097379/
   Telegram       : @VD_Priv8 https://t.me/VD_Priv8
   Channel        : @Priv8_VD https://t.me/Priv8_VD
   Discord        : @VD.Priv8 https://discord.com/users/1296831918989639721
   E-mail         : vd.priv8@pm.me
  ======================================================================
-->

> **Languages:** [English](../../CONTRIBUTING.md) · [العربية](../ar/CONTRIBUTING.md) · [Čeština](../cs/CONTRIBUTING.md) · [Deutsch](../de/CONTRIBUTING.md) · [Español](../es/CONTRIBUTING.md) · فارسی · [Français](../fr/CONTRIBUTING.md) · [हिन्दी](../hi/CONTRIBUTING.md) · [Bahasa Indonesia](../id/CONTRIBUTING.md) · [Italiano](../it/CONTRIBUTING.md) · [日本語](../ja/CONTRIBUTING.md) · [한국어](../ko/CONTRIBUTING.md) · [Nederlands](../nl/CONTRIBUTING.md) · [Polski](../pl/CONTRIBUTING.md) · [Português](../pt/CONTRIBUTING.md) · [Русский](../ru/CONTRIBUTING.md) · [Svenska](../sv/CONTRIBUTING.md) · [ไทย](../th/CONTRIBUTING.md) · [Türkçe](../tr/CONTRIBUTING.md) · [Українська](../uk/CONTRIBUTING.md) · [Tiếng Việt](../vi/CONTRIBUTING.md) · [中文](../zh/CONTRIBUTING.md)

---

# مشارکت

از علاقه‌تان به VD Infos سپاسگزاریم. مشارکت‌ها خوش‌آمدند: فهرست‌های تشخیص،
ترجمه‌ها، گزارش‌های باگ، مستندات و کد. بیشتر مشارکت‌ها به هیچ Kotlin نیاز ندارند.

## آسان‌ترین مشارکت: فهرست‌ها

بیشترِ آنچه برنامه به‌دنبالش است به‌صورت **فهرست‌های متن ساده** زیر
`VDInfos/app/src/main/assets/data/` زندگی می‌کند، نه به‌صورت کد. افزودن یا برداشتن یک هدف ویرایش
یک خط و گشودن یک pull request است:

- `*_apps.txt`, یک نام بسته در هر خط.
- `props.txt`, کاتالوگ ویژگی‌های سیستم، `CATEGORY<tab>key`.
- `spoof_keys.txt`, ماتریس تنظیمات، `key:TYPE`.
- `known_certs.txt`, کاتالوگ گواهی‌های امضا، `SHA-256<tab>owner` (هشِ
  کامل، گرفته‌شده از یک APK واقعی با `apksigner verify --print-certs`).
- دیگر فایل‌های `.txt`, یک ورودی در هر خط (پاره‌های نام ماژول‌های هسته، نام‌های فایل،
  و به همین ترتیب).

یک `#` یک توضیح را آغاز می‌کند و خط‌های خالی نادیده گرفته می‌شوند. برخی فایل‌ها چند فیلد جدا‌شده با فاصله یا
تب در هر خط، یا نشانگرهای اختیاری را جا می‌دهند؛ شکل خط‌هایی را که از پیش
در فایل هستند حفظ کنید.

## قواعد پایه

- **VD Infos حقیقت را می‌خواند و هرگز چیزی را جعل نمی‌کند.** آنچه را که هر متد
  برگرداند، دقیقاً، گزارش می‌دهد. یک خوانش را برای زیباتر جلوه‌دادن نرم نکنید، و
  چیزی را که یک مقدار را تغییر دهد به‌جای خواندن آن نیفزایید.
- **حریم خصوصی مطلق است.** همه‌چیز روی دستگاه اجرا می‌شود. هرگز یک فراخوانی شبکه، یا
  هرچیزی را که یک خوانش را از دستگاه بیرون بفرستد نیفزایید.
- **خروجی‌ها پوشانده می‌مانند.** مقادیر هویت‌دار در یک گزارش به‌اشتراک‌گذاشته‌شده پوشانده می‌شوند. همین‌گونه
  نگه‌شان دارید.

## ترجمه‌ها

ترجمه‌ها مشارکتی ارزشمندند. readme به‌ازای هر زبان ترجمه می‌شود
(`README.<lang>.md`)، رشته‌های برنامه به‌ازای هر زبان، و این مستندات زیر
`docs/<lang>/`. اصطلاح‌شناسی را درون یک زبان یکدست نگه دارید، با لحن موجود همخوان باشید،
و هرگز یک اصطلاح فنی را که از آن مطمئن نیستید ماشینی ترجمه نکنید.

## گزارش یک باگ

یک مسئله با مدل دستگاهتان، نسخهٔ اندروید، و، اگر دربارهٔ یک خوانش است، یک
**خروجیِ** به‌اشتراک‌گذاشته‌شده (مقادیر هویت‌دارش پوشانده شده‌اند) بگشایید. خروجی دقیقاً برای
همین ساخته شده است.

## کد

- release بسازید، هرگز debug. روی یک دستگاه واقعی آزمایش کنید. [ساختن](BUILDING.md) را ببینید.
- توضیح‌ها را بیرون از کد نگه دارید؛ نام‌ها نیت را توضیح می‌دهند. تنها سرنوشته بنرِ
  مجوز در بالای هر فایل منبع است.
- با سبک موجود همخوان باشید و تغییرها را متمرکز نگه دارید.

## مجوز

با مشارکت می‌پذیرید که مشارکت شما تحت
**GNU AGPL-3.0-or-later** پروژه مجوز می‌گیرد.

<!-- doc-footer -->

---

> _این مستندات با Claude (Anthropic) تولید شده و توسط VD171 نگهداری می‌شود. اصلاحات و بهبودها خوش‌آمد است؛ به [CONTRIBUTING.md](CONTRIBUTING.md) مراجعه کنید._
