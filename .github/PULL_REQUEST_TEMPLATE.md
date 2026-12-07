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

## What

Describe what this PR changes and why.

## Checklist

- [ ] The AGPL banner header is present on every new/changed source file.
- [ ] Code and comments are in English; no em/en-dashes; zero body comments (identifiers explain the code).
- [ ] No internal module, infra, or codename is referenced in public code or comments.
- [ ] If a UI label changed, every `values-*/strings.xml` and `README.*.md` was updated in step.
- [ ] If a probe changed, detection was not weakened; an unreadable source returns a non-voting token, never a false MISMATCH.
- [ ] Both flavors build (`./gradlew assembleRelease`) and `lintModernRelease` is clean.
- [ ] Tested on a rooted device (note which device/ROM/root).

## Notes

Anything reviewers should know.
