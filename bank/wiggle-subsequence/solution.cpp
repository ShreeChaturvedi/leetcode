// wiggle-subsequence | LC 376 | Medium | https://leetcode.com/problems/wiggle-subsequence/
// Approaches: 1) O(n) greedy on the two run lengths  <- primary  2) O(n^2) DP  3) exhaustive subsets (tests only)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: greedy, two running lengths. Time O(n), Space O(1). PRIMARY.
// up   = longest wiggle subsequence ending here whose LAST difference is positive.
// down = same, last difference negative.
// Scanning left to right, a strictly rising step nums[i] > nums[i-1] can extend any subsequence that
// currently ends on a fall, so up = down + 1; symmetrically a falling step gives down = up + 1.
//
// EQUAL ADJACENT VALUES ARE THE WHOLE PROBLEM. nums[i] == nums[i-1] is neither a rise nor a fall: the
// statement says the differences must be STRICTLY alternating and calls out [1,7,4,5,5] as not a wiggle
// sequence precisely because its last difference is zero. A flat step therefore updates nothing, it is
// simply skipped, which collapses every run of equal values to a single usable element. Writing the
// second branch as a plain `else` (folding equal in with decreasing) is the classic bug and it survives
// all three official samples, none of which contain two equal adjacent values. See SolutionWRONG.
//
// n >= 1 by the constraints, so up = down = 1 is a valid starting answer; an array of one element, or
// of all-equal elements, correctly returns 1.
class Solution {
public:
    int wiggleMaxLength(vector<int>& nums) {
        int up = 1, down = 1;
        for (size_t i = 1; i < nums.size(); ++i) {
            if (nums[i] > nums[i - 1]) up = down + 1;
            else if (nums[i] < nums[i - 1]) down = up + 1;  // NOT `else`: equal must fall through
        }
        return max(up, down);
    }
};

// ===== Approach 2: O(n^2) DP over pairs. Time O(n^2), Space O(n).
// up[i] / down[i] for every prefix ending exactly at index i, filled by looking back at all j < i. This
// is where the greedy comes from: the inner loop only ever improves on up[i-1]/down[i-1], so carrying
// the two running maxima is enough. n <= 1000 so this also passes the judge, and it makes the
// equal-values rule explicit again (j with nums[j] == nums[i] contributes to neither table).
class SolutionDP {
public:
    int wiggleMaxLength(vector<int>& nums) {
        int n = (int)nums.size();
        vector<int> up(n, 1), down(n, 1);
        int best = 1;
        for (int i = 1; i < n; ++i) {
            for (int j = 0; j < i; ++j) {
                if (nums[i] > nums[j]) up[i] = max(up[i], down[j] + 1);
                else if (nums[i] < nums[j]) down[i] = max(down[i], up[j] + 1);
            }
            best = max({best, up[i], down[i]});
        }
        return best;
    }
};

// ===== WRONG on purpose: treats "not greater" as a fall.
// The only change is `else` in place of `else if (nums[i] < nums[i-1])`, so a flat step is counted as a
// direction change. All three official samples have strictly distinct adjacent values, so this returns
// 6, 7 and 2 exactly like the correct version. nums = [1,1,1] separates it: the answer is 1 (every
// difference is zero, so no wiggle longer than a single element exists) but this reports 2.
class SolutionWRONG {
public:
    int wiggleMaxLength(vector<int>& nums) {
        int up = 1, down = 1;
        for (size_t i = 1; i < nums.size(); ++i) {
            if (nums[i] > nums[i - 1]) up = down + 1;
            else down = up + 1;                             // <- swallows nums[i] == nums[i-1]
        }
        return max(up, down);
    }
};

#ifndef LEETCODE_SUBMIT
// Reference: try every subsequence and test it against the definition. 2^n, so n <= 14 only.
static bool isWiggle(const vector<int>& s) {
    for (size_t i = 2; i < s.size(); ++i) {
        long long d1 = s[i - 1] - s[i - 2], d2 = s[i] - s[i - 1];
        if (!((d1 > 0 && d2 < 0) || (d1 < 0 && d2 > 0))) return false;
    }
    if (s.size() == 2 && s[0] == s[1]) return false;        // two equal values are not a wiggle sequence
    return true;
}

