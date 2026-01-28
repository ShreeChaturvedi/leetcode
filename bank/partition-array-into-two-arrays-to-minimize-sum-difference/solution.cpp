// partition-array-into-two-arrays-to-minimize-sum-difference | LC 2035 | Hard | https://leetcode.com/problems/partition-array-into-two-arrays-to-minimize-sum-difference/
// Approaches: 1) enumerate all C(2n, n) splits  2) meet in the middle, bucketed by subset size
//             <- primary
//
// The trap is that this is NOT subset-sum / partition-equal-subset-sum. Two things break that:
//   - the halves must have EXACTLY n elements each, so a sum alone is not a valid state; the count
//     of chosen elements is part of the state,
//   - nums[i] can be negative, so there is no bounded non-negative sum axis to run a knapsack over.
// C(30, 15) is 155 million, too many to enumerate. Meet in the middle: split nums into two halves
// of n, enumerate all 2^n subsets of each (32768 per half), and bucket their sums by how many
// elements they use. A valid partition takes k elements from the left half and n - k from the
// right, so for every left sum a of size k, look in the sorted size-(n - k) bucket of the right
// half for the b that puts a + b closest to total / 2.
//
// The objective is |total - 2 * (a + b)|, so the ideal b is (total - 2a) / 2. Binary search that
// and check the neighbours of the insertion point: the objective is V-shaped in b, so the optimum
// is adjacent to where the target lands. Use an arithmetic shift for the halving, since floor
// division is what the V-shape argument needs and integer division truncates toward zero.
//
// Sums reach 30 * 1e7 = 3e8 and the objective doubles that, so accumulate in long long. The answer
// itself is at most 3e8 and fits in int.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: meet in the middle, subset sums bucketed by popcount.
// Time O(2^n * n + 2^n * log(2^n)), Space O(2^n). PRIMARY.
class Solution {
public:
    int minimumDifference(vector<int>& nums) {
        int n = nums.size() / 2;
        long long total = accumulate(nums.begin(), nums.end(), 0LL);

        auto buckets = [n](const int* v) {
            vector<vector<long long>> byCount(n + 1);
            vector<long long> sum(1 << n, 0);
            for (int mask = 1; mask < (1 << n); ++mask) {
                int low = __builtin_ctz(mask);
                sum[mask] = sum[mask & (mask - 1)] + v[low];
            }
            for (int mask = 0; mask < (1 << n); ++mask)
                byCount[__builtin_popcount(mask)].push_back(sum[mask]);
            return byCount;
        };

        auto left = buckets(nums.data());
        auto right = buckets(nums.data() + n);
        for (auto& bucket : right) sort(bucket.begin(), bucket.end());

        long long best = LLONG_MAX;
        for (int k = 0; k <= n; ++k) {
            const vector<long long>& cand = right[n - k];
            for (long long a : left[k]) {
                long long target = (total - 2 * a) >> 1;  // arithmetic shift == floor(x / 2)
                int idx = lower_bound(cand.begin(), cand.end(), target) - cand.begin();
                for (int d = -1; d <= 1; ++d) {
                    int p = idx + d;
                    if (p < 0 || p >= (int)cand.size()) continue;
                    best = min(best, llabs(total - 2 * (a + cand[p])));
                }
            }
        }
        return (int)best;
    }
};

// ===== Approach 1: enumerate every way to choose n of the 2n elements.
// Time O(2^(2n) * n), Space O(1). 155 million masks at n = 15, so this is the cross-check for
// small inputs only, not a submission.
class SolutionBrute {
public:
    int minimumDifference(vector<int>& nums) {
        int total2n = nums.size(), n = total2n / 2;
        long long total = accumulate(nums.begin(), nums.end(), 0LL);
        long long best = LLONG_MAX;
        for (int mask = 0; mask < (1 << total2n); ++mask) {
            if (__builtin_popcount(mask) != n) continue;
            long long s = 0;
            for (int i = 0; i < total2n; ++i)
                if (mask >> i & 1) s += nums[i];
            best = min(best, llabs(total - 2 * s));
        }
        return (int)best;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    auto both = [](vector<int> nums) {
        auto a = nums, b = nums;
        int x = Solution().minimumDifference(a);
        int y = SolutionBrute().minimumDifference(b);
        assert(x == y);
        return x;
    };

    // the three samples
    assert(both({3, 9, 7, 3}) == 2);
    assert(both({-36, 36}) == 72);
    assert(both({2, -1, 0, 4, -2, -9}) == 0);

    // n = 1, the smallest input
    assert(both({0, 0}) == 0);
    assert(both({-10000000, 10000000}) == 20000000);

    // all equal: any split is balanced
    assert(both({5, 5, 5, 5, 5, 5}) == 0);

    // the equal-size constraint binds. A free subset-sum would answer 0 by taking {1, 1, 1} vs
    // {3}, but each side must hold exactly 2 elements, so the best is |4 - 2| = 2.
    assert(both({1, 1, 1, 3}) == 2);

    // odd total, so the difference can never reach 0
    assert(both({1, 2, 3, 5}) == 1);

    // all negative
    assert(both({-1, -2, -3, -4, -5, -6}) == 1);

    // randomized cross-check against the C(2n, n) enumeration, n up to 7
    mt19937 rng(2035);
    for (int t = 0; t < 200; ++t) {
        int n = 1 + rng() % 7;
        vector<int> a(2 * n);
        for (int& x : a) x = (int)(rng() % 41) - 20;
        both(a);
    }
    // again with a wide value range, where near-misses in the binary search matter
    for (int t = 0; t < 100; ++t) {
        int n = 1 + rng() % 6;
        vector<int> a(2 * n);
        for (int& x : a) x = (int)(rng() % 20000001) - 10000000;
        both(a);
    }

    // stated limit n = 15 at the extreme magnitudes. Taking p of the 1e7s forces a difference of
    // |2 * (2p - 15)| * 1e7, minimized at p = 7 or 8, so the answer is 2e7.
    {
        vector<int> a;
        for (int i = 0; i < 15; ++i) a.push_back(10000000);
        for (int i = 0; i < 15; ++i) a.push_back(-10000000);
        assert(Solution().minimumDifference(a) == 20000000);
    }
    // n = 15 all identical: exactly balanced
    {
        vector<int> a(30, 10000000);
        assert(Solution().minimumDifference(a) == 0);
    }
    // n = 15 random, just to exercise the full 2^15 x 2^15 bucket walk for timing
    {
        vector<int> a(30);
        for (int& x : a) x = (int)(rng() % 20000001) - 10000000;
        int got = Solution().minimumDifference(a);
        assert(got >= 0);
    }

    puts("partition-array-into-two-arrays-to-minimize-sum-difference: ok");
}
#endif
