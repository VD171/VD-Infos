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

import ru.vd171.vdinfos.core.model.Sentinels

internal object EraReading {
    const val COHERENT = "coherent"
    private const val MOST = 0.8

    data class Item(val kind: String, val name: String, val since: Int, val until: Int, val requiredFrom: Int)

    fun parse(line: String): Item? {
        val p = line.split(':')
        if (p.size != 5) return null
        return Item(p[0], p[1], p[2].toIntOrNull() ?: return null, p[3].toIntOrNull() ?: return null, p[4].toIntOrNull() ?: return null)
    }

    fun verdict(sdk: Int, items: List<Item>, present: Set<String>, readable: Boolean = present.isNotEmpty()): String {
        if (items.isEmpty() || !readable) return Sentinels.RESTRICTED
        val wrong = items.mapNotNull {
            when {
                it.name in present && sdk < it.since -> "${it.name} (new in ${it.since})"
                it.name in present && it.until in 1 until sdk -> "${it.name} (gone after ${it.until})"
                it.name !in present && it.requiredFrom in 1..sdk -> "${it.name} (missing, expected from ${it.requiredFrom})"
                else -> null
            }
        }
        return if (wrong.isEmpty()) COHERENT else "DIVERGE(${wrong.size}): " + wrong.joinToString(", ")
    }

    fun runningLevel(items: List<Item>, present: Set<String>): Int? =
        items.groupBy { it.since }.toSortedMap().entries
            .takeWhile { (_, level) -> level.count { it.name in present } >= level.size * MOST }
            .lastOrNull()?.key

    fun levelVerdict(sdk: Int, items: List<Item>, present: Set<String>): String {
        val levels = items.map { it.since }.toSortedSet()
        val expected = levels.lastOrNull { it <= sdk } ?: return Sentinels.RESTRICTED
        val running = runningLevel(items, present) ?: return Sentinels.RESTRICTED
        return if (running == expected) COHERENT else "DIVERGE: reports $sdk, the framework is $running"
    }
}
