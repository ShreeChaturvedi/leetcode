// reverse-words-in-a-string-iii | LC 557 | Easy | https://leetcode.com/problems/reverse-words-in-a-string-iii/
// Approaches: 1) in-place two-pointer word scan O(n), O(1) extra  <- primary
//             2) istringstream word split + rebuild O(n)
// C++ only.
//
// Not to be confused with LC 151 (reverse-words-in-a-string), which reverses the ORDER of the words
// and has to squeeze out extra spaces. This one keeps word order and whitespace exactly as given and
// only reverses each word's characters. Reversing the whole string does both at once and is wrong;
// sample 1 separates that immediately ("tsetnoc edoCteeL ekat s'teL" instead of
// "s'teL ekat edoCteeL tsetnoc"), so there is no case to invent for it.
//
// What the constraints buy, and they buy a lot:
//   - no leading or trailing spaces, single space between words, at least one word. So there are no
//     empty words, the string never starts or ends on a separator, and "split then join with ' '"
//     reproduces the input spacing exactly. Do NOT carry that assumption to LC 151.
//   - s contains printable ASCII, i.e. 0x20..0x7E. Space is the only whitespace character that can
//     appear, so testing `c == ' '` is exactly right and isspace() would be a wider net for no reason.
//     (isspace() with a negative char is also UB, which matters the moment a problem allows non-ASCII.)
//   - length up to 5 * 10^4, so anything quadratic (repeatedly building a new string per word with
//     `res = res + word`) is the thing to avoid.
//
// The signature takes `string s` BY VALUE, so approach 1 mutating s is free: it is already a copy.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: walk the string, reverse each maximal run of non-spaces in place.
// Time O(n), Space O(1) beyond the returned string. PRIMARY.
//
// The loop invariant that keeps the off-by-one out: `i` always sits at the first character of a word,
// `j` runs to one past its last character, so [i, j) is the word and reverse() takes exactly that
// half-open range. Then j is on a space (or at the end) and i jumps to j + 1.
//
// The classic bug here is reversing only when a space is FOUND, which drops the final word ("Mr Ding"
// -> "rM Ding"). Driving the loop off `i < n` rather than off the separators makes the last word an
// ordinary iteration instead of a special case.
class Solution {
public:
    string reverseWords(string s) {
        size_t n = s.size();
        for (size_t i = 0; i < n; ) {
            size_t j = i;
            while (j < n && s[j] != ' ') ++j;         // [i, j) is one whole word
            reverse(s.begin() + i, s.begin() + j);
            i = j + 1;                                // skip the single separating space
        }
        return s;
    }
};

// ===== Approach 2: stream out the words, reverse each, join with a single space.
// Time O(n), Space O(n). The version to write when readability wins.
//
// Correct HERE only because of the constraints above: operator>> collapses runs of whitespace and
// ignores leading/trailing whitespace, so on an input with double spaces this silently rewrites the
// string. It is a fine answer to this problem and a wrong answer to a slightly different one, which
// is the reason it is worth writing down rather than the reason to avoid it.
class SolutionStream {
public:
    string reverseWords(string s) {
        istringstream in(s);
        string word, out;
        out.reserve(s.size());
        while (in >> word) {
            if (!out.empty()) out += ' ';
            reverse(word.begin(), word.end());
            out += word;                              // += , not out = out + word: no quadratic copy
        }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(const string& s, const string& want) {
    assert(Solution().reverseWords(s) == want);
    assert(SolutionStream().reverseWords(s) == want);
}

int main() {
    check("Let's take LeetCode contest", "s'teL ekat edoCteeL tsetnoc");   // sample 1
    check("Mr Ding", "rM gniD");                                           // sample 2
    check("a", "a");                                                       // n = 1, single character
    check("hello", "olleh");                                               // one word, no space at all
    check("a b c d", "a b c d");                                           // 1-char words: reverse is identity
    check("ab cd", "ba dc");                                               // shortest case where order matters
    check("aaa bbb", "aaa bbb");                                           // palindromic words, spacing must survive
    check("~!@ #$%^ &*()_+", "@!~ ^%$# +_)(*&");                           // printable ASCII punctuation
    check("Ding Mr", "gniD rM");                                           // word order must NOT change

    {   // s at the stated length limit, 5 * 10^4 characters: 10^4 words of "abcd" joined by spaces.
        // 10000 * 4 + 9999 spaces = 49999.
        string s, want;
        for (int i = 0; i < 10000; ++i) {
            if (i) { s += ' '; want += ' '; }
            s += "abcd";
            want += "dcba";
        }
        assert(s.size() == 49999);
        check(s, want);
    }
    {   // one 5 * 10^4 character word, no spaces: the whole string is a single reverse
        string s(50000, 'x');
        s[0] = 'a'; s[49999] = 'z';
        string want = s;
        reverse(want.begin(), want.end());
        check(s, want);
    }
    puts("reverse-words-in-a-string-iii: ok");
}
#endif
