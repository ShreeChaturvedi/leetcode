# leetcode

One canonical solution bank, many generated views. Covers Neetcode Blind 75 plus the LeetCode
three-month company lists for Meta, Amazon, Apple, Netflix, Google, Microsoft, Nvidia, OpenAI, and
SpaceX.

**666 unique problems, 612 solved and verified, 51 unsolved, 3 broken.** A problem appearing in
Blind 75 and five company lists is solved once in `bank/<slug>/` and linked from six places.
Duplicates are a bug.

| List | Solved | Note |
|------|--------|------|
| Blind 75 | 75/75 | |
| Amazon | 413/415 | 2 broken |
| Meta | 190/190 | |
| Microsoft | 176/176 | |
| Apple | 34/34 | |
| SpaceX | 6/6 | |
| Nvidia | 4/4 | |
| OpenAI | 2/2 | |
| Netflix | 0/1 | its only problem is broken |
| Google | 409/462 | 51 unsolved, 2 broken |

The 51 unsolved problems are all Google-only. The 3 broken ones sit across Amazon, Google, and
Netflix, which is why three lists are short of complete. SpaceX has 6 rather than a scraped list:
LeetCode's SpaceX tag holds exactly one problem, and the short list is the finding, not a research
gap. `views/companies/SpaceX/README.md` explains what they ask instead.

## Layout

| Path | What |
|------|------|
| `bank/<slug>/` | Canonical problem dir, keyed by LeetCode `titleSlug`. The only place content lives. |
| `views/` | Generated. Markdown indexes plus `by-problem/` symlink trees. Never hand-edit. |
| `lists/` | Source data: Blind 75 roster, scraped company lists. Read-only input. |
| `tools/` | Build, verify, and work-assignment scripts, plus the briefs agents work from. |
| `legacy/blind75/` | Earlier pass at Blind 75. Prior art, read-only. |

`cd views/companies/Amazon/by-problem/two-sum` lands in the same directory as `bank/two-sum`.

### Inside `bank/<slug>/`

| File | When |
|------|------|
| `meta.json` | Always. id, title, difficulty, topics, url, `lists[]`, `companies{}`, plus solver-owned `status`, `approaches`, `langs`. |
| `solution.cpp` | Default. All approaches plus embedded tests. |
| `solution.py`, `Solution.java` | Only when the language changes the idea (see below). |
| `solution.sql` + `test.sql` + `expected.txt` | Problems tagged `Database`. `post.sql` too if the answer is a DELETE/UPDATE. |
| `solution.js` | The five JS-only problems (LC 2619, 2620, 2622, 2633, 2667). |
| `solution.sh` + `test.sh` | The one shell problem (LC 193). |
| `notes.md` | Not yet written. See "What is left". |

## Commands

```bash
python3 tools/verify.py <slug>...      # compile and run; no args means the whole bank
python3 tools/verify.py --no-cache X   # ignore the hash cache
python3 tools/lcget.py <slug> [--full] # real statement, constraints, exact signature (reads Premium)
python3 tools/next_work.py 8 --label X # claim the next 8 unsolved, collision-free
python3 tools/next_work.py --status    # what is claimed and by whom
python3 tools/build_bank.py            # re-ingest lists/ into bank/ metadata
python3 tools/build_views.py           # regenerate views/ from bank/
tools/commit.sh "<msg>" <path>...      # the ONLY way to commit here
```

## Verification

A solution is not done until `verify.py` compiles and runs it. Toolchain: g++ 14.2 (`-std=c++20`),
Python 3.13, javac 21, node 22, sqlite3 3.46. Results cache by file hash in `.verify-cache/`.

| Kind | How it runs |
|------|-------------|
| C++ | Compile with a precompiled `bits/stdc++.h` header, run the asserts in `main()`. |
| Python | Run directly, asserts under `if __name__ == "__main__"`. |
| Java | `javac` then `java -ea`. |
| SQL | Load `test.sql` into in-memory SQLite, run the query (or the statement then `post.sql`), diff rows against `expected.txt`. |
| JS | node, asserts at the bottom of the file. |
| Shell | `bash test.sh`, which builds its fixture and exits non-zero on mismatch. |

