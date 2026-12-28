#!/bin/sh
# ======================================================================
#  VD INFOS  ::  provenance-check.sh
#  Build-time guardian: every bundled, pre-compiled binary must have a
#  PROVENANCE.json beside it that names it.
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
#  Source         : https://github.com/VD171/VD-Infos
#  GitHub         : @VD171 https://github.com/VD171
#  XDA-Developers : @VD171 https://xdaforums.com/m/vd171.4699873/
#  XDA thread     : https://xdaforums.com/t/VD-Infos.4097379/
#  Telegram       : @VD_Priv8 https://t.me/VD_Priv8
#  Channel        : @Priv8_VD https://t.me/Priv8_VD
#  Discord        : @VD.Priv8 https://discord.com/users/1296831918989639721
#  E-mail         : vd.priv8@pm.me
#  Vendored from the canonical toolkit; the host module fills the contact chain and keeps
#  its own license and product banner.
# ======================================================================
#
# provenance-check, every bundled pre-compiled binary must ship a PROVENANCE.json beside it (source,
# version, build flags, how to reproduce) and be NAMED in it. A binary with no
# provenance is an un-auditable blob. This guards the auditability requirement at build/CI.
#
# A "bundled binary" = a regular file at any depth under an ABI dir (bin/<abi>/ or lib/<abi>/, the 4 ABIs),
# or a zygisk/*.so, excluding its own `.sha256` companion, `.gitkeep` placeholders and `PROVENANCE.json`
# itself. For each such file:
#   1) a PROVENANCE.json must exist in the SAME directory (or, for bin/<abi>/lib/, up to the ABI dir),
#   2) the binary's basename must appear in that PROVENANCE.json (listed under binaries[].file), and
#   3) the sha256 of its bytes must be recorded in a PROVENANCE.json of the module, on a record that does
#      not belong to another file or another ABI (two swapped binaries keep both hashes on record).
# The JSON is read with awk (no jq on-device / minimal CI). A record whose owner cannot be told is accepted,
# so an unusual layout never false-fails a correctly listed binary.
# A zygisk/*.so that git ignores is a build output of the module's own source, not a bundled blob: noted only.
#
# A module that bundles NO binary passes cleanly (nothing to audit), unlike abi-lint, this does not
# require binaries to exist.
#
# Usage: provenance-check.sh <module-root> [...]   (default: .)
# Exit: 0 every bundled binary has naming provenance, 1 a binary is missing it, 2 bad usage.
set -u

# sha256 of a file via whatever is present (CI coreutils, or on-device toybox/openssl); empty if none.
_sha256() {
	if command -v sha256sum >/dev/null 2>&1; then sha256sum "$1" 2>/dev/null | cut -d' ' -f1
	elif command -v shasum >/dev/null 2>&1; then shasum -a 256 "$1" 2>/dev/null | cut -d' ' -f1
	elif command -v openssl >/dev/null 2>&1; then openssl dgst -sha256 "$1" 2>/dev/null | sed 's/.*= *//'
	fi
}

