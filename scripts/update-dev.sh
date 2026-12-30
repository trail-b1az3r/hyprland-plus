#!/usr/bin/env bash
# Brings the checked-out dev branch up to main and, when one is given, to a newer upstream Hyprland commit.
# It only makes local commits; on a conflict it names the files and changes nothing.
#
# dev carries upstream's files without upstream's history: UPSTREAM_COMMIT names the commit they are from, and it
# is the merge base for the next one. (The history would bring upstream's workflow files along, and GitHub refuses
# those from a workflow's token.) main is merged normally, so everything added there reaches dev too.
#
# Usage: scripts/update-dev.sh <main ref> [<upstream commit>]
set -euo pipefail

main="$(git rev-parse --verify "${1:?usage: scripts/update-dev.sh <main ref> [<upstream commit>]}^{commit}")"
upstream="${2:-}"
start="$(git rev-parse HEAD)"

[[ -z "$(git status --porcelain --untracked-files=no)" ]] || { echo "error: uncommitted changes" >&2; exit 1; }

fail() {
  git reset -q --hard "$start"
  echo "error: $1" >&2
  exit 1
}

# without <base> <theirs> <path>...: a commit like <theirs>, except that the paths are as in <base>, so merging it
# leaves dev's own versions of them alone.
without() {
  set -e # a command substitution doesn't take it over
  local base="$1" theirs="$2" index tree path
  shift 2
  index="$(mktemp -u)"
  GIT_INDEX_FILE="$index" git read-tree "$theirs"
  for path in "$@"; do
    GIT_INDEX_FILE="$index" git rm -rfq --cached --ignore-unmatch -- "$path"
    git ls-tree -r "$base" -- "$path" | GIT_INDEX_FILE="$index" git update-index --index-info
  done
  tree="$(GIT_INDEX_FILE="$index" git write-tree)"
  rm -f "$index"
  git commit-tree "$tree" -p "$base" -m "filtered"
}

# merge <what> <base> <theirs>: puts the merged files in the index and the working tree.
merge() {
  local what="$1" out
  if ! out="$(git merge-tree --write-tree --name-only --no-messages --merge-base="$2" HEAD "$3")"; then
    echo "Merging $what into dev conflicts in:" >&2
    tail -n +2 <<< "$out" | sort -u | sed 's/^/  /' >&2
    fail "dev needs this merge done by hand"
  fi
  git read-tree -m -u HEAD "$(head -n1 <<< "$out")"
}

# dev's version: the newer of upstream's and main's Hyprland version, with main's plus number.
versions() {
  local ver plus
  plus="$(git show "$main:PLUS_VERSION" | tr -d '[:space:]')"
  [[ "$plus" =~ \.p([0-9]+)$ ]] || fail "PLUS_VERSION on main ($plus) does not end in .p<number>"
  plus="${BASH_REMATCH[1]}"
  ver="$({ git show "$main:VERSION"; echo; git show "$(cat UPSTREAM_COMMIT):VERSION"; } | grep . | sort -V | tail -n1)"
  echo "$ver" > VERSION
  echo "$ver.p$plus" > PLUS_VERSION
  # Workflows run from the branch they are on; dev's are always main's.
  git rm -rfq --cached --ignore-unmatch -- .github/workflows
  git ls-tree -r "$main" -- .github/workflows | git update-index --index-info
  git add VERSION PLUS_VERSION UPSTREAM_COMMIT
}

commit() {
  local tree
  tree="$(git write-tree)"
  git reset -q --hard "$(git commit-tree "$tree" -p HEAD "$@")"
  git log -1 --format='%h %s'
}

if ! git merge-base --is-ancestor "$main" HEAD; then
  base="$(git merge-base HEAD "$main")"
  # nix/tests is upstream's on both branches; dev has the newer one.
  theirs="$(without "$base" "$main" .github/workflows VERSION PLUS_VERSION docs/hyprctl.1 nix/tests)"
  merge "main" "$base" "$theirs"
  versions
  commit -p "$main" -m "Merge main into dev"
fi

if [[ -n "$upstream" ]]; then
  upstream="$(git rev-parse --verify "$upstream^{commit}")"
  base="$(cat UPSTREAM_COMMIT)"
  if [[ "$upstream" != "$base" ]]; then
    git merge-base --is-ancestor "$base" "$upstream" || fail "upstream $upstream does not contain dev's upstream commit $base"
    theirs="$(without "$base" "$upstream" .github/workflows VERSION README.md)"
    merge "upstream ${upstream:0:12}" "$base" "$theirs"
    echo "$upstream" > UPSTREAM_COMMIT
    versions
    commit -m "Update to hyprwm/Hyprland ${upstream:0:12}" \
      -m "$(git rev-list --count "$base..$upstream") upstream commits, from ${base:0:12} to $upstream."
  fi
fi
