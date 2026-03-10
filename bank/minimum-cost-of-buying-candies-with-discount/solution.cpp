// minimum-cost-of-buying-candies-with-discount | LC 2144 | Easy | https://leetcode.com/problems/minimum-cost-of-buying-candies-with-discount/
// Approaches: 1) sort descending, drop every 3rd O(n log n) <- primary  2) counting sort O(n + maxCost)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sort descending, skip every third candy. Time O(n log n), Space O(1) extra. PRIMARY.
// The free candy must be <= the min of the two bought, so in any group of three the free one is the
// cheapest of the three. To maximise what you give away, the two most expensive remaining candies
// should always be the pair you buy, and then the third-most-expensive is free (it is <= both, so
// the rule allows it). Sorted descending that is exactly indices 2, 5, 8, ...: i % 3 == 2.
// The tail matters: with 1 or 2 candies left over there is no third candy, so nothing is free and
// both are paid for. Indexing by i % 3 == 2 handles that with no special case.
// Why greedy is safe: the free slots are the same count either way (floor(n/3)), and this assignment
// gives away the largest values that are ever giveable, so no other assignment can pay less.
// Sum bound: 100 candies * cost 100 = 10000, nowhere near int overflow.
class Solution {
public:
    int minimumCost(vector<int>& cost) {
        sort(cost.begin(), cost.end(), greater<int>());
        int total = 0;
        for (int i = 0; i < (int)cost.size(); ++i)
            if (i % 3 != 2) total += cost[i];      // every third candy in descending order is free
        return total;
    }
};

// ===== Approach 2: counting sort. Time O(n + maxCost), Space O(maxCost). Kept because cost[i] <= 100
// makes the comparison sort pointless: walk the value range downwards and apply the same i % 3 rule
// to the position in the descending sequence. Same greedy, linear.
class SolutionCounting {
public:
    int minimumCost(vector<int>& cost) {
        array<int, 101> cnt{};                     // 1 <= cost[i] <= 100
        for (int c : cost) ++cnt[c];
        int total = 0, pos = 0;
        for (int v = 100; v >= 1; --v)
            for (int k = 0; k < cnt[v]; ++k, ++pos)
                if (pos % 3 != 2) total += v;
        return total;
    }
};

#ifndef LEETCODE_SUBMIT
// Reference: replay the shop rule literally over every choice. State is the bitmask of candies not
// yet acquired. Buy any two of them, then optionally take one more for free whose cost is <= the
// min of that pair. Exponential, so only used on n <= 8, but it encodes the statement rather than
// the greedy, which is the point of cross-checking.
static int bruteRec(int mask, const vector<int>& c, vector<int>& memo) {
    if (memo[mask] >= 0) return memo[mask];
    int n = c.size(), left = __builtin_popcount(mask);
    if (left <= 2) {                                // no third candy exists, so pay for what is left
        int s = 0;
        for (int i = 0; i < n; ++i) if (mask >> i & 1) s += c[i];
        return memo[mask] = s;
    }
    int best = INT_MAX;
    for (int i = 0; i < n; ++i) {
        if (!(mask >> i & 1)) continue;
        for (int j = i + 1; j < n; ++j) {
            if (!(mask >> j & 1)) continue;
            int paid = c[i] + c[j], rest = mask ^ (1 << i) ^ (1 << j);
            best = min(best, paid + bruteRec(rest, c, memo));       // decline the free candy
            for (int k = 0; k < n; ++k)                             // or take an eligible one
                if ((rest >> k & 1) && c[k] <= min(c[i], c[j]))
                    best = min(best, paid + bruteRec(rest ^ (1 << k), c, memo));
        }
    }
    return memo[mask] = best;
}
static int bestByBrute(const vector<int>& c) {
    vector<int> memo(1 << c.size(), -1);
    return bruteRec((1 << c.size()) - 1, c, memo);
}
static void check(vector<int> cost, int want) {
    vector<int> a = cost, b = cost;                 // both solutions may reorder in place
    assert(Solution().minimumCost(a) == want);
    assert(SolutionCounting().minimumCost(b) == want);
}
int main() {
    check({1, 2, 3}, 5);                            // sample 1
    check({6, 5, 7, 9, 2, 2}, 23);                  // sample 2
    check({5, 5}, 10);                              // sample 3: fewer than 3, nothing is free
    check({7}, 7);                                  // n == 1, the stated minimum length
    check({1, 1, 1}, 2);                            // all equal: ties still give one away
    check({100, 100, 100, 100}, 300);               // n % 3 == 1: the leftover candy is paid for
    check({1, 2, 3, 4, 5}, 12);                     // n % 3 == 2: 5+4 paid, 3 free, 2+1 paid
    check({1, 1, 1, 1, 1, 1, 1}, 5);                // 7 candies -> 2 free
    {                                               // input already ascending: sorting must not be
        vector<int> a(9);                           // skipped. 9..8 paid, 7 free, 6..5 paid, 4 free,
        iota(a.begin(), a.end(), 1);                // 3..2 paid, 1 free  => 45 - 7 - 4 - 1 = 33
        check(a, 33);
    }
    for (int n = 1; n <= 8; ++n) {                  // cross-check the greedy against the brute force
        mt19937 rng(1234 + n);
        for (int t = 0; t < 200; ++t) {
            vector<int> a(n);
            for (int& x : a) x = (int)(rng() % 100) + 1;
            vector<int> b = a;
            assert(Solution().minimumCost(b) == bestByBrute(a));
        }
    }
    {                                               // stated limits: 100 candies at cost 100
        vector<int> a(100, 100);
        check(a, 100 * (100 - 100 / 3));            // 33 free  => 67 * 100 = 6700
    }
    puts("minimum-cost-of-buying-candies-with-discount: ok");
}
#endif
