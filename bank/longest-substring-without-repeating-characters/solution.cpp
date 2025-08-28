// longest-substring-without-repeating-characters | LC 3 | Medium | https://leetcode.com/problems/longest-substring-without-repeating-characters/
// Approaches: 1) window that shrinks one char at a time  2) window that jumps left past the repeat <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: sliding window, jump `left` past the previous occurrence. Time O(n), Space O(128).
// PRIMARY. last[c] is the most recent index of c anywhere seen so far, not just inside the window,
// which is why the jump must be clamped: `left = max(left, last[c] + 1)`. Drop the max and "abba"
// walks left backwards (at the second 'a', last['a'] is 0 while left is already 2) and reports 3.
// Input is any ASCII: letters, digits, symbols, spaces. Index the table through `unsigned char`
// so a byte >= 0x80 cannot go negative and read out of bounds.
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        array<int, 128> last;
        last.fill(-1);                                        // -1 = never seen
        int best = 0, left = 0;
        for (int i = 0; i < (int)s.size(); ++i) {
            unsigned char c = s[i];
            if (last[c] >= left) left = last[c] + 1;          // clamp: never move left backwards
            last[c] = i;
            best = max(best, i - left + 1);
        }
        return best;
    }
};

// ===== Approach 1: sliding window, shrink from the left until the duplicate is gone.
// Time O(n) amortized (each index enters and leaves once), Space O(128).
// The version you write first: no clamping to reason about, since `left` only ever advances.
class SolutionShrink {
public:
    int lengthOfLongestSubstring(string s) {
        array<int, 128> cnt{};                                // occurrences inside the window
        int best = 0, left = 0;
        for (int i = 0; i < (int)s.size(); ++i) {
            unsigned char c = s[i];
            ++cnt[c];
            while (cnt[c] > 1) --cnt[(unsigned char)s[left++]];
            best = max(best, i - left + 1);
        }
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(string s, int want) {
    assert(Solution().lengthOfLongestSubstring(s) == want);
    assert(SolutionShrink().lengthOfLongestSubstring(s) == want);
}

int main() {
    check("abcabcbb", 3);                                     // sample 1: "abc"
    check("bbbbb", 1);                                        // sample 2: all one character
    check("pwwkew", 3);                                       // sample 3: "wke", not the subsequence
    check("", 0);                                             // empty (length may be 0)
    check(" ", 1);                                            // a space is a character
    check("au", 2);                                           // whole string is the answer
    check("abba", 2);                                         // the clamp case: unclamped gives 3
    check("dvdf", 3);                                         // "vdf": the repeat is not at `left`
    check("tmmzuxt", 5);                                      // "mzuxt", another stale-index trap
    check("!@#$%^&*()", 10);                                  // symbols, not just letters
    {                                                         // n = 5e4, the stated maximum
        string s;
        s.reserve(50000);
        for (int i = 0; i < 50000; ++i) s += char('a' + i % 26);
        check(s, 26);                                         // repeating alphabet: window caps at 26
    }
    {                                                         // worst case for the shrink loop:
        string s(50000, 'x');                                 // one long run of a single char
        check(s, 1);
    }
    {                                                         // randomized cross-check vs a brute
        mt19937 rng(3);                                       // O(n^2) scan over all substrings
        for (int t = 0; t < 400; ++t) {
            int n = rng() % 20;
            string s;
            for (int i = 0; i < n; ++i) s += char('a' + rng() % 4);
            int want = 0;
            for (int i = 0; i < n; ++i) {
                array<int, 128> seen{};
                for (int j = i; j < n; ++j) {
                    if (seen[(unsigned char)s[j]]++) break;
                    want = max(want, j - i + 1);
                }
            }
            check(s, want);
        }
    }
    puts("longest-substring-without-repeating-characters: ok");
}
#endif
