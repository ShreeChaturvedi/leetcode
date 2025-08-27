// letter-combinations-of-a-phone-number | LC 17 | Medium | https://leetcode.com/problems/letter-combinations-of-a-phone-number/
// Approaches: 1) backtracking O(4^n * n) <- primary  2) iterative cartesian product
#include <bits/stdc++.h>
using namespace std;

static const char* kPad[10] = {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};

// ===== Approach 1: backtracking. Time O(4^n * n), Space O(n) of recursion. PRIMARY.
// n = digits.size() <= 4, so at most 4^4 = 256 strings. The only trap is the empty input: the
// answer is [] and not [""], so the early return has to come before the recursion.
class Solution {
public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};
        vector<string> out;
        string cur;
        cur.reserve(digits.size());
        function<void(size_t)> go = [&](size_t i) {
            if (i == digits.size()) { out.push_back(cur); return; }
            for (const char* p = kPad[digits[i] - '0']; *p; ++p) {
                cur.push_back(*p);
                go(i + 1);
                cur.pop_back();                          // undo, the whole of backtracking
            }
        };
        go(0);
        return out;
    }
};

// ===== Approach 2: iterative. Time O(4^n * n), Space O(4^n) for the frontier.
// Grow the result set one digit at a time: every partial string is re-emitted once per letter of
// the next digit. Same work, no call stack, and it makes the "cartesian product" shape explicit.
class SolutionIter {
public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};
        vector<string> out{""};
        for (char d : digits) {
            vector<string> next;
            next.reserve(out.size() * 4);
            for (const string& s : out)
                for (const char* p = kPad[d - '0']; *p; ++p) next.push_back(s + *p);
            out.swap(next);
        }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(string digits, vector<string> want) {
    sort(want.begin(), want.end());                      // output order is not specified
    for (auto got : {Solution().letterCombinations(digits),
                     SolutionIter().letterCombinations(digits)}) {
        sort(got.begin(), got.end());
        assert(got == want);
    }
}
int main() {
    check("23", {"ad", "ae", "af", "bd", "be", "bf", "cd", "ce", "cf"});   // sample 1
    check("", {});                                       // sample 2: empty in, empty out, NOT {""}
    check("2", {"a", "b", "c"});                         // sample 3
    check("7", {"p", "q", "r", "s"});                    // 4-letter digit
    check("9", {"w", "x", "y", "z"});                    // the other 4-letter digit
    check("22", {"aa", "ab", "ac", "ba", "bb", "bc", "ca", "cb", "cc"});   // repeated digit
    {                                                    // n at the stated limit: 4 * 4 * 4 * 4
        auto got = Solution().letterCombinations("7979");
        assert(got.size() == 256);
        set<string> uniq(got.begin(), got.end());
        assert(uniq.size() == 256);                      // no duplicates
        for (auto& s : got) assert(s.size() == 4);
        assert(uniq.count("pwpw") && uniq.count("szsz"));
    }
    puts("letter-combinations-of-a-phone-number: ok");
}
#endif
