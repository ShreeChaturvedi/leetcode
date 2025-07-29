// valid-anagram | LC 242 | Easy | https://leetcode.com/problems/valid-anagram/
// Approaches: 1) sort both, compare O(n log n)  2) 26-slot count table O(n)  <- primary
//             3) hash map counts, the Unicode follow-up
// C++ only: the Python `Counter(s) == Counter(t)` one-liner is the same idea with less to see.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: fixed 26-slot frequency table. Time O(n), Space O(1). PRIMARY.
// One fused pass: +1 for s[i], -1 for t[i]. All slots zero => anagram.
// The length guard is load-bearing twice: it makes the fused loop safe to index both
// strings, and unequal lengths can never be anagrams anyway.
class Solution {
public:
    bool isAnagram(string s, string t) {
        if (s.size() != t.size()) return false;
        int count[26] = {};
        for (size_t i = 0; i < s.size(); ++i) {
            ++count[s[i] - 'a'];
            --count[t[i] - 'a'];
        }
        for (int c : count)
            if (c != 0) return false;
        return true;
    }
};

// ===== Approach 1: sort both strings. Time O(n log n), Space O(n) for the copies.
// Anagram == same multiset of characters, and sorting is the cheap canonical form of a multiset.
class SolutionSort {
public:
    bool isAnagram(string s, string t) {
        sort(s.begin(), s.end());               // by-value params, so this does not touch the caller
        sort(t.begin(), t.end());
        return s == t;
    }
};

// ===== Approach 3: hash map. Time O(n), Space O(k) for k distinct characters.
// This is the answer to the stated follow-up: with Unicode you cannot index a 26-slot array,
// so swap the array for a map keyed by code point. Same algorithm, unbounded alphabet.
class SolutionMap {
public:
    bool isAnagram(string s, string t) {
        if (s.size() != t.size()) return false;
        unordered_map<char, int> count;
        for (char c : s) ++count[c];
        for (char c : t)
            if (--count[c] < 0) return false;   // more of c in t than in s
        return true;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(const string& s, const string& t, bool want) {
    assert(Solution().isAnagram(s, t) == want);
    assert(SolutionSort().isAnagram(s, t) == want);
    assert(SolutionMap().isAnagram(s, t) == want);
}
int main() {
    check("anagram", "nagaram", true);          // sample 1
    check("rat", "car", false);                 // sample 2
    check("a", "a", true);                      // single character
    check("ab", "a", false);                    // different lengths, t is a prefix of s
    check("a", "ab", false);                    // different lengths, the other direction
    check("aacc", "ccac", false);               // same character SET, different counts
    check("aabb", "bbaa", true);                // same counts, different order
    {                                           // n = 5e4, the stated upper bound
        string a(50000, 'x'), b(50000, 'x');
        a[0] = 'y';
        b[49999] = 'y';
        assert(Solution().isAnagram(a, b) == true);
        b[49999] = 'z';
        assert(Solution().isAnagram(a, b) == false);
    }
    puts("valid-anagram: ok");
}
#endif
