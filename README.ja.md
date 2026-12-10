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
  <b>端末のメソッドデバッガー。</b><br>
  端末のあらゆる値を、それを読み取れるあらゆる方法で読み取り、比較できるように並べます。
</p>

<p align="center">
  <a href="https://github.com/VD171/VD-Infos/releases">Releases</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki">Wiki</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/USER-GUIDE">ユーザーガイド</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/AI-AGENTS">AI エージェント</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/EXPORT-FORMAT">エクスポート形式</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/ARCHITECTURE">アーキテクチャ</a> ·
  <a href="CATALOG.md">カタログ</a> ·
  <a href="CHANGELOG.md">Changelog</a> ·
  <a href="https://xdaforums.com/t/VD-Infos.4097379/">XDA thread</a>
</p>

> **Languages:** [English](README.md) · [العربية](README.ar.md) · [Čeština](README.cs.md) · [Deutsch](README.de.md) · [Español](README.es.md) · [فارسی](README.fa.md) · [Français](README.fr.md) · [हिन्दी](README.hi.md) · [Bahasa Indonesia](README.id.md) · [Italiano](README.it.md) · 日本語 · [한국어](README.ko.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Português](README.pt.md) · [Русский](README.ru.md) · [Svenska](README.sv.md) · [ไทย](README.th.md) · [Türkçe](README.tr.md) · [Українська](README.uk.md) · [Tiếng Việt](README.vi.md) · [中文](README.zh.md)

<p align="center">
  <img src="images/vdinfos-01.png" height="420"/>
  <img src="images/vdinfos-02.png" height="420"/>
  <img src="images/vdinfos-03.png" height="420"/>
</p>

---

Android は非常に強力で多機能なオペレーティングシステムですが、誰も教えてくれないのは、あなたの個人的な詳細や機密情報のすべてが、インストールするすべてのアプリから取得可能だということ、そしてこの種のプライバシー侵害から身を守ることは義務だということです。VD Infos は、あなたの端末から何が取得され得るかの一例を示し、それを*メソッドデバッガー*として行います。各情報について、値を**読み取れるあらゆる方法**で読み取ります: フレームワーク API、ネイティブインターフェース、シェルコマンド、システムマネージャー、content provider、ファイル、syscall、ハードウェア鍵の attestation（TEE）。そして比較できるように並べます。ある読み取りが他と食い違うとき、その間で何かがその表面を書き換えています。hook フレームワーク、spoofer、resolver shim です。**いかなる情報もファイル¹やサーバーに保存・送信・転送されません**: すべては端末上で動作し、身元を帯びる値はあなたが明かすまでマスクされ、レポートはあなたが明示的に共有または保存したときにのみ端末を離れます。必要なら、ファイアウォールでインターネットアクセスを遮断するか、単に切ってください。

> **¹ 例外:** 各スキャンは完全なレポートをアプリのプライベートストレージ（`files/last_snapshot.json`）に保存します。読めるのはアプリ自身か root だけで、次のスキャンで上書きされ、端末の外に出ることはありません。AI エージェントが完全な結果を読めるようにするためのものです。参照： **AI エージェント向け：完全なレポートを JSON で**。

## 何を検査するか

各項目は、それを読み取れるあらゆる方法（Java SDK / ネイティブ / shell）で読み取られ、並べて比較されます:

* **約 530 のシステムプロパティ**を複数の独立した経路で読み取り: Java API、ネイティブのプロパティインターフェース、そして異なる方法で到達する `getprop` shell コマンド。そしてそれらを並べて比較します。これらの経路はすべてが同じ層を通るわけではないため、ある経路では書き換えられ別の経路では書き換えられていない値は、食い違いとして現れます。
* **端末の識別情報**: モデル、メーカー、ブランド、device、product、board、hardware、fingerprint、bootloader、build id/tags/type、各 `Build.*` フィールドをそのすべての `ro.product.*`（system/vendor/odm）バリアント、ネイティブ、shell と照合。
* **識別子**: serial（多数のゲッター）、Android ID（settings と provider）、GSF ID、advertising ID、IMEI/primary IMEI/MEID/IMSI/ICCID、user serial。
* **テレフォニー**: TelephonyManager の表面（通信事業者、SIM、ネットワーク、ローミング…）、SubscriptionManager（マルチ SIM）、cell info。
* **ネットワーク**: インターフェースごとの **MAC**（`NetworkInterface` vs `/sys/class/net` vs shell）、Wi-Fi（SSID/BSSID/IP/MAC）、Bluetooth、DNS。
* **カーネル / プロセス / システム**: `uname`、boot id、uptime、UID/PID、SELinux、タイムゾーン、locale、環境、実行中のサービス/プロセス。
* **ハードウェア / メディア**: CPU、メモリ、センサー、ディスプレイ、カメラ、system features、GPU、Widevine DRM ID。
* **パッケージ / アカウント / WebView**: インストール済みパッケージの一覧と数、アプリごとの署名ダイジェスト、本アプリの署名、自身のパッケージの内省、intent 解決の列挙、アカウント、通話履歴件数、user agent。
* **サンドボックス適合性**: 適切にサンドボックス化されたアプリが到達できないはずの低レベルの識別情報とカーネルの表面、および一連の `dumpsys` サービス。これらについて、アプリはアクセスが正しく拒否されるかを確認します。本来到達できないはずなのに到達できる表面は、確認のためにフラグが立てられます。
* **広告識別子**: Play Services の binder からの GAID に加え、鍵ファミリー全体（AAID、OAID/VAID、Huawei の `pps_*`）を 3 つの settings store で走査。
* **Root / hook / エミュレーター検出**: 一般的な root マネージャー、hook フレームワーク、エミュレーター（Magisk、KernelSU、APatch、Xposed/LSPosed、Riru など）が残す痕跡とシグナル、および verified boot state。

