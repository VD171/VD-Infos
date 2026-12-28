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
import org.junit.Assert.assertTrue
import org.junit.Test
import ru.vd171.vdinfos.core.model.Sentinels

class HeapReadingTest {

    private val read = "native=2048K java=1024K"
    private val tested = "$read candidates=12000 untested=0"
    private val cutShort = "$read candidates=12000 untested=3808"
    private val blind = "native=0K java=32768K"

    @Test
    fun cleanRequiresTheNativeHeapToBeRead() {
        assertEquals("clean", HeapReading.hiddenVerdict(NativeBridge.HiddenRegionXref(0, 0, "-", tested)))
        assertEquals(Sentinels.RESTRICTED, HeapReading.hiddenVerdict(NativeBridge.HiddenRegionXref(0, 0, "-", "$blind candidates=0 untested=0")))
        assertEquals("clean", HeapReading.hookVerdict(NativeBridge.HeapHookXref(0, 1, "-", read)))
        assertEquals(Sentinels.RESTRICTED, HeapReading.hookVerdict(NativeBridge.HeapHookXref(0, 1, "-", blind)))
        assertEquals("clean", HeapReading.hookVerdict(NativeBridge.HeapHookXref(0, 0, "-", "not needed")))
    }

    @Test
    fun aFindingIsReportedEvenOnAPartialRead() {
        assertTrue(HeapReading.hiddenVerdict(NativeBridge.HiddenRegionXref(9, 2, "0x7000", blind)).startsWith("HIDDEN_REGION x9"))
        assertTrue(HeapReading.hookVerdict(NativeBridge.HeapHookXref(3, 1, "0x7000(nameless)", blind)).startsWith("HEAP_HOOK_XREF x3"))
    }

    @Test
    fun aSinglePersistentPointerIsEnough() {
        assertTrue(HeapReading.hiddenVerdict(NativeBridge.HiddenRegionXref(1, 1, "0x7000", read)).startsWith("HIDDEN_REGION x1"))
    }

    @Test
    fun hiddenPagesAreCleanOnlyWhenEveryCandidateWasTested() {
        assertEquals(Sentinels.RESTRICTED, HeapReading.hiddenVerdict(NativeBridge.HiddenRegionXref(0, 0, "-", cutShort)))
        assertEquals(Sentinels.RESTRICTED, HeapReading.hiddenVerdict(NativeBridge.HiddenRegionXref(0, 0, "-", read)))
        assertTrue(HeapReading.hiddenVerdict(NativeBridge.HiddenRegionXref(2, 1, "0x7000", cutShort)).startsWith("HIDDEN_REGION x2"))
    }

    @Test
    fun aFailedReadIsInconclusive() {
        assertEquals(Sentinels.RESTRICTED, HeapReading.hiddenVerdict(null))
        assertEquals(Sentinels.RESTRICTED, HeapReading.hookVerdict(null))
    }

    @Test
    fun aFreshValueIsMeasuredOncePerLifetime() {
        var count = 0
        val value = Fresh(lifetimeMs = 100) { ++count }
        assertEquals(listOf(1, 1, 2), listOf(value.get(1000), value.get(1099), value.get(1100)))
    }
}