SQLite stands in for MySQL. It handles CTEs, window functions, and `IFNULL`, so most answers run
unchanged. Two known gaps, documented rather than hidden: `verify.py` drops the `expected.txt`
column-name header so it does not check aliases (LeetCode grades them), and SQLite sorts `GROUP BY`
output ascending, so a missing `ORDER BY` cannot be failed locally.

## Solution file format

```cpp
// <slug> | LC <id> | <Difficulty> | https://leetcode.com/problems/<slug>/
// Approaches: 1) brute O(n^2)  2) hash map O(n)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: hash map, one pass. Time O(n), Space O(n). PRIMARY.
class Solution { public: /* exact LeetCode signature, pastes in unchanged */ };

// ===== Approach 1: brute force. Time O(n^2), Space O(1). Kept for the derivation.
class SolutionBrute { public: /* ... */ };

#ifndef LEETCODE_SUBMIT
int main() { /* asserts */ puts("<slug>: ok"); }
#endif
```

`class Solution` carries the exact LeetCode signature so it pastes into the editor unchanged.
Alternates are `SolutionBrute`, `SolutionDP`, `SolutionTwoPtr`. Every approach kept is tested.

## Testing conventions

These emerged from finding real bugs, so they are worth keeping.

- **Cross-check against a slow oracle.** The fast solution is checked against an independent brute
  force on randomized input, not just the samples.
- **`SolutionXxxWRONG` classes.** When a plausible wrong solution passes every official sample, it
  is kept in the file with an assert pinning both its agreement with the samples and its failure on
  a constructed separating input. 101 of them exist across the bank. Examples worth reading:
  `bank/cheapest-flights-within-k-stops/`, `bank/01-matrix/` (both samples pass with a single DP
  sweep), `bank/minimum-cost-to-buy-apples-ii/` (the published answer to a neighboring problem
  passes all three samples).
- **When the samples already separate a bug, say so** rather than inventing a redundant case.
- **Prove the complexity when the problem demands one.** `bank/count-complete-tree-nodes/` counts
  node visits and asserts the ratio against a plain DFS.
- **Order-insensitive answers** sort both sides. Floats compare with a tolerance. Design problems
  replay the statement's operation sequence.

## When a second language earns a slot

Default is C++ only, and skipping a language is the right answer, not a gap. Currently 7 of 612
problems have a second language. Add one only when the file header can say which of these applies:

- the idea itself differs, not just the syntax
- the implementations diverge substantially
- one language has a real optimization the other cannot express
- a language forces an approach change

"Python is shorter" is not a reason. Worked examples: `bank/sum-of-two-integers/solution.py`
(arbitrary-precision ints make the carry loop non-terminating on negatives),
`bank/valid-perfect-square/solution.py` (no overflow guard needed, so the search can cover a range
C++ cannot), `bank/reverse-bits/Solution.java` (LeetCode's Java signature is `int`, so `>>>` matters).

## Committing

Finest granularity, via `tools/commit.sh` only. It takes an flock and does a pathspec commit so
parallel agents never race on `.git/index.lock` or sweep up each other's in-flight files. It refuses
bulk pathspecs (`.`, `bank`, `views`) for the same reason.

```bash
tools/commit.sh "coin-change: bottom-up DP, O(amount * coins)" bank/coin-change/solution.cpp
tools/commit.sh "coin-change: fix the base case, dp[0] is 0 not INT_MAX" bank/coin-change/solution.cpp
```

Message format `<slug>: <what changed>`, imperative, lowercase after the colon, no trailing period.
Non-problem files use a `tools:`, `docs:`, or `lists:` prefix. Broken-then-fixed sequences stay in
the history rather than being squashed.

## What is left

See `docs/issues/` for the filed work. Summary:

- **51 problems unsolved** (36 Medium, 15 Hard), plus **3 marked `broken`**: they have
  solution files, were committed as verified during recovery from a session-limit kill, and do not
  pass. Listed at the top of issue 001.
- **`notes.md` is not written for any problem.** This is pass 2 and the spec is `tools/NOTES-SPEC.md`.
- **Two `verify.py` gaps** in the SQL path, described under Verification above.
- **8 Premium problems** were reconstructed from mirrors before `tools/lcget.py` existed and should
  be re-checked against the real statements.
