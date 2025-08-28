// best-time-to-buy-and-sell-stock | LC 121 | Easy | https://leetcode.com/problems/best-time-to-buy-and-sell-stock/
// Approaches: 1) brute force O(n^2)  2) running minimum, one pass O(n)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: track the lowest price seen so far. Time O(n), Space O(1). PRIMARY.
// Selling on day i is only ever worth prices[i] - min(prices[0..i-1]), so there is nothing to
// search: carry the running minimum and the best profit in two scalars. Buy must come before
// sell, which is exactly why `best` is updated before `low` folds in today's price... or
// equivalently, why `low` starts at prices[0] and today's profit is measured against the old low.
// No transaction is allowed, so the answer floors at 0 and never goes negative.
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int low = INT_MAX, best = 0;
        for (int p : prices) {
            best = max(best, p - low);                        // sell today against the old low
            low = min(low, p);                                // only then can today be a buy day
        }
        return best;
    }
};

// ===== Approach 1: try every (buy, sell) pair. Time O(n^2), Space O(1). Times out at n = 1e5.
// Kept because the optimal version is literally this loop with the inner max hoisted out.
class SolutionBrute {
public:
    int maxProfit(vector<int>& prices) {
        int best = 0, n = prices.size();
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j) best = max(best, prices[j] - prices[i]);
        return best;
    }
};

// ===== Approach 3: Kadane on the daily differences. Time O(n), Space O(1).
// Profit over a hold from i to j telescopes to the sum of the daily deltas, so "best single
// transaction" is "maximum subarray of the delta array". Same numbers, different name; useful
// because it is the version that generalizes to the harder Buy-and-Sell variants.
class SolutionKadane {
public:
    int maxProfit(vector<int>& prices) {
        int cur = 0, best = 0;
        for (size_t i = 1; i < prices.size(); ++i) {
            cur = max(0, cur + prices[i] - prices[i - 1]);     // drop the prefix once it goes negative
            best = max(best, cur);
        }
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> prices, int want) {
    assert(Solution().maxProfit(prices) == want);
    assert(SolutionBrute().maxProfit(prices) == want);
    assert(SolutionKadane().maxProfit(prices) == want);
}

int main() {
    check({7, 1, 5, 3, 6, 4}, 5);                             // sample 1: buy at 1, sell at 6
    check({7, 6, 4, 3, 1}, 0);                                // sample 2: monotone down, no trade
    check({1}, 0);                                            // single day, cannot buy and sell
    check({1, 2}, 1);                                         // smallest profitable input
    check({2, 4, 1}, 2);                                      // the global min comes AFTER the peak
    check({3, 3, 3}, 0);                                      // all equal
    check({0, 10000}, 10000);                                 // stated value bounds, 0..1e4
    check({2, 1, 4, 9, 1, 3}, 8);                             // best pair straddles a later dip
    {                                                         // n = 1e5, the stated maximum:
        vector<int> p(100000);                                // O(n^2) would not finish
        for (int i = 0; i < 100000; ++i) p[i] = (i * 7919) % 10001;
        int a = Solution().maxProfit(p), b = SolutionKadane().maxProfit(p);
        assert(a == b);
        int low = INT_MAX, want = 0;                          // recompute independently
        for (int x : p) { want = max(want, x - low); low = min(low, x); }
        assert(a == want);
    }
    puts("best-time-to-buy-and-sell-stock: ok");
}
#endif
