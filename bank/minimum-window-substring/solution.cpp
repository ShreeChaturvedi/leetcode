// minimum-window-substring | LC 76 | Hard | https://leetcode.com/problems/minimum-window-substring/
// Approaches: 1) expand/contract window with a `missing` counter O(n)  <- primary  2) brute O(n^2) for tests
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sliding window over s, need[] from t, one `missing` counter. Time O(|s|+|t|),
// Space O(128). PRIMARY.
// t may contain duplicates, so this is a multiset cover, not a set cover: "aa" needs two a's.
// Trick that keeps it O(1) per step: need[c] is allowed to go negative for characters the window
// has a surplus of, and `missing` counts only the still-unmet demand. Decrement `missing` when
// need[c] was strictly positive before the take, increment it when it goes back above 0 on release.
// The window is valid exactly when missing == 0, so contract from the left while it holds and
// record the best. Both pointers only move forward: each index is added once and removed once.
class Solution {
public:
    string minWindow(string s, string t) {
        if (t.empty() || s.size() < t.size()) return "";
        array<int, 128> need{};
        for (unsigned char c : t) ++need[c];
        int missing = t.size(), bestLen = INT_MAX, bestStart = 0, left = 0;
        for (int right = 0; right < (int)s.size(); ++right) {
            if (need[(unsigned char)s[right]]-- > 0) --missing;      // > 0 means it was actually wanted
            while (missing == 0) {                                  // valid: shrink as far as it stays valid
                if (right - left + 1 < bestLen) {
                    bestLen = right - left + 1;
                    bestStart = left;
                }
                if (need[(unsigned char)s[left++]]++ == 0) ++missing;  // == 0 means we just broke the cover
            }
        }
        return bestLen == INT_MAX ? "" : s.substr(bestStart, bestLen);
    }
};

// ===== Approach 2: check every substring. Time O(|s|^2 * 128), Space O(128). Reference only.
// Far too slow for |s| = 1e5, but it is the definition of the answer, so the tests below use it
// as an oracle on random small inputs.
class SolutionBrute {
public:
    string minWindow(string s, string t) {
        int n = s.size(), bestLen = INT_MAX, bestStart = 0;
        array<int, 128> want{};
        for (unsigned char c : t) ++want[c];
        for (int i = 0; i < n; ++i) {
            array<int, 128> have{};
            for (int j = i; j < n; ++j) {
                ++have[(unsigned char)s[j]];
                bool ok = true;
                for (int c = 0; c < 128 && ok; ++c) ok = have[c] >= want[c];
                if (ok) {
                    if (j - i + 1 < bestLen) { bestLen = j - i + 1; bestStart = i; }
                    break;                                    // longer j only grows this window
                }
            }
        }
        return bestLen == INT_MAX ? "" : s.substr(bestStart, bestLen);
    }
};

#ifndef LEETCODE_SUBMIT
static void check(string s, string t, string want) {
    assert(Solution().minWindow(s, t) == want);
    assert(SolutionBrute().minWindow(s, t) == want);
}

int main() {
    check("ADOBECODEBANC", "ABC", "BANC");                    // sample 1
    check("a", "a", "a");                                     // sample 2
    check("a", "aa", "");                                     // sample 3: t needs two a's, s has one
    check("aa", "aa", "aa");                                  // duplicates in t, exactly covered
    check("bba", "ab", "ba");                                 // answer is not a prefix
    check("ab", "A", "");                                     // case sensitive: 'A' is not 'a'
    check("ab", "b", "b");                                    // single-char answer at the end
    check("abc", "abcd", "");                                 // t longer than s
    check("cabwefgewcwaefgcf", "cae", "cwae");                // surplus chars must be shrunk away
    check("aaaaaaaaaab", "ab", "ab");                         // long run of surplus before the match
    {                                                         // |s| = 1e5: O(n^2) would not finish
        string s(100000, 'x');
        s[0] = 'a';
        s[99999] = 'b';
        assert(Solution().minWindow(s, "ab") == s);           // only window is the whole string
        assert(Solution().minWindow(s, "abc") == "");
    }
    {                                                         // randomized against the oracle
        mt19937 rng(76);
        for (int trial = 0; trial < 500; ++trial) {
            string s, t;
            for (int i = 0, n = rng() % 14; i < n; ++i) s += char('a' + rng() % 3);
            for (int i = 0, n = 1 + rng() % 3; i < n; ++i) t += char('a' + rng() % 3);
            assert(Solution().minWindow(s, t) == SolutionBrute().minWindow(s, t));
        }
    }
    puts("minimum-window-substring: ok");
}
#endif
