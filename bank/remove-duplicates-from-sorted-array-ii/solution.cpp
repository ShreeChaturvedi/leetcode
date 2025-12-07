// remove-duplicates-from-sorted-array-ii | LC 80 | Medium | https://leetcode.com/problems/remove-duplicates-from-sorted-array-ii/
// Approaches: 1) write pointer, compare against nums[w - 2] O(n)  <- primary
//             2) the same thing with an explicit run counter, the version you derive first
// C++ only: nothing here needs a second language.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: single write cursor, look back two slots. Time O(n), Space O(1). PRIMARY.
// The whole trick, and the only line that differs from LC 26 (`remove-duplicates-from-sorted-array`),
// is what you compare against. There you compare nums[i] to nums[w - 1] and keep it if different.
// Here you compare nums[i] to nums[w - 2].
//
// Why that works: the kept prefix nums[0..w) is itself sorted, so its last two entries are the last
// two copies written of whatever value is currently running. If nums[i] differs from nums[w - 2],
// then at most one copy of nums[i] sits in the kept prefix, so a second copy is allowed. If it
// equals nums[w - 2], two copies are already there and this one is dropped. No counter, no reset,
// no special case at a value change: the array's own sortedness carries the count.
//
// w < 2 short-circuits the first two elements in, which is correct since any two elements are at
// most two copies of one value.
//
// Reading nums[i] into a local first matters in principle: w <= i always (the cursor never outruns
// the reader), so the write cannot clobber an unread cell, but the invariant is worth stating.
// Generalizes to "keep at most k" by comparing against nums[w - k].
class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        int w = 0;
        for (int v : nums)
            if (w < 2 || nums[w - 2] != v) nums[w++] = v;
        return w;
    }
};

// ===== Approach 2: explicit run counter. Time O(n), Space O(1). Kept for the derivation.
// The version most people write first: track how many copies of the current value have been kept,
// reset on a value change. Correct, but it carries two pieces of state where approach 1 carries
// none, and the reset is exactly the line people forget.
class SolutionCounter {
public:
    int removeDuplicates(vector<int>& nums) {
        if (nums.empty()) return 0;
        int w = 1, run = 1;
        for (size_t i = 1; i < nums.size(); ++i) {
            if (nums[i] == nums[i - 1]) ++run;
            else run = 1;                       // forget this and every duplicate survives
            if (run <= 2) nums[w++] = nums[i];
        }
        return w;
    }
};

#ifndef LEETCODE_SUBMIT
// The judge checks only nums[0..k) and ignores the tail, so compare that prefix.
static bool check(vector<int> nums, vector<int> want) {
    vector<int> copy = nums;
    int k = Solution().removeDuplicates(nums);
    if (k != (int)want.size()) return false;
    if (!equal(want.begin(), want.end(), nums.begin())) return false;
    int k2 = SolutionCounter().removeDuplicates(copy);
    return k2 == k && equal(want.begin(), want.end(), copy.begin());
}

int main() {
    {   // sample 1
        assert(check({1, 1, 1, 2, 2, 3}, {1, 1, 2, 2, 3}));
    }
    {   // sample 2
        assert(check({0, 0, 1, 1, 1, 1, 2, 3, 3}, {0, 0, 1, 1, 2, 3, 3}));
    }
    {   // n == 1, the stated minimum
        assert(check({5}, {5}));
    }
    {   // already all-distinct: nothing is removed
        assert(check({-3, -1, 0, 4, 9}, {-3, -1, 0, 4, 9}));
    }
    {   // exactly two of everything: also nothing removed, the boundary of the rule
        assert(check({1, 1, 2, 2, 3, 3}, {1, 1, 2, 2, 3, 3}));
    }
    {   // one value repeated the whole way: collapses to two
        assert(check(vector<int>(20, 7), {7, 7}));
    }
    {   // two elements, both the same: the w < 2 short circuit
        assert(check({4, 4}, {4, 4}));
    }
    {   // the case that breaks a naive nums[w-1] comparison (which is LC 26's rule):
        // that would return {1,2} here instead of keeping the second 1 and the second 2
        assert(check({1, 1, 2, 2}, {1, 1, 2, 2}));
    }
    {   // value-range boundaries, -1e4 .. 1e4
        assert(check({-10000, -10000, -10000, 10000, 10000, 10000}, {-10000, -10000, 10000, 10000}));
    }
    {   // randomized cross-check against a straightforward rebuild-with-a-map oracle
        mt19937 rng(80);
        for (int t = 0; t < 500; ++t) {
            int n = 1 + rng() % 20;
            vector<int> a(n);
            for (int& v : a) v = (int)(rng() % 5);
            sort(a.begin(), a.end());
            vector<int> want;
            map<int, int> seen;
            for (int v : a) if (++seen[v] <= 2) want.push_back(v);
            assert(check(a, want));
        }
    }
    {   // stress at the stated limit: n = 3e4, all one value
        vector<int> a(30000, 1);
        int k = Solution().removeDuplicates(a);
        assert(k == 2 && a[0] == 1 && a[1] == 1);
    }
    puts("remove-duplicates-from-sorted-array-ii: ok");
}
#endif
