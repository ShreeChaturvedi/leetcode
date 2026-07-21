# leetcode repo: contract for all agents

Single canonical solution bank + generated views. Never write the same problem twice.

## Layout

```
bank/<slug>/              canonical problem dir, keyed by LeetCode titleSlug. THE ONLY place content lives.
  meta.json               id, slug, title, difficulty, topics, url, lists[], companies{}
  solution.cpp            always. all approaches + embedded tests.
  solution.py             only when it earns its place (see "When to add a language")
  Solution.java           only when it earns its place
  notes.md                terse student notes. written in pass 2 by a separate agent.
lists/                    raw source data (scraped company lists, blind75.json). read-only input.
views/                    GENERATED. never hand-edit. `python3 tools/build_views.py` rebuilds.
tools/                    build_bank.py, build_views.py, verify.py
legacy/blind75/           prior work: earlier solutions, notes, web console. read as prior art, do not edit.
```

Views are markdown indexes plus a `by-problem/` symlink tree pointing back into `bank/`. A problem in
Blind75 and in five company lists exists once in `bank/`, linked six times. Duplicates are a bug.

## solution.cpp format (non-negotiable)

```cpp
// <slug> | LC <id> | <Difficulty> | https://leetcode.com/problems/<slug>/
// Approaches: 1) brute O(n^2)  2) hash map O(n)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: hash map, one pass. Time O(n), Space O(n). PRIMARY.
class Solution { public: /* exact LeetCode signature */ };

// ===== Approach 1: brute force. Time O(n^2), Space O(1). Kept for the derivation.
class SolutionBrute { public: /* ... */ };

#ifndef LEETCODE_SUBMIT
int main() {
    // >= 4 cases: the sample, an edge case, a degenerate case, a large/stress case where cheap.
    { vector<int> a{2,7,11,15}; assert((Solution().twoSum(a, 9) == vector<int>{0,1})); }
    ...
    puts("<slug>: ok");
}
#endif
```

- `class Solution` must carry the exact LeetCode method signature so it pastes into the editor unchanged.
- Alternate approaches go in `SolutionBrute`, `SolutionDP`, `SolutionTwoPtr`, etc. Test every one you keep.
- Tests are asserts in `main()`, guarded by `#ifndef LEETCODE_SUBMIT`. No test framework.
- Design problems (LRU Cache, Trie): test the operation sequence from the problem statement.
- Floating point: compare with a tolerance, never `==`.
- Order-insensitive answers (Group Anagrams, subsets): sort both sides before comparing.

Python mirrors this: approaches as classes, `if __name__ == "__main__":` asserts, print `<slug>: ok`.
Java: `public class Solution` in `Solution.java`, alternates as non-public classes in the same file,
`public static void main` with asserts. Run tests with `-ea` (verify.py does).

## Verification: a solution is not done until it compiles and passes

```bash
python3 tools/verify.py <slug>       # one problem
python3 tools/verify.py              # everything
```

g++ 14.2 (`-std=c++20`), Python 3.13, javac (if installed). Never report a problem finished on a
solution you did not run. If verify.py fails, fix it; do not leave a broken file and note it.

## SQL problems (36 of them) and shell problems (1)

A problem tagged `Database` has no C++ answer. It gets three files instead:

- `solution.sql`: the query, MySQL dialect, pasteable into LeetCode unchanged. Header comment with
  slug/id/difficulty/url like the C++ files, plus the one real insight (which join, why the obvious
  one is wrong).
- `test.sql`: `CREATE TABLE` plus `INSERT` for the fixture from the problem statement. Add rows the
  statement does not have when they expose a bug: a NULL, a tie, an employee with no manager.
- `expected.txt`: first line `#unordered` or `#ordered`, then a `col|col|col` header line, then one
  row per line, pipe separated, `NULL` for null.
- `post.sql`: only for a problem whose answer is a `DELETE` or `UPDATE`. Those return no rows, so an
  empty `expected.txt` would pass whatever the statement did. `post.sql` reads the table back after
  the solution runs, and that is what gets diffed, so `expected.txt` holds the surviving table.
  `bank/delete-duplicate-emails/` is the worked example. Prove it fails too: break the solution
  (`MIN` to `MAX`) and check verify.py goes red before you commit.

