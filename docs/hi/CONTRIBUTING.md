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

> **Languages:** [English](../../CONTRIBUTING.md) · [العربية](../ar/CONTRIBUTING.md) · [Čeština](../cs/CONTRIBUTING.md) · [Deutsch](../de/CONTRIBUTING.md) · [Español](../es/CONTRIBUTING.md) · [فارسی](../fa/CONTRIBUTING.md) · [Français](../fr/CONTRIBUTING.md) · हिन्दी · [Bahasa Indonesia](../id/CONTRIBUTING.md) · [Italiano](../it/CONTRIBUTING.md) · [日本語](../ja/CONTRIBUTING.md) · [한국어](../ko/CONTRIBUTING.md) · [Nederlands](../nl/CONTRIBUTING.md) · [Polski](../pl/CONTRIBUTING.md) · [Português](../pt/CONTRIBUTING.md) · [Русский](../ru/CONTRIBUTING.md) · [Svenska](../sv/CONTRIBUTING.md) · [ไทย](../th/CONTRIBUTING.md) · [Türkçe](../tr/CONTRIBUTING.md) · [Українська](../uk/CONTRIBUTING.md) · [Tiếng Việt](../vi/CONTRIBUTING.md) · [中文](../zh/CONTRIBUTING.md)

---

# योगदान

VD Infos में आपकी रुचि के लिए धन्यवाद। योगदान का स्वागत है: पहचान सूचियाँ, अनुवाद, बग रिपोर्ट,
दस्तावेज़ीकरण और कोड। अधिकांश योगदानों को किसी Kotlin की ज़रूरत नहीं है।

## सबसे आसान योगदान: सूचियाँ

ऐप जो खोजता है उसका अधिकांश हिस्सा `VDInfos/app/src/main/assets/data/` के अंतर्गत
**सादा-टेक्स्ट सूचियों** के रूप में रहता है, कोड के रूप में नहीं। किसी लक्ष्य को जोड़ना या हटाना
एक पंक्ति को संपादित करना और एक पुल रिक्वेस्ट खोलना है:

- `*_apps.txt`, प्रति पंक्ति एक पैकेज नाम।
- `props.txt`, सिस्टम-प्रॉपर्टी कैटलॉग, `CATEGORY<tab>key`।
- `spoof_keys.txt`, सेटिंग्स मैट्रिक्स, `key:TYPE`।
- `known_certs.txt`, साइनिंग-सर्टिफ़िकेट कैटलॉग, `SHA-256<tab>owner` (पूरा हैश, एक असली APK से
  `apksigner verify --print-certs` के साथ लिया गया)।
- अन्य `.txt` फ़ाइलें, प्रति पंक्ति एक प्रविष्टि (कर्नेल-मॉड्यूल नाम के टुकड़े, फ़ाइल नाम, और
  इसी तरह)।

एक `#` एक टिप्पणी शुरू करता है और खाली पंक्तियाँ अनदेखी की जाती हैं। कुछ फ़ाइलें प्रति पंक्ति कुछ
स्पेस- या टैब-पृथक फ़ील्ड पैक करती हैं, या वैकल्पिक मार्कर, फ़ाइल में पहले से मौजूद पंक्तियों का
आकार बनाए रखें।

## बुनियादी नियम

- **VD Infos सच पढ़ता है और कभी कुछ नकली नहीं बनाता।** यह ठीक-ठीक बताता है कि हर मेथड ने क्या
  लौटाया। किसी पठन को बेहतर दिखाने के लिए नरम न करें, और कुछ भी ऐसा न जोड़ें जो किसी मान को पढ़ने
  के बजाय बदल दे।
- **प्राइवेसी निरपेक्ष है।** सब कुछ डिवाइस पर चलता है। कभी कोई नेटवर्क कॉल न जोड़ें, या कुछ भी ऐसा
  जो किसी पठन को डिवाइस से बाहर भेजे।
- **एक्सपोर्ट मास्क किए रहते हैं।** पहचान-वाहक मान एक साझा रिपोर्ट में मास्क किए जाते हैं। इसे वैसा
  ही रखें।

## अनुवाद

अनुवाद एक मूल्यवान योगदान हैं। रीडमी प्रति भाषा अनुवादित होता है (`README.<lang>.md`), ऐप स्ट्रिंग्स
प्रति भाषा, और यह दस्तावेज़ीकरण `docs/<lang>/` के अंतर्गत। एक भाषा के भीतर शब्दावली को सुसंगत रखें,
मौजूदा स्वर से मेल खाएँ, और किसी तकनीकी शब्द का कभी मशीन-अनुवाद न करें जिसके बारे में आप अनिश्चित हों।

## बग की रिपोर्ट करना

अपने डिवाइस मॉडल, Android संस्करण के साथ एक इश्यू खोलें, और, यदि यह किसी पठन के बारे में है, तो एक
साझा **एक्सपोर्ट** (इसके पहचान-वाहक मान मास्क किए जाते हैं)। एक्सपोर्ट ठीक इसी के लिए बनाया गया है।

## कोड

- रिलीज़ बिल्ड करें, कभी डिबग नहीं। एक असली डिवाइस पर परीक्षण करें। देखें [बिल्डिंग](BUILDING.md)।
- कोड से टिप्पणियाँ बाहर रखें, नाम इरादा समझाते हैं। एकमात्र हेडर हर स्रोत फ़ाइल के शीर्ष पर लाइसेंस
  बैनर है।
- मौजूदा शैली से मेल खाएँ और परिवर्तनों को केंद्रित रखें।

## लाइसेंस

योगदान देकर आप सहमत होते हैं कि आपका योगदान परियोजना के **GNU AGPL-3.0-or-later** के तहत
लाइसेंस प्राप्त है।

<!-- doc-footer -->

---

> _यह दस्तावेज़ Claude (Anthropic) से तैयार किया गया है और इसे VD171 द्वारा अनुरक्षित किया जाता है। सुधार और संशोधन का स्वागत है, देखें [CONTRIBUTING.md](CONTRIBUTING.md)।_
