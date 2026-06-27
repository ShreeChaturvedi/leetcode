// sell-diminishing-valued-colored-balls | LC 1648 | Medium | https://leetcode.com/problems/sell-diminishing-valued-colored-balls/
// Approaches: 1) sort desc, sell whole value-tiers in bulk via arithmetic series  <- primary
//             2) binary search the cutoff value k, then close the sum  3) one-ball-at-a-time heap (tests only)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sort descending, drain one value-tier at a time. Time O(n log n), Space O(n). PRIMARY.
// Selling greedily always takes the currently largest pile, so after sorting descending the piles stay in
// that order: at step i the first i+1 piles have all been levelled down to inventory[i], and dropping them
// together from inventory[i] to inventory[i+1] is the next block of sales. That block holds
//   cnt = (i+1) * (inventory[i] - inventory[i+1])
// balls worth (i+1) * (inventory[i] + inventory[i+1] + 1) * (inventory[i] - inventory[i+1]) / 2 in total.
// If cnt fits in the remaining orders, take the whole block; otherwise the last tier is partial: `full`
// complete rows of width w = i+1 plus `rem % w` single balls at the next value down.
//
// MODULUS: do not reduce anything until the very end. Two separate reasons.
//  (a) cnt is a BALL COUNT, compared against `orders`. Reducing it mod 1e9+7 destroys that comparison:
//      a tier of 2e9 balls becomes 999999986, which looks affordable when only 1e9 orders remain, so the
//      greedy sells a block it cannot afford. See SolutionWRONG - both samples miss it because their
//      tiers are tiny.
//  (b) the running value never needs reducing early anyway: at most `orders` <= 1e9 balls are ever sold
//      and each is worth at most 1e9, so the exact answer is at most 1e18 and fits in a long long. Every
//      intermediate above is bounded the same way (the take-all branch only runs when cnt <= orders),
//      so a single `% MOD` on the way out is both correct and sufficient.
class Solution {
public:
    int maxProfit(vector<int>& inventory, int orders) {
        const long long MOD = 1000000007LL;
        vector<int> a(inventory);
        sort(a.begin(), a.end(), greater<int>());
        int n = (int)a.size();
        long long rem = orders, total = 0;
        for (int i = 0; i < n && rem > 0; ++i) {
            long long cur = a[i];
            long long next = (i + 1 < n) ? a[i + 1] : 0;
            long long w = i + 1;                            // piles currently sitting at value cur
            long long cnt = w * (cur - next);               // exact ball count, never reduced mod
            if (cnt <= rem) {
                total += w * ((cur + next + 1) * (cur - next) / 2);
                rem -= cnt;
            } else {
                long long full = rem / w, extra = rem % w;  // full rows, then `extra` odd balls
                long long lo = cur - full;                  // value each pile sits at after the full rows
                total += w * ((cur + lo + 1) * (cur - lo) / 2);
                total += extra * lo;
                rem = 0;
            }
        }
        return (int)(total % MOD);
    }
};

// ===== Approach 2: binary search the cutoff value. Time O(n log(max inventory)), Space O(1) extra.
// The hint's framing: there is a value k such that every ball worth more than k is sold and some of the
// balls worth exactly k are sold. f(k) = sum(max(0, a[i] - k)) counts the balls worth more than k and is
// non-increasing in k, so binary search the smallest k with f(k) <= orders. No sort needed, and it does
// not care about ties in the input. Same modulus discipline: f() is a count, keep it exact.
class SolutionBinarySearch {
public:
    int maxProfit(vector<int>& inventory, int orders) {
        const long long MOD = 1000000007LL;
        long long lo = 0, hi = *max_element(inventory.begin(), inventory.end());
        while (lo < hi) {                                   // smallest k with above(k) <= orders
            long long mid = lo + (hi - lo) / 2;
            if (above(inventory, mid) <= (long long)orders) hi = mid;
            else lo = mid + 1;
        }
        long long k = lo, total = 0, sold = 0;
        for (int v : inventory)
            if (v > k) {                                    // whole run v, v-1, ..., k+1
                total += (v + k + 1) * (v - k) / 2;
                sold += v - k;
            }
        total += ((long long)orders - sold) * k;            // the leftovers, all worth exactly k
        return (int)(total % MOD);
    }

private:
    static long long above(const vector<int>& a, long long k) {
        long long c = 0;
        for (int v : a) if (v > k) c += v - k;              // <= 1e5 * 1e9, no overflow, no modulus
        return c;
    }
};

