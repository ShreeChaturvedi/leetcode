// maximum-number-of-items-from-sale-i | LC 3946 | Medium
// https://leetcode.com/problems/maximum-number-of-items-from-sale-i/
// Approaches: 1) divisor counts + suffix 0/1 knapsack over price-sorted items, O(n * budget)  <- primary
//             2) enumerate every subset of item types (ground truth, only for tiny n)
//
// Three separate observations, and the problem is only hard until all three are in place.
//
// (a) What a purchase is worth. Let cnt[f] = how many items j have f | factor_j. Buying item i for
//     the FIRST time yields the copy itself plus one free copy of every j != i with factor_i |
//     factor_j, which is exactly cnt[factor_i] - 1 items. So activating i is worth cnt[factor_i]
//     total, for a cost of price_i. Note cnt counts item indices, not distinct factors, and a
//     second item with the same factor does count. Compute cnt for every f in 1..1500 by summing
//     the factor frequency over multiples of f: O(F log F).
//
// (b) What a repeat purchase is worth. Every copy after the first gives no free copies, so it is
//     worth exactly 1 for price_i. With leftover budget you therefore buy repeats of the CHEAPEST
//     activated item, and only that one: leftover / min{price_i : i activated}.
//
// (c) How to make (b) tractable. Sort items by price ascending. Then for any activated set S, the
//     cheapest member is the one with the smallest index. Fix that index m: item m is activated,
//     every other member comes from m+1..n-1, and the repeat price is p_m. Run one suffix knapsack
//     g[m][b] = best activation value using items m..n-1 within cost b, then
//         answer = max over m, over b of  v_m + g[m+1][b] + (budget - p_m - b) / p_m.
//     Fixing m costs nothing extra because g is already computed for every suffix.
//
// g[m+1][b] is "cost at most b", so the leftover term (budget - p_m - b) only ever understates the
// real leftover; the true optimum shows up at the b that equals the exact cost, and every other
// (b, g) pair is a valid lower bound. Maximizing over all b is therefore correct.
//
// Bounds: n <= 1000, factor and price <= 1500, budget <= 1500. The knapsack table is
// 1001 x 1501 ints (about 6 MB) and the total answer stays under 1000 * 1000 + 1500, so int is fine.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: suffix knapsack over price-sorted items. Time O(n * budget + F log F),
// Space O(n * budget). PRIMARY.
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        const int F = 1501;
        vector<int> freq(F, 0);
        for (const auto& it : items) freq[it[0]]++;
        // cnt[f] = number of items whose factor is a multiple of f
        vector<int> cnt(F, 0);
        for (int f = 1; f < F; ++f)
            for (int m = f; m < F; m += f) cnt[f] += freq[m];

        int n = (int)items.size();
        vector<pair<int, int>> pv(n);  // (price, activation value)
        for (int i = 0; i < n; ++i) pv[i] = {items[i][1], cnt[items[i][0]]};
        sort(pv.begin(), pv.end());  // ascending price; the cheapest activated item is the earliest

        // g[m][b] = best activation value from items m..n-1 spending at most b
        vector<vector<int>> g(n + 1, vector<int>(budget + 1, 0));
        for (int m = n - 1; m >= 0; --m) {
            auto [p, v] = pv[m];
            for (int b = 0; b <= budget; ++b) {
                int best = g[m + 1][b];
                if (b >= p) best = max(best, v + g[m + 1][b - p]);
                g[m][b] = best;
            }
        }

        int ans = 0;  // buying nothing is always allowed
        for (int m = 0; m < n; ++m) {
            auto [p, v] = pv[m];
            if (p > budget) break;  // sorted, so nothing later is affordable either
            int rest = budget - p;
            for (int b = 0; b <= rest; ++b)
                ans = max(ans, v + g[m + 1][b] + (rest - b) / p);
        }
        return ans;
    }
};

