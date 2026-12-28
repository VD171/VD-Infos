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
import ru.vd171.vdinfos.core.model.Lens
import ru.vd171.vdinfos.core.model.LensValue
import ru.vd171.vdinfos.core.model.ProbeResult
import ru.vd171.vdinfos.core.model.Sentinels
import ru.vd171.vdinfos.core.model.Verdict

class TracerReadingTest {

    private fun verdict(code: Int?, tracer: String?) = ProbeResult.verdictOf(
        listOf(
            LensValue(Lens.JAVA, "expected", TracerReading.expected(code)),
            LensValue(Lens.JAVA, "actual", TracerReading.actual(code, tracer)),
        ),
    )

    @Test
    fun aTracerThatStaysIsReportedWhateverItsName() {
        assertEquals(Verdict.MISMATCH, verdict(1, "frida-helper"))
        assertEquals(Verdict.MISMATCH, verdict(1, "crash_dump64"))
        assertEquals(Verdict.MISMATCH, verdict(1, null))
    }

    @Test
    fun aTracerThatLeavesIsNotReported() {
        assertEquals(Verdict.INFO, verdict(4, "crash_dump64"))
        assertEquals("crash_dump64, detached on its own", TracerReading.detail(4, "crash_dump64"))
    }

    @Test
    fun aRefusedOrUnavailableAttachIsInconclusive() {
        for (code in listOf(null, -1, 2, 3)) assertEquals(Verdict.INFO, verdict(code, null))
        assertEquals(Verdict.MATCH, verdict(0, null))
    }

    private fun settledOver(vararg reads: String?): String? {
        val left = ArrayDeque(reads.toList())
        return TracerReading.settled({}) { if (left.size > 1) left.removeFirst() else left.first() }
    }

    @Test
    fun aTracerPidCountsOnlyWhenTheTracerStays() {
        assertEquals("20538", settledOver("20538"))
        assertEquals("0", settledOver("0"))
        assertEquals(null, settledOver(null))
        assertEquals(Sentinels.RESTRICTED, settledOver("20538", "20538", "0"))
        assertEquals("20538", TracerReading.left)
    }
}
