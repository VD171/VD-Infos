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

import android.annotation.SuppressLint
import android.content.Context
import android.content.pm.PackageManager
import android.os.Build
import android.telephony.TelephonyManager
import ru.vd171.vdinfos.R
import ru.vd171.vdinfos.core.model.Category
import ru.vd171.vdinfos.core.model.Sentinels
import ru.vd171.vdinfos.engine.ProbeTask

@SuppressLint("HardwareIds", "MissingPermission")
object TelephonyProbes {

    private fun tm(c: Context) = c.getSystemService(Context.TELEPHONY_SERVICE) as? TelephonyManager

    private fun slot0(v: String?) = v?.substringBefore(',')?.takeIf { it.isNotEmpty() }

    private fun t(
        ctx: Context, id: String, titleRes: Int, sensitive: Boolean = false,
        prop: String? = null, compare: Boolean = true,
        get: (TelephonyManager) -> String?,
    ) = probe("tel:$id", ctx.getString(titleRes), Category.TELEPHONY, buildList {
        add(jm("TelephonyManager.$id") { c -> tm(c)?.let(get) })
        if (prop != null) {
            add(nm("read_callback $prop (slot 0)", compare) { slot0(NativeBridge.sysprop(prop)) })
            add(nm("property_get $prop (slot 0)", compare, tag = "JNI 92B") { slot0(NativeBridge.syspropClassic(prop)) })
            add(sm("getprop $prop | cut -d, -f1", "getprop $prop (slot 0)", compare))
        }
    }, sensitive = sensitive)

