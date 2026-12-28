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

internal object BootKeyReading {
    const val OFFICIAL = "official"
    private const val FIRST_ATTESTATION = 3
    private const val FIRST_SDK = 35
    private const val FIRST_PIXEL_SDK = 36
    private const val PIXEL_ALWAYS_SDK = 37

    data class Entry(val brand: String, val device: String, val key: String)

    fun parse(line: String): Entry? = line.split(':').takeIf { it.size == 3 }?.let { Entry(it[0], it[1], it[2]) }

    fun normalize(key: String?): String? =
        key?.lowercase()?.filter { it in '0'..'9' || it in 'a'..'f' }?.takeIf { it.length == 64 && it.any { c -> c != '0' } }

    fun comparable(key: String?, attestationVersion: Int?): String? =
        key?.takeIf { (attestationVersion ?: 0) >= FIRST_ATTESTATION }

    fun verdict(key: String?, brand: String, device: String, table: List<Entry>): String {
        val k = normalize(key) ?: return Sentinels.RESTRICTED
        val official = table.filter { it.device == device }
        val owners = table.filter { it.key == k }
        return when {
            official.any { it.key == k } -> OFFICIAL
            official.isNotEmpty() -> "NOT THE KEY OF $device" + if (owners.isEmpty()) "" else " (belongs to ${owners.joinToString { it.device }})"
            owners.any { it.brand != brand } -> "KEY OF ${owners.joinToString { it.device }}, not of $device"
            else -> Sentinels.RESTRICTED
        }
    }

    fun propertyVerdict(prop: String?, sdk: Int, pixel: Boolean): String = when {
        prop == null -> Sentinels.RESTRICTED
        prop.isEmpty() && pixel && sdk >= PIXEL_ALWAYS_SDK -> "MISSING: every Pixel sets it on this Android version"
        prop.isNotEmpty() && sdk < (if (pixel) FIRST_PIXEL_SDK else FIRST_SDK) -> "TOO NEW: this property does not exist yet on this Android version"
        else -> "expected"
    }
}
