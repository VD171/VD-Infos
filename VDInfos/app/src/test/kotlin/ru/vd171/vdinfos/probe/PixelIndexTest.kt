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

import java.io.File
import org.junit.Assert.assertEquals
import org.junit.Assert.assertNotEquals
import org.junit.Assert.assertNull
import org.junit.Assert.assertTrue
import org.junit.Assume.assumeTrue
import org.junit.Test

class PixelIndexTest {

    private val index = PixelIndex.parse(File("src/main/assets/data/pixel_index.json").readText())!!

    private fun publishedBuild(fingerprint: String): Pair<String?, String>? =
        AttestProbes.claimedBuild(fingerprint)?.let { index.published(it.device, it.incremental, "build") to it.buildId }

    @Test
    fun everyIndexedBuildIsFoundByItsOwnFingerprint() {
        var checked = 0
        for (device in index.deviceNames) for (build in index.builds(device)) {
            val id = PixelIndex.text(build, "build") ?: continue
            val incremental = PixelIndex.text(build, "incremental") ?: continue
            val (published, claimed) = publishedBuild("google/$device/$device:17/$id/$incremental:user/release-keys")!!
            assertEquals("$device $incremental", published, claimed)
            checked++
        }
        assertTrue("checked $checked", checked > 100)
    }

    @Test
    fun aBuildIdFromAnotherReleaseDiverges() {
        for (device in index.deviceNames) {
            val builds = index.builds(device).filter { PixelIndex.text(it, "build") != null && PixelIndex.text(it, "incremental") != null }
            val target = builds.firstOrNull() ?: continue
            val other = builds.firstOrNull { PixelIndex.text(it, "build") != PixelIndex.text(target, "build") } ?: continue
            val forged = "google/$device/$device:17/${PixelIndex.text(other, "build")}/${PixelIndex.text(target, "incremental")}:user/release-keys"
            val (published, claimed) = publishedBuild(forged)!!
            assertNotEquals(device, published, claimed)
        }
    }

    @Test
    fun anUnknownBuildHasNoAnswer() {
        assertNull(index.published("tokay", "1", "build"))
        assertNull(index.published("not_a_pixel", "16937301", "build"))
    }

    @Test
    fun realBuildPropsAgreeWithTheIndex() {
        val root = System.getenv("VD_PIXEL_PROPS")?.let(::File)
        assumeTrue(root?.isDirectory == true)
        val differences = mutableListOf<String>()
        var files = 0
        var known = 0
        root!!.walkTopDown().filter { it.isFile && it.extension == "prop" }.forEach { file ->
            val props = file.readLines().filter { '=' in it && !it.startsWith("#") }.associate { it.substringBefore('=') to it.substringAfter('=') }
            val fingerprint = listOf("ro.product.build.fingerprint", "ro.vendor.build.fingerprint", "ro.build.fingerprint").firstNotNullOfOrNull { props[it] }
            val claimed = AttestProbes.claimedBuild(fingerprint) ?: return@forEach
            files++
            val build = index.published(claimed.device, claimed.incremental, "build") ?: return@forEach
            known++
            if (build != claimed.buildId) differences += "${file.name}: build $build != ${claimed.buildId}"
            val patch = index.published(claimed.device, claimed.incremental, "security_patch")
            val real = props["ro.build.version.security_patch"]
            if (patch != null && real != null && patch != real) differences += "${file.name}: patch $patch != $real"
        }
        println("PIXEL files=$files known=$known differences=${differences.size}")
        assertTrue(differences.joinToString("\n"), differences.isEmpty())
        assertTrue(known > 0)
    }
}
