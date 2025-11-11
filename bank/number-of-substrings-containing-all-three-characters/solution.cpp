// number-of-substrings-containing-all-three-characters | LC 1358 | Medium | https://leetcode.com/problems/number-of-substrings-containing-all-three-characters/
// Approaches: 1) brute force over every substring O(n^2)  2) last-seen positions O(n)  <- primary
//             3) shrinking sliding window O(n)
// C++ only: all three are index arithmetic, identical in any language.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: for each right end, count the valid left ends. Time O(n), Space O(1). PRIMARY.
// A substring ending at j is valid iff it starts at or before min(last['a'], last['b'], last['c']).
// Those starts are 0..min, so there are min+1 of them. Keeping last as 1-based (0 = "not seen yet")
// makes the "some character is still missing" case fall out: min is 0 and the term contributes 0.
class Solution {
public:
    int numberOfSubstrings(string s) {
        int last[3] = {0, 0, 0};                    // 1-based index of the most recent a / b / c
        long long ans = 0;
        for (int j = 0; j < (int)s.size(); ++j) {
            last[s[j] - 'a'] = j + 1;
            ans += min({last[0], last[1], last[2]});
        }
        return (int)ans;
    }
};

// ===== Approach 3: sliding window. Shrink from the left while the window still has all three;
// every remaining start is then also valid, so add l. Time O(n), Space O(1).
// Same count, arrived at by maintaining counts instead of positions.
class SolutionWindow {
public:
    int numberOfSubstrings(string s) {
        int cnt[3] = {0, 0, 0};
        long long ans = 0;
        int l = 0;
        for (int r = 0; r < (int)s.size(); ++r) {
            ++cnt[s[r] - 'a'];
            while (cnt[0] && cnt[1] && cnt[2]) --cnt[s[l++] - 'a'];
            ans += l;                               // l is now the number of valid starts for this r
        }
        return (int)ans;
    }
};

// ===== Approach 1: every substring, with running counts. Time O(n^2), Space O(1).
// Only good as an oracle; n goes to 5*10^4 on the judge.
class SolutionBrute {
public:
    int numberOfSubstrings(string s) {
        int n = (int)s.size();
        long long ans = 0;
        for (int i = 0; i < n; ++i) {
            int cnt[3] = {0, 0, 0};
            for (int j = i; j < n; ++j) {
                ++cnt[s[j] - 'a'];
                if (cnt[0] && cnt[1] && cnt[2]) ans += n - j, j = n;   // all later j are valid too
            }
        }
        return (int)ans;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(const string& s, int want) {
    assert(Solution().numberOfSubstrings(s) == want);
    assert(SolutionWindow().numberOfSubstrings(s) == want);
    assert(SolutionBrute().numberOfSubstrings(s) == want);
}

int main() {
    check("abcabc", 10);                            // sample 1
    check("aaacb", 3);                              // sample 2, the missing chars arrive late
    check("abc", 1);                                // sample 3, minimum length
    check("aaa", 0);                                // no b, no c: nothing counts
    check("aabbcc", 4);                             // first valid substring is not a prefix of length 3
    check("cccccc", 0);                             // one character only
    check("cba", 1);                                // reverse order still works
    {                                               // randomised cross-check of all three
        mt19937 rng(1358);
        for (int t = 0; t < 400; ++t) {
            int n = (int)(rng() % 12) + 3;
            string s(n, 'a');
            for (char& c : s) c = char('a' + rng() % 3);
            int a = Solution().numberOfSubstrings(s);
            assert(a == SolutionWindow().numberOfSubstrings(s));
            assert(a == SolutionBrute().numberOfSubstrings(s));
        }
    }
    {                                               // 5*10^4, the stated limit: "abcabc..."
        int n = 50000;                              // n divisible by 3
        string big(n, 'a');
        for (int i = 0; i < n; ++i) big[i] = char('a' + i % 3);
        // valid substrings ending at j (0-based) number j-1 for j >= 2, so the total is sum_{j=2}^{n-1}(j-1)
        long long want = (long long)(n - 2) * (n - 1) / 2;
        assert(Solution().numberOfSubstrings(big) == (int)want);
        assert(SolutionWindow().numberOfSubstrings(big) == (int)want);
    }
    puts("number-of-substrings-containing-all-three-characters: ok");
}
#endif
