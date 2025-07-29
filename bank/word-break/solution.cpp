// word-break | LC 139 | Medium | https://leetcode.com/problems/word-break/
// Approaches: 1) top-down memo  2) bottom-up dp over prefixes  <- primary
// C++ only: the set lookup is a dict lookup anywhere else.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: bottom-up dp over prefixes. Time O(n^2 * L), Space O(n + dict). PRIMARY.
// dp[i] = "s[0..i) is segmentable". dp[i] is true if some split point j has dp[j] true and
// s[j..i) in the dictionary. The inner loop is capped at maxLen because no dictionary word is
// longer than 20 characters, which turns the n^2 into n * 20 in practice.
// Plain recursion without memo is exponential on "aaaa...ab" with dict {a, aa, aaa, ...}.
class Solution {
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        unordered_set<string> dict(wordDict.begin(), wordDict.end());
        size_t maxLen = 0;
        for (const string& w : wordDict) maxLen = max(maxLen, w.size());
        int n = s.size();
        vector<char> dp(n + 1, 0);
        dp[0] = 1;                                          // the empty prefix is segmentable
        for (int i = 1; i <= n; ++i)
            for (int j = i - 1; j >= 0 && i - j <= (int)maxLen; --j)
                if (dp[j] && dict.count(s.substr(j, i - j))) { dp[i] = 1; break; }
        return dp[n];
    }
};

// ===== Approach 1: top-down + memo. Time O(n^2 * L), Space O(n). The derivation.
// memo[i] caches "can s[i..n) be segmented". Same recurrence read from the front.
class SolutionMemo {
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        unordered_set<string> dict(wordDict.begin(), wordDict.end());
        vector<int> memo(s.size() + 1, -1);                 // -1 unknown, 0 no, 1 yes
        return go(s, 0, dict, memo);
    }
private:
    bool go(const string& s, int i, const unordered_set<string>& dict, vector<int>& memo) {
        if (i == (int)s.size()) return true;
        if (memo[i] != -1) return memo[i];
        for (int j = i + 1; j <= (int)s.size(); ++j)
            if (dict.count(s.substr(i, j - i)) && go(s, j, dict, memo)) return memo[i] = 1;
        return memo[i] = 0;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(string s, vector<string> dict, bool want) {
    assert(Solution().wordBreak(s, dict) == want);
    assert(SolutionMemo().wordBreak(s, dict) == want);
}
int main() {
    check("leetcode", {"leet", "code"}, true);              // sample 1
    check("applepenapple", {"apple", "pen"}, true);         // sample 2: words are reusable
    check("catsandog", {"cats", "dog", "sand", "and", "cat"}, false);   // sample 3
    check("a", {"a"}, true);                                // single character
    check("a", {"b"}, false);
    check("cars", {"car", "ca", "rs"}, true);               // greedy longest-first picks "car" and fails
    check("aaaaaaa", {"aaaa", "aaa"}, true);                // 4 + 3, needs both split points
    check("abcd", {"a", "abc", "b", "cd"}, true);           // a + b + cd
    {                                                        // the exponential-blowup case
        string s(150, 'a');
        s += 'b';                                            // never segmentable, forces full search
        vector<string> dict;
        for (int k = 1; k <= 20; ++k) dict.push_back(string(k, 'a'));
        check(s, dict, false);
    }
    {                                                        // n and dict at the stated limits
        string s;
        for (int i = 0; i < 30; ++i) s += "abcdefghij";      // 300 chars
        vector<string> dict{"abcde", "fghij"};
        for (int i = 0; i < 998; ++i) dict.push_back("z" + to_string(i));
        check(s, dict, true);
    }
    puts("word-break: ok");
}
#endif
