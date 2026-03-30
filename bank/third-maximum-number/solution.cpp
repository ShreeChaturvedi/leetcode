// third-maximum-number | LC 414 | Easy | https://leetcode.com/problems/third-maximum-number/
// Approaches: 1) sort + unique, O(n log n)  2) three tracked maxima in one pass, O(n) O(1)  <- primary
//             3) a set capped at size 3, O(n log 3) with the dedup handled for you
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: three running maxima, one pass. Time O(n), Space O(1). PRIMARY.
// Answers the follow-up. Two things decide whether this is right:
//
//  1. THE SENTINEL. nums[i] can be -2^31, so INT_MIN is a legal value and cannot double as "not
//     seen yet". Initialise with INT_MIN and [INT_MIN, 1, 2] returns 2 instead of INT_MIN: the real
//     third maximum looks identical to an empty slot. Track the maxima as long long and start below
//     the int range, so "unset" is a value no input can produce. (Three bools, or optional<int>,
//     work as well and read worse.)
//
//  2. DISTINCT. "third distinct maximum", so duplicates collapse. The early `if (v == a || v == b
//     || v == c) continue;` is what makes [2,2,3,1] give 1 and not 2. Without it the duplicate 2
//     shifts the ladder down a rung.
//
// The fallback when fewer than three distinct values exist is the MAXIMUM, not the second maximum
// and not the smallest, which is what makes [1,2] return 2.
class Solution {
public:
    int thirdMax(vector<int>& nums) {
        const long long NONE = LLONG_MIN;         // strictly below every int, so plain > works
        long long a = NONE, b = NONE, c = NONE;   // first, second, third distinct maxima
        for (int v : nums) {
            if (v == a || v == b || v == c) continue;   // distinct only
            if (v > a)      { c = b; b = a; a = v; }
            else if (v > b) { c = b; b = v; }
            else if (v > c) { c = v; }
        }
        return (int)(c == NONE ? a : c);
    }
};

// ===== Approach 1: sort descending, dedup, index. Time O(n log n), Space O(1) extra (sorts in place).
// The obvious one and the one to write under time pressure: unique() after a sort collapses the
// duplicates, then the answer is element 2 if it exists and element 0 otherwise. Slower, impossible
// to get the sentinel wrong, since there is no sentinel.
class SolutionSort {
public:
    int thirdMax(vector<int> nums) {
        sort(nums.begin(), nums.end(), greater<int>());
        nums.erase(unique(nums.begin(), nums.end()), nums.end());
        return nums.size() >= 3 ? nums[2] : nums[0];
    }
};

