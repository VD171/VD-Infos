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
import java.io.File

class EraReadingTest {

    private fun asset(name: String) = File("src/main/assets/data/$name").readLines().filter { it.isNotBlank() && !it.startsWith("#") }

    private val all = asset("version_eras.txt").map { EraReading.parse(it)!! }
    private fun kind(k: String) = all.filter { it.kind == k }
    private fun from(k: String, sdk: Int) = kind(k).filter { it.since <= sdk && (it.until == 0 || it.until >= sdk) }.map { it.name }.toSet()

    @Test
    fun everyVersionAgreesWithItsOwnContents() {
        for (sdk in listOf(33, 34, 35, 36, 37)) {
            for (k in listOf("prop", "module", "feature")) assertEquals("$k $sdk", "coherent", EraReading.verdict(sdk, kind(k), from(k, sdk)))
            assertEquals("coherent", EraReading.levelVerdict(sdk, kind("class"), from("class", sdk)))
        }
    }

    @Test
    fun aVersionRaisedOrLoweredDiverges() {
        for (k in listOf("prop", "module")) {
            assertTrue(EraReading.verdict(34, kind(k), from(k, 36)).startsWith("DIVERGE"))
            assertTrue(EraReading.verdict(36, kind("prop"), from("prop", 34)).startsWith("DIVERGE"))
        }
        assertEquals("DIVERGE: reports 37, the framework is 36", EraReading.levelVerdict(37, kind("class"), from("class", 36)))
        assertEquals("DIVERGE: reports 34, the framework is 36", EraReading.levelVerdict(34, kind("class"), from("class", 36)))
    }

    @Test
    fun aFewClassesFromTheNextVersionDoNotMoveTheLevel() {
        val next = kind("class").filter { it.since == 37 }.take(3).map { it.name }
        assertEquals("coherent", EraReading.levelVerdict(36, kind("class"), from("class", 36) + next))
    }

    @Test
    fun anOldVersionWithNothingFromLaterIsCoherent() {
        assertEquals("coherent", EraReading.verdict(30, kind("prop"), emptySet(), readable = true))
        assertTrue(EraReading.verdict(36, kind("prop"), emptySet(), readable = true).startsWith("DIVERGE"))
    }

    @Test
    fun anItemThatArrivesInAQuarterlyReleaseIsAcceptedButNotRequired() {
        val item = listOf(EraReading.Item("prop", "x", 34, 0, 35))
        assertEquals("coherent", EraReading.verdict(34, item, setOf("x")))
        assertEquals("coherent", EraReading.verdict(34, item, emptySet(), readable = true))
        assertTrue(EraReading.verdict(35, item, emptySet(), readable = true).startsWith("DIVERGE"))
    }

    @Test
    fun nothingReadIsInconclusive() {
        assertEquals(Sentinels.RESTRICTED, EraReading.verdict(36, kind("prop"), emptySet()))
        assertEquals(Sentinels.RESTRICTED, EraReading.levelVerdict(36, kind("class"), emptySet()))
    }
}
