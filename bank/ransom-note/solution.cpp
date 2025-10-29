// ransom-note | LC 383 | Easy | https://leetcode.com/problems/ransom-note/
// Approaches: 1) sort both, two pointers O(n log n)  2) 26-slot frequency count O(n)  <- primary
// C++ only: a dict/Counter version is the same algorithm with different spelling.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: count magazine, spend it on the note. Time O(n + m), Space O(1). PRIMARY.
// Both strings are lowercase-only, so the "hash map" is a 26-int array. One pass builds the budget,
// one pass spends it; the first letter that goes negative is the answer. Early-exiting on
// ransomNote.size() > magazine.size() is not needed for correctness but skips the common reject.
class Solution {
public:
    bool canConstruct(string ransomNote, string magazine) {
        if (ransomNote.size() > magazine.size()) return false;
        int cnt[26] = {0};
        for (char c : magazine) ++cnt[c - 'a'];
        for (char c : ransomNote)
            if (--cnt[c - 'a'] < 0) return false;      // spent a letter the magazine never had
        return true;
    }
};

// ===== Approach 1: sort both, walk them together. Time O(n log n + m log m), Space O(1) extra.
// Worth keeping as the "no assumption about the alphabet" version: this one still works if the
// charset is Unicode and a 26-array is not an option. It is strictly slower here.
class SolutionSort {
public:
    bool canConstruct(string ransomNote, string magazine) {
        sort(ransomNote.begin(), ransomNote.end());
        sort(magazine.begin(), magazine.end());
        size_t i = 0, j = 0;
        while (i < ransomNote.size() && j < magazine.size()) {
            if (magazine[j] < ransomNote[i]) ++j;      // magazine letter nobody asked for
            else if (magazine[j] == ransomNote[i]) { ++i; ++j; }
            else return false;                         // note needs a letter already passed
        }
        return i == ransomNote.size();
    }
};

#ifndef LEETCODE_SUBMIT
static void check(string note, string mag, bool want) {
    assert(Solution().canConstruct(note, mag) == want);
    assert(SolutionSort().canConstruct(note, mag) == want);
}
int main() {
    check("a", "b", false);                            // sample 1
    check("aa", "ab", false);                          // sample 2: right letters, not enough of one
    check("aa", "aab", true);                          // sample 3
    check("a", "a", true);                             // exact match, length 1
    check("abc", "cba", true);                         // permutation
    check("aab", "aa", false);                         // note longer than magazine
    check("zzz", "azazaz", true);                       // counts spread out
    {                                                  // n at the stated limit of 1e5
        string mag(100000, 'x'), note(100000, 'x');
        check(note, mag, true);
        note[99999] = 'y';
        check(note, mag, false);
    }
    puts("ransom-note: ok");
}
#endif
