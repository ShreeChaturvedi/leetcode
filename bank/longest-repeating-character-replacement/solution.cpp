// longest-repeating-character-replacement | LC 424 | Medium | https://leetcode.com/problems/longest-repeating-character-replacement/
// Approaches: 1) one window, never-decreasing maxFreq O(n)  <- primary  2) 26 windows, one per letter
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: single sliding window, `maxFreq` is never decreased. Time O(n), Space O(26).
// PRIMARY. A window is achievable iff (length - maxFreq) <= k: keep the most common letter, spend
// a replacement on each of the rest. The window therefore never needs to shrink, only slide, so
// on an invalid window advance `left` by one (`if`, not `while`) and the answer is just the
// largest length ever held.
// The part that looks wrong and is not: maxFreq is stale after `left` moves, because the count it
// refers to may no longer be the window's true maximum. A too-high maxFreq only makes the
// validity test more permissive, which lets the window keep its current size but can never grow
// it past a size that was genuinely achieved earlier. Recomputing maxFreq honestly gives the same
// answer and costs O(26) per step.
// s is uppercase English letters only, so a 26-slot table is enough.
class Solution {
public:
    int characterReplacement(string s, int k) {
        array<int, 26> cnt{};
        int left = 0, maxFreq = 0, best = 0;
        for (int right = 0; right < (int)s.size(); ++right) {
            maxFreq = max(maxFreq, ++cnt[s[right] - 'A']);
            if ((right - left + 1) - maxFreq > k) --cnt[s[left++] - 'A'];   // slide, do not shrink
            best = max(best, right - left + 1);
        }
        return best;
    }
};

// ===== Approach 2: 26 independent windows, one per candidate kept letter. Time O(26n), Space O(1).
// For a fixed letter L the condition is simply "at most k non-L characters in the window", an
// ordinary shrinking window with no stale-maximum argument to make. Slower but obviously correct,
// and it is the proof that the trick above is safe.
class SolutionPerLetter {
public:
    int characterReplacement(string s, int k) {
        int n = s.size(), best = 0;
        for (char L = 'A'; L <= 'Z'; ++L) {
            for (int left = 0, right = 0, bad = 0; right < n; ++right) {
                if (s[right] != L) ++bad;
                while (bad > k)
                    if (s[left++] != L) --bad;
                best = max(best, right - left + 1);
            }
        }
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(string s, int k, int want) {
    assert(Solution().characterReplacement(s, k) == want);
    assert(SolutionPerLetter().characterReplacement(s, k) == want);
}

int main() {
    check("ABAB", 2, 4);                                      // sample 1: replace both A's or both B's
    check("AABABBA", 1, 4);                                   // sample 2: "AABA" -> "AAAA"
    check("A", 0, 1);                                         // single character
    check("AB", 0, 1);                                        // k = 0: answer is the longest run
    check("AAAA", 0, 4);                                      // already uniform
    check("ABCDE", 4, 5);                                     // k covers everything but one
    check("ABCDE", 10, 5);                                    // k larger than the string
    check("AABBBCCC", 0, 3);                                  // k = 0 again, run in the middle
    check("BAAAB", 2, 5);                                     // the kept letter is not at the ends
    check("AAAABBBB", 2, 6);                                  // best window straddles both runs
    {                                                         // n = 1e5, the stated maximum
        string s;
        s.reserve(100000);
        for (int i = 0; i < 100000; ++i) s += char('A' + i % 26);
        assert(Solution().characterReplacement(s, 0) == 1);
        assert(Solution().characterReplacement(s, 25) == 27); // L - ceil(L/26) <= 25 caps L at 27,
        assert(Solution().characterReplacement(s, 100000) == 100000);   // not 26: the 27th char
        assert(SolutionPerLetter().characterReplacement(s, 25) == 27);  // repeats the first one
    }
    {                                                         // randomized: the fast window must
        mt19937 rng(424);                                     // match the per-letter version
        for (int t = 0; t < 500; ++t) {
            string s;
            for (int i = 0, n = 1 + rng() % 18; i < n; ++i) s += char('A' + rng() % 4);
            int k = rng() % 5;
            assert(Solution().characterReplacement(s, k) ==
                   SolutionPerLetter().characterReplacement(s, k));
        }
    }
    puts("longest-repeating-character-replacement: ok");
}
#endif
