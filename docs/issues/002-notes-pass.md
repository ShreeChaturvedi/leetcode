---
title: "Pass 2: write notes.md for every solved problem"
labels: notes, pass-2
---

No problem in `bank/` has a `notes.md`. This is the second pass and it was scoped from the start as
separate work: solver agents are explicitly forbidden from writing notes, because the voice and the
selection criteria are different from what a solver produces.

## Spec

`tools/NOTES-SPEC.md` is the contract. Summary of what it demands:

- 40-line hard cap.
- Shape: Idea / Why it works / Gotchas / Edge cases / Complexity / Sibling problems, dropping any
  section that would be empty.
- Student voice. Gotchas, edge cases, and observations a person would actually write down. Not a
  restatement of the problem, not a summary of the code.
- ASCII punctuation only. No em dashes, no smart quotes. The spec inlines the writing rules and
  requires the Unicode scan:
  `rg -n -P "\x{2014}|\x{2013}|\x{2026}|\x{201C}|\x{201D}|\x{2018}|\x{2019}" bank/<slug>/notes.md`
- Read the solution, `meta.json`, and any `legacy/blind75/` prior art before writing.

## Raw material that already exists

Pass 1 produced a lot of what notes should contain, and it is sitting in the solution file headers
rather than in notes:

- Every `SolutionXxxWRONG` class is a documented gotcha with a worked separating input.
- Approach headers carry the complexity and the reason an approach is primary.
- Several files carry findings worth surfacing: the `unique-paths-ii` intermediate-overflow hole,
  the `distinct-subsequences` argument that oversized DP cells never reach the answer, the
  `best-time-to-buy-and-sell-stock-v` contradiction with LC 188 on in-place updates.

A notes agent should mine the solution file first. The work is selection and compression, not
rediscovery.

## Tracking

`meta.json` carries a `notes_status` field, already initialized to `todo` on every problem.

```bash
python3 tools/plan_batches.py --field notes_status --status
```

## Scale

609 problems (or whatever pass 1 finishes at). At 6-8 problems per agent this is roughly 80 agent
runs.
