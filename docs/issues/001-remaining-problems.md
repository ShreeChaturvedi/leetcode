---
title: "Solve the remaining 51 problems"
labels: pass-1, solving
---

Pass 1 stands at **612 of 666 solved and verified**. The 51 below are untouched: no solution file, `status: todo` in `meta.json`.

Breakdown: 15 Hard, 36 Medium.

## Process

`tools/SOLVER-BRIEF.md` is the contract. The short version:

```bash
python3 tools/next_work.py 8 --label <who>   # claim a batch, collision-free
python3 tools/lcget.py <slug> --full         # real statement, never WebFetch the problem page
python3 tools/verify.py <slug>...            # must pass before status: done
```

Batch size 6-8 per agent, 3-4 agents at a time. Larger fan-outs were tried and the failure mode
is a session limit killing agents mid-file; smaller batches lose less. Everything an agent
finishes is already committed, so a killed agent costs only its in-flight file.

Two conventions worth carrying forward, both of which found real bugs:

- Write hints as things to *check*, not claims to trust. Roughly a third of the per-problem
  hints given during pass 1 were wrong (invented overflows, misattributed traps, wrong
  difficulty), and agents caught them because the brief told them to verify and push back.
- When a plausible wrong solution passes every official sample, keep it as a `SolutionXxxWRONG`
  class with a constructed separating input. When the samples already separate it, say so
  instead of inventing a redundant case.

## Broken: committed as verified, but verify.py fails them

These have solution files and were marked done in error during recovery from a session-limit
kill. Each needs its assert diagnosed and either the solution or the expectation fixed. Do not
weaken an assert without showing the expectation was wrong.

- `cache-with-time-limit` (Medium): MARKED DONE IN ERROR. Recovered from a session-limit kill and committed as verified, but verify.py fails it: solution.js throws at line 114 in its own assert block. The claim was wrong, not the check.
- `find-missing-and-repeated-values` (Easy): MARKED DONE IN ERROR. Recovered from a session-limit kill and committed as verified, but verify.py fails it: solution.cpp assert fails. The claim was wrong, not the check.
- `minimum-initial-energy-to-finish-tasks` (Hard): MARKED DONE IN ERROR. Recovered from a session-limit kill and committed as verified, but verify.py fails it: solution.cpp:83 assert `minimumEffort(a) == want` fails. The claim was wrong, not the check.

## Remaining

| Slug | Diff | Companies | Topics |
|------|------|-----------|--------|
| `24-game` | H | Google | Array, Math, Backtracking |
| `count-of-smaller-numbers-after-self` | H | Google | Array, Binary Search, Divide and Conquer |
| `critical-connections-in-a-network` | H | Google | Depth-First Search, Graph Theory, Biconnected Component |
| `jump-game-v` | H | Google | Array, Dynamic Programming, Sorting |
| `kth-ancestor-of-a-tree-node` | H | Google | Binary Search, Dynamic Programming, Bit Manipulation |
| `longest-increasing-subsequence-ii` | H | Google | Array, Divide and Conquer, Dynamic Programming |
| `maximum-subarray-sum-after-at-most-k-swaps` | H | Google | - |
| `maximum-total-subarray-value-ii` | H | Google | Array, Greedy, Segment Tree |
| `number-of-good-paths` | H | Google | Array, Hash Table, Tree |
| `remove-boxes` | H | Google | Array, Dynamic Programming, Memoization |
| `russian-doll-envelopes` | H | Google | Array, Binary Search, Dynamic Programming |
| `scramble-string` | H | Google | String, Dynamic Programming |
| `shortest-path-to-get-all-keys` | H | Google | Array, Bit Manipulation, Breadth-First Search |
| `stone-game-iii` | H | Google | Array, Math, Dynamic Programming |
| `sum-of-distances-in-tree` | H | Google | Dynamic Programming, Tree, Depth-First Search |
| `factorial-trailing-zeroes` | M | Google | Math |
| `find-all-duplicates-in-an-array` | M | Google | Array, Hash Table, Sorting |
| `find-leaves-of-binary-tree` | M | Google | Tree, Depth-First Search, Binary Tree |
| `find-players-with-zero-or-one-losses` | M | Google | Array, Hash Table, Sorting |
| `flatten-binary-tree-to-linked-list` | M | Google | Linked List, Stack, Tree |
| `largest-divisible-subset` | M | Google | Array, Math, Dynamic Programming |
| `lexicographical-numbers` | M | Google | Depth-First Search, Trie |
| `maximum-absolute-sum-of-any-subarray` | M | Google | Array, Dynamic Programming |
| `maximum-gap` | M | Google | Array, Sorting, Bucket Sort |
| `maximum-good-subarray-sum` | M | Google | Array, Hash Table, Prefix Sum |
| `maximum-level-sum-of-a-binary-tree` | M | Google | Tree, Depth-First Search, Breadth-First Search |
| `maximum-points-you-can-obtain-from-cards` | M | Google | Array, Sliding Window, Prefix Sum |
| `maximum-sum-obtained-of-any-permutation` | M | Google | Array, Greedy, Sorting |
| `min-cost-to-connect-all-points` | M | Google | Array, Union-Find, Graph Theory |
| `minimum-add-to-make-parentheses-valid` | M | Google | String, Stack, Greedy |
| `minimum-area-rectangle-ii` | M | Google | Array, Hash Table, Math |
| `minimum-cost-for-tickets` | M | Google | Array, Dynamic Programming |
| `minimum-genetic-mutation` | M | Google | Hash Table, String, Breadth-First Search |
| `minimum-limit-of-balls-in-a-bag` | M | Google | Array, Binary Search |
| `minimum-score-of-a-path-between-two-cities` | M | Google | Depth-First Search, Breadth-First Search, Union-Find |
| `minimum-time-to-complete-trips` | M | Google | Array, Binary Search |
| `number-of-closed-islands` | M | Google | Array, Depth-First Search, Breadth-First Search |
| `number-of-longest-increasing-subsequence` | M | Google | Array, Dynamic Programming, Binary Indexed Tree |
| `partition-list` | M | Google | Linked List, Two Pointers |
| `predict-the-winner` | M | Google | Array, Math, Dynamic Programming |
| `reach-a-number` | M | Google | Math, Binary Search |
| `restaurant-growth` | M | Google | Database |
| `reverse-nodes-in-even-length-groups` | M | Google | Linked List |
| `rotating-the-box` | M | Google | Array, Two Pointers, Matrix |
| `simplify-path` | M | Google | String, Stack |
| `single-threaded-cpu` | M | Google | Array, Sorting, Heap (Priority Queue) |
| `solving-questions-with-brainpower` | M | Google | Array, Dynamic Programming |
| `strictly-palindromic-number` | M | Google | Math, Two Pointers, Brainteaser |
| `subarray-sums-divisible-by-k` | M | Google | Array, Hash Table, Prefix Sum |
| `super-pow` | M | Google | Math, Divide and Conquer |
| `swap-adjacent-in-lr-string` | M | Google | Two Pointers, String |
