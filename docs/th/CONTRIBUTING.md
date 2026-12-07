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

> **Languages:** [English](../../CONTRIBUTING.md) · [العربية](../ar/CONTRIBUTING.md) · [Čeština](../cs/CONTRIBUTING.md) · [Deutsch](../de/CONTRIBUTING.md) · [Español](../es/CONTRIBUTING.md) · [فارسی](../fa/CONTRIBUTING.md) · [Français](../fr/CONTRIBUTING.md) · [हिन्दी](../hi/CONTRIBUTING.md) · [Bahasa Indonesia](../id/CONTRIBUTING.md) · [Italiano](../it/CONTRIBUTING.md) · [日本語](../ja/CONTRIBUTING.md) · [한국어](../ko/CONTRIBUTING.md) · [Nederlands](../nl/CONTRIBUTING.md) · [Polski](../pl/CONTRIBUTING.md) · [Português](../pt/CONTRIBUTING.md) · [Русский](../ru/CONTRIBUTING.md) · [Svenska](../sv/CONTRIBUTING.md) · ไทย · [Türkçe](../tr/CONTRIBUTING.md) · [Українська](../uk/CONTRIBUTING.md) · [Tiếng Việt](../vi/CONTRIBUTING.md) · [中文](../zh/CONTRIBUTING.md)

---

# การมีส่วนร่วม

ขอบคุณสำหรับความสนใจใน VD Infos การมีส่วนร่วมเป็นที่ยินดี: รายการตรวจจับ การแปล รายงานข้อบกพร่อง เอกสาร และโค้ด
การมีส่วนร่วมส่วนใหญ่ไม่ต้องใช้ Kotlin

## การมีส่วนร่วมที่ง่ายที่สุด: รายการต่าง ๆ

สิ่งที่แอปค้นหาส่วนใหญ่อยู่ในรูป **รายการข้อความธรรมดา** ภายใต้ `VDInfos/app/src/main/assets/data/` ไม่ใช่ในรูปโค้ด
การเพิ่มหรือลบเป้าหมายคือการแก้ไขหนึ่งบรรทัดและเปิด pull request:

- `*_apps.txt`, หนึ่งชื่อแพ็กเกจต่อบรรทัด
- `props.txt`, แคตาล็อกคุณสมบัติระบบ `CATEGORY<tab>key`
- `spoof_keys.txt`, เมทริกซ์การตั้งค่า `key:TYPE`
- `known_certs.txt`, แคตาล็อกใบรับรองการลงนาม `SHA-256<tab>owner` (แฮชฉบับเต็ม นำมาจาก APK จริงด้วย
  `apksigner verify --print-certs`)
- ไฟล์ `.txt` อื่น ๆ, หนึ่งรายการต่อบรรทัด (เศษชื่อเคอร์เนลโมดูล ชื่อไฟล์ และอื่น ๆ)

`#` เริ่มต้นความคิดเห็นและบรรทัดว่างจะถูกละเว้น บางไฟล์อัดฟิลด์ที่คั่นด้วยช่องว่างหรือแท็บไม่กี่ฟิลด์ต่อบรรทัด
หรือมีเครื่องหมายเสริม ให้คงรูปทรงของบรรทัดที่มีอยู่แล้วในไฟล์

## กฎพื้นฐาน

- **VD Infos อ่านความจริงและไม่เคยปลอมแปลงอะไร** มันรายงานสิ่งที่แต่ละเมธอดส่งคืน อย่างแม่นยำ อย่าปรับการอ่านค่าให้ดูดีขึ้น
  และอย่าเพิ่มสิ่งใดที่จะเปลี่ยนค่าแทนที่จะอ่านมัน
- **ความเป็นส่วนตัวเป็นสิ่งสัมบูรณ์** ทุกอย่างทำงานบนอุปกรณ์ อย่าเพิ่มการเรียกเครือข่าย หรือสิ่งใดที่ส่งการอ่านค่าออกจากอุปกรณ์
- **การส่งออกยังคงถูกปิดบัง** ค่าที่บ่งบอกตัวตนจะถูกปิดบังในรายงานที่แชร์ รักษาไว้เช่นนั้น

## การแปล

การแปลเป็นการมีส่วนร่วมที่มีค่า readme แปลต่อภาษา (`README.<lang>.md`) สตริงของแอปต่อภาษา และเอกสารนี้ภายใต้ `docs/<lang>/`
รักษาคำศัพท์ให้สอดคล้องกันภายในภาษาหนึ่ง ให้เข้ากับโทนที่มีอยู่ และอย่าแปลด้วยเครื่องสำหรับคำศัพท์ทางเทคนิคที่คุณไม่แน่ใจ

## การรายงานข้อบกพร่อง

เปิดประเด็นพร้อมรุ่นอุปกรณ์ของคุณ เวอร์ชัน Android และหากเกี่ยวกับการอ่านค่า ให้แนบ **การส่งออก** ที่แชร์
(ค่าที่บ่งบอกตัวตนของมันถูกปิดบัง) การส่งออกสร้างขึ้นเพื่อสิ่งนี้โดยเฉพาะ

## โค้ด

- บิลด์ release ไม่ใช่ debug ทดสอบบนอุปกรณ์จริง ดู[การสร้าง](BUILDING.md)
- เก็บความคิดเห็นออกจากโค้ด ชื่ออธิบายเจตนา เฮดเดอร์เดียวคือแบนเนอร์ใบอนุญาตที่ด้านบนของแต่ละไฟล์ซอร์ส
- ให้เข้ากับสไตล์ที่มีอยู่และทำให้การเปลี่ยนแปลงอยู่ในขอบเขต

## ใบอนุญาต

โดยการมีส่วนร่วม คุณยอมรับว่าการมีส่วนร่วมของคุณได้รับอนุญาตภายใต้ **GNU AGPL-3.0-or-later** ของโปรเจกต์

<!-- doc-footer -->

---

> _เอกสารนี้สร้างขึ้นด้วย Claude (Anthropic) และดูแลโดย VD171 ยินดีรับการแก้ไขและการปรับปรุง ดู [CONTRIBUTING.md](CONTRIBUTING.md)_
