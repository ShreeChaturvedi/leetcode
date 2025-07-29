# Blind 75 — Apple Final Round Prep

**Source:** pulled directly from neetcode.io's app bundle (`blind75:!0` flag), not memory. 75/75 verified.
**Interview language:** C++ (CoderPad). **Goal:** max retention + generalizable pattern structures.

## Method (per question)
1. **Pattern / mental model** — the generalizable idea, stated first.
2. **Clarify** — the questions to voice to the interviewer.
3. **Brute force → optimal** — the *why* of each step, not just the answer.
4. **Clean C++** — idiomatic, CoderPad-ready.
5. **Complexity** — time/space + worst-case caveats.
6. **Edge cases** — the ones that bite.
7. **Follow-up family** — variants + the new algorithm each unlocks (quick ack if trivial, full code if it teaches something).

Chat = learn deeply. `notes/*.md` = condensed review sheets (flashcard-style) for the week.

**Web console:** open `web/index.html` in a browser (local file, no artifacts). All 75 problems built and verified. Rebuild after fragment changes with `python3 web/build.py`. Quiz mode `q`, j/k navigation, 1-3 approach switch.

## Progress

### Arrays & Hashing
- [x] 1. Contains Duplicate `[E]`
- [x] 2. Valid Anagram `[E]`
- [x] 3. Two Sum `[E]`
- [x] 4. Group Anagrams `[M]`
- [x] 5. Top K Frequent Elements `[M]` (O(n) bucket + heap follow-ups pending)
- [x] 6. Encode and Decode Strings `[M]`
- [ ] 7. Product of Array Except Self `[M]`
- [x] 8. Longest Consecutive Sequence `[M]`

### Two Pointers
- [x] 9. Valid Palindrome `[E]`
- [x] 10. 3Sum `[M]`
- [x] 11. Container With Most Water `[M]`

### Sliding Window
- [x] 12. Best Time to Buy And Sell Stock `[E]`
- [x] 13. Longest Substring Without Repeating Characters `[M]`
- [~] 14. Longest Repeating Character Replacement `[M]` (taught, re-derive solo)
- [>] 15. Minimum Window Substring `[H]` (deferred in drill, taught in web console)

### Binary Search
- [ ] 16. Find Minimum In Rotated Sorted Array `[M]`
- [ ] 17. Search In Rotated Sorted Array `[M]`

### Linked List
- [ ] 18. Reverse Linked List `[E]`
- [ ] 19. Merge Two Sorted Lists `[E]`
- [ ] 20. Linked List Cycle `[E]`
- [ ] 21. Reorder List `[M]`
- [ ] 22. Remove Nth Node From End of List `[M]`
- [ ] 23. Merge K Sorted Lists `[H]`

### Stack
- [ ] 24. Valid Parentheses `[E]`

### Trees
- [ ] 25. Invert Binary Tree `[E]`
- [ ] 26. Maximum Depth of Binary Tree `[E]`
- [ ] 27. Same Tree `[E]`
- [ ] 28. Subtree of Another Tree `[E]`
- [ ] 29. Lowest Common Ancestor of a BST `[M]`
- [ ] 30. Binary Tree Level Order Traversal `[M]`
- [ ] 31. Validate Binary Search Tree `[M]`
- [ ] 32. Kth Smallest Element In a BST `[M]`
- [ ] 33. Construct Binary Tree From Preorder And Inorder `[M]`
- [ ] 34. Binary Tree Maximum Path Sum `[H]`
- [ ] 35. Serialize And Deserialize Binary Tree `[H]`

### Tries
- [ ] 36. Implement Trie Prefix Tree `[M]`
- [ ] 37. Design Add And Search Words Data Structure `[M]`
- [ ] 38. Word Search II `[H]`

### Backtracking
- [ ] 39. Combination Sum `[M]`
- [ ] 40. Word Search `[M]`

### Heap / Priority Queue
- [ ] 41. Find Median From Data Stream `[H]`

### Graphs
- [ ] 42. Number of Islands `[M]`
- [ ] 43. Clone Graph `[M]`
- [ ] 44. Pacific Atlantic Water Flow `[M]`
- [ ] 45. Course Schedule `[M]`
- [ ] 46. Graph Valid Tree `[M]`
- [ ] 47. Number of Connected Components `[M]`

### Advanced Graphs
- [ ] 48. Alien Dictionary `[H]`

### 1-D Dynamic Programming
- [ ] 49. Climbing Stairs `[E]`
- [ ] 50. House Robber `[M]`
- [ ] 51. House Robber II `[M]`
- [ ] 52. Longest Palindromic Substring `[M]`
- [ ] 53. Palindromic Substrings `[M]`
- [ ] 54. Decode Ways `[M]`
- [ ] 55. Coin Change `[M]`
- [ ] 56. Maximum Product Subarray `[M]`
- [ ] 57. Word Break `[M]`
- [ ] 58. Longest Increasing Subsequence `[M]`

### 2-D Dynamic Programming
- [ ] 59. Unique Paths `[M]`
- [ ] 60. Longest Common Subsequence `[M]`

### Greedy
- [ ] 61. Maximum Subarray `[M]`
- [ ] 62. Jump Game `[M]`

### Intervals
- [ ] 63. Insert Interval `[M]`
- [ ] 64. Merge Intervals `[M]`
- [ ] 65. Non Overlapping Intervals `[M]`
- [ ] 66. Meeting Rooms `[E]`
- [ ] 67. Meeting Rooms II `[M]`

### Bit Manipulation
- [ ] 68. Number of 1 Bits `[E]`
- [ ] 69. Counting Bits `[E]`
- [ ] 70. Reverse Bits `[E]`
- [ ] 71. Missing Number `[E]`
- [ ] 72. Sum of Two Integers `[M]`

### Math & Geometry
- [ ] 73. Rotate Image `[M]`
- [ ] 74. Spiral Matrix `[M]`
- [ ] 75. Set Matrix Zeroes `[M]`
