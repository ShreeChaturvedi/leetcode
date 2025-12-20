// minimum-operations-to-make-array-non-decreasing | LC 3914 | Medium | https://leetcode.com/problems/minimum-operations-to-make-array-non-decreasing/
// Approaches: 1) constructive suffix-add simulation O(n)  2) sum of the drops, one pass O(n)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: sum of the drops. Time O(n), Space O(1). PRIMARY.
// An op "add x to nums[l..r]" changes the adjacent difference d[i] = nums[i+1] - nums[i]
// by +x at i = l-1 and by -x at i = r. Only d[i] < 0 needs fixing, and the only way to raise
// d[i] is an op whose left end is l = i+1. Distinct drops need distinct left ends, so the
// total x is at least sum of the deficits -deficit(i) = nums[i] - nums[i+1] over all drops.
// That bound is attained: fix the drops left to right with op [i+1 .. n-1], which never
// touches any difference at an index >= i+1, so the original drops are exactly the work.
// n <= 1e5 and nums[i] <= 1e9, so the answer reaches ~1e14. long long, not int.
class Solution {
public:
    long long minOperations(vector<int>& nums) {
        long long total = 0;
        for (size_t i = 0; i + 1 < nums.size(); ++i)
            if (nums[i] > nums[i + 1]) total += (long long)nums[i] - nums[i + 1];
        return total;
    }
};

// ===== Approach 1: constructive. Time O(n), Space O(1). Kept because it is the proof of
// achievability: it actually performs the suffix additions and leaves a non-decreasing array.
// Carrying `lift` (the running total added to the current suffix) avoids rewriting the array.
class SolutionSim {
public:
    long long minOperations(vector<int>& nums) {
        long long total = 0, lift = 0, prev = nums.empty() ? 0 : nums[0];
        for (size_t i = 1; i < nums.size(); ++i) {
            long long cur = nums[i] + lift;
            if (cur < prev) { long long need = prev - cur; total += need; lift += need; cur = prev; }
            prev = cur;
        }
        return total;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // sample 1
        vector<int> a{3, 3, 2, 1};
        assert(Solution().minOperations(a) == 2);
        assert(SolutionSim().minOperations(a) == 2);
    }
    {   // sample 2: one op over a whole suffix
        vector<int> a{5, 1, 2, 3};
        assert(Solution().minOperations(a) == 4);
        assert(SolutionSim().minOperations(a) == 4);
    }
    {   // n == 1, the stated minimum
        vector<int> a{7};
        assert(Solution().minOperations(a) == 0);
        assert(SolutionSim().minOperations(a) == 0);
    }
    {   // already non-decreasing, and all-equal
        vector<int> a{1, 2, 2, 5, 5, 9};
        assert(Solution().minOperations(a) == 0);
        vector<int> b(1000, 4);
        assert(Solution().minOperations(b) == 0);
    }
    {   // strictly decreasing at the value limit: 1e9 down to 1 in one drop, then n-2 drops of 0
        vector<int> a{1000000000, 1};
        assert(Solution().minOperations(a) == 999999999LL);
    }
    {   // overflow guard: 1e5 elements alternating 1e9 / 1, so 5e4 drops of 999999999
        int n = 100000;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) a[i] = (i % 2 == 0) ? 1000000000 : 1;
        long long want = 999999999LL * (n / 2);
        assert(want > INT_MAX);
        assert(Solution().minOperations(a) == want);
        assert(SolutionSim().minOperations(a) == want);
    }
    {   // stress: the closed form must match the constructive simulation
        mt19937 rng(20260726);
        for (int t = 0; t < 2000; ++t) {
            int n = 1 + (int)(rng() % 9);
            vector<int> a(n);
            for (int &v : a) v = 1 + (int)(rng() % 20);
            assert(Solution().minOperations(a) == SolutionSim().minOperations(a));
        }
    }
    puts("minimum-operations-to-make-array-non-decreasing: ok");
}
#endif
