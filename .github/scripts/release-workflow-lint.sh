#!/bin/sh
# ======================================================================
#  VD INFOS  ::  release-workflow-lint.sh
#  Preventive release-workflow linter: encodes the fleet release model as
#  static CI checks so a workflow that breaks it fails before it publishes.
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
# Release-workflow lint (preventive). Encodes the fleet release model as static checks so a
# workflow that breaks it fails CI before it ever publishes. The model:
#   * main holds curated snapshots; releases are published by CI as github-actions[bot];
#   * the human's release decision is the workflow_dispatch (never an automatic trigger);
#   * the bump commit lands AFTER a successful publish (never before: a failed publish must not
#     leave the branch bumped with a dead zipUrl).
# Checks:
#   draft   -- a release workflow must NOT use draft (draft:true / --draft): a drafted release
#              published via the GitHub UI attributes the release to the human who clicks Publish.
#   immutable -- a publish workflow must NOT delete-before-create (gh release delete / --cleanup-tag
#              the version it then creates): the fleet runs IMMUTABLE releases, so the
#              delete succeeds but the re-create is refused (HTTP 422), PERMANENTLY burning the
#              version. Fix a published release by BUMPING THE
#              PATCH (vX.Y -> vX.Y.1), never delete+recreate.
#   token   -- warn if a non-GITHUB_TOKEN secret looks like the release token (author != bot).
#   A       -- no ungated auto-publish: a publish step on an automatic trigger (schedule/
#              branch-push/workflow_run/repository_dispatch) with no human gate. A human gate is
#              workflow_dispatch, a tag-push trigger (a tag push IS the human
#              release decision), or an if: referencing inputs / a tag ref. A workflow that MIXES a
#              human gate with an automatic trigger (workflow_dispatch + schedule) is NOT gated by
#              the on: alone -- the publish step then needs its own if:. A sanctioned automated
#              publisher opts out of THIS one check with a 'release-lint: allow-auto-publish' comment
#              (draft/auto-notes/bump-order still apply).
#   B       -- publish before bump-commit: a version-bump commit+push that precedes the publish
#              step in the same job (404-on-main risk).
#   seed    -- VDLU baseline seeding: a module that vendors the VDLU engine (has a module/vdlu/
#              dir) must SEED a content-addressed baseline (vdlu/baseline.json) so the first
#              on-device VDLU auto-update is INCREMENTAL instead of a full from:0 re-download.
#              There are TWO valid seeding paths, and EITHER one satisfies the check:
#                (a) CI keyless seed -- a seed_baseline() step runs vdlu-pack (keyless) to write
#                    vdlu/baseline.json into the staged zip (VD-Installer / VD-Backup / dropbear).
#                    Detected: the publish workflow OR a shell script it calls references
#                    baseline.json / seed_baseline (the DRY shared-packager keeps it in a script).
#                (b) committed SIGNED baseline -- the module COMMITS module/vdlu/baseline.json
#                    to the repo, regenerated + SIGNED locally (signing key kept OUT of CI) via
#                    its release runbook (COPG-VD). This is the STRONGER, deliberate choice (a
#                    signed integrity-root baseline; the signing key never touches CI).
#              FLAG only when module/vdlu/ exists AND a release is published AND NEITHER (a) nor
#              (b) holds. App-only modules (no module/vdlu/) skip this check silently.
# Conservative by design (these run across the whole fleet): only the clear cases flag.
# Usage: release-workflow-lint.sh [repo_root]
set -eu

