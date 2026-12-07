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

# VD Infos

<p align="center">
  <img src="images/logo-wordmark.png" alt="VD Infos" width="320">
</p>

<p align="center">
  <a href="https://github.com/VD171/VD-Infos/releases/latest"><img src="https://img.shields.io/github/v/release/VD171/VD-Infos?label=release&color=0D9488" alt="Release"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/license-AGPL--3.0--or--later-1a7f37" alt="License"></a>
  <a href="https://github.com/VD171/VD-Infos/releases"><img src="https://img.shields.io/github/downloads/VD171/VD-Infos/total?label=downloads&color=8250df" alt="Downloads"></a>
  <a href="https://github.com/VD171/VD-Infos/stargazers"><img src="https://img.shields.io/github/stars/VD171/VD-Infos?color=d29922" alt="Stars"></a>
</p>

<p align="center">
  <b>Отладчик методов устройства.</b><br>
  Читайте каждое значение устройства всеми методами, способными его прочитать, и выстраивайте их рядом для сравнения.
</p>

<p align="center">
  <a href="https://github.com/VD171/VD-Infos/releases">Releases</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki">Вики</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/USER-GUIDE">Руководство пользователя</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/AI-AGENTS">ИИ-агенты</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/EXPORT-FORMAT">Формат экспорта</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/ARCHITECTURE">Архитектура</a> ·
  <a href="CATALOG.md">Каталог</a> ·
  <a href="CHANGELOG.md">Changelog</a> ·
  <a href="https://xdaforums.com/t/VD-Infos.4097379/">XDA thread</a>
</p>

> **Languages:** [English](README.md) · [العربية](README.ar.md) · [Čeština](README.cs.md) · [Deutsch](README.de.md) · [Español](README.es.md) · [فارسی](README.fa.md) · [Français](README.fr.md) · [हिन्दी](README.hi.md) · [Bahasa Indonesia](README.id.md) · [Italiano](README.it.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Português](README.pt.md) · Русский · [Svenska](README.sv.md) · [ไทย](README.th.md) · [Türkçe](README.tr.md) · [Українська](README.uk.md) · [Tiếng Việt](README.vi.md) · [中文](README.zh.md)

<p align="center">
  <img src="images/vdinfos-01.png" height="420"/>
  <img src="images/vdinfos-02.png" height="420"/>
  <img src="images/vdinfos-03.png" height="420"/>
</p>

---

Android является очень мощной и гибкой операционной системой, о чём никто не говорит: все ваши персональные данные и конфиденциальная информация доступны каждому приложению, которое вы устанавливаете, и защищаться от такого вторжения в приватность обязательно. VD Infos показывает пример того, что можно считать с вашего устройства, и делает это как *отладчик методов*: для каждого факта он читает значение **всеми методами, способными его прочитать**: API фреймворка, нативные интерфейсы, команды shell, системные менеджеры, content provider'ы, файлы, syscall'ы и аппаратный attestation ключа (TEE), и выстраивает их рядом для сравнения. Когда одно чтение расходится с остальными, что-то посередине переписывает эту поверхность: фреймворк-хук, спуфер, resolver-shim. **НИКАКАЯ ИНФОРМАЦИЯ НЕ СОХРАНЯЕТСЯ, НЕ ОТПРАВЛЯЕТСЯ И НЕ ПЕРЕДАЁТСЯ НИ В КАКОЙ ФАЙЛ¹ ИЛИ НА СЕРВЕР**: всё работает на устройстве, значения, несущие идентичность, замаскированы, пока вы их не раскроете, а отчёт покидает устройство только когда вы явно делитесь им или сохраняете, при желании заблокируйте доступ в интернет фаерволом или просто отключите его.

> **¹ Исключение:** каждое сканирование сохраняет полный отчёт в приватном хранилище приложения (`files/last_snapshot.json`). Прочитать его может только само приложение или root, следующее сканирование перезаписывает его, и он никогда не покидает устройство. Он нужен, чтобы ИИ-агенты могли прочитать полный результат, см. **Для ИИ-агентов: полный отчёт в JSON**.

