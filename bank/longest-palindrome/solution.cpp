// longest-palindrome | LC 409 | Easy | https://leetcode.com/problems/longest-palindrome/
// Approaches: 1) frequency count, pair up every letter, one odd letter may sit in the middle  <- primary
//             2) parity set: toggle membership, the survivors are exactly the odd-count letters
// A palindrome uses every letter an even number of times except at most one, which goes in the
// centre. So each letter contributes cnt/2*2, and if ANY count was odd you get one more character
// (not one per odd letter: only one centre exists). Letters are case sensitive, 'A' and 'a' are
// different letters, so the table is over all 52 letters and not 26.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: frequency count. Time O(n), Space O(1) (128 counters). PRIMARY.
class Solution {
public:
    int longestPalindrome(string s) {
        int cnt[128] = {0};
        for (unsigned char c : s) ++cnt[c];
        int len = 0;
        bool anyOdd = false;
        for (int c = 0; c < 128; ++c) {
            len += cnt[c] / 2 * 2;
            if (cnt[c] % 2) anyOdd = true;
        }
        return len + (anyOdd ? 1 : 0);
    }
};

// ===== Approach 2: parity set. Time O(n), Space O(1) (<= 52 entries).
// Never store counts, only parities: a letter in the set has been seen an odd number of times.
// odd = set.size() letters cannot be fully paired, and all but one of them must be dropped
// entirely, so the answer is n - max(0, odd - 1).
class SolutionParitySet {
public:
    int longestPalindrome(string s) {
        unordered_set<char> odd;
        for (char c : s)
            if (!odd.insert(c).second) odd.erase(c);
        int extra = odd.empty() ? 0 : (int)odd.size() - 1;
        return (int)s.size() - extra;
    }
};

// ===== WRONG on purpose: folds case before counting. Passes both official samples ("abccccdd" and
// "a" have no case mixing at all) and dies the moment the same letter appears in both cases:
// "Aa" is two distinct letters, so the answer is 1, but folded it looks like a pair worth 2.
class SolutionCaseFoldWRONG {
public:
    int longestPalindrome(string s) {
        int cnt[26] = {0};
        for (char c : s) ++cnt[tolower((unsigned char)c) - 'a'];
        int len = 0;
        bool anyOdd = false;
        for (int c = 0; c < 26; ++c) {
            len += cnt[c] / 2 * 2;
            if (cnt[c] % 2) anyOdd = true;
        }
        return len + (anyOdd ? 1 : 0);
    }
};

#ifndef LEETCODE_SUBMIT
static void check(const string& s, int want) {
    assert(Solution().longestPalindrome(s) == want);
    assert(SolutionParitySet().longestPalindrome(s) == want);
}
int main() {
    check("abccccdd", 7);        // sample 1: a,b odd -> only one of them survives, in the middle
    check("a", 1);               // sample 2, n at the minimum
    check("Aa", 1);              // case sensitivity: no pair exists, one character is the best
    check("bb", 2);              // all even, no centre to add
    check("abc", 1);             // every count odd, still exactly one centre
    check("AaBbCc", 1);          // six distinct letters, six odd counts, still 1
    check("ccc", 3);             // one letter, odd count: 2 paired + 1 centre
    check("AAaa", 4);            // two distinct letters, both even

    // The other tempting error, adding one per odd letter instead of one overall, is already
    // separated by sample 1: it would report 8 for "abccccdd" instead of 7.

    // The case-folding version agrees on every official sample and only breaks on mixed case.
    assert(SolutionCaseFoldWRONG().longestPalindrome("abccccdd") == 7);
    assert(SolutionCaseFoldWRONG().longestPalindrome("a") == 1);
    assert(SolutionCaseFoldWRONG().longestPalindrome("Aa") == 2);   // separating input, want 1

    {   // n at the stated limit, 2000 characters
        string s(2000, 'x');
        check(s, 2000);
        s[0] = 'y';
        check(s, 1999);          // 1999 x's -> 1998 paired, plus the single y as the centre
    }
    puts("longest-palindrome: ok");
}
#endif
