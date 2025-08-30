// squares-of-a-sorted-array | LC 977 | Easy | https://leetcode.com/problems/squares-of-a-sorted-array/
// Approaches: 1) square then sort O(n log n)  2) two pointers filling from the back O(n)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: two pointers, write back to front. Time O(n), Space O(1) extra. PRIMARY.
// The input is sorted but may hold negatives, so the LARGEST square is always at one of the two
// ends. Compare the ends, take the bigger square, place it at the end of the output, shrink that
// side. Filling forward would need the smallest square, which sits somewhere in the interior.
class Solution {
public:
    vector<int> sortedSquares(vector<int>& nums) {
        int n = nums.size();
        vector<int> out(n);
        int lo = 0, hi = n - 1;
        for (int w = n - 1; w >= 0; --w) {
            int a = nums[lo] * nums[lo], b = nums[hi] * nums[hi];
            if (a > b) { out[w] = a; ++lo; }
            else       { out[w] = b; --hi; }
        }
        return out;
    }
};

// ===== Approach 1: square, then sort. Time O(n log n), Space O(1) extra. What the follow-up rejects.
class SolutionSort {
public:
    vector<int> sortedSquares(vector<int>& nums) {
        vector<int> out(nums.size());
        for (size_t i = 0; i < nums.size(); ++i) out[i] = nums[i] * nums[i];
        sort(out.begin(), out.end());
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, vector<int> want) {
    assert(Solution().sortedSquares(nums) == want);
    assert(SolutionSort().sortedSquares(nums) == want);
}
int main() {
    check({-4, -1, 0, 3, 10}, {0, 1, 9, 16, 100});     // sample 1, negatives and a zero
    check({-7, -3, 2, 3, 11}, {4, 9, 9, 49, 121});     // sample 2, a tie (-3 and 3)
    check({5}, {25});                                  // single element
    check({-5}, {25});                                 // single negative
    check({-3, -2, -1}, {1, 4, 9});                    // all negative: output is the reverse
    check({1, 2, 3}, {1, 4, 9});                       // all positive: output is unchanged
    check({0, 0, 0}, {0, 0, 0});                       // all same
    check({-2, -2, 2, 2}, {4, 4, 4, 4});               // duplicates across the sign boundary
    check({-10000, 10000}, {100000000, 100000000});    // value bounds, squares fit in int
    {                                                  // stress: n at the limit, half negative
        int n = 10000;
        vector<int> a;
        for (int v = -n / 2; v < n / 2; ++v) a.push_back(v);
        auto got = Solution().sortedSquares(a);
        assert(is_sorted(got.begin(), got.end()));
        assert((int)got.size() == n);
        assert(got.front() == 0 && got.back() == 5000 * 5000);
        assert(got == SolutionSort().sortedSquares(a));
    }
    puts("squares-of-a-sorted-array: ok");
}
#endif
