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
  <b>Debugger de métodos do aparelho.</b><br>
  Leia cada valor do aparelho por todos os métodos capazes de lê-lo e alinhe-os lado a lado para comparar.
</p>

<p align="center">
  <a href="https://github.com/VD171/VD-Infos/releases">Releases</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki">Wiki</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/USER-GUIDE">Guia do usuário</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/AI-AGENTS">Agentes de IA</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/EXPORT-FORMAT">Formato de exportação</a> ·
  <a href="https://github.com/VD171/VD-Infos/wiki/ARCHITECTURE">Arquitetura</a> ·
  <a href="CATALOG.pt.md">Catálogo</a> ·
  <a href="CHANGELOG.md">Changelog</a> ·
  <a href="https://xdaforums.com/t/VD-Infos.4097379/">XDA thread</a>
</p>

> **Languages:** [English](README.md) · [العربية](README.ar.md) · [Čeština](README.cs.md) · [Deutsch](README.de.md) · [Español](README.es.md) · [فارسی](README.fa.md) · [Français](README.fr.md) · [हिन्दी](README.hi.md) · [Bahasa Indonesia](README.id.md) · [Italiano](README.it.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Nederlands](README.nl.md) · [Polski](README.pl.md) · Português · [Русский](README.ru.md) · [Svenska](README.sv.md) · [ไทย](README.th.md) · [Türkçe](README.tr.md) · [Українська](README.uk.md) · [Tiếng Việt](README.vi.md) · [中文](README.zh.md)

<p align="center">
  <img src="images/vdinfos-01.png" height="420"/>
  <img src="images/vdinfos-02.png" height="420"/>
  <img src="images/vdinfos-03.png" height="420"/>
</p>

---

O Android é um sistema operacional poderoso e versátil, o que ninguém te conta é
que todos os seus detalhes pessoais e informações confidenciais ficam disponíveis
para cada aplicativo que você instala, e se proteger contra esse tipo de invasão de
privacidade é uma obrigação. O VD Infos te mostra um exemplo do que pode ser
capturado do seu aparelho, e faz isso como um *debugger de métodos*: para cada
informação, lê o valor por **todos os métodos capazes de lê-la**: APIs de framework,
interfaces nativas, comandos de shell, managers do sistema, content providers,
arquivos, syscalls e attestation de chave por hardware (TEE), e alinha tudo pra
você comparar. Quando uma leitura discorda das outras, é porque algo no meio está
reescrevendo aquela superfície: um framework de hook, um spoofer, um shim de
resolver. **NENHUMA INFORMAÇÃO É ARMAZENADA, ENVIADA OU
TRANSMITIDA A QUALQUER ARQUIVO¹ OU SERVIDOR**: tudo roda no aparelho, os valores de
identidade ficam mascarados até você revelar, e um relatório só sai do aparelho
quando você compartilha ou salva explicitamente, se quiser, bloqueie o acesso à
internet com um firewall ou simplesmente desligue a internet.

> **¹ Exceção:** cada varredura guarda o relatório completo no armazenamento privado do app (`files/last_snapshot.json`). Só o próprio app ou o root conseguem lê-lo, a varredura seguinte o sobrescreve e ele nunca sai do aparelho. Ele existe para que agentes de IA leiam o resultado completo, veja **Para agentes de IA: o relatório completo em JSON**.

## O que inspeciona

Cada item é lido por todos os métodos que conseguem lê-lo (SDK Java / nativo /
shell), comparados lado a lado:

* **~530 propriedades do sistema** lidas por várias vias independentes: a API Java,
  a interface nativa de propriedades e o comando de shell `getprop` alcançado de
  formas diferentes, depois alinhadas e comparadas. Como essas vias não passam
  todas pela mesma camada, um valor reescrito em uma mas não em outra aparece como
  divergência.
* **Identidade do device**: modelo, fabricante, marca, device, product, board,
  hardware, fingerprint, bootloader, build id/tags/type, cada campo `Build.*`
  contra todas as variantes `ro.product.*` (system/vendor/odm), nativo e shell.
* **Identificadores**: serial (vários getters), Android ID (settings e provider),
  GSF ID, advertising ID, IMEI/primary IMEI/MEID/IMSI/ICCID, user serial.
* **Telefonia**: a superfície do TelephonyManager (operadora, SIM, rede, roaming...),
  SubscriptionManager (multi-SIM), cell info.
* **Rede**: **MAC** por interface (`NetworkInterface` vs `/sys/class/net` vs shell),
  Wi-Fi (SSID/BSSID/IP/MAC), Bluetooth, DNS.
* **Kernel / processo / sistema**: `uname`, boot id, uptime, UID/PID, SELinux,
  fuso, locale, ambiente, serviços/processos em execução.
* **Hardware / mídia**: CPU, memória, sensores, tela, câmeras, system features,
  GPU, ID DRM Widevine.
