// rotate-string | LC 796 | Easy | https://leetcode.com/problems/rotate-string/
// Approaches: 1) substring of the doubled string  <- primary  2) KMP, O(n) worst case  3) rotate n times
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: goal is a rotation iff it is a substring of s+s. Time O(n*m) with find(), O(n)
// with a linear matcher. Space O(n). PRIMARY.
// s+s lays every rotation of s end to end: rotation k starts at index k of s+s. The length check is
// not optional; without it "ab" vs "a" would pass, since "a" is a substring of "abab".
class Solution {
public:
    bool rotateString(string s, string goal) {
        return s.size() == goal.size() && (s + s).find(goal) != string::npos;
    }
};

// ===== Approach 2: same idea, KMP for the search. Time O(n), Space O(n).
// std::string::find is a naive scan in libstdc++, so it degrades to O(n*m) on inputs like
// s = "aaaa...ab". n <= 100 here so it never matters, but this is the version that holds up when
// the same trick shows up with n = 10^5.
class SolutionKMP {
public:
    bool rotateString(string s, string goal) {
        if (s.size() != goal.size()) return false;
        if (s.empty()) return true;
        string text = s + s;
        vector<int> fail(goal.size(), 0);                   // fail[i] = longest proper border of goal[0..i]
        for (size_t i = 1, k = 0; i < goal.size(); ++i) {
            while (k > 0 && goal[i] != goal[k]) k = fail[k - 1];
            if (goal[i] == goal[k]) ++k;
            fail[i] = k;
        }
        for (size_t i = 0, k = 0; i < text.size(); ++i) {
            while (k > 0 && text[i] != goal[k]) k = fail[k - 1];
            if (text[i] == goal[k]) ++k;
            if (k == goal.size()) return true;
        }
        return false;
    }
};

// ===== Approach 3: shift one character at a time. Time O(n^2), Space O(n). The derivation.
// Try all n rotations explicitly. Seeing the n rotations spelled out is what suggests concatenating
// s with itself so they all live in one string.
class SolutionBrute {
public:
    bool rotateString(string s, string goal) {
        if (s.size() != goal.size()) return false;
        for (size_t k = 0; k < s.size(); ++k) {
            if (s == goal) return true;
            rotate(s.begin(), s.begin() + 1, s.end());      // shift left by one
        }
        return s == goal;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(const string& s, const string& goal, bool want) {
    assert(Solution().rotateString(s, goal) == want);
    assert(SolutionKMP().rotateString(s, goal) == want);
    assert(SolutionBrute().rotateString(s, goal) == want);
}
int main() {
    check("abcde", "cdeab", true);                     // sample 1
    check("abcde", "abced", false);                    // sample 2, same letters, wrong order
    check("a", "a", true);                             // single char, zero rotation
    check("a", "b", false);
    check("ab", "ba", true);
    check("abc", "abc", true);                         // rotation by 0 counts
    check("aa", "aa", true);                           // all same
    check("abab", "abab", true);                       // periodic, several rotations match
    check("abab", "baba", true);
    check("abcd", "abcde", false);                     // different lengths
    check("abcde", "abcd", false);                     // the substring-without-length-check trap:
                                                       // "abcd" IS inside "abcdeabcde"
    check("aaab", "aaba", true);
    check("aaab", "abaa", true);
    check("aaab", "aaab", true);
    check("aaab", "aabb", false);                      // same length, different multiset
    {                                                  // n at the limit, rotated by 50
        string s;
        for (int i = 0; i < 100; ++i) s += char('a' + i % 26);
        check(s, s.substr(50) + s.substr(0, 50), true);
        check(s, s.substr(50) + s.substr(0, 49) + "z", false);
    }
    {                                                  // the input naive find() struggles with
        string s = string(99, 'a') + "b";
        check(s, "b" + string(99, 'a'), true);
        check(s, string(99, 'a') + "c", false);
    }
    puts("rotate-string: ok");
}
#endif