## Что проверяет

Каждый пункт читается всеми методами, способными его прочитать (Java SDK / нативный / shell), и сравнивается бок о бок:

* **~488 системных свойств** читаются по нескольким независимым путям: Java API, нативный интерфейс свойств и shell-команда `getprop`, вызванная разными способами, затем выстраиваются рядом и сравниваются. Поскольку эти пути проходят не все через один и тот же слой, значение, переписанное на одном, но не на другом, проявляется как расхождение.
* **Идентичность устройства**: модель, производитель, бренд, device, product, board, hardware, fingerprint, bootloader, build id/tags/type, каждое поле `Build.*` против всех его вариантов `ro.product.*` (system/vendor/odm), нативно и через shell.
* **Идентификаторы**: serial (много геттеров), Android ID (settings и provider), GSF ID, advertising ID, IMEI/primary IMEI/MEID/IMSI/ICCID, user serial.
* **Телефония**: поверхность TelephonyManager (оператор, SIM, сеть, роуминг...), SubscriptionManager (multi-SIM), cell info.
* **Сеть**: **MAC** по интерфейсам (`NetworkInterface` vs `/sys/class/net` vs shell), Wi-Fi (SSID/BSSID/IP/MAC), Bluetooth, DNS.
* **Ядро / процесс / система**: `uname`, boot id, uptime, UID/PID, SELinux, часовой пояс, locale, окружение, запущенные службы/процессы.
* **Железо / медиа**: CPU, память, датчики, дисплей, камеры, system features, GPU, Widevine DRM ID.
* **Пакеты / аккаунты / WebView**: список и число установленных пакетов, дайджесты подписи по приложениям, подпись этого приложения, самоинспекция собственного пакета, перечисления разрешения интентов, аккаунты, число записей журнала звонков, user agent.
* **Соответствие sandbox**: низкоуровневые поверхности идентичности и ядра, плюс набор сервисов `dumpsys`, до которых корректно изолированное в песочнице приложение не должно иметь доступа. Для них приложение проверяет, правильно ли отказано в доступе, поверхность, достижимая там, где не должна быть, помечается для проверки.
* **Рекламные идентификаторы**: GAID через binder Play Services, плюс всё семейство ключей (AAID, OAID/VAID и `pps_*` от Huawei), прочёсанное по трём settings store.
* **Детекторы root / hook / эмулятора**: артефакты и признаки, оставляемые распространёнными менеджерами root, фреймворками-хуками и эмуляторами (Magisk, KernelSU, APatch, Xposed/LSPosed, Riru и подобными), плюс verified boot state.

## Загрузка и поддержка

В каждом релизе публикуются два APK: **SDK_35** нацелен на строгую современную песочницу и его следует использовать, **SDK_27** нацелен на более старый уровень API, полезен для сравнения. Оба ставятся на Android 8.0 и новее.

* Release (APK): https://github.com/VD171/VD-Infos/releases
* https://github.com/VD171/VD-Infos
* https://xdaforums.com/t/VD-Infos.4097379/
* https://t.me/RootDetected
* https://t.me/BlankAssistance

## ИИ-агенты

Сделано для ИИ-агентов и LLM-инструментов, которые работают с устройством через shell (ассистенты для программирования, скрипты анализа). Вместо чтения скриншотов агент читает весь результат одной командой:

```sh
su -c cat /data/data/ru.vd171.vdinfos/files/last_snapshot.json
```

* **Что внутри:** каждый зонд с вердиктом и значением всех линз, в том же JSON, что и кнопка экспорта. Экран показывает только первое чтение свёрнутого элемента, в файле есть все.
* **Когда обновляется:** в конце каждого сканирования, поэтому сначала запустите сканирование, в файле всегда самое свежее.
* **Требование:** root, потому что файл лежит в приватном хранилище приложения.

## Архитектура

