// count-the-number-of-special-characters-i | LC 3120 | Easy | https://leetcode.com/problems/count-the-number-of-special-characters-i/
// A letter is special if it appears in word both lowercase and uppercase. Position does not matter
// here; that is what the II version changes (there the last lowercase must come before the first
// uppercase), so do not carry an order check into this one.
// Approaches: 1) for each of the 26 letters scan word twice O(26n)  2) two 26-bit masks, one pass,
//             popcount of the AND  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: one pass, two bitmasks, popcount. Time O(n), Space O(1). PRIMARY.
// lower bit i set means 'a'+i occurred, upper bit i means 'A'+i occurred. Special letters are
// exactly the bits set in both, so the answer is popcount(lower & upper). No per-letter loop and no
// counting of repeats: presence is all the definition asks for.
class Solution {
public:
    int numberOfSpecialChars(string word) {
        unsigned lower = 0, upper = 0;
        for (char c : word) {
            if (islower((unsigned char)c)) lower |= 1u << (c - 'a');
            else                           upper |= 1u << (c - 'A');
        }
        return __builtin_popcount(lower & upper);
    }
};

// ===== Approach 1: test all 26 letters against word. Time O(26n), Space O(1).
// The hint's version, and at n <= 50 it is 2600 character compares. Kept because it states the
// definition literally, which is the thing to re-read before attempting part II.
class SolutionScan {
public:
    int numberOfSpecialChars(string word) {
        int count = 0;
        for (char c = 'a'; c <= 'z'; ++c) {
            char up = (char)(c - 'a' + 'A');
            if (word.find(c) != string::npos && word.find(up) != string::npos) ++count;
        }
        return count;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(const string& word, int want) {
    assert(Solution().numberOfSpecialChars(word) == want);
    assert(SolutionScan().numberOfSpecialChars(word) == want);
}
int main() {
    check("aaAbcBC", 3);                              // sample 1: a, b, c
    check("abc", 0);                                  // sample 2: no uppercase at all
    check("abBCab", 1);                               // sample 3: only b
    check("a", 0);                                    // single char, nothing can pair
    check("aA", 1);                                   // smallest special pair
    check("Aa", 1);                                   // order is irrelevant here, unlike part II
    check("ABCabc", 3);                               // all uppercase first: still 3, the II answer is 0
    check("zZzZzZ", 1);                               // repeats do not multiply the count
    {                                                 // all 26 letters in both cases, 50-char limit
        string word;                                  // 24 pairs fit in 48 chars
        for (int i = 0; i < 24; ++i) { word += (char)('a' + i); word += (char)('A' + i); }
        check(word, 24);
    }
    {                                                 // 50 lowercase, no uppercase anywhere
        string word(50, 'q');
        check(word, 0);
    }
    puts("count-the-number-of-special-characters-i: ok");
}
#endif
