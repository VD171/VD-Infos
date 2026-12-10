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
  <b>Methoden-Debugger.</b><br>
  Lies jeden Gerätewert über jede Methode, die ihn lesen kann, und stelle sie zum Vergleich nebeneinander.
</p>

<p align="center">
  <a href="https://github.com/VD171/VD-Infos/releases">Releases</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki">Wiki</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/USER-GUIDE">Benutzerhandbuch</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/AI-AGENTS">KI-Agenten</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/EXPORT-FORMAT">Exportformat</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/ARCHITECTURE">Architektur</a> ·
  <a href="CATALOG.md">Katalog</a> ·
  <a href="CHANGELOG.md">Changelog</a> ·
  <a href="https://xdaforums.com/t/VD-Infos.4097379/">XDA thread</a>
</p>

> **Languages:** [English](README.md) · [العربية](README.ar.md) · [Čeština](README.cs.md) · Deutsch · [Español](README.es.md) · [فارسی](README.fa.md) · [Français](README.fr.md) · [हिन्दी](README.hi.md) · [Bahasa Indonesia](README.id.md) · [Italiano](README.it.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Português](README.pt.md) · [Русский](README.ru.md) · [Svenska](README.sv.md) · [ไทย](README.th.md) · [Türkçe](README.tr.md) · [Українська](README.uk.md) · [Tiếng Việt](README.vi.md) · [中文](README.zh.md)

<p align="center">
  <img src="images/vdinfos-01.png" height="420"/>
  <img src="images/vdinfos-02.png" height="420"/>
  <img src="images/vdinfos-03.png" height="420"/>
</p>

---

Android ist ein enorm leistungsfähiges und vielseitiges Betriebssystem, was dir niemand sagt: All deine persönlichen Daten und vertraulichen Informationen stehen jeder App zur Verfügung, die du installierst, und dich gegen diese Eingriffe in die Privatsphäre zu schützen ist eine Pflicht. VD Infos zeigt dir ein Beispiel dessen, was von deinem Gerät erfasst werden kann, und tut das als *Methoden-Debugger*: Für jede Information liest es den Wert über **jede Methode, die ihn lesen kann**: Framework-APIs, native Schnittstellen, Shell-Befehle, System-Manager, Content Provider, Dateien, Syscalls und Hardware-Key-Attestation (TEE), und stellt sie zum Vergleich nebeneinander. Wenn eine Lesung den anderen widerspricht, schreibt etwas dazwischen diese Oberfläche um: ein Hooking-Framework, ein Spoofer, ein Resolver-Shim. **ES WERDEN KEINE INFORMATIONEN GESPEICHERT, GESENDET ODER AN IRGENDEINE DATEI¹ ODER IRGENDEINEN SERVER ÜBERTRAGEN**: alles läuft auf dem Gerät, identitätstragende Werte sind maskiert, bis du sie aufdeckst, und ein Bericht verlässt das Gerät nur, wenn du ihn ausdrücklich teilst oder speicherst, wenn du willst, blockiere den Internetzugang mit einer Firewall oder schalte ihn einfach ab.

> **¹ Ausnahme:** jeder Scan legt seinen vollständigen Bericht im privaten Speicher der App ab (`files/last_snapshot.json`). Nur die App selbst oder root können ihn lesen, der nächste Scan überschreibt ihn und er verlässt das Gerät nie. Er existiert, damit KI-Agenten das vollständige Ergebnis lesen können, siehe **Für KI-Agenten: der vollständige Bericht als JSON**.

## Was es prüft

Jeder Punkt wird über jede Methode gelesen, die ihn lesen kann (Java-SDK / nativ / Shell), nebeneinander verglichen:

