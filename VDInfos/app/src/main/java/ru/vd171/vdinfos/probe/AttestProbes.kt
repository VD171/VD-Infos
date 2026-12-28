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
import ru.vd171.vdinfos.R
import ru.vd171.vdinfos.core.model.Category
import ru.vd171.vdinfos.core.model.Sentinels
import ru.vd171.vdinfos.engine.ProbeTask

object AttestProbes {

    private fun ym(s: String?): String? = s?.replace("-", "")?.take(6)?.takeIf { it.length == 6 }
    private fun bootNorm(s: String?) = s?.let { if (it == "green") "verified" else it }
    private fun lockNorm(s: String?) = s?.let { if (it == "1") "yes" else if (it == "0") "no" else it }
    private fun osVer(s: String?): String? {
        val v = s?.toIntOrNull() ?: return s
        if (v < 100) return "$v"
        val a = v / 10000; val b = v / 100 % 100; val c = v % 100
        return if (b == 0 && c == 0) "$a" else if (c == 0) "$a.$b" else "$a.$b.$c"
    }

    internal class ClaimedBuild(val device: String, val buildId: String, val incremental: String)

    internal fun claimedBuild(fingerprint: String?): ClaimedBuild? {
        val parts = (fingerprint ?: return null).split("/")
        if (parts.size < 5) return null
        val claimed = ClaimedBuild(parts[2].substringBefore(":"), parts[3], parts[4].substringBefore(":"))
        return claimed.takeIf { it.device.isNotEmpty() && it.buildId.isNotEmpty() && it.incremental.isNotEmpty() }
    }

    @Volatile private var pixelIndex: PixelIndex? = null

    private fun pixelIndex(ctx: Context): PixelIndex? = pixelIndex ?: runCatching {
        PixelIndex.parse(ctx.assets.open("data/pixel_index.json").bufferedReader().use { it.readText() })
    }.getOrNull()?.also { pixelIndex = it }

    private fun pixelCanonicalFor(ctx: Context, fingerprint: String?, field: String): String? =
        claimedBuild(fingerprint)?.let { pixelIndex(ctx)?.published(it.device, it.incremental, field) }

    private fun pixelCanonical(ctx: Context, field: String): String? =
        pixelCanonicalFor(ctx, android.os.Build.FINGERPRINT, field)

    private fun hexDigest(s: String?): String? =
        s?.lowercase()?.filter { it in "0123456789abcdef" }?.takeIf { it.length >= 32 }

    private fun canonicalVbmeta(ctx: Context): String? = hexDigest(pixelCanonical(ctx, "vbmeta_digest"))

    private fun visibleRootContent(): List<String> =
        listOf("/data/adb/modules", "/data/adb/magisk", "/data/adb/ksu", "/data/adb/ap")
            .filter { NativeBridge.statPresence(it, 1) == "present" }

    private fun signerLevels(r: Attestation.Record?): String? =
        r?.let { "signer=${it.signerLevel ?: "-"} attested=${it.securityLevel}" }

    private fun signerVsAttested(r: Attestation.Record?): String {
        val signer = r?.signerLevel ?: return Sentinels.RESTRICTED
        val attested = r.securityLevel.lowercase()
        if (attested.isBlank() || attested.startsWith("?")) return Sentinels.RESTRICTED
        return if (signer == attested) "coherent"
        else "DIVERGENT signer level=$signer but attestationSecurityLevel=$attested (the certificate that signs the attestation belongs to another security level)"
    }

