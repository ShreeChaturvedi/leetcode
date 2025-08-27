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
