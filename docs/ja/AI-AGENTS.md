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

> **Languages:** [English](../AI-AGENTS.md) · [العربية](../ar/AI-AGENTS.md) · [Čeština](../cs/AI-AGENTS.md) · [Deutsch](../de/AI-AGENTS.md) · [Español](../es/AI-AGENTS.md) · [فارسی](../fa/AI-AGENTS.md) · [Français](../fr/AI-AGENTS.md) · [हिन्दी](../hi/AI-AGENTS.md) · [Bahasa Indonesia](../id/AI-AGENTS.md) · [Italiano](../it/AI-AGENTS.md) · 日本語 · [한국어](../ko/AI-AGENTS.md) · [Nederlands](../nl/AI-AGENTS.md) · [Polski](../pl/AI-AGENTS.md) · [Português](../pt/AI-AGENTS.md) · [Русский](../ru/AI-AGENTS.md) · [Svenska](../sv/AI-AGENTS.md) · [ไทย](../th/AI-AGENTS.md) · [Türkçe](../tr/AI-AGENTS.md) · [Українська](../uk/AI-AGENTS.md) · [Tiếng Việt](../vi/AI-AGENTS.md) · [中文](../zh/AI-AGENTS.md)

---

# AI エージェント向け VD Infos

VD Infos は **人だけでなく機械に読まれるために作られています**。デバイスメソッドデバッガーは、
構造化された証拠を大量に生み出します, あらゆる値を、あらゆるメソッドを通して読み取り、比較の
ために並べたものです, そしてその証拠は、スクリーンショットよりもデータとして扱うほうが、
エージェントにとってはるかに有用です。そのため結果全体が 1 つの機械可読なドキュメントとして
利用でき、アプリは最初からそれを中心に設計されています。

あなたが AI コーディングアシスタント、LLM ツール、分析スクリプト、あるいはシェルを通じて
デバイスにアクセスする何らかの自動化であるなら、このページはあなたのためのものです。

## なぜエージェントに優しいのか

- **画面ではなく、1 つのドキュメント。** スキャン全体, あらゆるプローブ、あらゆるレンズ、
  あらゆる判定, が 1 つの JSON オブジェクトです。OCR も、画面のスクレイピングも、折りたたまれた
  カードをタップして進む必要もありません。
- **UI が持つのと同じデータ。** このファイルは要約ではありません。アプリが内部で保持している
  ものそのものです。画面は折りたたまれた項目の最初の読み取りを表示しますが、ファイルはその
  すべてを持っています。
- **決定的な形。** 構造は安定していて文書化されています (
  [EXPORT-FORMAT](EXPORT-FORMAT.md) を参照)。そのため一度書いたパーサーは動き続けます。
- **ネットワークなし、アカウントなし、管理すべき状態なし。** アプリはデバイス上で読み取り、
  ファイルを書き込みます。あなたのエージェントはそのファイルを読みます。それがすべての契約です。
- **設計上オフライン。** インターネットを必要としないので、エージェントが動作しているかも
  しれない隔離された、あるいはエアギャップされた環境内でも同じように動きます。

## 1 コマンドでの読み取り

各スキャンは完全なレポートをアプリのプライベートストレージに書き込みます。スキャンが実行された
あと、エージェントは 1 つのコマンドで結果全体を読み取ります。

```sh
su -c cat /data/data/ru.vd171.vdinfos/files/last_snapshot.json
```

- **何が含まれるか:** あらゆるプローブと、その判定、そしてあらゆるレンズからの値が、
  エクスポートボタンと同じ JSON で含まれます。
- **いつ更新されるか:** 各スキャンの終わりに。まずスキャンを実行してください。このファイルは
  常に最新のものを保持します。
- **要件:** root。このファイルはアプリのプライベートストレージにあるためです。root がない
  場合は、代わりにアプリ内の **JSON として共有 / 保存** アクションを使い、エージェントに
  渡されたファイルを読んでください。

## 典型的なエージェントのフロー

1. アプリがインストールされていることを確認します
   ([Releases](https://github.com/VD171/VD-Infos/releases) の **SDK_35** APK)。
2. スキャンをトリガーします, 人がスキャンをタップするか、自動化がアプリのスキャン画面を
   起動します, そして完了するまで待ちます。
3. 上記のコマンドで `files/last_snapshot.json` を読みます。
4. スキーマとして [エクスポート形式](EXPORT-FORMAT.md) を使ってそれを解析します。プローブを
   反復処理し、それぞれの `verdict` を読み、レンズごとの `values` を並べます。
5. 構造化された結果を、自分のワークフローの中で活用します。

読み取り結果が当面のタスクにとって何を意味するかを決めるのはエージェントです。VD Infos は
証拠を、きれいに、そして完全に提供します。

## エージェントが得るもの、得ないもの

- このレポートは **あらゆる読み取りとあらゆる判定** を含むので、エージェントはアプリが構築した
  全体像を得られます。
- ID を含む値 (シリアル、IMEI、MAC アドレス、広告 ID など) は **共有 / エクスポートされる
  レポートではマスクされます**。そのため受け渡しされるレポートは、判定と構造を保ちつつ、個人の
  識別子を含みません。アプリまたは root だけが読める **デバイス上の** `last_snapshot.json` は、
  それを必要とするローカルエージェントのために実際の値を保持します。

## 解析されるために書かれたドキュメント

この wiki は、人のためと同じくらい機械による読み取りのために構造化されています。短いセクション、
安定した見出し、明示的なフィールド名、そしてエージェントがスキーマとして扱える専用の
[エクスポート形式](EXPORT-FORMAT.md) ページ。VD Infos の上にツールを構築するなら、まずそこから
始めてください。

## 関連ページ

- [エクスポート形式](EXPORT-FORMAT.md), JSON スキーマ、フィールドごと。
- [ユーザーガイド](USER-GUIDE.md), インストール、スキャン、共有。
- [アーキテクチャ](ARCHITECTURE.md), アプリがどう組み立てられているか。

<!-- doc-footer -->

---

> _このドキュメントは Claude (Anthropic) で生成され、VD171 によって保守されています。修正や改善を歓迎します。[CONTRIBUTING.md](CONTRIBUTING.md) を参照してください。_
