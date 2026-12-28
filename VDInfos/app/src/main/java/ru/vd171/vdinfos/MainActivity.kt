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

package ru.vd171.vdinfos

import android.content.Context
import android.os.Build
import android.os.Bundle
import android.os.Handler
import android.os.Looper
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.activity.enableEdgeToEdge
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.remember
import androidx.compose.runtime.setValue
import ru.vd171.vdinfos.data.CrashReporter
import ru.vd171.vdinfos.data.LocaleManager
import ru.vd171.vdinfos.data.UsageAccess
import ru.vd171.vdinfos.ui.HomeScreen
import ru.vd171.vdinfos.ui.components.CrashDialog
import ru.vd171.vdinfos.ui.components.LanguageDialog
import ru.vd171.vdinfos.ui.components.UsageAccessDialog
import ru.vd171.vdinfos.ui.theme.VdInfosTheme

class MainActivity : ComponentActivity() {

    private val idleFinish = Runnable { finishAndRemoveTask() }

    private val needUsageAccess = mutableStateOf(false)

    override fun attachBaseContext(newBase: Context) {
        super.attachBaseContext(LocaleManager.wrap(newBase))
    }

    override fun onStart() {
        super.onStart()
        idleHandler.removeCallbacksAndMessages(null)
    }

    override fun onStop() {
        super.onStop()
        if (!isChangingConfigurations) idleHandler.postDelayed(idleFinish, IDLE_FINISH_MS)
    }

    override fun onResume() {
        super.onResume()
        needUsageAccess.value = !UsageAccess.granted(this)
    }

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        val locales = resources.configuration.locales.toLanguageTags()
        if (shownLocales != null && shownLocales != locales) viewModelStore.clear()
        shownLocales = locales
        ru.vd171.vdinfos.probe.FlagSecureState.measure(window)
        enableEdgeToEdge()
        setContent {
            VdInfosTheme {
                HomeScreen()
                var showLang by remember { mutableStateOf(!LocaleManager.chosen(this)) }
                if (showLang) {
                    LanguageDialog(current = LocaleManager.tag(this)) { tag ->
                        val changed = tag != LocaleManager.tag(this)
                        LocaleManager.save(this, tag)
                        showLang = false
                        if (changed && Build.VERSION.SDK_INT < 33) recreate()
                    }
                }
                var crash by remember { mutableStateOf(CrashReporter.consume(this)) }
                crash?.let { report ->
                    CrashDialog(report) { crash = null }
                }
                if (needUsageAccess.value && !showLang && crash == null) {
                    UsageAccessDialog(
                        onOpenSettings = {
                            runCatching { startActivity(UsageAccess.settingsIntent()) }
                            needUsageAccess.value = false
                        },
                        onDismiss = { needUsageAccess.value = false },
                    )
                }
            }
        }
    }

    companion object {
        private var shownLocales: String? = null
        private const val IDLE_FINISH_MS = 3 * 60 * 1000L
        private val idleHandler = Handler(Looper.getMainLooper())
    }
}