    fun tasks(ctx: Context): List<ProbeTask> = buildList {
        add(t(ctx, "networkOperatorName", R.string.t_tel_networkOperatorName, prop = "gsm.operator.alpha", compare = false) { it.networkOperatorName })
        add(t(ctx, "networkOperator", R.string.t_tel_networkOperator, prop = "gsm.operator.numeric", compare = false) { it.networkOperator })
        add(t(ctx, "networkCountryIso", R.string.t_tel_networkCountryIso, prop = "gsm.operator.iso-country", compare = false) { it.networkCountryIso })
        add(t(ctx, "simOperatorName", R.string.t_tel_simOperatorName, prop = "gsm.sim.operator.alpha", compare = false) { it.simOperatorName })
        add(t(ctx, "simOperator", R.string.t_tel_simOperator, prop = "gsm.sim.operator.numeric", compare = false) { it.simOperator })
        add(t(ctx, "simCountryIso", R.string.t_tel_simCountryIso, prop = "gsm.sim.operator.iso-country", compare = false) { it.simCountryIso })
        add(t(ctx, "simState", R.string.t_tel_simState, prop = "gsm.sim.state", compare = false) { it.simState.toString() })
        add(t(ctx, "phoneType", R.string.t_tel_phoneType) { it.phoneType.toString() })
        add(t(ctx, "networkType", R.string.t_tel_networkType, prop = "gsm.network.type", compare = false) { if (Build.VERSION.SDK_INT >= 30) it.dataNetworkType.toString() else null })
        add(t(ctx, "dataState", R.string.t_tel_dataState) { it.dataState.toString() })
        add(t(ctx, "callState", R.string.t_tel_callState) { it.callState.toString() })
        add(t(ctx, "isNetworkRoaming", R.string.t_tel_isNetworkRoaming, prop = "gsm.operator.isroaming") { it.isNetworkRoaming.toString() })
        add(t(ctx, "line1Number", R.string.t_tel_line1Number, sensitive = true) { @Suppress("DEPRECATION") it.line1Number })
        add(t(ctx, "voiceMailNumber", R.string.t_tel_voiceMailNumber, sensitive = true) { it.voiceMailNumber })
        add(t(ctx, "groupIdLevel1", R.string.t_tel_groupIdLevel1) { it.groupIdLevel1 })
        add(t(ctx, "mmsUserAgent", R.string.t_tel_mmsUserAgent) { it.mmsUserAgent })
        add(t(ctx, "mmsUAProfUrl", R.string.t_tel_mmsUAProfUrl) { it.mmsUAProfUrl })
        add(t(ctx, "phoneCount", R.string.t_tel_phoneCount, prop = "ro.telephony.sim.count") {
            if (Build.VERSION.SDK_INT >= 30) it.activeModemCount.toString() else @Suppress("DEPRECATION") it.phoneCount.toString()
        })
        add(t(ctx, "isDataEnabled", R.string.t_tel_isDataEnabled) { if (Build.VERSION.SDK_INT >= 26) it.isDataEnabled.toString() else null })
        add(t(ctx, "isVoiceCapable", R.string.t_tel_isVoiceCapable) { it.isVoiceCapable.toString() })
        add(t(ctx, "isSmsCapable", R.string.t_tel_isSmsCapable) { it.isSmsCapable.toString() })
        add(t(ctx, "subscriberId", R.string.t_tel_subscriberId, sensitive = true) { @Suppress("DEPRECATION") it.subscriberId })
        add(t(ctx, "deviceSoftwareVersion", R.string.t_tel_deviceSoftwareVersion, prop = "gsm.version.baseband", compare = false) { it.deviceSoftwareVersion })
        add(probe("tel:typeAllocationCode", ctx.getString(R.string.t_tel_typeAllocationCode), Category.TELEPHONY, listOf(
            jm("TelephonyManager.typeAllocationCode") { c -> if (Build.VERSION.SDK_INT >= 29) tm(c)?.typeAllocationCode else null },
            jm("IMEI[0:8] (TAC prefix)") { c ->
                val imei = runCatching {
                    if (Build.VERSION.SDK_INT >= 26) tm(c)?.imei else @Suppress("DEPRECATION") tm(c)?.deviceId
                }.getOrNull()
                imei?.filter { it.isDigit() }?.takeIf { it.length >= 8 }?.substring(0, 8)
            },
        )))
        add(t(ctx, "manufacturerCode", R.string.t_tel_manufacturerCode) { if (Build.VERSION.SDK_INT >= 29) it.manufacturerCode else null })
        add(t(ctx, "simCarrierId", R.string.t_tel_simCarrierId) { if (Build.VERSION.SDK_INT >= 28) it.simCarrierId.toString() else null })
        add(t(ctx, "simCarrierIdName", R.string.t_tel_simCarrierIdName) { if (Build.VERSION.SDK_INT >= 28) it.simCarrierIdName?.toString() else null })
        add(t(ctx, "simSpecificCarrierId", R.string.t_tel_simSpecificCarrierId) { if (Build.VERSION.SDK_INT >= 29) it.simSpecificCarrierId.toString() else null })
        add(t(ctx, "visualVoicemailPackageName", R.string.t_tel_visualVoicemailPackageName) { if (Build.VERSION.SDK_INT >= 26) it.visualVoicemailPackageName else null })
        add(probe("tel:feature_phonetype_desync", ctx.getString(R.string.t_tel_feature_phonetype_desync), Category.TELEPHONY, listOf(
            jm("expected: FEATURE_TELEPHONY and getPhoneType() agree (both present, or both absent on a Wi-Fi-only device)") { "coherent" },
            jm("hasSystemFeature(FEATURE_TELEPHONY) vs getPhoneType()==PHONE_TYPE_NONE on a voice-capable device") { c ->
                if (!c.packageManager.hasSystemFeature(PackageManager.FEATURE_TELEPHONY)) return@jm "coherent"
                val manager = tm(c) ?: return@jm Sentinels.RESTRICTED
                if (manager.phoneType != TelephonyManager.PHONE_TYPE_NONE) "coherent"
                else if (!manager.isVoiceCapable) Sentinels.RESTRICTED
                else "DESYNC FEATURE_TELEPHONY declared but getPhoneType()==NONE: a telephony radio is advertised with no backing HAL = emulator or cloud-phone mask"
            },
        )))
    }
}