static int bruteForce(const vector<int>& nums) {
    int n = (int)nums.size(), best = 1;
    for (int mask = 1; mask < (1 << n); ++mask) {
        vector<int> s;
        for (int i = 0; i < n; ++i) if (mask >> i & 1) s.push_back(nums[i]);
        if (isWiggle(s)) best = max(best, (int)s.size());
    }
    return best;
}

static void checkAll(vector<int> nums, int want) {
    assert(Solution().wiggleMaxLength(nums) == want);
    assert(SolutionDP().wiggleMaxLength(nums) == want);
}

int main() {
    checkAll({1, 7, 4, 9, 2, 5}, 6);                        // sample 1: the whole array wiggles
    checkAll({1, 17, 5, 10, 13, 15, 10, 5, 16, 8}, 7);      // sample 2
    checkAll({1, 2, 3, 4, 5, 6, 7, 8, 9}, 2);               // sample 3: monotone, pick any two
    checkAll({1}, 1);                                       // n = 1, the minimum
    checkAll({0, 0}, 1);                                    // two equal values are NOT a wiggle sequence
    checkAll({1, 1, 1}, 1);                                 // separates SolutionWRONG, which says 2
    checkAll({3, 3, 3, 2, 5}, 3);                           // flats collapse: 3, 2, 5
    checkAll({0, 0, 0, 0, 0, 0, 0, 0}, 1);                  // all equal at the low end of the value range
    checkAll({1, 2, 2, 3, 1}, 3);                           // a flat inside a rise: 1, 3, 1
    checkAll({2, 1}, 2);                                    // a single fall
    checkAll({1000, 0, 1000, 0}, 4);                        // extremes of the stated value range

    // SolutionWRONG passes every official sample and only breaks on equal adjacent values.
    { vector<int> a{1, 7, 4, 9, 2, 5};                   assert(SolutionWRONG().wiggleMaxLength(a) == 6); }
    { vector<int> a{1, 17, 5, 10, 13, 15, 10, 5, 16, 8}; assert(SolutionWRONG().wiggleMaxLength(a) == 7); }
    { vector<int> a{1, 2, 3, 4, 5, 6, 7, 8, 9};          assert(SolutionWRONG().wiggleMaxLength(a) == 2); }
    { vector<int> a{1, 1, 1};                            assert(SolutionWRONG().wiggleMaxLength(a) == 2); }

    // Exhaustive over every array of length <= 6 drawn from {0,1,2}: dense in equal adjacent values,
    // which is exactly where the greedy can go wrong.
    for (int n = 1; n <= 6; ++n) {
        int total = 1;
        for (int i = 0; i < n; ++i) total *= 3;
        for (int code = 0; code < total; ++code) {
            vector<int> a(n);
            for (int i = 0, c = code; i < n; ++i, c /= 3) a[i] = c % 3;
            checkAll(a, bruteForce(a));
        }
    }

    // Random cross-check against the exhaustive reference on a wider alphabet.
    {
        mt19937 rng(376);
        for (int t = 0; t < 500; ++t) {
            int n = 1 + (int)(rng() % 10);
            vector<int> a(n);
            for (int& v : a) v = (int)(rng() % 5);
            checkAll(a, bruteForce(a));
        }
    }

    // n at the stated limit (1000), both approaches agree; a perfect zigzag is the full length.
    {
        vector<int> zig(1000);
        for (int i = 0; i < 1000; ++i) zig[i] = (i % 2) ? 1000 : 0;
        checkAll(zig, 1000);
        vector<int> flat(1000, 7);
        checkAll(flat, 1);
        mt19937 rng(1000);
        vector<int> big(1000);
        for (int& v : big) v = (int)(rng() % 1001);         // 0 <= nums[i] <= 1000
        assert(Solution().wiggleMaxLength(big) == SolutionDP().wiggleMaxLength(big));
    }
    puts("wiggle-subsequence: ok");
}
#endif