* **Pacotes / contas / WebView**: lista e contagem de pacotes instalados, digests
  de assinatura por app, assinatura deste app, auto-inspeção do próprio pacote, enumerações de resolução de intent, contas, contagem de call log, user agent.
* **Conformidade do sandbox**: superfícies de identidade de baixo nível e de kernel,
  mais um conjunto de serviços do `dumpsys`, que um app corretamente isolado no
  sandbox não deveria conseguir alcançar. Para elas o app verifica se o acesso é
  recusado corretamente, uma superfície alcançável quando não deveria ser é
  sinalizada para revisão.
* **Identificadores de anúncio**: o GAID pelo serviço do Play, mais a família de
  chaves (AAID, OAID/VAID e `pps_*`) varrida nos três settings stores.
* **Detectores de root / hook / emulador**: artefatos e sinais deixados por
  gerenciadores de root, frameworks de hook e emuladores comuns (Magisk, KernelSU,
  APatch, Xposed/LSPosed, Riru e afins), mais o verified boot state.

## Download e suporte

Cada release publica dois APKs: **SDK_35** mira o sandbox moderno e estrito, e é o recomendado, **SDK_27** mira um nível de API mais antigo, útil para comparação. Ambos instalam no Android 8.0 ou superior.

* Release (APK): https://github.com/VD171/VD-Infos/releases
* https://github.com/VD171/VD-Infos
* https://xdaforums.com/t/VD-Infos.4097379/
* https://t.me/RootDetected
* https://t.me/BlankAssistance

## Agentes de IA

Feito para agentes de IA e ferramentas de LLM que trabalham no aparelho por um shell (assistentes de programação, scripts de análise). Em vez de ler prints da tela, o agente lê o resultado inteiro com um comando:

```sh
su -c cat /data/data/ru.vd171.vdinfos/files/last_snapshot.json
```

* **O que contém:** cada sonda com o veredito e o valor de todas as lentes, no mesmo JSON do botão de exportar. A tela mostra só a primeira leitura de um item recolhido, o arquivo tem todas.
* **Quando atualiza:** ao fim de cada varredura, então rode uma varredura antes, o arquivo sempre traz a mais recente.
* **Requisito:** root, porque o arquivo fica no armazenamento privado do app.

## Arquitetura

```
core/model      domínio imutável: Lens, Category, Verdict, ProbeSpec, ProbeResult
probe/          NativeBridge (JNI), SystemProps (reflexão), PropCatalog (dado)
                SemanticProbes, IntegrityProbes, ProbeRegistry
engine/         ProbeEngine: fan-out em coroutines, streaming via Flow
data/           SnapshotStore (persistência + diff), Exporter (export JSON/texto)
ui/             Jetpack Compose, Material 3, cor dinâmica, progresso ao vivo
cpp/            native_probes.cpp: a lente nativa, sem dependências
```

* **Paralelismo**: As sondas em fan-out no dispatcher default com concorrência
  limitada, os resultados entram no UI conforme chegam.
* **Nada em background**: sem serviços nem varreduras agendadas, o app roda só
  enquanto está aberto e se fecha sozinho quando fica ocioso.
* **Camada nativa**: um `.so` pequeno e sem dependências, ligado por nome via
  `RegisterNatives`, deliberadamente minúsculo e simples.

## Contribuindo

A maioria das contribuições não exige Kotlin: as listas são texto puro em `VDInfos/app/src/main/assets/data/`. Adicione ou remova uma linha e abra um pull request.

* `*_apps.txt`: um nome de pacote por linha
* `props.txt`: o catálogo de propriedades do sistema, `CATEGORIA<tab>chave`
* `spoof_keys.txt`: a matriz de spoof de settings, `chave:TIPO`
* `known_certs.txt`: o catálogo de certificados de assinatura, `SHA-256<tab>dono` (hash completo, tirado de um APK real com `apksigner verify --print-certs`)
* outros arquivos `.txt`: também uma entrada por linha (fragmentos de nome de módulo de kernel, nomes em `/data/local/tmp`)

Um `#` inicia um comentário, linhas vazias são ignoradas. Alguns arquivos trazem alguns campos separados por espaço ou tab por linha, ou marcadores opcionais (`S` e `@field` no `props.txt`), mantenha o formato das linhas que já estão no arquivo. Contribuições de código também são bem-vindas. Ao contribuir, você concorda que seu trabalho segue a AGPL-3.0-or-later deste projeto.

## Catálogo

As referências de ocultação e detecção de root (guias, módulos, frameworks,
detectores) ficam num catálogo dedicado: [CATALOG.pt.md](CATALOG.pt.md).

## Agradecimentos

