// first-unique-character-in-a-string | LC 387 | Easy | https://leetcode.com/problems/first-unique-character-in-a-string/
// Approaches: 1) count 26 letters, rescan s for the first count-1  <- primary
//             2) one pass, keep (count, first index) per letter, answer is the min index
// C++ only: Python's Counter is the same two passes with less typing, no new idea.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: frequency array + rescan. Time O(n), Space O(1) (26 ints). PRIMARY.
// Rescanning s (not the count table) is what makes it FIRST: s carries the order, the table does not.
class Solution {
public:
    int firstUniqChar(string s) {
        int cnt[26] = {};
        for (char c : s) ++cnt[c - 'a'];
        for (int i = 0; i < (int)s.size(); ++i)
            if (cnt[s[i] - 'a'] == 1) return i;
        return -1;
    }
};

// ===== Approach 2: single pass over s. Time O(n + 26), Space O(1).
// Stores where each letter first appeared, then takes the smallest index among letters seen once.
// The version to reach for when s is a stream you cannot rewind.
class SolutionOnePass {
public:
    int firstUniqChar(string s) {
        int cnt[26] = {}, first[26];
        fill(begin(first), end(first), -1);
        for (int i = 0; i < (int)s.size(); ++i) {
            int c = s[i] - 'a';
            if (cnt[c]++ == 0) first[c] = i;
        }
        int best = INT_MAX;
        for (int c = 0; c < 26; ++c)
            if (cnt[c] == 1) best = min(best, first[c]);
        return best == INT_MAX ? -1 : best;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(const string& s, int want) {
    assert(Solution().firstUniqChar(s) == want);
    assert(SolutionOnePass().firstUniqChar(s) == want);
}
int main() {
    check("leetcode", 0);                              // sample 1
    check("loveleetcode", 2);                          // sample 2: answer is not index 0
    check("aabb", -1);                                 // sample 3: no unique character
    check("z", 0);                                     // single character
    check("aaaaa", -1);                                // all same
    check("aabbccddeeffg", 12);                        // the unique one is last
    {                                                  // large: 10^5, unique letter at the very end
        string s(99999, 'a');
        s += 'b';
        check(s, 99999);
    }
    {                                                  // large: unique letter at the very front
        string s = "b" + string(99999, 'a');
        check(s, 0);
    }
    puts("first-unique-character-in-a-string: ok");
}
#endif
