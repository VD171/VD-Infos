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

class AnonHoleReadingTest {

    private fun holes(stable: Int, nearStorage: Int, window: Int = 27) =
        NativeBridge.AnonHoles(stable, "61", 1, 21, window, stable, nearStorage)

    @Test
    fun aHoleAwayFromTheStorageMountCounts() {
        assertEquals("2", AnonHoleReading.verdict(holes(2, 0), 35))
        assertEquals("5", AnonHoleReading.verdict(holes(5, 3), 35))
    }

    @Test
    fun holesNextToTheStorageMountAreInconclusiveWhereAppDataIsIsolated() {
        assertEquals(Sentinels.RESTRICTED, AnonHoleReading.verdict(holes(3, 3), 30))
        assertEquals("3", AnonHoleReading.verdict(holes(3, 3), 29))
    }

    @Test
    fun cleanRequiresARangeToLookAt() {
        assertEquals("0", AnonHoleReading.verdict(holes(0, 0), 35))
        assertEquals(Sentinels.RESTRICTED, AnonHoleReading.verdict(holes(0, 0, window = 0), 35))
        assertEquals(Sentinels.RESTRICTED, AnonHoleReading.verdict(null, 35))
    }
}
