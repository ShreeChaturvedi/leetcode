// maximize-active-section-with-trade-i | LC 3499 | Medium | https://leetcode.com/problems/maximize-active-section-with-trade-i/
// Approaches: 1) run-length scan over t = '1' + s + '1', best adjacent zero-run pair  <- primary
// A trade is: blank out one block of '1's that has '0's on both sides, then fill the '0' block
// that this creates. If that block of '1's has length m with zero-runs a and b beside it, the
// count goes ones - m, then + (a + m + b), so the gain is exactly a + b and m drops out. The
// answer is ones(s) + max(a + b) over consecutive zero-runs separated by a single run of '1's.
// The virtual '1' pads at both ends only exist so that a leading or trailing zero-run still
// counts as "surrounded"; they never add to the total.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: one pass, remember the previous zero-run. Time O(n), Space O(1). PRIMARY.
class Solution {
public:
    int maxActiveSectionsAfterTrade(string s) {
        int n = (int)s.size(), ones = 0, best = 0, prevZeroRun = -1;   // -1: no zero-run seen yet
        int i = 0;
        while (i < n) {
            int j = i;
            while (j < n && s[j] == s[i]) ++j;
            int len = j - i;
            if (s[i] == '1') ones += len;
            else {
                // Runs alternate, so if a zero-run came earlier there is exactly one '1'-run
                // between it and this one, and that '1'-run has '0's on both sides: a legal trade.
                // The pads are '1', so a '1'-run touching an end of s is never tradable.
                if (prevZeroRun >= 0) best = max(best, prevZeroRun + len);
                prevZeroRun = len;
            }
            i = j;
        }
        return ones + best;
    }
};

// ===== Approach 2: build t explicitly and collect the runs, then scan zero,one,zero triples.
// Time O(n), Space O(n). Kept because it makes the augmentation rule literal instead of implied.
class SolutionRuns {
public:
    int maxActiveSectionsAfterTrade(string s) {
        string t = "1" + s + "1";
        vector<pair<char, int>> runs;
        for (size_t i = 0; i < t.size();) {
            size_t j = i;
            while (j < t.size() && t[j] == t[i]) ++j;
            runs.push_back({t[i], int(j - i)});
            i = j;
        }
        int ones = 0;
        for (char c : s) ones += c == '1';
        int best = 0;
        for (size_t k = 1; k + 1 < runs.size(); ++k)
            if (runs[k].first == '1' && runs[k - 1].first == '0' && runs[k + 1].first == '0')
                best = max(best, runs[k - 1].second + runs[k + 1].second);
        return ones + best;
    }
};

#ifndef LEETCODE_SUBMIT
// Test-only oracle: literally perform every legal trade on t and count. O(n^2), for cross-checking.
static int bruteMax(const string& s) {
    string t = "1" + s + "1";
    int best = (int)count(s.begin(), s.end(), '1');
    for (int i = 1; i + 1 < (int)t.size(); ++i) {
        if (t[i] != '1' || t[i - 1] != '0') continue;          // start of an interior '1'-run
        int j = i;
        while (j + 1 < (int)t.size() && t[j + 1] == '1') ++j;
        if (t[j + 1] != '0') continue;                         // must be surrounded by '0's
        string u = t;
        for (int k = i; k <= j; ++k) u[k] = '0';               // step 1: blank the '1'-run
        int l = i - 1, r = j + 1;
        while (l > 0 && u[l - 1] == '0') --l;
        while (r + 1 < (int)u.size() && u[r + 1] == '0') ++r;
        for (int k = l; k <= r; ++k) u[k] = '1';               // step 2: fill the merged '0'-run
        best = max(best, (int)count(u.begin() + 1, u.end() - 1, '1'));
        i = j;
    }
    return best;
}
static void check(string s, int want) {
    assert(Solution().maxActiveSectionsAfterTrade(s) == want);
    assert(SolutionRuns().maxActiveSectionsAfterTrade(s) == want);
    assert(bruteMax(s) == want);
}
int main() {
    check("01", 1);              // sample 1: no '1'-block with zeros on both sides, no trade
    check("0100", 4);            // sample 2: pads make the leading '0' tradable, "1111"
    check("1000100", 7);         // sample 3: the lone middle '1' merges runs of 3 and 2
    check("01010", 4);           // sample 4: best is the middle '1', gain 2
    check("1", 1);               // n == 1, all active
    check("0", 0);               // n == 1, all inactive, still no trade
    check("1111", 4);            // no zeros at all
    check("0000", 0);            // no '1'-block to blank out, so nothing to fill
    check("101", 2);             // both '1'-runs touch a pad, so neither is surrounded by '0's
    check("00100", 5);           // symmetric, whole string becomes active
    check("0011000", 7);         // the tradable '1'-block has length 2, gain is still a + b = 5
    check("010010", 5);          // two candidates: gains 1+2=3 and 2+1=3, ones = 2
    for (int n = 1; n <= 14; ++n) {                        // exhaustive vs. the simulator
        for (int mask = 0; mask < (1 << n); ++mask) {
            string s(n, '0');
            for (int b = 0; b < n; ++b) if (mask >> b & 1) s[b] = '1';
            int want = bruteMax(s);
            assert(Solution().maxActiveSectionsAfterTrade(s) == want);
            assert(SolutionRuns().maxActiveSectionsAfterTrade(s) == want);
        }
    }
    {                            // large: 1e5, alternating; ones = 50000, best gain 2
        string s(100000, '0');
        for (int i = 1; i < 100000; i += 2) s[i] = '1';
        assert(Solution().maxActiveSectionsAfterTrade(s) == 50000 + 2);
    }
    {                            // large: one '1' in the middle of 1e5 zeros -> everything active
        string s(100001, '0');
        s[50000] = '1';
        assert(Solution().maxActiveSectionsAfterTrade(s) == 100001);
    }
    puts("maximize-active-section-with-trade-i: ok");
}
#endif
