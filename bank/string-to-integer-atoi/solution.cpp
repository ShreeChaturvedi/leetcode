// string-to-integer-atoi | LC 8 | Medium | https://leetcode.com/problems/string-to-integer-atoi/
// Approaches: 1) single scan, clamp before the multiply  <- primary  2) 64-bit accumulator with an
// early bail (shown because the obvious 64-bit version overflows on the 200-digit input)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: one pass, no type wider than int. Time O(n), Space O(1). PRIMARY.
// Four phases, in this order and no other: skip ' ' only (not \t or \n, the statement lists ' '),
// read at most one sign, read digits, stop at the first non-digit. Anything else, including a lone
// sign, "+-", or a leading '.', yields 0 because zero digits were read.
// The clamp is the whole problem: check res > (INT_MAX - d) / 10 BEFORE res = res*10 + d, so the
// overflow never happens rather than being detected after the fact (signed overflow is UB, and a
// 200-digit input blows past 64 bits too). Integer division is exact here: res*10 + d > INT_MAX
// iff res > (INT_MAX - d)/10, since res*10 + d and INT_MAX differ by a multiple of 10 plus d < 10.
// Negatives need no separate bound: 2147483648 trips the guard and returns INT_MIN, which is right.
class Solution {
public:
    int myAtoi(string s) {
        int i = 0, n = s.size();
        while (i < n && s[i] == ' ') ++i;                     // leading spaces only
        int sign = 1;
        if (i < n && (s[i] == '+' || s[i] == '-')) sign = (s[i++] == '-') ? -1 : 1;
        int res = 0;
        while (i < n && s[i] >= '0' && s[i] <= '9') {
            int d = s[i++] - '0';
            if (res > (INT_MAX - d) / 10)                     // clamp BEFORE overflowing
                return sign == 1 ? INT_MAX : INT_MIN;
            res = res * 10 + d;                               // res stays <= INT_MAX, always safe
        }
        return sign * res;                                    // res <= INT_MAX, so -res is fine too
    }
};

// ===== Approach 2: 64-bit accumulator. Time O(n), Space O(1).
// The version people reach for first. It is only correct with the `res > INT_MAX` bail INSIDE the
// loop: without it, s = string(200, '9') overflows long long long before the loop ends, and the
// answer comes out garbage instead of INT_MAX. Once you need a bail anyway, the 32-bit version above
// is strictly simpler.
class SolutionWide {
public:
    int myAtoi(string s) {
        size_t i = 0;
        while (i < s.size() && s[i] == ' ') ++i;
        long long sign = 1;
        if (i < s.size() && (s[i] == '+' || s[i] == '-')) sign = (s[i++] == '-') ? -1 : 1;
        long long res = 0;
        while (i < s.size() && isdigit((unsigned char)s[i])) {
            res = res * 10 + (s[i++] - '0');
            if (res > INT_MAX) return sign == 1 ? INT_MAX : INT_MIN;   // bail, do not keep going
        }
        return (int)(sign * res);
    }
};

#ifndef LEETCODE_SUBMIT
static void check(const string& s, int want) {
    assert(Solution().myAtoi(s) == want);
    assert(SolutionWide().myAtoi(s) == want);
}
int main() {
    check("42", 42);                                   // sample 1
    check("   -042", -42);                             // sample 2: spaces, sign, leading zeros
    check("1337c0d3", 1337);                           // sample 3: stop at the first non-digit
    check("0-1", 0);                                   // sample 4: sign after a digit is not a sign
    check("words and 987", 0);                         // sample 5: no leading digits

    check("", 0);                                      // empty, length 0 is in range
    check("   ", 0);                                   // only spaces
    check("+", 0);                                     // lone plus, no digits read
    check("-", 0);                                     // lone minus
    check("+-12", 0);                                  // two signs: the second is a non-digit
    check("-+12", 0);
    check("  +  413", 0);                              // space after the sign kills it
    check("+1", 1);
    check("-0", 0);                                    // negative zero is zero
    check("3.14159", 3);                               // '.' is a terminator, never a decimal point
    check(".1", 0);
    check("  0000000000012345678", 12345678);          // leading zeros do not overflow anything
    check("-000000000000000000001", -1);               // 21 characters, value -1
    check("0000000000000000000000000000000000000", 0); // 37 zeros

    check("2147483647", INT_MAX);                      // exactly INT_MAX, must NOT clamp early
    check("2147483648", INT_MAX);                      // one past, clamps
    check("-2147483648", INT_MIN);                     // exactly INT_MIN, reachable only via clamp
    check("-2147483647", -2147483647);                 // one inside INT_MIN
    check("-2147483649", INT_MIN);                     // one past INT_MIN
    check("214748364", 214748364);                     // the value the guard divides against
    check("2147483650", INT_MAX);                      // trips the guard on the LAST digit
    check("21474836470", INT_MAX);                     // INT_MAX with a digit appended
    check("91283472332", INT_MAX);                     // overflows mid-accumulation
    check("-91283472332", INT_MIN);
    check("20000000000000000000", INT_MAX);            // past 64-bit territory on the way up
    check(string(200, '9'), INT_MAX);                  // s.length at the stated max, all digits
    check("-" + string(199, '9'), INT_MIN);            // same, negative
    check(string(150, ' ') + "-49", -49);              // maximum leading whitespace
    check("2147483647abc", INT_MAX);                   // clamp value then a terminator
    check("9223372036854775808", INT_MAX);             // LLONG_MAX + 1, kills a naive 64-bit version
    puts("string-to-integer-atoi: ok");
}
#endif
