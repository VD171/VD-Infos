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
  <b>设备方法调试器。</b><br>
  通过所有能读取它的方法读取每一个设备值，并把它们并排列出以便你比较。
</p>

<p align="center">
  <a href="https://github.com/VD171/VD-Infos/releases">Releases</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki">Wiki</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/USER-GUIDE">用户指南</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/AI-AGENTS">AI 智能体</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/EXPORT-FORMAT">导出格式</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/ARCHITECTURE">架构</a> ·
  <a href="CATALOG.md">目录</a> ·
  <a href="CHANGELOG.md">Changelog</a> ·
  <a href="https://xdaforums.com/t/VD-Infos.4097379/">XDA thread</a>
</p>

> **Languages:** [English](README.md) · [العربية](README.ar.md) · [Čeština](README.cs.md) · [Deutsch](README.de.md) · [Español](README.es.md) · [فارسی](README.fa.md) · [Français](README.fr.md) · [हिन्दी](README.hi.md) · [Bahasa Indonesia](README.id.md) · [Italiano](README.it.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Português](README.pt.md) · [Русский](README.ru.md) · [Svenska](README.sv.md) · [ไทย](README.th.md) · [Türkçe](README.tr.md) · [Українська](README.uk.md) · [Tiếng Việt](README.vi.md) · 中文

<p align="center">
  <img src="images/vdinfos-01.png" height="420"/>
  <img src="images/vdinfos-02.png" height="420"/>
  <img src="images/vdinfos-03.png" height="420"/>
</p>

---

Android 是一个极其强大且灵活的操作系统；没有人告诉你的是，你所有的个人细节和机密信息对你安装的每一个应用都是可获取的，而保护自己免受这类隐私侵犯是一种义务。VD Infos 向你展示可以从你的设备上捕获什么，并以*方法调试器*的方式进行：对每一项信息，它通过**所有能读取它的方法**读取该值：框架 API、原生接口、shell 命令、系统 manager、content provider、文件、系统调用，以及硬件密钥认证（TEE），并把它们并排列出以便你比较。当一次读取与其他读取不一致时，中间就有东西在改写那个表面：hook 框架、spoofer、resolver shim。**不存储、不发送、不向任何文件¹或服务器传输任何信息**：一切都在设备上运行，携带身份的值在你揭示之前都被遮蔽，报告只有在你明确分享或保存时才会离开设备；如果你愿意，用防火墙拦截网络访问，或直接关掉网络。

> **¹ 例外:** 每次扫描都会把完整报告保存在应用的私有存储中（`files/last_snapshot.json`）。只有应用本身或 root 能读取，下一次扫描会覆盖它，而且它从不离开设备。它的存在是为了让 AI 智能体读取完整结果；参见 **面向 AI 智能体：JSON 格式的完整报告**。

## 它检查什么

每一项都通过所有能读取它的方法读取（Java SDK / 原生 / shell），并排比较：

* **约 530 个系统属性**，通过若干条相互独立的路径读取：Java API、原生属性接口，以及以不同方式触及的 `getprop` shell 命令，然后并排列出并比较。由于这些路径并非都经过同一层，某个值若在一条路径上被改写而在另一条上没有，就会表现为不一致。
* **设备身份**：型号、制造商、品牌、device、product、board、hardware、fingerprint、bootloader、build id/tags/type，每个 `Build.*` 字段对照它所有的 `ro.product.*`（system/vendor/odm）变体、原生与 shell。
* **标识符**：serial（多个 getter）、Android ID（settings 与 provider）、GSF ID、advertising ID、IMEI/primary IMEI/MEID/IMSI/ICCID、user serial。
* **电话**：TelephonyManager 表面（运营商、SIM、网络、漫游……）、SubscriptionManager（多 SIM）、cell info。
* **网络**：每个接口的 **MAC**（`NetworkInterface` vs `/sys/class/net` vs shell）、Wi-Fi（SSID/BSSID/IP/MAC）、蓝牙、DNS。
* **内核 / 进程 / 系统**：`uname`、boot id、uptime、UID/PID、SELinux、时区、locale、环境、运行中的服务/进程。
* **硬件 / 媒体**：CPU、内存、传感器、显示、摄像头、system features、GPU、Widevine DRM ID。
* **软件包 / 账户 / WebView**：已安装包列表与数量、各应用签名摘要、本应用签名、对自身包的自省、intent 解析枚举、账户、通话记录数量、user agent。
* **沙箱合规**：正确隔离的应用本不应能触及的底层身份与内核表面，以及一组 `dumpsys` 服务。对这些表面，应用会检查访问是否被正确拒绝；本不该可达却可达的表面会被标记以供审查。
* **广告标识符**：来自 Play Services binder 的 GAID，加上整个密钥家族（AAID、OAID/VAID 以及华为的 `pps_*`），在三个 settings store 中扫描。
* **Root / hook / 模拟器检测**：常见 root 管理器、hook 框架与模拟器（Magisk、KernelSU、APatch、Xposed/LSPosed、Riru 等）留下的痕迹与信号，以及 verified boot state。