## ダウンロードとサポート

各リリースでは 2 つの APK を公開します。**SDK_35** は厳格な最新サンドボックスを対象とし、こちらを使ってください。**SDK_27** は古い API レベルを対象とし、比較に役立ちます。どちらも Android 8.0 以降にインストールできます。

* Release (APK): https://github.com/VD171/VD-Infos/releases
* https://github.com/VD171/VD-Infos
* https://xdaforums.com/t/VD-Infos.4097379/
* https://t.me/RootDetected
* https://t.me/BlankAssistance

## AI エージェント

シェル経由で端末上で作業する AI エージェントや LLM ツール（コーディングアシスタント、解析スクリプト）のためのものです。スクリーンショットを読む代わりに、エージェントは 1 つのコマンドで結果全体を読めます：

```sh
su -c cat /data/data/ru.vd171.vdinfos/files/last_snapshot.json
```

* **内容：**各プローブの判定とすべてのレンズの値。形式はエクスポートボタンと同じ JSON です。画面では折りたたまれた項目の最初の読み取りしか表示されませんが、ファイルにはすべて入っています。
* **更新のタイミング：**各スキャンの終了時です。先にスキャンを実行してください。ファイルには常に最新の結果が入っています。
* **要件：**root。ファイルはアプリのプライベートストレージにあるためです。

## アーキテクチャ

```
core/model      不変ドメイン: Lens, Category, Verdict, ProbeSpec, ProbeResult
probe/          NativeBridge (JNI), SystemProps (リフレクション), PropCatalog (データ)
                SemanticProbes, IntegrityProbes, ProbeRegistry
engine/         ProbeEngine: コルーチンのファンアウト、結果を Flow としてストリーム
data/           SnapshotStore (永続化 + diff), Exporter (JSON/テキスト共有)
ui/             Jetpack Compose, Material 3, ダイナミックカラー、ライブ進捗
cpp/            native_probes.cpp: ネイティブレンズ、依存なし
```

* **並列性**: プローブが、上限付きのパーミット数でデフォルトの dispatcher に展開され、結果は届くそばから UI に流れ込みます。
* **バックグラウンドでは何もしない**: サービスもスケジュールされたスキャンもなし。アプリは開いている間だけ動作し、放置されると自ら閉じます。
* **ネイティブ層**: `RegisterNatives` で名前によって束縛される、依存のない小さな `.so`。意図的に極小かつシンプルに保っています。

## コントリビュート

ほとんどの貢献に Kotlin は不要です。リストは `VDInfos/app/src/main/assets/data/` 配下のプレーンテキストです。1 行を追加または削除して pull request を開いてください。

* `*_apps.txt`: 1 行に 1 つのパッケージ名
* `props.txt`: システムプロパティのカタログ、`カテゴリ<tab>キー`
* `spoof_keys.txt`: settings の spoof マトリクス、`キー:型`
* `known_certs.txt`: 署名証明書のカタログ、`SHA-256<tab>所有者`（完全なハッシュ、実際の APK から `apksigner verify --print-certs` で取得）
* その他の `.txt` ファイル: こちらも 1 行に 1 項目（カーネルモジュール名の断片、`/data/local/tmp` のファイル名）

`#` はコメントの開始で、空行は無視されます。 一部のファイルは 1 行にスペースまたはタブで区切られた複数のフィールドや、任意のマーカー（`props.txt` の `S` と `@field`）を含みます。ファイルに既にある行の形式に合わせてください。コードの貢献も歓迎します。貢献することで、その成果が本プロジェクトの AGPL-3.0-or-later で配布されることに同意したものとみなされます。

## カタログ

root の隠蔽と検出に関する参照（ガイド、モジュール、フレームワーク、検出器）は専用のカタログにあります: [CATALOG.md](CATALOG.md)。

## 謝辞