    fun tasks(ctx: Context): List<ProbeTask> = buildList {

        add(probe("integrity:pixel_build_id", ctx.getString(R.string.t_pixel_build_id), Category.FINGERPRINT, listOf(
            jm("build id Google published for the claimed incremental (Pixel DB)") { pixelCanonical(it, "build") },
            jm("build id in the claimed fingerprint") { c ->
                claimedBuild(android.os.Build.FINGERPRINT)?.takeIf { pixelCanonical(c, "build") != null }?.buildId
            },
            jm("Build.ID") { c -> android.os.Build.ID?.takeIf { pixelCanonical(c, "build") != null } },
        )))
        add(probe("attest:os_patch", ctx.getString(R.string.t_os_security_patch_level), Category.BUILD, listOf(
            am("attestation osPatchLevel", tag = "TEE DP") { ym(Attestation.record?.osPatchLevel) },
            am("attestation osPatchLevel", tag = "TEE Plain") { ym(Attestation.recordPlain?.osPatchLevel) },
            am("attestation osPatchLevel", tag = "TEE Alt") { ym(Attestation.recordAltChallenge?.osPatchLevel) },
            am("attestation osPatchLevel", tag = "TEE RSA") { ym(Attestation.recordRsa?.osPatchLevel) },
            am("attestation osPatchLevel", compare = false, tag = "TEE StrongBox") { ym(Attestation.recordStrongBox?.osPatchLevel) },
            jm("canonical security patch (Pixel DB, exact claimed build)") { ym(pixelCanonical(it, "security_patch")) },
        ) + propTrio("ro.build.version.security_patch", map = ::ym), solution = ctx.getString(R.string.sol_attest_patch)))
        add(probe("attest:vendor_patch", ctx.getString(R.string.t_vendor_patch_level), Category.BUILD, listOf(
            am("attestation vendorPatchLevel", tag = "TEE DP") { ym(Attestation.record?.vendorPatchLevel) },
            am("attestation vendorPatchLevel", tag = "TEE Plain") { ym(Attestation.recordPlain?.vendorPatchLevel) },
            am("attestation vendorPatchLevel", tag = "TEE Alt") { ym(Attestation.recordAltChallenge?.vendorPatchLevel) },
            am("attestation vendorPatchLevel", tag = "TEE RSA") { ym(Attestation.recordRsa?.vendorPatchLevel) },
            am("attestation vendorPatchLevel", compare = false, tag = "TEE StrongBox") { ym(Attestation.recordStrongBox?.vendorPatchLevel) },
        ) + propTrio("ro.vendor.build.security_patch", map = ::ym), solution = ctx.getString(R.string.sol_attest_patch)))
        add(probe("attest:boot_patch", ctx.getString(R.string.t_boot_patch_level), Category.BOOT, listOf(
            am("attestation bootPatchLevel", tag = "TEE DP") { Attestation.record?.bootPatchLevel },
            am("attestation bootPatchLevel", tag = "TEE Plain") { Attestation.recordPlain?.bootPatchLevel },
            am("attestation bootPatchLevel", tag = "TEE Alt") { Attestation.recordAltChallenge?.bootPatchLevel },
            am("attestation bootPatchLevel", tag = "TEE RSA") { Attestation.recordRsa?.bootPatchLevel },
            am("attestation bootPatchLevel", compare = false, tag = "TEE StrongBox") { Attestation.recordStrongBox?.bootPatchLevel },
        ), solution = ctx.getString(R.string.sol_attest_patch)))

        add(probe("attest:verified_boot_state", ctx.getString(R.string.t_verified_boot_state), Category.INTEGRITY, listOf(
            am("attestation verifiedBootState", tag = "TEE DP") { Attestation.record?.verifiedBootState },
            am("attestation verifiedBootState", tag = "TEE Plain") { Attestation.recordPlain?.verifiedBootState },
            am("attestation verifiedBootState", tag = "TEE Alt") { Attestation.recordAltChallenge?.verifiedBootState },
            am("attestation verifiedBootState", tag = "TEE RSA") { Attestation.recordRsa?.verifiedBootState },
            am("attestation verifiedBootState", compare = false, tag = "TEE StrongBox") { Attestation.recordStrongBox?.verifiedBootState },
        ) + propTrio("ro.boot.verifiedbootstate", map = ::bootNorm), solution = ctx.getString(R.string.sol_boot)))
        add(probe("attest:device_locked", ctx.getString(R.string.t_device_locked), Category.INTEGRITY, listOf(
            am("attestation deviceLocked", tag = "TEE DP") { Attestation.record?.deviceLocked },
            am("attestation deviceLocked", tag = "TEE Plain") { Attestation.recordPlain?.deviceLocked },
            am("attestation deviceLocked", tag = "TEE Alt") { Attestation.recordAltChallenge?.deviceLocked },
            am("attestation deviceLocked", tag = "TEE RSA") { Attestation.recordRsa?.deviceLocked },
            am("attestation deviceLocked", compare = false, tag = "TEE StrongBox") { Attestation.recordStrongBox?.deviceLocked },
            @Suppress("DEPRECATION")
            jm("Settings.Global oem_unlock_allowed", compare = false) { c ->
                android.provider.Settings.Global.getString(c.contentResolver, "oem_unlock_allowed")
            },
        ) + propTrio("ro.boot.flash.locked", map = ::lockNorm), solution = ctx.getString(R.string.sol_boot)))
        add(probe("attest:vbmeta", ctx.getString(R.string.t_verified_boot_hash_vbmeta_digest), Category.INTEGRITY, listOf(
            am("attestation verifiedBootHash", tag = "TEE DP") { Attestation.record?.verifiedBootHashHex },
            am("attestation verifiedBootHash", tag = "TEE Plain") { Attestation.recordPlain?.verifiedBootHashHex },
            am("attestation verifiedBootHash", tag = "TEE Alt") { Attestation.recordAltChallenge?.verifiedBootHashHex },
            am("attestation verifiedBootHash", tag = "TEE RSA") { Attestation.recordRsa?.verifiedBootHashHex },
            am("attestation verifiedBootHash", compare = false, tag = "TEE StrongBox") { Attestation.recordStrongBox?.verifiedBootHashHex },
            jm("canonical vbmeta digest (Pixel DB, exact claimed build)") { canonicalVbmeta(it) },
        ) + propTrio("ro.boot.vbmeta.digest"), solution = ctx.getString(R.string.sol_boot)))
        add(probe("attest:vbmeta_empty_digest", ctx.getString(R.string.t_vbmeta_empty_digest), Category.INTEGRITY, listOf(
            jm("expected: a real vbmeta digest, not the hash of empty input") { "real digest" },
            jm("ro.boot.vbmeta.digest vs the digest of empty input (libavb never emits that)") {
                val d = SystemProps.get("ro.boot.vbmeta.digest")?.trim()?.lowercase()
                    ?.replace(":", "")?.replace(" ", "")
                if (d.isNullOrEmpty()) return@jm ru.vd171.vdinfos.core.model.Sentinels.RESTRICTED
                fun ed(a: String) = java.security.MessageDigest.getInstance(a)
                    .digest(ByteArray(0)).joinToString("") { "%02x".format(it) }
                if (d == ed("SHA-256") || d == ed("SHA-512"))
                    "EMPTY-INPUT DIGEST (resetprop boot-hash spoof)" else "real digest"
            },
        ), solution = ctx.getString(R.string.sol_boot)))
        add(probe("attest:ext_count", ctx.getString(R.string.t_attest_ext_count), Category.INTEGRITY, listOf(
            jm("expected: exactly one certificate carries the key-attestation extension") { "1" },
            am("certificates in the chain carrying the attestation extension (>1 = injected extension)") {
                Attestation.record?.attestExtCount?.toString()
            },
        ), solution = ctx.getString(R.string.sol_boot)))
        add(probe("attest:unexpected_ext_oids", ctx.getString(R.string.t_attest_unexpected_ext_oids), Category.INTEGRITY, listOf(
            jm("expected: the attestation leaf carries no X.509 extension outside the standard and Google attestation arcs") { "none" },
            am("leaf extension OIDs outside 2.5.29.* / 1.3.6.1.4.1.11129.* / AIA (a foreign extension = injected or forged leaf)") {
                Attestation.record?.unexpectedExtOids
            },
        ), solution = ctx.getString(R.string.sol_boot)))
        add(probe("attest:oversized_challenge", ctx.getString(R.string.t_oversized_challenge), Category.INTEGRITY, listOf(
            jm("a 4096-byte attestation challenge: accepted or rejected (genuine KeyMint caps it; device-variable, info)", compare = false) {
                val ks = runCatching { java.security.KeyStore.getInstance("AndroidKeyStore").apply { load(null) } }.getOrNull()
                    ?: return@jm ru.vd171.vdinfos.core.model.Sentinels.RESTRICTED
                val alias = "vdi_oversized_chal"
                runCatching { ks.deleteEntry(alias) }
                val accepted = runCatching {
                    val kpg = java.security.KeyPairGenerator.getInstance(
                        android.security.keystore.KeyProperties.KEY_ALGORITHM_EC, "AndroidKeyStore")
                    kpg.initialize(
                        android.security.keystore.KeyGenParameterSpec.Builder(alias, android.security.keystore.KeyProperties.PURPOSE_SIGN)
                            .setDigests(android.security.keystore.KeyProperties.DIGEST_SHA256)
                            .setAttestationChallenge(ByteArray(4096))
                            .build())
                    kpg.generateKeyPair(); true
                }.getOrDefault(false)
                runCatching { ks.deleteEntry(alias) }
                if (accepted) "accepted (challenge not capped)" else "rejected (capped)"
            },
        ), solution = ctx.getString(R.string.sol_boot)))

        add(probe("attest:prov_vbmeta_reuse", ctx.getString(R.string.t_prov_vbmeta_reuse), Category.INTEGRITY, listOf(
            am("RKP vbmeta_digest (.30)") { hexDigest(Attestation.record?.provVbmetaDigest) },
            am("runtime verifiedBootHash (attestation)") { hexDigest(Attestation.record?.verifiedBootHashHex) },
            jm("canonical vbmeta of the keybox's own claimed build (Pixel DB)") { pixelCanonicalFor(it, Attestation.record?.provFingerprint, "vbmeta_digest").let(::hexDigest) },
        ), solution = ctx.getString(R.string.sol_prov_vbmeta_reuse)))

        add(probe("attest:prov_fingerprint", ctx.getString(R.string.t_prov_fingerprint), Category.INTEGRITY, listOf(
            am("RKP fingerprint (.30)") { Attestation.record?.provFingerprint },
            jm("device fingerprint (Build.FINGERPRINT)") { android.os.Build.FINGERPRINT },
        ), solution = ctx.getString(R.string.sol_prov_fingerprint)))

        add(probe("attest:device_id", ctx.getString(R.string.t_device_id), Category.INTEGRITY, listOf(
            am("attestation identity (brand/device/manufacturer)") {
                Attestation.record?.let { r ->
                    if (r.brand == null && r.device == null && r.manufacturer == null) null
                    else "${r.brand}/${r.device}/${r.manufacturer}"
                }
            },
            jm("device identity (Build brand/device/manufacturer)") {
                "${android.os.Build.BRAND}/${android.os.Build.DEVICE}/${android.os.Build.MANUFACTURER}"
            },
            am("attestation product/model (codename, may differ from marketing)", compare = false) {
                Attestation.record?.let { r -> "${r.product}/${r.model}" }
            },
            jm("Build product/model", compare = false) {
                "${android.os.Build.PRODUCT}/${android.os.Build.MODEL}"
            },
        ), solution = ctx.getString(R.string.sol_device_id)))

        add(probe("attest:prov_manufacturer", ctx.getString(R.string.t_prov_manufacturer), Category.INTEGRITY, listOf(
            am("RKP manufacturer (.30)") { Attestation.record?.provManufacturer?.lowercase() },
            jm("device manufacturer (Build.MANUFACTURER)") { android.os.Build.MANUFACTURER.lowercase() },
        ), solution = ctx.getString(R.string.sol_prov_manufacturer)))

        add(probe("attest:prov_verdict", ctx.getString(R.string.t_prov_verdict), Category.INTEGRITY, listOf(
            jm("expected: RKP verified_boot is approved") { Attestation.record?.provBootVerdict?.let { "APPROVED" } },
            am("RKP verified_boot (.30)") { Attestation.record?.provBootVerdict },
        ), solution = ctx.getString(R.string.sol_prov_verdict)))

        add(probe("attest:challenge_echo", ctx.getString(R.string.t_attestation_challenge_echo), Category.INTEGRITY, listOf(
            jm("challenge we sent") { Attestation.CHALLENGE_HEX },
            am("challenge echoed in the attestation") { Attestation.record?.challengeHex },
        ), solution = ctx.getString(R.string.sol_boot)))

        add(probe("attest:os_version", ctx.getString(R.string.t_os_version_attested), Category.BUILD, listOf(
            am("attestation osVersion", tag = "TEE DP") { osVer(Attestation.record?.osVersion) },
            am("attestation osVersion", tag = "TEE Plain") { osVer(Attestation.recordPlain?.osVersion) },
            am("attestation osVersion", tag = "TEE Alt") { osVer(Attestation.recordAltChallenge?.osVersion) },
            am("attestation osVersion", tag = "TEE RSA") { osVer(Attestation.recordRsa?.osVersion) },
            am("attestation osVersion", compare = false, tag = "TEE StrongBox") { osVer(Attestation.recordStrongBox?.osVersion) },
            jm("Build.VERSION.RELEASE") { android.os.Build.VERSION.RELEASE },
        ), solution = ctx.getString(R.string.sol_boot)))

        add(probe("attest:security_level", ctx.getString(R.string.t_attestation_security_level), Category.INTEGRITY, listOf(
            am("attestation securityLevel", tag = "TEE DP") { Attestation.record?.securityLevel },
            am("attestation securityLevel", tag = "TEE Plain") { Attestation.recordPlain?.securityLevel },
            am("attestation securityLevel", tag = "TEE Alt") { Attestation.recordAltChallenge?.securityLevel },
            am("attestation securityLevel", tag = "TEE RSA") { Attestation.recordRsa?.securityLevel },
            am("attestation securityLevel", compare = false, tag = "TEE StrongBox") { Attestation.recordStrongBox?.securityLevel },
        ), solution = ctx.getString(R.string.sol_boot)))
        add(probe("attest:sec_level_coherence", ctx.getString(R.string.t_sec_level_coherence), Category.INTEGRITY, listOf(
            jm("expected: the attestation security level and the key security level agree") { "coherent" },
            am("attestationSecurityLevel [1] vs keymasterSecurityLevel [3]") {
                val r = Attestation.record ?: return@am ru.vd171.vdinfos.core.model.Sentinels.RESTRICTED
                val a = r.securityLevel; val k = r.keymasterSecurityLevel
                if (a.isBlank() || k.isBlank() || a.startsWith("?") || k.startsWith("?")) return@am ru.vd171.vdinfos.core.model.Sentinels.RESTRICTED
                if (a == k) "coherent"
                else "DIVERGENT attestation=$a key=$k (the level where the attestation is signed and where the key lives must match; a split is a forged or mixed keybox)"
            },
            am("attestationSecurityLevel (where the attestation is signed)", compare = false) { Attestation.record?.securityLevel },
            am("keymasterSecurityLevel (where the key material lives)", compare = false) { Attestation.record?.keymasterSecurityLevel },
        ), solution = ctx.getString(R.string.sol_attest_consistency)))
        add(probe("attest:key_security_env", ctx.getString(R.string.t_key_security_env), Category.INTEGRITY, listOf(
            jm("expected: a hardware-attested key lives in the TEE or StrongBox, never in software") {
                if (Attestation.record == null) null else "hardware"
            },
            am("key material security environment (keymasterSecurityLevel)") {
                val k = Attestation.record?.keymasterSecurityLevel ?: return@am ru.vd171.vdinfos.core.model.Sentinels.RESTRICTED
                if (k.isBlank() || k.startsWith("?")) return@am ru.vd171.vdinfos.core.model.Sentinels.RESTRICTED
                if (k.equals("software", true)) "SOFTWARE (no hardware keystore: an emulator, or a software-only or hooked KeyMint, attesting in software)"
                else "hardware"
            },
            am("environment (TEE / StrongBox / software)", compare = false) { Attestation.record?.keymasterSecurityLevel },
        ), solution = ctx.getString(R.string.sol_secure_hw)))
        add(probe("attest:rkp_level_source", ctx.getString(R.string.t_rkp_level_source), Category.INTEGRITY, listOf(
            jm("expected: the level named in the attestation signer certificate is the attested level") {
                if (Attestation.record?.signerLevel == null && Attestation.recordStrongBox?.signerLevel == null) null else "coherent"
            },
            am("signer subject level (O= on RKP, title= on a factory keybox) vs attestationSecurityLevel", tag = "TEE") { signerVsAttested(Attestation.record) },
            am("signer subject level vs attestationSecurityLevel", tag = "StrongBox") { signerVsAttested(Attestation.recordStrongBox) },
            am("signer level / attested level", compare = false, tag = "TEE") { signerLevels(Attestation.record) },
            am("signer level / attested level", compare = false, tag = "StrongBox") { signerLevels(Attestation.recordStrongBox) },
        ), solution = ctx.getString(R.string.sol_attest_consistency)))
        add(probe("attest:rkp_bootstate_coherence", ctx.getString(R.string.t_rkp_bootstate_coherence), Category.INTEGRITY, listOf(
            jm("expected: the leaf verified-boot state agrees with the Google-signed RKP ProvisioningInfo vb_state") {
                if (Attestation.record?.provVbState.isNullOrBlank()) null else "coherent"
            },
            am("leaf verifiedBootState+locked vs RKP .30 vb_state (key-8, Google CA2-signed)") {
                val r = Attestation.record ?: return@am ru.vd171.vdinfos.core.model.Sentinels.RESTRICTED
                val vb = r.provVbState?.lowercase()?.trim()?.takeIf { it.isNotBlank() } ?: return@am ru.vd171.vdinfos.core.model.Sentinels.RESTRICTED
                val leafGreen = r.verifiedBootState == "verified" && r.deviceLocked == "yes"
                val vbBad = vb in listOf("1", "2", "3", "yellow", "orange", "red", "self-signed", "unverified", "failed")
                if (leafGreen && vbBad)
                    "INCOHERENT leaf reports verified+locked but the Google-signed RKP vb_state=${r.provVbState} (a leaked RKP keybox provisioned on a non-verified device)"
                else "coherent"
            },
            am("leaf verifiedBootState / deviceLocked", compare = false) { Attestation.record?.let { "${it.verifiedBootState ?: "-"}/${it.deviceLocked ?: "-"}" } },
            am("RKP .30 vb_state (key-8, Google-signed, unforgeable)", compare = false) { Attestation.record?.provVbState },
        ), solution = ctx.getString(R.string.sol_boot)))
        add(probe("attest:versions", ctx.getString(R.string.t_attestation_keymaster_version), Category.INTEGRITY, listOf(
            am("attestation record") {
                Attestation.record?.let { "att=${it.attestationVersion} km=${it.keymasterVersion}" }
            },
        ), solution = ctx.getString(R.string.sol_boot)))
        add(probe("attest:verified_boot_key", ctx.getString(R.string.t_verified_boot_key), Category.INTEGRITY, listOf(
            am("attestation rootOfTrust.verifiedBootKey", tag = "TEE DP") { Attestation.record?.verifiedBootKeyHex },
            am("attestation rootOfTrust.verifiedBootKey", tag = "TEE Plain") { Attestation.recordPlain?.verifiedBootKeyHex },
            am("attestation rootOfTrust.verifiedBootKey", tag = "TEE Alt") { Attestation.recordAltChallenge?.verifiedBootKeyHex },
            am("attestation rootOfTrust.verifiedBootKey", tag = "TEE RSA") { Attestation.recordRsa?.verifiedBootKeyHex },
            am("attestation rootOfTrust.verifiedBootKey", compare = false, tag = "TEE StrongBox") { Attestation.recordStrongBox?.verifiedBootKeyHex },
            am("verifiedBootKey all-zero? (zeroed rootOfTrust = keybox/spoof tell)", compare = false) {
                Attestation.record?.verifiedBootKeyHex?.let {
                    if (it.isNotEmpty() && it.all { ch -> ch == '0' }) "ALL-ZERO (tell)" else "non-zero"
                }
            },
        ), sensitive = true, solution = ctx.getString(R.string.sol_boot)))
        add(probe("attest:verified_boot_key_coherence", ctx.getString(R.string.t_vbkey_coherence), Category.INTEGRITY, listOf(
            jm("expected: a locked device reports a non-zero OEM rootOfTrust key; all-zero is AOSP/unlocked, so locked with an all-zero key is a forged keybox") { "coherent" },
            jm("deviceLocked vs rootOfTrust.verifiedBootKey (locked + all-zero = forged keybox, since the non-spoofable TEE key of a real locked device is the OEM key, never zero)") {
                val rec = Attestation.record
                val lockedStr = rec?.deviceLocked
                val key = rec?.verifiedBootKeyHex
                if (rec == null || lockedStr == null || key.isNullOrEmpty()) return@jm ru.vd171.vdinfos.core.model.Sentinels.RESTRICTED
                val locked = lockedStr.lowercase() in listOf("yes", "true", "locked")
                if (locked && key.all { it == '0' }) "FORGED: device reports locked but the rootOfTrust verifiedBootKey is all-zero (keybox forgery)"
                else "coherent"
            },
            am("INFO: attestation deviceLocked", compare = false) { Attestation.record?.deviceLocked },
            am("INFO: attestation rootOfTrust.verifiedBootKey (TEE, non-spoofable)", compare = false) { Attestation.record?.verifiedBootKeyHex },
        ), sensitive = true, solution = ctx.getString(R.string.sol_boot)))
        add(probe("attest:vbmeta_key_digest", ctx.getString(R.string.t_vbmeta_key_digest), Category.INTEGRITY, listOf(
            jm("expected: the vbmeta public-key-digest prop agrees with the hardware-backed attestation key, or the prop is absent") { "coherent" },
            jm("ro.boot.vbmeta.public_key_digest vs attestation verifiedBootKey (a populated prop that disagrees with the non-spoofable TEE key is a spoofed prop)") {
                fun norm(s: String?) = s?.lowercase()?.replace(":", "")?.replace(" ", "")?.removePrefix("0x")
                val prop = norm(SystemProps.get("ro.boot.vbmeta.public_key_digest"))
                if (prop.isNullOrEmpty()) return@jm "coherent"
                val tee = norm(Attestation.record?.verifiedBootKeyHex)
                if (tee.isNullOrEmpty() || tee.all { it == '0' }) return@jm ru.vd171.vdinfos.core.model.Sentinels.RESTRICTED
                if (prop == tee) "coherent" else "SPOOFED: vbmeta key-digest prop does not match the attestation verifiedBootKey"
            },
            jm("ro.boot.vbmeta.public_key_digest vs Android version (starts with Android 16)") {
                val state = BootKeyReading.propertyVerdict(SystemProps.get("ro.boot.vbmeta.public_key_digest")?.trim() ?: "", android.os.Build.VERSION.SDK_INT, android.os.Build.BRAND.equals("google", true))
                if (state == "expected") "coherent" else state
            },
            am("INFO: ro.boot.vbmeta.public_key_digest", compare = false) {
                SystemProps.get("ro.boot.vbmeta.public_key_digest")?.trim()?.ifEmpty { "empty" } ?: "empty"
            },
            am("INFO: attestation rootOfTrust.verifiedBootKey (TEE, non-spoofable)", compare = false) {
                Attestation.record?.verifiedBootKeyHex
            },
        ), sensitive = true, solution = ctx.getString(R.string.sol_boot)))
        add(probe("attest:synth_paradox", ctx.getString(R.string.t_attest_synth_paradox), Category.INTEGRITY, listOf(
            jm("expected: hardware attestation integrity agrees with on-device root state") { "coherent" },
            jm("attestation locked+verified yet root content is visible inside /data/adb") {
                val r = Attestation.record ?: return@jm null
                val locked = r.deviceLocked?.lowercase() in listOf("yes", "true", "locked")
                val verified = r.verifiedBootState?.lowercase() in listOf("verified", "green")
                val visible = visibleRootContent()
                if (locked && verified && visible.isNotEmpty())
                    "PARADOX: attestation says locked+verified but ${visible.joinToString(",")} is visible (fake-relock / keybox spoof)"
                else "coherent"
            },
            jm("detail", compare = false) {
                val r = Attestation.record ?: return@jm null
                "locked=${r.deviceLocked} bootstate=${r.verifiedBootState} /data/adb=${NativeBridge.statPresence("/data/adb", 1)} content=${visibleRootContent().joinToString(",").ifEmpty { "none" }}"
            },
        ), solution = ctx.getString(R.string.sol_boot)))
        add(probe("attest:provisioning", ctx.getString(R.string.t_attestation_provisioning_signer), Category.INTEGRITY, listOf(
            am("attestation signer validity (>730d = batch)") { Attestation.record?.provisioning },
            am("attestation chain shape (Droid CA2 under root)") { Attestation.record?.provisioningByStructure },
            am("attestation signer validity days", compare = false) {
                Attestation.record?.signerValidityDays?.let { "${it}d" }
            },
            am("attestation root CN", compare = false) { Attestation.record?.rootName },
        ), solution = ctx.getString(R.string.sol_boot)))
        add(probe("attest:provisioning_info", ctx.getString(R.string.t_attestation_provisioning_info), Category.INTEGRITY, listOf(
            am("ProvisioningInfo ext 1.3.6.1.4.1.11129.2.1.30", compare = false) {
                Attestation.record?.let { it.provisioningInfo ?: "absent" }
            },
        ), solution = ctx.getString(R.string.sol_boot)))
        add(probe("attest:available", ctx.getString(R.string.t_attestation_available), Category.INTEGRITY, listOf(
            am("KeyStore attestation") { if (Attestation.record != null) "yes" else "no (${Attestation.error ?: "unavailable"})" },
        )))
    }
}
