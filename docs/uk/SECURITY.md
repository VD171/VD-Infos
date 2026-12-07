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

> **Languages:** [English](../../SECURITY.md) · [العربية](../ar/SECURITY.md) · [Čeština](../cs/SECURITY.md) · [Deutsch](../de/SECURITY.md) · [Español](../es/SECURITY.md) · [فارسی](../fa/SECURITY.md) · [Français](../fr/SECURITY.md) · [हिन्दी](../hi/SECURITY.md) · [Bahasa Indonesia](../id/SECURITY.md) · [Italiano](../it/SECURITY.md) · [日本語](../ja/SECURITY.md) · [한국어](../ko/SECURITY.md) · [Nederlands](../nl/SECURITY.md) · [Polski](../pl/SECURITY.md) · [Português](../pt/SECURITY.md) · [Русский](../ru/SECURITY.md) · [Svenska](../sv/SECURITY.md) · [ไทย](../th/SECURITY.md) · [Türkçe](../tr/SECURITY.md) · Українська · [Tiếng Việt](../vi/SECURITY.md) · [中文](../zh/SECURITY.md)

---

# Політика безпеки

VD Infos, це інструмент конфіденційності, що зчитує чутливий стан пристрою, тож звіти про безпеку
сприймаються серйозно.

## Повідомлення про вразливість

Будь ласка, повідомляйте про проблеми безпеки **приватно**, а не у публічній задачі:

- Електронна пошта **vd.priv8@pm.me**.
- Опишіть проблему, уражену версію та як її відтворити.
- Якщо вона стосується розкриття даних, опишіть клас проблеми, вам не потрібно додавати робочий
  експлойт.

Ви отримаєте відповідь якомога швидше. Будь ласка, дайте розумне вікно часу на виправлення
проблеми перед будь-яким публічним розголошенням.

## Що вважається проблемою безпеки

Через те, що обіцяє VD Infos, особливо важливі ось ці:

- Будь-що, що змусило б застосунок дістатися мережі чи надіслати будь-яке зчитування за межі
  пристрою.
- Будь-що, що витікало б значення, яке несе особу, у поширений чи збережений **експорт**
  (серійний номер, IMEI, MAC-адресу, рекламний ідентифікатор тощо) попри маскування.
- Будь-що, що дозволяє іншому застосунку прочитати приватний файл звіту, який має бути читаним
  лише самим застосунком або root.

## Що не є проблемою безпеки

- Зчитування, яке виглядає "неправильним", але є чесним значенням, що його повернув метод.
  VD Infos повідомляє те, що сказав кожен метод, читати порівняння вам. Див.
  [посібник користувача](USER-GUIDE.md).
- Зчитування, позначене як недоступне. Це означає, що метод не зміг зчитати це значення на вашому
  пристрої, що саме по собі є частиною порівняння.

## Підтримувані версії

Підтримується лише остання випущена версія. Будь ласка, відтворіть на найновішій збірці перед
повідомленням.

<!-- doc-footer -->

---

> _Ця документація створена за допомогою Claude (Anthropic) і підтримується VD171. Виправлення та покращення вітаються, див. [CONTRIBUTING.md](CONTRIBUTING.md)._
