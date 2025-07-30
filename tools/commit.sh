#!/usr/bin/env bash
# Commit a specific set of paths, safely, from many agents at once.
#
#   tools/commit.sh "two-sum: hash map solution" bank/two-sum/solution.cpp
#   tools/commit.sh "coin-change: fix off-by-one in the DP base case" bank/coin-change/solution.cpp
#
# Why this exists: parallel agents share one .git. Two plain `git commit` calls at the same moment
# race on .git/index.lock and one of them dies. This takes an flock first, then does a pathspec
# commit (`git commit -- <paths>`), which commits exactly those paths and ignores whatever anyone
# else happens to have staged. Disjoint paths, no interference.
#
# Exits 0 when there is nothing to commit, so it is safe in a loop.
set -uo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT" || exit 1

if [ $# -lt 2 ]; then
    echo "usage: tools/commit.sh \"message\" <path> [path...]" >&2
    exit 2
fi

MSG="$1"; shift

# Guard against a bulk pathspec. `tools/commit.sh "..." bank` sweeps up whatever every other agent
# has half-written at that instant and buries it under an unrelated message. Committed that mistake
# once already: 13 in-flight solution.cpp files landed inside "bank: metadata for all 665 problems".
# Coordinator-only escape hatch: LC_COMMIT_ALLOW_BULK=1.
if [ "${LC_COMMIT_ALLOW_BULK:-0}" != "1" ]; then
    for p in "$@"; do
        case "${p%/}" in
            .|..|bank|views|lists|legacy|tools|"")
                echo "commit.sh: refusing the bulk pathspec '$p'. Name your own files, e.g." >&2
                echo "  tools/commit.sh \"two-sum: hash map solution\" bank/two-sum/solution.cpp" >&2
                exit 2 ;;
        esac
    done
fi

LOCK="$ROOT/.git/lc-commit.lock"
exec 200>"$LOCK"
if ! flock -w 300 200; then
    echo "commit.sh: could not get the repo lock after 300s" >&2
    exit 1
fi

# A stale index.lock from a killed process would block every later commit. Clear it if nobody
# holds our flock but the file is still sitting there.
if [ -f "$ROOT/.git/index.lock" ] && [ -z "$(fuser "$ROOT/.git/index.lock" 2>/dev/null)" ]; then
    rm -f "$ROOT/.git/index.lock"
fi

git add -A -- "$@" 2>/dev/null

if git diff --cached --quiet -- "$@" 2>/dev/null; then
    exit 0   # nothing changed in these paths
fi

git commit -q -m "$MSG

Claude-Session: https://claude.ai/code/session_01DuFigWW3yreExHPGdZYAoa" -- "$@"
rc=$?
if [ $rc -ne 0 ]; then
    echo "commit.sh: git commit failed (rc=$rc) for: $*" >&2
    exit $rc
fi
git --no-pager log -1 --oneline
