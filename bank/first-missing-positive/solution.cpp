// first-missing-positive | LC 41 | Hard | https://leetcode.com/problems/first-missing-positive/
// Approaches: 1) hash set, O(n) time O(n) space (violates the O(1) requirement, kept as the oracle)
//             2) cyclic swap, value v to slot v-1, O(n) time O(1) space  <- primary
//             3) sign marking, O(n) time O(1) space
// C++ only: the whole point is mutating the caller's array as the hash table, which reads the same anywhere.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: index-as-hash. Time O(n), Space O(1). PRIMARY.
// The answer is always in [1, n+1], so only values in [1, n] matter. Put value v at index v-1, then
// the first index whose slot is wrong names the answer.
// The swap loop is the part that goes wrong. Three rules:
//  - `while`, not `if`: the value swapped INTO position i also needs placing.
//  - The termination guard is `nums[nums[i]-1] != nums[i]`, not `nums[i] != i+1`. With duplicates
//    (e.g. [1,1]) the target slot already holds the right value, and swapping would loop forever.
//  - Read nums[i] fresh each iteration; caching it before the swap corrupts the next comparison.
class Solution {
public:
    int firstMissingPositive(vector<int>& nums) {
        int n = (int)nums.size();
        for (int i = 0; i < n; ++i) {
            while (nums[i] > 0 && nums[i] <= n && nums[nums[i] - 1] != nums[i])
                swap(nums[i], nums[nums[i] - 1]);
        }
        for (int i = 0; i < n; ++i)
            if (nums[i] != i + 1) return i + 1;
        return n + 1;                               // 1..n are all present
    }
};

// ===== Approach 3: sign marking. Time O(n), Space O(1). Same idea, presence recorded in the sign bit.
// Pass 1 rewrites every out-of-range value to n+1 so nothing outside [1, n] survives to confuse pass 2.
// Pass 2 negates nums[v-1] to mean "v is present"; abs() is needed because a slot may already be marked.
// nums[i] can be INT_MIN, so the sanitising pass has to happen before any negation.
class SolutionSign {
public:
    int firstMissingPositive(vector<int>& nums) {
        int n = (int)nums.size();
        for (int i = 0; i < n; ++i)
            if (nums[i] <= 0 || nums[i] > n) nums[i] = n + 1;
        for (int i = 0; i < n; ++i) {
            int v = abs(nums[i]);
            if (v <= n && nums[v - 1] > 0) nums[v - 1] = -nums[v - 1];
        }
        for (int i = 0; i < n; ++i)
            if (nums[i] > 0) return i + 1;
        return n + 1;
    }
};

// ===== Approach 1: hash set. Time O(n), Space O(n). Rejected by the problem's O(1)-space requirement,
// kept as the reference the two in-place versions are checked against.
class SolutionSet {
public:
    int firstMissingPositive(vector<int>& nums) {
        unordered_set<int> seen(nums.begin(), nums.end());
        for (int k = 1; ; ++k)
            if (!seen.count(k)) return k;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int want) {
    vector<int> a = nums, b = nums, c = nums;       // every version mutates its input
    assert(Solution().firstMissingPositive(a) == want);
    assert(SolutionSign().firstMissingPositive(b) == want);
    assert(SolutionSet().firstMissingPositive(c) == want);
}

int main() {
    check({1, 2, 0}, 3);                            // sample 1
    check({3, 4, -1, 1}, 2);                        // sample 2
    check({7, 8, 9, 11, 12}, 1);                    // sample 3, everything is out of range
    check({1}, 2);                                  // single element, present
    check({2}, 1);                                  // single element, missing 1
    check({1, 1}, 2);                               // duplicates: the case that hangs a naive swap loop
    check({2, 2, 2, 2}, 1);                         // all the same, and it is not 1
    check({1, 1, 1, 1}, 2);
    check({0, 0, 0}, 1);                            // zeros are not positive
    check({-1, -2, -3}, 1);                         // all negative
    check({1, 2, 3, 4, 5}, 6);                      // 1..n complete, answer is n+1
    check({5, 4, 3, 2, 1}, 6);                      // same, reversed
    check({INT_MIN, INT_MAX, 1}, 2);                // boundary values must not overflow or index out of range
    check({INT_MAX, INT_MIN}, 1);
    check({3, 4, -1, 1, 1}, 2);                     // duplicate plus an out-of-range value
    {                                               // randomised cross-check against the set oracle
        mt19937 rng(41);                            // small n and a small value range so collisions are dense
        for (int t = 0; t < 5000; ++t) {
            int n = (int)(rng() % 8) + 1;
            vector<int> a(n);
            for (int& x : a) x = (int)(rng() % 12) - 3;      // -3..8, straddles the [1, n] window
            vector<int> b = a, c = a, d = a;
            int want = SolutionSet().firstMissingPositive(d);
            assert(Solution().firstMissingPositive(b) == want);
            assert(SolutionSign().firstMissingPositive(c) == want);
        }
    }
    {                                               // randomised with extreme values mixed in
        mt19937 rng(4141);
        for (int t = 0; t < 2000; ++t) {
            int n = (int)(rng() % 10) + 1;
            vector<int> a(n);
            for (int& x : a) {
                int pick = (int)(rng() % 5);
                if (pick == 0) x = INT_MIN;
                else if (pick == 1) x = INT_MAX;
                else if (pick == 2) x = 0;
                else x = (int)(rng() % 11) - 2;
            }
            vector<int> b = a, c = a, d = a;
            int want = SolutionSet().firstMissingPositive(d);
            assert(Solution().firstMissingPositive(b) == want);
            assert(SolutionSign().firstMissingPositive(c) == want);
        }
    }
    {                                               // 10^5, the stated limit: a permutation of 1..n with one hole
        int n = 100000;
        vector<int> big(n);
        iota(big.begin(), big.end(), 1);
        big[54321] = n + 500;                       // punch out the value 54322
        shuffle(big.begin(), big.end(), mt19937(7));
        vector<int> a = big, b = big;
        assert(Solution().firstMissingPositive(a) == 54322);
        assert(SolutionSign().firstMissingPositive(b) == 54322);
    }
    {                                               // 10^5 of the same value: the swap loop must not spin
        vector<int> big(100000, 5);
        assert(Solution().firstMissingPositive(big) == 1);
    }
    puts("first-missing-positive: ok");
}
#endif
