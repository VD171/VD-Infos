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

package ru.vd171.vdinfos.engine

import android.content.Context
import ru.vd171.vdinfos.core.model.Category
import ru.vd171.vdinfos.core.model.Lens
import ru.vd171.vdinfos.core.model.LensValue
import ru.vd171.vdinfos.core.model.ProbeResult
import ru.vd171.vdinfos.core.model.Verdict
import ru.vd171.vdinfos.probe.ProbeRegistry
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.coroutineScope
import kotlinx.coroutines.flow.Flow
import kotlinx.coroutines.flow.channelFlow
import kotlinx.coroutines.flow.flowOn
import kotlinx.coroutines.flow.toList
import kotlinx.coroutines.launch
import kotlinx.coroutines.sync.Semaphore
import kotlinx.coroutines.sync.withPermit
import kotlinx.coroutines.withTimeoutOrNull

class ProbeEngine(private val appContext: Context) {

    private val tasks = ProbeRegistry.build(appContext)

    val count: Int get() = tasks.size

    private fun defaultConcurrency(): Int {
        val cores = Runtime.getRuntime().availableProcessors().coerceAtLeast(2)
        val base = cores * 2
        val load = runCatching {
            java.io.File("/proc/loadavg").readText().substringBefore(' ').toDouble()
        }.getOrDefault(-1.0)
        if (load < 0.0) return base
        val floor = (cores / 2).coerceAtLeast(CONCURRENCY_FLOOR)
        return (base - load).toInt().coerceIn(floor, base)
    }

    fun scan(concurrency: Int = defaultConcurrency()): Flow<ProbeResult> = channelFlow {
        runCatching { ru.vd171.vdinfos.iso.IsoMapsClient.prewarm(appContext) }
        val late = java.util.concurrent.ConcurrentLinkedQueue<ProbeTask>()
        runAll(tasks.shuffled(), concurrency) { task ->
            val result = measureTask(task, TASK_TIMEOUT_MS)
            if (result == null || needsCalm(result)) late.add(task) else send(result)
        }
        runAll(late.toList(), LATE_CONCURRENCY) { task ->
            send(measureTask(task, LATE_TIMEOUT_MS) ?: timedOut(task))
        }
    }.flowOn(Dispatchers.IO)

    private fun needsCalm(result: ProbeResult): Boolean =
        result.verdict == Verdict.ERROR || (result.verdict == Verdict.MISMATCH && result.spec.id.startsWith("pkg:"))

    private suspend fun runAll(batch: List<ProbeTask>, concurrency: Int, block: suspend (ProbeTask) -> Unit) {
        val gate = Semaphore(concurrency)
        coroutineScope {
            for (task in batch) launch { gate.withPermit { block(task) } }
        }
    }

    private fun timedOut(task: ProbeTask): ProbeResult {
        val values = listOf(LensValue(Lens.SHELL, "timeout", null,
            appContext.getString(ru.vd171.vdinfos.R.string.err_probe_timeout)))
        return ProbeResult(task.spec, values, ProbeResult.verdictOf(values), null)
    }

    private suspend fun measureTask(task: ProbeTask, limitMs: Long): ProbeResult? {
        var values = withTimeoutOrNull(limitMs) { task.run(appContext) } ?: return null
        var verdict = ProbeResult.verdictOf(values)
        var detail: String? = null
        if (verdict == Verdict.MISMATCH) {
            val confirm = withTimeoutOrNull(limitMs) { task.run(appContext) }
            if (confirm != null && ProbeResult.verdictOf(confirm) != Verdict.MISMATCH) {
                detail = "confirm-downgrade: first run was MISMATCH, immediate re-run was " +
                    "${ProbeResult.verdictOf(confirm)} (not reproduced, treated as flake)"
                values = confirm
                verdict = ProbeResult.verdictOf(confirm)
            }
        }
        if (verdict == Verdict.SINGLE && task.spec.category == Category.INTEGRITY) verdict = Verdict.INFO
        return ProbeResult(task.spec, values, verdict, detail)
    }

    suspend fun scanAll(concurrency: Int = defaultConcurrency()): List<ProbeResult> =
        scan(concurrency).toList()

    companion object {
        const val CONCURRENCY_FLOOR = 4
        const val TASK_TIMEOUT_MS = 8000L
        const val LATE_TIMEOUT_MS = 30_000L
        const val LATE_CONCURRENCY = 2
    }
}