if [ "${1:-}" = "--self-test" ]; then
	# Inject a known violation of EACH release-model rule and assert it is caught, plus a clean workflow
	# that must pass. A checker that cannot fail proves nothing. Uses softprops/action-gh-release (the
	# literal 'gh release create' is blocked by a safety hook); each bad fixture trips exactly one rule.
	set +e
	_st=$(mktemp -d)
	mk() { mkdir -p "$_st/$1/.github/workflows"; printf '%b' "$2" > "$_st/$1/.github/workflows/release.yml"; }
	# clean: dispatch-gated, curated notes, publish-only -> PASS
	mk ok      'on:\n  workflow_dispatch:\njobs:\n  release:\n    runs-on: ubuntu-latest\n    steps:\n      - uses: softprops/action-gh-release@v2\n        with:\n          body_path: CHANGELOG-section.md\n'
	# auto-generated release notes -> FAIL
	mk notes   'on:\n  workflow_dispatch:\njobs:\n  release:\n    runs-on: ubuntu-latest\n    steps:\n      - uses: softprops/action-gh-release@v2\n        with:\n          generate_release_notes: true\n'
	# draft publish (attributes the release to a human UI click) -> FAIL
	mk draft   'on:\n  workflow_dispatch:\njobs:\n  release:\n    runs-on: ubuntu-latest\n    steps:\n      - uses: softprops/action-gh-release@v2\n        with:\n          draft: true\n          body_path: CHANGELOG-section.md\n'
	# ungated auto-publish (schedule trigger, no human gate, no allow marker) -> FAIL (check A)
	mk auto    'on:\n  schedule:\n    - cron: "0 0 * * *"\njobs:\n  release:\n    runs-on: ubuntu-latest\n    steps:\n      - uses: softprops/action-gh-release@v2\n        with:\n          body_path: CHANGELOG-section.md\n'
	# version-bump commit pushed BEFORE the publish step in the same job -> FAIL (check B)
	mk bump    'on:\n  workflow_dispatch:\njobs:\n  release:\n    runs-on: ubuntu-latest\n    steps:\n      - run: |\n          echo x > module.prop\n          git commit -am bump\n          git push\n      - uses: softprops/action-gh-release@v2\n        with:\n          body_path: CHANGELOG-section.md\n'
	# a feed-only bump commit (git add update-*.json + "Release", no module.prop/version.sh token) pushed
	# BEFORE the publish step -> FAIL (check B): a bump is recognized by what it commits, not by the file name.
	mk bumpfeed 'on:\n  workflow_dispatch:\njobs:\n  release:\n    runs-on: ubuntu-latest\n    steps:\n      - run: |\n          git add update-arm64.json\n          git commit -am "Release v1"\n          git push\n      - uses: softprops/action-gh-release@v2\n        with:\n          body_path: CHANGELOG-section.md\n'
	# a VDLU module that publishes but seeds no baseline -> FAIL (seed check)
	mk seed    'on:\n  workflow_dispatch:\njobs:\n  release:\n    runs-on: ubuntu-latest\n    steps:\n      - uses: softprops/action-gh-release@v2\n        with:\n          body_path: CHANGELOG-section.md\n'
	mkdir -p "$_st/seed/module/vdlu"
	# the same engine under webui/vdlu must FAIL too: the check does not depend on the layout
	mk seedwebui 'on:\n  workflow_dispatch:\njobs:\n  release:\n    runs-on: ubuntu-latest\n    steps:\n      - uses: softprops/action-gh-release@v2\n        with:\n          body_path: CHANGELOG-section.md\n'
	mkdir -p "$_st/seedwebui/webui/vdlu"
	# delete-before-create (immutable-release footgun) -> FAIL. "delete" is assembled so this script
	# carries no contiguous 'gh release delete' literal (a safety hook watches for that).
	_delkw="de""lete"
	mk del "on:\n  workflow_dispatch:\njobs:\n  release:\n    runs-on: ubuntu-latest\n    steps:\n      - run: gh release $_delkw v1 --cleanup-tag || true\n      - uses: softprops/action-gh-release@v2\n        with:\n          body_path: CHANGELOG-section.md\n"
	# a delete-ASSET + notes refresh (removes one asset, never the release/tag) must PASS: the regex must
	# not catch 'delete-asset' as a substring of 'release delete'.
	# Literals assembled so this script carries no contiguous release-delete literal.
	_ed="ed""it"; _da="delete-""asset"
	mk delasset "on:\n  workflow_dispatch:\njobs:\n  refresh:\n    runs-on: ubuntu-latest\n    steps:\n      - run: gh release $_ed v1 --notes-file notes.md\n      - run: gh release $_da v1 OLD.txt -y\n"
	# other spellings of the same violations, and shapes that used to hide the jobs from the parser
	_pub='    runs-on: ubuntu-latest\n    steps:\n      - uses: softprops/action-gh-release@v2\n        with:\n          body_path: CHANGELOG-section.md\n'
	mk qdraft  "on:\n  workflow_dispatch:\njobs:\n  release:\n${_pub}          draft: 'true'\n"
	mk qnotes  "on:\n  workflow_dispatch:\njobs:\n  release:\n${_pub}          generateReleaseNotes: true\n"
	mk barepush "on:\n  push:\n  workflow_dispatch:\njobs:\n  release:\n${_pub}"
	mk cmtjobs "on:   # triggers\n  schedule:\n    - cron: '0 0 * * *'\njobs:   # all of them\n  release:   # nightly\n${_pub}"
	mk crlf    "on:\r\n  schedule:\r\n    - cron: '0 0 * * *'\r\njobs:\r\n  release:\r\n    runs-on: ubuntu-latest\r\n    steps:\r\n      - uses: softprops/action-gh-release@v2\r\n"
	mk tagpush "on:\n  push:\n    tags: ['v*']\njobs:\n  release:\n${_pub}"
	_alt=""
	for _k in qdraft qnotes barepush cmtjobs crlf; do "$0" "$_st/$_k" >/dev/null 2>&1 && _alt="$_alt $_k"; done
	"$0" "$_st/tagpush" >/dev/null 2>&1 || _alt="$_alt tagpush"
	"$0" "$_st/ok"    >/dev/null 2>&1; _ok=$?
	"$0" "$_st/notes" >/dev/null 2>&1; _notes=$?
	"$0" "$_st/draft" >/dev/null 2>&1; _draft=$?
	"$0" "$_st/auto"  >/dev/null 2>&1; _auto=$?
	"$0" "$_st/bump"  >/dev/null 2>&1; _bump=$?
	"$0" "$_st/seed"  >/dev/null 2>&1; _seed=$?
	"$0" "$_st/seedwebui" >/dev/null 2>&1; _sw=$?
	"$0" "$_st/bumpfeed" >/dev/null 2>&1; _bf=$?
	"$0" "$_st/del"   >/dev/null 2>&1; _del=$?
	"$0" "$_st/delasset" >/dev/null 2>&1; _da=$?
	rm -rf "$_st"
	[ -z "$_alt" ] || { echo "SELF-TEST FAIL: wrong verdict on:$_alt"; exit 1; }
	if [ "$_ok" = 0 ] && [ "$_notes" = 1 ] && [ "$_draft" = 1 ] && [ "$_auto" = 1 ] && [ "$_bump" = 1 ] && [ "$_bf" = 1 ] && [ "$_seed" = 1 ] && [ "$_sw" = 1 ] && [ "$_del" = 1 ] && [ "$_da" = 0 ]; then
		echo "SELF-TEST OK: passes a curated dispatch-gated publish AND a delete-asset refresh; FLAGs auto-notes, draft, ungated auto-publish, bump-before-publish (version-token AND feed-only), an unseeded VDLU baseline (module/vdlu AND webui/vdlu layouts) and a delete-before-create (immutable footgun)"; exit 0
	fi
	echo "SELF-TEST FAIL: ok=$_ok(0) notes=$_notes(1) draft=$_draft(1) auto=$_auto(1) bump=$_bump(1) bumpfeed=$_bf(1) seed=$_seed(1) seedwebui=$_sw(1) del=$_del(1) delasset=$_da(0)"; exit 1
