/*
 * ======================================================================
 *  VD INFOS  ::  method debugger
 *  Read every device info by every method, then compare.
 *
 *  Copyright (C) 2026  VD171
 *  SPDX-License-Identifier: AGPL-3.0-or-later
 *
 *  Free software under the GNU AGPL v3 or later. NETWORK COPYLEFT: run a
 *  modified version, even as a service, and you MUST offer its source.
 *
 *  Site           : https://vd171.ru
 *  Site           : https://vd.priv8.ru
 *  Source         : https://github.com/VD171/VD-Infos
 *  GitHub         : @VD171 https://github.com/VD171
 *  XDA-Developers : @VD171 https://xdaforums.com/m/vd171.4699873/
 *  XDA thread     : https://xdaforums.com/t/VD-Infos.4097379/
 *  Telegram       : @VD_Priv8 https://t.me/VD_Priv8
 *  Channel        : @Priv8_VD https://t.me/Priv8_VD
 *  Discord        : @VD.Priv8 https://discord.com/users/1296831918989639721
 *  E-mail         : vd.priv8@pm.me
 * ======================================================================
 */
package ru.vd171.vdinfos.probe

import org.junit.Assert.assertEquals
import org.junit.Test
import ru.vd171.vdinfos.core.model.Sentinels

class PlayProtectReadingTest {

    @Test
    fun onlyTheProtectedStateIsOn() {
        assertEquals("on", PlayProtectReading.state("package_verifier_user_consent", "1"))
        assertEquals("package_verifier_user_consent=-1", PlayProtectReading.state("package_verifier_user_consent", "-1"))
        assertEquals("upload_apk_enable=0", PlayProtectReading.state("upload_apk_enable", "0"))
        assertEquals("package_verifier_enable=0", PlayProtectReading.state("package_verifier_enable", "0", absent = "on"))
    }

    @Test
    fun anAbsentSettingAccusesNothing() {
        assertEquals("on", PlayProtectReading.state("package_verifier_enable", null, absent = "on"))
        assertEquals(Sentinels.RESTRICTED, PlayProtectReading.state("upload_apk_enable", null))
        assertEquals(Sentinels.RESTRICTED, PlayProtectReading.state("upload_apk_enable", Sentinels.RESTRICTED))
    }
}
