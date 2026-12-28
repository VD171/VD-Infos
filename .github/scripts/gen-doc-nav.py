#!/usr/bin/env python3
# ======================================================================
#  VD docs  ::  canonical nav + footer generator (shared, idempotent)
#
#  Copyright (C) 2026  VD171
#  SPDX-License-Identifier: AGPL-3.0-or-later
#
#  Free software under the GNU Affero General Public License, version 3 or later;
#  see https://www.gnu.org/licenses/agpl-3.0.html
#
#  Site           : https://vd171.ru
#  Site           : https://vd.priv8.ru
#  Source         : https://github.com/VD171/VD-Infos
#  GitHub         : @VD171 https://github.com/VD171
#  XDA-Developers : @VD171 https://xdaforums.com/m/vd171.4699873/
#  Telegram       : @VD_Priv8 https://t.me/VD_Priv8
#  Channel        : @Priv8_VD https://t.me/Priv8_VD
#  Discord        : @VD.Priv8 https://discord.com/users/1296831918989639721
#  E-mail         : vd.priv8@pm.me
# ======================================================================
"""Maintain the `> **Languages:**` switcher and the attribution footer on
EVERY documentation page (content + governance + Home), the English source and
every translation, in place. Idempotent and sentinel-bounded.

Banner-aware: if a doc opens with an HTML-comment banner (`<!-- ... -->`), the
switcher is kept right after it, not on line 1. Works unchanged for docs with
no banner. The switcher lists only the languages whose file exists (no broken
links); a single-language doc gets no switcher. The footer link to
CONTRIBUTING.md is a real relative path to wherever that file lives.

Banner-stamping: the repo's authoritative banner is the leading HTML comment of
README.md (filled Source/license/XDA thread/contact chain). Every tracked .md
that lacks a leading banner gets it prepended, closing the ".md carries
the contact-chain banner" gap by tooling instead of by hand. Insert-only and
idempotent: a file that already opens with `<!-- -->` is left untouched.

    python3 .github/scripts/gen-doc-nav.py [repo_root]

Identical across all repos; per-repo differences are discovered from the
filesystem (docs/, root governance, module/etc/RECOVERY).
"""
import os, re, subprocess, sys

ROOT = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else os.getcwd()

