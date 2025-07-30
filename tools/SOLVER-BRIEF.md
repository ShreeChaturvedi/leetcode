# Solver brief (pass 1)

You own a batch of problem slugs. For each one you produce working, tested solutions in `bank/<slug>/`.
Read `CLAUDE.md` in the repo root first; it has the file format and the language rules. This brief is
the process.

## Commit as you go

Read the committing section of `CLAUDE.md` before you start. Every step below that changes a file
ends in a `tools/commit.sh` call. Do not batch up a problem's work and commit it at the end, and do
not wait until the batch is finished. Solution written: commit. Tests added: commit. Test failed and
you fixed one line: commit that fix on its own. Alternate approach added: commit. meta.json updated:
commit. A ten-problem batch should leave 30 to 50 commits behind.

## Per problem

1. **Get the real problem.** `bank/<slug>/meta.json` has the id, title, difficulty, and URL. If you do
   not know the problem cold, fetch it: `WebFetch` on the `url` field, or search. Get the actual
   constraints (n bounds, value ranges, whether the input is sorted, whether duplicates exist). Do not
   solve a problem from a half-remembered title. `two-sum-ii-input-array-is-sorted` is not `two-sum`.
2. **Check prior art.** If `legacy/blind75/solutions/` or `legacy/blind75/notes/` covers it, read it.
3. **Write `solution.cpp`** in the exact format from `CLAUDE.md`: primary approach as `class Solution`
   with the real LeetCode signature, alternates as `SolutionX`, tests in a `main()` under
   `#ifndef LEETCODE_SUBMIT`.
   - Keep the brute force when the derivation from brute force to optimal is the lesson. Drop it when
     it is noise (nobody needs a brute force for "reverse a linked list").
   - Two to three approaches is the useful range. Five is hoarding.
4. **Decide on Python/Java** using the four tests in `CLAUDE.md`. The default answer is no. When you do
   add one, the file header says in one line why it earns its place.
5. **Verify.** `python3 tools/verify.py <slug>`. Fix until it passes. This is not optional and it is
   not something you claim without running. Always name your slugs. A bare `python3 tools/verify.py`
   recompiles the whole bank, and with 15 other agents doing the same it buries the machine.
6. **Update `bank/<slug>/meta.json`**: set `status` to `done`, fill `approaches` (short names, primary
   first) and `langs` (`["cpp"]`, `["cpp","py"]`, ...). Touch no other field.

## Test cases: what to actually cover

Four minimum, and make them count. The sample from the problem statement, plus:
- the empty / single-element / all-same input,
- the input that breaks the naive approach you rejected,
- boundary values (INT_MIN, INT_MAX, n at the stated limit) when overflow or size is in play,
- for anything with a stated large `n`, a stress case that would time out if the complexity were wrong.

A test that only runs the sample is not a test. If a problem's answer is order-insensitive, sort both
sides. If it returns a float, compare within a tolerance. If it is a design problem, replay the
operation sequence from the statement and assert each return value.

## Do not

- Do not write `notes.md`. A separate pass owns it.
- Do not edit files outside `bank/<your slugs>/`. Other agents are working in parallel.
- Do not edit `views/`, `lists/`, `legacy/`, or another problem's directory.
- Do not run raw `git` commands. Commit through `tools/commit.sh` only.
- Do not mark a problem `done` that verify.py does not pass.

## Report back (short)

One line per slug: `<slug>: <approaches> | <langs> | PASS`. Then, separately, anything genuinely worth
flagging: a problem whose LeetCode signature you had to guess, a premium problem you could not read,
a case where you are unsure the tests cover the real judge. Do not pad the report.
