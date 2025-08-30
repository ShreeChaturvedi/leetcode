// sort-colors | LC 75 | Medium | https://leetcode.com/problems/sort-colors/
// Approaches: 1) Dutch national flag, one pass O(n)  <- primary  2) counting sort, two passes O(n)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: Dutch national flag. Time O(n), Space O(1), single pass. PRIMARY.
// Invariant: [0, lo) is all 0, [lo, i) is all 1, (hi, n) is all 2, [i, hi] is unclassified.
// On a 2 the swapped-in value is unseen, so i does NOT advance; on a 0 it came from the 1-region
// (or is i itself), so advancing is safe.
class Solution {
public:
    void sortColors(vector<int>& nums) {
        int lo = 0, i = 0, hi = (int)nums.size() - 1;
        while (i <= hi) {
            if (nums[i] == 0) swap(nums[lo++], nums[i++]);
            else if (nums[i] == 2) swap(nums[i], nums[hi--]);
            else ++i;
        }
    }
};

// ===== Approach 2: counting sort. Time O(n), Space O(1). Two passes, which the follow-up rules out.
// Simpler to get right, and the obvious first answer: count 0s, 1s, 2s, then overwrite.
class SolutionCount {
public:
    void sortColors(vector<int>& nums) {
        array<int, 3> cnt{};
        for (int x : nums) ++cnt[x];
        int w = 0;
        for (int c = 0; c < 3; ++c)
            for (int i = 0; i < cnt[c]; ++i) nums[w++] = c;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums) {
    vector<int> want = nums, copy = nums;
    sort(want.begin(), want.end());
    Solution().sortColors(nums);
    assert(nums == want);
    SolutionCount().sortColors(copy);
    assert(copy == want);
}
int main() {
    check({2, 0, 2, 1, 1, 0});                            // sample 1
    check({2, 0, 1});                                     // sample 2
    check({0});                                           // single 0
    check({2});                                           // single 2
    check({1, 1, 1, 1});                                  // all the same colour
    check({2, 2, 2, 0, 0, 0});                            // no 1s, maximum swapping
    check({0, 1, 2});                                     // already sorted
    check({2, 1, 0});                                     // exactly reversed
    {                                                     // random cross-check against std::sort
        mt19937 rng(11);
        for (int trial = 0; trial < 500; ++trial) {
            vector<int> a(rng() % 40 + 1);
            for (int& x : a) x = (int)(rng() % 3);
            check(a);
        }
    }
    {                                                     // large: n at the stated 300 limit
        mt19937 rng(3);
        vector<int> a(300);
        for (int& x : a) x = (int)(rng() % 3);
        check(a);
    }
    puts("sort-colors: ok");
}
#endif
