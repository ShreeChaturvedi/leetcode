// valid-palindrome | LC 125 | Easy | https://leetcode.com/problems/valid-palindrome/
// Approaches: 1) two pointers in place, O(1) space  <- primary  2) filter into a cleaned string, O(n) space
// s is 1..2e5 printable ASCII including spaces. Compare alphanumerics only, case-insensitively.
// isalnum/tolower take an int that must be representable as unsigned char; a signed char >= 0x80 is
// negative and passing it is UB. Cast to unsigned char every time.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two pointers, skipping non-alphanumerics. Time O(n), Space O(1). PRIMARY.
class Solution {
public:
    bool isPalindrome(string s) {
        int lo = 0, hi = (int)s.size() - 1;
        while (lo < hi) {
            unsigned char a = s[lo], b = s[hi];
            if (!isalnum(a))                        ++lo;
            else if (!isalnum(b))                   --hi;
            else if (tolower(a) != tolower(b))      return false;
            else { ++lo; --hi; }
        }
        return true;                                // 0 or 1 comparable chars left: palindrome
    }
};

// ===== Approach 2: build the cleaned string, then compare with its reverse. Time O(n), Space O(n).
// Easier to read and to get right; the two-pointer version exists to avoid the copy.
class SolutionFilter {
public:
    bool isPalindrome(string s) {
        string t;
        t.reserve(s.size());
        for (unsigned char c : s)
            if (isalnum(c)) t += (char)tolower(c);
        return equal(t.begin(), t.begin() + t.size() / 2, t.rbegin());
    }
};

#ifndef LEETCODE_SUBMIT
static void check(const string& s, bool want) {
    assert(Solution().isPalindrome(s) == want);
    assert(SolutionFilter().isPalindrome(s) == want);
}
int main() {
    check("A man, a plan, a canal: Panama", true);   // sample 1
    check("race a car", false);                      // sample 2
    check(" ", true);                                // sample 3: no alphanumerics at all
    check(".,", true);                               // punctuation only
    check("a", true);                                // single char
    check("ab", false);
    check("aa", true);
    check("0P", false);                              // '0'(0x30) and 'p'(0x70) differ by 0x40, the
                                                     // classic bug from case-folding with |= 32
    check("0p0", true);
    check("12321", true);
    check("1a2", false);
    {   // stress: 200000 chars, the stated limit, palindromic with junk interleaved
        string half(50000, 'x');
        string s;
        for (char c : half) { s += c; s += '!'; }
        string rev(s.rbegin(), s.rend());
        check(s + rev, true);
        string bad = s + rev;
        bad[0] = 'y';                                // breaks it at the very first comparison
        check(bad, false);
    }
    puts("valid-palindrome: ok");
}
#endif
