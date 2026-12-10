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
  <b>Debugger metod.</b><br>
  Přečti každou hodnotu zařízení každou metodou, která ji dokáže přečíst, a seřaď je vedle sebe k porovnání.
</p>

<p align="center">
  <a href="https://github.com/VD171/VD-Infos/releases">Releases</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki">Wiki</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/USER-GUIDE">Uživatelská příručka</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/AI-AGENTS">AI agenti</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/EXPORT-FORMAT">Formát exportu</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/ARCHITECTURE">Architektura</a> ·
  <a href="CATALOG.md">Katalog</a> ·
  <a href="CHANGELOG.md">Changelog</a> ·
  <a href="https://xdaforums.com/t/VD-Infos.4097379/">XDA thread</a>
</p>

> **Languages:** [English](README.md) · [العربية](README.ar.md) · Čeština · [Deutsch](README.de.md) · [Español](README.es.md) · [فارسی](README.fa.md) · [Français](README.fr.md) · [हिन्दी](README.hi.md) · [Bahasa Indonesia](README.id.md) · [Italiano](README.it.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Português](README.pt.md) · [Русский](README.ru.md) · [Svenska](README.sv.md) · [ไทย](README.th.md) · [Türkçe](README.tr.md) · [Українська](README.uk.md) · [Tiếng Việt](README.vi.md) · [中文](README.zh.md)

<p align="center">
  <img src="images/vdinfos-01.png" height="420"/>
  <img src="images/vdinfos-02.png" height="420"/>
  <img src="images/vdinfos-03.png" height="420"/>
</p>

---

Android je nesmírně výkonný a všestranný operační systém, co vám nikdo neřekne, je, že všechny vaše osobní údaje a důvěrné informace jsou dostupné každé aplikaci, kterou nainstalujete, a chránit se proti takovému narušování soukromí je povinnost. VD Infos vám ukazuje příklad toho, co lze z vašeho zařízení zachytit, a dělá to jako *debugger metod*: pro každou informaci čte hodnotu **každou metodou, která ji dokáže přečíst**: frameworkové API, nativní rozhraní, shellové příkazy, systémové managery, content providery, soubory, syscally a hardwarový attestation klíče (TEE), a seřadí je vedle sebe, abyste mohli porovnat. Když se jedno čtení liší od ostatních, něco mezi tím tu plochu přepisuje: hookovací framework, spoofer, resolver shim. **ŽÁDNÉ INFORMACE SE NEUKLÁDAJÍ, NEODESÍLAJÍ ANI NEPŘENÁŠEJÍ DO ŽÁDNÉHO SOUBORU¹ ČI SERVERU**: vše běží na zařízení, hodnoty nesoucí identitu jsou maskovány, dokud je neodhalíte, a report opustí zařízení jen tehdy, když jej výslovně sdílíte nebo uložíte, chcete-li, zablokujte přístup k internetu firewallem nebo jej prostě vypněte.

> **¹ Výjimka:** každé skenování uloží úplnou zprávu do soukromého úložiště aplikace (`files/last_snapshot.json`). Číst ji může jen samotná aplikace nebo root, další skenování ji přepíše a zařízení nikdy neopustí. Existuje proto, aby AI agenti mohli přečíst úplný výsledek, viz **Pro AI agenty: úplná zpráva v JSON**.

## Co zkoumá

Každá položka se čte každou metodou, která ji dokáže přečíst (Java SDK / nativně / shell), a porovnává vedle sebe:

* **~530 systémových vlastností** čtených několika nezávislými cestami: přes Java API, nativní rozhraní vlastností a shellový příkaz `getprop` dosažený různými způsoby, pak seřazených vedle sebe a porovnaných. Protože tyto cesty neprocházejí všechny stejnou vrstvou, hodnota přepsaná na jedné, ale ne na jiné se projeví jako rozpor.
* **Identita zařízení**: model, výrobce, značka, device, product, board, hardware, fingerprint, bootloader, build id/tags/type, každé pole `Build.*` proti všem jeho variantám `ro.product.*` (system/vendor/odm), nativně a přes shell.
* **Identifikátory**: serial (mnoho getterů), Android ID (settings a provider), GSF ID, advertising ID, IMEI/primary IMEI/MEID/IMSI/ICCID, user serial.
* **Telefonie**: plocha TelephonyManageru (operátor, SIM, síť, roaming...), SubscriptionManager (multi-SIM), cell info.
* **Síť**: **MAC** na rozhraní (`NetworkInterface` vs `/sys/class/net` vs shell), Wi-Fi (SSID/BSSID/IP/MAC), Bluetooth, DNS.
* **Jádro / proces / systém**: `uname`, boot id, uptime, UID/PID, SELinux, časové pásmo, locale, prostředí, běžící služby/procesy.
* **Hardware / média**: CPU, paměť, senzory, displej, fotoaparáty, system features, GPU, Widevine DRM ID.
* **Balíčky / účty / WebView**: seznam a počet nainstalovaných balíčků, digesty podpisů podle aplikací, podpis této aplikace, introspekce vlastního balíčku, výčty rozlišení intentů, účty, počet záznamů v protokolu hovorů, user agent.
* **Shoda se sandboxem**: nízkoúrovňové identitní a jádrové plochy a sada služeb `dumpsys`, které by správně izolovaná aplikace neměla být schopna dosáhnout. U nich aplikace kontroluje, zda je přístup správně odepřen, plocha dosažitelná tam, kde by neměla být, se označí k přezkoumání.
* **Reklamní identifikátory**: GAID z binderu Play Services plus celá rodina klíčů (AAID, OAID/VAID a `pps_*` od Huawei) prohledaná ve třech settings store.
* **Detektory root / hook / emulátoru**: artefakty a signály, které zanechávají běžné správce rootu, hookovací frameworky a emulátory (Magisk, KernelSU, APatch, Xposed/LSPosed, Riru a podobné), plus verified boot state.

