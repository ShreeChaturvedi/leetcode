// total-waviness-of-numbers-in-range-i | LC 3751 | Medium | https://leetcode.com/problems/total-waviness-of-numbers-in-range-i/
// Approaches: 1) count peaks and valleys in every number in the range. O((num2-num1) * digits) <- primary
//             2) digit DP on f(x) = total waviness over [1..x], answer f(num2) - f(num1-1).
//                O(digits * 100 * 10) regardless of range size, which is what version II needs.
// A digit is a peak if it is strictly greater than both neighbours, a valley if strictly less than
// both, and the first and last digits count as neither, so numbers under 3 digits contribute 0.
// num2 <= 10^5 means at most 10^5 numbers of at most 6 digits, so the direct count is ~600k digit
// comparisons and is the intended solution (the official hint is literally "use bruteforce").
// The digit DP is here because the same statement with num2 <= 10^18 is the natural follow-up and
// the brute force dies instantly on it.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: count peaks and valleys per number. Time O(range * digits), Space O(1). PRIMARY.
class Solution {
    static int waviness(int x) {
        int d[8], n = 0;
        while (x > 0) { d[n++] = x % 10; x /= 10; }  // d is least significant first, direction does
        int w = 0;                                    // not matter for peak/valley detection
        for (int i = 1; i + 1 < n; ++i) {
            if ((d[i] > d[i - 1] && d[i] > d[i + 1]) || (d[i] < d[i - 1] && d[i] < d[i + 1])) ++w;
        }
        return w;
    }
public:
    int totalWaviness(int num1, int num2) {
        int total = 0;
        for (int x = num1; x <= num2; ++x) total += waviness(x);
        return total;
    }
};

// ===== Approach 2: digit DP. Time O(len * 11 * 11 * 10), Space O(len * 11 * 11).
// State is (position, digit two back, digit one back), where 10 marks "no such digit yet" and so
// also encodes "still in leading zeros". Each state carries both how many completions it has and
// the total waviness those completions accumulate; placing digit d resolves whether the previous
// digit was a peak or a valley, which adds 1 to every one of the count completions below it.
class SolutionDigitDP {
    string s;
    // memo[pos][p2][p1] for the non-tight states; tight states are visited at most len times each
    vector<array<array<pair<long long, long long>, 11>, 11>> memo;
    vector<array<array<bool, 11>, 11>> seen;

    pair<long long, long long> go(int pos, int p2, int p1, bool tight) {
        if (pos == (int)s.size()) return {1, 0};
        if (!tight && seen[pos][p2][p1]) return memo[pos][p2][p1];
        int lim = tight ? s[pos] - '0' : 9;
        long long cnt = 0, sum = 0;
        for (int d = 0; d <= lim; ++d) {
            bool started = p1 != 10;
            int np2, np1;
            if (!started && d == 0) {          // still in the leading zeros
                np2 = 10; np1 = 10;
            } else {
                np2 = p1; np1 = d;             // p1 == 10 on the very first real digit, as wanted
            }
            long long add = 0;
            if (p2 != 10 && p1 != 10) {        // p1 has real neighbours on both sides now
                if ((p1 > p2 && p1 > d) || (p1 < p2 && p1 < d)) add = 1;
            }
            auto [c, sm] = go(pos + 1, np2, np1, tight && d == lim);
            cnt += c;
            sum += sm + add * c;
        }
        if (!tight) { seen[pos][p2][p1] = true; memo[pos][p2][p1] = {cnt, sum}; }
        return {cnt, sum};
    }

    long long upTo(long long x) {  // total waviness over [0..x]
        if (x <= 0) return 0;
        s = to_string(x);
        memo.assign(s.size(), {});
        seen.assign(s.size(), {});
        return go(0, 10, 10, true).second;
    }
public:
    int totalWaviness(int num1, int num2) {
        return (int)(upTo(num2) - upTo(num1 - 1));
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {  // samples
        assert(Solution().totalWaviness(120, 130) == 3);
        assert(Solution().totalWaviness(198, 202) == 3);
        assert(Solution().totalWaviness(4848, 4848) == 2);
        assert(SolutionDigitDP().totalWaviness(120, 130) == 3);
        assert(SolutionDigitDP().totalWaviness(198, 202) == 3);
        assert(SolutionDigitDP().totalWaviness(4848, 4848) == 2);
    }
    {  // fewer than three digits is always 0, and equal digits are neither peak nor valley
        assert(Solution().totalWaviness(1, 99) == 0);
        assert(Solution().totalWaviness(111, 111) == 0);   // 1 1 1: no strict comparison holds
        assert(Solution().totalWaviness(121, 121) == 1);   // peak
        assert(Solution().totalWaviness(212, 212) == 1);   // valley
        assert(Solution().totalWaviness(100, 100) == 0);   // 1 0 0: the middle 0 ties its right
        assert(Solution().totalWaviness(101, 101) == 1);   // valley
    }
    {  // a 6-digit number where every interior digit alternates: 4 of them are peaks or valleys
        assert(Solution().totalWaviness(191919, 191919) == 4);
        assert(SolutionDigitDP().totalWaviness(191919, 191919) == 4);
    }
    {  // single-point ranges at the stated bounds
        assert(Solution().totalWaviness(1, 1) == 0);
        assert(Solution().totalWaviness(100000, 100000) == 0);  // 1 0 0 0 0 0: all ties
        assert(SolutionDigitDP().totalWaviness(100000, 100000) == 0);
    }
    {  // the two approaches must agree on every prefix range and on random ranges
        for (int hi = 1; hi <= 2000; ++hi)
            assert(Solution().totalWaviness(1, hi) == SolutionDigitDP().totalWaviness(1, hi));
        mt19937 rng(3751);
        for (int t = 0; t < 200; ++t) {
            int a = (int)(rng() % 100000) + 1, b = (int)(rng() % 100000) + 1;
            if (a > b) swap(a, b);
            assert(Solution().totalWaviness(a, b) == SolutionDigitDP().totalWaviness(a, b));
        }
    }
    {  // the full stated range, both ways
        int direct = Solution().totalWaviness(1, 100000);
        assert(direct == SolutionDigitDP().totalWaviness(1, 100000));
        assert(direct > 0);
    }
    puts("total-waviness-of-numbers-in-range-i: ok");
}
#endif
