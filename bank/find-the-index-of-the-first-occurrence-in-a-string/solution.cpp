// find-the-index-of-the-first-occurrence-in-a-string | LC 28 | Easy | https://leetcode.com/problems/find-the-index-of-the-first-occurrence-in-a-string/
// Approaches: 1) naive window scan O(n*m)  2) KMP with a prefix-function table O(n+m)  <- primary
// Constraints: 1 <= haystack.length, needle.length <= 1e4, lowercase English letters only.
// Return the first index where needle starts, or -1.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: KMP. Time O(n + m), Space O(m). PRIMARY.
// pi[i] = length of the longest proper prefix of needle[0..i] that is also its suffix. On a mismatch
// the pattern slides to pi[k-1] instead of restarting, so the haystack pointer never moves backward.
class Solution {
public:
    int strStr(string haystack, string needle) {
        int n = haystack.size(), m = needle.size();
        if (m > n) return -1;

        vector<int> pi(m, 0);                                   // prefix function of the needle
        for (int i = 1, k = 0; i < m; ++i) {
            while (k > 0 && needle[i] != needle[k]) k = pi[k - 1];
            if (needle[i] == needle[k]) ++k;
            pi[i] = k;
        }
        for (int i = 0, k = 0; i < n; ++i) {                    // scan, k = chars matched so far
            while (k > 0 && haystack[i] != needle[k]) k = pi[k - 1];
            if (haystack[i] == needle[k]) ++k;
            if (k == m) return i - m + 1;
        }
        return -1;
    }
};

// ===== Approach 1: naive window compare. Time O((n-m+1)*m), Space O(1). What KMP improves on.
// Fine at n = 1e4, and it is the version worth writing under time pressure. Its worst case,
// "aaaa...a" against "aaa...b", re-reads the same prefix at every start; KMP exists to kill that.
class SolutionNaive {
public:
    int strStr(string haystack, string needle) {
        int n = haystack.size(), m = needle.size();
        for (int i = 0; i + m <= n; ++i) {
            int j = 0;
            while (j < m && haystack[i + j] == needle[j]) ++j;
            if (j == m) return i;
        }
        return -1;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(string h, string ne, int want) {
    assert(Solution().strStr(h, ne) == want);
    assert(SolutionNaive().strStr(h, ne) == want);
}
int main() {
    check("sadbutsad", "sad", 0);                 // sample 1: two occurrences, report the first
    check("leetcode", "leeto", -1);               // sample 2
    check("a", "a", 0);                           // shortest possible match
    check("a", "b", -1);
    check("ab", "abc", -1);                       // needle longer than haystack
    check("mississippi", "issip", 4);             // partial matches before the real one
    check("aaa", "aaa", 0);                       // exact equality
    check("aaa", "aa", 0);
    check("abababcab", "ababc", 2);               // needle with a nontrivial prefix function
    check("aabaaabaaac", "aabaaac", 4);           // classic KMP fallback case
    check("hello", "ll", 2);
    check("abc", "c", 2);                         // match at the last index
    {   // the naive worst case at the stated size: 1e4 a's, needle 1e3 a's then b -> no match
        string h(10000, 'a'), ne(999, 'a');
        ne += 'b';
        assert(Solution().strStr(h, ne) == -1);
        assert(SolutionNaive().strStr(h, ne) == -1);
        h += ne;                                  // now plant it at the end
        assert(Solution().strStr(h, ne) == 10000);
    }
    {   // randomized cross-check of KMP against the naive scan over a 2-letter alphabet
        mt19937 rng(28);
        for (int t = 0; t < 500; ++t) {
            string h, ne;
            for (int i = 0, len = 1 + (int)(rng() % 20); i < len; ++i) h += char('a' + rng() % 2);
            for (int i = 0, len = 1 + (int)(rng() % 5); i < len; ++i) ne += char('a' + rng() % 2);
            assert(Solution().strStr(h, ne) == SolutionNaive().strStr(h, ne));
        }
    }
    puts("find-the-index-of-the-first-occurrence-in-a-string: ok");
}
#endif
