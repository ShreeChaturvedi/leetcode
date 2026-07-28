---
title: "Re-check 8 Premium problems solved before tools/lcget.py existed"
labels: correctness, premium
---

These were solved early, before `tools/lcget.py` could read Premium statements. Their statements
were reconstructed from mirrors (doocs/leetcode, leetcode.ca, neetcode) rather than fetched, so the
constraints and signatures in those files were never checked against the real page.

`lcget.py` now reads Premium fine with the session cookie in `scratch/leetcode_cookies.json`
(refresh with `node tools/grab_cookies.js`). Verified working: `python3 tools/lcget.py
graph-valid-tree` returns the real constraints.

## The problems

| Slug | Premium | Statement fetched since? |
|------|---------|--------------------------|
| `alien-dictionary` | yes | no |
| `encode-and-decode-strings` | yes | no |
| `graph-valid-tree` | yes | no |
| `number-of-connected-components-in-an-undirected-graph` | yes | no |
| `meeting-rooms` | yes | yes |
| `meeting-rooms-ii` | yes | no |
| `design-hit-counter` | yes | no |
| `design-authentication-manager` | **no** | no |

`design-authentication-manager` is not actually Premium, so it could have been fetched at the time
and was not. Worth confirming its signature the same way.

## Two specific judgment calls to settle

Both were decided from a mirror rather than the statement, and both change behavior:

1. **`design-hit-counter`**: the window rule was implemented as `t - s < 300`. Confirm whether the
   real statement's window is inclusive or exclusive at the boundary.
2. **`meeting-rooms`**: endpoint-touching semantics. Whether `[[1,5],[5,10]]` counts as a conflict
   decides the answer and the mirrors disagree.

## Method

For each: run `python3 tools/lcget.py <slug> --full`, diff the real constraints and signature against
what the file header claims, fix any mismatch, re-run `python3 tools/verify.py <slug>`, and drop the
"reconstructed from a mirror" note from the header once the statement is confirmed. Commit the
correction separately from the note removal so the history shows what was actually wrong.
