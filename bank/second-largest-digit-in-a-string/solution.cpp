// second-largest-digit-in-a-string | LC 1796 | Easy | https://leetcode.com/problems/second-largest-digit-in-a-string/
// Approaches: 1) 10-slot seen table, scan down from 9  2) two running maxima  <- primary
//
// "Second largest" means second largest DISTINCT digit. "abc1111" has one distinct digit and the
// answer is -1, so duplicates of the current best must not silently become the runner-up: the
// update has to reject d == best, not just d < best.
//
// The other trap is the sentinel. 0 is a legal answer ("10" -> 0, "a0b9" -> 0), so initialising
// best/second to 0 and returning -1 when second == 0 is wrong on exactly those inputs. Initialise
// to -1, which is also the value the problem wants when no runner-up exists, so no post-check is
// needed at all.
// s is lowercase letters and digits only, so isdigit is enough; there are no signs or unicode.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: two running maxima. Time O(n), Space O(1). PRIMARY.
class Solution {
public:
    int secondHighest(string s) {
        int best = -1, second = -1;
        for (char c : s) {
            if (c < '0' || c > '9') continue;
            int d = c - '0';
            if (d > best) { second = best; best = d; }
            else if (d < best && d > second) second = d;  // d == best is deliberately ignored
        }
        return second;
    }
};

// ===== Approach 1: mark which digits occur, then walk 9 down to 0. Time O(n + 10), Space O(1).
// Kept because "distinct" is structural here rather than a condition you have to remember.
class SolutionSeen {
public:
    int secondHighest(string s) {
        bool seen[10] = {};
        for (char c : s) if (c >= '0' && c <= '9') seen[c - '0'] = true;
        int found = 0;
        for (int d = 9; d >= 0; --d)
            if (seen[d] && ++found == 2) return d;
        return -1;
    }
};

#ifndef LEETCODE_SUBMIT
static int both(const string& s) {
    int a = Solution().secondHighest(s);
    assert(a == SolutionSeen().secondHighest(s));
    return a;
}

int main() {
    assert(both("dfa12321afd") == 2);                    // sample 1, digits {1,2,3}
    assert(both("abc1111") == -1);                       // sample 2, only one distinct digit
    assert(both("") == -1);                              // below the stated 1 <= |s|, checked anyway
    assert(both("abcdef") == -1);                        // letters only, no digits
    assert(both("7") == -1);                             // exactly one digit

    // 0 is a legal answer. A solution that uses 0 as its "not found" sentinel fails all of these.
    assert(both("10") == 0);
    assert(both("a0b9") == 0);
    assert(both("0123456789") == 8);
    assert(both("00009") == 0);
    assert(both("0") == -1);                             // one distinct digit that happens to be 0
    assert(both("000") == -1);

    // Duplicates of the maximum must not count as the runner-up.
    assert(both("99") == -1);
    assert(both("999998") == 8);
    assert(both("989898") == 8);
    assert(both("9899") == 8);                           // the max reappears after the runner-up

    // Descending, ascending, and a max that arrives last.
    assert(both("98765") == 8);
    assert(both("56789") == 8);
    assert(both("12349") == 4);
    assert(both("4321") == 3);

    // n at the stated limit, 500 characters, with the two largest digits buried at the ends.
    {
        string s = "5" + string(498, 'q') + "3";
        assert((int)s.size() == 500);
        assert(both(s) == 3);
    }
    // 500 copies of one digit: still -1.
    assert(both(string(500, '6')) == -1);

    // Random cross-check of the two-maxima logic against the seen-table version.
    {
        mt19937 rng(20260727);
        const string alpha = "0129abz";
        for (int trial = 0; trial < 500; ++trial) {
            int n = (int)(rng() % 12);
            string s;
            for (int i = 0; i < n; ++i) s += alpha[rng() % alpha.size()];
            both(s);
        }
    }
    puts("second-largest-digit-in-a-string: ok");
}
#endif
