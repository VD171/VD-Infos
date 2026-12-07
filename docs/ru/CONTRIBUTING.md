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

> **Languages:** [English](../../CONTRIBUTING.md) · [العربية](../ar/CONTRIBUTING.md) · [Čeština](../cs/CONTRIBUTING.md) · [Deutsch](../de/CONTRIBUTING.md) · [Español](../es/CONTRIBUTING.md) · [فارسی](../fa/CONTRIBUTING.md) · [Français](../fr/CONTRIBUTING.md) · [हिन्दी](../hi/CONTRIBUTING.md) · [Bahasa Indonesia](../id/CONTRIBUTING.md) · [Italiano](../it/CONTRIBUTING.md) · [日本語](../ja/CONTRIBUTING.md) · [한국어](../ko/CONTRIBUTING.md) · [Nederlands](../nl/CONTRIBUTING.md) · [Polski](../pl/CONTRIBUTING.md) · [Português](../pt/CONTRIBUTING.md) · Русский · [Svenska](../sv/CONTRIBUTING.md) · [ไทย](../th/CONTRIBUTING.md) · [Türkçe](../tr/CONTRIBUTING.md) · [Українська](../uk/CONTRIBUTING.md) · [Tiếng Việt](../vi/CONTRIBUTING.md) · [中文](../zh/CONTRIBUTING.md)

---

# Участие

Спасибо за ваш интерес к VD Infos. Вклады приветствуются: списки обнаружения,
переводы, сообщения об ошибках, документация и код. Большинству вкладов Kotlin не нужен.

## Самый простой вклад: списки

Большая часть того, что приложение ищет, живёт как **списки обычного текста** под
`VDInfos/app/src/main/assets/data/`, а не как код. Добавить или удалить цель, это отредактировать
одну строку и открыть pull request:

- `*_apps.txt`, одно имя пакета на строку.
- `props.txt`, каталог системных свойств, `CATEGORY<tab>key`.
- `spoof_keys.txt`, матрица settings, `key:TYPE`.
- `known_certs.txt`, каталог подписывающих сертификатов, `SHA-256<tab>owner` (полный
  хеш, взятый из настоящего APK через `apksigner verify --print-certs`).
- другие файлы `.txt`, одна запись на строку (фрагменты имён модулей ядра, имена файлов
  и так далее).

`#` начинает комментарий, а пустые строки игнорируются. Некоторые файлы упаковывают несколько полей, разделённых пробелом
или табуляцией, на строку, либо необязательные маркеры, сохраняйте форму строк, уже имеющихся
в файле.

## Основные правила

- **VD Infos читает правду и никогда ничего не подделывает.** Он сообщает то, что каждый метод
  вернул, в точности. Не смягчайте показание, чтобы оно выглядело приятнее, и не добавляйте
  ничего, что меняло бы значение вместо того, чтобы его читать.
- **Конфиденциальность абсолютна.** Всё работает на устройстве. Никогда не добавляйте сетевой вызов или
  что-либо, что отправляет показание за пределы устройства.
- **Экспорт остаётся замаскированным.** Значения, несущие идентичность, маскируются в отправленном отчёте. Держите
  это так.

## Переводы

Переводы, ценный вклад. Readme переводится по языкам
(`README.<lang>.md`), строки приложения по языкам, а эта документация под
`docs/<lang>/`. Сохраняйте терминологию согласованной в пределах языка, соответствуйте существующему тону
и никогда не переводите машинно технический термин, в котором вы не уверены.

## Сообщение об ошибке

Откройте issue с моделью вашего устройства, версией Android и, если это о показании, отправленным
**экспортом** (его значения, несущие идентичность, замаскированы). Экспорт создан именно
для этого.

## Код

- Собирайте release, никогда debug. Тестируйте на настоящем устройстве. Смотрите [Сборка](BUILDING.md).
- Держите комментарии вне кода, имена объясняют намерение. Единственный заголовок, это баннер
  лицензии наверху каждого файла-исходника.
- Соответствуйте существующему стилю и держите изменения сфокусированными.

## Лицензия

Внося вклад, вы соглашаетесь, что ваш вклад лицензируется под проектной
**GNU AGPL-3.0-or-later**.

<!-- doc-footer -->

---

> _Эта документация создана с помощью Claude (Anthropic) и поддерживается VD171. Исправления и улучшения приветствуются, см. [CONTRIBUTING.md](CONTRIBUTING.md)._
