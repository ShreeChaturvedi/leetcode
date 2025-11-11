// isomorphic-strings | LC 205 | Easy | https://leetcode.com/problems/isomorphic-strings/
// Approaches: 1) two 256-entry maps, both directions O(n)  <- primary   2) compare last-seen-index encodings O(n)
// C++ only: the two-map bijection check reads the same in any language.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: enforce a bijection with a map each way. Time O(n), Space O(1) (256 entries). PRIMARY.
// One map is not enough: "ab" -> "aa" satisfies s->t (a->a, b->a) and is still not isomorphic,
// because two characters of s collide onto one character of t. The reverse map catches that.
// Chars are "any valid ascii", so index by unsigned char over a 256 table, not 'a'..'z'.
class Solution {
public:
    bool isIsomorphic(string s, string t) {
        if (s.size() != t.size()) return false;
        int fwd[256], bwd[256];
        memset(fwd, -1, sizeof fwd);
        memset(bwd, -1, sizeof bwd);
        for (size_t i = 0; i < s.size(); ++i) {
            unsigned char a = s[i], b = t[i];
            if (fwd[a] == -1 && bwd[b] == -1) { fwd[a] = b; bwd[b] = a; }
            else if (fwd[a] != b || bwd[b] != a) return false;
        }
        return true;
    }
};

// ===== Approach 2: rewrite each string as the position of the previous occurrence of each char,
// then compare the two encodings. Time O(n), Space O(1). Same trick as word-pattern.
// "paper" -> [0,0,1,0,0]-style sequences; two strings are isomorphic iff the sequences match.
class SolutionEncode {
public:
    bool isIsomorphic(string s, string t) {
        if (s.size() != t.size()) return false;
        vector<int> lastS(256, 0), lastT(256, 0);   // 0 means "never seen", positions are 1-based
        for (size_t i = 0; i < s.size(); ++i) {
            unsigned char a = s[i], b = t[i];
            if (lastS[a] != lastT[b]) return false;
            lastS[a] = lastT[b] = (int)i + 1;
        }
        return true;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(const string& s, const string& t, bool want) {
    assert(Solution().isIsomorphic(s, t) == want);
    assert(SolutionEncode().isIsomorphic(s, t) == want);
}

int main() {
    check("egg", "add", true);                      // sample 1
    check("f11", "b23", false);                     // sample 2, '1' would need two images
    check("paper", "title", true);                  // sample 3
    check("ab", "aa", false);                       // the case a single forward map gets wrong
    check("badc", "baba", false);                   // same, later in the string
    check("a", "a", true);                          // single char maps to itself
    check("abcdefghij", "abcdefghij", true);        // identity mapping
    check("ab", "ba", true);                        // a swap is still a bijection
    check("abab", "baba", true);
    check("aaa", "aba", false);                     // one char cannot have two images
    check("!@#", "$%^", true);                      // non-alphanumeric ascii
    {                                               // large: 5*10^4, alternating pattern
        string a(50000, 'x'), b(50000, 'y');
        for (size_t i = 1; i < a.size(); i += 2) { a[i] = 'q'; b[i] = 'z'; }
        assert(Solution().isIsomorphic(a, b));
        b[49999] = 'y';                             // break the bijection at the very end
        assert(!Solution().isIsomorphic(a, b));
        assert(!SolutionEncode().isIsomorphic(a, b));
    }
    puts("isomorphic-strings: ok");
}
#endif
