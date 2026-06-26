// optimal-partition-of-string | LC 2405 | Medium | https://leetcode.com/problems/optimal-partition-of-string/
// Approaches: 1) greedy, extend the current piece until a repeat, 26-bit mask O(n) <- primary
//             2) DP over prefixes, O(26n), kept because it is what proves the greedy optimal
// The pieces are CONTIGUOUS substrings, not subsequences, so the only decision at each position is
// "cut here or not". Greedy cuts as late as possible, which is optimal by the usual exchange
// argument: any optimal partition's first cut can be pushed right to the greedy cut without ever
// increasing the count, because a longer first piece leaves a suffix that is a substring of what the
// other partition's suffix already covered.
// A piece holds at most 26 distinct lowercase letters, so no piece is longer than 26, but the answer
// itself ranges over the whole of [1, n] with n up to 1e5 ("ssssss" -> 6).
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: greedy with a 26-bit seen-mask. Time O(n), Space O(1). PRIMARY.
// mask holds the letters in the piece being built. On a collision, close the piece (++count) and
// start a NEW piece that already contains the current character. Resetting the mask to 0 instead of
// to bit(c) is the classic bug: it drops the character that forced the cut, which then gets counted
// twice and undercounts the pieces ("abacaba" answers 3 instead of 4).
class Solution {
public:
    int partitionString(string s) {
        int mask = 0, count = 1;                     // s is non-empty, so there is always one piece
        for (char ch : s) {
            int bit = 1 << (ch - 'a');
            if (mask & bit) {                        // ch already in this piece: cut before ch
                ++count;
                mask = bit;                          // the new piece starts WITH ch
            } else {
                mask |= bit;
            }
        }
        return count;
    }
};

// ===== Approach 2: DP over prefixes. Time O(26n), Space O(n).
// dp[i] = fewest pieces covering s[0..i-1]. A piece ending at i can start no earlier than the last
// repeat inside it, and a piece of unique lowercase letters is at most 26 long, so the inner loop is
// bounded by 26 and this is linear too. Kept as the oracle: it makes no greedy assumption, so the
// randomized test below is a real check that "cut as late as possible" is optimal.
class SolutionDP {
public:
    int partitionString(string s) {
        int n = (int)s.size();
        vector<int> dp(n + 1, INT_MAX);
        dp[0] = 0;
        for (int i = 1; i <= n; ++i) {
            int mask = 0;
            for (int j = i - 1; j >= 0 && i - j <= 26; --j) {
                int bit = 1 << (s[j] - 'a');
                if (mask & bit) break;               // s[j..i-1] would repeat a letter
                mask |= bit;
                if (dp[j] != INT_MAX) dp[i] = min(dp[i], dp[j] + 1);
            }
        }
        return dp[n];
    }
};

// ===== WRONG on purpose: resets the mask to empty instead of to the character that forced the cut.
// It passes nothing here (sample 1 already separates it: "abacaba" -> 3, not 4), and it is kept only
// so the assert below pins that down rather than leaving it as a claim.
class SolutionWrongReset {
public:
    int partitionString(string s) {
        int mask = 0, count = 1;
        for (char ch : s) {
            int bit = 1 << (ch - 'a');
            if (mask & bit) { ++count; mask = 0; }   // BUG: ch is dropped on the floor
            else mask |= bit;
        }
        return count;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    Solution sol;
    SolutionDP dp;

    assert(sol.partitionString("abacaba") == 4);          // sample 1
    assert(sol.partitionString("ssssss") == 6);           // sample 2
    assert(dp.partitionString("abacaba") == 4);
    assert(dp.partitionString("ssssss") == 6);

    // Single character, and a string that is already one valid piece.
    assert(sol.partitionString("a") == 1);
    assert(sol.partitionString("abc") == 1);

    // All 26 letters is exactly one piece; 27 characters forces a second.
    {
        string all;
        for (char c = 'a'; c <= 'z'; ++c) all += c;
        assert(sol.partitionString(all) == 1);
        assert(sol.partitionString(all + "a") == 2);
        assert(sol.partitionString(all + all) == 2);
        assert(dp.partitionString(all + all) == 2);
    }

    // The greedy must not cut early: "abcabc" is 2, not 3 or 6.
    assert(sol.partitionString("abcabc") == 2);
    assert(sol.partitionString("abab") == 2);

    // The wrong reset is separated by the problem's own first sample.
    assert(SolutionWrongReset().partitionString("abacaba") == 3);
    assert(sol.partitionString("abacaba") != SolutionWrongReset().partitionString("abacaba"));

    // Greedy against the DP oracle on random small strings over a small alphabet, where collisions
    // are dense enough to matter.
    {
        mt19937 rng(2405);
        for (int trial = 0; trial < 5000; ++trial) {
            int n = 1 + (int)(rng() % 40);
            int alpha = 1 + (int)(rng() % 5);
            string t;
            for (int i = 0; i < n; ++i) t += char('a' + rng() % alpha);
            assert(sol.partitionString(t) == dp.partitionString(t));
        }
    }
    // Same, over the full alphabet so pieces get long.
    {
        mt19937 rng(24051);
        for (int trial = 0; trial < 2000; ++trial) {
            int n = 1 + (int)(rng() % 120);
            string t;
            for (int i = 0; i < n; ++i) t += char('a' + rng() % 26);
            assert(sol.partitionString(t) == dp.partitionString(t));
        }
    }

    // n at the stated limit, 1e5. Worst case for the answer: every character identical -> n pieces.
    {
        string t(100000, 'q');
        assert(sol.partitionString(t) == 100000);
        assert(dp.partitionString(t) == 100000);
    }
    // Best case at the limit: the alphabet repeated, 1e5 / 26 rounded up.
    {
        string t;
        while ((int)t.size() < 100000) for (char c = 'a'; c <= 'z'; ++c) t += c;
        t.resize(100000);
        int want = (100000 + 25) / 26;                    // 3847 full-or-partial 26-letter runs
        assert(sol.partitionString(t) == want);
    }

    puts("optimal-partition-of-string: ok");
}
#endif
