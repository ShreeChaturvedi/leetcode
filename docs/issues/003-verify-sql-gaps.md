---
title: "verify.py: two SQL checks that silently cannot fail"
labels: tooling, verification
---

Both gaps were found by solver agents while writing fixtures, and both are currently documented in
the affected files rather than fixed. Neither causes a wrong answer to be marked passing today, but
both mean a class of wrong answer would go undetected.

## 1. Column aliases are not checked

LeetCode grades output column names. A correct result set under the wrong alias is rejected by the
judge and accepted here.

`verify_sql` drops the column-name header line from `expected.txt` before comparing:

```python
if exp_lines and not exp_lines[0].startswith("|"):
    exp_lines = exp_lines[1:]                       # drop the column-name header
```

Real cases where this matters, currently handled by a comment in the solution header:

- `bank/number-of-unique-subjects-taught-by-each-teacher/` must alias the count as `cnt`.
- `bank/find-followers-count/` must produce `user_id`, `followers_count`.
- `bank/count-salary-categories/` must produce `category`, `accounts_count`.

Fix: compare `cursor.description` against the header line instead of discarding it. The header is
already in every `expected.txt`, so no fixture changes are needed.

## 2. A missing ORDER BY cannot be failed

SQLite happens to return `GROUP BY` output sorted ascending by the grouping key. A query that omits
a required `ORDER BY` therefore produces correctly ordered rows locally and fails on MySQL.

Documented in `bank/find-followers-count/test.sql`. Harder to fix than the alias gap: the honest
approaches are to run ordered comparisons only when `expected.txt` says `#ordered` (already true) and
additionally shuffle or reverse the fixture insert order so incidental ordering is less likely to
match, or to parse the query for a top-level `ORDER BY` when the expected file is `#ordered`. The
second is brittle. The first is cheap and catches most cases.

## Already fixed, for context

A third gap in this area was closed: DELETE/UPDATE problems return no rows, so an empty
`expected.txt` passed regardless of what the statement did. `verify.py` now runs an optional
`post.sql` after the solution and diffs that instead. `bank/delete-duplicate-emails/` is the worked
example, and it was proven to go red when the solution is broken (`MIN` to `MAX`).
