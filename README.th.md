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
  <b>ตัวดีบักเมธอดของอุปกรณ์</b><br>
  อ่านค่าทุกอย่างของอุปกรณ์ผ่านทุกวิธีที่สามารถอ่านได้ แล้วเรียงไว้ข้างกันเพื่อให้คุณเปรียบเทียบ
</p>

<p align="center">
  <a href="https://github.com/VD171/VD-Infos/releases">Releases</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki">Wiki</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/USER-GUIDE">คู่มือผู้ใช้</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/AI-AGENTS">เอเจนต์ AI</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/EXPORT-FORMAT">รูปแบบการส่งออก</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/ARCHITECTURE">สถาปัตยกรรม</a> ·
  <a href="CATALOG.md">แคตตาล็อก</a> ·
  <a href="CHANGELOG.md">Changelog</a> ·
  <a href="https://xdaforums.com/t/VD-Infos.4097379/">XDA thread</a>
</p>

> **Languages:** [English](README.md) · [العربية](README.ar.md) · [Čeština](README.cs.md) · [Deutsch](README.de.md) · [Español](README.es.md) · [فارسی](README.fa.md) · [Français](README.fr.md) · [हिन्दी](README.hi.md) · [Bahasa Indonesia](README.id.md) · [Italiano](README.it.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Português](README.pt.md) · [Русский](README.ru.md) · [Svenska](README.sv.md) · ไทย · [Türkçe](README.tr.md) · [Українська](README.uk.md) · [Tiếng Việt](README.vi.md) · [中文](README.zh.md)

<p align="center">
  <img src="images/vdinfos-01.png" height="420"/>
  <img src="images/vdinfos-02.png" height="420"/>
  <img src="images/vdinfos-03.png" height="420"/>
</p>

---

Android เป็นระบบปฏิบัติการที่ทรงพลังและยืดหยุ่นอย่างยิ่ง สิ่งที่ไม่มีใครบอกคุณคือรายละเอียดส่วนตัวและข้อมูลลับทั้งหมดของคุณเปิดให้ทุกแอปที่คุณติดตั้งเข้าถึงได้ และการปกป้องตัวเองจากการรุกล้ำความเป็นส่วนตัวเช่นนี้เป็นหน้าที่ VD Infos แสดงตัวอย่างสิ่งที่สามารถดึงจากอุปกรณ์ของคุณ และทำในฐานะ *ตัวดีบักเมธอด*: สำหรับข้อมูลแต่ละอย่าง มันอ่านค่าผ่าน **ทุกวิธีที่สามารถอ่านได้**: API เฟรมเวิร์ก, อินเทอร์เฟซเนทีฟ, คำสั่ง shell, ตัวจัดการระบบ, content provider, ไฟล์, syscall และ attestation ของกุญแจฮาร์ดแวร์ (TEE) แล้วเรียงไว้ข้างกันให้คุณเปรียบเทียบ เมื่อการอ่านหนึ่งไม่ตรงกับการอ่านอื่น แสดงว่ามีบางอย่างตรงกลางกำลังเขียนพื้นผิวนั้นใหม่: เฟรมเวิร์ก hook, spoofer, resolver shim **ไม่มีข้อมูลใดถูกจัดเก็บ ส่ง หรือส่งต่อไปยังไฟล์¹หรือเซิร์ฟเวอร์ใด ๆ**: ทุกอย่างทำงานบนอุปกรณ์ ค่าที่บ่งบอกตัวตนจะถูกปิดบังจนกว่าคุณจะเปิดเผย และรายงานจะออกจากอุปกรณ์เฉพาะเมื่อคุณแชร์หรือบันทึกเองอย่างชัดแจ้ง หากต้องการ ให้บล็อกการเข้าถึงอินเทอร์เน็ตด้วยไฟร์วอลล์หรือเพียงปิดอินเทอร์เน็ต

> **¹ ข้อยกเว้น:** การสแกนแต่ละครั้งจะเก็บรายงานฉบับเต็มไว้ในพื้นที่เก็บข้อมูลส่วนตัวของแอป (`files/last_snapshot.json`) มีเพียงตัวแอปเองหรือ root ที่อ่านได้ การสแกนครั้งถัดไปจะเขียนทับ และไฟล์จะไม่ออกจากอุปกรณ์เลย มีไว้เพื่อให้เอเจนต์ AI อ่านผลลัพธ์ฉบับเต็มได้ ดู **สำหรับเอเจนต์ AI: รายงานฉบับเต็มในรูปแบบ JSON**