```
core/model      неизменяемый домен: Lens, Category, Verdict, ProbeSpec, ProbeResult
probe/          NativeBridge (JNI), SystemProps (рефлексия), PropCatalog (данные)
                SemanticProbes, IntegrityProbes, ProbeRegistry
engine/         ProbeEngine: fan-out на корутинах, отдаёт результаты как Flow
data/           SnapshotStore (хранение + diff), Exporter (экспорт JSON/текст)
ui/             Jetpack Compose, Material 3, динамический цвет, живой прогресс
cpp/            native_probes.cpp: нативная линза, без зависимостей
```

* **Параллелизм**: Зонды разворачиваются на дефолтном диспетчере с ограниченным числом разрешений, результаты поступают в UI по мере готовности.
* **Ничего в фоне**: нет служб и нет запланированных сканов, приложение работает только пока открыто и само закрывается, когда простаивает.
* **Нативный слой**: маленькая `.so` без зависимостей, связанная по имени через `RegisterNatives`, намеренно крошечная и простая.

## Участие в разработке

Большинству вкладов не нужен Kotlin: списки лежат обычным текстом в `VDInfos/app/src/main/assets/data/`. Добавьте или удалите строку и откройте pull request.

* `*_apps.txt`: по одному имени пакета в строке
* `props.txt`: каталог системных свойств, `КАТЕГОРИЯ<tab>ключ`
* `spoof_keys.txt`: матрица спуфа настроек, `ключ:ТИП`
* `known_certs.txt`: каталог сертификатов подписи, `SHA-256<tab>владелец` (полный хеш, из настоящего APK через `apksigner verify --print-certs`)
* другие файлы `.txt`: тоже по одной записи в строке (фрагменты имён модулей ядра, имена в `/data/local/tmp`)

`#` начинает комментарий, пустые строки игнорируются. Некоторые файлы содержат несколько полей, разделённых пробелом или табуляцией, в строке, либо необязательные маркеры (`S` и `@field` в `props.txt`), сохраняйте форму строк, уже имеющихся в файле. Вклады кодом тоже приветствуются. Внося вклад, вы соглашаетесь, что он распространяется под AGPL-3.0-or-later этого проекта.

## Каталог

Справочники по сокрытию и обнаружению root (руководства, модули, фреймворки, детекторы) собраны в отдельном каталоге: [CATALOG.md](CATALOG.md).

## Благодарности

