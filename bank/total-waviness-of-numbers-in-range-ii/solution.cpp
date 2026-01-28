// total-waviness-of-numbers-in-range-ii | LC 3753 | Hard | https://leetcode.com/problems/total-waviness-of-numbers-in-range-ii/
// Approaches: 1) digit DP on f(x) = total waviness over [0, x], answer f(num2) - f(num1 - 1).
//                O(len * 11 * 11 * 10) <- primary
//             2) count peaks and valleys in every number of the range, O((num2-num1) * len).
//                This is the accepted answer to part I (num2 <= 10^5) and is kept only as the
//                oracle; at num2 <= 10^15 it is 10^15 iterations and never finishes.
//
// Part I and part II are the same statement with one number changed, and that number is the whole
// problem: 10^5 -> 10^15. See bank/total-waviness-of-numbers-in-range-i for the brute force as a
// primary solution.
//
// The DP is a sum, not a count, so each state carries a pair: how many ways the suffix can be
// completed, and the total waviness those completions accumulate. Placing digit d at position pos
// finally settles whether the digit before it was a peak or a valley, because that needs both
// neighbours; if it was, every one of the `count` completions below this state gains exactly 1, so
// the contribution is add * count and not just add.
//
// State is (pos, digit two back, digit one back) with 10 meaning "no such digit", which doubles as
// the leading-zero marker: while p1 == 10 and d == 0 the number has not started and both slots
// stay at 10, so 007 is treated as 7 and gets waviness 0 rather than being read as a 3-digit
// number with a valley. Ties are neither peaks nor valleys, hence the strict comparisons.
//
// Sizes: 10^15 has 16 digits, so a long long return is required both for the argument and for the
// answer. f(10^15) is 7360000000000005, about 7.4*10^15, comfortably inside a signed 64-bit int;
// there is no overflow to guard here. num1 >= 1 so num1 - 1 >= 0 and f(0) = 0 by construction.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: digit DP over [0, x]. Time O(len * 121 * 10), Space O(len * 121). PRIMARY.
class Solution {
    string s;
    // (count of completions, total waviness of those completions) for the non-tight states.
    // Tight states are on a single root-to-leaf spine, at most len of them, so they are not cached.
    pair<long long, long long> memo[18][11][11];
    bool seen[18][11][11];

    pair<long long, long long> go(int pos, int p2, int p1, bool tight) {
        if (pos == (int)s.size()) return {1, 0};
        if (!tight && seen[pos][p2][p1]) return memo[pos][p2][p1];
        int lim = tight ? s[pos] - '0' : 9;
        long long cnt = 0, sum = 0;
        for (int d = 0; d <= lim; ++d) {
            int np2, np1;
            if (p1 == 10 && d == 0) { np2 = 10; np1 = 10; }   // still inside the leading zeros
            else { np2 = p1; np1 = d; }
            long long add = 0;
            if (p2 != 10 && p1 != 10)                          // p1 now has both neighbours
                if ((p1 > p2 && p1 > d) || (p1 < p2 && p1 < d)) add = 1;
            auto [c, sm] = go(pos + 1, np2, np1, tight && d == lim);
            cnt += c;
            sum += sm + add * c;
        }
        if (!tight) { seen[pos][p2][p1] = true; memo[pos][p2][p1] = {cnt, sum}; }
        return {cnt, sum};
    }

    long long upTo(long long x) {                              // total waviness over [0, x]
        if (x <= 0) return 0;
        s = to_string(x);
        memset(seen, 0, sizeof seen);
        return go(0, 10, 10, true).second;
    }
public:
    long long totalWaviness(long long num1, long long num2) {
        return upTo(num2) - upTo(num1 - 1);
    }
};