## ตรวจสอบอะไรบ้าง

แต่ละรายการถูกอ่านผ่านทุกวิธีที่สามารถอ่านได้ (Java SDK / เนทีฟ / shell) และเปรียบเทียบเคียงข้างกัน:

* **ประมาณ 488 พร็อพเพอร์ตี้ของระบบ** อ่านผ่านหลายเส้นทางที่เป็นอิสระต่อกัน: Java API, อินเทอร์เฟซพร็อพเพอร์ตี้แบบเนทีฟ และคำสั่ง shell `getprop` ที่เข้าถึงด้วยวิธีต่างกัน แล้วเรียงเทียบและเปรียบเทียบ เพราะเส้นทางเหล่านี้ไม่ได้ผ่านชั้นเดียวกันทั้งหมด ค่าที่ถูกเขียนใหม่บนเส้นทางหนึ่งแต่ไม่ใช่อีกเส้นทางจึงปรากฏเป็นความไม่ตรงกัน
* **อัตลักษณ์อุปกรณ์**: รุ่น, ผู้ผลิต, แบรนด์, device, product, board, hardware, fingerprint, bootloader, build id/tags/type แต่ละฟิลด์ `Build.*` เทียบกับทุกตัวแปร `ro.product.*` (system/vendor/odm), เนทีฟ และ shell
* **ตัวระบุ**: serial (getter หลายตัว), Android ID (settings และ provider), GSF ID, advertising ID, IMEI/primary IMEI/MEID/IMSI/ICCID, user serial
* **โทรศัพท์**: พื้นผิว TelephonyManager (ผู้ให้บริการ, SIM, เครือข่าย, โรมมิ่ง…), SubscriptionManager (หลาย SIM), cell info
* **เครือข่าย**: **MAC** ต่ออินเทอร์เฟซ (`NetworkInterface` เทียบ `/sys/class/net` เทียบ shell), Wi-Fi (SSID/BSSID/IP/MAC), บลูทูธ, DNS
* **เคอร์เนล / โปรเซส / ระบบ**: `uname`, boot id, uptime, UID/PID, SELinux, เขตเวลา, locale, สภาพแวดล้อม, บริการ/โปรเซสที่กำลังทำงาน
* **ฮาร์ดแวร์ / มีเดีย**: CPU, หน่วยความจำ, เซ็นเซอร์, จอแสดงผล, กล้อง, system features, GPU, Widevine DRM ID
* **แพ็กเกจ / บัญชี / WebView**: รายการและจำนวนแพ็กเกจที่ติดตั้ง, ไดเจสต์ลายเซ็นต่อแอป, ลายเซ็นของแอปนี้, การตรวจสอบแพ็กเกจของตนเอง, การแจงนับการแก้ intent, บัญชี, จำนวนบันทึกการโทร, user agent
* **ความสอดคล้องของ sandbox**: พื้นผิวอัตลักษณ์ระดับต่ำและพื้นผิวเคอร์เนล พร้อมชุดบริการ `dumpsys` ที่แอปซึ่งถูก sandbox อย่างถูกต้องไม่ควรเข้าถึงได้ สำหรับสิ่งเหล่านี้แอปจะตรวจว่าการเข้าถึงถูกปฏิเสธอย่างถูกต้องหรือไม่ พื้นผิวที่เข้าถึงได้ทั้งที่ไม่ควรจะถูกทำเครื่องหมายไว้เพื่อตรวจสอบ
* **ตัวระบุโฆษณา**: GAID จาก binder ของ Play Services บวกกับตระกูลกุญแจทั้งหมด (AAID, OAID/VAID และ `pps_*` ของ Huawei) ที่กวาดผ่าน settings store ทั้งสาม
* **ตัวตรวจจับ root / hook / อีมูเลเตอร์**: สิ่งตกค้างและสัญญาณที่ตัวจัดการ root, เฟรมเวิร์ก hook และอีมูเลเตอร์ทั่วไปทิ้งไว้ (Magisk, KernelSU, APatch, Xposed/LSPosed, Riru และอื่น ๆ ทำนองเดียวกัน) พร้อม verified boot state

## ดาวน์โหลดและการสนับสนุน

