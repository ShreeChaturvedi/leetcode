// best-time-to-buy-and-sell-stock-iv | LC 188 | Hard | https://leetcode.com/problems/best-time-to-buy-and-sell-stock-iv/
// Approaches: 1) exponential buy/sell recursion  2) full 2D table O(nk)  3) rolling buy/sell arrays, O(nk) time O(k) space  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 3: two rolling arrays over transactions. Time O(n*min(k, n/2)), Space O(k). PRIMARY.
// buy[j]  = best balance after opening the j-th transaction (holding a share)
// sell[j] = best balance after closing the j-th transaction (holding nothing)
// Updating in place, j upward, does read values that today's price already touched: buy[j]
// reads a sell[j-1] that may include a sale made today, and sell[j] reads a buy[j] that may
// include a purchase made today. Both are harmless because a same-day buy and sell nets
// exactly 0, so neither can beat the value already stored. No previous-day copy is needed.
//
// On the table size: the constraints are k <= 100 and prices.length <= 1000, so a full 2D table
// is at most 1e5 ints, about 400 KB. That is not actually a problem, and any claim that k here
// forces a space trick is wrong. The bound that does matter is k >= n/2: with n prices you can
// never close more than floor(n/2) transactions, so anything above that is dead work, and for
// n small with k = 100 the cap is most of the loop. Clamping k first is the real win.
class Solution {
public:
    int maxProfit(int k, vector<int>& prices) {
        int n = prices.size();
        if (n < 2 || k == 0) return 0;
        k = min(k, n / 2);
        if (k == 0) return 0;
        const int NEG = INT_MIN / 2;   // /2 so buy[j] + price cannot underflow
        vector<int> buy(k + 1, NEG), sell(k + 1, 0);
        for (int p : prices)
            for (int j = 1; j <= k; ++j) {
                buy[j] = max(buy[j], sell[j - 1] - p);
                sell[j] = max(sell[j], buy[j] + p);
            }
        return sell[k];
    }
};

// ===== Approach 2: the explicit 2D table, dp[j][i] = best profit using at most j transactions
// within prices[0..i]. Time O(nk), Space O(nk). Kept because it is where the recurrence is
// readable: either do nothing new on day i, or close a transaction on day i that was opened on
// some earlier day m, and the inner max over m collapses into a running `best`.
class SolutionTable {
public:
    int maxProfit(int k, vector<int>& prices) {
        int n = prices.size();
        if (n < 2 || k == 0) return 0;
        k = min(k, n / 2);
        if (k == 0) return 0;
        vector<vector<int>> dp(k + 1, vector<int>(n, 0));
        for (int j = 1; j <= k; ++j) {
            int best = -prices[0];                    // max over m <= i-1 of dp[j-1][m] - prices[m]
            for (int i = 1; i < n; ++i) {
                dp[j][i] = max(dp[j][i - 1], prices[i] + best);
                best = max(best, dp[j - 1][i] - prices[i]);
            }
        }
        return dp[k][n - 1];
    }
};

// ===== Approach 1: brute force. Time O(2^n), Space O(n). Exponential, useless on the real
// limits, kept only as the definition the DP is checked against in the stress test below.
class SolutionBrute {
public:
    int maxProfit(int k, vector<int>& prices) { return go(prices, 0, k, false); }

private:
    int go(const vector<int>& p, int i, int t, bool holding) {
        if (i == (int)p.size()) return 0;
        int best = go(p, i + 1, t, holding);                              // idle
        if (holding) best = max(best, p[i] + go(p, i + 1, t, false));     // sell
        else if (t > 0) best = max(best, -p[i] + go(p, i + 1, t - 1, true));  // buy, spends one
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // sample 1
        vector<int> p{2, 4, 1};
        assert(Solution().maxProfit(2, p) == 2);
        assert(SolutionTable().maxProfit(2, p) == 2);
        assert(SolutionBrute().maxProfit(2, p) == 2);
    }
    {   // sample 2: both transactions are used
        vector<int> p{3, 2, 6, 5, 0, 3};
        assert(Solution().maxProfit(2, p) == 7);
        assert(SolutionTable().maxProfit(2, p) == 7);
    }
    {   // n = 1, the stated minimum, and a strictly decreasing series: nothing to earn
        vector<int> one{5};
        assert(Solution().maxProfit(100, one) == 0);
        vector<int> down{7, 6, 4, 3, 1};
        assert(Solution().maxProfit(3, down) == 0);
        vector<int> flat(50, 4);
        assert(Solution().maxProfit(2, flat) == 0);
    }
    {   // k = 1 must not let two transactions sneak through
        vector<int> p{1, 5, 1, 5};
        assert(Solution().maxProfit(1, p) == 4);
        assert(Solution().maxProfit(2, p) == 8);
        assert(SolutionBrute().maxProfit(1, p) == 4);
    }
    {   // k far above the useful cap: k = 100 on 6 prices clamps to 3 and matches the greedy
        // sum of every positive day-to-day rise
        vector<int> p{1, 9, 2, 8, 3, 7};
        int greedy = 0;
        for (size_t i = 1; i < p.size(); ++i) greedy += max(0, p[i] - p[i - 1]);
        assert(Solution().maxProfit(100, p) == greedy);
        assert(SolutionTable().maxProfit(100, p) == greedy);
        assert(SolutionBrute().maxProfit(100, p) == greedy);
    }
    {   // stress: DP vs the exponential definition on small random inputs, prices from 0 as
        // the constraints allow (0 <= prices[i])
        mt19937 rng(188);
        for (int t = 0; t < 400; ++t) {
            int n = 1 + (int)(rng() % 11);
            int k = 1 + (int)(rng() % 4);
            vector<int> p(n);
            for (int& v : p) v = (int)(rng() % 12);
            int want = SolutionBrute().maxProfit(k, p);
            assert(Solution().maxProfit(k, p) == want);
            assert(SolutionTable().maxProfit(k, p) == want);
        }
    }
    {   // the stated limits: n = 1000, k = 100. Zig-zag 0/1000 gives 500 usable transactions,
        // so k binds at 100 and the profit is 100 * 1000.
        vector<int> p(1000);
        for (int i = 0; i < 1000; ++i) p[i] = (i % 2) ? 1000 : 0;
        assert(Solution().maxProfit(100, p) == 100 * 1000);
        assert(SolutionTable().maxProfit(100, p) == 100 * 1000);
        assert(Solution().maxProfit(500, p) == 500 * 1000);   // the whole zig-zag, fits in int
    }
    puts("best-time-to-buy-and-sell-stock-iv: ok");
}
#endif
