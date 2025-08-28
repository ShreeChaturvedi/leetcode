// decode-string | LC 394 | Medium | https://leetcode.com/problems/decode-string/
// Approaches: 1) two explicit stacks O(output)  <- primary  2) recursive descent over an index cursor
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two stacks (partial strings, repeat counts). Time O(output), Space O(output).
// PRIMARY. One frame per nesting level. '[' pushes the count and opens a fresh buffer; ']' pops the
// buffer, repeats it, and appends to the parent. Digits accumulate with k = k*10 + d because counts
// go up to 300, so a single-char read is wrong. The bottom frame is the answer.
class Solution {
public:
    string decodeString(string s) {
        vector<string> frames{""};                      // frames.back() is the buffer being filled
        vector<int> counts;
        int k = 0;
        for (char c : s) {
            if (isdigit((unsigned char)c)) k = k * 10 + (c - '0');   // multi-digit counts
            else if (c == '[') { counts.push_back(k); k = 0; frames.push_back(""); }
            else if (c == ']') {
                string inner = frames.back();
                frames.pop_back();
                int rep = counts.back();
                counts.pop_back();
                frames.back().reserve(frames.back().size() + inner.size() * rep);
                while (rep--) frames.back() += inner;
            }
            else frames.back() += c;
        }
        return frames[0];
    }
};

// ===== Approach 2: recursive descent. Time O(output), Space O(depth + output).
// decode() consumes from a shared cursor and returns on ']' or end of input. Same work, the call
// stack replaces the explicit one. Reads closer to the grammar: expr := (letter | int '[' expr ']')*
class SolutionRec {
public:
    string decodeString(string s) {
        size_t i = 0;
        return decode(s, i);
    }

private:
    static string decode(const string& s, size_t& i) {
        string out;
        while (i < s.size() && s[i] != ']') {
            if (isdigit((unsigned char)s[i])) {
                int k = 0;
                while (isdigit((unsigned char)s[i])) k = k * 10 + (s[i++] - '0');
                ++i;                                    // '['
                string inner = decode(s, i);
                ++i;                                    // ']'
                while (k--) out += inner;
            } else {
                out += s[i++];
            }
        }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(const string& s, const string& want) {
    assert(Solution().decodeString(s) == want);
    assert(SolutionRec().decodeString(s) == want);
}
int main() {
    check("3[a]2[bc]", "aaabcbc");                     // sample 1
    check("3[a2[c]]", "accaccacc");                    // sample 2, nesting
    check("2[abc]3[cd]ef", "abcabccdcdcdef");          // sample 3, trailing literal
    check("abc", "abc");                               // no brackets at all
    check("1[a]", "a");                                // count of 1
    check("10[a]", "aaaaaaaaaa");                      // two-digit count: k*10+d, not one char
    check("2[2[2[a]]]", "aaaaaaaa");                   // three levels deep
    check("a2[b3[c]]d", "abcccbcccd");                 // literals before, between, and after
    check("100[leetcode]", [] {                        // three-digit count near the stated max
        string t;
        for (int i = 0; i < 100; ++i) t += "leetcode";
        return t;
    }());
    {                                                  // worst case allowed: s.length 30, count 300
        string want(300 * 300, 'a');                   // "300[300[a]]" is 11 chars, 90000 out
        check("300[300[a]]", want);
    }
    puts("decode-string: ok");
}
#endif
