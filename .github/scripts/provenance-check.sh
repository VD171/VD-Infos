#!/bin/sh
# ======================================================================
#  {MODULE}  ::  provenance-check.sh
#  Build-time guardian: every bundled, pre-compiled binary must have a
#  PROVENANCE.json beside it that names it (STANDARDS 8, HARD).
#
#  Copyright (C) 2026  VD171
#  SPDX-License-Identifier: Apache-2.0
#
#  Licensed under the Apache License, Version 2.0; you may obtain a copy at
#  http://www.apache.org/licenses/LICENSE-2.0
#
#  Site           : https://vd171.ru
#  Site           : https://vd.priv8.ru
#  Site           : https://vd171.github.io/VD-Modules/
#  Source         : https://github.com/VD171/{REPO}
#  GitHub         : @VD171 https://github.com/VD171
#  XDA-Developers : @VD171 https://xdaforums.com/m/vd171.4699873/
#  XDA thread     : {XDA_THREAD}
#  Telegram       : @VD_Priv8 https://t.me/VD_Priv8
#  Channel        : @Priv8_VD https://t.me/Priv8_VD
#  Discord        : @VD.Priv8 https://discord.com/users/1296831918989639721
#  E-mail         : vd.priv8@pm.me
#  Vendored from the canonical toolkit; the host module fills the contact chain and keeps
#  its own license and product banner.
# ======================================================================
#
# provenance-check, every bundled pre-compiled binary must ship a PROVENANCE.json beside it (source,
# version, build flags, how to reproduce) and be NAMED in it (STANDARDS.md §8, HARD). A binary with no
# provenance is an un-auditable blob. This guards the auditability requirement at build/CI.
#
# A "bundled binary" = a regular file under an ABI dir (bin/<abi>/ or lib/<abi>/, the 4 ABIs), excluding
# its own `.sha256` companion, `.gitkeep` placeholders and `PROVENANCE.json` itself. For each such file:
#   1) a PROVENANCE.json must exist in the SAME directory, and
#   2) the binary's basename must appear in that PROVENANCE.json (listed under binaries[].file).
# The name test uses a plain substring (no jq on-device / minimal CI), which is conservative: it never
# false-fails a correctly listed binary.
#
# A module that bundles NO binary passes cleanly (nothing to audit), unlike abi-lint, this does not
# require binaries to exist.
#
# Usage: provenance-check.sh <module-root> [...]   (default: .)
# Exit: 0 every bundled binary has naming provenance, 1 a binary is missing it, 2 bad usage.
set -u

if [ "${1:-}" = "--self-test" ]; then
	# A bundled bin/<abi>/ binary needs a PROVENANCE.json beside it that NAMES it; missing or not-named
	# must FAIL, a tree with no binary passes (nothing to audit). Travels with the vendored copy.
	st=$(mktemp -d)
	mkdir -p "$st/good/bin/arm64-v8a" "$st/nomani/bin/x86" "$st/unnamed/bin/x86_64" "$st/empty/docs"
	printf 'ELF\n' > "$st/good/bin/arm64-v8a/curl"
	printf '{ "binaries": [ { "file": "curl" } ] }\n' > "$st/good/bin/arm64-v8a/PROVENANCE.json"
	printf 'ELF\n' > "$st/nomani/bin/x86/curl"
	printf 'ELF\n' > "$st/unnamed/bin/x86_64/curl"
	printf '{ "binaries": [ { "file": "other" } ] }\n' > "$st/unnamed/bin/x86_64/PROVENANCE.json"
	printf 'x\n' > "$st/empty/docs/README.md"
	"$0" "$st/good"    >/dev/null 2>&1 && _ok=0 || _ok=$?
	"$0" "$st/nomani"  >/dev/null 2>&1 && _nm=0 || _nm=$?
	"$0" "$st/unnamed" >/dev/null 2>&1 && _un=0 || _un=$?
	"$0" "$st/empty"   >/dev/null 2>&1 && _em=0 || _em=$?
	rm -rf "$st"
	if [ "${_ok:-9}" = 0 ] && [ "${_nm:-9}" = 1 ] && [ "${_un:-9}" = 1 ] && [ "${_em:-9}" = 0 ]; then
		echo "SELF-TEST OK: named-provenance passes; missing and not-named FAIL; no-binary tree passes"; exit 0
	fi
	echo "SELF-TEST FAIL: ok=$_ok(0) nomani=$_nm(1) unnamed=$_un(1) empty=$_em(0)"; exit 1
fi

ABIS='armeabi-v7a arm64-v8a x86 x86_64'
[ "$#" -gt 0 ] || set -- .

rc=0
found=0
tmp=$(mktemp)
trap 'rm -f "$tmp"' EXIT INT TERM

for root; do
	if [ ! -d "$root" ]; then
		echo "provenance-check: not a directory: $root" >&2
		rc=2
		continue
	fi
	# every ABI dir anywhere under root (build/vcs dirs pruned)
	: > "$tmp"
	for a in $ABIS; do
		find "$root" \( -name .git -o -name build -o -name .cxx -o -name .gradle -o -name node_modules \) -prune \
			-o -type d -name "$a" -print 2>/dev/null >> "$tmp"
	done
	while IFS= read -r d; do
		[ -n "$d" ] || continue
		prov="$d/PROVENANCE.json"
		for bin in "$d"/*; do
			[ -f "$bin" ] || continue
			case "$bin" in
			*.sha256|*/.gitkeep|*/PROVENANCE.json) continue ;;
			esac
			found=1
			base=$(basename "$bin")
			# Match the filename as a WHOLE token, not a substring: a binary "ssl" must NOT be satisfied
			# by a PROVENANCE that only names "openssl". Escape regex metachars, then require a non-
			# filename-char (or line edge) on both sides.
			base_re=$(printf '%s' "$base" | sed 's/[][\.*^$]/\\&/g')
			if [ ! -f "$prov" ]; then
				echo "FAIL  $bin -> no PROVENANCE.json beside it" >&2
				rc=1
			elif ! grep -qE "(^|[^[:alnum:]._-])$base_re([^[:alnum:]._-]|$)" "$prov" 2>/dev/null; then
				echo "FAIL  $bin -> PROVENANCE.json exists but does not name '$base'" >&2
				rc=1
			else
				echo "ok    $bin (provenance present and names it)"
			fi
		done
	done < "$tmp"
done

if [ "$rc" = 0 ] && [ "$found" = 0 ]; then
	echo "provenance-check: no bundled binary under: $* (nothing to audit)" >&2
elif [ "$rc" = 0 ]; then
	echo "provenance-check: every bundled binary has naming provenance" >&2
elif [ "$rc" = 1 ]; then
	echo "provenance-check: a bundled binary is missing PROVENANCE.json (add one per STANDARDS 8)" >&2
fi
exit "$rc"