// ===== Approach 2: enumerate every subset of item types, price it, and add repeats of the
// cheapest member. Time O(2^n * n). Test oracle only.
class SolutionBrute {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = (int)items.size();
        vector<int> value(n, 0);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (items[j][0] % items[i][0] == 0) value[i]++;  // includes j == i
        int ans = 0;
        for (int mask = 1; mask < (1 << n); ++mask) {
            int cost = 0, val = 0, minP = INT_MAX;
            for (int i = 0; i < n; ++i) {
                if (!(mask >> i & 1)) continue;
                cost += items[i][1];
                val += value[i];
                minP = min(minP, items[i][1]);
            }
            if (cost > budget) continue;
            ans = max(ans, val + (budget - cost) / minP);
        }
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    // sample 1
    {
        vector<vector<int>> it{{6, 2}, {2, 6}, {3, 4}};
        assert(Solution().maximumSaleItems(it, 9) == 4);
        assert(SolutionBrute().maximumSaleItems(it, 9) == 4);
    }
    // sample 2
    {
        vector<vector<int>> it{{2, 4}, {3, 2}, {4, 1}, {6, 4}, {12, 4}};
        assert(Solution().maximumSaleItems(it, 8) == 10);
        assert(SolutionBrute().maximumSaleItems(it, 8) == 10);
    }
    // single item, affordable: 1 copy plus budget/price - 1 repeats, no free copies possible
    {
        vector<vector<int>> it{{5, 3}};
        assert(Solution().maximumSaleItems(it, 10) == 3);  // 3 copies for 9
        assert(SolutionBrute().maximumSaleItems(it, 10) == 3);
    }
    // nothing affordable: budget below every price, answer 0
    {
        vector<vector<int>> it{{2, 100}, {4, 200}};
        assert(Solution().maximumSaleItems(it, 99) == 0);
        assert(SolutionBrute().maximumSaleItems(it, 99) == 0);
    }
    // duplicate factors: an identical second item still counts as a free copy for the first
    {
        vector<vector<int>> it{{2, 1}, {2, 1}};
        // activate both: 2 purchased + 1 free each = 4, cost 2, leftover 0
        assert(Solution().maximumSaleItems(it, 2) == 4);
        assert(SolutionBrute().maximumSaleItems(it, 2) == 4);
        // budget 1: activate one, get the other free = 2
        assert(Solution().maximumSaleItems(it, 1) == 2);
    }
    // the greedy "spend everything on the cheapest item" answer is wrong: item 1 at price 1 gives
    // 5 copies for budget 5, but activating item 0 first (factor 1 divides everything) is worth 4
    {
        vector<vector<int>> it{{1, 3}, {7, 1}, {5, 9}, {11, 9}};
        assert(Solution().maximumSaleItems(it, 5) == SolutionBrute().maximumSaleItems(it, 5));
        assert(Solution().maximumSaleItems(it, 5) == 6);  // buy item 0 (3) -> 4, then 2 repeats
    }
    // randomized cross-check against exhaustive subset enumeration
    {
        mt19937 rng(97);
        for (int t = 0; t < 400; ++t) {
            int n = 1 + (int)(rng() % 9);
            vector<vector<int>> it(n, vector<int>(2));
            for (auto& e : it) {
                e[0] = 1 + (int)(rng() % 12);
                e[1] = 1 + (int)(rng() % 10);
            }
            int budget = 1 + (int)(rng() % 25);
            assert(Solution().maximumSaleItems(it, budget) ==
                   SolutionBrute().maximumSaleItems(it, budget));
        }
    }
    // stress at the stated limits: n = 1000, factors and prices up to 1500, budget 1500
    {
        int n = 1000;
        vector<vector<int>> it(n, vector<int>(2));
        mt19937 rng(13);
        for (auto& e : it) {
            e[0] = 1 + (int)(rng() % 1500);
            e[1] = 1 + (int)(rng() % 1500);
        }
        int got = Solution().maximumSaleItems(it, 1500);
        assert(got > 0);
    }
    // worst case for the count: 1000 items all with factor 1 and price 1, budget 1500.
    // Activating all 1000 costs 1000 and yields 1000 * 1000 = 1e6 copies, then 500 repeats.
    {
        vector<vector<int>> it(1000, vector<int>{1, 1});
        assert(Solution().maximumSaleItems(it, 1500) == 1000 * 1000 + 500);
    }
    puts("maximum-number-of-items-from-sale-i: ok");
}
#endif
