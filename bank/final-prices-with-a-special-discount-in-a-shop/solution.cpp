// final-prices-with-a-special-discount-in-a-shop | LC 1475 | Easy | https://leetcode.com/problems/final-prices-with-a-special-discount-in-a-shop/
// Approaches: 1) brute force O(n^2)  2) monotonic stack O(n) <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: monotonic stack, "next element <= current". Time O(n), Space O(n). PRIMARY.
// The stack holds indices whose discount is still unknown, with non-decreasing prices from the
// bottom up. prices[i] resolves every pending index whose price is >= prices[i], so the
// comparison is `>=`, not `>`: the discount rule is prices[j] <= prices[i], ties included.
class Solution {
public:
    vector<int> finalPrices(vector<int>& prices) {
        int n = prices.size();
        vector<int> ans = prices;
        vector<int> st;                                   // indices, prices non-decreasing bottom-up
        for (int i = 0; i < n; ++i) {
            while (!st.empty() && prices[st.back()] >= prices[i]) {
                ans[st.back()] -= prices[i];
                st.pop_back();
            }
            st.push_back(i);
        }
        return ans;                                       // leftover indices keep the full price
    }
};

// ===== Approach 1: brute force, scan right for the first j with prices[j] <= prices[i].
// Time O(n^2), Space O(1). Fine at n <= 500; kept as the reference the stack is checked against.
class SolutionBrute {
public:
    vector<int> finalPrices(vector<int>& prices) {
        int n = prices.size();
        vector<int> ans = prices;
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j)
                if (prices[j] <= prices[i]) { ans[i] -= prices[j]; break; }
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> prices, vector<int> want) {
    assert(Solution().finalPrices(prices) == want);
    assert(SolutionBrute().finalPrices(prices) == want);
}
int main() {
    check({8, 4, 6, 2, 3}, {4, 2, 4, 2, 3});      // sample 1
    check({1, 2, 3, 4, 5}, {1, 2, 3, 4, 5});      // sample 2: strictly increasing, no discounts
    check({10, 1, 1, 6}, {9, 0, 1, 6});           // sample 3: equal prices, discount to 0
    check({5}, {5});                              // single item
    check({4, 4, 4, 4}, {0, 0, 0, 4});            // all equal: `>` instead of `>=` breaks here
    check({9, 8, 7, 6}, {1, 1, 1, 6});            // strictly decreasing
    {                                             // random cross-check against the brute force
        mt19937 rng(1475);
        for (int t = 0; t < 500; ++t) {
            int n = 1 + rng() % 40;
            vector<int> p(n);
            for (int& x : p) x = 1 + rng() % 10;  // small range forces many ties
            assert(Solution().finalPrices(p) == SolutionBrute().finalPrices(p));
        }
    }
    {                                             // n at the stated limit
        vector<int> p(500);
        iota(p.rbegin(), p.rend(), 1);            // 500, 499, ..., 1
        auto got = Solution().finalPrices(p);
        assert(got.back() == 1 && got[0] == 1);   // every item but the last is discounted by 1
    }
    puts("final-prices-with-a-special-discount-in-a-shop: ok");
}
#endif
