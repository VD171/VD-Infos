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
import android.os.Build
import ru.vd171.vdinfos.R
import ru.vd171.vdinfos.core.model.Category
import ru.vd171.vdinfos.core.model.Sentinels
import ru.vd171.vdinfos.engine.ProbeTask
import java.io.File

object EraProbes {

    private const val CONTROL_PROP = "ro.build.version.sdk"

    private fun items(c: Context, kind: String) = AssetData.versionEras(c).filter { it.kind == kind }

    private val sdk: Int get() = if (Build.VERSION.PREVIEW_SDK_INT > 0) Build.VERSION.SDK_INT + 1 else Build.VERSION.SDK_INT

    private fun listed(names: Set<String>) = names.sorted().joinToString("\n").ifEmpty { Sentinels.NONE }

    private fun classes(c: Context) = items(c, "class").map { it.name }
        .filter { runCatching { Class.forName(it, false, Context::class.java.classLoader) }.isSuccess }.toSet()

    private fun props(c: Context, read: (String) -> String?) = items(c, "prop").map { it.name }
        .filter { !read(it).isNullOrEmpty() }.toSet()

    private fun modules(c: Context, exists: (String) -> Boolean) = items(c, "module").map { it.name }
        .filter { exists("/apex/$it") }.toSet()

    @Volatile
    private var declaredFeatures: Set<String>? = null

    private fun declared(c: Context): Set<String> = declaredFeatures ?: synchronized(this) {
        declaredFeatures ?: c.packageManager.systemAvailableFeatures.mapNotNull { it.name }.toSet().also { declaredFeatures = it }
    }

    private fun features(c: Context): Set<String> {
        val declared = declared(c)
        return items(c, "feature").map { it.name }.filter { it in declared }.toSet()
    }

    private fun nativePresent(p: String) = NativeBridge.statPresence(p, 0).let { it == "present" || it == "present(denied)" }

    private fun hiddenMember(lookup: () -> Any): String = try {
        lookup()
        "ACCESSIBLE"
    } catch (_: ReflectiveOperationException) {
        "hidden"
    }

    private fun exemptions() = hiddenMember {
        Class.forName("dalvik.system.VMRuntime").getDeclaredMethod("setHiddenApiExemptions", Array<String>::class.java)
    }

    private fun bootKeyField(): String =
        if (Build.VERSION.SDK_INT < 37) Sentinels.RESTRICTED else hiddenMember { Build::class.java.getDeclaredField("VBMETA_PUBLIC_KEY_DIGEST") }

    private fun bootKey(c: Context, key: String?): String {
        val claimed = AttestProbes.claimedBuild(Build.FINGERPRINT) ?: return Sentinels.RESTRICTED
        return BootKeyReading.verdict(key, Build.BRAND.lowercase(), claimed.device, AssetData.bootKeys(c))
    }

    fun tasks(ctx: Context): List<ProbeTask> = buildList {
        val solution = ctx.getString(R.string.sol_version_era)

        add(probe("attest:boot_key_owner", ctx.getString(R.string.t_boot_key_owner), Category.INTEGRITY, listOf(
            jm("expected: the Verified Boot key is the one the maker uses on the claimed device") { BootKeyReading.OFFICIAL },
            am("attestation rootOfTrust.verifiedBootKey vs the known keys") { bootKey(ctx, Attestation.record?.let { BootKeyReading.comparable(it.verifiedBootKeyHex, it.attestationVersion) }) },
            jm("ro.boot.vbmeta.public_key_digest vs the known keys") { c -> bootKey(c, SystemProps.get("ro.boot.vbmeta.public_key_digest")) },
            jm("claimed device and known keys for it", compare = false) { c ->
                val device = AttestProbes.claimedBuild(Build.FINGERPRINT)?.device ?: "unknown"
                "$device: " + AssetData.bootKeys(c).filter { it.device == device }.joinToString { it.key }.ifEmpty { "no known key" }
            },
        ), solution = ctx.getString(R.string.sol_boot)))

        add(probe("coherence:era_framework", ctx.getString(R.string.t_era_framework), Category.INTEGRITY, listOf(
            jm("expected: the framework classes are those of the reported Android version") { EraReading.COHERENT },
            jm("public classes by the API level that introduced them") { c -> EraReading.levelVerdict(sdk, items(c, "class"), classes(c)) },
            jm("classes present per API level", compare = false) { c ->
                val found = classes(c)
                items(c, "class").groupBy { it.since }.toSortedMap().entries.joinToString(" ") { (l, x) -> "$l=${x.count { it.name in found }}/${x.size}" }
            },
        ), solution = solution))

        add(probe("coherence:era_props", ctx.getString(R.string.t_era_props), Category.INTEGRITY, listOf(
            jm("expected: no property from a later Android version, none missing from this one") { EraReading.COHERENT },
            jm("SystemProperties") { c -> EraReading.verdict(sdk, items(c, "prop"), props(c) { SystemProps.get(it) }, !SystemProps.get(CONTROL_PROP).isNullOrEmpty()) },
            nm("__system_property_get") { EraReading.verdict(sdk, items(ctx, "prop"), props(ctx) { NativeBridge.sysprop(it) }, !NativeBridge.sysprop(CONTROL_PROP).isNullOrEmpty()) },
            jm("properties found", compare = false) { c -> listed(props(c) { SystemProps.get(it) }) },
        ), solution = solution))

        add(probe("coherence:era_modules", ctx.getString(R.string.t_era_modules), Category.INTEGRITY, listOf(
            jm("expected: no system module from a later Android version, none missing from this one") {
                if (sdk >= 29) EraReading.COHERENT else Sentinels.RESTRICTED
            },
            jm("File.exists /apex/<module>") { c -> EraReading.verdict(sdk, items(c, "module"), modules(c) { File(it).exists() }) },
            nm("stat /apex/<module>") { EraReading.verdict(sdk, items(ctx, "module"), modules(ctx, ::nativePresent)) },
            jm("modules found", compare = false) { c -> listed(modules(c) { File(it).exists() }) },
        ), solution = solution))

        add(probe("coherence:era_features", ctx.getString(R.string.t_era_features), Category.INTEGRITY, listOf(
            jm("expected: no declared feature from a later Android version") { EraReading.COHERENT },
            jm("PackageManager.getSystemAvailableFeatures") { c -> EraReading.verdict(sdk, items(c, "feature"), features(c), declared(c).isNotEmpty()) },
            jm("features found", compare = false) { c -> listed(features(c)) },
        ), solution = solution))

        add(probe("integrity:hidden_api_gate", ctx.getString(R.string.t_hidden_api_gate), Category.INTEGRITY, listOf(
            jm("expected: members closed to apps cannot be looked up") { if (Build.VERSION.SDK_INT >= 28) "hidden" else Sentinels.RESTRICTED },
            jm("VMRuntime.setHiddenApiExemptions (closed since Android 9)") { if (Build.VERSION.SDK_INT >= 28) exemptions() else Sentinels.RESTRICTED },
            jm("Build.VBMETA_PUBLIC_KEY_DIGEST (exists and closed since Android 17)") { bootKeyField() },
        )))
    }
}
