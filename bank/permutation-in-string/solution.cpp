// permutation-in-string | LC 567 | Medium | https://leetcode.com/problems/permutation-in-string/
// Approaches: 1) compare the 26-count vector of every window, O(26 * n)
//             2) fixed-width sliding window with a `matches` counter, O(n)  <- primary
// "A permutation of s1 is a substring of s2" == "some window of s2 of length |s1| has s1's letter
// counts". The window width never changes, so this is the fixed-size variant of sliding window:
// one letter in, one letter out, and the only real work is keeping the comparison O(1).
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: sliding window with an incremental match count. Time O(n), Space O(1). PRIMARY.
// `matches` counts how many of the 26 letters currently have window count == need count. Each slide
// touches two letters, and for each one the fix is: undo its contribution to `matches`, change the
// count, redo the contribution. Getting that order wrong is the classic bug here.
class Solution {
public:
    bool checkInclusion(string s1, string s2) {
        int n = s1.size(), m = s2.size();
        if (n > m) return false;
        array<int, 26> need{}, win{};
        for (char c : s1) ++need[c - 'a'];
        for (int i = 0; i < n; ++i) ++win[s2[i] - 'a'];
        int matches = 0;
        for (int c = 0; c < 26; ++c) matches += (need[c] == win[c]);
        for (int i = n; ; ++i) {
            if (matches == 26) return true;
            if (i == m) return false;
            int in = s2[i] - 'a', out = s2[i - n] - 'a';
            if (in != out) {
                matches -= (win[in] == need[in]) + (win[out] == need[out]);
                ++win[in];
                --win[out];
                matches += (win[in] == need[in]) + (win[out] == need[out]);
            }
        }
    }
};

// ===== Approach 1: rebuild and compare the count vector each window. Time O(26 * n), Space O(1).
// Fast enough at n = 10^4, and it is the version you write first before noticing that a full
// 26-wide comparison per step is redundant when only two counters moved.
class SolutionRecount {
public:
    bool checkInclusion(string s1, string s2) {
        int n = s1.size(), m = s2.size();
        if (n > m) return false;
        array<int, 26> need{}, win{};
        for (char c : s1) ++need[c - 'a'];
        for (int i = 0; i < m; ++i) {
            ++win[s2[i] - 'a'];
            if (i >= n) --win[s2[i - n] - 'a'];
            if (i >= n - 1 && win == need) return true;
        }
        return false;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(string s1, string s2, bool want) {
    assert(Solution().checkInclusion(s1, s2) == want);
    assert(SolutionRecount().checkInclusion(s1, s2) == want);
}
int main() {
    check("ab", "eidbaooo", true);                     // sample 1, window "ba"
    check("ab", "eidboaoo", false);                    // sample 2, the letters are never adjacent
    check("a", "a", true);                             // both at length 1
    check("abc", "ab", false);                         // s1 longer than s2
    check("adc", "dcda", true);                        // match at the very end
    check("hello", "ooolleoooleh", false);             // right letters, never the right multiset
    check("aab", "aba", true);                         // multiplicity matters: "aba" is a permutation
    check("aab", "abab", true);                        // window starting at index 1
    check("aaa", "aabaa", false);                      // counts alone are not enough, contiguity is
    {                                                  // stress: 10^4 chars, answer only at the tail
        string s1(1000, 'a');
        s1[999] = 'b';
        string s2(10000, 'a');
        s2[9999] = 'b';
        assert(Solution().checkInclusion(s1, s2) == true);
        s2[9999] = 'a';
        assert(Solution().checkInclusion(s1, s2) == false);
    }
    puts("permutation-in-string: ok");
}
#endif
