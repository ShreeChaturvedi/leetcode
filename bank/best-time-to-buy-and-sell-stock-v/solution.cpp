// best-time-to-buy-and-sell-stock-v | LC 3573 | Medium | https://leetcode.com/problems/best-time-to-buy-and-sell-stock-v/
// Approaches: 1) exponential search over disjoint day pairs  2) three-state DP over transactions,
//             previous-day arrays, O(nk) time O(k) space  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: three-state DP, k transactions. Time O(n*k), Space O(k). PRIMARY.
//
// What V adds over I/II/IV: a transaction may be run backwards. Short selling means sell on day i,
// buy back on day j > i, for prices[i] - prices[j]. So the position you can be holding is no longer
// just "long or nothing" but one of three, and a transaction is worth |prices[j] - prices[i]|
// rather than prices[j] - prices[i]. The second addition is the no-same-day rule: a transaction
// that closes on day i blocks any new transaction from opening on day i.
//
//   free[j]  = best profit with at most j completed transactions, holding nothing
//   lng[j]   = best running balance with a bought share open, j-th transaction counted
//   shrt[j]  = best running balance with a short open, j-th transaction counted
//
// Every transition reads the PREVIOUS day's arrays and writes the current day's. That copy is what
// enforces the no-same-day rule, and it is the one place this differs mechanically from LC 188,
// where updating in place is harmless because a same-day buy and sell nets zero. Here it is not
// harmless: opening a short on the very day a long is sold is exactly the extra dollar that turns
// sample 1 from 14 into 15. See SolutionWrongInPlace.
//
// long long is required, not defensive: k <= n/2 <= 500 transactions at up to 1e9 - 1 each is on
// the order of 5e11, well past int.
class Solution {
public:
    long long maximumProfit(vector<int>& prices, int k) {
        const int n = prices.size();
        k = min<int>(k, n / 2);
        if (k <= 0) return 0;
        const long long NEG = LLONG_MIN / 4;          // /4 so NEG +- a price cannot underflow

        vector<long long> free(k + 1, 0), lng(k + 1, NEG), shrt(k + 1, NEG);
        vector<long long> nfree(k + 1), nlng(k + 1), nshrt(k + 1);
        for (int i = 0; i < n; ++i) {
            long long p = prices[i];
            nfree[0] = 0;
            nlng[0] = NEG;
            nshrt[0] = NEG;
            for (int j = 1; j <= k; ++j) {
                nfree[j] = max({free[j], lng[j] + p, shrt[j] - p});   // close today
                nlng[j] = max(lng[j], free[j - 1] - p);               // buy today
                nshrt[j] = max(shrt[j], free[j - 1] + p);             // sell short today
            }
            swap(free, nfree);
            swap(lng, nlng);
            swap(shrt, nshrt);
        }
        return free[k];
    }
};

// ===== Approach 1: brute force over disjoint pairs. Time O(2^n)-ish, Space O(n). Kept because it
// is where the "a transaction is worth |prices[j] - prices[i]|" reading comes from: picking the
// direction is free, so the problem is choosing at most k disjoint index pairs maximising the sum
// of absolute differences, with the next pair starting strictly after the previous one closes.
// Only usable for n around 12; it is the cross-check the DP is tested against.
class SolutionBrute {
public:
    long long maximumProfit(vector<int>& prices, int k) {
        return best(prices, 0, k);
    }

private:
    long long best(const vector<int>& p, int start, int k) {
        if (k == 0) return 0;
        long long r = 0;                              // taking no further transaction
        for (int i = start; i < (int)p.size(); ++i)
            for (int j = i + 1; j < (int)p.size(); ++j)
                r = max(r, llabs((long long)p[j] - p[i]) + best(p, j + 1, k - 1));
        return r;
    }
};