`verify.py` runs the query against SQLite 3.46 over your fixture and diffs the rows. SQLite handles
CTEs, window functions, and `IFNULL`, so most LeetCode answers run unchanged. If the query genuinely
needs MySQL-only syntax (`DATE_ADD`, `DATEDIFF`, `GROUP_CONCAT SEPARATOR`), put `-- verify: manual`
in `solution.sql` with a comment saying how you checked it, and verify.py will skip rather than
false-fail. Prefer syntax that runs in both. `bank/combine-two-tables/` is the worked example.

Shell problems get `solution.sh` plus `test.sh`, where `test.sh` builds its fixture, runs the
solution, and exits non-zero on a mismatch.

Five problems (LC 2619, 2620, 2622, 2633, 2667) exist only in JavaScript on LeetCode. They get
`solution.js`, exporting exactly what LeetCode expects, with `assert` calls at the bottom of the
file. verify.py runs them under node. `cache-with-time-limit` and `counter` are about closures and
timers, so test the timing behaviour with fake or short timeouts, not a real wall-clock sleep.

## When to add a language beyond C++

Default is C++ only. Add Python or Java ONLY when one of these is true, and say which in the file header:

- The idea itself differs, not just the syntax.
- The implementations diverge substantially (e.g. Python's `heapq` has no decrease-key, so the C++
  `priority_queue` version restructures the algorithm).
- One language has a real optimization the other cannot express (bit tricks, `__builtin_popcount`,
  `functools.cache`, arbitrary-precision ints, `Counter`/`itertools` collapsing 20 lines to 2).
- A language forces an approach change (no 32-bit overflow in Python, so overflow-guard code vanishes;
  Java has no unsigned types, so `>>>` matters; C++ has no built-in big integers).

"Python is shorter" is not a reason. Java is close enough to C++ that it almost never earns a slot:
add it only for genuinely Java-specific behavior. Skipping a language is the right default, not a gap.

## meta.json

Written by `tools/build_bank.py`. Solver agents update only `status`, `approaches`, `langs`. Do not
hand-edit `companies` or `lists`.

## notes.md (pass 2, separate agents)

See `tools/NOTES-SPEC.md`. Solver agents do NOT write notes.md.

## Committing: after every edit, no exceptions

This repo is committed at the finest granularity. Not "when the batch is done", not "when the problem
is done". After each edit or tight group of edits that leaves a file in a coherent state, commit it.

```bash
tools/commit.sh "<message>" <path> [path...]
```

Never call `git commit`, `git add`, `git stash`, or `git checkout` directly. Many agents share this
repo. `tools/commit.sh` takes an flock and does a pathspec commit, so your paths go in and nobody
else's half-finished work rides along. Direct git calls race on `.git/index.lock` and lose work.

What a commit looks like in practice, solving one problem:

```bash
tools/commit.sh "coin-change: bottom-up DP, O(amount * coins)" bank/coin-change/solution.cpp
tools/commit.sh "coin-change: tests for the sample, no-solution, and amount 0" bank/coin-change/solution.cpp
tools/commit.sh "coin-change: fix the base case, dp[0] is 0 not INT_MAX" bank/coin-change/solution.cpp
tools/commit.sh "coin-change: add the top-down memo variant" bank/coin-change/solution.cpp
tools/commit.sh "coin-change: mark done, cpp only" bank/coin-change/meta.json
```

Five commits for one problem is correct, not excessive. A one-line fix to a failing test is its own
commit. Rules:

- Commit only your own paths. Never `tools/commit.sh "..." .` or a bare `bank/`.
- Message format: `<slug>: <what changed>`, imperative, lowercase after the colon, no trailing period.
  For non-problem files use a `tools:`, `docs:`, or `lists:` prefix.
- Say what changed, not that something changed. "fix the base case, dp[0] is 0 not INT_MAX" beats
  "fix bug".
- Commit the broken-then-fixed sequence honestly. Do not squash a failure out of the history.
- Never `git push`, `git rebase`, `git reset`, or amend someone else's commit.

## Rules

- Terse. No preamble, no "In this problem we are asked to". The reader knows the problem.
- Never fabricate a LeetCode id, acceptance rate, or constraint. Pull it from meta.json or the problem page.
- ASCII punctuation only. No em dashes, no smart quotes, no emoji.
