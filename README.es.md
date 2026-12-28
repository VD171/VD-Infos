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
  <b>Depurador de métodos del dispositivo.</b><br>
  Lee cada valor del dispositivo por todos los métodos capaces de leerlo y los alinea para que compares.
</p>

<p align="center">
  <a href="https://github.com/VD171/VD-Infos/releases">Releases</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki">Wiki</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/USER-GUIDE">Guía de usuario</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/AI-AGENTS">Agentes de IA</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/EXPORT-FORMAT">Formato de exportación</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/ARCHITECTURE">Arquitectura</a> ·
  <a href="CATALOG.md">Catálogo</a> ·
  <a href="CHANGELOG.md">Changelog</a> ·
  <a href="https://xdaforums.com/t/VD-Infos.4097379/">XDA thread</a>
</p>

> **Languages:** [English](README.md) · [العربية](README.ar.md) · [Čeština](README.cs.md) · [Deutsch](README.de.md) · Español · [فارسی](README.fa.md) · [Français](README.fr.md) · [हिन्दी](README.hi.md) · [Bahasa Indonesia](README.id.md) · [Italiano](README.it.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · [Português](README.pt.md) · [Русский](README.ru.md) · [Svenska](README.sv.md) · [ไทย](README.th.md) · [Türkçe](README.tr.md) · [Українська](README.uk.md) · [Tiếng Việt](README.vi.md) · [中文](README.zh.md)

<p align="center">
  <img src="images/vdinfos-01.png" height="420"/>
  <img src="images/vdinfos-02.png" height="420"/>
  <img src="images/vdinfos-03.png" height="420"/>
</p>

---

Android es un sistema operativo súper potente y versátil, lo que nadie te cuenta es que todos tus datos personales e información confidencial quedan al alcance de cada aplicación que instalas, y protegerte contra estas invasiones de privacidad es una obligación. VD Infos te muestra un ejemplo de lo que se puede capturar de tu dispositivo, y lo hace como un *depurador de métodos*: para cada dato lee el valor por **todos los métodos capaces de leerlo**: APIs del framework, interfaces nativas, comandos de shell, managers del sistema, content providers, archivos, syscalls y attestation de clave por hardware (TEE), y los alinea para que compares. Cuando una lectura discrepa de las demás, algo en medio está reescribiendo esa superficie: un framework de hooking, un spoofer, un shim de resolución. **NINGUNA INFORMACIÓN SE ALMACENA, ENVÍA NI TRANSMITE A NINGÚN ARCHIVO¹ O SERVIDOR**: todo se ejecuta en el dispositivo, los valores de identidad quedan enmascarados hasta que los reveles, y un informe solo sale del dispositivo cuando lo compartes o guardas explícitamente, si quieres, bloquea el acceso a internet con un firewall o simplemente apágalo.

> **¹ Excepción:** cada análisis guarda el informe completo en el almacenamiento privado de la app (`files/last_snapshot.json`). Solo la propia app o root pueden leerlo, el siguiente análisis lo sobrescribe y nunca sale del dispositivo. Existe para que los agentes de IA lean el resultado completo, ver **Para agentes de IA: el informe completo en JSON**.

## Qué inspecciona

Cada elemento se lee por todos los métodos capaces de leerlo (SDK Java / nativo / shell), comparados lado a lado:

* **~530 propiedades del sistema** leídas por varios caminos independientes: la API de Java, la interfaz nativa de propiedades y el comando de shell `getprop` alcanzado de distintas formas, luego alineadas y comparadas. Como estos caminos no pasan todos por la misma capa, un valor reescrito en uno pero no en otro aparece como una discrepancia.
* **Identidad del dispositivo**: modelo, fabricante, marca, device, product, board, hardware, fingerprint, bootloader, build id/tags/type, cada campo `Build.*` contra todas sus variantes `ro.product.*` (system/vendor/odm), nativo y shell.
* **Identificadores**: serial (varios getters), Android ID (settings y provider), GSF ID, advertising ID, IMEI/primary IMEI/MEID/IMSI/ICCID, user serial.
* **Telefonía**: la superficie de TelephonyManager (operadora, SIM, red, roaming...), SubscriptionManager (multi-SIM), cell info.
* **Red**: **MAC** por interfaz (`NetworkInterface` vs `/sys/class/net` vs shell), Wi-Fi (SSID/BSSID/IP/MAC), Bluetooth, DNS.
* **Kernel / proceso / sistema**: `uname`, boot id, uptime, UID/PID, SELinux, zona horaria, locale, entorno, servicios/procesos en ejecución.
* **Hardware / medios**: CPU, memoria, sensores, pantalla, cámaras, system features, GPU, ID DRM Widevine.
* **Paquetes / cuentas / WebView**: lista y recuento de paquetes instalados, digests de firma por app, firma de esta app, auto-inspección del propio paquete, enumeraciones de resolución de intents, cuentas, recuento del registro de llamadas, user agent.
* **Conformidad del sandbox**: superficies de identidad de bajo nivel y de kernel, más un conjunto de servicios de `dumpsys`, que una app correctamente aislada no debería poder alcanzar. Para estas la app comprueba si el acceso se rechaza correctamente, una superficie alcanzable cuando no debería estarlo se marca para revisión.
* **Identificadores de anuncios**: el GAID desde el binder de Play Services, más toda la familia de claves (AAID, OAID/VAID y los `pps_*` de Huawei) barrida por los tres settings stores.
* **Detectores de root / hook / emulador**: artefactos y señales que dejan los gestores de root, frameworks de hooking y emuladores comunes (Magisk, KernelSU, APatch, Xposed/LSPosed, Riru y similares), más el verified boot state.

## Descarga y soporte

Cada release publica dos APKs: **SDK_35** apunta al sandbox moderno y estricto, y es el recomendado, **SDK_27** apunta a un nivel de API más antiguo, útil para comparar. Ambos se instalan en Android 8.0 o superior.

* Release (APK): https://github.com/VD171/VD-Infos/releases
* https://github.com/VD171/VD-Infos
* https://xdaforums.com/t/VD-Infos.4097379/
* https://t.me/RootDetected
* https://t.me/BlankAssistance

## Agentes de IA

Pensado para agentes de IA y herramientas de LLM que trabajan en el dispositivo a través de un shell (asistentes de programación, scripts de análisis). En lugar de leer capturas de pantalla, el agente lee el resultado completo con un solo comando:

```sh
su -c cat /data/data/ru.vd171.vdinfos/files/last_snapshot.json
```

* **Qué contiene:** cada sonda con su veredicto y el valor de todas las lentes, en el mismo JSON que el botón de exportar. La pantalla solo muestra la primera lectura de un elemento contraído, el archivo las tiene todas.
* **Cuándo se actualiza:** al final de cada análisis, así que ejecuta uno antes, el archivo siempre contiene el más reciente.
* **Requisito:** root, porque el archivo está en el almacenamiento privado de la app.

## Arquitectura

```
core/model      dominio inmutable: Lens, Category, Verdict, ProbeSpec, ProbeResult
probe/          NativeBridge (JNI), SystemProps (reflexión), PropCatalog (datos)
                SemanticProbes, IntegrityProbes, ProbeRegistry
engine/         ProbeEngine: fan-out con coroutines, transmite resultados como un Flow
data/           SnapshotStore (persistencia + diff), Exporter (compartir JSON/texto)
ui/             Jetpack Compose, Material 3, color dinámico, progreso en vivo
cpp/            native_probes.cpp: la lente nativa, sin dependencias
```

* **Paralelismo**: Las sondas se despliegan en el dispatcher por defecto con un número de permisos acotado, los resultados fluyen a la UI a medida que llegan.
* **Nada en segundo plano**: sin servicios ni escaneos programados, la app se ejecuta solo mientras está abierta y se cierra sola cuando queda inactiva.
* **Capa nativa**: un `.so` pequeño, sin dependencias, enlazado por nombre vía `RegisterNatives`, deliberadamente diminuto y simple.

## Contribuir

La mayoría de las contribuciones no requieren Kotlin: las listas son texto plano en `VDInfos/app/src/main/assets/data/`. Añade o quita una línea y abre un pull request.

* `*_apps.txt`: un nombre de paquete por línea
* `props.txt`: el catálogo de propiedades del sistema, `CATEGORÍA<tab>clave`
* `spoof_keys.txt`: la matriz de spoof de settings, `clave:TIPO`
* `known_certs.txt`: el catálogo de certificados de firma, `SHA-256<tab>dueño` (hash completo, sacado de un APK real con `apksigner verify --print-certs`)
* otros archivos `.txt`: también una entrada por línea (fragmentos de nombre de módulos del kernel, nombres de archivo en `/data/local/tmp`)

Un `#` inicia un comentario, las líneas vacías se ignoran. Algunos archivos llevan varios campos separados por espacio o tab por línea, o marcadores opcionales (`S` y `@field` en `props.txt`), conserva la forma de las líneas que ya están en el archivo. Las contribuciones de código también son bienvenidas. Al contribuir aceptas que tu trabajo se distribuya bajo la AGPL-3.0-or-later de este proyecto.

## Catálogo

Las referencias de ocultación y detección de root (guías, módulos, frameworks, detectores) están en un catálogo dedicado: [CATALOG.md](CATALOG.md).

## Agradecimientos

Agradecimiento especial a **[frknkrc44](https://github.com/frknkrc44)**, desarrollador de **[HMA-OSS](https://github.com/frknkrc44/HMA-OSS)**, por el cariño dedicado. HMA-OSS es donde se aplican varias de las correcciones que esta app sugiere (ocultar apps objetivo y definir presets de spoof), y cada mención a él dentro de la app enlaza de vuelta a su fuente.

Sus enlaces, canales y cómo apoyarlo: [HMA-OSS.md](HMA-OSS.md).

## Documentación

- **[Wiki](https://github.com/VD171/VD-Infos/wiki)**: toda la documentación, navegable en línea en 22 idiomas.
- **[Guía de usuario](https://github.com/VD171/VD-Infos/wiki/USER-GUIDE)**: instalar, ejecutar un escaneo, leer el resultado y compartir un informe.
- **[Para agentes de IA](https://github.com/VD171/VD-Infos/wiki/AI-AGENTS)** y **[Formato de exportación](https://github.com/VD171/VD-Infos/wiki/EXPORT-FORMAT)**: el informe legible por máquina y su esquema.
- **[Arquitectura](https://github.com/VD171/VD-Infos/wiki/ARCHITECTURE)** y **[Compilación](https://github.com/VD171/VD-Infos/wiki/BUILDING)**: cómo funciona y cómo compilarlo.
- **[Privacidad](https://github.com/VD171/VD-Infos/wiki/PRIVACY)**, **[Seguridad](https://github.com/VD171/VD-Infos/wiki/SECURITY)** y **[Código de conducta](https://github.com/VD171/VD-Infos/wiki/CODE_OF_CONDUCT)**: la declaración de privacidad y los documentos de gobernanza.
- **[Catálogo](CATALOG.md)**: referencias de ocultación de root y detección (guías, módulos, frameworks y detectores).
- **[Registro de cambios](CHANGELOG.md)**: qué cambió en cada versión.
- **[HMA-OSS](https://github.com/VD171/VD-Infos/wiki/HMA-OSS)**: el módulo para ocultar apps sobre el que se construyen las correcciones de la app (sus enlaces, canales y cómo apoyarlo).
- **[Contribuir](https://github.com/VD171/VD-Infos/wiki/CONTRIBUTING)**: cómo añadir objetivos de detección (en su mayoría listas de texto plano, sin necesidad de Kotlin).

<!-- /vd-docs -->

## Ver también

- **[COPG-VD](https://github.com/VD171/COPG-VD)**: falsificación global de la huella del dispositivo, en todo el dispositivo con alcance por app y una WebUI.
- **[VDBackup](https://github.com/VD171/VD-Backup)**: copia de seguridad y restauración completa de apps y datos con root, controlada por completo desde una WebUI.
- **[VDdropbear](https://github.com/VD171/VD-dropbear)**: un demonio SSH con root independiente (Dropbear).
- **[VDGoogle](https://github.com/VD171/VD-Google)**: tus servicios de Google (RCS, Wallet, atestaciones de Play Integrity), leídos en tu dispositivo mediante root.
- **[VDInstaller](https://github.com/VD171/VD-Installer)**: un instalador de carga lateral con root sin fricciones para APKs únicos, por lotes y divididos, con un interruptor del verificador de Play Protect y falsificación del origen de instalación.
- **[VDLiveUpdate](https://github.com/VD171/VDLiveUpdate)**: un motor de autoactualización incremental y sin flasheo, integrado en los módulos de KernelSU, APatch y Magisk.
- **[VDModules](https://github.com/VD171/VD-Modules)**: el hogar y catálogo del ecosistema Android de VD171.
- **[@VictorGabriel7Dev/build.prop](https://github.com/VictorGabriel7Dev/build.prop)**: un conjunto de datos de huellas `build.prop` de Pixel (fork de [@T3SL4](https://github.com/0x11DFE)).
- **[@VictorGabriel7Dev/mtproto-store](https://github.com/VictorGabriel7Dev/mtproto-store)**: usa Telegram como almacén de objetos desde una pequeña CLI de Go.

## Contactos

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

## Licencia

**GNU AGPL-3.0-or-later**: ver [LICENSE](LICENSE). Copyleft, incluida la cláusula de red: cualquiera que ejecute una versión modificada (incluso como servicio) debe ofrecer su código fuente. Elegida deliberadamente para una herramienta de investigación/anti-detección, para mantener los forks abiertos.

## Marcas comerciales

VD Infos es una herramienta independiente y no oficial de investigación y diagnóstico. No está afiliada, avalada ni patrocinada por ninguno de los proveedores cuyo software, servicios o marcas lee, detecta o nombra (incluidos Google LLC y el Android Open Source Project). "Android", "Google", "Google Play", "Play Integrity", "Widevine" y todos los demás nombres de producto, logotipos y marcas comerciales son propiedad de sus respectivos dueños. VD Infos solo lee lo que ya está en tu dispositivo y no envía nada a ningún sitio.

## Etiquetas

`android` `privacy` `security` `root-detection` `hook-detection` `spoof-detection` `anti-detection` `tamper-detection` `device-fingerprint` `magisk` `kernelsu` `lsposed` `play-integrity` `attestation` `tee` `keystore` `scanner` `diagnostics` `reverse-engineering` `kotlin`

---

📣 **Únete al canal para las actualizaciones:** @Priv8_VD https://t.me/Priv8_VD
