# Proving a two-pointer greedy is correct (the "eliminate the dominated endpoint" argument)

**Where it applies:** converging two-pointer problems where at each step you move *one* of the two
pointers and must justify that you never skip the optimum. Container With Most Water is the canonical
case; the same shape covers Trapping Rain Water and similar "shrinking window over endpoints" problems.

## The argument (Container With Most Water)
State: pointers `left`, `right`; area = `min(h[left], h[right]) * (right - left)`. You move the pointer
at the **shorter** wall inward.

> The area is capped by the **shorter** wall. For that shorter wall, the container you're looking at
> *right now* is the **widest** one it can ever participate in (any other partner is closer, so narrower).
> A narrower container with the same height cap can only be ≤ the current area. So the shorter wall can
> never beat what you've already recorded for it, and you can safely discard it (move its pointer).
> You therefore never lose the optimum.

## Why this is rigorous — it's an exchange/elimination argument
1. You want the max over all pairs `(i, j)`.
2. At the current `(left, right)`, consider the shorter wall (say `left`). Every *un-examined* pair that
   still involves `left` has a partner strictly inside `(left, right)`, hence smaller width, hence area
   `<= min(h[left], h[partner]) * width <= h[left] * (smaller width) <= current area`.
3. So no future pair involving `left` can exceed the area you just recorded. `left` is **dominated** —
   remove it from consideration by advancing it. Nothing optimal is discarded.
4. Each step removes one endpoint from a shrinking interval, so it terminates in O(n).

## The reusable template
When asked "prove your two-pointer greedy is optimal," answer in three moves:
- **What bounds the objective at the current pair?** (here: the shorter wall)
- **Is the current pair the best that the to-be-discarded endpoint can achieve?** (here: yes — it's the
  widest it will ever be)
- **Therefore discarding it loses nothing** → advance that pointer. Induction over the shrinking interval
  finishes the proof.

## Quiz
- Why move the *shorter* wall and not the taller one?
- If both walls are equal height, why is moving either one safe?
- Restate the domination step in one sentence for Trapping Rain Water.
