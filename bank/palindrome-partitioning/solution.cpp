// palindrome-partitioning | LC 131 | Medium | https://leetcode.com/problems/palindrome-partitioning/
// Approaches: 1) backtracking, check each candidate cut with two pointers  2) same backtracking over a
//             precomputed isPal[i][j] DP table  <- primary
// C++ only: the recursion is the same in every language.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: backtracking + O(n^2) palindrome table. Time O(n * 2^n) output-bound, Space O(n^2).
// PRIMARY. The search tree is unavoidable (there can be 2^(n-1) partitions), so the only thing worth
// optimizing is the test at each node: the table makes "is s[i..j] a palindrome" O(1) instead of O(n).
// Table recurrence: s[i..j] is a palindrome iff s[i] == s[j] and the inside s[i+1..j-1] is one, so
// fill by increasing length (or decreasing i, as here).
class Solution {
public:
    vector<vector<string>> partition(string s) {
        int n = s.size();
        vector<vector<char>> isPal(n, vector<char>(n, 0));
        for (int i = n - 1; i >= 0; --i)
            for (int j = i; j < n; ++j)
                isPal[i][j] = s[i] == s[j] && (j - i < 2 || isPal[i + 1][j - 1]);

        vector<vector<string>> out;
        vector<string> cur;
        function<void(int)> dfs = [&](int start) {
            if (start == n) { out.push_back(cur); return; }
            for (int end = start; end < n; ++end) {
                if (!isPal[start][end]) continue;
                cur.push_back(s.substr(start, end - start + 1));
                dfs(end + 1);
                cur.pop_back();                        // undo: the whole of backtracking
            }
        };
        dfs(0);
        return out;
    }
};

// ===== Approach 1: backtracking with an on-the-fly check. Time O(n * 2^n) with an extra O(n) per node,
// Space O(n). No table, so it is the one to write when n is small and you want it on the board fast.
class SolutionNoTable {
public:
    vector<vector<string>> partition(string s) {
        vector<vector<string>> out;
        vector<string> cur;
        int n = s.size();
        auto isPal = [&](int i, int j) {
            while (i < j) if (s[i++] != s[j--]) return false;
            return true;
        };
        function<void(int)> dfs = [&](int start) {
            if (start == n) { out.push_back(cur); return; }
            for (int end = start; end < n; ++end)
                if (isPal(start, end)) {
                    cur.push_back(s.substr(start, end - start + 1));
                    dfs(end + 1);
                    cur.pop_back();
                }
        };
        dfs(0);
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(const string& s, vector<vector<string>> want) {
    sort(want.begin(), want.end());                    // partition order is not specified
    for (auto got : {Solution().partition(s), SolutionNoTable().partition(s)}) {
        sort(got.begin(), got.end());
        assert(got == want);
    }
}
int main() {
    check("aab", {{"a", "a", "b"}, {"aa", "b"}});      // sample 1
    check("a", {{"a"}});                               // sample 2: single character
    check("ab", {{"a", "b"}});                         // no multi-character palindrome exists
    check("aaa", {{"a", "a", "a"}, {"a", "aa"}, {"aa", "a"}, {"aaa"}});
    check("aba", {{"a", "b", "a"}, {"aba"}});          // odd-length palindrome spanning the string
    check("abba", {{"a", "b", "b", "a"}, {"a", "bb", "a"}, {"abba"}});   // even-length center
    check("abc", {{"a", "b", "c"}});
    {                                                  // n at the stated limit: 16 a's, every cut works,
        string s(16, 'a');                             // so the answer is 2^15 partitions
        auto got = Solution().partition(s);
        assert(got.size() == 32768);
        assert(SolutionNoTable().partition(s).size() == 32768);
    }
    {                                                  // n = 16 with no palindrome longer than 1
        string s = "abcdefghijklmnop";
        auto got = Solution().partition(s);
        assert(got.size() == 1 && got[0].size() == 16);
    }
    puts("palindrome-partitioning: ok");
}
#endif