// ===== WRONG on purpose: reduces the tier's ball count mod 1e9+7 before comparing it to `orders`.
// Identical to Approach 1 except for the `% MOD` on cnt. Every value in both official samples is a
// single digit, so cnt never reaches 1e9+7 there and the bug is invisible. inventory = [1e9, 1e9] with
// orders = 1e9 exposes it: the second tier holds 2e9 balls, which reduces to 999999986, so this sells
// the entire tier as if it were affordable and returns 42 instead of 250000035.
class SolutionWRONG {
public:
    int maxProfit(vector<int>& inventory, int orders) {
        const long long MOD = 1000000007LL;
        vector<int> a(inventory);
        sort(a.begin(), a.end(), greater<int>());
        int n = (int)a.size();
        long long rem = orders, total = 0;
        for (int i = 0; i < n && rem > 0; ++i) {
            long long cur = a[i], next = (i + 1 < n) ? a[i + 1] : 0, w = i + 1;
            long long cnt = w * (cur - next) % MOD;         // <- the modulus does not belong on a count
            if (cnt <= rem) {
                total = (total + w * (((cur + next + 1) * (cur - next) / 2) % MOD)) % MOD;
                rem -= cnt;
            } else {
                long long full = rem / w, extra = rem % w, lo = cur - full;
                total = (total + w * (((cur + lo + 1) * (cur - lo) / 2) % MOD) + extra % MOD * lo) % MOD;
                rem = 0;
            }
        }
        return (int)(total % MOD);
    }
};

#ifndef LEETCODE_SUBMIT
// Reference: literally sell one ball at a time off a max-heap. Only usable when orders is small, but it
// encodes the problem statement with no maths at all.
static long long sellOneByOne(vector<int> inventory, int orders) {
    priority_queue<int> pq(inventory.begin(), inventory.end());
    long long total = 0;
    while (orders-- > 0) {
        int v = pq.top();
        pq.pop();
        total += v;
        if (v > 1) pq.push(v - 1);
    }
    return total % 1000000007LL;
}

static void checkAll(vector<int> inv, int orders, int want) {
    assert(Solution().maxProfit(inv, orders) == want);
    assert(SolutionBinarySearch().maxProfit(inv, orders) == want);
}

int main() {
    checkAll({2, 5}, 4, 14);                    // sample 1: 2 + 5 + 4 + 3
    checkAll({3, 5}, 6, 19);                    // sample 2: 3 + 2 + 5 + 4 + 3 + 2
    checkAll({1}, 1, 1);                        // n = 1, one ball, the smallest legal input
    checkAll({1000000000}, 1000000000, 21);     // one pile drained completely: 1e9 * (1e9+1) / 2 mod p
    checkAll({2, 8, 4, 10, 6}, 20, 110);
    checkAll({5, 5, 5, 5}, 1, 5);               // all piles equal, one order
    checkAll({5, 5, 5, 5}, 20, 60);             // all piles equal, all balls sold: 4 * (5+4+3+2+1)
    checkAll({2, 5}, 7, 18);                    // orders == sum(inventory): (2+1) + (5+4+3+2+1)

    // The case that separates the too-early modulus. Tier 2 holds 2e9 balls, which is > MOD.
    checkAll({1000000000, 1000000000}, 1000000000, 250000035);
    checkAll({497978859, 167261111, 483575207, 591815159}, 836556809, 373219333);

    // SolutionWRONG really does pass both official samples, and really does miss the case above.
    { vector<int> a{2, 5};                     assert(SolutionWRONG().maxProfit(a, 4) == 14); }
    { vector<int> a{3, 5};                     assert(SolutionWRONG().maxProfit(a, 6) == 19); }
    { vector<int> a{2, 8, 4, 10, 6};           assert(SolutionWRONG().maxProfit(a, 20) == 110); }
    { vector<int> a{1000000000, 1000000000};   assert(SolutionWRONG().maxProfit(a, 1000000000) == 42); }

    // Randomised cross-check against the one-ball-at-a-time reference, heavy on ties and on
    // orders == sum(inventory).
    {
        mt19937 rng(1648);
        for (int t = 0; t < 400; ++t) {
            int n = 1 + (int)(rng() % 8);
            vector<int> inv(n);
            int sum = 0;
            for (int& v : inv) { v = 1 + (int)(rng() % 12); sum += v; }
            int orders = 1 + (int)(rng() % sum);
            long long want = sellOneByOne(inv, orders);
            checkAll(inv, orders, (int)want);
            checkAll(inv, sum, (int)sellOneByOne(inv, sum));
        }
    }

    // n and inventory[i] at the stated limits, orders at its cap. Must not overflow and must be fast.
    {
        int n = 100000;
        vector<int> inv(n);
        for (int i = 0; i < n; ++i) inv[i] = 1000000000 - i;
        int orders = 1000000000;
        int a = Solution().maxProfit(inv, orders);
        int b = SolutionBinarySearch().maxProfit(inv, orders);
        assert(a == b);
        vector<int> flat(n, 1000000000);                    // 1e14 balls available, all identical
        assert(Solution().maxProfit(flat, orders) == SolutionBinarySearch().maxProfit(flat, orders));
    }
    puts("sell-diminishing-valued-colored-balls: ok");
}
#endif
