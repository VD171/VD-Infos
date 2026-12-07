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

> **Languages:** [English](../ARCHITECTURE.md) · العربية · [Čeština](../cs/ARCHITECTURE.md) · [Deutsch](../de/ARCHITECTURE.md) · [Español](../es/ARCHITECTURE.md) · [فارسی](../fa/ARCHITECTURE.md) · [Français](../fr/ARCHITECTURE.md) · [हिन्दी](../hi/ARCHITECTURE.md) · [Bahasa Indonesia](../id/ARCHITECTURE.md) · [Italiano](../it/ARCHITECTURE.md) · [日本語](../ja/ARCHITECTURE.md) · [한국어](../ko/ARCHITECTURE.md) · [Nederlands](../nl/ARCHITECTURE.md) · [Polski](../pl/ARCHITECTURE.md) · [Português](../pt/ARCHITECTURE.md) · [Русский](../ru/ARCHITECTURE.md) · [Svenska](../sv/ARCHITECTURE.md) · [ไทย](../th/ARCHITECTURE.md) · [Türkçe](../tr/ARCHITECTURE.md) · [Українська](../uk/ARCHITECTURE.md) · [Tiếng Việt](../vi/ARCHITECTURE.md) · [中文](../zh/ARCHITECTURE.md)

---

# البنية

هذه خريطة عالية المستوى لكيفية تركيب VD Infos. تصف شكل التطبيق، لا كتالوج ما يقرأه: فالغاية
من مُصحِّح الطرق هي وضع كل قراءة أمامك، وقراءتها أمر متروك لك على جهازك الخاص.

## أهداف التصميم

- **قيمة واحدة، كل طريقة.** لكل معلومة، اقرأها عبر كل طريقة يمكنها قراءتها وصفّ القراءات.
  المُصحِّح يُظهر الأدلة؛ ولا يصدر حكمًا.
- **على الجهاز وهادئ.** لا شبكة، لا حساب، لا عمل في الخلفية. يعمل التطبيق فقط أثناء فتحه.
- **قابل للقراءة بواسطة الآلات.** النتيجة بأكملها مستند واحد قابل للقراءة آليًا، بحيث تحصل
  أداة على الصورة نفسها التي يحصل عليها الشخص. انظر [وكلاء الذكاء الاصطناعي](AI-AGENTS.md).
- **صغير حيث يهمّ.** يُبقى المكوّن الأصلي صغيرًا وبسيطًا عن قصد.

## العدسات

*العدسة* هي طريقة واحدة لقراءة قيمة. تُقرأ القيمة نفسها عبر عدة عدسات حتى يمكن مقارنتها:

| العدسة | ما هي |
|---|---|
| **Java / SDK** | واجهة المنصة البرمجية التي يستدعيها تطبيق عادي. |
| **أصلي / JNI** | القيمة نفسها مقروءة من الكود الأصلي. |
| **Shell عبر JVM** | أمر shell تُطلقه الـ JVM. |
| **Shell عبر JNI** | الأمر نفسه مُطلَق من الكود الأصلي. |
| **TEE / إشهاد** | شهادة مفاتيح مدعومة بالعتاد، حيث تنطبق. |

صفّ العدسات هو الفكرة كلها: يُظهر التطبيق أين تتفق القراءات وأين تختلف. وما يعنيه الاختلاف
لقيمة معيّنة، على جهاز معيّن، أمر متروك لك لتقرأه.

## كيف يجري الفحص

```
core/model      immutable domain: Lens, Category, Verdict, ProbeSpec, ProbeResult
probe/          the probes and the bridges they use (JNI, reflection, data lists)
engine/         ProbeEngine: parallel fan-out, streams results as they land
data/           SnapshotStore (persist the report), Exporter (share as JSON / text)
ui/             Jetpack Compose, Material 3, dynamic colour, live progress
cpp/            native_probes.cpp: the native lens, dependency-free
```

- **التوازي.** تتوزّع المسابير عبر موزِّع بعدد تصاريح محدود؛ وتُبثّ النتائج إلى الواجهة فور
  اكتمالها، مع مؤشر تقدّم حيّ.
- **لا شيء في الخلفية.** لا خدمات ولا فحوص مجدولة. يقرأ التطبيق فقط أثناء فتحه ويغلق نفسه
  عند تركه خاملًا.
- **الطبقة الأصلية.** ملف `.so` صغير واحد دون تبعيات، مربوط بالاسم عبر `RegisterNatives`،
  يُبقى صغيرًا وبسيطًا عن قصد.

## التقرير

كل فحص يُنتج `Snapshot`: الوقت الذي أُخذ فيه، وإصدار التطبيق، وقائمة نتائج، واحدة لكل
مسبار، كل منها بقراءات من كل عدسة وحكم عن كيفية ارتباطها. يحفظ التطبيق هذا في التخزين الخاص
بعد كل فحص ويمكنه تصدير البيانات نفسها. البنية موثّقة بوصفها [صيغة التصدير](EXPORT-FORMAT.md).

## توسيعه

معظم ما يبحث عنه التطبيق يعيش كـ **قوائم نص عادي** تحت
`assets/data/`، لا ككود. إضافة هدف أو إزالته هي تحرير سطر واحد. انظر
[المساهمة](CONTRIBUTING.md).

## ما لا يفعله VD Infos أبدًا

- لا يغيّر أبدًا شيئًا في نظامك. إنه يقرأ ويقارن فقط.
- لا يتحدث أبدًا إلى الشبكة. يعمل بالكامل دون اتصال.
- لا يعمل أبدًا في الخلفية، ولا يجدول فحصًا، ولا يُبقي خدمة على قيد التشغيل.
- لا يرسل أبدًا قراءة إلى أي مكان. لا يغادر تقرير الجهاز إلا عندما تشاركه أو تحفظه، مع تقنيع
  القيم الحاملة للهوية.

<!-- doc-footer -->

---

> _تم إنشاء هذا التوثيق باستخدام Claude (Anthropic) ويتولى صيانته VD171. التصحيحات والتحسينات مرحّب بها؛ راجع [CONTRIBUTING.md](CONTRIBUTING.md)._
