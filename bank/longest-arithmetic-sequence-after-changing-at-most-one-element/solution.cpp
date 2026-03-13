// longest-arithmetic-sequence-after-changing-at-most-one-element | LC 3872 | Medium |
// https://leetcode.com/problems/longest-arithmetic-sequence-after-changing-at-most-one-element/
// Approaches: 1) O(n^3) enumerate every subarray and every replaced index, for the derivation only
//             2) L[i]/R[i] runs plus one pass over the replaced index, O(n)  <- primary
//             3) the same pass without the parity check, kept as the counterexample
//
// "Subarray" here is contiguous, and the replaced element may become ANY integer, including values
// outside [1, 10^5] and negatives: sample 2 replaces a 1 with -2. So nothing constrains the new value
// except that the resulting differences are integers.
//
// Two run tables over the untouched array:
//   L[i] = length of the longest arithmetic subarray ending at i, R[i] = the same starting at i.
// Both are one-liners because an arithmetic subarray of length >= 2 ending at i has difference
// nums[i] - nums[i-1], so a run either continues or restarts at 2.
//
// Now fix the replaced index j and ask for the longest arithmetic subarray through it with common
// difference d.
//   * The subarray may end at j: the left part is the run ending at j-1, whose difference already is
//     d, and nums[j] is set to nums[j-1] + d. Length L[j-1] + 1. Symmetrically R[j+1] + 1.
//   * If it spans j, both nums[j-1] and nums[j+1] are in it, so nums[j+1] - nums[j-1] = 2d. THIS IS
//     THE TRAP: d must be an integer, so nums[j+1] - nums[j-1] must be EVEN, otherwise no subarray
//     spans j at all. [1,2,4,5] is the separator. With the parity check the answer is 3; skipping it
//     and taking d = 3 / 2 = 1 by integer division glues the single element 1 to the run [4,5] and
//     reports 4, which no single replacement achieves. Both statement samples still come out right
//     without the check, so only a case like this catches it: SolutionNoParityWRONG asserts that.
//   * Given a legal d, the left part extends to L[j-1] only if the run ending at j-1 has difference
//     exactly d (i.e. nums[j-1] - nums[j-2] == d), otherwise the left part is the single element
//     nums[j-1]. Same on the right. Total L' + 1 + R'.
// Plus the baseline max L[i] for using no replacement at all, which matters when the whole array is
// already arithmetic and there is no j left to spend.
//
// n >= 4 is guaranteed and R[i] >= 2 for i <= n-2, so the answer is never below 3 (take j = 0).
// Values are <= 10^5, so differences and 2d stay well inside int.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: run tables plus a pass over the replaced index. Time O(n), Space O(n). PRIMARY.
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        vector<int> L(n, 1), R(n, 1);
        for (int i = 1; i < n; ++i)
            L[i] = (i >= 2 && nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) ? L[i - 1] + 1 : 2;
        for (int i = n - 2; i >= 0; --i)
            R[i] = (i + 2 < n && nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) ? R[i + 1] + 1 : 2;

        int best = 0;
        for (int i = 0; i < n; ++i) best = max(best, L[i]);  // change nothing

        for (int j = 0; j < n; ++j) {
            if (j > 0) best = max(best, L[j - 1] + 1);      // subarray ends at the replaced index
            if (j + 1 < n) best = max(best, R[j + 1] + 1);  // subarray starts at it
            if (j > 0 && j + 1 < n) {                       // subarray spans it
                int gap = nums[j + 1] - nums[j - 1];
                if (gap % 2 != 0) continue;  // no integer d, this j cannot be spanned
                int d = gap / 2;
                int left = (j >= 2 && nums[j - 1] - nums[j - 2] == d) ? L[j - 1] : 1;
                int right = (j + 2 < n && nums[j + 2] - nums[j + 1] == d) ? R[j + 1] : 1;
                best = max(best, left + 1 + right);
            }
        }
        return best;
    }
};

// ===== Approach 3: the WRONG version, no parity check. Kept only as the counterexample.
class SolutionNoParityWRONG {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        vector<int> L(n, 1), R(n, 1);
        for (int i = 1; i < n; ++i)
            L[i] = (i >= 2 && nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) ? L[i - 1] + 1 : 2;
        for (int i = n - 2; i >= 0; --i)
            R[i] = (i + 2 < n && nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) ? R[i + 1] + 1 : 2;
        int best = 0;
        for (int i = 0; i < n; ++i) best = max(best, L[i]);
        for (int j = 0; j < n; ++j) {
            if (j > 0) best = max(best, L[j - 1] + 1);
            if (j + 1 < n) best = max(best, R[j + 1] + 1);
            if (j > 0 && j + 1 < n) {
                int d = (nums[j + 1] - nums[j - 1]) / 2;  // silently truncates on an odd gap
                int left = (j >= 2 && nums[j - 1] - nums[j - 2] == d) ? L[j - 1] : 1;
                int right = (j + 2 < n && nums[j + 2] - nums[j + 1] == d) ? R[j + 1] : 1;
                best = max(best, left + 1 + right);
            }
        }
        return best;
    }
};