* **~530 Systemeigenschaften** über mehrere unabhängige Wege gelesen: die Java-API, die native Property-Schnittstelle und der auf unterschiedliche Weise erreichte `getprop`-Shell-Befehl, dann nebeneinander gestellt und verglichen. Da diese Wege nicht alle durch dieselbe Schicht verlaufen, zeigt sich ein Wert, der auf einem, aber nicht auf einem anderen umgeschrieben wurde, als Widerspruch.
* **Geräteidentität**: Modell, Hersteller, Marke, device, product, board, hardware, fingerprint, bootloader, build id/tags/type, jedes `Build.*`-Feld gegen alle seine `ro.product.*`-Varianten (system/vendor/odm), nativ und Shell.
* **Kennungen**: serial (viele Getter), Android ID (settings und provider), GSF ID, advertising ID, IMEI/primary IMEI/MEID/IMSI/ICCID, user serial.
* **Telefonie**: die TelephonyManager-Oberfläche (Betreiber, SIM, Netz, Roaming...), SubscriptionManager (Multi-SIM), cell info.
* **Netzwerk**: **MAC** pro Schnittstelle (`NetworkInterface` vs `/sys/class/net` vs Shell), Wi-Fi (SSID/BSSID/IP/MAC), Bluetooth, DNS.
* **Kernel / Prozess / System**: `uname`, boot id, uptime, UID/PID, SELinux, Zeitzone, locale, Umgebung, laufende Dienste/Prozesse.
* **Hardware / Medien**: CPU, Speicher, Sensoren, Display, Kameras, system features, GPU, Widevine-DRM-ID.
* **Pakete / Konten / WebView**: Liste und Anzahl installierter Pakete, Signatur-Digests pro App, Signatur dieser App, Selbstinspektion des eigenen Pakets, Intent-Auflösungs-Enumerationen, Konten, Anzahl der Anrufliste, user agent.
* **Sandbox-Konformität**: Low-Level-Identitäts- und Kernel-Oberflächen sowie eine Reihe von `dumpsys`-Diensten, die eine ordnungsgemäß isolierte App nicht erreichen können sollte. Für diese prüft die App, ob der Zugriff korrekt verweigert wird, eine Oberfläche, die erreichbar ist, obwohl sie es nicht sein sollte, wird zur Überprüfung markiert.
* **Werbe-Kennungen**: die GAID vom Play-Services-Binder plus die ganze Schlüsselfamilie (AAID, OAID/VAID und Huaweis `pps_*`), abgesucht über die drei settings stores.
* **Root- / Hook- / Emulator-Detektoren**: Artefakte und Signale, die gängige Root-Manager, Hooking-Frameworks und Emulatoren hinterlassen (Magisk, KernelSU, APatch, Xposed/LSPosed, Riru und dergleichen), plus verified boot state.

## Download und Support

Jedes Release veröffentlicht zwei APKs: **SDK_35** zielt auf die strikte moderne Sandbox und ist das zu verwendende, **SDK_27** zielt auf ein älteres API-Level, nützlich zum Vergleich. Beide lassen sich ab Android 8.0 installieren.

* Release (APK): https://github.com/VD171/VD-Infos/releases
* https://github.com/VD171/VD-Infos
* https://xdaforums.com/t/VD-Infos.4097379/
* https://t.me/RootDetected
* https://t.me/BlankAssistance

## KI-Agenten

Gedacht für KI-Agenten und LLM-Werkzeuge, die über eine Shell auf dem Gerät arbeiten (Programmierassistenten, Analyseskripte). Statt Screenshots zu lesen, liest der Agent das gesamte Ergebnis mit einem Befehl:

```sh
su -c cat /data/data/ru.vd171.vdinfos/files/last_snapshot.json
```

* **Inhalt:** jede Sonde mit ihrem Urteil und dem Wert aller Linsen, im selben JSON wie der Export-Button. Der Bildschirm zeigt bei einem eingeklappten Eintrag nur den ersten Messwert, die Datei enthält alle.
* **Aktualisierung:** am Ende jedes Scans, also zuerst einen Scan starten, die Datei enthält immer den neuesten.
* **Voraussetzung:** root, weil die Datei im privaten Speicher der App liegt.

## Architektur

```
core/model      unveränderliche Domäne: Lens, Category, Verdict, ProbeSpec, ProbeResult
probe/          NativeBridge (JNI), SystemProps (Reflexion), PropCatalog (Daten)
                SemanticProbes, IntegrityProbes, ProbeRegistry
engine/         ProbeEngine: Coroutine-Fan-out, streamt Ergebnisse als Flow
data/           SnapshotStore (Persistenz + Diff), Exporter (JSON-/Text-Freigabe)
ui/             Jetpack Compose, Material 3, dynamische Farbe, Live-Fortschritt
cpp/            native_probes.cpp: die native Linse, ohne Abhängigkeiten
```

