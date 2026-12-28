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

package ru.vd171.vdinfos.data

import android.content.Context
import android.content.res.Configuration
import android.os.Build
import android.os.LocaleList
import androidx.annotation.ChecksSdkIntAtLeast
import java.util.Locale

object LocaleManager {

    private const val PREFS = "vdinfos_prefs"
    private const val KEY_CHOSEN = "locale_chosen"
    private const val KEY_TAG = "locale_tag"

    @ChecksSdkIntAtLeast(api = 33)
    private val platformManaged = Build.VERSION.SDK_INT >= 33

    private fun prefs(ctx: Context) = ctx.getSharedPreferences(PREFS, Context.MODE_PRIVATE)

    private fun canonical(tag: String?): String =
        if (tag.isNullOrBlank()) "" else Locale.forLanguageTag(tag).toLanguageTag().substringBefore('-')

    private fun stored(ctx: Context): String = canonical(prefs(ctx).getString(KEY_TAG, ""))

    private fun platformLocales(ctx: Context): LocaleList =
        if (platformManaged) ctx.getSystemService(android.app.LocaleManager::class.java).applicationLocales
        else LocaleList.getEmptyLocaleList()

    private fun setPlatformLocale(ctx: Context, tag: String) {
        if (platformManaged) ctx.getSystemService(android.app.LocaleManager::class.java).applicationLocales =
            LocaleList.forLanguageTags(tag)
    }

    fun tag(ctx: Context): String =
        if (platformManaged) platformLocales(ctx).takeIf { !it.isEmpty }?.let { canonical(it[0].toLanguageTag()) }.orEmpty()
        else stored(ctx)

    fun handOverToPlatform(ctx: Context) {
        if (!platformManaged) return
        val tag = stored(ctx)
        if (tag.isBlank()) return
        if (platformLocales(ctx).isEmpty) setPlatformLocale(ctx, tag)
        prefs(ctx).edit().remove(KEY_TAG).apply()
    }

    fun chosen(ctx: Context): Boolean =
        prefs(ctx).getBoolean(KEY_CHOSEN, false)

    fun save(ctx: Context, tag: String) {
        val edit = prefs(ctx).edit().putBoolean(KEY_CHOSEN, true)
        if (!platformManaged) edit.putString(KEY_TAG, tag)
        edit.apply()
        setPlatformLocale(ctx, tag)
    }

    fun wrap(base: Context): Context {
        if (platformManaged) return base
        val tag = stored(base)
        if (tag.isBlank()) return base
        val locale = Locale.forLanguageTag(tag)
        Locale.setDefault(locale)
        val config = Configuration(base.resources.configuration)
        config.setLocale(locale)
        return base.createConfigurationContext(config)
    }

    val LANGUAGES: List<Pair<String, String>> = listOf(
        "en" to "English",
        "pt" to "Português",
        "es" to "Español",
        "it" to "Italiano",
        "de" to "Deutsch",
        "fr" to "Français",
        "ru" to "Русский",
        "uk" to "Українська",
        "id" to "Bahasa Indonesia",
        "tr" to "Türkçe",
        "pl" to "Polski",
        "nl" to "Nederlands",
        "sv" to "Svenska",
        "cs" to "Čeština",
        "vi" to "Tiếng Việt",
        "zh" to "中文",
        "ja" to "日本語",
        "ko" to "한국어",
        "fa" to "فارسی",
        "hi" to "हिन्दी",
        "ar" to "العربية",
        "th" to "ไทย",
    )
}