// ===== Approach 3: set capped at three. Time O(n log 3) = O(n), Space O(1).
// std::set gives distinctness and ordering for free, and erasing begin() whenever the size passes 3
// keeps only the top three. The result is *s.begin() (smallest of the three kept) when three exist,
// and *s.rbegin() (the maximum) otherwise. Cleanest of the three to read; the manual version stays
// primary because it is the one that survives an interviewer asking for no extra containers.
class SolutionSet {
public:
    int thirdMax(vector<int>& nums) {
        set<int> s;
        for (int v : nums) {
            s.insert(v);
            if (s.size() > 3) s.erase(s.begin());
        }
        return s.size() == 3 ? *s.begin() : *s.rbegin();
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // sample 1: three distinct values, the third is the smallest
        vector<int> a{3,2,1};
        assert(Solution().thirdMax(a) == 1);
        assert(SolutionSort().thirdMax(a) == 1);
        assert(SolutionSet().thirdMax(a) == 1);
    }
    {   // sample 2: only two distinct, so return the MAXIMUM (2), not the minimum
        vector<int> a{1,2};
        assert(Solution().thirdMax(a) == 2);
        assert(SolutionSort().thirdMax(a) == 2);
        assert(SolutionSet().thirdMax(a) == 2);
    }
    {   // sample 3: the duplicate 2 must not occupy two rungs of the ladder
        vector<int> a{2,2,3,1};
        assert(Solution().thirdMax(a) == 1);
        assert(SolutionSort().thirdMax(a) == 1);
        assert(SolutionSet().thirdMax(a) == 1);
    }
    {   // THE INT_MIN TRAP. Three distinct values, the third of which is -2^31. Any solution using
        // INT_MIN as "unset" returns 2 here.
        vector<int> a{2,1,INT_MIN};
        assert(Solution().thirdMax(a) == INT_MIN);
        assert(SolutionSort().thirdMax(a) == INT_MIN);
        assert(SolutionSet().thirdMax(a) == INT_MIN);
    }
    {   // same trap with only two distinct values: fall back to the maximum, which is INT_MIN + 1
        vector<int> a{INT_MIN, INT_MIN + 1, INT_MIN};
        assert(Solution().thirdMax(a) == INT_MIN + 1);
        assert(SolutionSort().thirdMax(a) == INT_MIN + 1);
        assert(SolutionSet().thirdMax(a) == INT_MIN + 1);
    }
    {   // single element, the minimum legal length
        vector<int> a{5};
        assert(Solution().thirdMax(a) == 5);
        assert(SolutionSort().thirdMax(a) == 5);
        assert(SolutionSet().thirdMax(a) == 5);
    }
    {   // single element at INT_MIN: one distinct value, and it is the sentinel
        vector<int> a{INT_MIN};
        assert(Solution().thirdMax(a) == INT_MIN);
        assert(SolutionSort().thirdMax(a) == INT_MIN);
        assert(SolutionSet().thirdMax(a) == INT_MIN);
    }
    {   // all identical: one distinct value, return it
        vector<int> a(100, -7);
        assert(Solution().thirdMax(a) == -7);
        assert(SolutionSort().thirdMax(a) == -7);
        assert(SolutionSet().thirdMax(a) == -7);
    }
    {   // both value bounds present plus a middle value, arriving in increasing order so every
        // insertion takes the "new maximum" branch and the ladder shifts twice
        vector<int> a{INT_MIN, 0, INT_MAX};
        assert(Solution().thirdMax(a) == INT_MIN);
        assert(SolutionSort().thirdMax(a) == INT_MIN);
        assert(SolutionSet().thirdMax(a) == INT_MIN);
    }
    {   // ascending order with duplicates interleaved: exercises the "equal to a/b/c" skip on values
        // that would otherwise be new maxima
        vector<int> a{1,1,2,2,3,3,4,4};
        assert(Solution().thirdMax(a) == 2);
        assert(SolutionSort().thirdMax(a) == 2);
        assert(SolutionSet().thirdMax(a) == 2);
    }
    {   // exactly two distinct values among many, so the fallback fires on a long input
        vector<int> a;
        for (int i = 0; i < 1000; i++) a.push_back(i % 2 ? 4 : 9);
        assert(Solution().thirdMax(a) == 9);
        assert(SolutionSet().thirdMax(a) == 9);
    }
    {   // stress at the stated maximum length of 1e4 with the full value range, checked against the
        // sort version
        mt19937 rng(414);
        vector<int> a(10000);
        for (int& v : a) v = (int)rng();          // covers negatives and both extremes' neighbourhood
        int want = SolutionSort().thirdMax(a);
        assert(Solution().thirdMax(a) == want);
        assert(SolutionSet().thirdMax(a) == want);
    }
    {   // randomized small cases over a tiny value range, so ties and "fewer than 3 distinct" both
        // come up constantly. INT_MIN is injected deliberately.
        mt19937 rng(4141);
        for (int t = 0; t < 2000; t++) {
            int n = 1 + rng() % 8;
            vector<int> a(n);
            for (int& v : a) {
                int r = rng() % 6;
                v = r == 0 ? INT_MIN : r == 1 ? INT_MAX : (int)(rng() % 4) - 2;
            }
            int want = SolutionSort().thirdMax(a);
            assert(Solution().thirdMax(a) == want);
            assert(SolutionSet().thirdMax(a) == want);
        }
    }
    puts("third-maximum-number: ok");
}
#endif
