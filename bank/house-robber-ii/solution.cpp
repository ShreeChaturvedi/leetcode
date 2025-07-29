// house-robber-ii | LC 213 | Medium | https://leetcode.com/problems/house-robber-ii/
// Approaches: 1) two linear passes over the two open ranges  <- primary
// C++ only: it is House Robber I called twice.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: reduce to House Robber I on two windows. Time O(n), Space O(1). PRIMARY.
// The circle only matters because house 0 and house n-1 are adjacent, so they cannot both be
// robbed. Split on that single fact: either house 0 is out (rob [1, n-1]) or house n-1 is out
// (rob [0, n-2]). Both windows are plain lines. n == 1 is the one case where the two windows
// are empty and must be handled separately.
class Solution {
public:
    int rob(vector<int>& nums) {
        int n = nums.size();
        if (n == 0) return 0;
        if (n == 1) return nums[0];
        return max(robLine(nums, 0, n - 2), robLine(nums, 1, n - 1));
    }
private:
    int robLine(const vector<int>& nums, int lo, int hi) {   // inclusive range
        int skip = 0, take = 0;
        for (int i = lo; i <= hi; ++i) {
            int cur = max(take, skip + nums[i]);
            skip = take;
            take = cur;
        }
        return take;
    }
};

#ifndef LEETCODE_SUBMIT
static int bruteCirc(const vector<int>& nums) {   // bitmask reference, small inputs only
    int n = nums.size(), best = 0;
    for (int m = 0; m < (1 << n); ++m) {
        bool ok = true;
        for (int i = 0; i < n && ok; ++i)
            if ((m >> i & 1) && (m >> ((i + 1) % n) & 1) && n > 1) ok = false;
        if (!ok) continue;
        int s = 0;
        for (int i = 0; i < n; ++i) if (m >> i & 1) s += nums[i];
        best = max(best, s);
    }
    return best;
}
static void check(vector<int> nums, int want) { assert(Solution().rob(nums) == want); }
int main() {
    check({2, 3, 2}, 3);                          // sample 1: cannot take both 2s, they touch
    check({1, 2, 3, 1}, 4);                       // sample 2: houses 0 and 2
    check({1, 2, 3}, 3);                          // sample 3
    check({1}, 1);                                // single house: neither window exists
    check({1, 2}, 2);                             // two houses, both adjacent to each other
    check({0, 0, 0}, 0);
    check({200, 3, 140, 20, 10}, 340);            // takes 0 and 2, must not also take 4
    {                                             // n and values at the stated limits
        vector<int> a(100, 1000);
        check(a, 50000);
    }
    {                                             // randomized cross-check against the bitmask brute
        mt19937 rng(11);
        for (int t = 0; t < 300; ++t) {
            int n = rng() % 12 + 1;
            vector<int> a(n);
            for (int& x : a) x = rng() % 30;
            assert(Solution().rob(a) == bruteCirc(a));
        }
    }
    puts("house-robber-ii: ok");
}
#endif