## Stažení a podpora

Každé vydání publikuje dva APK: **SDK_35** cílí na přísný moderní sandbox a je ten, který se má použít, **SDK_27** cílí na starší úroveň API, užitečné pro porovnání. Oba se instalují na Android 8.0 a novější.

* Release (APK): https://github.com/VD171/VD-Infos/releases
* https://github.com/VD171/VD-Infos
* https://xdaforums.com/t/VD-Infos.4097379/
* https://t.me/RootDetected
* https://t.me/BlankAssistance

## AI agenti

Určeno pro AI agenty a nástroje LLM, které na zařízení pracují přes shell (programovací asistenti, analytické skripty). Místo čtení snímků obrazovky přečte agent celý výsledek jedním příkazem:

```sh
su -c cat /data/data/ru.vd171.vdinfos/files/last_snapshot.json
```

* **Co obsahuje:** každou sondu s verdiktem a hodnotou všech čoček, ve stejném JSON jako tlačítko exportu. Obrazovka u sbalené položky ukazuje jen první čtení, soubor obsahuje všechna.
* **Kdy se aktualizuje:** na konci každého skenování, takže nejdřív spusťte skenování, soubor vždy obsahuje to nejnovější.
* **Požadavek:** root, protože soubor leží v soukromém úložišti aplikace.

## Architektura

```
core/model      neměnná doména: Lens, Category, Verdict, ProbeSpec, ProbeResult
probe/          NativeBridge (JNI), SystemProps (reflexe), PropCatalog (data)
                SemanticProbes, IntegrityProbes, ProbeRegistry
engine/         ProbeEngine: fan-out na korutinách, streamuje výsledky jako Flow
data/           SnapshotStore (perzistence + diff), Exporter (sdílení JSON/text)
ui/             Jetpack Compose, Material 3, dynamická barva, živý průběh
cpp/            native_probes.cpp: nativní čočka, bez závislostí
```

* **Paralelismus**: Sondy se rozvětví na výchozím dispatcheru s omezeným počtem povolení, výsledky proudí do UI, jakmile dorazí.
* **Nic na pozadí**: žádné služby ani plánované skeny, aplikace běží jen když je otevřená a sama se zavře, když zůstane nečinná.
* **Nativní vrstva**: jedna malá `.so` bez závislostí, vázaná podle jména přes `RegisterNatives`, záměrně nepatrná a jednoduchá.

## Přispívání

Většina příspěvků nevyžaduje Kotlin: seznamy jsou prostý text v `VDInfos/app/src/main/assets/data/`. Přidejte nebo odeberte jeden řádek a otevřete pull request.

* `*_apps.txt`: jedno jméno balíčku na řádek
* `props.txt`: katalog systémových vlastností, `KATEGORIE<tab>klíč`
* `spoof_keys.txt`: matice spoof nastavení, `klíč:TYP`
* `known_certs.txt`: katalog podpisových certifikátů, `SHA-256<tab>vlastník` (celý hash, ze skutečného APK přes `apksigner verify --print-certs`)
* ostatní soubory `.txt`: také jeden záznam na řádek (fragmenty názvů modulů jádra, názvy v `/data/local/tmp`)

`#` začíná komentář, prázdné řádky se ignorují. Některé soubory obsahují na řádku několik polí oddělených mezerou nebo tabulátorem, případně volitelné značky (`S` a `@field` v `props.txt`), zachovejte podobu řádků, které už v souboru jsou. Příspěvky v kódu jsou také vítány. Přispěním souhlasíte, že vaše práce bude šířena pod AGPL-3.0-or-later tohoto projektu.

## Katalog

Reference ke skrývání a detekci rootu (návody, moduly, frameworky, detektory) jsou v samostatném katalogu: [CATALOG.md](CATALOG.md).

## Poděkování

