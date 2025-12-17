// check-if-array-is-good | LC 2784 | Easy | https://leetcode.com/problems/check-if-array-is-good/
// Approaches: 1) counting array, no sort O(n)  <- primary  2) sort and compare against base[n]
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: derive n from the length, then count. Time O(n), Space O(n). PRIMARY.
// base[n] has n + 1 elements, so the length alone fixes n = nums.size() - 1. There is no search over
// candidate n. From there: n must appear twice, every value in 1..n-1 exactly once, and nothing may
// fall outside 1..n. Deriving n from the length rather than from the maximum is what makes the
// out-of-range check trivial, and it rejects [3,4,4,1,2,1] (length 6 wants n = 5, but there is no 5).
// nums.size() >= 1 so n >= 0; n = 0 means the single-element input [x], never good.
class Solution {
public:
    bool isGood(vector<int>& nums) {
        int n = (int)nums.size() - 1;
        if (n < 1) return false;                        // base[n] has length >= 2
        vector<int> cnt(n + 1, 0);
        for (int x : nums) {
            if (x < 1 || x > n) return false;
            ++cnt[x];
        }
        for (int v = 1; v < n; ++v) if (cnt[v] != 1) return false;
        return cnt[n] == 2;
    }
};

// ===== Approach 2: sort and compare elementwise with base[n]. Time O(n log n), Space O(n).
// Reads straight off the definition of "permutation of base[n]", at the cost of the sort.
class SolutionSort {
public:
    bool isGood(vector<int>& nums) {
        int n = (int)nums.size() - 1;
        if (n < 1) return false;
        vector<int> a = nums, base(n + 1);
        sort(a.begin(), a.end());
        for (int i = 0; i < n; ++i) base[i] = i + 1;    // 1..n
        base[n] = n;                                    // n again
        return a == base;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, bool want) {
    vector<int> copy = nums;
    assert(Solution().isGood(nums) == want);
    assert(SolutionSort().isGood(copy) == want);
}
int main() {
    check({2, 1, 3}, false);            // sample 1: right values, wrong length
    check({1, 3, 3, 2}, true);          // sample 2
    check({1, 1}, true);                // sample 3: base[1], the smallest good array
    check({3, 4, 4, 1, 2, 1}, false);   // sample 4: length 6 wants n = 5, and 5 is missing
    check({1}, false);                  // n = 1 length, base[n] can never have length 1
    check({2, 2}, false);               // length 2 wants base[1] = [1,1]
    check({1, 2}, false);               // n = 1 wanted, but the values are 1 and 2
    check({1, 2, 2}, true);             // base[2]
    check({2, 2, 1}, true);             // same multiset, different order
    check({1, 2, 3}, false);            // missing the duplicate
    check({1, 1, 2}, false);            // the duplicate is on the wrong value
    check({200, 200}, false);           // values at the stated upper bound, far out of range
    check({1, 2, 3, 4, 5, 5}, true);    // base[5]
    check({1, 2, 3, 4, 5, 6}, false);   // 1..n+1 with no repeat

    // n at the stated limit: base[99] has 100 elements, shuffled.
    {
        vector<int> good;
        for (int v = 1; v <= 99; ++v) good.push_back(v);
        good.push_back(99);
        mt19937 rng(2784);
        shuffle(good.begin(), good.end(), rng);
        check(good, true);
        vector<int> bad = good;
        for (int& x : bad) if (x == 1) { x = 99; break; }   // three 99s, no 1
        check(bad, false);
    }
    puts("check-if-array-is-good: ok");
}
#endif
