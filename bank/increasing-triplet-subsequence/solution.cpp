// increasing-triplet-subsequence | LC 334 | Medium |
// https://leetcode.com/problems/increasing-triplet-subsequence/
// Approaches: 1) two running values, O(n) time O(1) space  <- primary, answers the follow-up
//             2) prefix-min / suffix-max arrays, O(n) time O(n) space, the obvious O(1)-space-free version
//             3) the same two-value loop written with `<` instead of `<=`, kept as the counterexample
//
// n up to 5 * 10^5, so the O(n^2) "for each j, is there a smaller before and a bigger after" scan is
// out and so is patience-sorting a full LIS. Values span the whole int range including INT_MIN and
// INT_MAX, which is what makes the sentinel choice in approach 1 worth arguing about.
//
// ---------------------------------------------------------------------------------------------
// Why approach 1 is correct. This is the entire point of the file.
//
//     first = second = INT_MAX
//     for x in nums:
//         if      x <= first:  first  = x
//         else if x <= second: second = x
//         else:                return true
//
// The uncomfortable part: `first` and `second` do NOT stay a matched pair. `first` is always the
// minimum of the prefix, and it keeps shrinking, so it can end up sitting at an index AFTER the index
// that set `second`. On [2, 1, 5, 0, 4, 6] (sample 3) the state after five elements is first = 0
// (index 3) and second = 4 (index 4)... fine so far, but on [5, 6, 1] it ends first = 1 (index 2),
// second = 6 (index 1): first is to the RIGHT of second and first < second, so the pair (first,
// second) is not an increasing subsequence of the array at all. It is stale. The algorithm is still
// right, and here is why.
//
// SOUNDNESS (never says true when it should not). The invariant is not about `first` at all:
//
//     INVARIANT: if second < INT_MAX then there exist indices i < j, both already processed, with
//                nums[i] < nums[j] == second.
//
// It holds at the moment second is assigned: the assignment happens on the `else if` branch, so
// x > first, and `first` is the minimum over a strictly earlier prefix, so first is nums[i] for some
// i < j = index of x. And it keeps holding forever after, because it is a statement about a pair of
// indices that already exist, and nothing can un-exist them. Later shrinking of `first` cannot
// invalidate a witness recorded in the past. So when some later x > second fires the `else`, the
// witness pair i < j plus k = index of x is a genuine triplet. Staleness is harmless precisely
// because the invariant never mentions the current value of `first`.
//
// COMPLETENESS (never misses a real triplet). Note both variables are non-increasing over time: each
// is only ever assigned a value <= its current value. Suppose a triplet i < j < k exists. Process j:
// `first` at that moment is the min of nums[0..j-1], which includes i, so first <= nums[i] < nums[j].
// Hence x = nums[j] fails `x <= first` and lands on the second branch, which either returns true
// already or sets second <= nums[j]. Since second only decreases afterwards, at index k we have
// second <= nums[j] < nums[k], so the `else` fires and we return true. So if any triplet exists the
// loop reports one, possibly at a different k than the one you had in mind.
//
// TWO DETAILS THAT ARE NOT COSMETIC:
//   - `<=` and not `<` in both comparisons. With `<`, an x equal to `first` falls through into the
//     second branch and becomes `second`, and then any strictly larger element returns true from a
//     non-strict pair. [1, 1, 2] is the minimal witness: the answer is false, the `<` version says
//     true. NONE of the three official samples separates the two versions ([1,2,3,4,5],
//     [5,4,3,2,1] and [2,1,5,0,4,6] all agree), so this one does need an invented input.
//     SolutionStrictLessWRONG below is asserted against [1, 1, 2].
//   - INT_MAX as the sentinel is safe even though INT_MAX is a legal input value. An x == INT_MAX
//     satisfies `x <= first` when first is still the sentinel, so it just overwrites `first`; it can
//     never fire the `else`, which is right, since nothing in an int array is strictly greater than
//     INT_MAX. Same for `second`. Using INT_MIN-based sentinels or a "have I set it yet" flag is
//     extra state for no gain.
// ---------------------------------------------------------------------------------------------
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two running values. Time O(n), Space O(1). PRIMARY.
class Solution {
public:
    bool increasingTriplet(vector<int>& nums) {
        int first = INT_MAX, second = INT_MAX;
        for (int x : nums) {
            if (x <= first) first = x;          // new prefix minimum
            else if (x <= second) second = x;   // x has a strictly smaller element before it
            else return true;                   // x beats a value that already had a witness
        }
        return false;
    }
};

// ===== Approach 2: prefix minimum and suffix maximum. Time O(n), Space O(n).
// For each middle index j, ask whether min(nums[0..j-1]) < nums[j] < max(nums[j+1..n-1]). Direct,
// obviously correct, and the reference the randomized tests below check approach 1 against. 5 * 10^5
// ints in two extra arrays is 4 MB, which passes but is exactly what the follow-up wants gone.
class SolutionPrefixSuffix {
public:
    bool increasingTriplet(vector<int>& nums) {
        int n = nums.size();
        if (n < 3) return false;
        vector<int> sufMax(n);
        sufMax[n - 1] = nums[n - 1];
        for (int i = n - 2; i >= 0; --i) sufMax[i] = max(sufMax[i + 1], nums[i]);
        int preMin = nums[0];
        for (int j = 1; j + 1 < n; ++j) {
            if (preMin < nums[j] && nums[j] < sufMax[j + 1]) return true;
            preMin = min(preMin, nums[j]);
        }
        return false;
    }
};