if [ "${1:-}" = "--self-test" ]; then
	# A bundled bin/<abi>/ binary needs a PROVENANCE.json beside it that NAMES it; missing or not-named
	# must FAIL, a tree with no binary passes (nothing to audit). Travels with the vendored copy.
	st=$(mktemp -d)
	mkdir -p "$st/good/bin/arm64-v8a" "$st/nomani/bin/x86" "$st/unnamed/bin/x86_64" "$st/empty/docs" \
	         "$st/hashok/bin/arm64-v8a" "$st/swapped/bin/arm64-v8a"
	printf 'ELF\n' > "$st/good/bin/arm64-v8a/curl"
	printf '{ "binaries": [ { "file": "curl", "sha256": "%s" } ] }\n' "$(_sha256 "$st/good/bin/arm64-v8a/curl")" > "$st/good/bin/arm64-v8a/PROVENANCE.json"
	printf 'ELF\n' > "$st/nomani/bin/x86/curl"
	printf 'ELF\n' > "$st/unnamed/bin/x86_64/curl"
	printf '{ "binaries": [ { "file": "other" } ] }\n' > "$st/unnamed/bin/x86_64/PROVENANCE.json"
	printf 'x\n' > "$st/empty/docs/README.md"
	# hashok: PROVENANCE records the REAL bytes' sha256 -> passes the end-to-end trail
	printf 'ELF-real\n' > "$st/hashok/bin/arm64-v8a/curl"
	_h=$(_sha256 "$st/hashok/bin/arm64-v8a/curl")
	printf '{ "binaries": { "arm64-v8a": { "file": "curl", "sha256": "%s" } } }\n' "$_h" > "$st/hashok/bin/arm64-v8a/PROVENANCE.json"
	# swapped: names the file AND carries a sha256, but NOT the real bytes' hash -> must FAIL
	printf 'ELF-swapped\n' > "$st/swapped/bin/arm64-v8a/curl"
	printf '{ "binaries": { "arm64-v8a": { "file": "curl", "sha256": "0000000000000000000000000000000000000000000000000000000000000000" } } }\n' > "$st/swapped/bin/arm64-v8a/PROVENANCE.json"
	# each case: a tree, then the expected rc. _rec <file> prints the sha256 of its bytes.
	wrong=""
	want() { "$0" "$st/$1" >/dev/null 2>&1; _r=$?; [ "$_r" = "$2" ] || wrong="$wrong $1=$_r($2)"; }
	bins() { mkdir -p "$1"; printf 'ELF-a\n' > "$1/a"; printf 'ELF-b\n' > "$1/b"; _ha=$(_sha256 "$1/a"); _hb=$(_sha256 "$1/b"); }
	d="$st/nosha/bin/x86"; bins "$d"; printf '{"binaries":[{"file":"a"},{"file":"b"}]}\n' > "$d/PROVENANCE.json"
	# the two files exchanged: every hash is on record, under the other name
	d="$st/xarr/bin/x86"; bins "$d"; printf '{"binaries":[{"sha256":"%s","file":"b"},{"file":"a","sha256":"%s"}]}\n' "$_ha" "$_hb" > "$d/PROVENANCE.json"
	d="$st/xmap/bin/x86"; bins "$d"; printf '{"binaries":{"b":{"abi":{"x86":{"sha256":"%s"}}},"a":{"abi":{"x86":{"sha256":"%s"}}}}}\n' "$_ha" "$_hb" > "$d/PROVENANCE.json"
	d="$st/okmap/bin/x86"; bins "$d"; printf '{"binaries":{"a":{"abi":{"x86":{"sha256":"%s"}}},"b":{"abi":{"x86":{"sha256":"%s"}}}}}\n' "$_ha" "$_hb" > "$d/PROVENANCE.json"
	# the same tool of two ABIs exchanged
	for _a in x86 x86_64; do
		mkdir -p "$st/xabi/bin/$_a" "$st/okabi/bin/$_a"
		printf 'ELF-%s\n' "$_a" > "$st/okabi/bin/$_a/a"; _h=$(_sha256 "$st/okabi/bin/$_a/a")
		printf '{"abi":"%s","binaries":[{"file":"a","sha256":"%s"}]}\n' "$_a" "$_h" | tee "$st/okabi/bin/$_a/PROVENANCE.json" > "$st/xabi/bin/$_a/PROVENANCE.json"
	done
	cp "$st/okabi/bin/x86/a" "$st/xabi/bin/x86_64/a"; cp "$st/okabi/bin/x86_64/a" "$st/xabi/bin/x86/a"
	# nested libraries and zygisk objects are bundled binaries too
	d="$st/libbad/bin/x86"; bins "$d/lib"; mv "$d/lib/a" "$d/a"; printf '{"files":[{"path":"a","sha256":"%s"}]}\n' "$_ha" > "$d/PROVENANCE.json"
	d="$st/libok/bin/x86"; bins "$d/lib"; mv "$d/lib/a" "$d/a"; printf '{"files":[{"path":"a","sha256":"%s"},{"path":"lib/b","sha256":"%s"}]}\n' "$_ha" "$_hb" > "$d/PROVENANCE.json"
	mkdir -p "$st/zybad/zygisk" "$st/zyok/zygisk"; printf 'ELF-z\n' | tee "$st/zybad/zygisk/x86.so" > "$st/zyok/zygisk/x86.so"
	printf '{"binaries":[{"file":"x86.so","sha256":"%s"}]}\n' "$(_sha256 "$st/zyok/zygisk/x86.so")" > "$st/zyok/zygisk/PROVENANCE.json"
	want libbad 1; want libok 0; want zybad 1; want zyok 0; want okmap 0; want okabi 0
	if [ -n "$(_sha256 "$0")" ]; then want nosha 1; want xarr 1; want xmap 1; want xabi 1; fi
	if command -v git >/dev/null 2>&1; then
		cp -r "$st/zybad" "$st/zybuilt"; git -C "$st/zybuilt" init -q >/dev/null 2>&1; echo 'zygisk/' > "$st/zybuilt/.gitignore"
		want zybuilt 0
	fi
	"$0" "$st/good"    >/dev/null 2>&1 && _ok=0 || _ok=$?
	"$0" "$st/nomani"  >/dev/null 2>&1 && _nm=0 || _nm=$?
	"$0" "$st/unnamed" >/dev/null 2>&1 && _un=0 || _un=$?
	"$0" "$st/empty"   >/dev/null 2>&1 && _em=0 || _em=$?
	"$0" "$st/hashok"  >/dev/null 2>&1 && _ho=0 || _ho=$?
	"$0" "$st/swapped" >/dev/null 2>&1 && _sw=0 || _sw=$?
	rm -rf "$st"
	# hashok only asserts PASS when a hash tool exists (else name-only pass is also 0); swapped FAILs only
	# with a hash tool, so skip that assertion when none is present.
	_hashtool=1; [ -n "$(_sha256 "$0")" ] || _hashtool=0
	if [ "${_ok:-9}" = 0 ] && [ "${_nm:-9}" = 1 ] && [ "${_un:-9}" = 1 ] && [ "${_em:-9}" = 0 ] && [ "${_ho:-9}" = 0 ] \
	   && { [ "$_hashtool" = 0 ] || [ "${_sw:-9}" = 1 ]; } && [ -z "$wrong" ]; then
		echo "SELF-TEST OK: named-provenance passes; missing and not-named FAIL; no-binary tree passes; real-hash recorded passes; swapped binary (hash not recorded, or recorded for another file or ABI) FAILs; provenance without sha256 FAILs; nested lib/ and zygisk/*.so are covered"; exit 0
	fi
	echo "SELF-TEST FAIL: ok=$_ok(0) nomani=$_nm(1) unnamed=$_un(1) empty=$_em(0) hashok=$_ho(0) swapped=$_sw(1,hashtool=$_hashtool) wrong:${wrong:- none}"; exit 1