แต่ละรุ่นเผยแพร่ APK สองไฟล์: **SDK_35** มุ่งไปที่แซนด์บ็อกซ์สมัยใหม่ที่เข้มงวด และเป็นตัวที่ควรใช้ ส่วน **SDK_27** มุ่งไปที่ API ระดับเก่ากว่า มีประโยชน์สำหรับการเปรียบเทียบ ทั้งสองติดตั้งได้บน Android 8.0 ขึ้นไป

* Release (APK): https://github.com/VD171/VD-Infos/releases
* https://github.com/VD171/VD-Infos
* https://xdaforums.com/t/VD-Infos.4097379/
* https://t.me/RootDetected
* https://t.me/BlankAssistance

## เอเจนต์ AI

สร้างมาสำหรับเอเจนต์ AI และเครื่องมือ LLM ที่ทำงานบนอุปกรณ์ผ่าน shell (ผู้ช่วยเขียนโค้ด สคริปต์วิเคราะห์) แทนที่จะอ่านภาพหน้าจอ เอเจนต์อ่านผลลัพธ์ทั้งหมดได้ด้วยคำสั่งเดียว:

```sh
su -c cat /data/data/ru.vd171.vdinfos/files/last_snapshot.json
```

* **เนื้อหา:** โพรบทุกตัวพร้อมคำตัดสินและค่าจากทุกเลนส์ ใน JSON แบบเดียวกับปุ่มส่งออก หน้าจอแสดงเฉพาะค่าแรกของรายการที่ยุบไว้ ส่วนไฟล์มีครบทุกค่า
* **อัปเดตเมื่อใด:** เมื่อจบการสแกนแต่ละครั้ง จึงควรสแกนก่อน ไฟล์จะเก็บผลล่าสุดเสมอ
* **ข้อกำหนด:** root เพราะไฟล์อยู่ในพื้นที่เก็บข้อมูลส่วนตัวของแอป

## สถาปัตยกรรม

```
core/model      โดเมนที่เปลี่ยนแปลงไม่ได้: Lens, Category, Verdict, ProbeSpec, ProbeResult
probe/          NativeBridge (JNI), SystemProps (reflection), PropCatalog (ข้อมูล)
                SemanticProbes, IntegrityProbes, ProbeRegistry
engine/         ProbeEngine: fan-out ด้วยคอรูทีน สตรีมผลลัพธ์เป็น Flow
data/           SnapshotStore (คงอยู่ + diff), Exporter (แชร์ JSON/ข้อความ)
ui/             Jetpack Compose, Material 3, สีไดนามิก ความคืบหน้าสด
cpp/            native_probes.cpp: เลนส์เนทีฟ ไม่มี dependency
```

* **การขนาน**: โพรบกระจายบน dispatcher เริ่มต้นด้วยจำนวนใบอนุญาตที่จำกัด ผลลัพธ์ไหลเข้าสู่ UI ทันทีที่มาถึง
* **ไม่มีอะไรทำงานเบื้องหลัง**: ไม่มีบริการและไม่มีการสแกนตามกำหนด แอปทำงานเฉพาะตอนเปิดอยู่และปิดตัวเองเมื่อถูกทิ้งไว้เฉยๆ
* **ชั้นเนทีฟ**: `.so` ขนาดเล็กหนึ่งไฟล์ ไม่มีดีเพนเดนซี ผูกตามชื่อผ่าน `RegisterNatives` ตั้งใจให้เล็กจิ๋วและเรียบง่าย

## การมีส่วนร่วม

การมีส่วนร่วมส่วนใหญ่ไม่ต้องใช้ Kotlin: รายการต่าง ๆ เป็นข้อความธรรมดาใน `VDInfos/app/src/main/assets/data/` เพิ่มหรือลบหนึ่งบรรทัดแล้วเปิด pull request

* `*_apps.txt`: หนึ่งชื่อแพ็กเกจต่อบรรทัด
* `props.txt`: แคตตาล็อกพร็อพเพอร์ตี้ระบบ `หมวดหมู่<tab>คีย์`
* `spoof_keys.txt`: เมทริกซ์ spoof ของ settings `คีย์:ชนิด`
* `known_certs.txt`: แคตตาล็อกใบรับรองการเซ็น `SHA-256<tab>เจ้าของ` (แฮชเต็ม ดึงจาก APK จริงด้วย `apksigner verify --print-certs`)
* ไฟล์ `.txt` อื่น ๆ: หนึ่งรายการต่อบรรทัดเช่นกัน (ชิ้นส่วนชื่อโมดูลเคอร์เนล, ชื่อไฟล์ใน `/data/local/tmp`)