## 下载与支持

每个发行版发布两个 APK：**SDK_35** 面向严格的现代沙箱，是推荐使用的版本；**SDK_27** 面向较旧的 API 级别，便于对比。两者都可安装在 Android 8.0 及以上。

* Release (APK): https://github.com/VD171/VD-Infos/releases
* https://github.com/VD171/VD-Infos
* https://xdaforums.com/t/VD-Infos.4097379/
* https://t.me/RootDetected
* https://t.me/BlankAssistance

## AI 智能体

专为通过 shell 在设备上工作的 AI 智能体和 LLM 工具（编程助手、分析脚本）而设计。智能体无需读取截图，一条命令即可读取全部结果：

```sh
su -c cat /data/data/ru.vd171.vdinfos/files/last_snapshot.json
```

* **内容：**每个探针的判定以及所有镜头的数值，与导出按钮相同的 JSON。屏幕上折叠的条目只显示第一个读数；文件中包含全部读数。
* **何时更新：**每次扫描结束时，所以请先运行一次扫描；文件始终保存最新一次的结果。
* **要求：**root，因为文件位于应用的私有存储中。

## 架构

```
core/model      不可变领域: Lens, Category, Verdict, ProbeSpec, ProbeResult
probe/          NativeBridge (JNI), SystemProps (反射), PropCatalog (数据)
                SemanticProbes, IntegrityProbes, ProbeRegistry
engine/         ProbeEngine: 协程 fan-out，以 Flow 流式返回结果
data/           SnapshotStore (持久化 + diff), Exporter (JSON/文本 分享)
ui/             Jetpack Compose, Material 3, 动态取色、实时进度
cpp/            native_probes.cpp: 原生透镜，无依赖
```

* **并行**：探针在默认 dispatcher 上以有限的许可数散开；结果一到达便流入 UI。
* **后台无任何动作**：没有服务，也没有计划扫描；应用仅在打开时运行，闲置后自行关闭。
* **原生层**：一个无依赖的小 `.so`，通过 `RegisterNatives` 按名绑定，刻意保持极小而简单。

## 参与贡献

大多数贡献不需要 Kotlin：这些列表以纯文本形式放在 `VDInfos/app/src/main/assets/data/` 下。增删一行并提交 pull request 即可。

* `*_apps.txt`: 每行一个包名
* `props.txt`: 系统属性目录，`类别<tab>键`
* `spoof_keys.txt`: settings 的 spoof 矩阵，`键:类型`
* `known_certs.txt`: 签名证书目录，`SHA-256<tab>所有者`（完整哈希，用 `apksigner verify --print-certs` 从真实 APK 中取得）
* 其他 `.txt` 文件：同样每行一个条目（内核模块名片段、`/data/local/tmp` 中的文件名）

`#` 开始注释；空行会被忽略。 有些文件每行包含以空格或制表符分隔的几个字段，或可选标记（`props.txt` 中的 `S` 和 `@field`）；请保持文件中已有行的格式。也欢迎代码贡献。提交贡献即表示你同意其以本项目的 AGPL-3.0-or-later 发布。

## 目录

Root 隐藏与检测的参考（指南、模块、框架、检测器）收录于专门的目录：[CATALOG.md](CATALOG.md)。

## 致谢

