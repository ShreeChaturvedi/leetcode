// frequency-of-the-most-frequent-element | LC 1838 | Medium | https://leetcode.com/problems/frequency-of-the-most-frequent-element/
// Approaches: 1) sort + sliding window O(n log n)  <- primary  2) sort + binary search on the window width
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sort, then a sliding window. Time O(n log n), Space O(1) beyond the sort. PRIMARY.
// Only increments are allowed, so every element in a group must be raised to the group's maximum.
// After sorting, the cheapest group that ends at nums[r] is a contiguous window: skipping a smaller
// element to include a larger one can never save operations. Cost of turning nums[l..r] into all
// nums[r] is nums[r] * (r - l + 1) - sum(l..r). That cost grows as l moves left, so the window is
// monotone and each index enters and leaves once.
// nums[r] * width reaches 1e5 * 1e5 = 1e10, so the arithmetic has to be 64-bit.
class Solution {
public:
    int maxFrequency(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());
        long long sum = 0;
        int best = 1, l = 0;
        for (int r = 0; r < (int)nums.size(); ++r) {
            sum += nums[r];
            while ((long long)nums[r] * (r - l + 1) - sum > k) sum -= nums[l++];
            best = max(best, r - l + 1);
        }
        return best;
    }
};

// ===== Approach 2: binary search the answer. Time O(n log n), Space O(n).
// If some window of width w is affordable then its width-(w-1) prefix is too, so feasibility is
// monotone in w and can be bisected. Checking one width is a linear prefix-sum scan. Same big-O as
// approach 1 but a bigger constant; kept because it is the natural first idea from the hint.
class SolutionBinarySearch {
public:
    int maxFrequency(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        vector<long long> pre(n + 1, 0);
        for (int i = 0; i < n; ++i) pre[i + 1] = pre[i] + nums[i];

        auto fits = [&](int w) {
            for (int r = w - 1; r < n; ++r)                         // window [r-w+1, r]
                if ((long long)nums[r] * w - (pre[r + 1] - pre[r + 1 - w]) <= k) return true;
            return false;
        };
        int lo = 1, hi = n;                                         // width 1 always fits
        while (lo < hi) {
            int mid = lo + (hi - lo + 1) / 2;
            if (fits(mid)) lo = mid; else hi = mid - 1;
        }
        return lo;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int k, int want) {
    vector<int> copy = nums;
    assert(Solution().maxFrequency(nums, k) == want);
    assert(SolutionBinarySearch().maxFrequency(copy, k) == want);
}
int main() {
    check({1, 2, 4}, 5, 3);                     // sample 1
    check({1, 4, 8, 13}, 5, 2);                 // sample 2
    check({3, 9, 6}, 2, 1);                     // sample 3: k too small to merge anything
    check({1}, 1, 1);                           // single element
    check({5, 5, 5, 5}, 1, 4);                  // all equal, zero cost
    check({1, 100000}, 1, 1);                   // gap far bigger than k
    check({1, 2, 3}, 100000, 3);                // k dwarfs everything
    check({1, 1, 1, 2, 2, 3}, 2, 4);            // duplicates: [1,1,2,2] -> all 2 costs 2, exactly k;
                                                // [1,1,1,2,2] costs 3, one over
    check({9, 4, 8, 7}, 100000, 4);
    check({1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, 10, 5);

    // Brute force cross-check on small random inputs: for every right end, extend left greedily.
    mt19937 rng(1838);
    for (int trial = 0; trial < 300; ++trial) {
        int n = 1 + rng() % 8;
        vector<int> a(n);
        for (int& x : a) x = 1 + rng() % 12;
        int k = rng() % 15;
        vector<int> sorted = a;
        sort(sorted.begin(), sorted.end());
        int want = 1;
        for (int r = 0; r < n; ++r)                     // O(n^2) reference
            for (int l = 0; l <= r; ++l) {
                long long cost = 0;
                for (int i = l; i <= r; ++i) cost += sorted[r] - sorted[i];
                if (cost <= k) want = max(want, r - l + 1);
            }
        check(a, k, want);
    }

    // Stress at the stated limit: 1e5 elements. Quadratic cost accounting would blow the int range.
    {
        vector<int> big(100000);
        for (int i = 0; i < 100000; ++i) big[i] = 100000 - i;    // reverse sorted, all distinct
        assert(Solution().maxFrequency(big, 100000) == 447);     // width w costs w*(w-1)/2 <= 1e5
        vector<int> flat(100000, 100000);
        assert(Solution().maxFrequency(flat, 100000) == 100000); // 1e5 * 1e5 overflows 32 bits
    }
    puts("frequency-of-the-most-frequent-element: ok");
}
#endif
