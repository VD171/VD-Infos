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

import android.content.Context
import ru.vd171.vdinfos.core.model.Category

object AssetData {

    private val cache = HashMap<String, List<String>>()

    private fun lines(ctx: Context, path: String): List<String> = synchronized(cache) {
        cache.getOrPut(path) {
            runCatching {
                ctx.assets.open(path).bufferedReader().use { r ->
                    r.readLines().map { it.substringBefore('#').trim() }.filter { it.isNotEmpty() }
                }
            }.getOrDefault(emptyList())
        }
    }

    fun packages(ctx: Context, name: String): List<String> = lines(ctx, "data/$name.txt")

    fun certLabel(ctx: Context, sha256: String?): String? {
        val h = sha256?.lowercase() ?: return null
        return lines(ctx, "data/known_certs.txt").firstNotNullOfOrNull { line ->
            val parts = line.split(Regex("\\s+"), limit = 2)
            if (parts.size == 2 && parts[0].length >= 16 && h.startsWith(parts[0].lowercase())) parts[1] else null
        }
    }

    fun certTag(ctx: Context, sha256: String): String =
        sha256.take(16) + (certLabel(ctx, sha256)?.let { " [$it]" } ?: "")

    fun spoofKeys(ctx: Context): List<Pair<String, String>> = lines(ctx, "data/spoof_keys.txt").map {
        val name = it.substringBefore(':').trim()
        val type = it.substringAfter(':', "STR").trim().uppercase().ifEmpty { "STR" }
        name to type
    }

    internal fun versionEras(ctx: Context): List<EraReading.Item> = lines(ctx, "data/version_eras.txt").mapNotNull(EraReading::parse)

    internal fun bootKeys(ctx: Context): List<BootKeyReading.Entry> = lines(ctx, "data/boot_keys.txt").mapNotNull(BootKeyReading::parse)

    fun devGated(ctx: Context): List<Pair<String, String>> = lines(ctx, "data/dev_gated_settings.txt").map {
        val p = it.split(Regex("\\s+"))
        p[0] to (p.getOrNull(1) ?: "0")
    }

    data class Partition(val name: String, val lineage: String, val propPaths: List<String>)

    fun partitions(ctx: Context): List<Partition> = lines(ctx, "data/partitions.txt").mapNotNull {
        val p = it.split(Regex("\\s+")).filter { s -> s.isNotEmpty() }
        if (p.size < 2) null else Partition(p[0], p[1], p.drop(2))
    }

    data class PropFamily(val base: String, val field: String, val lineageScoped: Boolean, val vote: Boolean = true)

    fun propFamilies(ctx: Context): List<PropFamily> = lines(ctx, "data/prop_families.txt").mapNotNull {
        val p = it.split(Regex("\\s+")).filter { s -> s.isNotEmpty() }
        if (p.size < 3) null
        else PropFamily(p[0], p[1], p[2].equals("lineage", ignoreCase = true), p.getOrNull(3)?.equals("info", true) != true)
    }

    data class PropEntry(val category: Category, val key: String, val sensitive: Boolean)

    fun propEntries(ctx: Context): List<PropEntry> = lines(ctx, "data/props.txt").mapNotNull { line ->
        val parts = line.split(Regex("\\s+"))
        if (parts.size < 2) return@mapNotNull null
        val category = runCatching { Category.valueOf(parts[0]) }.getOrNull() ?: return@mapNotNull null
        PropEntry(category, parts[1], parts.size >= 3 && parts[2].equals("S", ignoreCase = true))
    }

    fun policyTypes(ctx: Context): List<Pair<String, String>> =
        lines(ctx, "data/selinux_policy_types.txt").mapNotNull {
            val name = it.substringBefore(':').trim()
            val context = it.substringAfter(':', "").trim()
            if (name.isEmpty() || context.isEmpty()) null else name to context
        }

    fun avQuestions(ctx: Context): List<Array<String>> =
        lines(ctx, "data/selinux_av_questions.txt").mapNotNull {
            val parts = it.split(Regex("\\s+")).filter { p -> p.isNotEmpty() }
            if (parts.size >= 4) arrayOf(parts[0], parts[1], parts[2], parts[3]) else null
        }

    fun invisibleRanges(ctx: Context): IntArray {
        val out = ArrayList<Int>()
        for (line in lines(ctx, "data/invisible_char_ranges.txt")) {
            val p = line.split(Regex("\\s+"))
            val lo = p.getOrNull(0)?.toIntOrNull(16) ?: continue
            val hi = p.getOrNull(1)?.toIntOrNull(16) ?: lo
            out.add(lo); out.add(hi)
        }
        return out.toIntArray()
    }

    fun buildFieldProps(ctx: Context): Map<String, List<String>> {
        val canonical = LinkedHashMap<String, String>()
        val mirrors = LinkedHashMap<String, MutableList<String>>()
        for (line in lines(ctx, "data/props.txt")) {
            val parts = line.split(Regex("\\s+"))
            if (parts.size < 2) continue
            val tag = parts.drop(2).firstOrNull { it.startsWith("@") } ?: continue
            val field = tag.removePrefix("@").removeSuffix("*")
            if (field.isEmpty()) continue
            if (tag.endsWith("*")) canonical[field] = parts[1]
            else mirrors.getOrPut(field) { mutableListOf() }.add(parts[1])
        }
        val out = LinkedHashMap<String, List<String>>()
        for (field in canonical.keys + mirrors.keys) {
            val list = ArrayList<String>()
            canonical[field]?.let { list.add(it) }
            mirrors[field]?.let { list.addAll(it) }
            out[field] = list
        }
        return out
    }
}
