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
import org.junit.Assert.assertNull
import org.junit.Test
import ru.vd171.vdinfos.core.model.Sentinels

class UidReadingTest {

    private val present = UidReading.parseCgroup("10100+ 10200 10300+")!!

    @Test
    fun cgroupEntriesKeepWhetherAProcessRuns() {
        assertEquals(mapOf(10100 to true, 10200 to false, 10300 to true), present)
        assertEquals(emptyMap<Int, Boolean>(), UidReading.parseCgroup(""))
        assertNull(UidReading.parseCgroup("na"))
    }

    @Test
    fun aRunningUidWithoutAPackageIsHidden() {
        assertEquals("HIDDEN(1 of 3)", UidReading.cgroupVerdict(present, listOf(10100, 10200), true))
        assertEquals("HIDDEN(2 of 40)", UidReading.runningVerdict(40, listOf(10100, 10300), true))
    }

    @Test
    fun anIdleUidWithoutAPackageIsInconclusive() {
        assertEquals(Sentinels.RESTRICTED, UidReading.cgroupVerdict(present, listOf(10200), true))
    }

    @Test
    fun withoutFullPackageVisibilityNothingIsAccused() {
        assertEquals(Sentinels.RESTRICTED, UidReading.cgroupVerdict(present, listOf(10100), false))
        assertEquals(Sentinels.RESTRICTED, UidReading.runningVerdict(40, listOf(10100), false))
    }

    @Test
    fun everyUidWithAPackageIsClean() {
        assertEquals("clean", UidReading.cgroupVerdict(present, emptyList(), true))
        assertEquals("clean", UidReading.runningVerdict(40, emptyList(), true))
    }
}