Zvláštní poděkování patří **[frknkrc44](https://github.com/frknkrc44)**, vývojáři **[HMA-OSS](https://github.com/frknkrc44/HMA-OSS)**, za péči do něj vloženou. HMA-OSS je místo, kde se aplikuje několik oprav, které tato aplikace navrhuje (skrytí cílových aplikací a nastavení presetů spoof), a každá zmínka o něm v aplikaci odkazuje zpět na jeho zdroj.

Jeho odkazy, kanály a jak jej podpořit: [HMA-OSS.md](HMA-OSS.md).

## Dokumentace

- **[Wiki](https://github.com/VD171/VD-Infos/wiki)**: veškerá dokumentace, k prohlížení online ve 22 jazycích.
- **[Uživatelská příručka](https://github.com/VD171/VD-Infos/wiki/USER-GUIDE)**: instalace, spuštění skenu, čtení výsledku a sdílení reportu.
- **[Pro AI agenty](https://github.com/VD171/VD-Infos/wiki/AI-AGENTS)** a **[Formát exportu](https://github.com/VD171/VD-Infos/wiki/EXPORT-FORMAT)**: strojově čitelný report a jeho schéma.
- **[Architektura](https://github.com/VD171/VD-Infos/wiki/ARCHITECTURE)** a **[Sestavení](https://github.com/VD171/VD-Infos/wiki/BUILDING)**: jak to funguje a jak to sestavit.
- **[Soukromí](https://github.com/VD171/VD-Infos/wiki/PRIVACY)**, **[Bezpečnost](https://github.com/VD171/VD-Infos/wiki/SECURITY)** a **[Kodex chování](https://github.com/VD171/VD-Infos/wiki/CODE_OF_CONDUCT)**: prohlášení o soukromí a dokumenty o správě projektu.
- **[Katalog](CATALOG.md)**: reference ke skrývání rootu a detekci (průvodci, moduly, frameworky a detektory).
- **[Seznam změn](CHANGELOG.md)**: co se změnilo v každém vydání.
- **[HMA-OSS](https://github.com/VD171/VD-Infos/wiki/HMA-OSS)**: modul pro skrývání aplikací, na kterém stojí opravy této aplikace (jeho odkazy, kanály a jak jej podpořit).
- **[Přispívání](https://github.com/VD171/VD-Infos/wiki/CONTRIBUTING)**: jak přidat cíle detekce (většinou prosté textové seznamy, bez potřeby Kotlinu).

<!-- /vd-docs -->

## Viz také

- **[COPG-VD](https://github.com/VD171/COPG-VD)**: globální falšování otisku zařízení a Play Integrity, pro celé zařízení s rozsahem pro jednotlivé aplikace a s WebUI.
- **[VDBackup](https://github.com/VD171/VD-Backup)**: úplné zálohování a obnovení aplikací a dat pomocí root, ovládané výhradně z WebUI.
- **[VDdropbear](https://github.com/VD171/VD-dropbear)**: samostatný rootovaný SSH démon (Dropbear).
- **[VDGoogle](https://github.com/VD171/VD-Google)**: tvoje služby Google (RCS, Wallet, atestace Play Integrity), čtené v zařízení bez internetu.
- **[VDInstaller](https://github.com/VD171/VD-Installer)**: bezproblémový rootový instalátor pro sideload jednotlivých, dávkových a rozdělených APK, s přepínačem ověřování Play Protect a falšováním zdroje instalace.
- **[VDLiveUpdate](https://github.com/VD171/VDLiveUpdate)**: přírůstkový engine pro samoaktualizaci bez flashování, vložený do modulů KernelSU, APatch a Magisk.
- **[VDModules](https://github.com/VD171/VD-Modules)**: domov a katalog ekosystému Androidu od VD171.
- **[@VictorGabriel7Dev/build.prop](https://github.com/VictorGabriel7Dev/build.prop)**: datová sada otisků `build.prop` z Pixelu (fork od [@T3SL4](https://github.com/0x11DFE)).
- **[@VictorGabriel7Dev/mtproto-store](https://github.com/VictorGabriel7Dev/mtproto-store)**: použijte Telegram jako úložiště objektů z drobného Go CLI.

## Kontakty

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

## Licence

**GNU AGPL-3.0-or-later**: viz [LICENSE](LICENSE). Copyleft včetně síťové klauzule: kdokoli spustí upravenou verzi (i jako službu), musí nabídnout její zdrojový kód. Zvoleno záměrně pro výzkumný/anti-detekční nástroj, aby forky zůstaly otevřené.

## Ochranné známky

VD Infos je nezávislý, neoficiální výzkumný a diagnostický nástroj. Není spojen s žádným z dodavatelů, jejichž software, služby nebo značky čte, detekuje nebo jmenuje, ani jimi není podporován či sponzorován (včetně Google LLC a Android Open Source Project). "Android", "Google", "Google Play", "Play Integrity", "Widevine" a všechny ostatní názvy produktů, loga a ochranné známky jsou majetkem příslušných vlastníků. VD Infos čte pouze to, co už na vašem zařízení je, a nikam nic neodesílá.

## Tags

`android` `privacy` `security` `root-detection` `hook-detection` `spoof-detection` `anti-detection` `tamper-detection` `device-fingerprint` `magisk` `kernelsu` `lsposed` `play-integrity` `attestation` `tee` `keystore` `scanner` `diagnostics` `reverse-engineering` `kotlin`

---

📣 **Připojte se ke kanálu pro aktualizace:** @Priv8_VD https://t.me/Priv8_VD
