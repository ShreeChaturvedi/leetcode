// counting-bits | LC 338 | Easy | https://leetcode.com/problems/counting-bits/
// Approaches: 1) DP on i >> 1 <- primary  2) DP on i & (i - 1)  3) popcount each value
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: dp[i] = dp[i >> 1] + (i & 1). Time O(n), Space O(1) beyond the output. PRIMARY.
// Dropping the last bit of i gives a strictly smaller number already computed, and the bit you dropped
// is i & 1. This is the "one pass, no builtin" answer the follow-up asks for.
class Solution {
public:
    vector<int> countBits(int n) {
        vector<int> dp(n + 1, 0);
        for (int i = 1; i <= n; ++i) dp[i] = dp[i >> 1] + (i & 1);
        return dp;
    }
};

// ===== Approach 2: dp[i] = dp[i & (i - 1)] + 1. Same O(n).
// i & (i - 1) clears the lowest set bit, landing on a smaller index whose count is already known, so
// the answer is that count plus the one bit removed. No parity term needed.
class SolutionLowBit {
public:
    vector<int> countBits(int n) {
        vector<int> dp(n + 1, 0);
        for (int i = 1; i <= n; ++i) dp[i] = dp[i & (i - 1)] + 1;
        return dp;
    }
};

// ===== Approach 3: popcount every value independently. Time O(n log n) in principle, O(n) with the
// hardware instruction. The baseline the DP replaces; kept to show what the recurrence buys.
class SolutionPopcount {
public:
    vector<int> countBits(int n) {
        vector<int> out(n + 1);
        for (int i = 0; i <= n; ++i) out[i] = popcount((unsigned)i);
        return out;
    }
};
