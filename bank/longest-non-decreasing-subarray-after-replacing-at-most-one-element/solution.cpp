// longest-non-decreasing-subarray-after-replacing-at-most-one-element | LC 3738 | Medium | https://leetcode.com/problems/longest-non-decreasing-subarray-after-replacing-at-most-one-element/
// Approaches: 1) prefix/suffix run lengths, try every replaced index O(n) <- primary
// 2) brute force over all windows O(n^2)  3) WRONG: the same scan but only for interior indices
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: prefix and suffix non-decreasing run lengths, then fix the replaced index. Time
// O(n), Space O(n). PRIMARY.
//
// Subarray means contiguous. Replacing an element outside the chosen window is wasted, so "replace at
// most one element in the array, then take the longest non-decreasing subarray" is the same as "pick a
// window and one index inside it to overwrite". That reduces the search to: for each index i, what is
// the longest non-decreasing window whose only overwritten position is i?
//
//   pref[i] = length of the longest non-decreasing subarray ENDING at i
//   suff[i] = length of the longest non-decreasing subarray STARTING at i
//
// Overwrite index i with a value v of our choice. The window becomes
//   [i - pref[i-1], i - 1] + {v} + [i + 1, i + suff[i+1]]
// and it is non-decreasing iff nums[i-1] <= v <= nums[i+1], i.e. iff nums[i-1] <= nums[i+1]. Both
// neighbours are the run endpoints touching i, so nothing further out matters. When that fails, v can
// still serve one side: set v huge to glue onto the left run (left + 1), or tiny to glue onto the
// right run (1 + right). Taking the max of those two is the answer for that i.
//
// The boundaries are not special cases in disguise, they are the same formula with an empty side:
// i == 0 has no left neighbour so any v <= nums[1] works, i == n-1 likewise. Writing it as
// `i == 0 || i == n-1 || nums[i-1] <= nums[i+1]` keeps them in the combine branch with left = 0 or
// right = 0. Skipping i == 0 and i == n-1 entirely is approach 3, and it is wrong.
//
// The "use zero replacements" answer, max(pref), is already covered: for j = argmax(pref), best_j is
// at least pref[j-1] + 1 >= pref[j]. It is kept below as an explicit line only because "at most one"
// deserves to be visible.
//
// Ranges: nums[i] in [-10^9, 10^9] fits in int and only comparisons happen, so no widening is needed.
// The replacement value v is never materialised. n up to 10^5 rules out the O(n^2) scan of approach 2.
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        vector<int> pref(n, 1), suff(n, 1);
        for (int i = 1; i < n; ++i)
            if (nums[i - 1] <= nums[i]) pref[i] = pref[i - 1] + 1;
        for (int i = n - 2; i >= 0; --i)
            if (nums[i] <= nums[i + 1]) suff[i] = suff[i + 1] + 1;

        int ans = 1;                                        // n >= 1, so a single element always works
        for (int i = 0; i < n; ++i) ans = max(ans, pref[i]); // zero replacements (implied, kept explicit)
        for (int i = 0; i < n; ++i) {                       // i is the one index we overwrite
            int left = i > 0 ? pref[i - 1] : 0;
            int right = i + 1 < n ? suff[i + 1] : 0;
            if (i == 0 || i + 1 == n || nums[i - 1] <= nums[i + 1])
                ans = max(ans, left + 1 + right);           // one v bridges both runs
            else
                ans = max(ans, max(left, right) + 1);       // no v bridges them; join one side only
        }
        return ans;
    }
};

// ===== Approach 2: every window, every choice of replaced index. Time O(n^2), Space O(n). Kept
// because it is the derivation and because it is the reference the fast version is checked against.
// A window [l, r] is achievable iff some k in [l, r] can be overwritten: nums[l..k-1] and nums[k+1..r]
// must each already be non-decreasing, and if k has neighbours on both sides inside the window then
// nums[k-1] <= nums[k+1]. Precomputing pref turns "is nums[l..r] non-decreasing" into O(1).
// Too slow for n = 10^5.
class SolutionBrute {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        vector<int> pref(n, 1);
        for (int i = 1; i < n; ++i)
            if (nums[i - 1] <= nums[i]) pref[i] = pref[i - 1] + 1;
        auto nondec = [&](int l, int r) {                   // empty range counts as non-decreasing
            return l > r || pref[r] >= r - l + 1;
        };
        int ans = 1;
        for (int l = 0; l < n; ++l)
            for (int r = l; r < n; ++r) {
                if (r - l + 1 <= ans) continue;
                for (int k = l; k <= r; ++k) {
                    if (!nondec(l, k - 1) || !nondec(k + 1, r)) continue;
                    if (k > l && k < r && nums[k - 1] > nums[k + 1]) continue;
                    ans = r - l + 1;
                    break;
                }
            }
        return ans;
    }
};

