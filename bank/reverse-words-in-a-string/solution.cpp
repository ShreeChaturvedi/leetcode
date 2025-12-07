// reverse-words-in-a-string | LC 151 | Medium | https://leetcode.com/problems/reverse-words-in-a-string/
// Approaches: 1) in-place: reverse all, reverse each word, compact spaces. O(n) time, O(1) extra  <- primary
//             2) stringstream >> tokenizes on whitespace, join backwards. O(n) time, O(n) space
// The follow-up ("mutable string, O(1) extra space") is the real question. C++ takes `string s` by
// value, so mutating the parameter and returning it is genuinely in-place: no second buffer.
// The trap is not the reversing, it is leading, trailing, and repeated spaces. Do the compaction
// FIRST, in one pass with a write cursor, so the two reverse passes only ever see single-spaced
// text and every word boundary is unambiguous.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: reverse the whole string, then reverse each word. Time O(n), Space O(1). PRIMARY.
// Step 1 compacts in place with a slow write pointer: copy each run of non-spaces, then write one
// space after it. That leaves exactly one trailing space, dropped by the final resize.
//   "  a good   example  " -> "a good example"
// Step 2 reverses everything:            "elpmaxe doog a"
// Step 3 reverses each word back:        "example good a"
// Steps 2 and 3 are the standard rotate-by-words trick; the same pair of reverses rotates an array.
class Solution {
public:
    string reverseWords(string s) {
        int n = (int)s.size();
        int w = 0;                                        // write cursor
        for (int i = 0; i < n; ) {
            while (i < n && s[i] == ' ') ++i;              // skip the gap (handles leading spaces)
            if (i == n) break;                            // it was trailing whitespace
            while (i < n && s[i] != ' ') s[w++] = s[i++];  // copy one whole word
            s[w++] = ' ';                                 // exactly one separator after it
        }
        if (w > 0) --w;                                   // drop the separator after the last word
        s.resize(w);

        reverse(s.begin(), s.end());                      // whole string
        int start = 0;                                    // then each word back to forward order
        for (int i = 0; i <= w; ++i) {
            if (i == w || s[i] == ' ') {
                reverse(s.begin() + start, s.begin() + i);
                start = i + 1;
            }
        }
        return s;
    }
};

// ===== Approach 2: stringstream. Time O(n), Space O(n). What you write when nobody asked for O(1).
// `iss >> word` already collapses arbitrary whitespace and stops at EOF, so all three space cases
// are handled by the library. Under interview pressure with no follow-up, this is the answer to
// give first, then offer approach 1 when they ask about space.
class SolutionStream {
public:
    string reverseWords(string s) {
        istringstream iss(s);
        vector<string> words;
        for (string w; iss >> w; ) words.push_back(w);
        string out;
        for (int i = (int)words.size() - 1; i >= 0; --i) {
            out += words[i];
            if (i) out += ' ';
        }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(const string& in, const string& want) {
    assert(Solution().reverseWords(in) == want);
    assert(SolutionStream().reverseWords(in) == want);
}
int main() {
    check("the sky is blue", "blue is sky the");            // sample 1
    check("  hello world  ", "world hello");                // sample 2: leading AND trailing spaces
    check("a good   example", "example good a");            // sample 3: repeated inner spaces
    check("a", "a");                                        // single one-char word, no spaces at all
    check("   single   ", "single");                        // one word buried in whitespace
    check(" a b ", "b a");                                  // every kind of gap at once
    check("EPY 2026 SpaceX", "SpaceX 2026 EPY");            // digits and mixed case are words too
    {                                                       // n at the 10^4 limit, wide gaps
        string in, want;
        for (int i = 0; i < 1000; ++i) in += "   w" + to_string(i);
        for (int i = 999; i >= 0; --i) { want += "w" + to_string(i); if (i) want += ' '; }
        in += "     ";
        assert((int)in.size() <= 10000);
        check(in, want);
    }
    {                                                       // a string that is one long word
        string in(9999, 'x');
        check(in, in);
    }
    puts("reverse-words-in-a-string: ok");
}
#endif
