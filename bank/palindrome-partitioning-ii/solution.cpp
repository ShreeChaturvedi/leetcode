// palindrome-partitioning-ii | LC 132 | Hard | https://leetcode.com/problems/palindrome-partitioning-ii/
// Approaches: 1) expand around each center, relaxing a 1-D cut array. O(n^2) time, O(n) space  <- primary
//             2) explicit isPal[i][j] table then a cut DP. O(n^2) time, O(n^2) space, the readable version.
//             3) exponential brute force over every partition, the test oracle for small n.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: expand around center. Time O(n^2), Space O(n). PRIMARY.
// cut[i] = minimum cuts for the prefix of length i, with cut[0] = -1 so that "the whole prefix is
// one palindrome" costs 0 cuts rather than 1. Seed cut[i] = i-1, the worst case of splitting every
// character. Then for every center grow outward while s[l] == s[r]: s[l..r] is a palindrome, so the
// prefix of length r+1 can be cut at l, giving cut[l] + 1.
// The point of doing it center-first is that the palindrome check is free (it is the loop condition),
// so no O(n^2) boolean table is ever built.
class Solution {
public:
    int minCut(string s) {
        int n = s.size();
        if (n == 0) return 0;
        vector<int> cut(n + 1);
        for (int i = 0; i <= n; ++i) cut[i] = i - 1;
        for (int c = 0; c < n; ++c) {
            for (int l = c, r = c; l >= 0 && r < n && s[l] == s[r]; --l, ++r)          // odd length
                cut[r + 1] = min(cut[r + 1], cut[l] + 1);
            for (int l = c, r = c + 1; l >= 0 && r < n && s[l] == s[r]; --l, ++r)      // even length
                cut[r + 1] = min(cut[r + 1], cut[l] + 1);
        }
        return cut[n];
    }
};

// ===== Approach 2: palindrome table then cut DP. Time O(n^2), Space O(n^2).
// isPal[i][j] built by increasing length: s[i..j] is a palindrome when s[i]==s[j] and the inside is
// one. Then dp[j] = 0 if s[0..j] is itself a palindrome, else min over i of dp[i-1]+1.
// Same complexity, 4*10^6 bools at the n = 2000 limit, kept because the recurrence is easier to see.
class SolutionTable {
public:
    int minCut(string s) {
        int n = s.size();
        if (n == 0) return 0;
        vector<vector<char>> isPal(n, vector<char>(n, 0));
        for (int i = 0; i < n; ++i) isPal[i][i] = 1;
        for (int len = 2; len <= n; ++len)
            for (int i = 0, j = len - 1; j < n; ++i, ++j)
                isPal[i][j] = (s[i] == s[j]) && (len == 2 || isPal[i + 1][j - 1]);
        vector<int> dp(n, INT_MAX);
        for (int j = 0; j < n; ++j) {
            if (isPal[0][j]) { dp[j] = 0; continue; }
            for (int i = 1; i <= j; ++i)
                if (isPal[i][j]) dp[j] = min(dp[j], dp[i - 1] + 1);
        }
        return dp[n - 1];
    }
};

// ===== Approach 3: brute force over every cut mask. Time O(2^n * n), Space O(n). Test oracle only.
class SolutionBrute {
public:
    int minCut(string s) {
        int n = s.size();
        if (n <= 1) return 0;
        auto pal = [&](int i, int j) {
            while (i < j) if (s[i++] != s[j--]) return false;
            return true;
        };
        int best = n - 1;
        for (int mask = 0; mask < (1 << (n - 1)); ++mask) {     // bit i set = cut after index i
            int cuts = __builtin_popcount(mask), start = 0, ok = 1;
            if (cuts >= best) continue;
            for (int i = 0; i < n - 1 && ok; ++i)
                if (mask >> i & 1) { ok = pal(start, i); start = i + 1; }
            if (ok && pal(start, n - 1)) best = min(best, cuts);
        }
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(const string& s, int want) {
    assert(Solution().minCut(s) == want);
    assert(SolutionTable().minCut(s) == want);
    if (s.size() <= 16) assert(SolutionBrute().minCut(s) == want);
}
int main() {
    check("aab", 1);                     // sample 1
    check("a", 0);                       // sample 2, single character
    check("ab", 1);                      // sample 3, nothing joins
    check("aa", 0);                      // already a palindrome, cut[0] = -1 is what makes this 0
    check("abcde", 4);                   // all distinct, the worst case, n-1 cuts
    check("aaaa", 0);                    // all same
    check("abacdc", 1);                  // "aba" + "cdc", two centers of different parity
    check("cabababcbc", 3);              // even and odd centers both matter
    check("aabaa", 0);                   // whole string palindromic, even-length inner run
    check("bb", 0);                      // even palindrome of length 2

    {   // random small strings against the exponential oracle
        mt19937 rng(132);
        for (int t = 0; t < 400; ++t) {
            int n = 1 + (int)(rng() % 12);
            string s(n, 'a');
            for (char& ch : s) ch = 'a' + (char)(rng() % 3);
            int want = SolutionBrute().minCut(s);
            assert(Solution().minCut(s) == want);
            assert(SolutionTable().minCut(s) == want);
        }
    }
    {   // n at the stated limit of 2000
        assert(Solution().minCut(string(2000, 'a')) == 0);           // one giant palindrome
        string alt;                                                  // "ababab...", 2000 chars
        for (int i = 0; i < 2000; ++i) alt += (i % 2 ? 'b' : 'a');
        assert(Solution().minCut(alt) == SolutionTable().minCut(alt));
        string rnd(2000, 'a');                                       // random over 3 letters
        mt19937 rng(9);
        for (char& ch : rnd) ch = 'a' + (char)(rng() % 3);
        assert(Solution().minCut(rnd) == SolutionTable().minCut(rnd));
        string half(1000, 'x');                                      // palindrome of length 2000
        string full = half + string(half.rbegin(), half.rend());
        assert(Solution().minCut(full) == 0);
    }
    puts("palindrome-partitioning-ii: ok");
}
#endif