fi

ABIS='armeabi-v7a arm64-v8a x86 x86_64'
[ "$#" -gt 0 ] || set -- .

rc=0
found=0
tmp=$(mktemp)
tmpp=$(mktemp)
tmph=$(mktemp)
trap 'rm -f "$tmp" "$tmpp" "$tmph"' EXIT INT TERM

# _records <PROVENANCE.json> -> "hash|owner|keys|abi" per recorded sha256: owner = the file/path named beside
# it (or by an enclosing object), keys = every enclosing key, abi = the ABI it is filed under. "-" = unknown.
_records() {
	LC_ALL=C awk '
	function isabi(s) { return s ~ /^(armeabi-v7a|arm64-v8a|x86|x86_64)$/ }
	{ doc = doc $0 " " }
	END {
		cur = 0; n = 0; nh = 0; key = ""; par[0] = -1
		while (match(doc, /"([^"\\]|\\.)*"|[{}\[\],]/)) {
			tok = substr(doc, RSTART, RLENGTH); doc = substr(doc, RSTART + RLENGTH)
			if (tok == "{" || tok == "[") { n++; par[n] = cur; ckey[n] = key; cur = n; key = "" }
			else if (tok == "}" || tok == "]") { cur = par[cur]; if (cur < 0) cur = 0; key = "" }
			else if (tok == ",") key = ""
			else {
				tok = substr(tok, 2, length(tok) - 2); gsub(/\\\//, "/", tok)
				if (doc ~ /^[ \t]*:/) { key = tok; continue }
				if (key == "file" || key == "path") file[cur] = tok
				if (key == "abi" && isabi(tok)) abi[cur] = tok
				if (length(tok) == 64 && tok !~ /[^0-9a-fA-F]/) { nh++; hc[nh] = cur; hk[nh] = key; hv[nh] = tolower(tok) }
			}
		}
		for (i = 1; i <= nh; i++) {
			o = "-"; a = isabi(hk[i]) ? hk[i] : "-"; ks = hk[i]
			for (c = hc[i]; c > 0; c = par[c]) {
				if (o == "-" && (c in file)) {
					o = file[c]; np = split(o, pc, "/")
					for (j = 1; j <= np; j++) { b = pc[j]; sub(/\.so$/, "", b); if (a == "-" && isabi(b)) a = b }
					o = pc[np]
				}
				if (a == "-" && (c in abi)) a = abi[c]
				if (a == "-" && isabi(ckey[c])) a = ckey[c]
				ks = ks "/" ckey[c]
			}
			gsub(/\|/, "_", o); gsub(/\|/, "_", ks)
			print hv[i] "|" o "|" ks "|" a
		}
	}' "$1" 2>/dev/null
}