Особая благодарность **[frknkrc44](https://github.com/frknkrc44)**, разработчику **[HMA-OSS](https://github.com/frknkrc44/HMA-OSS)**, за вложенную заботу. HMA-OSS является тем местом, где применяются несколько исправлений, предлагаемых этим приложением: скрытие целевых приложений и настройка пресетов спуфа. И каждое упоминание его в приложении ведёт обратно к исходнику.

Его ссылки, каналы и как его поддержать: [HMA-OSS.md](HMA-OSS.md).

## Документация

- **[Вики](https://github.com/VD171/VD-Infos/wiki)**: вся документация, доступная онлайн на 22 языках.
- **[Руководство пользователя](https://github.com/VD171/VD-Infos/wiki/USER-GUIDE)**: установка, запуск сканирования, чтение результата и отправка отчёта.
- **[Для ИИ-агентов](https://github.com/VD171/VD-Infos/wiki/AI-AGENTS)** и **[Формат экспорта](https://github.com/VD171/VD-Infos/wiki/EXPORT-FORMAT)**: машиночитаемый отчёт и его схема.
- **[Архитектура](https://github.com/VD171/VD-Infos/wiki/ARCHITECTURE)** и **[Сборка](https://github.com/VD171/VD-Infos/wiki/BUILDING)**: как это работает и как это собрать.
- **[Конфиденциальность](https://github.com/VD171/VD-Infos/wiki/PRIVACY)**, **[Безопасность](https://github.com/VD171/VD-Infos/wiki/SECURITY)** и **[Кодекс поведения](https://github.com/VD171/VD-Infos/wiki/CODE_OF_CONDUCT)**: заявление о конфиденциальности и документы по управлению проектом.
- **[Каталог](CATALOG.md)**: справочники по сокрытию root и обнаружению (руководства, модули, фреймворки и детекторы).
- **[Список изменений](CHANGELOG.md)**: что изменилось в каждом выпуске.
- **[HMA-OSS](https://github.com/VD171/VD-Infos/wiki/HMA-OSS)**: модуль сокрытия приложений, на котором строятся исправления приложения (его ссылки, каналы и как его поддержать).
- **[Участие](https://github.com/VD171/VD-Infos/wiki/CONTRIBUTING)**: как добавлять цели обнаружения (в основном простые текстовые списки, Kotlin не нужен).

<!-- /vd-docs -->

## Смотрите также

- **[COPG-VD](https://github.com/VD171/COPG-VD)**: подмена глобального fingerprint устройства / Play Integrity, для всего устройства с областью действия для каждого приложения и WebUI.
- **[VDBackup](https://github.com/VD171/VD-Backup)**: полное резервное копирование и восстановление приложений и данных с правами root, полностью управляемое из WebUI.
- **[VD-dropbear](https://github.com/VD171/VD-dropbear)**: автономный SSH-демон с root-правами (Dropbear).
- **[VDGoogle](https://github.com/VD171/VD-Google)**: ваши сервисы Google (RCS, Wallet, аттестации Play Integrity), читаемые на вашем устройстве без интернета.
- **[VDInstaller](https://github.com/VD171/VD-Installer)**: беспроблемный root-установщик sideload для одиночных, пакетных и раздельных APK, с переключателем верификатора Play Protect и подменой источника установки.
- **[VDLiveUpdate](https://github.com/VD171/VDLiveUpdate)**: безфлешевый инкрементальный движок самообновления, встроенный в модули KernelSU/APatch/Magisk.
- **[VD-Modules](https://github.com/VD171/VD-Modules)**: дом и каталог Android-экосистемы VD171.
- **[@VictorGabriel7Dev/build.prop](https://github.com/VictorGabriel7Dev/build.prop)**: набор данных fingerprint-ов `build.prop` от Pixel (форк [@T3SL4](https://github.com/0x11DFE)).
- **[@VictorGabriel7Dev/mtproto-store](https://github.com/VictorGabriel7Dev/mtproto-store)**: используйте Telegram как объектное хранилище из крошечного CLI на Go.

## Контакты

- https://vd171.ru
- https://vd.priv8.ru
- https://vd171.github.io/VD-Modules/
- **Telegram:** @VD_Priv8 https://t.me/VD_Priv8
- **Channel:** @Priv8_VD https://t.me/Priv8_VD
- **Discord:** @VD.Priv8 https://discord.com/users/1296831918989639721
- **E-mail:** vd.priv8@pm.me
- **XDA-Developers:** @VD171 https://xdaforums.com/m/vd171.4699873/
- **XDA thread:** https://xdaforums.com/t/VD-Infos.4097379/
- **GitHub:** @VD171 https://github.com/VD171

## Лицензия

**GNU AGPL-3.0-or-later**: см. [LICENSE](LICENSE). Копилефт, включая сетевую оговорку: любой, кто запускает изменённую версию (даже как сервис), обязан предоставить её исходный код. Выбрана намеренно для исследовательского/анти-детекционного инструмента, чтобы форки оставались открытыми.

## Товарные знаки

VD Infos является независимым, неофициальным инструментом для исследований и диагностики. Он не связан, не одобрен и не спонсируется ни одним из поставщиков, чьё программное обеспечение, сервисы или знаки он читает, обнаруживает или называет (включая Google LLC и Android Open Source Project). "Android", "Google", "Google Play", "Play Integrity", "Widevine" и все прочие названия продуктов, логотипы и товарные знаки являются собственностью их владельцев. VD Infos лишь читает то, что уже есть на вашем устройстве, и ничего никуда не отправляет.

## Tags

`android` `privacy` `security` `root-detection` `hook-detection` `spoof-detection` `anti-detection` `tamper-detection` `device-fingerprint` `magisk` `kernelsu` `lsposed` `play-integrity` `attestation` `tee` `keystore` `scanner` `diagnostics` `reverse-engineering` `kotlin`

---

📣 **Подпишитесь на канал для обновлений:** @Priv8_VD https://t.me/Priv8_VD