#ifndef LEETCODE_SUBMIT
// ===== WRONG on purpose: the same DP updating the arrays in place, so free[j-1] read while opening
// may already contain a transaction closed today. Official sample 1 separates it on its own
// (prices = [1,7,9,8,2], k = 2 gives 15 instead of 14, by shorting on day 2 at 9 the same day the
// long is sold there), so there is no need to construct anything extra. Kept because in-place is
// the correct and idiomatic shape for LC 188, and this is where that habit stops working.
class SolutionWrongInPlace {
public:
    long long maximumProfit(vector<int>& prices, int k) {
        const int n = prices.size();
        k = min<int>(k, n / 2);
        if (k <= 0) return 0;
        const long long NEG = LLONG_MIN / 4;
        vector<long long> free(k + 1, 0), lng(k + 1, NEG), shrt(k + 1, NEG);
        for (int i = 0; i < n; ++i) {
            long long p = prices[i];
            for (int j = 1; j <= k; ++j) {
                lng[j] = max(lng[j], free[j - 1] - p);
                shrt[j] = max(shrt[j], free[j - 1] + p);
                free[j] = max({free[j], lng[j] + p, shrt[j] - p});
            }
        }
        return free[k];
    }
};

int main() {
    {   // sample 1: long 1 -> 9, then short 8 -> 2
        vector<int> p{1, 7, 9, 8, 2};
        assert(Solution().maximumProfit(p, 2) == 14);
        assert(SolutionBrute().maximumProfit(p, 2) == 14);
        // and the in-place variant is already wrong here, no extra input needed
        assert(SolutionWrongInPlace().maximumProfit(p, 2) == 15);
    }
    {   // sample 2
        vector<int> p{12, 16, 19, 19, 8, 1, 19, 13, 9};
        assert(Solution().maximumProfit(p, 3) == 36);
        assert(SolutionBrute().maximumProfit(p, 3) == 36);
    }
    {   // n at its lower bound, k = 1: one pair, either direction
        vector<int> up{1, 5};
        assert(Solution().maximumProfit(up, 1) == 4);
        vector<int> down{5, 1};
        assert(Solution().maximumProfit(down, 1) == 4);   // shorting makes the fall profitable
        vector<int> flat{7, 7};
        assert(Solution().maximumProfit(flat, 1) == 0);
    }
    {   // strictly decreasing prices: worthless in LC 122, maximal here
        vector<int> p{10, 9, 8, 7, 6, 5};
        assert(Solution().maximumProfit(p, 3) == 5);      // 10->9, 8->7, 6->5
        assert(Solution().maximumProfit(p, 1) == 5);      // one long short from 10 down to 5
        assert(SolutionBrute().maximumProfit(p, 3) == 5);
    }
    {   // all prices equal: no direction pays, answer is 0 and never negative
        vector<int> p(20, 4);
        assert(Solution().maximumProfit(p, 10) == 0);
    }
    {   // k smaller than the number of profitable swings, so the choice matters
        vector<int> p{1, 100, 1, 3, 1};
        assert(Solution().maximumProfit(p, 1) == 99);
        assert(Solution().maximumProfit(p, 2) == 99 + 2);
        assert(SolutionBrute().maximumProfit(p, 2) == 101);
    }
    {   // the no-same-day rule with a single pivot: [1,9,1] can only use the 9 once
        vector<int> p{1, 9, 1};
        assert(Solution().maximumProfit(p, 1) == 8);
        assert(SolutionBrute().maximumProfit(p, 1) == 8);
    }
    {   // overflow range: 500 transactions of nearly 1e9 each, far past int
        vector<int> p;
        for (int t = 0; t < 500; ++t) { p.push_back(1); p.push_back(1000000000); }
        long long want = 500LL * (1000000000LL - 1);
        assert(Solution().maximumProfit(p, 500) == want);
        assert(want > INT_MAX);
    }
    {   // stress at the stated limits: n = 1000, k = 500. O(n*k) finishes instantly; anything
        // exponential or O(n^2 k) does not.
        mt19937 rng(3573);
        vector<int> p(1000);
        for (int& x : p) x = 1 + int(rng() % 1000000000);
        long long got = Solution().maximumProfit(p, 500);
        assert(got > 0);
        // more transactions can never hurt, and the cap at n/2 is real
        assert(Solution().maximumProfit(p, 500) >= Solution().maximumProfit(p, 1));
    }
    {   // randomized cross-check of the DP against the exhaustive search
        mt19937 rng(11);
        for (int t = 0; t < 300; ++t) {
            int n = 2 + int(rng() % 7);
            vector<int> p(n);
            for (int& x : p) x = 1 + int(rng() % 20);
            int k = 1 + int(rng() % (n / 2));         // n >= 2, and k <= n/2 is a stated constraint
            assert(Solution().maximumProfit(p, k) == SolutionBrute().maximumProfit(p, k));
        }
    }
    puts("best-time-to-buy-and-sell-stock-v: ok");
}
#endif
