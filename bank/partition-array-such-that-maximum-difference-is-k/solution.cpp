// partition-array-such-that-maximum-difference-is-k | LC 2294 | Medium
// https://leetcode.com/problems/partition-array-such-that-maximum-difference-is-k/
// Approaches: 1) sort, then greedy runs anchored on the smallest unused value O(n log n) <- primary
//             2) counting sort over the value range, O(n + maxV), since nums[i] <= 1e5
// The pieces are SUBSEQUENCES, so order in nums is irrelevant and only the multiset matters. That is
// the whole unlock: sort, and every optimal partition can be rewritten as contiguous runs of the
// sorted array (if two values are in different groups, any value between them can join either, so
// sliding it into the lower group never hurts).
// Then it is interval covering: anchor at the smallest value not yet covered, take everything up to
// anchor + k, repeat. Two traps, both of which the samples happen to catch:
//   - compare against the RUN'S ANCHOR, not the previous element. Adjacent gaps of 1 in [1,2,3,5,6]
//     with k = 2 look fine pairwise but 6 - 1 = 5 is not.
//   - the split test is `x - anchor > k`, not `>= k`. The difference is allowed to equal k.
// Duplicates are allowed and k can be 0, so a run can be a block of equal values (sample 3).
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sort + greedy runs. Time O(n log n), Space O(1) beyond the sort. PRIMARY.
class Solution {
public:
    int partitionArray(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());
        int groups = 1, anchor = nums[0];                // nums is non-empty
        for (int x : nums) {
            if (x - anchor > k) {                        // x cannot join the run anchored at anchor
                ++groups;
                anchor = x;                              // x anchors the next run
            }
        }
        return groups;
    }
};

// ===== Approach 2: counting sort. Time O(n + maxV), Space O(maxV).
// 0 <= nums[i] <= 1e5, so the values fit in a 100001-slot histogram and the sort disappears. Beats
// approach 1 when n is much larger than the value range; here n <= 1e5 too, so it is a wash, but it
// is the version to reach for when the values are bounded and n is not.
class SolutionCounting {
public:
    int partitionArray(vector<int>& nums, int k) {
        const int V = 100001;
        vector<char> seen(V, 0);
        for (int x : nums) seen[x] = 1;
        int groups = 0;
        for (int v = 0; v < V; ++v) {
            if (!seen[v]) continue;
            ++groups;
            // Everything in [v, v + k] joins this run. Jump past it.
            long long stop = (long long)v + k;
            while (v + 1 < V && (long long)(v + 1) <= stop) ++v;
        }
        return groups;
    }
};

// ===== Approach 3: brute-force optimum by DP over the sorted array. Time O(n^2), Space O(n).
// dp[i] = fewest groups covering the first i sorted values, minimized over every legal run start.
// It assumes only that groups are contiguous in sorted order (proved above), never that greedy is
// optimal, so it is the oracle the randomized test checks the greedy against.
class SolutionDP {
public:
    int partitionArray(vector<int>& nums, int k) {
        vector<int> a = nums;
        sort(a.begin(), a.end());
        int n = (int)a.size();
        vector<int> dp(n + 1, INT_MAX);
        dp[0] = 0;
        for (int i = 1; i <= n; ++i)
            for (int j = i - 1; j >= 0; --j) {
                if (a[i - 1] - a[j] > k) break;          // run a[j..i-1] is too wide
                if (dp[j] != INT_MAX) dp[i] = min(dp[i], dp[j] + 1);
            }
        return dp[n];
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    Solution sol;
    SolutionCounting cs;
    SolutionDP dp;

    {   vector<int> a{3, 6, 1, 2, 5};  assert(sol.partitionArray(a, 2) == 2); }   // sample 1
    {   vector<int> a{1, 2, 3};        assert(sol.partitionArray(a, 1) == 2); }   // sample 2
    {   vector<int> a{2, 2, 4, 5};     assert(sol.partitionArray(a, 0) == 3); }   // sample 3
    {   vector<int> a{3, 6, 1, 2, 5};  assert(cs.partitionArray(a, 2) == 2); }
    {   vector<int> a{2, 2, 4, 5};     assert(cs.partitionArray(a, 0) == 3); }
    {   vector<int> a{2, 2, 4, 5};     assert(dp.partitionArray(a, 0) == 3); }

    // Single element, and every element identical: one group regardless of k.
    {   vector<int> a{7};              assert(sol.partitionArray(a, 0) == 1); }
    {   vector<int> a(50, 9);          assert(sol.partitionArray(a, 0) == 1); }

    // The boundary is inclusive: a spread of exactly k is one group, k + 1 is two.
    {   vector<int> a{0, 5};           assert(sol.partitionArray(a, 5) == 1); }
    {   vector<int> a{0, 6};           assert(sol.partitionArray(a, 5) == 2); }

    // Anchor-vs-previous-element: adjacent gaps are all 1 but the span is 4.
    {   vector<int> a{1, 2, 3, 4, 5};  assert(sol.partitionArray(a, 2) == 2); }   // {1,2,3} {4,5}
    {   vector<int> a{1, 2, 3, 4, 5};  assert(sol.partitionArray(a, 0) == 5); }
    {   vector<int> a{1, 2, 3, 4, 5};  assert(dp.partitionArray(a, 0) == 5); }

    // Extremes of the stated ranges: value 0, value 1e5, k = 1e5 swallowing everything.
    {   vector<int> a{0, 100000};      assert(sol.partitionArray(a, 100000) == 1); }
    {   vector<int> a{0, 100000};      assert(sol.partitionArray(a, 99999) == 2); }
    {   vector<int> a{0, 100000};      assert(cs.partitionArray(a, 100000) == 1); }

    // Randomized: greedy against the DP optimum, dense values so runs overlap in interesting ways.
    {
        mt19937 rng(2294);
        for (int trial = 0; trial < 4000; ++trial) {
            int n = 1 + (int)(rng() % 30);
            int k = (int)(rng() % 6);
            vector<int> a(n);
            for (int &x : a) x = (int)(rng() % 20);
            vector<int> b = a, c = a;
            int want = dp.partitionArray(a, k);
            assert(sol.partitionArray(b, k) == want);
            assert(cs.partitionArray(c, k) == want);
        }
    }

    // n and the value range both at the stated limit. 1e5 distinct values, k = 9, so the answer is
    // ceil(100000 / 10) = 10000. Would time out at O(n^2).
    {
        vector<int> a(100000);
        iota(a.begin(), a.end(), 0);
        mt19937 rng(1);
        shuffle(a.begin(), a.end(), rng);
        vector<int> b = a;
        assert(sol.partitionArray(a, 9) == 10000);
        assert(cs.partitionArray(b, 9) == 10000);
    }
    // Same size, k = 0, all distinct: every element is its own group.
    {
        vector<int> a(100000);
        iota(a.begin(), a.end(), 1);
        assert(sol.partitionArray(a, 0) == 100000);
    }

    puts("partition-array-such-that-maximum-difference-is-k: ok");
}
#endif