* **Parallelität**: Die Sonden fächern über den Standard-Dispatcher mit begrenzter Permit-Anzahl auf, die Ergebnisse strömen in die UI, sobald sie eintreffen.
* **Nichts im Hintergrund**: keine Dienste und keine geplanten Scans, die App läuft nur, solange sie geöffnet ist, und schließt sich selbst, wenn sie untätig bleibt.
* **Native Schicht**: eine kleine, abhängigkeitsfreie `.so`, per Name über `RegisterNatives` gebunden, bewusst winzig und einfach gehalten.

## Mitwirken

Die meisten Beiträge brauchen kein Kotlin: die Listen liegen als reiner Text unter `VDInfos/app/src/main/assets/data/`. Füge eine Zeile hinzu oder entferne sie und öffne einen Pull Request.

* `*_apps.txt`: ein Paketname pro Zeile
* `props.txt`: der Katalog der Systemeigenschaften, `KATEGORIE<tab>Schlüssel`
* `spoof_keys.txt`: die Settings-Spoof-Matrix, `Schlüssel:TYP`
* `known_certs.txt`: der Katalog der Signaturzertifikate, `SHA-256<tab>Inhaber` (voller Hash, aus einer echten APK mit `apksigner verify --print-certs`)
* weitere `.txt`-Dateien: ebenfalls ein Eintrag pro Zeile (Kernelmodul-Namensfragmente, Namen in `/data/local/tmp`)

Ein `#` beginnt einen Kommentar, leere Zeilen werden ignoriert. Einige Dateien enthalten mehrere durch Leerzeichen oder Tab getrennte Felder pro Zeile oder optionale Marker (`S` und `@field` in `props.txt`), behalte die Form der bereits vorhandenen Zeilen bei. Code-Beiträge sind ebenfalls willkommen. Mit deinem Beitrag stimmst du zu, dass er unter der AGPL-3.0-or-later dieses Projekts erscheint.

## Katalog

Referenzen zum Verbergen und Erkennen von Root (Anleitungen, Module, Frameworks, Detektoren) liegen in einem eigenen Katalog: [CATALOG.md](CATALOG.md).

## Danksagungen

