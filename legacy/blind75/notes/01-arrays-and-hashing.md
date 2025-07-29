# Arrays & Hashing — review sheet

**Category mental model:** a hash table turns "does X exist?" / "how many X?" / "where is X?"
from an O(n) scan into an O(1) lookup. You *spend O(n) space to buy O(1) time*. Almost every
problem here is: pick the right key (value, count, sorted-signature, prefix) and store the right
value (bool, count, index, list).

---

## 1. Contains Duplicate `[E]`
**Ask:** any value appear ≥ twice? → return bool.

**Optimal — hash set, one pass:**
```cpp
bool containsDuplicate(vector<int>& nums) {
    unordered_set<int> seen;
    for (int x : nums)
        if (!seen.insert(x).second)   // .second == false → already present
            return true;
    return false;
}
```
- Time O(n) avg, Space O(n). `insert()` returns `{iterator, bool inserted}` — one op does both
  check + add (cheaper than `count` then `insert`).
- Worst-case unordered_set is O(n) per op (adversarial hash collisions) → O(n²). `std::set`
  guarantees O(n log n). Rarely matters in interview; mention it if pressed.

**Branch — no extra space:** sort, scan adjacent pairs. O(n log n) time, O(1) extra (destroys order).
```cpp
sort(nums.begin(), nums.end());
for (int i = 1; i < nums.size(); ++i) if (nums[i]==nums[i-1]) return true;
```

**Follow-up family:**
- **Contains Duplicate II** (dup within index dist ≤ k): sliding window `unordered_set` of size k,
  or `unordered_map<val,lastIndex>` and check `i - last <= k`.
- **Contains Duplicate III** (|nums[i]-nums[j]| ≤ t AND |i-j| ≤ k): bucketing by value/(t+1), or
  `std::set` sliding window with `lower_bound`. This is the "ordered-set sliding window" technique.
- **Find the Duplicate Number** (LC 287, values in [1,n], O(1) space, no modify): Floyd's tortoise
  & hare cycle detection on the value→index mapping. Classic FAANG twist.
- **Find All Duplicates** (LC 442, values 1..n, O(1) space): negate `nums[abs(x)-1]` as a visited mark.
- **Streaming / too big for RAM:** Bloom filter (probabilistic, no false negatives) or external sort.
