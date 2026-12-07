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

> **Languages:** [English](../BUILDING.md) · [العربية](../ar/BUILDING.md) · [Čeština](../cs/BUILDING.md) · Deutsch · [Español](../es/BUILDING.md) · [فارسی](../fa/BUILDING.md) · [Français](../fr/BUILDING.md) · [हिन्दी](../hi/BUILDING.md) · [Bahasa Indonesia](../id/BUILDING.md) · [Italiano](../it/BUILDING.md) · [日本語](../ja/BUILDING.md) · [한국어](../ko/BUILDING.md) · [Nederlands](../nl/BUILDING.md) · [Polski](../pl/BUILDING.md) · [Português](../pt/BUILDING.md) · [Русский](../ru/BUILDING.md) · [Svenska](../sv/BUILDING.md) · [ไทย](../th/BUILDING.md) · [Türkçe](../tr/BUILDING.md) · [Українська](../uk/BUILDING.md) · [Tiếng Việt](../vi/BUILDING.md) · [中文](../zh/BUILDING.md)

---

# VD Infos bauen

VD Infos ist ein Standard-Android-Gradle-Projekt: Kotlin und Jetpack Compose, mit einer
kleinen nativen Linse in C++, die über das NDK gebaut wird. CI kann es bauen, und Sie
können es lokal reproduzieren.

## Voraussetzungen

- Ein JDK (17 bis 21) und das Android SDK.
- Das Android NDK und CMake für die native Linse (das Gradle-Android-Plugin holt ein
  passendes CMake, wenn Sie die `cmake`-Komponente des SDK haben).
- `minSdk` 26, sodass Builds auf Android 8.0 und neuer laufen.

## Schnellstart

```sh
# build both flavors, release
./gradlew assembleRelease
```

Dies erzeugt **zwei APKs**, eines pro Flavor:

- **modern** (`SDK_35`), die strikte moderne Sandbox, der zu verwendende Build.
- **compat** (`SDK_27`), ein älteres API-Ziel, nur für den direkten Vergleich.

Die Ausgaben landen in:

```
app/build/outputs/apk/modern/release/VDInfos-v<ver>-SDK_35-release.apk
app/build/outputs/apk/compat/release/VDInfos-v<ver>-SDK_27-release.apk
```

Um beim Iterieren nur einen Flavor zu bauen:

```sh
./gradlew assembleModernRelease   # SDK_35 only
./gradlew assembleCompatRelease   # SDK_27 only
```

## Signierung

Release-Builds werden mit einem Schlüssel signiert, der **lokal und nicht eingecheckt**
ist (der Keystore und seine Eigenschaften werden von git ignoriert). Ohne ihn baut die
Release-Aufgabe trotzdem, aber das APK kommt unsigniert heraus. Stellen Sie Ihren eigenen
Keystore bereit, um Ihre eigenen Builds zu signieren.

## Die zwei Flavors

Die App liefert absichtlich zwei Flavors aus. Sie zielen auf unterschiedliche API-Ebenen
und bauen aus derselben Quelle, nur das Ziel und einige wenige
abgesicherte Codepfade unterscheiden sich. Eine Änderung, die nativen Code oder einen
flavor-spezifischen Pfad berührt, sollte in **beiden** Flavors gebaut und geprüft werden,
nicht nur in dem, in dem Sie iterieren.

## Die native Linse

Die native Linse ist eine einzige, abhängigkeitsfreie C++-Übersetzungseinheit, die vom
NDK als eine kleine `.so` gebaut wird, per Name über `RegisterNatives` gebunden. Sie wird
als Teil des normalen Gradle-Builds kompiliert, es gibt keinen separaten Schritt. Sie
wird bewusst winzig und einfach gehalten.

## Wo die Dinge liegen

```
app/src/main/java/ru/vd171/vdinfos/   Kotlin: model, probes, engine, data, ui
app/src/main/cpp/                     the native lens
app/src/main/assets/data/             the plain-text detection lists (see Contributing)
```

Siehe [Architektur](ARCHITECTURE.md) dafür, wie die Teile zusammenpassen, und
[Mitwirken](CONTRIBUTING.md) dafür, wie man ein Erkennungsziel hinzufügt, ohne Code zu
berühren.

<!-- doc-footer -->

---

> _Diese Dokumentation wurde mit Claude (Anthropic) erstellt und wird von VD171 gepflegt. Korrekturen und Verbesserungen sind willkommen, siehe [CONTRIBUTING.md](CONTRIBUTING.md)._
