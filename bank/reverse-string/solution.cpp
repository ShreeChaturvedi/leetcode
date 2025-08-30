// reverse-string | LC 344 | Easy | https://leetcode.com/problems/reverse-string/
// Approaches: 1) two pointers, in place O(n) <- primary  2) recursion (the stated follow-up)
// The signature returns void: the problem demands the edit happen in s, with O(1) extra memory.
// Building a reversed copy and assigning it is the thing being tested against.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two pointers walking inward. Time O(n), Space O(1). PRIMARY.
// i < j, not i <= j: the middle element of an odd-length string swaps with itself, which is free but
// pointless. Loop ends when the pointers cross or meet.
class Solution {
public:
    void reverseString(vector<char>& s) {
        for (int i = 0, j = (int)s.size() - 1; i < j; ++i, --j) swap(s[i], s[j]);
    }
};

// ===== Approach 2: recursion, the follow-up's other reading of "in place". Time O(n), Space O(n).
// It touches no auxiliary array, but the call stack is O(n) deep, so on the stated limit of 1e5 it
// is a stack-overflow risk. Kept to make that tradeoff explicit, not because it is better.
class SolutionRecursive {
public:
    void reverseString(vector<char>& s) { go(s, 0, (int)s.size() - 1); }

private:
    void go(vector<char>& s, int i, int j) {
        if (i >= j) return;
        swap(s[i], s[j]);
        go(s, i + 1, j - 1);
    }
};

#ifndef LEETCODE_SUBMIT
static void check(string in, string want) {
    {
        vector<char> s(in.begin(), in.end());
        Solution().reverseString(s);
        assert(string(s.begin(), s.end()) == want);
    }
    {
        vector<char> s(in.begin(), in.end());
        SolutionRecursive().reverseString(s);
        assert(string(s.begin(), s.end()) == want);
    }
}
int main() {
    check("hello", "olleh");                             // sample 1, odd length
    check("Hannah", "hannaH");                           // sample 2, even length
    check("a", "a");                                     // single element
    check("aa", "aa");                                   // all same
    check("ab", "ba");                                   // shortest real swap
    check("A man, a plan", "nalp a ,nam A");             // punctuation and spaces are just chars
    {                                                    // large: n at the stated limit, in place
        int n = 100000;
        vector<char> s(n);
        for (int i = 0; i < n; ++i) s[i] = char('a' + i % 26);
        const char* before = s.data();                   // no reallocation: the buffer is reused
        Solution().reverseString(s);
        assert(s.data() == before);
        for (int i = 0; i < n; ++i) assert(s[i] == char('a' + (n - 1 - i) % 26));
        Solution().reverseString(s);                     // reversing twice is the identity
        for (int i = 0; i < n; ++i) assert(s[i] == char('a' + i % 26));
    }
    puts("reverse-string: ok");
}
#endif
