// merge-strings-alternately | LC 1768 | Easy | https://leetcode.com/problems/merge-strings-alternately/
// Approaches: 1) zip the common prefix, then append the leftover tail O(n+m)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two pointers over the common length, then one tail. Time O(n+m), Space O(1) extra.
// PRIMARY. word1 goes first at every step, so the loop bound is min(|w1|, |w2|) and exactly one of
// the two appends after it does anything.
class Solution {
public:
    string mergeAlternately(string word1, string word2) {
        string out;
        out.reserve(word1.size() + word2.size());
        size_t i = 0, common = min(word1.size(), word2.size());
        for (; i < common; ++i) {
            out += word1[i];
            out += word2[i];
        }
        out.append(word1, i, string::npos);               // at most one of these is non-empty
        out.append(word2, i, string::npos);
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    assert(Solution().mergeAlternately("abc", "pqr") == "apbqcr");        // sample 1, equal lengths
    assert(Solution().mergeAlternately("ab", "pqrs") == "apbqrs");        // sample 2, word2 longer
    assert(Solution().mergeAlternately("abcd", "pq") == "apbqcd");        // sample 3, word1 longer
    assert(Solution().mergeAlternately("a", "b") == "ab");                // shortest legal input
    assert(Solution().mergeAlternately("a", "bcdef") == "abcdef");        // tail dominates
    assert(Solution().mergeAlternately("abcde", "f") == "afbcde");        // tail from word1
    {                                                                     // both at the 100 limit
        string a(100, 'x'), b(100, 'y');
        string want;
        for (int i = 0; i < 100; ++i) { want += 'x'; want += 'y'; }
        assert(Solution().mergeAlternately(a, b) == want);
    }
    puts("merge-strings-alternately: ok");
}
#endif