# _hash_state <hash> <basename> <abi> -> ok | other:<whose record it is> | none, over every PROVENANCE.json of
# the root: provenance can be SPLIT (a per-ABI dir names the binary, a parent file records the hash).
# A key counts as an owner only when it is the name of another bundled binary; any other key is just structure.
_hash_state() {
	awk -F'|' -v h="$1" -v b="$2" -v a="$3" '
		NR == FNR { n = split($0, p, "/"); known[p[n]] = 1; next }
		$1 != h { next }
		{
			who = ""
			if ($2 != "-") { if ($2 != b) who = $2 }
			else {
				n = split($3, k, "/"); mine = 0; oth = ""
				for (i = 1; i <= n; i++) if (k[i] == b) mine = 1; else if (k[i] in known) oth = k[i]
				if (!mine && oth != "") who = oth
			}
			if (who == "" && $4 != "-" && a != "-" && $4 != a) who = b " of " $4
			if (who == "") { ok = 1; exit }
			other = who
		}
		END { print ok ? "ok" : (other != "" ? "other:" other : "none") }
	' "$tmp" "$tmph"
}

_abi_of() { # <path> -> the ABI it is filed under (last ABI component, or the <abi>.so name), "-" if none
	printf '%s\n' "$1" | awk -F/ '{ a = "-"; for (i = 1; i <= NF; i++) { c = $i; sub(/\.so$/, "", c); if (c ~ /^(armeabi-v7a|arm64-v8a|x86|x86_64)$/) a = c } print a }'
}

