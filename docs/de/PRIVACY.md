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

> **Languages:** [English](../PRIVACY.md) · [العربية](../ar/PRIVACY.md) · [Čeština](../cs/PRIVACY.md) · Deutsch · [Español](../es/PRIVACY.md) · [فارسی](../fa/PRIVACY.md) · [Français](../fr/PRIVACY.md) · [हिन्दी](../hi/PRIVACY.md) · [Bahasa Indonesia](../id/PRIVACY.md) · [Italiano](../it/PRIVACY.md) · [日本語](../ja/PRIVACY.md) · [한국어](../ko/PRIVACY.md) · [Nederlands](../nl/PRIVACY.md) · [Polski](../pl/PRIVACY.md) · [Português](../pt/PRIVACY.md) · [Русский](../ru/PRIVACY.md) · [Svenska](../sv/PRIVACY.md) · [ไทย](../th/PRIVACY.md) · [Türkçe](../tr/PRIVACY.md) · [Українська](../uk/PRIVACY.md) · [Tiếng Việt](../vi/PRIVACY.md) · [中文](../zh/PRIVACY.md)

---

# Datenschutz

Datenschutz ist kein Feature von VD Infos. Er ist der ganze Sinn. Diese Seite erklärt
genau, was die App mit deinen Daten tut und was nicht, in klaren Worten, die du
überprüfen kannst.

## Das Versprechen

- **Alles läuft auf dem Gerät.** Kein Messwert wird an irgendeinen Server gesendet,
  hochgeladen oder übertragen. Die App funktioniert vollständig bei blockiertem Internet.
- **Kein Konto, keine Anmeldung, keine Hintergrundarbeit.** Die App liest nur, während
  sie geöffnet ist, lässt nichts im Hintergrund laufen und schließt sich selbst, wenn sie
  im Leerlauf bleibt.
- **Nichts ändert sich an deinem System.** VD Infos liest und vergleicht nur, es schreibt
  niemals in den Zustand deines Geräts.

## Der Bericht bleibt bei dir

Ein Bericht verlässt das Gerät **nur, wenn du ihn ausdrücklich teilst oder speicherst**.
Bis dahin existiert er an zwei Stellen, beide auf dem Gerät:

- **Auf dem Bildschirm**, während die App geöffnet ist.
- Im **privaten Speicher** der App (`files/last_snapshot.json`), den nur die App selbst
  oder root lesen kann. Der nächste Scan überschreibt ihn, und er verlässt niemals das
  Gerät. Er existiert, damit Werkzeuge und KI-Agenten das vollständige Ergebnis lesen
  können, siehe den [KI-Agenten-Leitfaden](AI-AGENTS.md).

## Exporte sind maskiert

Wenn du einen Bericht teilst oder speicherst, werden identitätstragende Werte,
Seriennummern, IMEI, MAC-Adressen, Werbe-IDs und dergleichen, **maskiert**, bevor der
Bericht geschrieben wird, damit ein Bericht, den du in einen öffentlichen
Thread einfügst, nicht deine eigenen Kennungen preisgibt. Die Urteile und die Struktur bleiben
erhalten, nur die sensiblen Werte werden geschwärzt. Die private Kopie auf dem Gerät
behält die echten Werte zu deiner eigenen Verwendung.

## Berechtigungen

Die App startet, ohne dass eine Berechtigung erforderlich ist. Einige Messwerte werden
erst verfügbar, wenn du die passende Berechtigung erteilst (zum Beispiel
Nutzungszugriff), und sie zu erteilen ist völlig deine Wahl, wo ein Messwert nicht
verfügbar ist, sagt die App das einfach.

## Überprüfe es selbst

Du musst nichts davon auf Treu und Glauben hinnehmen:

- Der Quellcode ist öffentlich: <https://github.com/VD171/VD-Infos>.
- Das Manifest liegt im Quellcode, bestätige, welche Berechtigungen es deklariert.
- Blockiere den Netzwerkzugriff der App mit einer Firewall oder schalte das
  Internet aus, und sie funktioniert genauso weiter.

Siehe das [Benutzerhandbuch](USER-GUIDE.md) dafür, wie man einen Bericht liest und was
der Export enthält.

<!-- doc-footer -->

---

> _Diese Dokumentation wurde mit Claude (Anthropic) erstellt und wird von VD171 gepflegt. Korrekturen und Verbesserungen sind willkommen, siehe [CONTRIBUTING.md](CONTRIBUTING.md)._
