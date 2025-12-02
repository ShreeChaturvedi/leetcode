// valid-palindrome-ii | LC 680 | Easy | https://leetcode.com/problems/valid-palindrome-ii/
// Approaches: 1) two pointers, one branch on the first mismatch O(n)  <- primary
// The whole problem is proving the greedy: at the first mismatch you only ever need to try
// two deletions (s[l] or s[r]), never a deletion elsewhere, because everything outside [l,r]
// already matched and deleting inside [l+1,r-1] leaves s[l] and s[r] paired.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two pointers. Time O(n), Space O(1). PRIMARY.
class Solution {
public:
    bool validPalindrome(string s) {
        int l = 0, r = (int)s.size() - 1;
        while (l < r) {
            if (s[l] != s[r]) return isPal(s, l + 1, r) || isPal(s, l, r - 1);
            ++l; --r;
        }
        return true;
    }
private:
    static bool isPal(const string& s, int l, int r) {
        while (l < r) {
            if (s[l] != s[r]) return false;
            ++l; --r;
        }
        return true;
    }
};

// ===== Reference: try deleting every index. Time O(n^2), Space O(n). Only for cross-checking
// the greedy on small strings; it would TLE at n = 10^5.
class SolutionBrute {
public:
    bool validPalindrome(string s) {
        auto pal = [](const string& t) {
            for (int i = 0, j = (int)t.size() - 1; i < j; ++i, --j)
                if (t[i] != t[j]) return false;
            return true;
        };
        if (pal(s)) return true;
        for (int i = 0; i < (int)s.size(); ++i) {
            string t = s;
            t.erase(t.begin() + i);
            if (pal(t)) return true;
        }
        return false;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    assert(Solution().validPalindrome("aba") == true);        // sample: already a palindrome
    assert(Solution().validPalindrome("abca") == true);       // sample: delete 'c'
    assert(Solution().validPalindrome("abc") == false);       // sample
    assert(Solution().validPalindrome("a") == true);          // single char, n at the lower limit
    assert(Solution().validPalindrome("ab") == true);         // delete either one
    assert(Solution().validPalindrome("aaaa") == true);       // all same
    assert(Solution().validPalindrome("eccer") == true);      // mismatch at the ends, delete the right
    assert(Solution().validPalindrome("ztacocat") == true);   // deleting the LEFT is the right branch
    assert(Solution().validPalindrome("abcaa") == false);     // needs two deletions

    mt19937 rng(7);                                           // cross-check the greedy against brute
    for (int t = 0; t < 4000; ++t) {
        int n = 1 + (int)(rng() % 9);
        string s;
        for (int i = 0; i < n; ++i) s += char('a' + rng() % 3);
        assert(Solution().validPalindrome(s) == SolutionBrute().validPalindrome(s));
    }

    {                                                         // n = 10^5: O(n^2) would time out
        string s(100000, 'z');
        s[50000] = 'y';                                       // odd length, the odd char is the center
        assert(Solution().validPalindrome(s) == true);
        string u(100000, 'z');
        u[10] = 'y'; u[20] = 'x';                             // two defects, not fixable
        assert(Solution().validPalindrome(u) == false);
    }
    puts("valid-palindrome-ii: ok");
}
#endif
