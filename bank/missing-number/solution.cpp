// missing-number | LC 268 | Easy | https://leetcode.com/problems/missing-number/
// Approaches: 1) XOR of indices and values <- primary  2) Gauss sum  3) cyclic placement
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: XOR. Time O(n), Space O(1). PRIMARY.
// XOR every index 0..n together with every value. Each present number appears exactly twice and cancels
// (x ^ x == 0); the missing one appears once and survives. Seeding with n covers the index that the
// loop over [0, n) never reaches. Unlike the sum, this cannot overflow at any n.
class Solution {
public:
    int missingNumber(vector<int>& nums) {
        int n = nums.size();
        int acc = n;                                  // the index the loop below never produces
        for (int i = 0; i < n; ++i) acc ^= i ^ nums[i];
        return acc;
    }
};

// ===== Approach 2: Gauss sum. Time O(n), Space O(1).
// expected = n(n+1)/2, answer = expected - actual. n <= 10^4 here so n(n+1)/2 <= ~5*10^7 fits in int,
// but the accumulator is long long anyway: the same code at n = 10^5 overflows a 32-bit sum.
class SolutionSum {
public:
    int missingNumber(vector<int>& nums) {
        long long n = nums.size();
        long long expected = n * (n + 1) / 2;
        long long actual = accumulate(nums.begin(), nums.end(), 0LL);
        return (int)(expected - actual);
    }
};

// ===== Approach 3: cyclic placement. Time O(n) amortized, Space O(1), but it mutates the input.
// Swap each value v < n to index v. Afterwards the one index i with nums[i] != i is the answer.
class SolutionCyclic {
public:
    int missingNumber(vector<int>& nums) {
        int n = nums.size();
        for (int i = 0; i < n; ++i)
            while (nums[i] != n && nums[i] != i) swap(nums[i], nums[nums[i]]);
        for (int i = 0; i < n; ++i)
            if (nums[i] != i) return i;
        return n;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int want) {
    vector<int> a = nums, b = nums, c = nums;              // SolutionCyclic mutates its input
    assert(Solution().missingNumber(a) == want);
    assert(SolutionSum().missingNumber(b) == want);
    assert(SolutionCyclic().missingNumber(c) == want);
}
int main() {
    check({3,0,1}, 2);                                     // sample 1
    check({0,1}, 2);                                       // sample 2: missing value is n itself
    check({9,6,4,2,3,5,7,0,1}, 8);                         // sample 3
    check({0}, 1);                                         // n = 1, 0 present
    check({1}, 0);                                         // n = 1, 0 missing
    check({1,2,3,4}, 0);                                   // missing 0, the low boundary
    {                                                      // exhaustive: every n up to 60, every hole
        for (int n = 1; n <= 60; ++n) {
            for (int miss = 0; miss <= n; ++miss) {
                vector<int> v;
                for (int x = 0; x <= n; ++x) if (x != miss) v.push_back(x);
                check(v, miss);
            }
        }
    }
    {                                                      // n at the stated limit, 10^4
        int n = 10000;
        vector<int> v(n);
        iota(v.begin(), v.end(), 0);
        v[4321] = n;                                       // 4321 is now the hole
        check(v, 4321);
    }
    puts("missing-number: ok");
}
#endif