Agradecimento especial ao **[frknkrc44](https://github.com/frknkrc44)**, desenvolvedor
do **[HMA-OSS](https://github.com/frknkrc44/HMA-OSS)**, pelo carinho dedicado a ele.
O HMA-OSS é onde várias das correções que este app sugere
são aplicadas (esconder apps-alvo e definir presets de spoof), e toda menção a ele
dentro do app leva de volta à sua fonte.

Seus links, canais e como apoiá-lo: [HMA-OSS.md](HMA-OSS.md).

## Documentação

- **[Wiki](https://github.com/VD171/VD-Infos/wiki)**: toda a documentação, navegável online em 22 idiomas.
- **[Guia do usuário](https://github.com/VD171/VD-Infos/wiki/USER-GUIDE)**: instalar, rodar uma varredura, ler o resultado e compartilhar um relatório.
- **[Para agentes de IA](https://github.com/VD171/VD-Infos/wiki/AI-AGENTS)** e **[Formato de exportação](https://github.com/VD171/VD-Infos/wiki/EXPORT-FORMAT)**: o relatório legível por máquina e seu esquema.
- **[Arquitetura](https://github.com/VD171/VD-Infos/wiki/ARCHITECTURE)** e **[Compilação](https://github.com/VD171/VD-Infos/wiki/BUILDING)**: como funciona e como compilá-lo.
- **[Privacidade](https://github.com/VD171/VD-Infos/wiki/PRIVACY)**, **[Segurança](https://github.com/VD171/VD-Infos/wiki/SECURITY)** e **[Código de Conduta](https://github.com/VD171/VD-Infos/wiki/CODE_OF_CONDUCT)**: a declaração de privacidade e os documentos de governança.
- **[Catálogo](CATALOG.pt.md)**: referências de ocultação de root e detecção (guias, módulos, frameworks e detectores).
- **[Changelog](CHANGELOG.md)**: o que mudou em cada versão.
- **[HMA-OSS](https://github.com/VD171/VD-Infos/wiki/HMA-OSS)**: o módulo de ocultar apps em que se baseiam as correções do app (seus links, canais e como apoiá-lo).
- **[Contribuir](https://github.com/VD171/VD-Infos/wiki/CONTRIBUTING)**: como adicionar alvos de detecção (em geral listas de texto puro, sem precisar de Kotlin).

<!-- /vd-docs -->

## Veja também

- **[COPG-VD](https://github.com/VD171/COPG-VD)**: spoofing do fingerprint global do dispositivo / Play Integrity, no dispositivo inteiro com escopo por app e uma WebUI.
- **[VDBackup](https://github.com/VD171/VD-Backup)**: backup e restauração completos de apps e dados como root, conduzidos inteiramente por uma WebUI.
- **[VD-dropbear](https://github.com/VD171/VD-dropbear)**: um daemon SSH independente com root (Dropbear).
- **[VDGoogle](https://github.com/VD171/VD-Google)**: seus serviços Google (RCS, Wallet, atestações do Play Integrity), lidos no seu dispositivo sem internet.
- **[VDInstaller](https://github.com/VD171/VD-Installer)**: um instalador sideload com root e sem atrito para APKs únicos, em lote e divididos, com um interruptor para o verificador do Play Protect e falsificação da origem de instalação.
- **[VDLiveUpdate](https://github.com/VD171/VDLiveUpdate)**: um motor de autoatualização incremental e sem flash, embarcado em módulos KernelSU/APatch/Magisk.
- **[VD-Modules](https://github.com/VD171/VD-Modules)**: o lar e catálogo do ecossistema Android do VD171.
- **[@VictorGabriel7Dev/build.prop](https://github.com/VictorGabriel7Dev/build.prop)**: um conjunto de dados de fingerprints `build.prop` de Pixel (fork de [@T3SL4](https://github.com/0x11DFE)).
- **[@VictorGabriel7Dev/mtproto-store](https://github.com/VictorGabriel7Dev/mtproto-store)**: use o Telegram como um object store a partir de uma pequena CLI em Go.

## Contatos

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

## Licença

**GNU AGPL-3.0-or-later**: veja [LICENSE](LICENSE). Copyleft, incluindo a cláusula
de rede: quem rodar uma versão modificada (mesmo como serviço) tem que oferecer a
fonte. Escolhida de propósito pra uma ferramenta de pesquisa/anti-detecção, pra
manter forks abertos.

## Marcas registradas

O VD Infos é uma ferramenta independente e não oficial de pesquisa e diagnóstico. Não é afiliado, endossado nem patrocinado por nenhum dos fornecedores cujo software, serviços ou marcas ele lê, detecta ou nomeia (incluindo a Google LLC e o Android Open Source Project). "Android", "Google", "Google Play", "Play Integrity", "Widevine" e todos os demais nomes de produtos, logotipos e marcas registradas são propriedade de seus respectivos donos. O VD Infos apenas lê o que já está no seu aparelho e não envia nada a lugar nenhum.

## Tags

`android` `privacy` `security` `root-detection` `hook-detection` `spoof-detection` `anti-detection` `tamper-detection` `device-fingerprint` `magisk` `kernelsu` `lsposed` `play-integrity` `attestation` `tee` `keystore` `scanner` `diagnostics` `reverse-engineering` `kotlin`

---

📣 **Entre no canal para receber atualizações:** @Priv8_VD https://t.me/Priv8_VD
