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

class BootKeyReadingTest {

    private val table = File("src/main/assets/data/boot_keys.txt").readLines()
        .filter { it.isNotBlank() && !it.startsWith("#") }.map { BootKeyReading.parse(it)!! }
    private fun key(device: String) = table.first { it.device == device }.key

    @Test
    fun everyKeyIsWholeAndBelongsToOneDevice() {
        table.forEach { assertEquals(it.key, BootKeyReading.normalize(it.key)) }
        assertEquals(table.size, table.map { it.key }.toSet().size)
    }

    @Test
    fun thePixelIndexHoldsTheSameKeys() {
        val index = File("src/main/assets/data/pixel_index.json").readText()
        val published = Regex("\"vbmeta_public_key_digest\"\\s*:\\s*\"([0-9a-f]{64})\"").findAll(index).map { it.groupValues[1] }.toSet()
        assertEquals(published, table.filter { it.brand == "google" }.map { it.key }.toSet())
    }

    @Test
    fun theKeyOfTheClaimedDeviceIsOfficial() {
        table.forEach { assertEquals("official", BootKeyReading.verdict(it.key.uppercase(), it.brand, it.device, table)) }
    }

    @Test
    fun anotherKeyIsReported() {
        assertTrue(BootKeyReading.verdict("ab".repeat(32), "google", "tokay", table).startsWith("NOT THE KEY OF tokay"))
        assertEquals("KEY OF tokay, not of unlisted", BootKeyReading.verdict(key("tokay"), "acme", "unlisted", table))
    }

    @Test
    fun oldAttestationFormatsAreNotCompared() {
        assertEquals(null, BootKeyReading.comparable(key("tokay"), 1))
        assertEquals(null, BootKeyReading.comparable(key("tokay"), null))
        assertEquals(key("tokay"), BootKeyReading.comparable(key("tokay"), 3))
    }

    @Test
    fun anUnknownPairIsInconclusive() {
        assertEquals(Sentinels.RESTRICTED, BootKeyReading.verdict("ab".repeat(32), "acme", "unlisted", table))
        assertEquals(Sentinels.RESTRICTED, BootKeyReading.verdict("00".repeat(32), "google", "tokay", table))
        assertEquals(Sentinels.RESTRICTED, BootKeyReading.verdict(null, "google", "tokay", table))
    }

    @Test
    fun thePropertyFollowsTheAndroidVersion() {
        assertEquals("expected", BootKeyReading.propertyVerdict("", 35, true))
        assertEquals("expected", BootKeyReading.propertyVerdict(key("tokay"), 36, true))
        assertTrue(BootKeyReading.propertyVerdict(key("tokay"), 35, true).startsWith("TOO NEW"))
        assertTrue(BootKeyReading.propertyVerdict(key("tokay"), 34, false).startsWith("TOO NEW"))
        assertEquals("expected", BootKeyReading.propertyVerdict(key("tokay"), 35, false))
        assertTrue(BootKeyReading.propertyVerdict("", 37, true).startsWith("MISSING"))
        assertEquals("expected", BootKeyReading.propertyVerdict("", 37, false))
    }
}
