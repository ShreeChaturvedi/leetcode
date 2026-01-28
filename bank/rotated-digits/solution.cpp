// rotated-digits | LC 788 | Medium | https://leetcode.com/problems/rotated-digits/
// Approaches: 1) classify every x in [1, n] by scanning its digits. O(n log n) <- primary
//             2) same scan but memoised: x is good iff (x/10 chain) has no 3/4/7 and some 2/5/6/9,
//                which is a 3-state DP over x built once. O(n)
//             3) digit DP, O(digits * states), the version that survives n = 10^18
//
// "Good" is two independent conditions on the digit multiset, not one:
//   - no digit may be 3, 4 or 7, or the rotation is not a number at all;
//   - at least one digit must be 2, 5, 6 or 9, or the rotation equals x and "different from x"
//     fails.
// Reading the statement as "the rotation is valid" alone counts 1, 8, 10, 101 as good and
// overshoots. n = 10^4 makes approach 1 about 4*10^4 digit tests, so it is the intended answer;
// the other two are here because the same problem with a big n is a standard follow-up.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: per-number digit scan. Time O(n log n), Space O(1). PRIMARY.
class Solution {
    static bool good(int x) {
        bool differs = false;
        while (x > 0) {
            int d = x % 10;
            x /= 10;
            if (d == 3 || d == 4 || d == 7) return false;   // rotation is not a digit
            if (d == 2 || d == 5 || d == 6 || d == 9) differs = true;
        }
        return differs;                                     // 0/1/8 only means x rotates to itself
    }
public:
    int rotatedDigits(int n) {
        int cnt = 0;
        for (int x = 1; x <= n; ++x) cnt += good(x);
        return cnt;
    }
};

// ===== Approach 2: table DP over [0, n]. Time O(n), Space O(n).
// state[x]: 0 = invalid (contains 3/4/7), 1 = valid but self-rotating, 2 = good. x inherits its
// prefix's state from x/10 and combines it with the last digit, so each x costs O(1).
class SolutionTable {
public:
    int rotatedDigits(int n) {
        vector<char> st(n + 1, 1);                          // 0 has no 3/4/7 and no 2/5/6/9
        int cnt = 0;
        for (int x = 1; x <= n; ++x) {
            char pre = st[x / 10], self;                    // x/10 == 0 for one-digit x, state 1
            int d = x % 10;
            if (d == 3 || d == 4 || d == 7) self = 0;
            else if (d == 2 || d == 5 || d == 6 || d == 9) self = 2;
            else self = 1;
            st[x] = (pre == 0 || self == 0) ? 0 : (pre == 2 || self == 2) ? 2 : 1;
            cnt += st[x] == 2;
        }
        return cnt;
    }
};

// ===== Approach 3: digit DP on the decimal string. Time O(len * 2 * 10), Space O(len).
// State is (position, "have we placed a 2/5/6/9 yet"). Digits 3/4/7 are simply never placed.
// Leading zeros need no special case: a shorter number is the same as a longer one padded with
// leading zeros, and 0 is a self-rotating digit that never flips the flag. Counting over [0, n]
// and never setting the flag for 0 itself means 0 is excluded for free.
class SolutionDigitDP {
    string s;
    long long memo[12][2];
    bool seen[12][2];

    long long go(int pos, int flipped, bool tight) {
        if (pos == (int)s.size()) return flipped;
        if (!tight && seen[pos][flipped]) return memo[pos][flipped];
        int lim = tight ? s[pos] - '0' : 9;
        long long tot = 0;
        for (int d = 0; d <= lim; ++d) {
            if (d == 3 || d == 4 || d == 7) continue;
            int nf = flipped || d == 2 || d == 5 || d == 6 || d == 9;
            tot += go(pos + 1, nf, tight && d == lim);
        }
        if (!tight) { seen[pos][flipped] = true; memo[pos][flipped] = tot; }
        return tot;
    }
public:
    int rotatedDigits(int n) {
        s = to_string(n);
        memset(seen, 0, sizeof seen);
        return (int)go(0, 0, true);
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {  // the three samples
        assert(Solution().rotatedDigits(10) == 4);           // 2, 5, 6, 9
        assert(Solution().rotatedDigits(1) == 0);            // 1 rotates to itself
        assert(Solution().rotatedDigits(2) == 1);
        assert(SolutionTable().rotatedDigits(10) == 4);
        assert(SolutionDigitDP().rotatedDigits(10) == 4);
        assert(SolutionDigitDP().rotatedDigits(1) == 0);
        assert(SolutionDigitDP().rotatedDigits(2) == 1);
    }
    {  // the trap: valid-but-unchanged numbers are not good
        assert(Solution().rotatedDigits(8) == 3);            // 2, 5, 6 only; 1 and 8 excluded
        assert(Solution().rotatedDigits(101) == 40);
        assert(SolutionDigitDP().rotatedDigits(101) == 40);
        // 100..101: 100 and 101 are made of 0/1 only, so neither is good
        assert(Solution().rotatedDigits(101) == Solution().rotatedDigits(99));
    }
    {  // a single invalid digit kills the whole number no matter where it sits
        assert(Solution().rotatedDigits(3) - Solution().rotatedDigits(2) == 0);    // 3 invalid
        assert(Solution().rotatedDigits(26) - Solution().rotatedDigits(25) == 1);  // 26 good
        assert(Solution().rotatedDigits(27) - Solution().rotatedDigits(26) == 0);  // 27 has a 7
        assert(Solution().rotatedDigits(96) - Solution().rotatedDigits(95) == 1);  // 96 good
    }
    {  // all three agree on every n up to the stated limit
        for (int n = 1; n <= 10000; ++n) {
            int a = Solution().rotatedDigits(n);
            assert(SolutionTable().rotatedDigits(n) == a);
            assert(SolutionDigitDP().rotatedDigits(n) == a);
        }
    }
    {  // n at the stated limit, and the digit DP well past it where the loops would time out
        assert(Solution().rotatedDigits(10000) == 2320);
        assert(SolutionDigitDP().rotatedDigits(10000) == 2320);
        assert(SolutionDigitDP().rotatedDigits(1000000000) == 40333924);
    }
    puts("rotated-digits: ok");
}
#endif
