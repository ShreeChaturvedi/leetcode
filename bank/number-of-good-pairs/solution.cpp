// number-of-good-pairs | LC 1512 | Easy | https://leetcode.com/problems/number-of-good-pairs/
// Approaches: 1) running count, one pass O(n)  <- primary   2) frequency table + nC2 O(n + V)
//             3) brute force over all pairs O(n^2), kept for the derivation
// C++ only.
//
// The pair condition is nums[i] == nums[j] AND i < j, so "good pairs" are unordered pairs of equal
// values: a value appearing c times contributes c * (c - 1) / 2, not c * (c - 1) and not c^2. Sample 2
// separates all three readings on its own ([1,1,1,1] is 6, while c*(c-1) = 12 and c^2 = 16), so there
// is no extra wrong-solution case to build here.
//
// Sizes: n <= 100 and nums[i] in [1, 100], so the answer maxes out at 100 * 99 / 2 = 4950. int is
// plenty and O(n^2) would pass the judge fine. The one-pass version is still the one to know, because
// it is the same trick as two-sum and it is what generalises when n is 10^5.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: running frequency, one pass. Time O(n), Space O(V). PRIMARY.
// When j is reached, cnt[nums[j]] is exactly the number of earlier indices i < j holding the same
// value, and every one of them forms a good pair with j. Add first, then increment: incrementing
// first would count the pair (j, j) with itself.
// cnt is an array and not a hash map because the values are stated to be in [1, 100].
class Solution {
public:
    int numIdenticalPairs(vector<int>& nums) {
        int cnt[101] = {0};
        int good = 0;
        for (int v : nums) good += cnt[v]++;    // post-increment: count the earlier ones, then join them
        return good;
    }
};

// ===== Approach 2: count everything first, then sum c choose 2. Time O(n + V), Space O(V).
// The closed form the hint points at. Same answer, one line of arithmetic instead of the incremental
// argument. c * (c - 1) / 2 is always exact in integers because c and c - 1 cannot both be odd.
class SolutionChoose2 {
public:
    int numIdenticalPairs(vector<int>& nums) {
        int cnt[101] = {0};
        for (int v : nums) ++cnt[v];
        int good = 0;
        for (int c : cnt) good += c * (c - 1) / 2;
        return good;
    }
};

// ===== Approach 3: brute force over all i < j. Time O(n^2), Space O(1). Kept because it is the
// definition transcribed, and the thing the other two have to agree with on random input.
class SolutionBrute {
public:
    int numIdenticalPairs(vector<int>& nums) {
        int good = 0;
        for (size_t i = 0; i < nums.size(); ++i)
            for (size_t j = i + 1; j < nums.size(); ++j)
                if (nums[i] == nums[j]) ++good;
        return good;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int want) {
    vector<int> a = nums, b = nums, c = nums;
    assert(Solution().numIdenticalPairs(a) == want);
    assert(SolutionChoose2().numIdenticalPairs(b) == want);
    assert(SolutionBrute().numIdenticalPairs(c) == want);
}

int main() {
    check({1, 2, 3, 1, 1, 3}, 4);           // sample 1
    check({1, 1, 1, 1}, 6);                 // sample 2: 4 choose 2, not 4 * 3 and not 16
    check({1, 2, 3}, 0);                    // sample 3: all distinct
    check({7}, 0);                          // n = 1, the stated minimum: no pair exists
    check({100, 1, 100, 1}, 2);             // both value bounds, two separate groups of 2
    check({5, 5, 5, 9, 9, 4}, 4);           // several groups of different sizes: 3 + 1 + 0

    {   // n and the answer both at their maxima: 100 copies of one value -> 100 * 99 / 2 = 4950
        vector<int> nums(100, 42);
        check(nums, 4950);
    }
    {   // n at the limit with every value distinct: 0, and the two counting versions must not
        // return 100 by confusing "values seen" with "pairs"
        vector<int> nums(100);
        for (int i = 0; i < 100; ++i) nums[i] = i + 1;
        check(nums, 0);
    }
    {   // randomised agreement between the O(n) counters and the O(n^2) definition
        mt19937 rng(1512);
        for (int t = 0; t < 200; ++t) {
            int n = 1 + (int)(rng() % 100);
            vector<int> nums(n);
            for (int& v : nums) v = 1 + (int)(rng() % 8);    // small alphabet -> lots of collisions
            vector<int> a = nums, b = nums, c = nums;
            int want = SolutionBrute().numIdenticalPairs(c);
            assert(Solution().numIdenticalPairs(a) == want);
            assert(SolutionChoose2().numIdenticalPairs(b) == want);
        }
    }
    puts("number-of-good-pairs: ok");
}
#endif