// ===== WRONG: `<` where the correct version has `<=`. Separated by [1, 1, 2], not by any sample.
class SolutionStrictLessWRONG {
public:
    bool increasingTriplet(vector<int>& nums) {
        int first = INT_MAX, second = INT_MAX;
        for (int x : nums) {
            if (x < first) first = x;
            else if (x < second) second = x;
            else return true;
        }
        return false;
    }
};

#ifndef LEETCODE_SUBMIT
static bool brute(const vector<int>& a) {   // O(n^3), the definition
    int n = a.size();
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            for (int k = j + 1; k < n; ++k)
                if (a[i] < a[j] && a[j] < a[k]) return true;
    return false;
}
static void check(vector<int> a, bool want) {
    assert(Solution().increasingTriplet(a) == want);
    assert(SolutionPrefixSuffix().increasingTriplet(a) == want);
    assert(brute(a) == want);
}
int main() {
    check({1, 2, 3, 4, 5}, true);      // sample 1
    check({5, 4, 3, 2, 1}, false);     // sample 2
    check({2, 1, 5, 0, 4, 6}, true);   // sample 3

    // The `<` bug. All three samples agree with the correct version, so they do not separate it:
    for (vector<int> s : {vector<int>{1, 2, 3, 4, 5}, {5, 4, 3, 2, 1}, {2, 1, 5, 0, 4, 6}})
        assert(SolutionStrictLessWRONG().increasingTriplet(s) == Solution().increasingTriplet(s));
    // ...and here is the input that does. [1,1,2] has no STRICTLY increasing triplet.
    {
        vector<int> a{1, 1, 2};
        assert(Solution().increasingTriplet(a) == false);
        assert(SolutionStrictLessWRONG().increasingTriplet(a) == true);
    }

    check({}, false);                     // empty (n >= 1 on the judge, but the loop must not care)
    check({1}, false);                    // single element
    check({1, 2}, false);                 // two elements, no third
    check({7, 7, 7, 7}, false);           // all equal, needs the `<=` in both branches
    check({1, 1, 1, 2, 2, 3}, true);      // duplicates around a real triplet
    check({2, 3, 1}, false);              // an increasing pair exists but nothing follows it
    check({1, 5, 0, 4, 1, 3}, true);      // triplet is (0, 1, 3) at indices 2, 4, 5

    // The staleness case spelled out: after the loop, first = 1 sits to the RIGHT of second = 6.
    check({5, 6, 1}, false);
    // Same prefix, one more element: the recorded witness (5, 6) is still valid, so 7 returns true
    // even though the current `first` (1) is not the element that certified `second`.
    check({5, 6, 1, 7}, true);
    // And the witness must be an honest one: here `second` is never set, so 7 cannot fire.
    check({6, 5, 1, 7}, false);

    check({INT_MAX, INT_MAX, INT_MAX}, false);      // sentinel value present, must not fire
    check({INT_MIN, 0, INT_MAX}, true);             // full range spanned
    check({INT_MAX, INT_MIN, 0, INT_MAX}, true);    // sentinel first, then a real triplet
    check({INT_MAX, 0, INT_MIN}, false);            // decreasing across the full range
    check({INT_MIN, INT_MIN, INT_MIN}, false);      // all at the low bound

    {   // exhaustive over every array of length <= 5 with values in 0..2
        vector<int> a;
        function<void(int)> rec = [&](int len) {
            if ((int)a.size() == len) {
                auto b = a;
                bool want = brute(b);
                assert(Solution().increasingTriplet(b) == want);
                assert(SolutionPrefixSuffix().increasingTriplet(b) == want);
                return;
            }
            for (int v = 0; v <= 2; ++v) { a.push_back(v); rec(len); a.pop_back(); }
        };
        for (int len = 0; len <= 5; ++len) rec(len);
    }
    {   // randomized against the brute force, small alphabet so duplicates and near misses are dense
        mt19937 rng(334);
        for (int t = 0; t < 2000; ++t) {
            int n = rng() % 9;
            vector<int> a(n);
            for (int& v : a) v = (int)(rng() % 6);
            bool want = brute(a);
            auto b = a;
            assert(Solution().increasingTriplet(b) == want);
            assert(SolutionPrefixSuffix().increasingTriplet(b) == want);
        }
    }
    {   // n at the stated limit, no triplet: strictly decreasing 5 * 10^5 elements.
        // An O(n^2) or O(n log n) patience-sort answer is what this would punish on the judge.
        int n = 500000;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) a[i] = n - i;
        assert(Solution().increasingTriplet(a) == false);
        assert(SolutionPrefixSuffix().increasingTriplet(a) == false);
        a.back() = INT_MAX;                                  // a single ascent at the very end
        assert(Solution().increasingTriplet(a) == false);     // one ascent is a pair, not a triplet
        a[n - 2] = INT_MAX - 1;                              // now two ascents stack at the tail
        assert(Solution().increasingTriplet(a) == true);      // (a[0], INT_MAX-1, INT_MAX)
        vector<int> b(n, 1);
        b[n - 2] = 2; b[n - 1] = 3;
        assert(Solution().increasingTriplet(b) == true);      // flat run then a triplet at the tail
    }
    puts("increasing-triplet-subsequence: ok");
}
#endif
