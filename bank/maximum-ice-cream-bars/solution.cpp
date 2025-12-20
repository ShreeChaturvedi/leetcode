// maximum-ice-cream-bars | LC 1833 | Medium | https://leetcode.com/problems/maximum-ice-cream-bars/
// Approaches: 1) counting sort over the price range O(n + maxCost) <- primary, and what the statement demands
//             2) sort then buy cheapest-first O(n log n), the same greedy with a comparison sort
// Greedy is safe because every bar is worth exactly 1 to the answer: swapping any bought bar for a
// cheaper unbought one never lowers the count and never raises the spend, so buying in price order
// is optimal. costs[i] <= 1e5 caps the key range, which is why counting sort beats sorting here.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: counting sort. Time O(n + M) with M = max cost, Space O(M). PRIMARY.
// Walk prices upward, buy as many bars at the current price as the purse allows. coins <= 1e8 and
// costs[i] >= 1, so a long long for the purse is belt-and-braces: k * c stays under 1e8 by
// construction, but the multiply is the one spot where an int would be tight.
class Solution {
public:
    int maxIceCream(vector<int>& costs, int coins) {
        const int M = *max_element(costs.begin(), costs.end());
        vector<int> cnt(M + 1, 0);
        for (int c : costs) ++cnt[c];
        long long purse = coins;
        int bought = 0;
        for (int c = 1; c <= M; ++c) {
            if (purse < c) break;                             // every later price is higher still
            if (!cnt[c]) continue;
            long long k = min<long long>(cnt[c], purse / c);   // how many at this price we can afford
            bought += (int)k;
            purse -= k * c;
        }
        return bought;
    }
};

// ===== Approach 2: comparison sort then prefix. Time O(n log n), Space O(1) extra.
// The natural first answer. Identical greedy; only the sort differs, and it is the one the problem
// asks you to replace.
class SolutionSort {
public:
    int maxIceCream(vector<int>& costs, int coins) {
        vector<int> c = costs;
        sort(c.begin(), c.end());
        long long purse = coins;
        int bought = 0;
        for (int x : c) {
            if (purse < x) break;
            purse -= x;
            ++bought;
        }
        return bought;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // sample 1: 1 + 1 + 2 + 3 = 7 exactly
        vector<int> c{1, 3, 2, 4, 1};
        assert(Solution().maxIceCream(c, 7) == 4);
        assert(SolutionSort().maxIceCream(c, 7) == 4);
    }
    {   // sample 2: cannot afford even the cheapest
        vector<int> c{10, 6, 8, 7, 7, 8};
        assert(Solution().maxIceCream(c, 5) == 0);
        assert(SolutionSort().maxIceCream(c, 5) == 0);
    }
    {   // sample 3: buys everything, coins left over
        vector<int> c{1, 6, 3, 1, 2, 5};
        assert(Solution().maxIceCream(c, 20) == 6);
    }
    {   // single bar, priced exactly at the purse
        vector<int> c{100000};
        assert(Solution().maxIceCream(c, 100000) == 1);
        assert(Solution().maxIceCream(c, 99999) == 0);
    }
    {   // many bars at one price: the count at a price must be respected, not exceeded
        vector<int> c(1000, 5);
        assert(Solution().maxIceCream(c, 100000) == 1000);   // purse buys 20000, only 1000 exist
        assert(Solution().maxIceCream(c, 52) == 10);         // 10 bars, 2 coins stranded
    }
    {   // n and costs at the stated limits: 1e5 bars, prices up to 1e5, coins 1e8
        mt19937 rng(1833);
        vector<int> c(100000);
        for (int& x : c) x = (int)(rng() % 100000) + 1;
        assert(Solution().maxIceCream(c, 100000000) == SolutionSort().maxIceCream(c, 100000000));
        assert(Solution().maxIceCream(c, 1) == SolutionSort().maxIceCream(c, 1));
    }
    {   // random cross-check, small purses where the cutoff lands mid-price-bucket
        mt19937 rng(7);
        for (int t = 0; t < 500; ++t) {
            int n = 1 + rng() % 12;
            vector<int> c(n);
            for (int& x : c) x = (int)(rng() % 9) + 1;
            int coins = (int)(rng() % 40) + 1;
            assert(Solution().maxIceCream(c, coins) == SolutionSort().maxIceCream(c, coins));
        }
    }
    puts("maximum-ice-cream-bars: ok");
}
#endif
