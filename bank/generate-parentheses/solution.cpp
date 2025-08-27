// generate-parentheses | LC 22 | Medium | https://leetcode.com/problems/generate-parentheses/
// Approaches: 1) backtracking with the open/close counters <- primary  2) DP by first-pair split
// The count of answers is Catalan(n); at n = 8 that is 1430, so any correct enumeration is fast.
// The lesson is pruning: never emit a prefix that cannot be completed.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: backtracking. Time O(4^n / sqrt(n)) = O(Catalan(n) * n), Space O(n) stack. PRIMARY.
// Two invariants do all the work: open '(' only while open < n, close ')' only while close < open.
// Every leaf is a valid string, so nothing is generated and then thrown away.
class Solution {
public:
    vector<string> generateParenthesis(int n) {
        vector<string> out;
        string cur;
        cur.reserve(2 * n);
        go(n, 0, 0, cur, out);
        return out;
    }
private:
    void go(int n, int open, int close, string& cur, vector<string>& out) {
        if ((int)cur.size() == 2 * n) { out.push_back(cur); return; }
        if (open < n) {
            cur.push_back('(');
            go(n, open + 1, close, cur, out);
            cur.pop_back();
        }
        if (close < open) {                    // a ')' with no matching '(' can never be fixed later
            cur.push_back(')');
            go(n, open, close + 1, cur, out);
            cur.pop_back();
        }
    }
};

// ===== Approach 2: DP on the split at the first pair. Time O(Catalan(n) * n), Space O(Catalan(n) * n).
// Every valid string is uniquely "(" + A + ")" + B where A uses i pairs and B uses n-1-i. Combining
// dp[i] with dp[n-1-i] over all i builds dp[n] with no recursion over characters.
class SolutionDP {
public:
    vector<string> generateParenthesis(int n) {
        vector<vector<string>> dp(n + 1);
        dp[0] = {""};
        for (int k = 1; k <= n; ++k)
            for (int i = 0; i < k; ++i)
                for (const string& a : dp[i])
                    for (const string& b : dp[k - 1 - i])
                        dp[k].push_back("(" + a + ")" + b);
        return dp[n];
    }
};

// ===== Approach 3: generate all 2^(2n) strings, keep the balanced ones. Time O(2^(2n) * n).
// Kept only to show what the pruning removes: at n = 8 this is 65536 strings for 1430 answers.
class SolutionBrute {
public:
    vector<string> generateParenthesis(int n) {
        vector<string> out;
        for (int mask = 0; mask < (1 << (2 * n)); ++mask) {
            string s(2 * n, '(');
            for (int i = 0; i < 2 * n; ++i)
                if (mask >> i & 1) s[i] = ')';
            if (valid(s)) out.push_back(s);
        }
        return out;
    }
private:
    static bool valid(const string& s) {
        int bal = 0;
        for (char c : s) {
            bal += c == '(' ? 1 : -1;
            if (bal < 0) return false;
        }
        return bal == 0;
    }
};

#ifndef LEETCODE_SUBMIT
static vector<string> sorted_of(vector<string> v) { sort(v.begin(), v.end()); return v; }
static void check(int n, vector<string> want) {                // output order is unspecified
    sort(want.begin(), want.end());
    assert(sorted_of(Solution().generateParenthesis(n)) == want);
    assert(sorted_of(SolutionDP().generateParenthesis(n)) == want);
    assert(sorted_of(SolutionBrute().generateParenthesis(n)) == want);
}
int main() {
    check(3, {"((()))", "(()())", "(())()", "()(())", "()()()"});   // sample 1
    check(1, {"()"});                                              // sample 2, n at the lower bound
    check(2, {"(())", "()()"});
    {                                                              // n at the stated limit
        auto got = Solution().generateParenthesis(8);
        assert(got.size() == 1430);                                // Catalan(8)
        assert(sorted_of(got) == sorted_of(SolutionDP().generateParenthesis(8)));
        set<string> uniq(got.begin(), got.end());
        assert(uniq.size() == got.size());                         // no duplicates
        for (auto& s : got) {
            assert(s.size() == 16);
            int bal = 0;
            for (char c : s) { bal += c == '(' ? 1 : -1; assert(bal >= 0); }
            assert(bal == 0);
        }
    }
    puts("generate-parentheses: ok");
}
#endif