// ===== Approach 1: enumerate every subarray and every index to replace inside it. Time O(n^3),
// Space O(1). Only for cross-checking, but it is the definition written out.
class SolutionBrute {
    // can nums[i..k] be made arithmetic by replacing at most one of its elements?
    static bool feasible(const vector<int>& a, int i, int k) {
        int len = k - i + 1;
        if (len <= 3) return true;  // <= 2 already is; 3 becomes so by fixing one end
        for (int j = i; j <= k; ++j) {
            vector<int> keep;
            for (int p = i; p <= k; ++p)
                if (p != j) keep.push_back(p);
            int p0 = keep[0], p1 = keep[1];
            int num = a[p1] - a[p0], den = p1 - p0;
            if (num % den != 0) continue;  // the surviving elements force a non-integer difference
            int d = num / den;
            bool good = true;
            for (size_t q = 2; q < keep.size() && good; ++q)
                good = a[keep[q]] == a[p0] + (keep[q] - p0) * d;
            if (good) return true;
        }
        return false;
    }

public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size(), best = 0;
        for (int i = 0; i < n; ++i)
            for (int k = i; k < n; ++k)
                if (feasible(nums, i, k)) best = max(best, k - i + 1);
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
namespace {
void check(vector<int> nums, int want) {
    auto a = nums, b = nums;
    assert(Solution().longestArithmetic(a) == want);
    assert(SolutionBrute().longestArithmetic(b) == want);
}
}  // namespace

int main() {
    check({9, 7, 5, 10, 1}, 5);  // sample 1: nums[3] -> 3 makes the whole array step by -2
    check({1, 2, 6, 7}, 3);      // sample 2: nums[0] -> -2, and the best is still only 3

    // the parity separator. Spanning index 1 needs d = (4 - 1) / 2, not an integer, and spanning
    // index 2 needs (5 - 2) / 2. Answer 3; dropping the check reports 4.
    {
        vector<int> a{1, 2, 4, 5};
        check(a, 3);
        auto b = a;
        assert(SolutionNoParityWRONG().longestArithmetic(b) == 4);
        // and it agrees with the truth on both statement samples, which is why they miss the bug
        vector<int> s1{9, 7, 5, 10, 1}, s2{1, 2, 6, 7};
        assert(SolutionNoParityWRONG().longestArithmetic(s1) == 5);
        assert(SolutionNoParityWRONG().longestArithmetic(s2) == 3);
    }

    check({5, 5, 5, 5}, 4);            // all equal, d = 0, no replacement needed
    check({2, 4, 6, 8, 10}, 5);        // already arithmetic: the baseline max L[i] carries it
    check({2, 4, 6, 8, 100}, 5);       // broken at the last element: replace it
    check({100, 4, 6, 8, 10}, 5);      // broken at the first element
    check({1, 10, 100, 1000}, 3);      // nothing lines up, the floor of 3 for n >= 4
    check({1, 1, 1, 1, 9, 1, 1, 1, 1}, 9);  // one bad element between two long d = 0 runs
    check({1, 3, 5, 100, 9, 11, 13}, 7);    // spanning join: gap 9 - 5 = 4, d = 2 matches both runs
    check({1, 3, 5, 100, 12, 14, 16}, 4);   // same shape, gap 12 - 5 = 7 is odd, no span at all
    check({0, 0, 0, 0}, 4);                 // zeros (outside the judge's value range, still sane)

    // randomised cross-check against the O(n^3) definition, small values so ties are common
    {
        mt19937 rng(3872);
        for (int t = 0; t < 4000; ++t) {
            int n = 4 + (int)(rng() % 6);
            vector<int> nums(n);
            for (int& v : nums) v = 1 + (int)(rng() % 8);
            auto a = nums, b = nums;
            assert(Solution().longestArithmetic(a) == SolutionBrute().longestArithmetic(b));
        }
    }
    {  // wider values, so exact spans are rarer and the run tables do the work
        mt19937 rng(38721);
        for (int t = 0; t < 1500; ++t) {
            int n = 4 + (int)(rng() % 8);
            vector<int> nums(n);
            for (int& v : nums) v = 1 + (int)(rng() % 60);
            auto a = nums, b = nums;
            assert(Solution().longestArithmetic(a) == SolutionBrute().longestArithmetic(b));
        }
    }

    // n at the stated limit: one arithmetic run with a single wrecked element in the middle, so the
    // answer is the whole array
    {
        int n = 100000;
        vector<int> big(n);
        for (int i = 0; i < n; ++i) big[i] = 1 + i;
        big[n / 2] = 99999;
        assert(Solution().longestArithmetic(big) == n);
        // two wrecked elements: only one can be repaired, so the answer is the longer side, which is
        // everything from index 11 on with index 50000 replaced
        auto two = big;
        two[10] = 77777;
        assert(Solution().longestArithmetic(two) == n - 11);
    }

    puts("longest-arithmetic-sequence-after-changing-at-most-one-element: ok");
}
#endif
