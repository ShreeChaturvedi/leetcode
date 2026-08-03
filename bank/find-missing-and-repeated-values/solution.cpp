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

#ifndef LEETCODE_SUBMIT
static void check(vector<vector<int>> grid, vector<int> want) {
    { auto g = grid; assert(Solution().findMissingAndRepeatedValues(g) == want); }
    { auto g = grid; assert(SolutionMath().findMissingAndRepeatedValues(g) == want); }
}
int main() {
    check({{1, 3}, {2, 2}}, {2, 4});                                   // sample 1
    check({{9, 1, 7}, {8, 9, 2}, {3, 4, 6}}, {9, 5});                 // sample 2
    check({{1, 1}, {3, 4}}, {1, 2});                                   // n = 2 min, a = 1 missing 2
    check({{2, 2}, {3, 4}}, {2, 1});                                   // missing is 1
    check({{1, 2}, {3, 3}}, {3, 4});                                   // missing is m = n*n
    check({{4, 3}, {1, 1}}, {1, 2});                                   // unsorted rows
    {   // n at the stated limit (50). Place a = 42 twice and drop b = 777.
        int n = 50, m = n * n, a = 42, b = 777;
        vector<vector<int>> g(n, vector<int>(n));
        int k = 1;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) {
                int v = k++;
                if (v == b) v = a;
                g[i][j] = v;
            }
        check(g, {a, b});
    }
    check({{9, 2, 3}, {4, 5, 6}, {7, 8, 9}}, {9, 1});                 // a > b, missing is 1
    check({{1, 2, 3}, {4, 5, 6}, {7, 8, 1}}, {1, 9});                 // a < b, missing is m
    puts("find-missing-and-repeated-values: ok");
}
#endif