// ===== Approach 2: count per number. Time O((num2 - num1) * len), Space O(1). Oracle only.
class SolutionBrute {
    static int waviness(long long x) {
        int d[20], n = 0;
        while (x > 0) { d[n++] = (int)(x % 10); x /= 10; }     // least significant first; peak and
        int w = 0;                                             // valley tests are symmetric
        for (int i = 1; i + 1 < n; ++i)
            if ((d[i] > d[i - 1] && d[i] > d[i + 1]) || (d[i] < d[i - 1] && d[i] < d[i + 1])) ++w;
        return w;
    }
public:
    long long totalWaviness(long long num1, long long num2) {
        long long total = 0;
        for (long long x = num1; x <= num2; ++x) total += waviness(x);
        return total;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {  // the three samples
        assert(Solution().totalWaviness(120, 130) == 3);
        assert(Solution().totalWaviness(198, 202) == 3);
        assert(Solution().totalWaviness(4848, 4848) == 2);
        assert(SolutionBrute().totalWaviness(120, 130) == 3);
        assert(SolutionBrute().totalWaviness(198, 202) == 3);
        assert(SolutionBrute().totalWaviness(4848, 4848) == 2);
    }
    {  // fewer than three digits is always 0; equal neighbours are neither peak nor valley
        assert(Solution().totalWaviness(1, 99) == 0);
        assert(Solution().totalWaviness(111, 111) == 0);       // 1 1 1, no strict comparison holds
        assert(Solution().totalWaviness(121, 121) == 1);       // peak
        assert(Solution().totalWaviness(212, 212) == 1);       // valley
        assert(Solution().totalWaviness(100, 100) == 0);       // 1 0 0, the middle 0 ties its right
        assert(Solution().totalWaviness(101, 101) == 1);       // valley
    }
    {  // leading zeros must not be treated as digits: 7 is not 0 0 7 with a valley in the middle
        assert(Solution().totalWaviness(1, 9) == 0);
        assert(Solution().totalWaviness(1, 999) == 525);
        assert(SolutionBrute().totalWaviness(1, 999) == 525);
    }
    {  // every interior digit of an alternating number counts
        assert(Solution().totalWaviness(191919, 191919) == 4);
        assert(Solution().totalWaviness(1919191919191LL, 1919191919191LL) == 11);   // 13 digits
    }
    {  // agreement with the oracle on every prefix range and on random ranges
        for (long long hi = 1; hi <= 3000; ++hi)
            assert(Solution().totalWaviness(1, hi) == SolutionBrute().totalWaviness(1, hi));
        mt19937_64 rng(3753);
        for (int t = 0; t < 300; ++t) {
            long long a = (long long)(rng() % 200000) + 1, b = a + (long long)(rng() % 3000);
            assert(Solution().totalWaviness(a, b) == SolutionBrute().totalWaviness(a, b));
        }
    }
    {  // random ranges deep in the 10^15 zone, checked against the oracle over a short window
        mt19937_64 rng(1);
        for (int t = 0; t < 200; ++t) {
            long long a = (long long)(rng() % 1000000000000000LL) + 1;
            long long b = min(1000000000000000LL, a + (long long)(rng() % 2000));
            assert(Solution().totalWaviness(a, b) == SolutionBrute().totalWaviness(a, b));
        }
    }
    {  // the stated upper bound: 10^15 numbers, so the oracle is out and only the DP can answer
        assert(Solution().totalWaviness(1, 1000000000000000LL) == 7360000000000005LL);
        assert(Solution().totalWaviness(1000000000000000LL, 1000000000000000LL) == 0);  // 1 then 0s
        assert(Solution().totalWaviness(999999999999999LL, 1000000000000000LL) == 0);   // all 9s
        assert(Solution().totalWaviness(123456789012345LL, 987654321098765LL)
               == 6427413508327989LL);
    }
    {  // num1 == num2 == 1, the smallest legal input
        assert(Solution().totalWaviness(1, 1) == 0);
    }
    puts("total-waviness-of-numbers-in-range-ii: ok");
}
#endif