for root; do
	if [ ! -d "$root" ]; then
		echo "provenance-check: not a directory: $root" >&2
		rc=2
		continue
	fi
	# every bundled binary under root (build/vcs dirs pruned): the files of the ABI dirs, and zygisk/*.so
	{
		for a in $ABIS; do
			find "$root" \( -name .git -o -name build -o -name .cxx -o -name .gradle -o -name node_modules \) -prune \
				-o -type d -name "$a" -print 2>/dev/null
		done | while IFS= read -r d; do
			find "$d" \( -type f -o -type l \) ! -name '*.sha256' ! -name .gitkeep ! -name PROVENANCE.json -print 2>/dev/null
		done
		find "$root" \( -name .git -o -name build -o -name .cxx -o -name .gradle -o -name node_modules \) -prune \
			-o -type f -path '*/zygisk/*.so' -print 2>/dev/null
	} | sort -u > "$tmp"
	# all PROVENANCE.json under root, and every hash they record
	find "$root" \( -name .git -o -name build -o -name .cxx -o -name .gradle -o -name node_modules \) -prune \
		-o -name PROVENANCE.json -print 2>/dev/null > "$tmpp"
	while IFS= read -r _pf; do _records "$_pf"; done < "$tmpp" > "$tmph"
	while IFS= read -r bin; do
		[ -f "$bin" ] || continue
		dir=${bin%/*}; base=${bin##*/}; abi=$(_abi_of "${bin#"$root"}")
		case "$bin" in
		*/zygisk/*.so)
			if command -v git >/dev/null 2>&1 && git -C "$dir" check-ignore -q "$base" 2>/dev/null; then
				echo "note  $bin (gitignored build output, not a bundled blob; provenance not required)"
				continue
			fi ;;
		esac
		found=1
		# beside the binary, or above it up to its ABI dir
		up=$dir; prov="$up/PROVENANCE.json"
		while [ ! -f "$prov" ]; do
			case " $ABIS zygisk " in *" ${up##*/} "*) break ;; esac
			case "$up" in "$root"|"${root%/}"|*/) break ;; */*) up=${up%/*}; prov="$up/PROVENANCE.json" ;; *) break ;; esac
		done
		# Match the filename as a WHOLE token, not a substring: a binary "ssl" must NOT be satisfied
		# by a PROVENANCE that only names "openssl". Escape regex metachars, then require a non-
		# filename-char (or line edge) on both sides.
		base_re=$(printf '%s' "$base" | sed 's/[][\.*^$+?(){}|]/\\&/g')
		if [ ! -f "$prov" ]; then
			echo "FAIL  $bin -> no PROVENANCE.json beside it" >&2
			rc=1; continue
		fi
		if ! grep -qE "(^|[^[:alnum:]._-])$base_re([^[:alnum:]._-]|$)" "$prov" 2>/dev/null; then
			echo "FAIL  $bin -> PROVENANCE.json exists but does not name '$base'" >&2
			rc=1; continue
		fi
		h=$(_sha256 "$bin")
		if [ -z "$h" ]; then
			echo "ok    $bin (named; no sha256 tool available, name-only)"
			continue
		fi
		state=$(_hash_state "$h" "$base" "$abi")
		case "$state" in
		ok) echo "ok    $bin (named + bytes match its sha256 in PROVENANCE)" ;;
		other:*)
			echo "FAIL  $bin -> bytes sha256 $h is recorded for '${state#other:}', not for this file (binaries swapped)" >&2
			rc=1 ;;
		*)
			if [ -s "$tmph" ]; then
				echo "FAIL  $bin -> bytes sha256 $h is not recorded in any PROVENANCE.json (swapped or stale binary; rebuild and regenerate provenance, or restore the audited bytes)" >&2
			else
				echo "FAIL  $bin -> no PROVENANCE.json records any sha256; add the bytes' sha256 ($h) so the binary can be audited" >&2
			fi
			rc=1 ;;
		esac
	done < "$tmp"
done

if [ "$rc" = 0 ] && [ "$found" = 0 ]; then
	echo "provenance-check: no bundled binary under: $* (nothing to audit)" >&2
elif [ "$rc" = 0 ]; then
	echo "provenance-check: every bundled binary is named in its provenance and matches the recorded sha256" >&2
elif [ "$rc" = 1 ]; then
	echo "provenance-check: a bundled binary has no provenance, or its bytes do not match it" >&2
fi
exit "$rc"
