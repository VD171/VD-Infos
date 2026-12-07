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

> **Languages:** [English](../BUILDING.md) · [العربية](../ar/BUILDING.md) · [Čeština](../cs/BUILDING.md) · [Deutsch](../de/BUILDING.md) · [Español](../es/BUILDING.md) · [فارسی](../fa/BUILDING.md) · [Français](../fr/BUILDING.md) · [हिन्दी](../hi/BUILDING.md) · [Bahasa Indonesia](../id/BUILDING.md) · [Italiano](../it/BUILDING.md) · 日本語 · [한국어](../ko/BUILDING.md) · [Nederlands](../nl/BUILDING.md) · [Polski](../pl/BUILDING.md) · [Português](../pt/BUILDING.md) · [Русский](../ru/BUILDING.md) · [Svenska](../sv/BUILDING.md) · [ไทย](../th/BUILDING.md) · [Türkçe](../tr/BUILDING.md) · [Українська](../uk/BUILDING.md) · [Tiếng Việt](../vi/BUILDING.md) · [中文](../zh/BUILDING.md)

---

# VD Infos のビルド

VD Infos は標準的な Android Gradle プロジェクトです。Kotlin と Jetpack Compose に、NDK を通じて
ビルドされる C++ の小さなネイティブレンズを加えたものです。CI でビルドでき、ローカルでも再現
できます。

## 要件

- JDK (17 から 21) と Android SDK。
- ネイティブレンズのための Android NDK と CMake (SDK の `cmake` コンポーネントがあれば、Gradle
  の Android プラグインが対応する CMake を取得します)。
- `minSdk` 26。そのためビルドは Android 8.0 以降で動作します。

## クイックスタート

```sh
# build both flavors, release
./gradlew assembleRelease
```

これはフレーバーごとに 1 つ、**2 つの APK** を生成します。

- **modern** (`SDK_35`), 厳格な現代のサンドボックス、使うべきビルド。
- **compat** (`SDK_27`), 古い API ターゲット、並べて比較する用途のみ。

出力は次の場所に生成されます。

```
app/build/outputs/apk/modern/release/VDInfos-v<ver>-SDK_35-release.apk
app/build/outputs/apk/compat/release/VDInfos-v<ver>-SDK_27-release.apk
```

反復作業中に 1 つのフレーバーだけをビルドするには:

```sh
./gradlew assembleModernRelease   # SDK_35 only
./gradlew assembleCompatRelease   # SDK_27 only
```

## 署名

release ビルドは、**ローカルにあり、コミットされない** キーで署名されます (キーストアとその
プロパティは git によって無視されます)。それがなくても release タスクはビルドされますが、APK は
未署名で出てきます。自分のビルドに署名するには、自分のキーストアを用意してください。

## 2 つのフレーバー

アプリは意図的に 2 つのフレーバーを出荷します。異なる API レベルを対象とし、どちらも同じ
ソースからビルドされます。異なるのはターゲットと、いくつかのガードされたコードパスだけです。
ネイティブコードやフレーバー固有のパスに触れる変更は、反復している一方だけでなく **両方の**
フレーバーでビルドして確認するべきです。

## ネイティブレンズ

ネイティブレンズは、NDK によって 1 つの小さな `.so` としてビルドされる、単一の依存関係のない
C++ 翻訳単位で、`RegisterNatives` を通じて名前でバインドされます。通常の Gradle ビルドの一部
としてコンパイルされます。別のステップはありません。意図的にごく小さくシンプルに保たれて
います。

## どこに何があるか

```
app/src/main/java/ru/vd171/vdinfos/   Kotlin: model, probes, engine, data, ui
app/src/main/cpp/                     the native lens
app/src/main/assets/data/             the plain-text detection lists (see Contributing)
```

各部分がどう組み合わさるかは [アーキテクチャ](ARCHITECTURE.md) を、コードに触れずに検出対象を
追加する方法は [コントリビューション](CONTRIBUTING.md) を参照してください。

<!-- doc-footer -->

---

> _このドキュメントは Claude (Anthropic) で生成され、VD171 によって保守されています。修正や改善を歓迎します。[CONTRIBUTING.md](CONTRIBUTING.md) を参照してください。_
