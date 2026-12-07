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

> **Languages:** [English](../../CONTRIBUTING.md) · العربية · [Čeština](../cs/CONTRIBUTING.md) · [Deutsch](../de/CONTRIBUTING.md) · [Español](../es/CONTRIBUTING.md) · [فارسی](../fa/CONTRIBUTING.md) · [Français](../fr/CONTRIBUTING.md) · [हिन्दी](../hi/CONTRIBUTING.md) · [Bahasa Indonesia](../id/CONTRIBUTING.md) · [Italiano](../it/CONTRIBUTING.md) · [日本語](../ja/CONTRIBUTING.md) · [한국어](../ko/CONTRIBUTING.md) · [Nederlands](../nl/CONTRIBUTING.md) · [Polski](../pl/CONTRIBUTING.md) · [Português](../pt/CONTRIBUTING.md) · [Русский](../ru/CONTRIBUTING.md) · [Svenska](../sv/CONTRIBUTING.md) · [ไทย](../th/CONTRIBUTING.md) · [Türkçe](../tr/CONTRIBUTING.md) · [Українська](../uk/CONTRIBUTING.md) · [Tiếng Việt](../vi/CONTRIBUTING.md) · [中文](../zh/CONTRIBUTING.md)

---

# المساهمة

شكرًا لاهتمامك بـ VD Infos. المساهمات مرحّب بها: قوائم الاكتشاف، والترجمات، وبلاغات
الأخطاء، والتوثيق، والكود. معظم المساهمات لا تحتاج إلى أي Kotlin.

## أسهل مساهمة: القوائم

معظم ما يبحث عنه التطبيق يعيش كـ **قوائم نص عادي** تحت
`VDInfos/app/src/main/assets/data/`، لا ككود. إضافة هدف أو إزالته هي تحرير سطر واحد وفتح
طلب سحب (pull request):

- `*_apps.txt`, اسم حزمة واحد لكل سطر.
- `props.txt`, كتالوج خصائص النظام، `CATEGORY<tab>key`.
- `spoof_keys.txt`, مصفوفة الإعدادات، `key:TYPE`.
- `known_certs.txt`, كتالوج شهادات التوقيع، `SHA-256<tab>owner` (التجزئة الكاملة، مأخوذة
  من APK حقيقي باستخدام `apksigner verify --print-certs`).
- ملفات `.txt` الأخرى, إدخال واحد لكل سطر (أجزاء من أسماء وحدات النواة، وأسماء الملفات،
  وهكذا).

يبدأ `#` تعليقًا وتُتجاهَل الأسطر الفارغة. بعض الملفات تحزم بضعة حقول مفصولة بمسافات أو
علامات جدولة لكل سطر، أو علامات اختيارية؛ حافظ على شكل الأسطر الموجودة بالفعل في الملف.

## القواعد الأساسية

- **VD Infos يقرأ الحقيقة ولا يزيّف شيئًا أبدًا.** يبلّغ بالضبط بما أعادته كل طريقة. لا
  تلطّف قراءة لتبدو أجمل، ولا تضف أي شيء يغيّر قيمة بدلًا من قراءتها.
- **الخصوصية مطلقة.** كل شيء يعمل على الجهاز. لا تضف أبدًا استدعاء شبكة، أو أي شيء يرسل
  قراءة خارج الجهاز.
- **الصادرات تبقى مُقنَّعة.** القيم الحاملة للهوية مُقنَّعة في تقرير مُشارَك. أبقِها كذلك.

## الترجمات

الترجمات مساهمة قيّمة. يُترجَم الـ readme لكل لغة (`README.<lang>.md`)، وسلاسل التطبيق لكل
لغة، وهذا التوثيق تحت `docs/<lang>/`. حافظ على اتساق المصطلحات ضمن اللغة، وطابق النبرة
القائمة، ولا تترجم أبدًا آليًا مصطلحًا تقنيًا لست متأكدًا منه.

## الإبلاغ عن خطأ

افتح مشكلة مع موديل جهازك، وإصدار Android، وإذا كانت عن قراءة، مع **تصدير** مُشارَك (قيمه
الحاملة للهوية مُقنَّعة). التصدير مبني لهذا بالضبط.

## الكود

- ابنِ release، لا debug أبدًا. اختبر على جهاز حقيقي. انظر [البناء](BUILDING.md).
- أبقِ التعليقات خارج الكود؛ الأسماء تشرح المقصد. الترويسة الوحيدة هي بانر الترخيص في أعلى
  كل ملف مصدري.
- طابق النمط القائم وأبقِ التغييرات مركّزة.

## الترخيص

بالمساهمة توافق على أن مساهمتك مرخّصة بموجب **GNU AGPL-3.0-or-later** الخاصة بالمشروع.

<!-- doc-footer -->

---

> _تم إنشاء هذا التوثيق باستخدام Claude (Anthropic) ويتولى صيانته VD171. التصحيحات والتحسينات مرحّب بها؛ راجع [CONTRIBUTING.md](CONTRIBUTING.md)._