เครื่องหมาย `#` เริ่มคอมเมนต์ และบรรทัดว่างจะถูกข้าม บางไฟล์มีหลายฟิลด์ต่อบรรทัดคั่นด้วยช่องว่างหรือแท็บ หรือมีเครื่องหมายเสริม (`S` และ `@field` ใน `props.txt`) โปรดคงรูปแบบของบรรทัดที่มีอยู่แล้วในไฟล์ ยินดีรับการมีส่วนร่วมด้านโค้ดเช่นกัน การมีส่วนร่วมถือว่าคุณยอมรับให้ผลงานเผยแพร่ภายใต้ AGPL-3.0-or-later ของโครงการนี้

## แคตตาล็อก

แหล่งอ้างอิงการซ่อนและตรวจจับ root (คู่มือ, โมดูล, เฟรมเวิร์ก, ตัวตรวจจับ) อยู่ในแคตตาล็อกเฉพาะ: [CATALOG.md](CATALOG.md)

## กิตติกรรมประกาศ

ขอบคุณเป็นพิเศษแก่ **[frknkrc44](https://github.com/frknkrc44)** ผู้พัฒนา **[HMA-OSS](https://github.com/frknkrc44/HMA-OSS)** สำหรับความใส่ใจที่ทุ่มเทลงไป HMA-OSS คือที่ที่การแก้ไขหลายอย่างที่แอปนี้แนะนำถูกนำไปใช้ (ซ่อนแอปเป้าหมายและตั้งค่าพรีเซ็ต spoof) และทุกการกล่าวถึงมันภายในแอปจะลิงก์กลับไปยังแหล่งที่มา

ลิงก์ ช่อง และวิธีสนับสนุน: [HMA-OSS.md](HMA-OSS.md)

## เอกสาร

- **[Wiki](https://github.com/VD171/VD-Infos/wiki)**: เอกสารทั้งหมด อ่านออนไลน์ได้ใน 22 ภาษา
- **[คู่มือผู้ใช้](https://github.com/VD171/VD-Infos/wiki/USER-GUIDE)**: การติดตั้ง การเรียกใช้การสแกน การอ่านผลลัพธ์ และการแชร์รายงาน
- **[สำหรับเอเจนต์ AI](https://github.com/VD171/VD-Infos/wiki/AI-AGENTS)** และ **[รูปแบบการส่งออก](https://github.com/VD171/VD-Infos/wiki/EXPORT-FORMAT)**: รายงานที่เครื่องอ่านได้และสคีมาของมัน
- **[สถาปัตยกรรม](https://github.com/VD171/VD-Infos/wiki/ARCHITECTURE)** และ **[การสร้าง](https://github.com/VD171/VD-Infos/wiki/BUILDING)**: การทำงานและวิธีสร้าง
- **[ความเป็นส่วนตัว](https://github.com/VD171/VD-Infos/wiki/PRIVACY)**, **[ความปลอดภัย](https://github.com/VD171/VD-Infos/wiki/SECURITY)** และ **[จรรยาบรรณ](https://github.com/VD171/VD-Infos/wiki/CODE_OF_CONDUCT)**: คำชี้แจงความเป็นส่วนตัวและเอกสารการกำกับดูแล
- **[แคตตาล็อก](CATALOG.md)**: ข้อมูลอ้างอิงเรื่องการซ่อน root และการตรวจจับ (คู่มือ โมดูล เฟรมเวิร์ก และตัวตรวจจับ)
- **[บันทึกการเปลี่ยนแปลง](CHANGELOG.md)**: สิ่งที่เปลี่ยนไปในแต่ละรุ่น
- **[HMA-OSS](https://github.com/VD171/VD-Infos/wiki/HMA-OSS)**: โมดูลซ่อนแอปที่การแก้ไขของแอปนี้ต่อยอดมา (ลิงก์ ช่อง และวิธีสนับสนุน)
- **[การมีส่วนร่วม](https://github.com/VD171/VD-Infos/wiki/CONTRIBUTING)**: วิธีเพิ่มเป้าหมายการตรวจจับ (ส่วนใหญ่เป็นรายการข้อความธรรมดา ไม่ต้องใช้ Kotlin)

<!-- /vd-docs -->

## ดูเพิ่มเติม

- **[COPG-VD](https://github.com/VD171/COPG-VD)**: การสปูฟ fingerprint ของอุปกรณ์ทั้งเครื่อง / Play Integrity ครอบคลุมทั้งอุปกรณ์ พร้อมขอบเขตแยกตามแอป และ WebUI
- **[VDBackup](https://github.com/VD171/VD-Backup)**: สำรองและกู้คืนแอปและข้อมูลแบบเต็มในฐานะ root ขับเคลื่อนทั้งหมดจาก WebUI
- **[VD-dropbear](https://github.com/VD171/VD-dropbear)**: ตัว SSH daemon แบบสแตนด์อโลนที่ทำงานด้วยสิทธิ์รูท (Dropbear).
- **[VDGoogle](https://github.com/VD171/VD-Google)**: บริการ Google ของคุณ (RCS, Wallet, การรับรอง Play Integrity) อ่านได้บนอุปกรณ์ของคุณโดยไม่ต้องใช้อินเทอร์เน็ต.
- **[VDInstaller](https://github.com/VD171/VD-Installer)**: ตัวติดตั้งแบบ sideload ด้วยสิทธิ์ root ที่ไร้แรงเสียดทาน สำหรับ APK เดี่ยว แบบชุด และแบบแยก พร้อมสวิตช์ตัวตรวจสอบ Play Protect และการปลอมแหล่งที่มาของการติดตั้ง
- **[VDLiveUpdate](https://github.com/VD171/VDLiveUpdate)**: เอนจินอัปเดตตัวเองแบบเพิ่มทีละส่วนโดยไม่ต้องแฟลช ฝังอยู่ในโมดูล KernelSU/APatch/Magisk
- **[VD-Modules](https://github.com/VD171/VD-Modules)**: บ้านและแคตตาล็อกของระบบนิเวศ Android ของ VD171.
- **[@VictorGabriel7Dev/build.prop](https://github.com/VictorGabriel7Dev/build.prop)**: ชุดข้อมูล fingerprint ของ `build.prop` จาก Pixel (fork ของ [@T3SL4](https://github.com/0x11DFE))
- **[@VictorGabriel7Dev/mtproto-store](https://github.com/VictorGabriel7Dev/mtproto-store)**: ใช้ Telegram เป็น object store ผ่าน CLI เล็ก ๆ ที่เขียนด้วย Go

## ติดต่อ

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

## สัญญาอนุญาต

**GNU AGPL-3.0-or-later**: ดู [LICENSE](LICENSE) เป็น copyleft รวมถึงข้อกำหนดเครือข่าย: ผู้ใดรันเวอร์ชันที่แก้ไข (แม้ในรูปแบบบริการ) ต้องเสนอซอร์สของมัน เลือกโดยเจตนาสำหรับเครื่องมือวิจัย/ต่อต้านการตรวจจับ เพื่อให้ fork เปิดอยู่เสมอ

## เครื่องหมายการค้า

VD Infos เป็นเครื่องมือวิจัยและวินิจฉัยที่เป็นอิสระและไม่เป็นทางการ ไม่มีความเกี่ยวข้อง ไม่ได้รับการรับรอง และไม่ได้รับการสนับสนุนจากผู้จำหน่ายรายใดที่ซอฟต์แวร์ บริการ หรือเครื่องหมายของพวกเขาถูกอ่าน ตรวจจับ หรือระบุชื่อ (รวมถึง Google LLC และ Android Open Source Project) "Android", "Google", "Google Play", "Play Integrity", "Widevine" และชื่อผลิตภัณฑ์ โลโก้ และเครื่องหมายการค้าอื่น ๆ ทั้งหมดเป็นทรัพย์สินของเจ้าของที่เกี่ยวข้อง VD Infos อ่านเฉพาะสิ่งที่มีอยู่แล้วบนอุปกรณ์ของคุณและไม่ส่งอะไรไปที่ใด

## Tags

`android` `privacy` `security` `root-detection` `hook-detection` `spoof-detection` `anti-detection` `tamper-detection` `device-fingerprint` `magisk` `kernelsu` `lsposed` `play-integrity` `attestation` `tee` `keystore` `scanner` `diagnostics` `reverse-engineering` `kotlin`

---

📣 **เข้าร่วมช่องเพื่อรับการอัปเดต:** @Priv8_VD https://t.me/Priv8_VD