Besonderer Dank an **[frknkrc44](https://github.com/frknkrc44)**, Entwickler von **[HMA-OSS](https://github.com/frknkrc44/HMA-OSS)**, für die investierte Sorgfalt. HMA-OSS ist der Ort, an dem mehrere der von dieser App vorgeschlagenen Korrekturen angewendet werden (Ziel-Apps verbergen und Spoof-Presets setzen), und jede Erwähnung davon in der App verlinkt zurück auf die Quelle.

Seine Links, Kanäle und wie man es unterstützt: [HMA-OSS.md](HMA-OSS.md).

## Dokumentation

- **[Wiki](https://github.com/VD171/VD-Infos/wiki)**: die gesamte Dokumentation, online in 22 Sprachen durchblätterbar.
- **[Benutzerhandbuch](https://github.com/VD171/VD-Infos/wiki/USER-GUIDE)**: Installieren, einen Scan ausführen, das Ergebnis lesen und einen Bericht teilen.
- **[Für KI-Agenten](https://github.com/VD171/VD-Infos/wiki/AI-AGENTS)** und **[Exportformat](https://github.com/VD171/VD-Infos/wiki/EXPORT-FORMAT)**: der maschinenlesbare Bericht und sein Schema.
- **[Architektur](https://github.com/VD171/VD-Infos/wiki/ARCHITECTURE)** und **[Erstellen](https://github.com/VD171/VD-Infos/wiki/BUILDING)**: wie es funktioniert und wie man es baut.
- **[Datenschutz](https://github.com/VD171/VD-Infos/wiki/PRIVACY)**, **[Sicherheit](https://github.com/VD171/VD-Infos/wiki/SECURITY)** und **[Verhaltenskodex](https://github.com/VD171/VD-Infos/wiki/CODE_OF_CONDUCT)**: die Datenschutzerklärung und die Governance-Dokumente.
- **[Katalog](CATALOG.md)**: Referenzen zum Verstecken von Root und zur Erkennung (Anleitungen, Module, Frameworks und Detektoren).
- **[Änderungsprotokoll](CHANGELOG.md)**: was sich in jeder Version geändert hat.
- **[HMA-OSS](https://github.com/VD171/VD-Infos/wiki/HMA-OSS)**: das App-Versteck-Modul, auf dem die Fixes dieser App aufbauen (seine Links, Kanäle und wie man es unterstützt).
- **[Mitwirken](https://github.com/VD171/VD-Infos/wiki/CONTRIBUTING)**: wie man Erkennungsziele hinzufügt (meist einfache Textlisten, kein Kotlin nötig).

<!-- /vd-docs -->

## Siehe auch

- **[COPG-VD](https://github.com/VD171/COPG-VD)**: globales Spoofing von Geräte-Fingerprint und Play Integrity, geräteweit mit App-spezifischem Bereich und einer WebUI.
- **[VDBackup](https://github.com/VD171/VD-Backup)**: vollständige Sicherung und Wiederherstellung von Apps und Daten als root, komplett über eine WebUI gesteuert.
- **[VDdropbear](https://github.com/VD171/VD-dropbear)**: ein eigenständiger SSH-Daemon mit Root-Rechten (Dropbear).
- **[VDGoogle](https://github.com/VD171/VD-Google)**: deine Google-Dienste (RCS, Wallet, Play-Integrity-Attestierungen), auf deinem Gerät gelesen, ohne Internet.
- **[VDInstaller](https://github.com/VD171/VD-Installer)**: ein reibungsloser Root-Sideload-Installer für einzelne, Batch- und Split-APKs, mit einem Schalter für den Play Protect-Prüfer und Spoofing der Installationsquelle.
- **[VDLiveUpdate](https://github.com/VD171/VDLiveUpdate)**: eine flashlose, inkrementelle Selbstaktualisierungs-Engine, eingebettet in KernelSU-, APatch- und Magisk-Module.
- **[VDModules](https://github.com/VD171/VD-Modules)**: die Heimat und der Katalog des Android-Ökosystems von VD171.
- **[@VictorGabriel7Dev/build.prop](https://github.com/VictorGabriel7Dev/build.prop)**: ein Datensatz mit Pixel-`build.prop`-Fingerprints (Fork von [@T3SL4](https://github.com/0x11DFE)).
- **[@VictorGabriel7Dev/mtproto-store](https://github.com/VictorGabriel7Dev/mtproto-store)**: telegram als Objektspeicher nutzen, über ein winziges Go-CLI.

## Kontakte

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

## Lizenz

**GNU AGPL-3.0-or-later**: siehe [LICENSE](LICENSE). Copyleft, einschließlich der Netzwerkklausel: Wer eine geänderte Version ausführt (auch als Dienst), muss ihren Quellcode anbieten. Bewusst für ein Forschungs-/Anti-Erkennungs-Tool gewählt, um Forks offen zu halten.

## Marken

VD Infos ist ein unabhängiges, inoffizielles Forschungs- und Diagnosewerkzeug. Es steht in keiner Verbindung zu den Anbietern, deren Software, Dienste oder Marken es liest, erkennt oder nennt, und wird von ihnen weder unterstützt noch gesponsert (einschließlich Google LLC und des Android Open Source Project). "Android", "Google", "Google Play", "Play Integrity", "Widevine" und alle anderen Produktnamen, Logos und Marken sind Eigentum ihrer jeweiligen Inhaber. VD Infos liest nur, was bereits auf deinem Gerät vorhanden ist, und sendet nichts irgendwohin.

## Tags

`android` `privacy` `security` `root-detection` `hook-detection` `spoof-detection` `anti-detection` `tamper-detection` `device-fingerprint` `magisk` `kernelsu` `lsposed` `play-integrity` `attestation` `tee` `keystore` `scanner` `diagnostics` `reverse-engineering` `kotlin`

---

📣 **Tritt dem Kanal für Updates bei:** @Priv8_VD https://t.me/Priv8_VD