LANGS = ["en", "ar", "cs", "de", "es", "fa", "fr", "hi", "id", "it", "ja", "ko", "nl", "pl", "pt", "ru", "sv", "th", "tr", "uk", "vi", "zh"]
ENDONYM = {"en": "English", "ar": "العربية", "cs": "Čeština", "de": "Deutsch", "es": "Español", "fa": "فارسی", "fr": "Français", "hi": "हिन्दी", "id": "Bahasa Indonesia", "it": "Italiano", "ja": "日本語", "ko": "한국어", "nl": "Nederlands", "pl": "Polski", "pt": "Português", "ru": "Русский", "sv": "Svenska", "th": "ไทย", "tr": "Türkçe", "uk": "Українська", "vi": "Tiếng Việt", "zh": "中文"}
FOOTER_TMPL = {"en": "_This documentation was generated with Claude (Anthropic) and is maintained by {MAINTAINER}. Corrections and improvements are welcome, see [CONTRIBUTING.md](%s)._", "ar": "_تم إنشاء هذا التوثيق باستخدام Claude (Anthropic) ويتولى صيانته {MAINTAINER}. التصحيحات والتحسينات مرحّب بها، راجع [CONTRIBUTING.md](%s)._", "cs": "_Tato dokumentace byla vytvořena pomocí Claude (Anthropic) a spravuje ji {MAINTAINER}. Opravy a vylepšení jsou vítány, viz [CONTRIBUTING.md](%s)._", "de": "_Diese Dokumentation wurde mit Claude (Anthropic) erstellt und wird von {MAINTAINER} gepflegt. Korrekturen und Verbesserungen sind willkommen, siehe [CONTRIBUTING.md](%s)._", "es": "_Esta documentación se generó con Claude (Anthropic) y la mantiene {MAINTAINER}. Las correcciones y mejoras son bienvenidas, consulta [CONTRIBUTING.md](%s)._", "fa": "_این مستندات با Claude (Anthropic) تولید شده و توسط {MAINTAINER} نگهداری می‌شود. اصلاحات و بهبودها خوش‌آمد است، به [CONTRIBUTING.md](%s) مراجعه کنید._", "fr": "_Cette documentation a été générée avec Claude (Anthropic) et est maintenue par {MAINTAINER}. Les corrections et améliorations sont les bienvenues, voir [CONTRIBUTING.md](%s)._", "hi": "_यह दस्तावेज़ Claude (Anthropic) से तैयार किया गया है और इसे {MAINTAINER} द्वारा अनुरक्षित किया जाता है। सुधार और संशोधन का स्वागत है, देखें [CONTRIBUTING.md](%s)।_", "id": "_Dokumentasi ini dibuat dengan Claude (Anthropic) dan dikelola oleh {MAINTAINER}. Koreksi dan perbaikan dipersilakan, lihat [CONTRIBUTING.md](%s)._", "it": "_Questa documentazione è stata generata con Claude (Anthropic) ed è gestita da {MAINTAINER}. Correzioni e miglioramenti sono benvenuti, vedi [CONTRIBUTING.md](%s)._", "ja": "_このドキュメントは Claude (Anthropic) で生成され、{MAINTAINER} によって保守されています。修正や改善を歓迎します。[CONTRIBUTING.md](%s) を参照してください。_", "ko": "_이 문서는 Claude (Anthropic)로 생성되었으며 {MAINTAINER}이 유지 관리합니다. 수정 및 개선을 환영합니다. [CONTRIBUTING.md](%s)를 참조하세요._", "nl": "_Deze documentatie is gegenereerd met Claude (Anthropic) en wordt onderhouden door {MAINTAINER}. Correcties en verbeteringen zijn welkom, zie [CONTRIBUTING.md](%s)._", "pl": "_Ta dokumentacja została wygenerowana za pomocą Claude (Anthropic) i jest utrzymywana przez {MAINTAINER}. Poprawki i ulepszenia są mile widziane, zobacz [CONTRIBUTING.md](%s)._", "pt": "_Esta documentação foi gerada com o Claude (Anthropic) e é mantida por {MAINTAINER}. Correções e melhorias são bem-vindas, veja [CONTRIBUTING.md](%s)._", "ru": "_Эта документация создана с помощью Claude (Anthropic) и поддерживается {MAINTAINER}. Исправления и улучшения приветствуются, см. [CONTRIBUTING.md](%s)._", "sv": "_Denna dokumentation genererades med Claude (Anthropic) och underhålls av {MAINTAINER}. Rättelser och förbättringar välkomnas, se [CONTRIBUTING.md](%s)._", "th": "_เอกสารนี้สร้างขึ้นด้วย Claude (Anthropic) และดูแลโดย {MAINTAINER} ยินดีรับการแก้ไขและการปรับปรุง ดู [CONTRIBUTING.md](%s)_", "tr": "_Bu belgeler Claude (Anthropic) ile oluşturulmuş olup {MAINTAINER} tarafından yürütülmektedir. Düzeltmeler ve iyileştirmeler memnuniyetle karşılanır, bkz. [CONTRIBUTING.md](%s)._", "uk": "_Ця документація створена за допомогою Claude (Anthropic) і підтримується {MAINTAINER}. Виправлення та покращення вітаються, див. [CONTRIBUTING.md](%s)._", "vi": "_Tài liệu này được tạo bằng Claude (Anthropic) và được duy trì bởi {MAINTAINER}. Chúng tôi hoan nghênh các chỉnh sửa và cải tiến, xem [CONTRIBUTING.md](%s)._", "zh": "_本文档由 Claude (Anthropic) 生成，并由 {MAINTAINER} 维护。欢迎修正和改进，请参阅 [CONTRIBUTING.md](%s)。_"}   # %s = relative link to CONTRIBUTING.md
FOOTER_MARK = "<!-- doc-footer -->"
ROOT_DOCS = ["CONTRIBUTING", "SECURITY", "CODE_OF_CONDUCT", "CHANGELOG"]
SKIP = {"_Sidebar", "Languages", "bug_report", "feature_request",
        "PULL_REQUEST_TEMPLATE"}


