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

internal class Fresh<T>(private val lifetimeMs: Long = 20_000L, private val measure: () -> T) {
    private var at = 0L
    private var value: T? = null
    private var known = false

    @Synchronized
    fun get(now: Long = System.currentTimeMillis()): T? {
        if (!known || now - at >= lifetimeMs) {
            value = measure()
            at = now
            known = true
        }
        return value
    }
}

internal object HeapReading {
    val hooks = Fresh { NativeBridge.heapHookXref() }
    val hidden = Fresh { NativeBridge.hiddenRegionXref() }

    private fun amount(coverage: String, field: String): Long? =
        Regex("""\b$field=(\d+)""").find(coverage)?.groupValues?.get(1)?.toLongOrNull()

    private fun readNativeHeap(coverage: String): Boolean = (amount(coverage, "native") ?: 0L) > 0L

    private fun testedEveryCandidate(coverage: String): Boolean = amount(coverage, "untested") == 0L

    fun hookVerdict(x: NativeBridge.HeapHookXref?): String = when {
        x == null -> Sentinels.RESTRICTED
        x.xrefs > 0 -> "HEAP_HOOK_XREF x${x.xrefs} -> ${x.hitRegions}"
        x.suspectExecCount == 0 || readNativeHeap(x.coverage) -> "clean"
        else -> Sentinels.RESTRICTED
    }

    fun hiddenVerdict(x: NativeBridge.HiddenRegionXref?): String = when {
        x == null -> Sentinels.RESTRICTED
        x.hiddenPtrs > 0 -> "HIDDEN_REGION x${x.hiddenPtrs} in ${x.hiddenPages} page(s): ${x.pages}"
        readNativeHeap(x.coverage) && testedEveryCandidate(x.coverage) -> "clean"
        else -> Sentinels.RESTRICTED
    }
}
