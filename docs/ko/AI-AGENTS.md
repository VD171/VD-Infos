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

> **Languages:** [English](../AI-AGENTS.md) · [العربية](../ar/AI-AGENTS.md) · [Čeština](../cs/AI-AGENTS.md) · [Deutsch](../de/AI-AGENTS.md) · [Español](../es/AI-AGENTS.md) · [فارسی](../fa/AI-AGENTS.md) · [Français](../fr/AI-AGENTS.md) · [हिन्दी](../hi/AI-AGENTS.md) · [Bahasa Indonesia](../id/AI-AGENTS.md) · [Italiano](../it/AI-AGENTS.md) · [日本語](../ja/AI-AGENTS.md) · 한국어 · [Nederlands](../nl/AI-AGENTS.md) · [Polski](../pl/AI-AGENTS.md) · [Português](../pt/AI-AGENTS.md) · [Русский](../ru/AI-AGENTS.md) · [Svenska](../sv/AI-AGENTS.md) · [ไทย](../th/AI-AGENTS.md) · [Türkçe](../tr/AI-AGENTS.md) · [Українська](../uk/AI-AGENTS.md) · [Tiếng Việt](../vi/AI-AGENTS.md) · [中文](../zh/AI-AGENTS.md)

---

# AI 에이전트를 위한 VD Infos

VD Infos는 **사람뿐 아니라 기계가 읽도록 만들어졌습니다**. 기기 메서드 디버거는 구조화된 증거를
많이 만들어 냅니다, 모든 값을, 모든 메서드를 통해 읽어, 비교를 위해 늘어놓은 것입니다, 그리고
그 증거는 스크린샷보다 데이터로서 에이전트에게 훨씬 더 유용합니다. 그래서 결과 전체가 하나의
기계 판독 가능 문서로 제공되며, 앱은 처음부터 그것을 중심으로 설계되었습니다.

당신이 AI 코딩 어시스턴트, LLM 도구, 분석 스크립트, 또는 셸을 통해 기기에 접근하는 어떤 자동화든
이라면, 이 페이지는 당신을 위한 것입니다.

## 왜 에이전트 친화적인가

- **화면이 아니라 하나의 문서.** 스캔 전체, 모든 프로브, 모든 렌즈, 모든 판정, 가 하나의 JSON
  객체입니다. OCR도, 화면 스크래핑도, 접힌 카드를 눌러 넘길 필요도 없습니다.
- **UI가 가진 것과 같은 데이터.** 이 파일은 요약이 아닙니다. 앱이 내부에 담고 있는 것 그 자체
  입니다. 화면은 접힌 항목의 첫 번째 읽은 값을 보여 주지만, 파일은 그 전부를 가지고 있습니다.
- **결정적인 형태.** 구조는 안정적이며 문서화되어 있어 ([EXPORT-FORMAT](EXPORT-FORMAT.md) 참조),
  한 번 작성한 파서는 계속 동작합니다.
- **네트워크 없음, 계정 없음, 관리할 상태 없음.** 앱은 기기에서 읽고 파일을 기록합니다. 당신의
  에이전트는 그 파일을 읽습니다. 그것이 계약의 전부입니다.
- **설계상 오프라인.** 인터넷이 필요 없으므로, 에이전트가 동작하고 있을지 모를 폐쇄된, 또는
  에어갭된 환경 안에서도 똑같이 동작합니다.

## 한 명령으로 읽기

각 스캔은 완전한 보고서를 앱의 비공개 저장소에 기록합니다. 스캔이 실행된 뒤, 에이전트는 단 하나의
명령으로 결과 전체를 읽습니다.

```sh
su -c cat /data/data/ru.vd171.vdinfos/files/last_snapshot.json
```

- **무엇이 담겨 있는가:** 모든 프로브와 그 판정, 그리고 모든 렌즈에서 나온 값이, 내보내기 버튼과
  같은 JSON으로 담겨 있습니다.
- **언제 갱신되는가:** 각 스캔이 끝날 때. 먼저 스캔을 실행하세요. 이 파일은 언제나 가장 최근의
  것을 담고 있습니다.
- **요구 사항:** 루트. 이 파일은 앱의 비공개 저장소에 있기 때문입니다. 루트가 없으면, 대신
  앱 내의 **JSON으로 공유 / 저장** 동작을 사용하고 에이전트에게 건네진 파일을 읽으세요.

## 전형적인 에이전트 흐름

1. 앱이 설치되어 있는지 확인합니다
   ([Releases](https://github.com/VD171/VD-Infos/releases) 의 **SDK_35** APK).
2. 스캔을 트리거합니다, 사람이 스캔을 누르거나, 자동화가 앱의 스캔 화면을 실행합니다, 그리고
   끝날 때까지 기다립니다.
3. 위의 명령으로 `files/last_snapshot.json` 을 읽습니다.
4. 스키마로 [내보내기 형식](EXPORT-FORMAT.md) 을 사용해 그것을 파싱합니다. 프로브를 순회하며
   각각의 `verdict` 을 읽고, 렌즈별 `values` 를 늘어놓습니다.
5. 구조화된 결과를 당신 자신의 워크플로 안에서 활용합니다.

읽은 값이 당면한 작업에 무엇을 의미하는지 결정하는 것은 에이전트입니다. VD Infos는 증거를,
깔끔하고 완전하게 제공합니다.

## 에이전트가 얻는 것, 얻지 못하는 것

- 이 보고서는 **모든 읽은 값과 모든 판정** 을 담고 있어, 에이전트는 앱이 구축한 전체 그림을
  얻습니다.
- 신원을 담은 값 (일련번호, IMEI, MAC 주소, 광고 ID 등) 은 **공유 / 내보낸 보고서에서는
  가려집니다**. 그래서 돌아다니는 보고서는 판정과 구조를 유지하면서 개인 식별자를 담지 않습니다.
  앱이나 루트만 읽을 수 있는 **기기 내** `last_snapshot.json` 은, 그것을 필요로 하는 로컬
  에이전트를 위해 실제 값을 유지합니다.

## 파싱되도록 쓰인 문서

이 wiki는 사람을 위한 만큼이나 기계의 읽기를 위해 구조화되어 있습니다. 짧은 절, 안정적인 제목,
명시적인 필드 이름, 그리고 에이전트가 스키마로 다룰 수 있는 전용 [내보내기 형식](EXPORT-FORMAT.md)
페이지. VD Infos 위에 도구를 구축한다면, 거기서부터 시작하세요.

## 관련 페이지

- [내보내기 형식](EXPORT-FORMAT.md), JSON 스키마, 필드별로.
- [사용자 안내서](USER-GUIDE.md), 설치, 스캔, 공유.
- [아키텍처](ARCHITECTURE.md), 앱이 어떻게 조립되어 있는가.

<!-- doc-footer -->

---

> _이 문서는 Claude (Anthropic)로 생성되었으며 VD171이 유지 관리합니다. 수정 및 개선을 환영합니다. [CONTRIBUTING.md](CONTRIBUTING.md)를 참조하세요._