def discover():
    pages = {}
    docs = os.path.join(ROOT, "docs")
    if os.path.isdir(docs):
        for fn in os.listdir(docs):
            if fn.endswith(".md") and os.path.isfile(os.path.join(docs, fn)):
                base = fn[:-3]
                if base not in SKIP:
                    pages[base] = "docs"
    for d in ROOT_DOCS:
        if os.path.isfile(os.path.join(ROOT, d + ".md")):
            pages[d] = "."
    if os.path.isfile(os.path.join(ROOT, "module", "etc", "RECOVERY.md")):
        pages["RECOVERY"] = "module/etc"
    return pages


def en_path(doc, home):
    return (os.path.join(ROOT, doc + ".md") if home == "."
            else os.path.join(ROOT, home, doc + ".md"))


def tr_path(doc, lang):
    return os.path.join(ROOT, "docs", lang, doc + ".md")


def avail_langs(doc, home):
    out = []
    if os.path.isfile(en_path(doc, home)):
        out.append("en")
    for l in LANGS:
        if l != "en" and os.path.isfile(tr_path(doc, l)):
            out.append(l)
    return out


# ---- banner (optional HTML-comment block at the very top) --------------
def split_banner(text):
    """(banner, rest): banner is a leading <!-- ... --> block, else ''."""
    if text.lstrip("\n").startswith("<!--"):
        lead = len(text) - len(text.lstrip("\n"))
        end = text.find("-->", lead)
        if end != -1:
            end += 3
            return text[:end], text[end:]
    return "", text


# ---- banner stamping (prepend the repo's canonical banner) -------------
# Pruned by directory segment: vendored/third-party/i18n payloads and issue
# templates never carry our contact-chain banner.
BANNER_PRUNE_SEG = {"deps", "vendor", "third_party", ".docs", "xda", "lang",
                    "i18n", "node_modules", "build", "dist",
                    ".git", "META-INF", "ISSUE_TEMPLATE"}


def tracked_md():
    """Every tracked .md in the repo (the public tree, no gitignored strays)."""
    try:
        out = subprocess.run(["git", "-C", ROOT, "ls-files", "-z"],
                             capture_output=True, text=True, check=True).stdout
    except Exception:
        return []
    return [f for f in out.split("\0") if f.endswith(".md")]


def repo_banner():
    """README.md's leading <!-- --> block = the repo's authoritative banner.
    Returns '' when there is no README or its banner is not the full chain, so a
    repo without a canonical banner is never stamped with a wrong/empty one."""
    readme = os.path.join(ROOT, "README.md")
    if not os.path.isfile(readme):
        return ""
    banner, _ = split_banner(open(readme, encoding="utf-8").read())
    if banner and "SPDX-License-Identifier" in banner:
        return banner.rstrip("\n")
    return ""


_ACCOUNT = None
def doc_account():
    # Maintainer identity, read once from the repository's own README banner "GitHub : @<owner>" line
    # (the repo's github account, not the Copyright line, which on a fork also credits upstream). This
    # script names no account, so a copy vendored into any repository credits that repo's owner.
    global _ACCOUNT
    if _ACCOUNT is None:
        _readme = os.path.join(ROOT, "README.md")
        _banner = ""
        if os.path.isfile(_readme):
            _banner, _ = split_banner(open(_readme, encoding="utf-8").read())
        _m = re.search(r"GitHub\s*:\s*@(\S+)", _banner or "")
        _ACCOUNT = _m.group(1) if _m else ""
    return _ACCOUNT


def stamp_banners(banner):
    n = 0
    for rel in tracked_md():
        if any(s in BANNER_PRUNE_SEG or s.endswith("i18n") for s in rel.split("/")[:-1]):
            continue
        path = os.path.join(ROOT, rel)
        if not os.path.isfile(path):
            continue
        text = open(path, encoding="utf-8").read()
        if split_banner(text)[0]:          # already opens with a banner: leave it
            continue
        open(path, "w", encoding="utf-8").write(banner + "\n\n" + text.lstrip("\n"))
        n += 1
    return n


# ---- language switcher -------------------------------------------------
def _target(doc, home, cur, other):
    if other == "en":
        if cur == "en":
            return None
        if home == "docs":
            return "../%s.md" % doc
        if home == ".":
            return "../../%s.md" % doc
        return "../../%s/%s.md" % (home, doc)
    if cur == "en":
        if home == "docs":
            return "%s/%s.md" % (other, doc)
        if home == ".":
            return "docs/%s/%s.md" % (other, doc)
        return "../../docs/%s/%s.md" % (other, doc)
    return "../%s/%s.md" % (other, doc)


