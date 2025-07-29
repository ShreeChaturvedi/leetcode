// longest-consecutive-sequence | LC 128 | Medium | https://leetcode.com/problems/longest-consecutive-sequence/
// Approaches: 1) sort + scan O(n log n) (violates the stated O(n) requirement)
//             2) hash set, walk only from run starts O(n)  <- primary
// C++ only: same set-membership trick in every language.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: hash set, expand only from a run's start. Time O(n), Space O(n). PRIMARY.
// The guard `!set.count(x - 1)` is the whole algorithm. Without it you re-walk every run from
// every member and it degrades to O(n^2) on [1..n]. With it, the inner while runs once per run
// and touches each element at most once overall, so all inner iterations sum to <= n.
// Building the set also dedups, which is why [1,0,1,2] answers 3 and not 4.
class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        unordered_set<int> s(nums.begin(), nums.end());
        int best = 0;
        for (int x : s) {
            if (x != INT_MIN && s.count(x - 1)) continue;   // x is not the start of its run: skip
            int cur = x, len = 1;
            while (cur != INT_MAX && s.count(cur + 1)) { ++cur; ++len; }   // guard: cur+1 must not overflow
            best = max(best, len);
        }
        return best;
    }
};

// ===== Approach 1: sort, then scan for runs. Time O(n log n), Space O(1) extra.
// Rejected by the problem's explicit "must run in O(n)", but it is the honest first answer and
// the one to state before producing the set trick. Duplicates must be skipped, not counted.
class SolutionSort {
public:
    int longestConsecutive(vector<int>& nums) {
        if (nums.empty()) return 0;
        sort(nums.begin(), nums.end());
        int best = 1, len = 1;
        for (size_t i = 1; i < nums.size(); ++i) {
            if (nums[i] == nums[i - 1]) continue;                   // duplicate: run length unchanged
            if ((long long)nums[i] == (long long)nums[i - 1] + 1) ++len;
            else len = 1;
            best = max(best, len);
        }
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int want) {
    vector<int> copy = nums;
    assert(Solution().longestConsecutive(nums) == want);
    assert(SolutionSort().longestConsecutive(copy) == want);        // sort version mutates
}
int main() {
    check({100, 4, 200, 1, 3, 2}, 4);                    // sample 1
    check({0, 3, 7, 2, 5, 8, 4, 6, 0, 1}, 9);            // sample 2: a duplicated 0
    check({1, 0, 1, 2}, 3);                              // sample 3: duplicates must not inflate
    check({}, 0);                                        // empty (constraints allow length 0)
    check({5}, 1);                                       // single element
    check({7, 7, 7, 7}, 1);                              // all identical
    check({-1000000000, 1000000000}, 1);                 // value-range extremes, no run
    check({2147483647}, 1);                              // x + len must not overflow at INT_MAX
    check({-3, -2, -1, 0, 1}, 5);                        // run crossing zero
    check({10, 30, 20}, 1);                              // no two adjacent values
    {                                                    // n = 1e5 as one long run, shuffled:
        vector<int> a(100000);                           // this is what kills the missing-guard
        iota(a.begin(), a.end(), -50000);                // version (O(n^2))
        mt19937 rng(1);
        shuffle(a.begin(), a.end(), rng);
        assert(Solution().longestConsecutive(a) == 100000);
    }
    puts("longest-consecutive-sequence: ok");
}
#endif