**[HMA-OSS](https://github.com/frknkrc44/HMA-OSS)** の開発者 **[frknkrc44](https://github.com/frknkrc44)** に、その丹念な仕事に対して特別な感謝を。HMA-OSS は、本アプリが提案する修正のいくつかが適用される場所です（対象アプリの隠蔽と spoof プリセットの設定）。そしてアプリ内でのその言及はすべて、そのソースへリンクします。

リンク、チャンネル、支援方法: [HMA-OSS.md](HMA-OSS.md)。

## ドキュメント

- **[Wiki](https://github.com/VD171/VD-Infos/wiki)**: すべてのドキュメント。22 言語でオンライン閲覧できます。
- **[ユーザーガイド](https://github.com/VD171/VD-Infos/wiki/USER-GUIDE)**: インストール、スキャンの実行、結果の読み取り、レポートの共有。
- **[AI エージェント向け](https://github.com/VD171/VD-Infos/wiki/AI-AGENTS)** と **[エクスポート形式](https://github.com/VD171/VD-Infos/wiki/EXPORT-FORMAT)**: 機械可読のレポートとそのスキーマ。
- **[アーキテクチャ](https://github.com/VD171/VD-Infos/wiki/ARCHITECTURE)** と **[ビルド](https://github.com/VD171/VD-Infos/wiki/BUILDING)**: 仕組みとビルド方法。
- **[プライバシー](https://github.com/VD171/VD-Infos/wiki/PRIVACY)**、**[セキュリティ](https://github.com/VD171/VD-Infos/wiki/SECURITY)**、**[行動規範](https://github.com/VD171/VD-Infos/wiki/CODE_OF_CONDUCT)**: プライバシーに関する声明とガバナンス文書。
- **[カタログ](CATALOG.md)**: root 隠蔽と検知のリファレンス（ガイド、モジュール、フレームワーク、検知ツール）。
- **[変更履歴](CHANGELOG.md)**: 各リリースでの変更点。
- **[HMA-OSS](https://github.com/VD171/VD-Infos/wiki/HMA-OSS)**: このアプリの修正が土台とするアプリ隠蔽モジュール（そのリンク、チャンネル、支援方法）。
- **[コントリビュート](https://github.com/VD171/VD-Infos/wiki/CONTRIBUTING)**: 検知対象の追加方法（ほとんどはプレーンテキストのリストで、Kotlin は不要）。

<!-- /vd-docs -->

## 関連アプリ

- **[COPG-VD](https://github.com/VD171/COPG-VD)**: グローバルなデバイス fingerprint / Play Integrity の spoofing。デバイス全体に適用でき、アプリごとのスコープと WebUI を備える。
- **[VDBackup](https://github.com/VD171/VD-Backup)**: root としてアプリとデータを丸ごとバックアップ・復元し、すべて WebUI から操作します。
- **[VD-dropbear](https://github.com/VD171/VD-dropbear)**: 単体で動く root 権限の SSH デーモン (Dropbear)。
- **[VDGoogle](https://github.com/VD171/VD-Google)**: あなたの Google サービス (RCS、Wallet、Play Integrity の構成証明) を、インターネットなしでデバイス上で読み取ります。
- **[VDInstaller](https://github.com/VD171/VD-Installer)**: 単一・バッチ・分割 APK に対応した、摩擦のない root サイドロードインストーラーで、Play Protect 検証のトグルとインストール元の偽装を備えます。
- **[VDLiveUpdate](https://github.com/VD171/VDLiveUpdate)**: フラッシュ不要の増分セルフアップデートエンジンで、KernelSU/APatch/Magisk モジュールに組み込まれます。
- **[VD-Modules](https://github.com/VD171/VD-Modules)**: VD171のAndroidエコシステムの拠点でありカタログ.
- **[@VictorGabriel7Dev/build.prop](https://github.com/VictorGabriel7Dev/build.prop)**: Pixel の `build.prop` fingerprint のデータセット（[@T3SL4](https://github.com/0x11DFE) の fork）。
- **[@VictorGabriel7Dev/mtproto-store](https://github.com/VictorGabriel7Dev/mtproto-store)**: 小さな Go 製 CLI から Telegram をオブジェクトストアとして使う。

## 連絡先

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

## ライセンス

**GNU AGPL-3.0-or-later**: [LICENSE](LICENSE) を参照。ネットワーク条項を含むコピーレフト: 改変版を（サービスとしてであっても）実行する者は、そのソースを提供しなければなりません。fork を開いたまま保つため、研究/反検出ツール向けに意図的に選択しました。

## 商標

VD Infos は独立した非公式の研究・診断ツールです。読み取り、検出、または名前を挙げるソフトウェア、サービス、標章のいかなるベンダー（Google LLC および Android Open Source Project を含む）とも提携、承認、後援の関係にありません。"Android"、"Google"、"Google Play"、"Play Integrity"、"Widevine" およびその他すべての製品名、ロゴ、商標は、それぞれの所有者に帰属します。VD Infos は端末上に既にあるものを読み取るだけで、どこにも何も送信しません。

## Tags

`android` `privacy` `security` `root-detection` `hook-detection` `spoof-detection` `anti-detection` `tamper-detection` `device-fingerprint` `magisk` `kernelsu` `lsposed` `play-integrity` `attestation` `tee` `keystore` `scanner` `diagnostics` `reverse-engineering` `kotlin`

---

📣 **更新はチャンネルに参加してください：** @Priv8_VD https://t.me/Priv8_VD
