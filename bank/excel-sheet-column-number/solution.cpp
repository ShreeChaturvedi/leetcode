// excel-sheet-column-number | LC 171 | Easy | https://leetcode.com/problems/excel-sheet-column-number/
// Approaches: 1) Horner, left to right O(len)  <- primary  2) explicit place values, right to left
// Constraints: 1 <= len <= 7, uppercase A-Z only, title in ["A", "FXSHRXW"].
//
// This is base 26 with NO ZERO DIGIT (bijective base 26): the digits are 1..26, not 0..25, so
// 'A' is 1 and there is no way to write 0. That is why AA is 27 and not 26, and why the digit
// value is c - 'A' + 1 rather than c - 'A'. Drop the +1 and you get plain base 26, where "A" is
// 0 and "AA" is 0 as well: two different titles, one number. That is the standard wrong answer.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: Horner from the left. Time O(len), Space O(1). PRIMARY.
// res = res*26 + digit, the same loop as parsing a decimal string. No powers, so nothing to
// overflow: the intermediate value is always a prefix's answer, and the final one is at most
// FXSHRXW = 2147483647 = INT_MAX exactly. int is exactly wide enough, with zero margin. An
// eight-letter title would overflow, and the constraint exists precisely to forbid one.
class Solution {
public:
    int titleToNumber(string columnTitle) {
        int res = 0;
        for (char c : columnTitle) res = res * 26 + (c - 'A' + 1);
        return res;
    }
};

// ===== Approach 2: place values from the right. Time O(len), Space O(1).
// The way most people first write it, and it hides an overflow that Horner does not have: after
// the last (7th) letter is consumed, place is multiplied to 26^7 = 8031810176, which does not
// fit in int even though the ANSWER does. The product is computed and discarded, but signed
// overflow is UB, so `place` must be 64-bit (or the multiply must be skipped on the last step).
class SolutionPlaceValue {
public:
    int titleToNumber(string columnTitle) {
        long long res = 0, place = 1;
        for (int i = (int)columnTitle.size() - 1; i >= 0; --i) {
            res += (long long)(columnTitle[i] - 'A' + 1) * place;
            place *= 26;                     // reaches 26^7 > INT_MAX on the final iteration
        }
        return (int)res;
    }
};

#ifndef LEETCODE_SUBMIT
// Inverse map, used to round-trip every column number in a wide range. Same bijective base 26,
// written out: peel (n-1) % 26 as the digit, then n = (n-1) / 26. The -1 is the whole trick.
static string toTitle(int n) {
    string s;
    while (n > 0) { s += char('A' + (n - 1) % 26); n = (n - 1) / 26; }
    reverse(s.begin(), s.end());
    return s;
}

static void check(const string& title, int want) {
    assert(Solution().titleToNumber(title) == want);
    assert(SolutionPlaceValue().titleToNumber(title) == want);
}

int main() {
    check("A", 1);                     // sample 1, and the lower bound of the stated range
    check("AB", 28);                   // sample 2
    check("ZY", 701);                  // sample 3
    check("Z", 26);                    // last single letter
    check("AA", 27);                   // the rollover: proof there is no zero digit
    check("AZ", 52);
    check("BA", 53);
    check("ZZ", 702);
    check("AAA", 703);                 // second rollover
    check("FXSHRXW", 2147483647);      // stated upper bound, exactly INT_MAX
    check("FXSHRXV", 2147483646);      // one below it, so a saturating bug shows

    // Round-trip: number -> title -> number over a range that crosses every 1-, 2-, and 3-letter
    // boundary. A missing +1 or an off-by-one in the digit value breaks at 26/27 immediately.
    for (int n = 1; n <= 200000; ++n) assert(Solution().titleToNumber(toTitle(n)) == n);

    // The all-Z titles, the largest value for each length, up to the 7-letter limit.
    long long want = 0;
    string z;
    for (int len = 1; len <= 7; ++len) {
        z += 'Z';
        want = want * 26 + 26;
        if (want <= INT_MAX) check(z, (int)want);   // ZZZZZZZ overflows int and is out of range
    }
    assert(z == "ZZZZZZZ" && want > INT_MAX);       // confirms why the range caps at FXSHRXW
    puts("excel-sheet-column-number: ok");
}
#endif
