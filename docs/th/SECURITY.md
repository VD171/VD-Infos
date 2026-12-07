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

> **Languages:** [English](../../SECURITY.md) · [العربية](../ar/SECURITY.md) · [Čeština](../cs/SECURITY.md) · [Deutsch](../de/SECURITY.md) · [Español](../es/SECURITY.md) · [فارسی](../fa/SECURITY.md) · [Français](../fr/SECURITY.md) · [हिन्दी](../hi/SECURITY.md) · [Bahasa Indonesia](../id/SECURITY.md) · [Italiano](../it/SECURITY.md) · [日本語](../ja/SECURITY.md) · [한국어](../ko/SECURITY.md) · [Nederlands](../nl/SECURITY.md) · [Polski](../pl/SECURITY.md) · [Português](../pt/SECURITY.md) · [Русский](../ru/SECURITY.md) · [Svenska](../sv/SECURITY.md) · ไทย · [Türkçe](../tr/SECURITY.md) · [Українська](../uk/SECURITY.md) · [Tiếng Việt](../vi/SECURITY.md) · [中文](../zh/SECURITY.md)

---

# นโยบายความปลอดภัย

VD Infos เป็นเครื่องมือด้านความเป็นส่วนตัวที่อ่านสถานะอุปกรณ์ที่ละเอียดอ่อน ดังนั้นรายงานด้านความปลอดภัยจึงได้รับการพิจารณาอย่างจริงจัง

## การรายงานช่องโหว่

โปรดรายงานปัญหาด้านความปลอดภัย **แบบส่วนตัว** ไม่ใช่ในประเด็นสาธารณะ:

- ส่งอีเมลไปที่ **vd.priv8@pm.me**
- อธิบายปัญหา เวอร์ชันที่ได้รับผลกระทบ และวิธีการทำซ้ำมัน
- หากเกี่ยวข้องกับการเปิดเผยข้อมูล ให้อธิบายประเภทของปัญหา คุณไม่จำเป็นต้องแนบ exploit ที่ใช้งานได้

คุณจะได้รับการตอบกลับโดยเร็วที่สุด โปรดให้ช่วงเวลาที่สมเหตุสมผลในการแก้ไขปัญหาก่อนการเปิดเผยสู่สาธารณะใด ๆ

## สิ่งใดที่นับเป็นปัญหาด้านความปลอดภัย

เนื่องจากสิ่งที่ VD Infos สัญญาไว้ สิ่งเหล่านี้จึงสำคัญเป็นพิเศษ:

- สิ่งใดก็ตามที่จะทำให้แอปเข้าถึงเครือข่าย หรือส่งการอ่านค่าใด ๆ ออกจากอุปกรณ์
- สิ่งใดก็ตามที่จะทำให้ค่าที่บ่งบอกตัวตนรั่วไหลไปยัง **การส่งออก** ที่แชร์หรือบันทึก (หมายเลขซีเรียล, IMEI, ที่อยู่ MAC,
  รหัสโฆษณา และอื่น ๆ ทำนองนั้น) แม้จะมีการปิดบัง
- สิ่งใดก็ตามที่ให้แอปอื่นอ่านไฟล์รายงานส่วนตัวซึ่งควรอ่านได้โดยตัวแอปเองหรือ root เท่านั้น

## สิ่งใดที่ไม่ใช่ปัญหาด้านความปลอดภัย

- การอ่านค่าที่ดู "ผิด" แต่เป็นค่าที่ซื่อสัตย์ที่เมธอดส่งคืน VD Infos รายงานสิ่งที่แต่ละเมธอดบอก การอ่านการเปรียบเทียบเป็นของคุณที่จะทำ
  ดู[คู่มือผู้ใช้](USER-GUIDE.md)
- การอ่านค่าที่ทำเครื่องหมายว่าไม่พร้อมใช้งาน นั่นหมายความว่าเมธอดหนึ่งไม่สามารถอ่านค่านั้นบนอุปกรณ์ของคุณได้ ซึ่งเองก็เป็นส่วนหนึ่งของการเปรียบเทียบ

## เวอร์ชันที่รองรับ

รองรับเฉพาะเวอร์ชันล่าสุดที่เผยแพร่เท่านั้น โปรดทำซ้ำบนบิลด์ล่าสุดก่อนรายงาน

<!-- doc-footer -->

---

> _เอกสารนี้สร้างขึ้นด้วย Claude (Anthropic) และดูแลโดย VD171 ยินดีรับการแก้ไขและการปรับปรุง ดู [CONTRIBUTING.md](CONTRIBUTING.md)_
