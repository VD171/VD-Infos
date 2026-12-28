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

import android.accounts.AccountManager
import android.annotation.SuppressLint
import android.app.ActivityManager
import android.content.Context
import android.content.pm.ApplicationInfo
import android.content.pm.PackageManager
import android.content.res.Resources
import android.hardware.Sensor
import android.hardware.SensorManager
import android.media.MediaDrm
import android.os.Build
import android.provider.CallLog
import android.webkit.WebSettings
import android.webkit.WebView
import ru.vd171.vdinfos.R
import ru.vd171.vdinfos.core.model.Category
import ru.vd171.vdinfos.core.model.Sentinels
import ru.vd171.vdinfos.engine.ProbeTask
import java.io.File
import java.util.UUID

@SuppressLint("HardwareIds", "MissingPermission")
object SystemExtraProbes {

    fun tasks(ctx: Context): List<ProbeTask> = buildList {

        add(probe("sys:selinux", ctx.getString(R.string.t_selinux_enforce), Category.SECURITY, listOf(
            jm("read /sys/fs/selinux/enforce") { File("/sys/fs/selinux/enforce").readText().trim() },
            nm("open/read /sys/fs/selinux/enforce") { NativeBridge.readFileOrReason("/sys/fs/selinux/enforce", 8)?.trim() },
            smr("cat /sys/fs/selinux/enforce", "cat /sys/fs/selinux/enforce"),
            smr("getenforce | sed -e 's/^Enforcing$/1/' -e 's/^Permissive$/0/'", "getenforce"),
        ) + propTrio("ro.boot.selinux", compare = false)))

        add(jprobe("sys:accounts", ctx.getString(R.string.t_accounts), Category.ACCOUNTS, sensitive = true,
            source = "AccountManager.getAccounts()") { c ->
            AccountManager.get(c).accounts.joinToString("\n") { "${it.type}: ${it.name}" }.ifEmpty { null }
        })

        add(jprobe("sys:calllog", ctx.getString(R.string.t_call_log_entries), Category.ACCOUNTS, sensitive = true,
            source = "CallLog.Calls query count") { c ->
            c.contentResolver.query(CallLog.Calls.CONTENT_URI, null, null, null, null)?.use { it.count.toString() }
        })

        val meuUser = android.os.Process.myUid() / 100000
        val contaPacotes = "p=\$(/system/bin/pm list packages --user $meuUser 2>&1); " +
            "n=\$(printf '%s\\n' \"\$p\" | grep -c '^package:'); " +
            "if [ \"\$n\" -gt 0 ]; then echo \"\$n\"; else echo ${Sentinels.RESTRICTED}; fi"
        val fontePacotes = "pm list packages --user $meuUser | count"
        add(probe("pkg:installed_count", ctx.getString(R.string.t_installed_packages), Category.PACKAGES, listOf(
            jm("PackageManager.getInstalledPackages().size") { c ->
                c.packageManager.getInstalledPackages(0).size.toString()
            },
            smr(contaPacotes, fontePacotes),
        )))
        add(probe("pkg:apps_count", ctx.getString(R.string.t_installed_applications), Category.PACKAGES, listOf(
            jm("PackageManager.getInstalledApplications().size, plus system packages without code") { c ->
                val listed = c.packageManager.getInstalledApplications(0).map { it.packageName }.toHashSet()
                val codeless = c.packageManager.getInstalledPackages(0).count { p ->
                    val flags = p.applicationInfo?.flags ?: ApplicationInfo.FLAG_SYSTEM
                    p.packageName !in listed && flags and ApplicationInfo.FLAG_SYSTEM != 0 && flags and ApplicationInfo.FLAG_HAS_CODE == 0
                }
                (listed.size + codeless).toString()
            },
            smr(contaPacotes, fontePacotes),
        )))
        val nomesPm = "p=\$(/system/bin/pm list packages --user $meuUser 2>&1); " +
            "if printf '%s\\n' \"\$p\" | grep -q '^package:'; then printf '%s\\n' \"\$p\" | sed -n 's/^package://p'; " +
            "else echo __PM_UNAVAILABLE__; fi"
        add(jprobe("pkg:installed_diff", ctx.getString(R.string.t_installed_packages_diff), Category.PACKAGES,
            source = "getInstalledPackages() ⊖ pm list packages") { c ->
            diffLenses(c.packageManager.getInstalledPackages(0).map { it.packageName }, nomesPm)
        })
        add(jprobe("pkg:apps_diff", ctx.getString(R.string.t_installed_applications_diff), Category.PACKAGES,
            source = "getInstalledApplications() ⊖ pm list packages") { c ->
            diffLenses(c.packageManager.getInstalledApplications(0).map { it.packageName }, nomesPm)
        })
        add(probe("pkg:changed_ghost", ctx.getString(R.string.t_pkg_changed_ghost), Category.PACKAGES, listOf(
            jm("packages changed this boot but absent from getInstalledPackages now (info: uninstall or hidden-after-change)", compare = false) { c ->
                val pm = c.packageManager
                val changed = runCatching { pm.getChangedPackages(0)?.packageNames }.getOrNull()
                    ?: return@jm Sentinels.RESTRICTED
                val installed = runCatching { pm.getInstalledPackages(0).map { it.packageName }.toHashSet() }.getOrNull() ?: hashSetOf()
                val ghost = changed.distinct().filter { it !in installed && it != c.packageName }
                if (ghost.isEmpty()) "none" else "CHANGED-ABSENT(${ghost.size}): ${ghost.take(6).joinToString(",")}"
            },
        )))
        add(jprobe("pkg:installer", ctx.getString(R.string.t_this_app_installer), Category.PACKAGES,
            source = "PackageManager.getInstallerPackageName") { c ->
            @Suppress("DEPRECATION") c.packageManager.getInstallerPackageName(c.packageName)
        })
        add(jprobe("pkg:self_signature", ctx.getString(R.string.t_this_app_signing_sha_256), Category.PACKAGES,
            source = "PackageManager signatures + SHA-256") { c ->
            @Suppress("PackageManagerGetSignatures", "DEPRECATION")
            val pi = c.packageManager.getPackageInfo(c.packageName, android.content.pm.PackageManager.GET_SIGNATURES)
            val sig = pi.signatures?.firstOrNull()?.toByteArray() ?: return@jprobe null
            val d = java.security.MessageDigest.getInstance("SHA-256").digest(sig)
            d.joinToString(":") { b -> "%02X".format(b) } +
                (AssetData.certLabel(c, d.joinToString("") { b -> "%02x".format(b) })?.let { " [$it]" } ?: "")
        })

        add(jprobe("hw:sensor_count", ctx.getString(R.string.t_sensor_count), Category.SENSORS,
            source = "SensorManager.getSensorList(TYPE_ALL).size") { c ->
            (c.getSystemService(Context.SENSOR_SERVICE) as SensorManager).getSensorList(-1).size.toString()
        })
        add(jprobe("hw:sensors", ctx.getString(R.string.t_sensors), Category.SENSORS,
            source = "SensorManager.getSensorList(TYPE_ALL)") { c ->
            (c.getSystemService(Context.SENSOR_SERVICE) as SensorManager).getSensorList(-1)
                .joinToString("\n") { "${it.name} (${it.vendor})" }
        })

        add(jprobe("hw:display", ctx.getString(R.string.t_display_metrics), Category.DISPLAY,
            source = "Resources.displayMetrics") { c ->
            val m = c.resources.displayMetrics
            "${m.widthPixels}x${m.heightPixels} ${m.densityDpi}dpi density=${m.density}"
        })

        add(jprobe("media:drm_id", ctx.getString(R.string.t_widevine_device_id), Category.MEDIA, sensitive = true,
            source = "MediaDrm(WIDEVINE).getPropertyByteArray(deviceUniqueId)") {
            val widevine = UUID(-0x121074568629b532L, -0x5c37d8232ae2de13L)
            val drm = MediaDrm(widevine)
            try {
                val id = drm.getPropertyByteArray(MediaDrm.PROPERTY_DEVICE_UNIQUE_ID)
                android.util.Base64.encodeToString(id, android.util.Base64.NO_WRAP)
            } finally { if (Build.VERSION.SDK_INT >= 28) drm.close() else @Suppress("DEPRECATION") drm.release() }
        })
        add(jprobe("media:drm_vendor", ctx.getString(R.string.t_widevine_vendor_version), Category.MEDIA,
            source = "MediaDrm(WIDEVINE) vendor+version") {
            val widevine = UUID(-0x121074568629b532L, -0x5c37d8232ae2de13L)
            val drm = MediaDrm(widevine)
            try {
                drm.getPropertyString("vendor") + " / " + drm.getPropertyString("version")
            } finally { if (Build.VERSION.SDK_INT >= 28) drm.close() else @Suppress("DEPRECATION") drm.release() }
        })
        add(probe("media:widevine_sentinel", ctx.getString(R.string.t_widevine_sentinel), Category.MEDIA, listOf(
            jm("expected: a genuine Widevine identity, not the L1 + sentinel systemId placeholder") { "genuine" },
            jm("Widevine securityLevel L1 with sentinel systemId 2147483647 (spoofed-L1 placeholder)") {
                val widevine = UUID(-0x121074568629b532L, -0x5c37d8232ae2de13L)
                val drm = runCatching { MediaDrm(widevine) }.getOrNull() ?: return@jm Sentinels.RESTRICTED
                try {
                    val level = runCatching { drm.getPropertyString("securityLevel") }.getOrNull()
                    val sysId = runCatching { drm.getPropertyString("systemId") }.getOrNull()
                    if (level == "L1" && sysId == "2147483647") "SENTINEL (spoofed L1, systemId=2147483647)" else "genuine"
                } finally { if (Build.VERSION.SDK_INT >= 28) drm.close() else @Suppress("DEPRECATION") drm.release() }
            },
            jm("detail", compare = false) {
                val widevine = UUID(-0x121074568629b532L, -0x5c37d8232ae2de13L)
                val drm = runCatching { MediaDrm(widevine) }.getOrNull() ?: return@jm Sentinels.RESTRICTED
                try {
                    "level=${runCatching { drm.getPropertyString("securityLevel") }.getOrNull()} systemId=${runCatching { drm.getPropertyString("systemId") }.getOrNull()}"
                } finally { if (Build.VERSION.SDK_INT >= 28) drm.close() else @Suppress("DEPRECATION") drm.release() }
            },
        ), solution = ctx.getString(R.string.sol_boot)))

        add(jprobe("web:ua_webview", ctx.getString(R.string.t_webview_user_agent), Category.WEBVIEW,
            source = "WebSettings.getDefaultUserAgent") { c -> WebSettings.getDefaultUserAgent(c) })
        add(jprobe("web:ua_http", ctx.getString(R.string.t_http_agent), Category.WEBVIEW,
            source = "System.getProperty(http.agent)") { System.getProperty("http.agent") })
        add(jprobe("web:package", ctx.getString(R.string.t_webview_provider), Category.WEBVIEW,
            source = "WebView.getCurrentWebViewPackage()") {
            WebView.getCurrentWebViewPackage()?.let { "${it.packageName} ${it.versionName}" }
        })


        add(probe("hw:cpu_cores", ctx.getString(R.string.t_cpu_cores), Category.HARDWARE, listOf(
            jm("Os.sysconf(_SC_NPROCESSORS_CONF)") {
                android.system.Os.sysconf(android.system.OsConstants._SC_NPROCESSORS_CONF).toString()
            },
            sm("awk -F- '{ print $2 + 1 }' /sys/devices/system/cpu/present", "/sys/devices/system/cpu/present"),
            jm("Runtime.availableProcessors()", compare = false) { Runtime.getRuntime().availableProcessors().toString() },
            jm("Os.sysconf(_SC_NPROCESSORS_ONLN)", compare = false) {
                android.system.Os.sysconf(android.system.OsConstants._SC_NPROCESSORS_ONLN).toString()
            },
            sm("nproc", "nproc (online/affinity of this process)", compare = false),
        )))
        add(probe("hw:cpuinfo", ctx.getString(R.string.t_cpuinfo), Category.HARDWARE, listOf(
            jm("read /proc/cpuinfo") {
                File("/proc/cpuinfo").readText().lineSequence().filterNot { it.startsWith("Processor") }
                    .joinToString("\n").trim()
            },
            sm("cat /proc/cpuinfo | grep -v '^Processor'", "cat /proc/cpuinfo"),
        )))

        add(jprobe("hw:mem_total", ctx.getString(R.string.t_total_ram_bytes), Category.HARDWARE,
            source = "ActivityManager.MemoryInfo.totalMem") { c ->
            val mi = ActivityManager.MemoryInfo()
            (c.getSystemService(Context.ACTIVITY_SERVICE) as ActivityManager).getMemoryInfo(mi)
            mi.totalMem.toString()
        })
        add(probe("hw:meminfo", ctx.getString(R.string.t_meminfo), Category.HARDWARE, listOf(
            jm("read /proc/meminfo", compare = false) { File("/proc/meminfo").readText().trim() },
            nm("open/read /proc/meminfo", compare = false) { NativeBridge.readFileOrReason("/proc/meminfo")?.trim() },
            sm("cat /proc/meminfo", "cat /proc/meminfo", compare = false),
        )))
        add(probe("hw:mem_total_kb", ctx.getString(R.string.t_mem_total_kb), Category.HARDWARE, listOf(
            jm("MemoryInfo.totalMem / 1024") { c ->
                val am = c.getSystemService(Context.ACTIVITY_SERVICE) as android.app.ActivityManager
                val mi = android.app.ActivityManager.MemoryInfo(); am.getMemoryInfo(mi)
                (mi.totalMem / 1024).toString()
            },
            jm("/proc/meminfo MemTotal") {
                File("/proc/meminfo").readLines().firstOrNull { it.startsWith("MemTotal") }
                    ?.filter { ch -> ch.isDigit() }
            },
            nm("open/read /proc/meminfo MemTotal") {
                NativeBridge.readFileOrReason("/proc/meminfo")
                    ?.lineSequence()?.firstOrNull { it.startsWith("MemTotal") }
                    ?.filter { ch -> ch.isDigit() }
            },
            sm("awk '/^MemTotal/{print $2}' /proc/meminfo", "MemTotal"),
        ), note = null))

        add(probe("emu:test_harness", ctx.getString(R.string.t_test_harness), Category.INTEGRITY, listOf(
            jm("ActivityManager.isRunningInTestHarness()") {
                @Suppress("DEPRECATION") android.app.ActivityManager.isRunningInTestHarness().toString()
            },
        ) + propTrio("ro.test_harness", map = { it ?: "false" })))
        add(probe("emu:user_test_harness", ctx.getString(R.string.t_user_test_harness), Category.INTEGRITY, listOf(
            jm("ActivityManager.isRunningInUserTestHarness()") {
                if (Build.VERSION.SDK_INT >= 33) android.app.ActivityManager.isRunningInUserTestHarness().toString() else null
            },
        )))
        add(probe("emu:monkey", ctx.getString(R.string.t_user_a_monkey), Category.INTEGRITY, listOf(
            jm("ActivityManager.isUserAMonkey()") { android.app.ActivityManager.isUserAMonkey().toString() },
        )))
        add(probe("emu:vulkan_device", ctx.getString(R.string.t_vulkan_device), Category.HARDWARE, listOf(
            jm("expected: a real device exposes at least one hardware (non-CPU) Vulkan physical device") { "clean" },
            nm("dlopen libvulkan, vkEnumeratePhysicalDevices, classify VkPhysicalDeviceProperties.deviceType") {
                val d = NativeBridge.vulkanDevice() ?: return@nm Sentinels.RESTRICTED
                if (d.startsWith("no-vulkan") || d.startsWith("no-device")) return@nm Sentinels.RESTRICTED
                val gpu = Regex("""gpu=(\d+)""").find(d)?.groupValues?.get(1)?.toIntOrNull() ?: 0
                val cpu = Regex("""cpu=(\d+)""").find(d)?.groupValues?.get(1)?.toIntOrNull() ?: 0
                val other = Regex("""other=(\d+)""").find(d)?.groupValues?.get(1)?.toIntOrNull() ?: 0
                when {
                    gpu > 0 -> "clean"
                    cpu > 0 && other == 0 -> "LEAK Vulkan enumerates only CPU-type physical device(s) ($d): a software rasterizer (SwiftShader/lavapipe class) backs the GPU surface = emulator or cloud-phone"
                    else -> Sentinels.RESTRICTED
                }
            },
            nm("Vulkan physical device digest", compare = false) { NativeBridge.vulkanDevice() ?: Sentinels.RESTRICTED },
        )))
        add(probe("coherence:first_api_le_sdk", ctx.getString(R.string.t_coherence_first_api_le_sdk), Category.INTEGRITY, listOf(
            jm("expected: the initial API level is not newer than the running SDK (a device cannot ship with an API newer than it now runs)") { "clean" },
            jm("ro.product.first_api_level / ro.board.first_api_level vs Build.VERSION.SDK_INT") {
                val sdk = Build.VERSION.SDK_INT
                if (sdk < 23) return@jm Sentinels.RESTRICTED
                val fa = (NativeBridge.sysprop("ro.product.first_api_level")
                    ?: NativeBridge.sysprop("ro.board.first_api_level"))?.toIntOrNull() ?: 0
                if (fa <= 0) return@jm Sentinels.RESTRICTED
                val newest = if (Build.VERSION.PREVIEW_SDK_INT > 0) sdk + 1 else sdk
                if (fa > newest) "LEAK first_api_level=$fa > SDK_INT=$sdk: the initial API level is newer than the running SDK (fabricated first_api_level)"
                else "clean"
            },
        )))
        add(probe("sensor:feature_default_desync", ctx.getString(R.string.t_sensor_feature_default_desync), Category.INTEGRITY, listOf(
            jm("expected: every declared non-permission-gated sensor feature has a sensor behind it") { "coherent" },
            jm("hasSystemFeature(sensor) vs an empty SensorManager.getSensorList(type)") { c ->
                val sm = c.getSystemService(Context.SENSOR_SERVICE) as? SensorManager ?: return@jm Sentinels.RESTRICTED
                val pm = c.packageManager
                val checks = listOf(
                    Triple("barometer", PackageManager.FEATURE_SENSOR_BAROMETER, Sensor.TYPE_PRESSURE),
                    Triple("gyroscope", PackageManager.FEATURE_SENSOR_GYROSCOPE, Sensor.TYPE_GYROSCOPE),
                    Triple("compass", PackageManager.FEATURE_SENSOR_COMPASS, Sensor.TYPE_MAGNETIC_FIELD),
                    Triple("light", PackageManager.FEATURE_SENSOR_LIGHT, Sensor.TYPE_LIGHT),
                    Triple("proximity", PackageManager.FEATURE_SENSOR_PROXIMITY, Sensor.TYPE_PROXIMITY),
                )
                val desync = checks.mapNotNull { (name, feat, type) ->
                    if (pm.hasSystemFeature(feat) && sm.getSensorList(type).isEmpty()) name else null
                }
                if (desync.isEmpty()) "coherent"
                else "DESYNC declared sensor feature(s) with no sensor behind it: ${desync.joinToString(",")} = feature flag advertised without the HAL (emulator or cloud-phone)"
            },
        )))
        add(probe("hw:low_ram", ctx.getString(R.string.t_low_ram_device), Category.HARDWARE, listOf(
            jm("ActivityManager.isLowRamDevice()") { c ->
                (c.getSystemService(Context.ACTIVITY_SERVICE) as android.app.ActivityManager).isLowRamDevice.toString()
            },
        ) + propTrio("ro.config.low_ram")))

        for (v in AssetData.packages(ctx, "env_vars")) {
            add(probe("env:$v", ctx.getString(R.string.t_env, v), Category.SYSTEM, listOf(
                jm("System.getenv($v)") { System.getenv(v) },
                jm("Os.getenv($v)") { android.system.Os.getenv(v) },
                sm("echo \$$v", "echo \$$v"),
                nsm("echo \$$v", "popen: echo \$$v"),
            )))
        }

        add(probe("sys:locale", ctx.getString(R.string.t_locale), Category.LOCALE, listOf(
            jm("system locale (LocaleManager.systemLocales, Resources.getSystem() before API 33)") { c ->
                if (Build.VERSION.SDK_INT >= 33) c.getSystemService(android.app.LocaleManager::class.java).systemLocales
                    .takeIf { !it.isEmpty }?.get(0)?.toLanguageTag()
                else Resources.getSystem().configuration.locales
                    .takeIf { !it.isEmpty }?.get(0)?.toLanguageTag()
            },
        ) + propTrio("persist.sys.locale")))
    }

    private fun diffLenses(jvm: List<String>, pmCmd: String): String {
        val jvmSet = jvm.toSortedSet()
        val out = Exec.run(pmCmd, timeoutMs = 8000, cap = 400000)
            ?: return Sentinels.RESTRICTED
        if (out.isBlank() || out.contains("__PM_UNAVAILABLE__")) return Sentinels.RESTRICTED
        val pmSet = out.lineSequence().map { it.trim() }.filter { it.isNotEmpty() }.toSortedSet()
        val onlyJvm = (jvmSet - pmSet)
        val onlyPm = (pmSet - jvmSet)
        if (onlyJvm.isEmpty() && onlyPm.isEmpty()) return Sentinels.NONE
        return buildString {
            if (onlyJvm.isNotEmpty()) append("JVM → pm (${onlyJvm.size}):\n")
                .append(onlyJvm.joinToString("\n"))
            if (onlyPm.isNotEmpty()) {
                if (isNotEmpty()) append("\n")
                append("pm → JVM (${onlyPm.size}):\n").append(onlyPm.joinToString("\n"))
            }
        }
    }
}
