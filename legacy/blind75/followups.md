# Follow-ups to revisit (spaced-repetition backlog)

Deferred deep-dives — come back to these on a later pass, don't DFS now.

## Deferred: Hard problems (skipping Hards this pass, revisit)
- [ ] #15 Minimum Window Substring `[H]` — sliding window with a "need/have" counter (`required` distinct chars matched).
- [ ] #23 Merge K Sorted Lists `[H]`
- [ ] #34 Binary Tree Maximum Path Sum `[H]`
- [ ] #35 Serialize And Deserialize Binary Tree `[H]`
- [ ] #38 Word Search II `[H]`
- [ ] #41 Find Median From Data Stream `[H]`
- [ ] #48 Alien Dictionary `[H]`

## Top K Frequent Elements (#5)
- [ ] **O(n) bucket-vector**: `vector<vector<int>>` indexed by frequency (0..n), walk from high index down. This is the canonical "beat O(n log n)" answer.
- [ ] **O(n log k) min-heap**: size-k heap of (count, value); the "streaming / can't hold all counts" answer.

## Longest Consecutive Sequence (#8)
- [ ] **Boundary-DP / streaming variant** (the correct form of the naive "cache neighbor lengths" instinct): `unordered_map<int,int>` value->run-length, but on inserting x, read `left=map[x-1]`, `right=map[x+1]`, set `len=left+right+1`, and update ONLY the two endpoints `map[x-left]=map[x+right]=len`. Handles online/streaming insertion where the set-based O(n) scan doesn't apply.

## Contains Duplicate (#1)
- [ ] **Contains Duplicate II** (dup within index dist ≤ k): sliding-window hash set.
- [ ] **Contains Duplicate III** (`|Δval| ≤ t` and `|Δidx| ≤ k`): bucketing by `val/(t+1)`, or ordered-set window with `lower_bound`.
- [ ] **Find the Duplicate Number** (LC 287, values in [1,n], O(1) space, no mutate): Floyd's cycle detection.
- [ ] **Find All Duplicates** (LC 442, values 1..n, O(1) space): index-sign marking.
- [ ] **Streaming / too big for RAM**: Bloom filter or external sort.
