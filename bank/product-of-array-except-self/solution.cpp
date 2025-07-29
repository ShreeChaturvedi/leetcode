// product-of-array-except-self | LC 238 | Medium | https://leetcode.com/problems/product-of-array-except-self/
// Approaches: 1) total product / nums[i] (BANNED, and breaks on zeros)
//             2) prefix array * suffix array O(n) time O(n) extra
//             3) prefix in the output, suffix as a running scalar  <- primary, O(1) extra
// C++ only: identical in every language.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 3: two passes, output doubles as the prefix array. Time O(n), Space O(1) extra.
// PRIMARY. answer[i] = (product of everything left of i) * (product of everything right of i).
// Pass 1 fills answer[i] with the left product. Pass 2 walks right-to-left carrying the right
// product in one scalar and multiplies it in. That is the O(1)-extra-space follow-up.
// No division, so the zero cases fall out for free.
class Solution {
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        int n = nums.size();
        vector<int> answer(n);

        answer[0] = 1;
        for (int i = 1; i < n; ++i)
            answer[i] = answer[i - 1] * nums[i - 1];       // product of nums[0..i-1]

        int right = 1;
        for (int i = n - 1; i >= 0; --i) {
            answer[i] *= right;                            // left[i] * right[i]
            right *= nums[i];                              // now covers nums[i..n-1]
        }
        return answer;
    }
};

// ===== Approach 2: explicit prefix and suffix arrays. Time O(n), Space O(n) extra.
// The readable derivation. Approach 3 is this with the two arrays folded into the output
// plus one scalar; write this first, then collapse it.
class SolutionTwoArrays {
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        int n = nums.size();
        vector<int> pre(n, 1), suf(n, 1), answer(n);
        for (int i = 1; i < n; ++i) pre[i] = pre[i - 1] * nums[i - 1];
        for (int i = n - 2; i >= 0; --i) suf[i] = suf[i + 1] * nums[i + 1];
        for (int i = 0; i < n; ++i) answer[i] = pre[i] * suf[i];
        return answer;
    }
};

// ===== Approach 1: divide the total product. Time O(n), Space O(1) -- DISALLOWED by the problem.
// Kept because it is the first thing everyone reaches for and it is instructive that it needs
// a zero count to be correct at all: one zero => only that slot is nonzero; two or more => all zero.
class SolutionDivide {
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        int n = nums.size(), zeros = 0;
        long long prodNonZero = 1;
        for (int x : nums) {
            if (x == 0) ++zeros;
            else prodNonZero *= x;
        }
        vector<int> answer(n, 0);
        if (zeros > 1) return answer;                       // every slot still contains a zero
        for (int i = 0; i < n; ++i) {
            if (zeros == 1) answer[i] = (nums[i] == 0) ? (int)prodNonZero : 0;
            else answer[i] = (int)(prodNonZero / nums[i]);
        }
        return answer;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, vector<int> want) {
    assert(Solution().productExceptSelf(nums) == want);
    assert(SolutionTwoArrays().productExceptSelf(nums) == want);
    assert(SolutionDivide().productExceptSelf(nums) == want);
}
int main() {
    check({1, 2, 3, 4}, {24, 12, 8, 6});                    // sample 1
    check({-1, 1, 0, -3, 3}, {0, 0, 9, 0, 0});              // sample 2: exactly one zero
    check({1, 2}, {2, 1});                                  // n == 2, the stated minimum
    check({0, 0}, {0, 0});                                  // two zeros: everything is zero
    check({0, 4, 0, 3}, {0, 0, 0, 0});                      // two zeros, non-adjacent
    check({0, 5}, {5, 0});                                  // one zero at the front
    check({-2, -3, 4}, {-12, -8, 6});                       // negatives, sign bookkeeping
    check({-30, -30, -30}, {900, 900, 900});                // value-range boundary
    {                                                       // n = 1e5 with the product still in
        vector<int> big(100000, 1);                         // 32 bits: O(n^2) would time out
        big[0] = 7;
        big[99999] = -3;
        auto got = Solution().productExceptSelf(big);
        assert(got[0] == -3 && got[99999] == 7);
        assert(got[500] == -21);
        assert(got == SolutionTwoArrays().productExceptSelf(big));
    }
    puts("product-of-array-except-self: ok");
}
#endif
