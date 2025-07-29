# Scheduled batch: build console fragments 20-40 (Shree, scheduled 2026-07-18 for 23:30)

Execute start to finish without waiting for user input. Shree is away, report results when done.

## Hard constraints (his explicit instructions)
- Use the Workflow tool (he opted into ultracode-style orchestration for this batch).
- EVERY agent() call: `model: 'opus'`, `effort: 'xhigh'`. Builders, verifiers, repairers, all of them. No fable, no sonnet this run.
- No Claude artifacts. The deliverable is the local file `web/index.html`.
- Contract is `/home/shree/dev/leetcode/blind75/web/SPEC.md` (v2, visual-first). No fixed-width integer types anywhere. Prose budgets are hard.
- Do not touch the drill checkboxes in `blind75/README.md`. Do not modify fragments 01-19.

## Process (mirror the proven set2 run)
Script shape reference: `/home/shree/.claude/projects/-home-shree-dev-leetcode-blind75-web/25f21f48-0dd0-49a0-8d59-75be34177f0d/workflows/scripts/blind75-web-set2-wf_29c1924a-ee8.js` (pilot, then pipeline of build -> adversarial verify -> up to 2 repair rounds per fragment, BUILD/VERDICT schemas). Adapt prompts, keep the loop.
1. Pilot problem 25 (invert binary tree). It forces the tree-SVG pattern that dominates this batch. Verify strictly, halt if it fails twice.
2. Fan out the remaining 20 problems through the same build -> verify -> repair pipeline. The concurrency cap queues them fine.
3. Builder prompts must include per-problem approach segs, an animation brief with line sync, pitfall material, and point at SPEC plus the exemplar `web/fragments/18-reverse-linked-list/`. Voice sources: `solutions/13_*.cpp`, `solutions/14_*.cpp`.
4. After the workflow: `python3 web/build.py` (expect 31 problems). Serve web/ on localhost (`python3 -m http.server`, playwright-cli blocks file://), then playwright-cli: zero console errors, section/anim/seg counts, step 2 animations checking `.ln.hl` line sync, screenshots BOTH themes and actually read them. Fix nits inline, rebuild, close browser and server.
5. Trivial verifier nits (reveal a sentence long, a state count of 25): fix inline or note them, do not rerun the fleet.

## Fragment notes for this batch
- Tree drawing: svg helper, circles + lines, x from inorder index, y from depth, node text 16px+. Reuse one layout approach across tree fragments so they feel like one system.
- Displayed snippets may assume `struct ListNode { int val; ListNode* next; };` or `struct TreeNode { int val; TreeNode* left; TreeNode* right; };` with a comment saying so. cpp/ proofs define them.
- Hards (23, 34, 35, 38) get the full treatment, single approach is fine when only one is worth knowing.

## Problems (num, slug, title, difficulty, category, anim seed)
- 20 linked-list-cycle, Linked List Cycle, E, Linked list. Floyd slow/fast pointers lapping on a cycle, meet in --bad then explain.
- 21 reorder-list, Reorder List, M, Linked list. Three phases: middle split, reverse back half, zipper merge. Phase label per state.
- 22 remove-nth-node, Remove Nth Node From End of List, M, Linked list. Two pointers n apart with dummy head, gap visible.
- 23 merge-k-sorted-lists, Merge K Sorted Lists, H, Linked list. Two segs: min-heap of k heads, pairwise divide and conquer. Heap version animated.
- 24 valid-parentheses, Valid Parentheses, E, Stack. Stack column growing/popping per char, mismatch in --bad.
- 25 invert-binary-tree, Invert Binary Tree, E, Trees. Recursive swap wave down the tree, swapped pairs flash --accent.
- 26 max-depth, Maximum Depth of Binary Tree, E, Trees. DFS return values bubbling up as node labels.
- 27 same-tree, Same Tree, E, Trees. Two trees compared node by node in lockstep, mismatch case in --bad.
- 28 subtree-of-another-tree, Subtree of Another Tree, E, Trees. Anchor scan + same-tree check at each candidate root.
- 29 lca-of-bst, Lowest Common Ancestor of a BST, M, Trees. Walk from root, split point where p and q diverge in --ok.
- 30 level-order-traversal, Binary Tree Level Order Traversal, M, Trees. Queue strip below the tree, level bands shading as consumed.
- 31 validate-bst, Validate Binary Search Tree, M, Trees. (lo, hi) bounds narrowing per node, violation in --bad. Pitfall: comparing only to parent.
- 32 kth-smallest-bst, Kth Smallest Element in a BST, M, Trees. Inorder walk with a countdown k, stop highlighted.
- 33 build-tree-pre-in, Construct Binary Tree From Preorder and Inorder, M, Trees. Preorder cursor picks root, inorder split left/right ranges shaded.
- 34 max-path-sum, Binary Tree Maximum Path Sum, H, Trees. Per-node best-through vs best-here, negative pruning to 0, global best tracked.
- 35 serialize-deserialize, Serialize and Deserialize Binary Tree, H, Trees. Preorder with null markers streaming to a string, then rebuild consuming it.
- 36 implement-trie, Implement Trie, M, Tries. Nodes materializing per inserted char, terminal flag, search vs startsWith divergence.
- 37 add-search-words, Design Add and Search Words, M, Tries. Dot wildcard fanning out across children.
- 38 word-search-ii, Word Search II, H, Tries. Grid DFS pruned by trie, visited cells shaded, found word in --ok.
- 39 combination-sum, Combination Sum, M, Backtracking. Decision tree include/skip with running sum, prune when over target.
- 40 word-search, Word Search, M, Backtracking. Grid DFS with backtrack unwinding visible (cells un-shade on retreat).

## Report format when done
Fragments passed/failed with issue counts, compile status, smoke results, file size, and anything deferred. Terse.