特别感谢 **[frknkrc44](https://github.com/frknkrc44)**，**[HMA-OSS](https://github.com/frknkrc44/HMA-OSS)** 的开发者，所倾注的用心。HMA-OSS 正是本应用建议的若干修复的落地之处（隐藏目标应用、设置 spoof 预设）。应用内每一次提及它都会链接回其源。

它的链接、频道以及支持方式：[HMA-OSS.md](HMA-OSS.md)。

## 文档

- **[Wiki](https://github.com/VD171/VD-Infos/wiki)**：全部文档，可在线浏览，支持 22 种语言。
- **[用户指南](https://github.com/VD171/VD-Infos/wiki/USER-GUIDE)**：安装、运行扫描、阅读结果以及分享报告。
- **[面向 AI 智能体](https://github.com/VD171/VD-Infos/wiki/AI-AGENTS)** 和 **[导出格式](https://github.com/VD171/VD-Infos/wiki/EXPORT-FORMAT)**：机器可读的报告及其模式。
- **[架构](https://github.com/VD171/VD-Infos/wiki/ARCHITECTURE)** 和 **[构建](https://github.com/VD171/VD-Infos/wiki/BUILDING)**：工作原理以及如何构建。
- **[隐私](https://github.com/VD171/VD-Infos/wiki/PRIVACY)**、**[安全](https://github.com/VD171/VD-Infos/wiki/SECURITY)** 和 **[行为准则](https://github.com/VD171/VD-Infos/wiki/CODE_OF_CONDUCT)**：隐私声明与治理文档。
- **[目录](CATALOG.md)**：隐藏 root 与检测相关参考（指南、模块、框架和检测器）。
- **[更新日志](CHANGELOG.md)**：每个版本的变更。
- **[HMA-OSS](https://github.com/VD171/VD-Infos/wiki/HMA-OSS)**：本应用的修复所依托的隐藏应用模块（它的链接、频道以及支持方式）。
- **[贡献](https://github.com/VD171/VD-Infos/wiki/CONTRIBUTING)**：如何添加检测目标（大多是纯文本列表，无需 Kotlin）。

<!-- /vd-docs -->

## 另请参阅

- **[COPG-VD](https://github.com/VD171/COPG-VD)**：全局设备 fingerprint / Play Integrity 伪装，作用于整机并支持按应用划分范围，带 WebUI。
- **[VDBackup](https://github.com/VD171/VD-Backup)**：以 root 身份对应用和数据进行完整备份与恢复，全程由 WebUI 驱动。
- **[VD-dropbear](https://github.com/VD171/VD-dropbear)**：一个独立的 root SSH 守护进程 (Dropbear)。
- **[VDGoogle](https://github.com/VD171/VD-Google)**：在你的设备上无需联网即可读取你的 Google 服务 (RCS、Wallet、Play Integrity 证明)。
- **[VDInstaller](https://github.com/VD171/VD-Installer)**：一个面向单个、批量和拆分 APK 的无摩擦 root 侧载安装器，带有 Play Protect 验证器开关和安装来源伪装。
- **[VDLiveUpdate](https://github.com/VD171/VDLiveUpdate)**：一个无需刷入的增量自更新引擎，嵌入到 KernelSU/APatch/Magisk 模块中。
- **[VD-Modules](https://github.com/VD171/VD-Modules)**：我们的 MMRL/WebUI-X 模块仓库（从你的 root 管理器安装以上全部）。
- **[@VictorGabriel7Dev/build.prop](https://github.com/VictorGabriel7Dev/build.prop)**：一份 Pixel `build.prop` fingerprint 数据集（[@T3SL4](https://github.com/0x11DFE) 的 fork）。
- **[@VictorGabriel7Dev/mtproto-store](https://github.com/VictorGabriel7Dev/mtproto-store)**：通过一个小巧的 Go CLI 把 Telegram 当作对象存储来使用。

## 联系方式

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

## 许可证

**GNU AGPL-3.0-or-later**：见 [LICENSE](LICENSE)。Copyleft，含网络条款：任何运行修改版（即使作为服务）的人都必须提供其源代码。为一款研究/反检测工具刻意选择，以保持 fork 开放。

## 商标

VD Infos 是一款独立的、非官方的研究与诊断工具。它与其读取、检测或提及的软件、服务或商标的任何厂商（包括 Google LLC 和 Android 开源项目）均无关联，未获其认可或赞助。"Android"、"Google"、"Google Play"、"Play Integrity"、"Widevine" 以及所有其他产品名称、徽标和商标均为其各自所有者的财产。VD Infos 只读取你设备上已有的内容，不向任何地方发送任何信息。

## Tags

`android` `privacy` `security` `root-detection` `hook-detection` `spoof-detection` `anti-detection` `tamper-detection` `device-fingerprint` `magisk` `kernelsu` `lsposed` `play-integrity` `attestation` `tee` `keystore` `scanner` `diagnostics` `reverse-engineering` `kotlin`

---

📣 **加入频道以获取更新：** @Priv8_VD https://t.me/Priv8_VD