// ===== Approach 3: WRONG. The same scan restricted to interior indices, on the reasoning that
// "replacing an endpoint just extends a run you already counted". It does not: overwriting nums[0] or
// nums[n-1] extends a run by one and there is no interior index that reproduces that.
// Both official examples pass. Sample 1 [1,2,3,1,2] gets its 4 from the interior index 3, and sample 2
// [2,2,2,2,2] needs no replacement at all. The separating input is [5,1,2,3]: overwrite the leading 5
// for a run of 4, which this returns 3 for.
class SolutionWrongInteriorOnly {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        vector<int> pref(n, 1), suff(n, 1);
        for (int i = 1; i < n; ++i)
            if (nums[i - 1] <= nums[i]) pref[i] = pref[i - 1] + 1;
        for (int i = n - 2; i >= 0; --i)
            if (nums[i] <= nums[i + 1]) suff[i] = suff[i + 1] + 1;
        int ans = 1;
        for (int i = 0; i < n; ++i) ans = max(ans, pref[i]);
        for (int i = 1; i + 1 < n; ++i) {                   // wrong: i == 0 and i == n-1 are dropped
            if (nums[i - 1] <= nums[i + 1]) ans = max(ans, pref[i - 1] + 1 + suff[i + 1]);
            else ans = max(ans, max(pref[i - 1], suff[i + 1]) + 1);
        }
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> a, int want) {
    vector<int> b = a, c = a;
    assert(Solution().longestSubarray(b) == want);
    if (a.size() <= 400) assert(SolutionBrute().longestSubarray(c) == want);
}
int main() {
    check({1, 2, 3, 1, 2}, 4);                              // sample 1
    check({2, 2, 2, 2, 2}, 5);                              // sample 2: already non-decreasing
    check({7}, 1);                                          // n == 1, the stated minimum
    check({5, 4}, 2);                                       // n == 2: one replacement always suffices
    check({1, 2, 3, 4}, 4);                                 // already sorted, replacement unused
    check({4, 3, 2, 1}, 2);                                 // strictly decreasing: best is 2
    check({1, 5, 3, 7}, 4);                                 // overwrite the 5 with anything in [1,3]
    check({1, 5, 3, 2}, 3);                                 // 5 -> [1,3] gives [1,x,3] then 2 breaks it

    // The separating case for approach 3: the replacement must happen at index 0.
    {
        vector<int> sep{5, 1, 2, 3};
        vector<int> a = sep, b = sep, c = sep;
        assert(Solution().longestSubarray(a) == 4);
        assert(SolutionBrute().longestSubarray(b) == 4);
        assert(SolutionWrongInteriorOnly().longestSubarray(c) == 3);    // documents the bug
        vector<int> tail{1, 2, 3, 0};                                   // ... and at index n-1
        vector<int> d = tail, e = tail;
        assert(Solution().longestSubarray(d) == 4);
        assert(SolutionWrongInteriorOnly().longestSubarray(e) == 3);
        for (vector<int> s : {vector<int>{1, 2, 3, 1, 2}, vector<int>{2, 2, 2, 2, 2}}) {
            vector<int> x = s, y = s;                       // both official samples agree, hence the above
            assert(Solution().longestSubarray(x) == SolutionWrongInteriorOnly().longestSubarray(y));
        }
    }

    // A replacement that bridges two runs, vs one that cannot.
    check({1, 2, 9, 3, 4}, 5);                              // 9 -> [2,3] joins everything
    check({1, 9, 2, 0, 3}, 3);                              // no single overwrite reaches past both dips
    check({3, 4, 5, 1, 2, 3}, 4);                           // the dip is too deep to bridge
    // Stated value extremes. The 1e9 at index 1 becomes -1e9, and the whole array is non-decreasing:
    // the bridging condition only looks at nums[i-1] and nums[i+1], which are equal here.
    check({-1000000000, 1000000000, -1000000000, 1000000000}, 4);
    check({1000000000, -1000000000}, 2);
    check({INT_MIN, INT_MAX, INT_MIN}, 3);                  // beyond the stated range, no arithmetic on values

    for (int t = 0; t < 4000; ++t) {                        // randomised cross-check against the brute
        mt19937 rng(3738 + t);
        int n = (int)(rng() % 12) + 1;
        int span = (t % 3 == 0) ? 3 : 30;                   // narrow span forces ties and equal neighbours
        vector<int> a(n);
        for (int& x : a) x = (int)(rng() % span) - (int)(span / 2);
        vector<int> b = a, c = a;
        int want = SolutionBrute().longestSubarray(b);
        assert(Solution().longestSubarray(c) == want);
    }
    for (int t = 0; t < 60; ++t) {                          // longer arrays, still brute-checked
        mt19937 rng(555 + t);
        int n = (int)(rng() % 200) + 1;
        vector<int> a(n);
        for (int& x : a) x = (int)(rng() % 40) - 20;
        vector<int> b = a, c = a;
        assert(Solution().longestSubarray(b) == SolutionBrute().longestSubarray(c));
    }
    {                                                       // n at the stated limit, 10^5
        int n = 100000;
        vector<int> inc(n);
        iota(inc.begin(), inc.end(), -50000);
        assert(Solution().longestSubarray(inc) == n);       // already non-decreasing
        vector<int> dec(inc.rbegin(), inc.rend());
        assert(Solution().longestSubarray(dec) == 2);       // strictly decreasing
        vector<int> flat(n, 5);
        assert(Solution().longestSubarray(flat) == n);
        vector<int> one = inc;
        one[n / 2] = -1000000000;                           // a single dip in a sorted array
        assert(Solution().longestSubarray(one) == n);       // overwrite it and the whole array is fine
        vector<int> two = inc;
        two[n / 3] = -1000000000;
        two[2 * n / 3] = -1000000000;                       // two dips: only one can be repaired
        // Repairing the later dip keeps [n/3 + 1, n - 1], which is the longer of the two options.
        assert(Solution().longestSubarray(two) == n - n / 3);
        vector<int> zig(n);
        for (int i = 0; i < n; ++i) zig[i] = (i % 2) ? 1000000000 : -1000000000;
        // [-1e9, 1e9, -1e9, 1e9, ...]: overwriting the 1e9 at index 1 with -1e9 gives
        // [-1e9, -1e9, -1e9, 1e9] before the next -1e9 breaks it, so 4, not 3.
        assert(Solution().longestSubarray(zig) == 4);
    }
    puts("longest-non-decreasing-subarray-after-replacing-at-most-one-element: ok");
}
#endif
