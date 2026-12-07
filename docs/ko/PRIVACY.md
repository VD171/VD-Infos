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

> **Languages:** [English](../PRIVACY.md) · [العربية](../ar/PRIVACY.md) · [Čeština](../cs/PRIVACY.md) · [Deutsch](../de/PRIVACY.md) · [Español](../es/PRIVACY.md) · [فارسی](../fa/PRIVACY.md) · [Français](../fr/PRIVACY.md) · [हिन्दी](../hi/PRIVACY.md) · [Bahasa Indonesia](../id/PRIVACY.md) · [Italiano](../it/PRIVACY.md) · [日本語](../ja/PRIVACY.md) · 한국어 · [Nederlands](../nl/PRIVACY.md) · [Polski](../pl/PRIVACY.md) · [Português](../pt/PRIVACY.md) · [Русский](../ru/PRIVACY.md) · [Svenska](../sv/PRIVACY.md) · [ไทย](../th/PRIVACY.md) · [Türkçe](../tr/PRIVACY.md) · [Українська](../uk/PRIVACY.md) · [Tiếng Việt](../vi/PRIVACY.md) · [中文](../zh/PRIVACY.md)

---

# 프라이버시

프라이버시는 VD Infos의 한 기능이 아닙니다. 그것이 전부의 목적입니다. 이 페이지는 앱이 당신의
데이터로 무엇을 하고 무엇을 하지 않는지를, 당신이 검증할 수 있는 평이한 말로 정확히 밝힙니다.

## 약속

- **모든 것이 기기에서 동작합니다.** 어떤 읽은 값도 어떤 서버로도 전송, 업로드, 전달되지
  않습니다. 앱은 인터넷을 차단해도 완전하게 동작합니다.
- **계정 없음, 로그인 없음, 백그라운드 작업 없음.** 앱은 열려 있는 동안에만 읽고, 백그라운드
  에서는 아무것도 계속 돌리지 않으며, 방치되면 스스로 닫힙니다.
- **시스템의 아무것도 바뀌지 않습니다.** VD Infos는 읽고 비교할 뿐입니다. 기기의 상태에 결코
  쓰지 않습니다.

## 보고서는 당신 곁에 머문다

보고서는 **당신이 명시적으로 공유하거나 저장할 때만** 기기를 떠납니다. 그때까지는, 둘 다 기기
내의 두 곳에 존재합니다.

- **화면 위**, 앱이 열려 있는 동안.
- 앱의 **비공개 저장소** (`files/last_snapshot.json`) 안. 이는 앱 자신 또는 루트만 읽을 수
  있습니다. 다음 스캔이 그것을 덮어쓰고, 기기를 떠나지 않습니다. 이것은 도구와 AI 에이전트가
  완전한 결과를 읽을 수 있도록 존재합니다. [AI 에이전트 안내서](AI-AGENTS.md) 를 보세요.

## 내보내기는 가려진다

보고서를 공유하거나 저장할 때, 신원을 담은 값, 일련번호, IMEI, MAC 주소, 광고 ID 등, 은
당신이 공개 스레드에 붙여 넣은 보고서가 당신 자신의 식별자를 새어 나가게 하지 않도록, 보고서가
기록되기 전에 **가려집니다**. 판정과 구조는 보존됩니다. 가려지는 것은 민감한 값뿐입니다. 기기
내의 비공개 사본은 당신 자신의 용도를 위해 실제 값을 유지합니다.

## 권한

앱은 어떤 권한도 필요 없이 시작합니다. 해당 권한 (예를 들어 사용 정보 접근) 을 부여해야만
사용할 수 있게 되는 읽기도 있으며, 그것을 부여할지는 전적으로 당신의 선택입니다. 읽기를 사용할
수 없는 경우, 앱은 단순히 그렇다고 알립니다.

## 직접 검증하세요

이 중 어느 것도 믿음으로 받아들일 필요는 없습니다.

- 소스는 공개되어 있습니다: <https://github.com/VD171/VD-Infos>.
- 매니페스트는 소스 안에 있습니다. 어떤 권한을 선언하는지 확인하세요.
- 방화벽으로 앱의 네트워크 접근을 차단하거나, 인터넷을 꺼도, 똑같이 계속 동작합니다.

보고서를 읽는 법과 내보내기에 담기는 내용은 [사용자 안내서](USER-GUIDE.md) 를 보세요.

<!-- doc-footer -->

---

> _이 문서는 Claude (Anthropic)로 생성되었으며 VD171이 유지 관리합니다. 수정 및 개선을 환영합니다. [CONTRIBUTING.md](CONTRIBUTING.md)를 참조하세요._
