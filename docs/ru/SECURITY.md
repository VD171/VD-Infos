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

> **Languages:** [English](../../SECURITY.md) · [العربية](../ar/SECURITY.md) · [Čeština](../cs/SECURITY.md) · [Deutsch](../de/SECURITY.md) · [Español](../es/SECURITY.md) · [فارسی](../fa/SECURITY.md) · [Français](../fr/SECURITY.md) · [हिन्दी](../hi/SECURITY.md) · [Bahasa Indonesia](../id/SECURITY.md) · [Italiano](../it/SECURITY.md) · [日本語](../ja/SECURITY.md) · [한국어](../ko/SECURITY.md) · [Nederlands](../nl/SECURITY.md) · [Polski](../pl/SECURITY.md) · [Português](../pt/SECURITY.md) · Русский · [Svenska](../sv/SECURITY.md) · [ไทย](../th/SECURITY.md) · [Türkçe](../tr/SECURITY.md) · [Українська](../uk/SECURITY.md) · [Tiếng Việt](../vi/SECURITY.md) · [中文](../zh/SECURITY.md)

---

# Политика безопасности

VD Infos, это инструмент конфиденциальности, который читает чувствительное состояние устройства, поэтому сообщения о безопасности
воспринимаются серьёзно.

## Сообщение об уязвимости

Пожалуйста, сообщайте о проблемах безопасности **приватно**, а не в публичном issue:

- Электронная почта **vd.priv8@pm.me**.
- Опишите проблему, затронутую версию и как её воспроизвести.
- Если это касается раскрытия данных, опишите класс проблемы, вам не нужно прикладывать
  рабочий эксплойт.

Вы получите ответ так скоро, как это возможно. Пожалуйста, дайте разумный срок на исправление
проблемы до любого публичного раскрытия.

## Что считается проблемой безопасности

Из-за того, что VD Infos обещает, особенно важны следующие:

- Всё, что заставило бы приложение достать до сети или отправить любое показание за пределы
  устройства.
- Всё, что просочило бы значение, несущее идентичность, в отправленный или сохранённый **экспорт**
  (серийный номер, IMEI, MAC-адрес, рекламный идентификатор и тому подобное) несмотря на маскирование.
- Всё, что позволяет другому приложению прочитать приватный файл отчёта, который должен быть
  читаем только самим приложением или root.

## Что не является проблемой безопасности

- Показание, которое выглядит «неправильным», но является честным значением, которое вернул метод. VD Infos
  сообщает, что сказал каждый метод, читать сравнение вам самим. Смотрите
  [руководство пользователя](USER-GUIDE.md).
- Показание, помеченное как недоступное. Это означает, что метод не смог прочитать это значение на вашем
  устройстве, что само по себе часть сравнения.

## Поддерживаемые версии

Поддерживается только последняя выпущенная версия. Пожалуйста, воспроизведите на последней сборке
перед тем, как сообщать.

<!-- doc-footer -->

---

> _Эта документация создана с помощью Claude (Anthropic) и поддерживается VD171. Исправления и улучшения приветствуются, см. [CONTRIBUTING.md](CONTRIBUTING.md)._
