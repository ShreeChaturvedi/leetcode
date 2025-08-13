// palindrome-number | LC 9 | Easy | https://leetcode.com/problems/palindrome-number/
// Approaches: 1) reverse the whole number  2) reverse only half of it  <- primary
// The follow-up bans converting to a string, so both approaches stay arithmetic.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: reverse only the second half. Time O(log10 x), Space O(1). PRIMARY.
// Stop when the reversed tail meets or passes the remaining head, so the reversal never
// exceeds half the digits and cannot overflow int. No long long needed.
// Two inputs must be rejected up front: negatives (the '-' has no mirror) and any nonzero
// multiple of 10 (its reverse loses the trailing zero, e.g. 10 -> 1).
class Solution {
public:
    bool isPalindrome(int x) {
        if (x < 0 || (x % 10 == 0 && x != 0)) return false;
        int rev = 0;
        while (x > rev) {          // x shrinks, rev grows; they cross in the middle
            rev = rev * 10 + x % 10;
            x /= 10;
        }
        return x == rev            // even digit count: 1221 -> x=12, rev=12
            || x == rev / 10;      // odd: 12321 -> x=12, rev=123, drop the middle digit
    }
};

// ===== Approach 1: reverse the whole number. Time O(log10 x), Space O(1).
// Correct only because the reversal is held in a long long. In int it overflows on inputs
// like 2147483647, and signed overflow is UB, not a wraparound you can test for.
class SolutionFullReverse {
public:
    bool isPalindrome(int x) {
        if (x < 0) return false;
        long long rev = 0;
        for (long long t = x; t; t /= 10) rev = rev * 10 + t % 10;
        return rev == x;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(int x, bool want) {
    assert(Solution().isPalindrome(x) == want);
    assert(SolutionFullReverse().isPalindrome(x) == want);
}
int main() {
    check(121, true);                 // sample
    check(-121, false);               // sample: the sign has no mirror
    check(10, false);                 // sample: trailing zero
    check(0, true);                   // the one multiple of 10 that IS a palindrome
    check(7, true);                   // single digit
    check(11, true);                  // even digit count, smallest
    check(1234321, true);             // odd digit count
    check(1234567, false);
    check(1000000001, true);          // long, palindromic, leading/trailing 1
    check(2147447412, true);          // 10 digits, palindrome, just under INT_MAX
    check(2147483647, false);         // INT_MAX: the half-reverse must not overflow
    check(INT_MIN, false);            // most negative int
    for (int i = 0; i < 100000; ++i)  // agree with the string check over a dense range
        assert(Solution().isPalindrome(i) ==
               [&] { string s = to_string(i); return equal(s.begin(), s.end(), s.rbegin()); }());
    puts("palindrome-number: ok");
}
#endif
