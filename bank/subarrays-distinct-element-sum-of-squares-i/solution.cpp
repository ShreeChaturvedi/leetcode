// subarrays-distinct-element-sum-of-squares-i | LC 2913 | Easy |
// https://leetcode.com/problems/subarrays-distinct-element-sum-of-squares-i/
// Approaches: 1) rebuild a set per subarray O(n^3)  2) fix the left end, extend right, seen[] flags
//             O(n^2) <- primary  3) range +1 over all left ends, the shape the hard version needs
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: fix i, sweep j, count new values as they appear. Time O(n^2), Space O(101).
// PRIMARY. Extending a subarray to the right never removes a distinct value, so the count only
// goes up, by one exactly when nums[j] has not been seen since i. That kills the inner set rebuild
// of the brute force. Values are 1..100, so a flat bool array beats a hash set outright.
// No modulo and no overflow: n <= 100, so the worst case is 100 distinct values, giving
// sum over L of (101 - L) * L^2 = 8670850 for L = 1..100. That is what makes this the "I" version.
// The "II" problem (LC 2916) is the same sum with n up to 1e5 and an answer mod 1e9+7, which needs
// Approach 3 backed by a lazy segment tree.
class Solution {
public:
    int sumCounts(vector<int>& nums) {
        int n = nums.size(), total = 0;
        vector<char> seen(101);
        for (int i = 0; i < n; ++i) {
            fill(seen.begin(), seen.end(), 0);
            int distinct = 0;
            for (int j = i; j < n; ++j) {
                if (!seen[nums[j]]) { seen[nums[j]] = 1; ++distinct; }
                total += distinct * distinct;
            }
        }
        return total;
    }
};

// ===== Approach 1: the definition, one set per subarray. Time O(n^3), Space O(n).
// Kept because the step from here to Approach 2 is the whole lesson: the set for [i..j+1] is the
// set for [i..j] plus at most one element, so throwing it away every iteration is the waste.
class SolutionBrute {
public:
    int sumCounts(vector<int>& nums) {
        int n = nums.size(), total = 0;
        for (int i = 0; i < n; ++i)
            for (int j = i; j < n; ++j) {
                set<int> s(nums.begin() + i, nums.begin() + j + 1);
                int c = (int)s.size();
                total += c * c;
            }
        return total;
    }
};

// ===== Approach 3: sweep the right end, keep d[i] = distinct count of nums[i..j] for every left
// end i at once. Time O(n^2), Space O(n). Same complexity as Approach 2 here, different shape.
// Moving j to the right adds nums[j] to every window whose left end sits after the previous
// occurrence of that value, so d[i] += 1 for i in (last[nums[j]], j], and every other d[i] is
// untouched. The answer needs sum of d[i]^2 after each step, and a +1 on a range updates it by
//     sum (d + 1)^2 = sum d^2 + 2 * sum d + (length of the range),
// which is three numbers, not a rescan. That identity is why LC 2916 fits in O(n log n): a lazy
// segment tree storing (count, sum d, sum d^2) per node applies the range +1 in O(log n). With
// n <= 100 the update is written out element by element, which keeps the identity visible.
class SolutionDelta {
public:
    int sumCounts(vector<int>& nums) {
        int n = nums.size(), total = 0, sumSq = 0;
        vector<int> d(n, 0), last(101, -1);
        for (int j = 0; j < n; ++j) {
            int lo = last[nums[j]] + 1;  // left ends that gain a distinct value; always lo <= j
            last[nums[j]] = j;
            for (int i = lo; i <= j; ++i) { sumSq += 2 * d[i] + 1; ++d[i]; }
            total += sumSq;  // d[i] is 0 for every i > j, so sumSq is exactly the subarrays ending at j
        }
        return total;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    // the two samples
    { vector<int> a{1, 2, 1}; assert(Solution().sumCounts(a) == 15); }
    { vector<int> a{1, 1};    assert(Solution().sumCounts(a) == 3); }

    // single element, the smallest legal input (1 <= nums.length)
    { vector<int> a{5}; assert(Solution().sumCounts(a) == 1); }

    // all distinct: 1 + 1 + 1 + 4 + 4 + 9 = 20
    { vector<int> a{1, 2, 3}; assert(Solution().sumCounts(a) == 20); }

    // all equal: every one of the 6 subarrays has distinct count 1
    { vector<int> a{7, 7, 7}; assert(Solution().sumCounts(a) == 6); }

    // the value bounds, 1 and 100, and a repeat far from its first occurrence
    { vector<int> a{100, 1, 100}; assert(Solution().sumCounts(a) == 15); }

    // n at the stated limit, all distinct: sum over L of (101 - L) * L^2
    {
        vector<int> a(100);
        iota(a.begin(), a.end(), 1);
        int want = 0;
        for (int L = 1; L <= 100; ++L) want += (101 - L) * L * L;
        assert(want == 8670850);
        assert(Solution().sumCounts(a) == want);
    }

    // n at the stated limit, all equal: one distinct value in each of the 5050 subarrays
    { vector<int> a(100, 42); assert(Solution().sumCounts(a) == 100 * 101 / 2); }

    // all three approaches agree on random arrays, including ones with heavy repetition
    {
        mt19937 rng(2913);
        for (int trial = 0; trial < 300; ++trial) {
            int n = 1 + (int)(rng() % 40);
            int hi = 1 + (int)(rng() % 8);  // small alphabet forces duplicates
            vector<int> a(n);
            for (int &v : a) v = 1 + (int)(rng() % hi);
            int want = SolutionBrute().sumCounts(a);
            assert(Solution().sumCounts(a) == want);
            assert(SolutionDelta().sumCounts(a) == want);
        }
    }

    // and on the full-size worst case, where the brute force still finishes
    {
        vector<int> a(100);
        for (int i = 0; i < 100; ++i) a[i] = i % 37 + 1;
        int want = SolutionBrute().sumCounts(a);
        assert(Solution().sumCounts(a) == want);
        assert(SolutionDelta().sumCounts(a) == want);
    }

    puts("subarrays-distinct-element-sum-of-squares-i: ok");
}
#endif
