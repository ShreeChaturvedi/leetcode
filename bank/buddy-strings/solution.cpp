// buddy-strings | LC 859 | Easy | https://leetcode.com/problems/buddy-strings/
// Approaches: 1) collect the mismatch positions, O(n) time O(1) space  <- primary
//             2) try every swap, O(n^2), kept as the oracle the one-pass rule is checked against
// The swap is mandatory: you must pick i != j and swap. So s == goal is NOT automatically true, it
// needs a repeated letter to swap with itself harmlessly. Otherwise exactly two positions may
// differ and they must be each other's mirror.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: mismatch positions. Time O(n), Space O(1). PRIMARY.
// Three facts decide it:
//   - different lengths: no swap changes a length, so false.
//   - s == goal: a swap always changes the string unless the two swapped letters are equal, so the
//     answer is "does some letter appear at least twice".
//   - otherwise: a single swap can repair at most two positions, so the mismatch count must be
//     exactly 2, at positions i < j, and repairing needs s[i] == goal[j] && s[j] == goal[i].
// A mismatch count of 1 is impossible to repair (a swap moves two letters), and so is 3 or more.
class Solution {
public:
    bool buddyStrings(string s, string goal) {
        if (s.size() != goal.size()) return false;
        if (s == goal) {
            int seen[26] = {};
            for (char c : s) if (++seen[c - 'a'] == 2) return true;
            return false;
        }
        int i = -1, j = -1;
        for (int k = 0; k < (int)s.size(); ++k) {
            if (s[k] == goal[k]) continue;
            if (i < 0) i = k;
            else if (j < 0) j = k;
            else return false;                 // a third mismatch, one swap cannot fix it
        }
        return j >= 0 && s[i] == goal[j] && s[j] == goal[i];
    }
};

// ===== Approach 2: try all C(n,2) swaps. Time O(n^3) as written, Space O(n). Oracle only.
// This is the definition transcribed literally. It exists so the O(n) rule above can be checked
// exhaustively on short alphabets rather than argued about.
class SolutionBrute {
public:
    bool buddyStrings(string s, string goal) {
        if (s.size() != goal.size()) return false;
        int n = (int)s.size();
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j) {
                string t = s;
                swap(t[i], t[j]);
                if (t == goal) return true;
            }
        return false;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(string s, string goal, bool want) {
    assert(Solution().buddyStrings(s, goal) == want);
    assert(SolutionBrute().buddyStrings(s, goal) == want);
}
int main() {
    check("ab", "ba", true);            // sample 1
    check("ab", "ab", false);           // sample 2: equal but no repeated letter, swap must happen
    check("aa", "aa", true);            // sample 3: swap the two 'a's, string unchanged
    check("a", "a", false);             // n == 1, no valid pair of indices at all
    check("a", "aa", false);            // length mismatch
    check("abcd", "abcd", false);       // all distinct, any swap breaks it
    check("abac", "abad", false);       // exactly one mismatch: unrepairable
    check("abcaa", "abcbb", false);     // two mismatches but not mirrored: a,a vs b,b
    check("abcd", "badc", false);       // four mismatches, needs two swaps
    check("aaaaaaabc", "aaaaaaacb", true);
    check("", "", false);               // degenerate (outside the 1 <= n bound, still must not crash)
    {   // exhaustive over a 3-letter alphabet, lengths 1..5, both directions
        vector<string> words;
        for (int len = 1; len <= 5; ++len) {
            int total = 1;
            for (int k = 0; k < len; ++k) total *= 3;
            for (int m = 0; m < total; ++m) {
                string w(len, 'a');
                int x = m;
                for (int k = 0; k < len; ++k) { w[k] = char('a' + x % 3); x /= 3; }
                words.push_back(w);
            }
        }
        mt19937 rng(859);
        for (int trial = 0; trial < 20000; ++trial) {
            const string& a = words[rng() % words.size()];
            const string& b = words[rng() % words.size()];
            assert(Solution().buddyStrings(a, b) == SolutionBrute().buddyStrings(a, b));
        }
    }
    {   // n at the stated limit, 2e4: identical strings with a repeat, then a single mirrored swap
        string s(20000, 'z');
        assert(Solution().buddyStrings(s, s) == true);
        string g = s;
        g[0] = 'a'; g[19999] = 'b';
        string t = s;
        t[0] = 'b'; t[19999] = 'a';
        assert(Solution().buddyStrings(t, g) == true);
        g[19999] = 'c';                 // now t[0]='b',t[19999]='a' vs 'a','c': not mirrored
        assert(Solution().buddyStrings(t, g) == false);
    }
    puts("buddy-strings: ok");
}
#endif