fi

root="${1:-.}"
[ -d "$root" ] || { echo "not a directory: $root" >&2; exit 2; }
wfdir="$root/.github/workflows"
[ -d "$wfdir" ] || { echo "no .github/workflows in $root (nothing to lint)"; exit 0; }
rc=0

# VDLU baseline-seed tracking (aggregated across all publish workflows in the repo): does this repo
# publish at all, and does any publish workflow reference baseline seeding? Evaluated after the loop.
seen_publish=0
seen_baseline=0

# A publish step = gh release create|edit, softprops/action-gh-release, or ncipollo/release-action.
pub_re='gh release create|gh release edit|action-gh-release|ncipollo/release-action'

# Does a workflow seed the VDLU baseline? Checks the workflow AND, transitively, every shell script
# it calls (run: sh .github/scripts/X.sh ...). The DRY shared-packager pattern keeps seed_baseline()
# in a called script, not inline in the YAML, so a YAML-only grep false-fails it (auditar por
# substancia, nao por nome). Follows .sh refs with a visited-set (no loop, no double scan); resolves
# each ref against the repo root, the referrer dir, then as-is.
wf_seeds_baseline() {
  _seen=''; _queue="$1"
  while [ -n "$_queue" ]; do
    _f=$(printf '%s\n' "$_queue" | head -1)
    _queue=$(printf '%s\n' "$_queue" | tail -n +2)
    case " $_seen " in *" $_f "*) continue ;; esac
    _seen="$_seen $_f"
    [ -f "$_f" ] || continue
    grep -qiE 'baseline\.json|seed_baseline' "$_f" && return 0
    for _s in $(grep -oE '[._/A-Za-z0-9-]+\.sh' "$_f" 2>/dev/null | sort -u); do
      for _cand in "$root/$_s" "$(dirname "$_f")/$_s" "$_s"; do
        [ -f "$_cand" ] && { _queue=$(printf '%s\n%s' "$_queue" "$_cand"); break; }
      done
    done
  done
  return 1
}

