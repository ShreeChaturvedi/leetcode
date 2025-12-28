// length-of-last-word | LC 58 | Easy | https://leetcode.com/problems/length-of-last-word/
// Approaches: 1) stringstream, take the last token  2) scan backwards, skip trailing spaces  <- primary
//
// The whole problem is the trailing spaces. "a " has last word "a", not the empty string, so
// s.find_last_of(' ') and then s.size() - 1 - pos returns 0 and is wrong. Skip trailing spaces
// first, then count until the next space or the start of the string.
// The statement guarantees at least one word and only letters and spaces, so there is no empty
// input, no tabs, no punctuation. No length-0 answer is reachable.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: backwards scan. Time O(n) worst case but O(trailing + last word) in practice,
// Space O(1). PRIMARY.
class Solution {
public:
    int lengthOfLastWord(string s) {
        int i = (int)s.size() - 1;
        while (i >= 0 && s[i] == ' ') --i;              // trailing spaces, the whole trap
        int end = i;
        while (i >= 0 && s[i] != ' ') --i;
        return end - i;
    }
};

// ===== Approach 1: tokenise and keep the last token. Time O(n), Space O(n) for the copy.
// Reads clearly and needs no trailing-space special case, but allocates a string per word.
class SolutionStream {
public:
    int lengthOfLastWord(string s) {
        istringstream in(s);
        string word, last;
        while (in >> word) last = word;                 // >> already eats runs of spaces
        return (int)last.size();
    }
};

#ifndef LEETCODE_SUBMIT
static int both(const string& s) {
    int a = Solution().lengthOfLastWord(s);
    assert(a == SolutionStream().lengthOfLastWord(s));
    return a;
}

int main() {
    assert(both("Hello World") == 5);                        // sample 1
    assert(both("   fly me   to   the moon  ") == 4);        // sample 2: leading, inner and trailing
    assert(both("luffy is still joyboy") == 6);              // sample 3
    assert(both("a") == 1);                                  // single character, no spaces at all
    assert(both("a ") == 1);                                 // one trailing space
    assert(both("a          ") == 1);                        // many trailing spaces
    assert(both("day") == 3);                                // no space anywhere, loop runs off the front
    assert(both("   day") == 3);                             // only leading spaces
    assert(both("Today is a nice day") == 3);
    assert(both("ab   cd") == 2);                            // run of spaces between words

    // The naive "position of the last space" version returns 0 on this and 4 on the next one.
    assert(both("moon  ") == 4);
    assert(both("to the moon") == 4);

    // n at the stated limit: 10^4 characters, one long word then trailing spaces.
    {
        string s(9000, 'x');
        s += string(1000, ' ');
        assert((int)s.size() == 10000);
        assert(both(s) == 9000);
    }
    // 10^4 characters of alternating single-letter words: the answer is the final letter.
    {
        string s;
        for (int i = 0; i < 5000; ++i) s += "z ";
        assert(both(s) == 1);
    }
    puts("length-of-last-word: ok");
}
#endif
