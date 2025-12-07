// coin-change-ii | LC 518 | Medium | https://leetcode.com/problems/coin-change-ii/
// Approaches: 1) 2D DP over (coins used, amount)  2) 1D rolling DP, coin outer  <- primary
// Constraints: 1 <= coins.length <= 300, distinct, 1 <= coins[i] <= 5000, 0 <= amount <= 5000,
// answer fits in a signed 32-bit int. Unbounded supply of each coin.
// This counts COMBINATIONS, not permutations: {1,2} and {2,1} are one way. That single fact
// decides the loop order. Coin on the outside means each combination is generated in exactly one
// coin order. Swapping the loops (amount outside) counts permutations, which is LC 377.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: 1D DP, coin loop outside. Time O(n * amount), Space O(amount). PRIMARY.
// dp[a] = ways to make a using the coins processed so far. Sweeping a upward reuses dp[a - c]
// from the CURRENT coin's row, which is what allows a coin to be used repeatedly (contrast with
// 0/1 knapsack, which sweeps downward). dp[0] = 1: the empty selection is one way to make 0.
class Solution {
public:
    int change(int amount, vector<int>& coins) {
        vector<unsigned> dp(amount + 1, 0);          // unsigned only to make the sum wrap-safe
        dp[0] = 1;
        for (int c : coins)
            for (int a = c; a <= amount; ++a)
                dp[a] += dp[a - c];
        return (int)dp[amount];
    }
};

// ===== Approach 1: explicit 2D table. Time O(n * amount), Space O(n * amount).
// dp[i][a] = ways to make a using only the first i coins; either skip coin i-1 (dp[i-1][a]) or
// use one more of it (dp[i][a - coin]). Kept because the 1D version is this table with the row
// index dropped, and the loop-order rule is obvious here and invisible there.
class SolutionTable {
public:
    int change(int amount, vector<int>& coins) {
        int n = (int)coins.size();
        vector<vector<unsigned>> dp(n + 1, vector<unsigned>(amount + 1, 0));
        for (int i = 0; i <= n; ++i) dp[i][0] = 1;
        for (int i = 1; i <= n; ++i)
            for (int a = 1; a <= amount; ++a) {
                dp[i][a] = dp[i - 1][a];                                 // skip this coin entirely
                if (a >= coins[i - 1]) dp[i][a] += dp[i][a - coins[i - 1]];   // use one more of it
            }
        return (int)dp[n][amount];
    }
};

#ifndef LEETCODE_SUBMIT
static void check(int amount, vector<int> coins, int want) {
    vector<int> a = coins, b = coins;
    assert(Solution().change(amount, a) == want);
    assert(SolutionTable().change(amount, b) == want);
}
int main() {
    check(5, {1, 2, 5}, 4);                     // sample 1
    check(3, {2}, 0);                           // sample 2: unreachable
    check(10, {10}, 1);                         // sample 3
    check(0, {1, 2, 5}, 1);                     // amount 0: the empty selection, dp[0] = 1
    check(0, {7}, 1);                           // amount 0 with no usable coin, still 1
    check(4, {1, 2, 3}, 4);                     // 1111, 112, 22, 13. permutation counting says 7
    check(5000, {5000}, 1);                     // the largest amount, single exact coin
    check(4999, {5000}, 0);                     // coin larger than the amount
    check(500, {3, 5, 7, 11}, 19478);           // several coins, no shortcut structure
    check(300, {1, 2, 5, 10, 25}, 177456);      // US coins, a value big enough to catch off-by-ones
    {                                           // combinations vs permutations, the whole lesson
        vector<int> coins{1, 2};
        assert(Solution().change(4, coins) == 3);        // 1111, 112, 22
    }
    {   // stress: 300 coins x amount 5000, the stated maxima. 1.5e6 dp updates, instant if the
        // complexity is right. The true count here is a 247-bit number, far past what LeetCode
        // promises fits in an int, so the only honest assertion is that both DPs wrap identically
        // (unsigned wraparound is defined; signed overflow would be UB, which is why dp is unsigned).
        vector<int> coins(300);
        for (int i = 0; i < 300; ++i) coins[i] = i + 1;  // distinct, within 1..5000
        assert((unsigned)Solution().change(5000, coins) == 2922540231u);
        assert(Solution().change(5000, coins) == SolutionTable().change(5000, coins));
    }
    {                                           // only coin 1: exactly one way for every amount
        vector<int> coins{1};
        for (int a : {1, 2, 100, 5000}) assert(Solution().change(a, coins) == 1);
    }
    puts("coin-change-ii: ok");
}
#endif
