// find-missing-and-repeated-values | LC 2965 | Easy | https://leetcode.com/problems/find-missing-and-repeated-values/
// Approaches: 1) count array over 1..n*n  <- primary  2) sum and sum-of-squares identities, O(1) space
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: bucket count. Time O(n^2), Space O(n^2). PRIMARY.
// Every value in 1..n*n appears once except a (twice) and b (never). Count and read them off.
class Solution {
public:
    vector<int> findMissingAndRepeatedValues(vector<vector<int>>& grid) {
        int n = grid.size(), m = n * n;
        vector<int> cnt(m + 1, 0);
        for (auto& row : grid)
            for (int v : row) ++cnt[v];
        vector<int> ans(2);
        for (int v = 1; v <= m; ++v) {
            if (cnt[v] == 2) ans[0] = v;               // repeated
            else if (cnt[v] == 0) ans[1] = v;          // missing
        }
        return ans;
    }
};

// ===== Approach 2: algebra. Time O(n^2), Space O(1).
// With a repeated and b missing:
//   S1 = sum(grid) - sum(1..m)       = a - b
//   S2 = sumsq(grid) - sumsq(1..m)   = a^2 - b^2 = (a - b)(a + b)
// so a + b = S2 / S1 (S1 != 0 because a != b), and a = (S1 + S2/S1) / 2.
// m <= 2500 so sumsq is up to ~5.2e9: long long, not int.
class SolutionMath {
public:
    vector<int> findMissingAndRepeatedValues(vector<vector<int>>& grid) {
        long long n = grid.size(), m = n * n, s1 = 0, s2 = 0;
        for (auto& row : grid)
            for (long long v : row) { s1 += v; s2 += v * v; }
        s1 -= m * (m + 1) / 2;                          // a - b
        s2 -= m * (m + 1) * (2 * m + 1) / 6;            // a^2 - b^2
        long long sum = s2 / s1;                        // a + b
        return {(int)((s1 + sum) / 2), (int)((sum - s1) / 2)};
    }
};
