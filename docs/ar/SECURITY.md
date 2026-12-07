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

> **Languages:** [English](../../SECURITY.md) · العربية · [Čeština](../cs/SECURITY.md) · [Deutsch](../de/SECURITY.md) · [Español](../es/SECURITY.md) · [فارسی](../fa/SECURITY.md) · [Français](../fr/SECURITY.md) · [हिन्दी](../hi/SECURITY.md) · [Bahasa Indonesia](../id/SECURITY.md) · [Italiano](../it/SECURITY.md) · [日本語](../ja/SECURITY.md) · [한국어](../ko/SECURITY.md) · [Nederlands](../nl/SECURITY.md) · [Polski](../pl/SECURITY.md) · [Português](../pt/SECURITY.md) · [Русский](../ru/SECURITY.md) · [Svenska](../sv/SECURITY.md) · [ไทย](../th/SECURITY.md) · [Türkçe](../tr/SECURITY.md) · [Українська](../uk/SECURITY.md) · [Tiếng Việt](../vi/SECURITY.md) · [中文](../zh/SECURITY.md)

---

# سياسة الأمان

VD Infos أداة خصوصية تقرأ حالة جهاز حساسة، لذا تؤخذ بلاغات الأمان على محمل الجد.

## الإبلاغ عن ثغرة

يرجى الإبلاغ عن مشكلات الأمان **بشكل خاص**، لا في مشكلة عامة:

- البريد الإلكتروني **vd.priv8@pm.me**.
- صِف المشكلة، والإصدار المتأثر، وكيفية إعادة إنتاجها.
- إذا كانت تتعلق بكشف بيانات، فصِف صنف المشكلة؛ لست بحاجة إلى إرفاق استغلال عامل.

ستحصل على رد في أقرب وقت ممكن. يرجى إعطاء مهلة معقولة لإصلاح المشكلة قبل أي كشف علني.

## ما يُعدّ مشكلة أمان

بسبب ما يَعِد به VD Infos، هذه مهمة بشكل خاص:

- أي شيء يجعل التطبيق يصل إلى الشبكة، أو يرسل أي قراءة خارج الجهاز.
- أي شيء يُسرِّب قيمة حاملة للهوية إلى **تصدير** مُشارَك أو محفوظ (رقم تسلسلي أو IMEI أو
  عنوان MAC أو معرّف إعلان وما شابه) رغم التقنيع.
- أي شيء يتيح لتطبيق آخر قراءة ملف التقرير الخاص المفترض أن يكون قابلًا للقراءة فقط
  للتطبيق نفسه أو للـ root.

## ما ليس مشكلة أمان

- قراءة تبدو "خاطئة" لكنها القيمة الصادقة التي أعادتها طريقة. VD Infos يبلّغ بما قالته كل
  طريقة؛ وقراءة المقارنة أمر متروك لك. انظر [دليل المستخدم](USER-GUIDE.md).
- قراءة مُعلَّمة بأنها غير متوفرة. يعني ذلك أن طريقة لم تستطع قراءة تلك القيمة على جهازك،
  وهو في حد ذاته جزء من المقارنة.

## الإصدارات المدعومة

يُدعَم فقط آخر إصدار صادر. يرجى إعادة الإنتاج على أحدث بنية قبل الإبلاغ.

<!-- doc-footer -->

---

> _تم إنشاء هذا التوثيق باستخدام Claude (Anthropic) ويتولى صيانته VD171. التصحيحات والتحسينات مرحّب بها؛ راجع [CONTRIBUTING.md](CONTRIBUTING.md)._
