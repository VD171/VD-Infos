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

import org.junit.Assert.assertNotNull
import org.junit.Assert.assertTrue
import org.junit.Test
import java.io.File

class ProbeIdUniquenessTest {

    @Test
    fun noDuplicateExplicitProbeIds() {
        val dir = generateSequence(File(".").absoluteFile) { it.parentFile }
            .map { File(it, "src/main/java/ru/vd171/vdinfos/probe") }
            .firstOrNull { it.isDirectory }
        assertNotNull("probe source dir not found from ${File(".").absolutePath}", dir)

        val idRx = Regex("""\b(?:probe|jprobe)\("([a-z_]+:[A-Za-z0-9_.]+)"""")
        val seen = HashMap<String, MutableList<String>>()
        dir!!.listFiles { f -> f.name.endsWith(".kt") }!!.forEach { f ->
            idRx.findAll(f.readText()).forEach { m ->
                seen.getOrPut(m.groupValues[1]) { mutableListOf() }.add(f.name)
            }
        }
        assertTrue("found no explicit probe ids - the scan path is wrong", seen.isNotEmpty())

        val dups = seen.filterValues { it.size > 1 }
        assertTrue(
            "duplicate explicit probe ids (ProbeRegistry would throw at startup, crashing the app before the first scan): " +
                dups.entries.joinToString("; ") { "${it.key} in ${it.value}" },
            dups.isEmpty(),
        )
    }
}
