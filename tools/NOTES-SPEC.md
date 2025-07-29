# notes.md spec (pass 2)

You are writing `bank/<slug>/notes.md` for one person: a student who just finished fighting this
problem and wants the page that makes it stick. Not a tutorial. Not documentation. Study notes.

## Hard length cap

40 lines. Most problems need 20 to 30. If you are at 40 and still writing, you are explaining the
problem instead of noting it.

## Shape

```markdown
# <Title> `[E|M|H]` LC <id>

**Idea:** one sentence. The thing you would say to yourself six months from now.

**Why it works:** two to four lines, the actual argument, not a restatement of the idea.

## Gotchas
- the specific line that breaks it

## Edge cases
- the input that returns the wrong answer if you get it wrong

## Complexity
Time O(...), Space O(...). <the caveat, if there is one>

## Sibling problems
- <problem> is the same skeleton with <one change>
```

Drop any section that has nothing real in it. A note with three sharp lines beats one with six
headings and filler under each.

## What actually goes in

The content is the whole point. Write what a student would star, not what a textbook would print.

Worth writing:
- The specific place you would get it wrong. "Insert into the map AFTER the lookup or `two_sum`
  matches an element against itself."
- The invariant that makes the algorithm correct, stated as an invariant.
- Why the obvious cheaper thing fails, with the input that breaks it.
- A number or bound that decides the approach: "n <= 20 is the tell for bitmask DP".
- The one line that changes between this problem and its neighbor.
- A genuine surprise: an O(n) that looks O(n^2), a greedy that turns out provable, a problem that
  is secretly binary search.

Cut on sight:
- "This problem asks us to find..." The reader has the problem open.
- "This is a classic dynamic programming problem." Says nothing.
- Restating the code in English. The code is one file over.
- Complexity with no reasoning when the reasoning is the interesting part.
- Encouragement, transitions, and any sentence about the notes themselves.

## Voice

Read `/home/shree/.claude/skills/human-writing/SKILL.md` and apply it. The rules that bite hardest here:

- No em dashes or en dashes. ASCII apostrophes and quotes only. No emoji.
- No "at its core", "it is worth noting", "this highlights", "crucial", "robust", "seamless", "leverage",
  "delve", "not just X but Y".
- No clause-as-subject on a linking verb. "Tracking the window maximum is what makes this O(n)" is the
  tell. Write "A monotonic deque keeps the window max in O(1) per step, so the whole scan is O(n)."
- Bold marks a label, never emphasis mid-sentence.
- Say the specific thing. "Watch out for overflow" is filler. "`lo + (hi - lo) / 2`, because
  `(lo + hi) / 2` overflows at hi near INT_MAX" is a note.

Before you finish, run:

```bash
rg -n -P "\x{2014}|\x{2013}|\x{2026}|\x{201C}|\x{201D}|\x{2018}|\x{2019}" bank/<slug>/notes.md
```

Fix every hit. Then read the file top to bottom and delete any line that does not teach something.
Roughly one line in four should go.

## Commit each note as you finish it

Read the committing section of `CLAUDE.md`. One commit per note, plus a separate commit for any
later edit:

```bash
tools/commit.sh "coin-change: notes on the base case and why greedy fails" bank/coin-change/notes.md
tools/commit.sh "coin-change: cut the restated complexity line" bank/coin-change/notes.md
tools/commit.sh "coin-change: mark notes done" bank/coin-change/meta.json
```

Never call raw `git`. Set `notes_status` to `done` in `bank/<slug>/meta.json` and touch nothing else
in that file.

## Before you write

Read `bank/<slug>/solution.cpp` (and any `.py`/`.java`) plus `meta.json`. The notes must match the
code that is actually there: same approach names, same complexity, same variable names when you cite
a line. If the solution has three approaches, the notes say which one you would write in an interview
and why the others exist.

If `legacy/blind75/notes/` or `legacy/blind75/solutions/` covers this problem, read it. It is prior
work by the same person. Reuse the observations that are good, and do not contradict it silently.