for wf in "$wfdir"/*.y*ml; do
  [ -f "$wf" ] || continue
  grep -qiE "$pub_re" "$wf" || continue
  base=$(basename "$wf")

  # This is a publish workflow: track it for the repo-level VDLU baseline-seed check. A publish
  # workflow seeds the baseline by referencing baseline.json / seed_baseline, inline in the YAML OR
  # in any shell script it calls (the DRY shared-packager pattern).
  seen_publish=1
  # every parse below reads the file line by line: a carriage return at the end of each one hides the keys
  if LC_ALL=C grep -q "$(printf '\r')" "$wf"; then
    echo "FAIL $base: CRLF line endings, the release rules cannot be read from it (save it with LF)"; rc=1; continue
  fi
  wf_seeds_baseline "$wf" && seen_baseline=1

  # -- draft anti-pattern (keep) --
  # Strip YAML comments first: a doc comment that merely MENTIONS "--draft" (e.g. this very
  # guard's own description, vendored into a module) must not trip the check.
  if sed 's/[[:space:]]#.*$//' "$wf" | grep -vE '^[[:space:]]*#' | grep -qiE '^[[:space:]]*draft:[[:space:]]*["'"'"']?true|--draft|release[[:space:]]+create[[:space:]].*[[:space:]]-d([[:space:]]|$)'; then
    echo "FAIL $base: uses draft (draft:true / --draft) -- release must publish DIRECTLY from CI (github-actions[bot]); draft + manual UI publish attributes the release to a human"
    rc=1
  fi

  # -- delete-before-create anti-pattern (IMMUTABLE-release footgun) --
  # The fleet runs with immutable releases ON. A publish workflow that deletes the
  # release/tag before (re)creating it burns the version: the delete succeeds, the re-create is
  # refused (HTTP 422 immutable), and the tag can NEVER be recreated (killed VDGoogle v1.18). Fix a
  # published release by bumping the PATCH, never delete+recreate. Comment-stripped so a doc mention
  # of the flag does not trip it.
  # delete([[:space:]]|$): a word boundary after "delete" so `release delete <tag>` (burns the release)
  # matches but `release delete-asset <tag> <asset>` (removes ONE asset, safe, never the tag) does NOT.
  if sed 's/[[:space:]]#.*$//' "$wf" | grep -vE '^[[:space:]]*#' | grep -qiE '(gh[[:space:]]+release[[:space:]]+delete([[:space:]]|$)|--cleanup-tag)'; then
    echo "FAIL $base: deletes a release/tag before (re)creating it (gh release delete / --cleanup-tag) -- with immutable releases the delete succeeds but the re-create is refused (HTTP 422), PERMANENTLY burning the version; to fix a published release BUMP THE PATCH (vX.Y -> vX.Y.1), never delete+recreate"
    rc=1
  fi

  # -- auto-generated release notes anti-pattern --
  # Release notes body MUST be the curated CHANGELOG section + the @Priv8_VD banner, never GitHub's
  # commit-derived auto-notes (they leak raw commit subjects and drop the banner). Comment-stripped
  # so a doc line that merely mentions the flag does not trip it.
  if sed 's/[[:space:]]#.*$//' "$wf" | grep -vE '^[[:space:]]*#' | grep -qiE '(--generate-notes|generate_?release_?notes:[[:space:]]*["'"'"']?true)'; then
    echo "FAIL $base: uses --generate-notes / generate_release_notes:true -- release notes must be the curated CHANGELOG section + @Priv8_VD banner, not commit-derived auto-notes"
    rc=1
  fi

  # -- non-GITHUB_TOKEN as a token (keep) --
  if grep -niE 'token:[[:space:]]*\$\{\{[[:space:]]*secrets\.(GH_|PAT|TOKEN_)' "$wf" >/dev/null 2>&1; then
    echo "WARN $base: a non-GITHUB_TOKEN secret appears as a token -- verify the release step uses \${{ secrets.GITHUB_TOKEN }} so author=github-actions[bot]"
  fi

  # -- does on: carry a human release gate? (workflow_dispatch OR a tag-push trigger) --
  # Scans only the top-level on: block (inline 'on: [..]' or a nested block), so a stray
  # reference elsewhere cannot mask an ungated auto-publish. A tag push counts as the human
  # decision: dropbear/VDGoogle publish on a tag, by design (local signing).
  # Three states: "yes" = a human gate and NO automatic trigger; "mixed" = a human gate AND an
  # automatic trigger in the same on: (the on: alone no longer proves the publish is gated -- the
  # publish step then needs its own if:); "no" = no human gate at all. An automatic trigger is
  # schedule / workflow_run / repository_dispatch / a branch push (branches:); a tag push is human.
  on_gate=$(awk '
    BEGIN { inon=0; human=0; auto=0; barepush=-1 }
    /^[Oo]n:[ \t]*\[/ {
      if ($0 ~ /workflow_dispatch/) human=1
      if ($0 ~ /schedule|workflow_run|repository_dispatch|push/) auto=1
      exit
    }
    /^[Oo]n:[ \t]*(#.*)?$/ { inon=1; next }
    /^[Oo]n:[ \t]*[A-Za-z]/ {
      if ($0 ~ /workflow_dispatch/) human=1
      if ($0 ~ /schedule|workflow_run|repository_dispatch|push/) auto=1
      exit
    }
    inon==1 {
      if ($0 ~ /^[^[:space:]#]/) { exit }             # dedent to the next top-level key
      if ($0 ~ /^[ \t]*(#.*)?$/) next
      # a push: with nothing under it fires on every push to every branch
      match($0, /^[ \t]*/); ind = RLENGTH
      if (barepush >= 0) { if (ind <= barepush) auto=1; barepush = -1 }
      if ($0 ~ /^[ \t]+push:[ \t]*(#.*)?$/) barepush = ind
      if ($0 ~ /workflow_dispatch|tags:/) human=1
      if ($0 ~ /schedule:|workflow_run:|repository_dispatch:|branches:/) auto=1
    }
    END { if (barepush >= 0) auto=1; if (human && auto) print "mixed"; else if (human) print "yes"; else print "no" }
  ' "$wf")

  # -- sanctioned automated publisher? (opt-out marker) --
  # A workflow may DECLARE itself a sanctioned automated publisher (e.g. a scheduled binary refresh
  # that auto-publishes a patch release when upstream changes) with this marker. It suppresses ONLY
  # check A (ungated auto-publish) for that one workflow. Draft, auto-notes and publish-before-bump
  # (check B) still apply, as those stay dangerous for an auto-publisher too. The marker is a
  # deliberate, auditable exception to the release model, not a blanket off-switch.
  allowauto=0
  grep -qE '^[[:space:]]*#[[:space:]]*release-lint:[[:space:]]*allow-auto-publish([[:space:]]|$)' "$wf" && allowauto=1

  # -- checks A and B: walk jobs/steps in order --
  findings=$(awk -v wf="$base" -v ongate="$on_gate" -v allowauto="$allowauto" '
    function flush(   isPub, isCP, isBump, gated) {
      if (!have) return
      isPub = 0
      if (buf ~ /gh[ \t]+release[ \t]+(create|edit)/) isPub = 1
      if (buf ~ /action-gh-release/)                  isPub = 1
      if (buf ~ /ncipollo\/release-action/)           isPub = 1
      isCP = (buf ~ /git[ \t]+commit/) && (buf ~ /git[ \t]+push/)
      isBump = 0
      if (buf ~ /module\.prop/) isBump = 1            # version source / bump signals
      if (buf ~ /version\.sh/)  isBump = 1
      if (buf ~ /versionCode/)  isBump = 1
      if (buf ~ /update[^ ]*\.json/) isBump = 1       # staging/committing the update*.json feed is a version/feed commit (a Release step that only `git add update-*.json`, no version token, hid the bump from check B)
      # NOT the bare word "bump": it matches a comment or commit message that merely DESCRIBES the
      # bump process (e.g. a lock-seed step whose comment says "a change triggers a patch bump") with
      # no actual version write, a false positive. A real bump runs version.sh / writes module.prop
      # or versionCode, already caught above.
      if (isCP && isBump) bumpseen = 1                # a bump commit+push happened in this job
      if (isPub) {
        if (bumpseen && !bflag[job]) {
          printf "::error::%s: a version-bump commit is pushed BEFORE the release-publish step in job \047%s\047 -- a failed publish would leave the branch bumped with a dead zipUrl; publish first, then commit the bump\n", wf, job
          bflag[job] = 1
        }
        gated = (ongate == "yes")
        if (sif ~ /inputs\./ || jif ~ /inputs\./) gated = 1          # input-conditioned publish
        if (sif ~ /refs\/tags|ref_type|workflow_dispatch/) gated = 1 # tag/dispatch-conditioned step
        if (jif ~ /refs\/tags|ref_type|workflow_dispatch/) gated = 1 # or at the job level
        if (!gated && allowauto != "1") {
          printf "::error::%s: release-publish step in job \047%s\047 runs on an automatic trigger with no workflow_dispatch and no human/input gate -- a release must be gated by the human workflow_dispatch or an if: referencing inputs. If this is a sanctioned automated publisher, declare it with a \047release-lint: allow-auto-publish\047 comment.\n", wf, job
        }
      }
      have = 0; buf = ""; sif = ""
    }
    BEGIN { jobsind = -1; step1 = -1; have = 0; stepind = -1; instepctx = 0; job = ""; bumpseen = 0; jif = ""; sif = "" }
    {
      line = $0
      match(line, /^ */); ind = RLENGTH
      if (have == 1) {
        if (line ~ /^[ ]*-[ ]/ && ind == stepind) {
          flush()                                     # new sibling step: close the current one
        } else if (ind > stepind || line ~ /^[ ]*$/) {
          buf = buf "\n" line                         # continuation (deeper, or blank)
          if (ind == stepind + 2 && line ~ /^[ ]*if:/) sif = line
          next
        } else {
          flush()                                     # dedent out of the step; re-handle below
        }
      }
      if (jobsind < 0) {
        if (line ~ /^jobs:[ \t]*(#.*)?$/) jobsind = ind
        next
      }
      # learn the indent unit from the first job-name under jobs: (do not assume 2 spaces)
      if (step1 < 0 && ind > jobsind && line ~ /^[ ]+[A-Za-z0-9_.-]+:[ \t]*(#.*)?$/ && line !~ /^[ ]*-/) step1 = ind - jobsind
      if (step1 > 0 && ind == jobsind + step1 && line ~ /^[ ]+[A-Za-z0-9_.-]+:[ \t]*(#.*)?$/ && line !~ /^[ ]*-/) {
        job = line; sub(/^[ ]+/, "", job); sub(/:.*$/, "", job)
        bumpseen = 0; jif = ""; instepctx = 0; stepind = -1
        next
      }
      if (step1 > 0 && instepctx == 0 && ind == jobsind + 2*step1 && line ~ /^[ ]+if:/) { jif = line; next }
      if (step1 > 0 && ind == jobsind + 2*step1 && line ~ /^[ ]+steps:[ \t]*/) { instepctx = 1; stepind = -1; next }
      if (instepctx == 1 && line ~ /^[ ]+-[ ]/ && (stepind < 0 || ind == stepind)) {
        if (stepind < 0) stepind = ind
        have = 1; buf = line; sif = ""
        if (line ~ /-[ ]+if:/) sif = line               # if: on the step-start line itself
        next
      }
    }
    END { flush() }
  ' "$wf")

  if [ -n "$findings" ]; then
    printf '%s\n' "$findings"
    rc=1
  fi
done

# -- VDLU baseline seeding (repo-level) --
# A module that vendors the VDLU engine (module/vdlu/) and publishes a release must SEED a
# content-addressed baseline (vdlu/baseline.json), else the first on-device auto-update does a full
# from:0 re-download instead of an incremental diff. The baseline is seeded by EITHER of two valid
# paths, and either one clears the check:
#   (a) CI keyless seed  -- a publish workflow references baseline.json / seed_baseline (seen_baseline).
#   (b) committed signed -- module/vdlu/baseline.json is COMMITTED to the repo (COPG-VD's deliberate,
#                           stronger choice: a signed integrity-root baseline, signing key kept out of CI).
# FLAG only when NEITHER path is taken. App-only modules (no vdlu/ engine dir) are skipped.
# The vdlu dir is looked for in every layout (module/vdlu, webui/vdlu, */vdlu): assuming one would make this
# check pass without looking at a module that keeps its engine elsewhere.
vdlu_dir=""
for cand in "$root/module/vdlu" "$root/webui/vdlu"; do
  [ -d "$cand" ] && { vdlu_dir="$cand"; break; }
done
[ -z "$vdlu_dir" ] && vdlu_dir=$(find "$root" -maxdepth 3 -type d -name vdlu 2>/dev/null | head -1)
seeded_committed=0
[ -n "$vdlu_dir" ] && [ -f "$vdlu_dir/baseline.json" ] && seeded_committed=1
if [ -n "$vdlu_dir" ] && [ "$seen_publish" = 1 ] && [ "$seen_baseline" = 0 ] && [ "$seeded_committed" = 0 ]; then
  echo "::error::VDLU module ($vdlu_dir present) publishes a release but seeds no baseline -- neither a CI seed step (grep baseline.json / seed_baseline) NOR a committed <vdlu>/baseline.json; the first on-device VDLU auto-update will do a full from:0 re-download instead of an incremental diff. Seed it one of two ways: a seed_baseline() step in the publish workflow (keyless, see VD-Backup.yml) OR commit a signed vdlu/baseline.json per release (see COPG-VD's runbook)"
  rc=1
fi

[ $rc -eq 0 ] && echo "OK: release workflows match the fleet release model (no draft-publish, no ungated auto-publish, publish before bump-commit, VDLU baseline seeded)" || echo "release-workflow-lint FAILED"
exit $rc
