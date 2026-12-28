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

import kotlinx.serialization.json.Json
import kotlinx.serialization.json.JsonArray
import kotlinx.serialization.json.JsonObject
import kotlinx.serialization.json.JsonPrimitive
import kotlinx.serialization.json.contentOrNull

internal class PixelIndex private constructor(private val devices: JsonObject) {

    val deviceNames: Set<String> get() = devices.keys

    fun builds(device: String): List<JsonObject> {
        val channels = (devices[device] as? JsonObject)?.get("channels") as? JsonObject ?: return emptyList()
        return channels.values.filterIsInstance<JsonObject>().flatMap { channel ->
            listOf(channel) + (channel["builds"] as? JsonArray).orEmpty().filterIsInstance<JsonObject>()
        }
    }

    fun published(device: String, incremental: String, field: String): String? =
        builds(device).firstOrNull { text(it, "incremental") == incremental }?.let { text(it, field) }

    companion object {
        fun parse(json: String): PixelIndex? =
            ((Json.parseToJsonElement(json) as? JsonObject)?.get("devices") as? JsonObject)?.let { PixelIndex(it) }

        fun text(build: JsonObject, field: String): String? =
            (build[field] as? JsonPrimitive)?.contentOrNull?.takeIf { it.isNotEmpty() }
    }
}
