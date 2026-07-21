// substring-with-largest-variance | LC 2272 | Hard | https://leetcode.com/problems/substring-with-largest-variance/
// Approaches: 1) modified Kadane per ordered letter pair O(26*26*n)  <- primary  2) brute O(26*n^2)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: Kadane over +1/-1 for each ORDERED pair of letters. Time O(26*26*n), Space O(1).
// PRIMARY.
//
// Step 1, fix the pair. The variance of a substring is max_c count(c) - min_c count(c) over letters
// PRESENT in it. Fix an ordered pair (major, minor) and ask for the largest count(major) -
// count(minor) over substrings. Letters other than the two are irrelevant to that difference, so map
// major -> +1, minor -> -1, everything else -> 0, and it becomes "largest subarray sum". Taking the
// max over all 26*26 ordered pairs covers every possible (argmax, argmin) assignment, and no pair can
// report more than the true answer, so the maximum is exact. The "may or may not be the same" clause
// in the statement only matters for the degenerate variance 0, which is the floor anyway.
//
// Step 2, the catch that makes it not plain Kadane. The minor letter must actually OCCUR in the
// substring, otherwise it is not "present" and the difference is not that substring's variance. Plain
// Kadane on "abcde" for the pair (a,b) would answer 1 by picking the substring "a", but "a" has
// variance 0. Sample 2 is exactly that case, so the samples do separate naive Kadane; no constructed
// case is needed for it.
//
// Step 3, the bookkeeping. Run Kadane but only record an answer while cntMinor > 0. When the running
// window goes negative (cntMinor > cntMajor) Kadane wants to restart, and restarting throws away the
// minor character that was just consumed. Remember it in `hasDroppedMinor`: after such a reset, a
// window with cntMinor == 0 can still be legally extended one character to the LEFT to pick up that
// discarded minor, which costs exactly 1. That is the `cntMajor - 1` branch. Dropping this bookkeeping
// is the real bug in this problem, and neither sample catches it: see the separator in main().
class Solution {
public:
    int largestVariance(string s) {
        vector<int> freq(26, 0);
        for (char c : s) ++freq[c - 'a'];
        int best = 0;
        for (int a = 0; a < 26; ++a) {
            if (!freq[a]) continue;                     // major must occur somewhere
            for (int b = 0; b < 26; ++b) {
                if (a == b || !freq[b]) continue;       // minor must occur somewhere
                int cntMajor = 0, cntMinor = 0;
                bool hasDroppedMinor = false;           // a minor char was thrown away by a reset
                for (char ch : s) {
                    int c = ch - 'a';
                    if (c == a) ++cntMajor;
                    else if (c == b) ++cntMinor;
                    else continue;                      // third letters cannot change the difference

                    if (cntMinor > 0)
                        best = max(best, cntMajor - cntMinor);
                    else if (hasDroppedMinor)
                        best = max(best, cntMajor - 1);  // extend left over the discarded minor

                    if (cntMinor > cntMajor) {           // running sum negative: restart
                        cntMajor = 0;
                        cntMinor = 0;
                        hasDroppedMinor = true;          // ...but remember what we just gave up
                    }
                }
            }
        }
        return best;
    }
};

// ===== Approach 2: brute force over all substrings with a rolling 26-counter. Time O(26*n^2),
// Space O(1). Reference only.
// n <= 1e4 makes this 5e7 substrings times a 26-wide min/max scan, far too slow for the judge, but it
// is the definition typed out and it is what the Kadane version is validated against on small inputs.
class SolutionBrute {
public:
    int largestVariance(string s) {
        int n = s.size(), best = 0;
        for (int l = 0; l < n; ++l) {
            vector<int> cnt(26, 0);
            for (int r = l; r < n; ++r) {
                ++cnt[s[r] - 'a'];
                int hi = 0, lo = INT_MAX;
                for (int c = 0; c < 26; ++c) {
                    if (!cnt[c]) continue;               // only letters PRESENT in the substring count
                    hi = max(hi, cnt[c]);
                    lo = min(lo, cnt[c]);
                }
                best = max(best, hi - lo);
            }
        }
        return best;
    }
};

// ===== WRONG A: plain Kadane, no "minor must be present" requirement.
// Separated by official sample 2 ("abcde" -> 0), where it answers 1 from a single-character window.
// Recorded, not invented: the samples already do the work.
class SolutionWrongPlainKadane {
public:
    int largestVariance(string s) {
        vector<int> freq(26, 0);
        for (char c : s) ++freq[c - 'a'];
        int best = 0;
        for (int a = 0; a < 26; ++a)
            for (int b = 0; b < 26; ++b) {
                if (a == b || !freq[a] || !freq[b]) continue;
                int run = 0;
                for (char ch : s) {
                    int c = ch - 'a';
                    if (c == a) ++run;
                    else if (c == b) --run;
                    else continue;
                    if (run < 0) run = 0;
                    best = max(best, run);
                }
            }
        return best;
    }
};

