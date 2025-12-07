// is-subsequence | LC 392 | Easy | https://leetcode.com/problems/is-subsequence/
// Approaches: 1) two pointers, greedy match O(|s| + |t|)  <- primary
//             2) follow-up: preprocess t into a next-occurrence table, then O(|s|) per query
//             3) LCS-style DP O(|s| * |t|), the answer the "Dynamic Programming" tag baits you into
// C++ only: pointer walk, nothing language specific.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two pointers. Time O(|s| + |t|), Space O(1). PRIMARY.
// Walk t once; every time it shows the character s wants next, take it. Greedy is optimal here:
// matching s[i] at the EARLIEST possible position in t leaves the longest possible suffix of t for
// the rest of s, so if any embedding exists this one finds it. No backtracking is ever needed.
class Solution {
public:
    bool isSubsequence(string s, string t) {
        size_t i = 0;
        for (size_t j = 0; j < t.size() && i < s.size(); ++j)
            if (s[i] == t[j]) ++i;
        return i == s.size();
    }
};

// ===== Approach 2: the stated follow-up. k >= 1e9 queries s1..sk against one fixed t.
// Preprocess: Time O(26 * |t|), Space O(26 * |t|). Each query: Time O(|s|), independent of |t|.
// nxt[j][c] = the smallest index >= j where c occurs in t, or |t| if there is none. Built right to
// left. A query then hops straight to each next needed character instead of scanning past the
// characters it does not want, so re-reading all of t per query (approach 1's cost, 1e9 * |t|) is
// gone. binary search over per-character position lists is the same idea at O(|s| log |t|) with
// O(|t|) memory instead of O(26|t|); pick by which resource is tight.
class SolutionManyQueries {
public:
    explicit SolutionManyQueries(const string& t) : n_((int)t.size()), nxt_(n_ + 1, array<int, 26>{}) {
        nxt_[n_].fill(n_);                              // past the end: nothing found
        for (int j = n_ - 1; j >= 0; --j) {
            nxt_[j] = nxt_[j + 1];
            nxt_[j][t[j] - 'a'] = j;                    // t[j] itself is reachable at j
        }
    }

    bool isSubsequence(const string& s) const {
        int j = 0;
        for (char c : s) {
            j = nxt_[j][c - 'a'];
            if (j == n_) return false;                  // that character never appears again
            ++j;                                        // consume it
        }
        return true;
    }

private:
    int n_;
    vector<array<int, 26>> nxt_;
};

// ===== Approach 3: LCS DP. Time O(|s| * |t|), Space O(|t|).
// s is a subsequence of t iff LCS(s, t) == |s|. Correct, 100 * 1e4 = 1e6 cells so it passes, and
// it is pure waste here. Kept because the DP tag on this problem sends people straight to it, and
// because it IS the right tool the moment you allow edits or ask how many characters are missing.
class SolutionDP {
public:
    bool isSubsequence(string s, string t) {
        int m = (int)s.size(), n = (int)t.size();
        vector<int> prev(n + 1, 0), cur(n + 1, 0);
        for (int i = 1; i <= m; ++i) {
            cur[0] = 0;
            for (int j = 1; j <= n; ++j)
                cur[j] = (s[i - 1] == t[j - 1]) ? prev[j - 1] + 1 : max(prev[j], cur[j - 1]);
            swap(prev, cur);
        }
        return prev[n] == m;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(const string& s, const string& t, bool want) {
    assert(Solution().isSubsequence(s, t) == want);
    assert(SolutionDP().isSubsequence(s, t) == want);
    assert(SolutionManyQueries(t).isSubsequence(s) == want);
}

int main() {
    check("abc", "ahbgdc", true);            // sample 1
    check("axc", "ahbgdc", false);           // sample 2
    check("", "", true);                     // both empty: the empty string is a subsequence
    check("", "ahbgdc", true);               // empty s, stated lower bound 0
    check("a", "", false);                   // empty t cannot contain anything
    check("abc", "abc", true);               // equal strings
    check("abc", "ab", false);               // s longer than t
    check("aaa", "aa", false);               // repeats: counts must be respected
    check("aab", "aXaXb", true);             // repeats spread out
    check("ba", "ab", false);                // right characters, wrong order
    check("acb", "abcabc", true);            // greedy takes a@0, c@2, b@4; a lazier match fails

    {   // 100-char s inside a 1e4-char t, the stated limits, matching only at the very end
        string t(9900, 'x');
        t += string(100, 'y');
        string s(100, 'y');
        check(s, t, true);
        check(s + "y", t, false);            // 101 y's, one too many
    }
    {   // the follow-up shape: build the table once, answer many queries against it
        string t = "abcdeabcdeabcde";
        SolutionManyQueries q(t);
        mt19937 rng(392);
        for (int trial = 0; trial < 2000; ++trial) {
            int len = (int)(rng() % 8);
            string s;
            for (int i = 0; i < len; ++i) s += char('a' + rng() % 6);   // 'f' never occurs in t
            assert(q.isSubsequence(s) == Solution().isSubsequence(s, t));
        }
    }
    {   // random cross-check of all three, including many near-misses
        mt19937 rng(2392);
        for (int trial = 0; trial < 1000; ++trial) {
            int n = 1 + (int)(rng() % 30);
            string t;
            for (int i = 0; i < n; ++i) t += char('a' + rng() % 3);
            string s;
            for (char c : t) if (rng() % 2) s += c;                     // a real subsequence
            check(s, t, true);
            if (!s.empty()) {                                           // corrupt it
                string bad = s;
                bad[rng() % bad.size()] = 'z';                          // 'z' is not in t
                check(bad, t, false);
            }
        }
    }
    puts("is-subsequence: ok");
}
#endif
