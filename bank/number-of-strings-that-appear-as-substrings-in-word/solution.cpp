// number-of-strings-that-appear-as-substrings-in-word | LC 1967 | Easy | https://leetcode.com/problems/number-of-strings-that-appear-as-substrings-in-word/
// Approaches: 1) string::find per pattern O(k * n * m)  <- primary  2) KMP per pattern O(k * (n + m))
// C++ only: `pattern in word` is the same one-liner everywhere.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: ask the library. Time O(k * n * m) worst case, Space O(1). PRIMARY.
// Constraints are tiny (patterns.length <= 100, |patterns[i]| <= 100, |word| <= 100), so the
// naive substring scan is at most 1e6 character comparisons. Reaching for KMP here is showing off.
// The one thing to get right: `find` returns string::npos, not -1 or a bool.
class Solution {
public:
    int numOfStrings(vector<string>& patterns, string word) {
        int count = 0;
        for (const string& p : patterns)
            if (word.find(p) != string::npos) ++count;
        return count;
    }
};

// ===== Approach 2: KMP per pattern. Time O(k * (n + m)), Space O(m). What you write if n grows.
// The prefix function pi[i] = length of the longest proper prefix of p[0..i] that is also a suffix.
// On a mismatch you slide the pattern to that border instead of restarting, so the text pointer
// never backs up. Only this version stays linear on adversarial input like word = "aaaa...ab".
class SolutionKMP {
public:
    int numOfStrings(vector<string>& patterns, string word) {
        int count = 0;
        for (const string& p : patterns)
            if (contains(word, p)) ++count;
        return count;
    }

private:
    static bool contains(const string& text, const string& pat) {
        if (pat.empty()) return true;
        if (pat.size() > text.size()) return false;
        vector<int> pi(pat.size(), 0);
        for (size_t i = 1; i < pat.size(); ++i) {
            int j = pi[i - 1];
            while (j > 0 && pat[i] != pat[j]) j = pi[j - 1];
            if (pat[i] == pat[j]) ++j;
            pi[i] = j;
        }
        int j = 0;
        for (char c : text) {
            while (j > 0 && c != pat[j]) j = pi[j - 1];
            if (c == pat[j]) ++j;
            if (j == (int)pat.size()) return true;
        }
        return false;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<string> patterns, string word, int want) {
    assert(Solution().numOfStrings(patterns, word) == want);
    assert(SolutionKMP().numOfStrings(patterns, word) == want);
}
int main() {
    check({"a", "abc", "bc", "d"}, "abc", 3);          // sample 1
    check({"a", "b", "c"}, "aaaaabbbbb", 2);           // sample 2: 'c' is absent
    check({"a", "a", "a"}, "ab", 3);                   // sample 3: duplicates each count
    check({"xyz"}, "ab", 0);                           // nothing matches
    check({"ab"}, "ab", 1);                            // pattern equals the whole word
    check({"abc"}, "ab", 0);                           // pattern longer than the word
    check({"aab", "aaa"}, "aaab", 2);                  // overlapping prefixes, the KMP failure case
    {                                                  // limits: 100 patterns of length 100
        string word(100, 'a');
        word[99] = 'b';
        vector<string> patterns(100, string(99, 'a'));
        patterns[0] = string(100, 'a');                 // 100 a's: not in "aaa...ab"
        check(patterns, word, 99);
    }
    puts("number-of-strings-that-appear-as-substrings-in-word: ok");
}
#endif
