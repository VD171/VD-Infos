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

> **Languages:** [English](../BUILDING.md) · [العربية](../ar/BUILDING.md) · [Čeština](../cs/BUILDING.md) · [Deutsch](../de/BUILDING.md) · [Español](../es/BUILDING.md) · [فارسی](../fa/BUILDING.md) · [Français](../fr/BUILDING.md) · [हिन्दी](../hi/BUILDING.md) · Bahasa Indonesia · [Italiano](../it/BUILDING.md) · [日本語](../ja/BUILDING.md) · [한국어](../ko/BUILDING.md) · [Nederlands](../nl/BUILDING.md) · [Polski](../pl/BUILDING.md) · [Português](../pt/BUILDING.md) · [Русский](../ru/BUILDING.md) · [Svenska](../sv/BUILDING.md) · [ไทย](../th/BUILDING.md) · [Türkçe](../tr/BUILDING.md) · [Українська](../uk/BUILDING.md) · [Tiếng Việt](../vi/BUILDING.md) · [中文](../zh/BUILDING.md)

---

# Membangun VD Infos

VD Infos adalah proyek Android Gradle standar: Kotlin dan Jetpack Compose, dengan lensa nativa
kecil dalam C++ yang dibangun melalui NDK. CI dapat membangunnya, dan Anda dapat mereproduksinya
secara lokal.

## Persyaratan

- Sebuah JDK (17 hingga 21) dan Android SDK.
- Android NDK dan CMake, untuk lensa nativa (plugin Android Gradle mengambil
  CMake yang cocok jika Anda memiliki komponen `cmake` dari SDK).
- `minSdk` 26, sehingga build berjalan pada Android 8.0 dan lebih baru.

## Mulai cepat

```sh
# build both flavors, release
./gradlew assembleRelease
```

Ini menghasilkan **dua APK**, satu per flavor:

- **modern** (`SDK_35`), sandbox modern yang ketat, build yang harus digunakan.
- **compat** (`SDK_27`), target API lebih lama, hanya untuk
  perbandingan berdampingan.

Keluaran mendarat di:

```
app/build/outputs/apk/modern/release/VDInfos-v<ver>-SDK_35-release.apk
app/build/outputs/apk/compat/release/VDInfos-v<ver>-SDK_27-release.apk
```

Untuk membangun hanya satu flavor selagi beriterasi:

```sh
./gradlew assembleModernRelease   # SDK_35 only
./gradlew assembleCompatRelease   # SDK_27 only
```

## Penandatanganan

Build release ditandatangani dengan kunci yang **lokal dan tidak di-commit** (keystore
dan propertinya diabaikan oleh git). Tanpa itu, task release tetap membangun tetapi
APK keluar tanpa tanda tangan. Sediakan keystore Anda sendiri untuk menandatangani build Anda sendiri.

## Kedua flavor

Aplikasi mengapalkan dua flavor dengan sengaja. Mereka menargetkan level API yang berbeda dan dibangun
dari sumber yang sama, hanya target dan beberapa jalur kode yang dijaga yang berbeda. Sebuah
perubahan yang menyentuh kode nativa atau jalur spesifik flavor harus dibangun dan diperiksa di
**kedua** flavor, bukan hanya yang sedang Anda iterasi.

## Lensa nativa

Lensa nativa adalah satu unit terjemahan C++ tunggal tanpa dependensi yang dibangun oleh NDK sebagai
satu `.so` kecil, diikat berdasarkan nama melalui `RegisterNatives`. Ia dikompilasi sebagai bagian dari
build Gradle normal, tidak ada langkah terpisah. Ia dijaga dengan sengaja mungil dan sederhana.

## Di mana hal-hal berada

```
app/src/main/java/ru/vd171/vdinfos/   Kotlin: model, probes, engine, data, ui
app/src/main/cpp/                     the native lens
app/src/main/assets/data/             the plain-text detection lists (see Contributing)
```

Lihat [Arsitektur](ARCHITECTURE.md) untuk bagaimana bagian-bagian saling cocok, dan
[Berkontribusi](CONTRIBUTING.md) untuk cara menambahkan target deteksi tanpa menyentuh kode.

<!-- doc-footer -->

---

> _Dokumentasi ini dibuat dengan Claude (Anthropic) dan dikelola oleh VD171. Koreksi dan perbaikan dipersilakan, lihat [CONTRIBUTING.md](CONTRIBUTING.md)._
