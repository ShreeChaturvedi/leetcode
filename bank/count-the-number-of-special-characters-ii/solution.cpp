// count-the-number-of-special-characters-ii | LC 3121 | Medium | https://leetcode.com/problems/count-the-number-of-special-characters-ii/
// Approaches: 1) last-lowercase vs first-uppercase index O(n)  <- primary  2) literal per-letter scan O(26n)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two index tables. Time O(n), Space O(1). PRIMARY.
// "every lowercase occurrence of c appears before the first uppercase occurrence of c" is a statement
// about two numbers only: the LAST index where c appears lowercase and the FIRST index where it
// appears uppercase. If the last lowercase still comes before the first uppercase, then so does every
// earlier one. Both must exist, which is the "appears in both cases" half of the definition.
//
// This is what separates part II from part I (LC 3120), where order does not matter and a pair of
// seen-flags is enough. Here "aAa" fails and "aaA" passes, so flags are not sufficient.
class Solution {
public:
    int numberOfSpecialChars(string word) {
        vector<int> lastLower(26, -1), firstUpper(26, INT_MAX);
        for (int i = 0; i < (int)word.size(); ++i) {
            char c = word[i];
            if (islower((unsigned char)c)) lastLower[c - 'a'] = i;                 // keep overwriting
            else if (firstUpper[c - 'A'] == INT_MAX) firstUpper[c - 'A'] = i;      // keep only the first
        }
        int count = 0;
        for (int c = 0; c < 26; ++c)
            if (lastLower[c] != -1 && firstUpper[c] != INT_MAX && lastLower[c] < firstUpper[c]) ++count;
        return count;
    }
};

// ===== Approach 2: check the definition letter by letter. Time O(26n), Space O(1).
// Kept because it is the definition transcribed with no insight at all, which makes it the reference
// the fast version is tested against. n <= 2*10^5 so 26 passes is still fine in practice.
class SolutionBrute {
public:
    int numberOfSpecialChars(string word) {
        int count = 0;
        for (char c = 'a'; c <= 'z'; ++c) {
            char up = c - 'a' + 'A';
            bool hasLower = false, hasUpper = false, ok = true;
            for (char ch : word) {
                if (ch == up) hasUpper = true;
                if (ch == c) {
                    hasLower = true;
                    if (hasUpper) ok = false;                  // a lowercase after an uppercase: dead
                }
            }
            if (hasLower && hasUpper && ok) ++count;
        }
        return count;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(string word, int want) {
    assert(Solution().numberOfSpecialChars(word) == want);
    assert(SolutionBrute().numberOfSpecialChars(word) == want);
}
int main() {
    check("aaAbcBC", 3);                     // sample 1: a, b, c
    check("abc", 0);                         // sample 2: no uppercase at all
    check("AbBCab", 0);                      // sample 3: b has a lowercase after its uppercase
    check("a", 0);                           // single char, only one case present
    check("aA", 1);                          // the minimal special letter
    check("Aa", 0);                          // reversed: uppercase first
    check("aAa", 0);                         // the case flags-only solutions get wrong
    check("aaAA", 1);                        // repeats on both sides are fine
    check("abcABC", 3);                      // all lowercase then all uppercase
    check("ABCabc", 0);                      // all uppercase then all lowercase
    check("zZ", 1);                          // top of the alphabet, index 25
    {   // every letter special: "aa...zz" then "AA...ZZ"
        string w;
        for (char c = 'a'; c <= 'z'; ++c) w += string(2, c);
        for (char c = 'A'; c <= 'Z'; ++c) w += string(2, c);
        check(w, 26);
    }
    {   // stress: n = 2*10^5, the stated limit. 'a' repeated then one 'A' at the very end, plus
        // a 'b' planted after its 'B' so exactly one letter qualifies.
        string w(200000 - 3, 'a');
        w += 'B'; w += 'b'; w += 'A';
        assert(w.size() == 200000);
        assert(Solution().numberOfSpecialChars(w) == 1);
        assert(SolutionBrute().numberOfSpecialChars(w) == 1);
    }
    {   // randomized cross-check of the two approaches
        mt19937 rng(20260727);
        for (int t = 0; t < 2000; ++t) {
            int len = 1 + rng() % 12;
            string w;
            for (int i = 0; i < len; ++i) {
                int letter = rng() % 3;                        // tiny alphabet, so collisions are common
                w += (rng() % 2 ? 'a' : 'A') + letter;
            }
            assert(Solution().numberOfSpecialChars(w) == SolutionBrute().numberOfSpecialChars(w));
        }
    }
    puts("count-the-number-of-special-characters-ii: ok");
}
#endif
