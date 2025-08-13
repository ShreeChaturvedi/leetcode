// best-time-to-buy-and-sell-stock-ii | LC 122 | Medium | https://leetcode.com/problems/best-time-to-buy-and-sell-stock-ii/
// Approaches: 1) hold/free DP O(n)  2) greedy, sum every positive delta O(n)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: greedy on consecutive deltas. Time O(n), Space O(1). PRIMARY.
// Unlimited transactions and same-day buy/sell mean any rise from p[i] to p[j] can be decomposed
// into the consecutive steps between them, so taking every positive step is optimal and no
// peak/valley bookkeeping is needed.
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int profit = 0;
        for (int i = 1; i < (int)prices.size(); ++i)
            profit += max(0, prices[i] - prices[i - 1]);
        return profit;
    }
};

// ===== Approach 1: state machine DP. Time O(n), Space O(1).
// free = best cash holding no stock, hold = best cash holding one. This is the version that
// survives when the problem adds a fee or a cooldown; the greedy does not.
class SolutionDP {
public:
    int maxProfit(vector<int>& prices) {
        int free = 0, hold = INT_MIN / 2;
        for (int p : prices) {
            int prevFree = free;
            free = max(free, hold + p);         // sell today
            hold = max(hold, prevFree - p);     // buy today
        }
        return free;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> prices, int want) {
    assert(Solution().maxProfit(prices) == want);
    assert(SolutionDP().maxProfit(prices) == want);
}
int main() {
    check({7, 1, 5, 3, 6, 4}, 7);                                   // sample: 4 + 3
    check({1, 2, 3, 4, 5}, 4);                                      // monotone up, one long climb
    check({7, 6, 4, 3, 1}, 0);                                      // monotone down, never trade
    check({1}, 0);                                                  // single day
    check({2, 2, 2}, 0);                                            // flat prices
    check({1, 5, 1, 5, 1, 5}, 12);                                  // sawtooth, must take every rise
    {                                                               // large sawtooth, n at the limit
        vector<int> a(30000);
        for (int i = 0; i < 30000; ++i) a[i] = (i % 2) ? 10000 : 0;
        assert(Solution().maxProfit(a) == 15000 * 10000);
    }
    puts("best-time-to-buy-and-sell-stock-ii: ok");
}
#endif
