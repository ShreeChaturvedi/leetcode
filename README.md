# leetcode

One solution bank, many views. Neetcode Blind 75 plus the LeetCode three-month company lists for
Meta, Amazon, Apple, Netflix, Google, Microsoft, Nvidia, OpenAI, and SpaceX.

665 unique problems. A problem that appears in Blind 75 and in five company lists is solved once, in
`bank/<slug>/`, and linked from six places.

## Where things are

| Path | What |
|------|------|
| `bank/<slug>/` | The canonical problem dir. Solutions, tests, notes, metadata. |
| `views/` | Generated indexes: `views/blind75/`, `views/companies/<Company>/`, `views/all/`. |
| `lists/` | Source data: the Blind 75 roster and the scraped company lists. |
| `tools/` | Build and verification scripts, and the briefs the agents work from. |
| `legacy/blind75/` | Earlier pass at the Blind 75: notes, solutions, and a web console. |

Every view carries a markdown index plus a `by-problem/` directory of symlinks, so
`cd views/companies/Amazon/by-problem/two-sum` lands in the same directory as `bank/two-sum`.

## Using it

```bash
python3 tools/verify.py                 # compile and run every solution
python3 tools/verify.py two-sum         # just one
python3 tools/build_bank.py             # re-ingest lists into bank/ metadata
python3 tools/build_views.py            # regenerate views/ from bank/
python3 tools/plan_batches.py --status  # how much is left
```

`verify.py` compiles C++ with g++ 14 (`-std=c++20`), runs Python 3.13 directly, and compiles Java
with javac when it is installed. Results are cached by file hash, so a full re-run is cheap.

## Solution files

`solution.cpp` holds the primary approach in `class Solution` with the exact LeetCode method
signature, so it pastes into the editor unchanged. Alternate approaches sit beside it as
`SolutionBrute`, `SolutionDP`, and so on. Tests are asserts in a `main()` guarded by
`#ifndef LEETCODE_SUBMIT`.

Python and Java appear only where they teach something C++ does not: a different idea, a
substantially different implementation, an optimization one language can express and the other
cannot, or a language feature that forces the approach to change. Most problems are C++ only.

## Notes

`bank/<slug>/notes.md` is written in a second pass, capped at 40 lines, aimed at the gotcha and the
edge case rather than a restatement of the problem. The spec is `tools/NOTES-SPEC.md`.