def nav_line(doc, home, cur, avail):
    order = [l for l in LANGS if l in avail]
    parts = [ENDONYM[l] if l == cur
             else "[%s](%s)" % (ENDONYM[l], _target(doc, home, cur, l))
             for l in order]
    return "> **Languages:** " + " · ".join(parts)


def strip_header(text):
    """Return (banner, body) with any leading switcher removed from body."""
    banner, rest = split_banner(text)
    r = rest.lstrip("\n")
    lines = r.split("\n")
    if lines and lines[0].startswith("> **Languages:**"):
        i = 1
        while i < len(lines) and lines[i].strip() == "":
            i += 1
        if i < len(lines) and lines[i].strip() == "---":
            i += 1
            while i < len(lines) and lines[i].strip() == "":
                i += 1
        return banner, "\n".join(lines[i:])
    return banner, r


# ---- footer ------------------------------------------------------------
def contrib_file(lang):
    if lang != "en":
        return os.path.join(ROOT, "docs", lang, "CONTRIBUTING.md")
    for c in (os.path.join(ROOT, "CONTRIBUTING.md"),
              os.path.join(ROOT, "docs", "CONTRIBUTING.md")):
        if os.path.isfile(c):
            return c
    return os.path.join(ROOT, "CONTRIBUTING.md")


def contrib_link(page_path, lang):
    return os.path.relpath(contrib_file(lang), os.path.dirname(page_path))


def strip_footer(text):
    i = text.find(FOOTER_MARK)
    if i != -1:
        text = text[:i]
    text = text.rstrip("\n")
    lines = text.split("\n")
    while lines and lines[-1].strip() == "":
        lines.pop()
    if lines:
        last = lines[-1].strip()
        if "CONTRIBUTING.md" in last and (
                (last.startswith("*") and last.endswith("*")) or
                (last.startswith("> _") and last.endswith("_")) or
                (last.startswith("> *") and last.endswith("*"))):
            lines.pop()
            while lines and lines[-1].strip() == "":
                lines.pop()
            if lines and lines[-1].strip() == "---":
                lines.pop()
    return "\n".join(lines).rstrip("\n")


# ---- passes ------------------------------------------------------------
def set_nav(path, doc, home, cur, avail):
    old = open(path, encoding="utf-8").read()
    banner, body = strip_header(old)
    body = body.lstrip("\n")
    nav = nav_line(doc, home, cur, avail)
    if banner:
        out = banner.rstrip("\n") + "\n\n" + nav + "\n\n---\n\n" + body
    else:
        out = nav + "\n\n---\n\n" + body
    if out != old:
        open(path, "w", encoding="utf-8").write(out)
        return 1
    return 0


def clear_nav(path):
    old = open(path, encoding="utf-8").read()
    banner, body = strip_header(old)
    body = body.lstrip("\n")
    out = (banner.rstrip("\n") + "\n\n" + body) if banner else body
    if out != old:
        open(path, "w", encoding="utf-8").write(out)
        return 1
    return 0


def set_footer(path, lang):
    old = open(path, encoding="utf-8").read()
    foot = (FOOTER_TMPL[lang] % contrib_link(path, lang)).replace("{MAINTAINER}", doc_account())
    out = strip_footer(old) + "\n\n" + FOOTER_MARK + "\n\n---\n\n> " + foot + "\n"
    if out != old:
        open(path, "w", encoding="utf-8").write(out)
        return 1
    return 0


def main():
    # 1) banner first, so the switcher pass below finds it and sits after it.
    banner = repo_banner()
    stamped = stamp_banners(banner) if banner else 0
    # 2) switcher + footer on the doc pages.
    nav = foot = 0
    for doc, home in sorted(discover().items()):
        avail = avail_langs(doc, home)
        for lang in avail:
            path = en_path(doc, home) if lang == "en" else tr_path(doc, lang)
            if len(avail) > 1:
                nav += set_nav(path, doc, home, lang, avail)
            else:
                nav += clear_nav(path)
            foot += set_footer(path, lang)
    print("gen-doc-nav: %d banner(s), %d switcher(s), %d footer(s) updated"
          % (stamped, nav, foot), file=sys.stderr)
    if not banner:
        print("gen-doc-nav: WARNING no README.md contact-chain banner found; "
              "banner stamping skipped", file=sys.stderr)


if __name__ == "__main__":
    main()
