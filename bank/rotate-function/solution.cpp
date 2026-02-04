// rotate-function | LC 396 | Medium | https://leetcode.com/problems/rotate-function/
// Approaches: 1) evaluate every F(k) O(n^2)  2) recurrence between consecutive k, O(n)  <- primary
//
// Rotating clockwise by one moves every element up one index and wraps the last element to 0.
// Comparing F(k) with F(k-1) term by term: every element's coefficient went up by 1, except the
// one that wrapped, whose coefficient fell from n-1 to 0. So with S = sum(nums),
//
//     F(k) = F(k-1) + S - n * nums[n - k]        for k = 1 .. n-1
//
// where nums[n-k] is the element that wraps to the front on the k-th rotation. Check on the
// sample nums = [4,3,2,6], S = 15, n = 4: F(0) = 25, F(1) = 25 + 15 - 4*6 = 16,
// F(2) = 16 + 15 - 4*2 = 23, F(3) = 23 + 15 - 4*3 = 26. Matches the statement.
//
// Types. n <= 1e5 and |nums[i]| <= 100, so S fits an int easily (<= 1e7), but F does not:
// |F| can reach 100 * n(n-1)/2 ~ 5e11. The statement only promises the ANSWER fits in 32 bits,
// not the intermediates, and the running F genuinely goes past INT_MIN on legal inputs (see the
// last test: max is -4485000 while F(0) is -2995485000). Accumulate in long long, cast on return.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: rolling recurrence. Time O(n), Space O(1). PRIMARY.
class Solution {
public:
    int maxRotateFunction(vector<int>& nums) {
        long long n = nums.size(), S = 0, F = 0;
        for (long long i = 0; i < n; ++i) {
            S += nums[i];
            F += i * nums[i];
        }
        long long best = F;
        for (long long k = 1; k < n; ++k) {
            F += S - n * nums[n - k];
            best = max(best, F);
        }
        return (int)best;
    }
};

// ===== Approach 1: build each rotation and sum it. Time O(n^2), Space O(1).
// Kept because the recurrence is read off by diffing two adjacent iterations of this loop.
class SolutionBrute {
public:
    int maxRotateFunction(vector<int>& nums) {
        int n = nums.size();
        long long best = LLONG_MIN;
        for (int k = 0; k < n; ++k) {
            long long F = 0;
            // arr_k[(i + k) % n] == nums[i]
            for (int i = 0; i < n; ++i) F += (long long)((i + k) % n) * nums[i];
            best = max(best, F);
        }
        return (int)best;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {  // the samples
        vector<int> a{4, 3, 2, 6};
        assert(Solution().maxRotateFunction(a) == 26);
        assert(SolutionBrute().maxRotateFunction(a) == 26);
        vector<int> b{100};  // n == 1: the only coefficient is 0, so F(0) == 0
        assert(Solution().maxRotateFunction(b) == 0);
        assert(SolutionBrute().maxRotateFunction(b) == 0);
    }
    {  // all negative, and all equal: every rotation gives the same F, so the max is that value
        vector<int> a{-100, -100, -100};
        assert(Solution().maxRotateFunction(a) == -100 * (0 + 1 + 2));
        vector<int> b{7, 7, 7, 7};
        assert(Solution().maxRotateFunction(b) == 7 * (0 + 1 + 2 + 3));
    }
    {  // zeros, and mixed signs where the max is not F(0)
        vector<int> a{0, 0, 0};
        assert(Solution().maxRotateFunction(a) == 0);
        vector<int> b{-2, 5, -3, 8};
        assert(Solution().maxRotateFunction(b) == SolutionBrute().maxRotateFunction(b));
    }
    {  // random cross-check of the recurrence against the literal rotation
        mt19937 rng(396);
        for (int t = 0; t < 400; ++t) {
            int n = 1 + rng() % 30;
            vector<int> a(n);
            for (int& x : a) x = (int)(rng() % 201) - 100;
            assert(Solution().maxRotateFunction(a) == SolutionBrute().maxRotateFunction(a));
        }
    }
    {  // stress at n = 1e5: alternating +-100, so S = 0 and F swings between +-5e6.
        // O(n^2) would be 1e10 term evaluations here; the recurrence is 1e5.
        int n = 100000;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) a[i] = (i % 2) ? 100 : -100;
        assert(Solution().maxRotateFunction(a) == 5000000);
    }
    {  // the case that forces 64-bit intermediates. 300 elements of -100 parked at the top of a
        // 1e5 array. F(0) = -100 * sum(99700..99999) = -2995485000, well past INT_MIN, but the
        // answer is F(300), where those 300 elements have wrapped to indices 0..299:
        // -100 * sum(0..299) = -4485000, comfortably inside int32. An int accumulator wraps on
        // F(0) and reports a bogus positive maximum.
        int n = 100000;
        vector<int> a(n, 0);
        for (int i = 99700; i < n; ++i) a[i] = -100;
        assert(Solution().maxRotateFunction(a) == -4485000);
    }
    puts("rotate-function: ok");
}
#endif