// ===== WRONG B: requires the minor letter but forgets the discarded one on reset.
// This is the version that survives review. It has the cntMinor > 0 guard, so it gets "abcde" right,
// and it gets sample 1 right too. What it loses is any answer whose optimal window has to reach back
// across a reset to reuse the minor character that reset threw away. See the separator in main().
class SolutionWrongNoCarry {
public:
    int largestVariance(string s) {
        int best = 0;
        for (int a = 0; a < 26; ++a)
            for (int b = 0; b < 26; ++b) {
                if (a == b) continue;
                int cntMajor = 0, cntMinor = 0;
                for (char ch : s) {
                    int c = ch - 'a';
                    if (c == a) ++cntMajor;
                    else if (c == b) ++cntMinor;
                    else continue;
                    if (cntMinor > 0) best = max(best, cntMajor - cntMinor);
                    if (cntMinor > cntMajor) { cntMajor = 0; cntMinor = 0; }   // no carry flag
                }
            }
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    // Sample 1: "babbb" has 4 b's and 1 a.
    assert(Solution().largestVariance("aababbb") == 3);
    // Sample 2: no letter repeats, so every substring has variance 0.
    assert(Solution().largestVariance("abcde") == 0);

    // Single character: only one letter present, so max == min and the variance is 0.
    assert(Solution().largestVariance("a") == 0);
    // All the same letter: still one letter present, variance 0. This is the case where "the two
    // characters may or may not be the same" bites: count('a') - count('a') = 0.
    assert(Solution().largestVariance("aaaaaaa") == 0);
    // Two letters, maximally lopsided.
    assert(Solution().largestVariance("abbbbbb") == 5);
    // A third letter in the middle is inert for the (a,b) difference but does not block the window.
    assert(Solution().largestVariance("abzzzbb") == 2);

    // Separator for WRONG B, the "forgot the carry" bug: "baaa". The best substring is the whole
    // string, 3 a's and 1 b, variance 2. Walking the pair (major=a, minor=b): the leading 'b' makes
    // cntMinor(1) > cntMajor(0), so Kadane resets. From then on cntMinor stays 0 for the rest of the
    // string, so the guarded version never records anything and answers 0. The correct version knows
    // it discarded a 'b' and scores cntMajor - 1 = 2.
    // Neither sample exposes this: in "aababbb" the winning window sits after the last reset and needs
    // no carry, and "abcde" has no repeats at all.
    {
        string s = "baaa";
        assert(Solution().largestVariance(s) == 2);
        assert(SolutionBrute().largestVariance(s) == 2);
        assert(SolutionWrongNoCarry().largestVariance(s) == 0);
        assert(SolutionWrongNoCarry().largestVariance("aababbb") == 3);   // passes sample 1
        assert(SolutionWrongNoCarry().largestVariance("abcde") == 0);     // passes sample 2
    }
    // WRONG A is already separated by sample 2, so it gets no constructed case, only the record.
    {
        assert(SolutionWrongPlainKadane().largestVariance("aababbb") == 3);  // passes sample 1
        assert(SolutionWrongPlainKadane().largestVariance("abcde") == 1);    // sample 2 catches it
        assert(Solution().largestVariance("abcde") == 0);
    }

    // Exhaustive check against brute force over every string of length <= 9 on a 3-letter alphabet.
    // This is where the carry bookkeeping either holds up or does not.
    {
        for (int len = 1; len <= 9; ++len) {
            long long total = 1;
            for (int i = 0; i < len; ++i) total *= 3;
            for (long long p = 0; p < total; ++p) {
                long long q = p;
                string t;
                for (int i = 0; i < len; ++i) { t += char('a' + q % 3); q /= 3; }
                assert(Solution().largestVariance(t) == SolutionBrute().largestVariance(t));
            }
        }
    }
    // Random longer strings on a 4-letter alphabet, also against brute force.
    {
        mt19937 rng(2272);
        for (int trial = 0; trial < 300; ++trial) {
            int len = 1 + rng() % 80;
            string t;
            for (int i = 0; i < len; ++i) t += char('a' + rng() % 4);
            assert(Solution().largestVariance(t) == SolutionBrute().largestVariance(t));
        }
    }

    // Stress at the stated limit: n = 1e4. The O(26*26*n) loop is ~6.8e6 steps; the O(26*n^2) brute
    // force would be ~1.3e9 and is deliberately not run here.
    {
        // 9999 a's with a single b at the front: the whole string is optimal, variance 9998.
        string s = "b" + string(9999, 'a');
        assert((int)s.size() == 10000);
        assert(Solution().largestVariance(s) == 9998);
        // The same string is a scaled-up "baaa", so the carry-less version still reports 0.
        assert(SolutionWrongNoCarry().largestVariance(s) == 0);
    }
    {
        // All 26 letters cycling: every letter has the same total count, and any window can be at
        // most one ahead of another letter it contains.
        string s;
        for (int i = 0; i < 10000; ++i) s += char('a' + i % 26);
        assert(Solution().largestVariance(s) == 1);
    }
    {
        // Alternating two letters at the limit: counts stay within 1 of each other everywhere.
        string s;
        for (int i = 0; i < 10000; ++i) s += (i % 2 ? 'b' : 'a');
        assert(Solution().largestVariance(s) == 1);
    }
    {
        // A single letter repeated 1e4 times: only one letter is ever present, so the answer is 0
        // and the 26*26 pair loop must skip every pair on the frequency check.
        string s(10000, 'q');
        assert(Solution().largestVariance(s) == 0);
    }

    puts("substring-with-largest-variance: ok");
}
#endif
