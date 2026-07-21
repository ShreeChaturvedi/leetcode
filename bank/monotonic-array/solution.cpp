// monotonic-array | LC 896 | Easy | https://leetcode.com/problems/monotonic-array/
// Approaches: 1) one pass, carry both hypotheses at once, O(n) and one traversal  <- primary
//             2) find the first strictly unequal pair, that fixes the direction, then verify
// Monotone here is non-strict in BOTH directions: nums[i] <= nums[j] or nums[i] >= nums[j] for
// i <= j. Equal neighbours are legal either way, so [1,2,2,3] and [6,5,4,4] and [7,7,7] are all
// monotonic. Any comparison written with < or > instead of <= or >= gets those wrong.
// Only adjacent pairs need checking: <= on every adjacent pair implies <= on every i <= j pair.
// n can be 1, and a one-element array is trivially monotonic (both directions hold vacuously).
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two flags in one pass. Time O(n), Space O(1). PRIMARY.
// Do not decide the direction up front. Assume both and let the data kill whichever is false; an
// array that kills both has a rise and a fall, an array that kills neither is constant.
class Solution {
public:
    bool isMonotonic(vector<int>& nums) {
        bool inc = true, dec = true;
        for (size_t i = 1; i < nums.size(); ++i) {
            if (nums[i] > nums[i - 1]) dec = false;
            if (nums[i] < nums[i - 1]) inc = false;
            if (!inc && !dec) return false;      // early exit, both hypotheses dead
        }
        return inc || dec;
    }
};

// ===== Approach 2: find the direction first. Time O(n), Space O(1).
// The direction is set by the first pair that is NOT equal, skipping any leading run of duplicates.
// If no such pair exists the array is constant and monotonic. This is the version that is easy to
// get wrong by looking at nums[0] and nums[1] only.
class SolutionDirection {
public:
    bool isMonotonic(vector<int>& nums) {
        int n = nums.size(), k = 1;
        while (k < n && nums[k] == nums[k - 1]) ++k;
        if (k == n) return true;                            // every element equal
        bool up = nums[k] > nums[k - 1];
        for (int i = k; i < n; ++i) {
            if (up  && nums[i] < nums[i - 1]) return false;
            if (!up && nums[i] > nums[i - 1]) return false;
        }
        return true;
    }
};

// ===== WRONG on purpose: takes the direction from the first adjacent pair, nums[0] vs nums[1], and
// falls back to "increasing" when they are equal. Passes all three official samples ([1,2,2,3]
// starts with a rise, [6,5,4,4] starts with a fall, [1,3,2] starts with a rise and then fails).
// Separating input: [1,1,0] is monotone decreasing, but the leading tie makes this guess
// "increasing" and it reports false.
class SolutionFirstPairWRONG {
public:
    bool isMonotonic(vector<int>& nums) {
        int n = nums.size();
        if (n < 2) return true;
        bool up = nums[1] >= nums[0];
        for (int i = 1; i < n; ++i) {
            if (up  && nums[i] < nums[i - 1]) return false;
            if (!up && nums[i] > nums[i - 1]) return false;
        }
        return true;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, bool want) {
    assert(Solution().isMonotonic(nums) == want);
    assert(SolutionDirection().isMonotonic(nums) == want);
}
int main() {
    check({1, 2, 2, 3}, true);        // sample 1: equal neighbours inside a rise
    check({6, 5, 4, 4}, true);        // sample 2: equal neighbours inside a fall
    check({1, 3, 2}, false);          // sample 3: rise then fall
    check({1}, true);                 // n at the minimum
    check({7, 7, 7, 7}, true);        // constant: monotonic in both directions at once
    check({1, 1, 0}, true);           // leading tie then a fall, still decreasing
    check({1, 1, 2}, true);           // leading tie then a rise
    check({2, 1, 1, 2}, false);       // fall then rise, ties in the middle
    check({1, 2, 1}, false);
    check({-100000, 0, 100000}, true);        // values at the stated bounds
    check({100000, 0, -100000}, true);
    check({-100000, -100000}, true);

    // The strict-comparison mistake (requiring nums[i] < nums[i-1] etc.) needs no constructed case:
    // sample 1 already has the equal pair 2,2 and would come back false.

    // The first-pair direction guess agrees on every official sample.
    { vector<int> a{1, 2, 2, 3}; assert(SolutionFirstPairWRONG().isMonotonic(a) == true); }
    { vector<int> a{6, 5, 4, 4}; assert(SolutionFirstPairWRONG().isMonotonic(a) == true); }
    { vector<int> a{1, 3, 2};    assert(SolutionFirstPairWRONG().isMonotonic(a) == false); }
    { vector<int> a{1, 1, 0};    assert(SolutionFirstPairWRONG().isMonotonic(a) == false); }   // want true

    {   // n at the stated limit, 10^5 elements
        int n = 100000;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) a[i] = i / 2 - 50000;     // non-decreasing with every value doubled
        check(a, true);
        a[n - 1] = -100000;                                   // one dip at the very end
        check(a, false);
    }
    puts("monotonic-array: ok");
}
#endif
