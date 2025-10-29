// reverse-vowels-of-a-string | LC 345 | Easy | https://leetcode.com/problems/reverse-vowels-of-a-string/
// Approaches: 1) two pointers, swap in place O(n)  <- primary   2) collect vowels, refill reversed O(n)
// C++ only: the two-pointer swap is identical in every language.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two pointers converging, swap the vowels they land on. Time O(n), Space O(1). PRIMARY.
// s is printable ASCII, not just letters, so the vowel test must cover both cases explicitly.
class Solution {
public:
    string reverseVowels(string s) {
        auto isVowel = [](char c) {
            switch (c) {
                case 'a': case 'e': case 'i': case 'o': case 'u':
                case 'A': case 'E': case 'I': case 'O': case 'U': return true;
                default: return false;
            }
        };
        int i = 0, j = (int)s.size() - 1;
        while (i < j) {
            while (i < j && !isVowel(s[i])) ++i;
            while (i < j && !isVowel(s[j])) --j;
            if (i < j) swap(s[i++], s[j--]);        // both point at vowels here
        }
        return s;
    }
};

// ===== Approach 2: pull the vowels out, write them back in reverse. Time O(n), Space O(n).
// Slower and needs a buffer, but it is the obvious first idea and it makes the pairing explicit.
class SolutionExtract {
public:
    string reverseVowels(string s) {
        auto isVowel = [](char c) { return strchr("aeiouAEIOU", c) != nullptr && c != '\0'; };
        string vowels;
        for (char c : s) if (isVowel(c)) vowels.push_back(c);
        int k = (int)vowels.size() - 1;
        for (char& c : s) if (isVowel(c)) c = vowels[k--];
        return s;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(const string& in, const string& want) {
    assert(Solution().reverseVowels(in) == want);
    assert(SolutionExtract().reverseVowels(in) == want);
}

int main() {
    check("IceCreAm", "AceCreIm");                  // sample 1, mixed case
    check("leetcode", "leotcede");                  // sample 2
    check("a", "a");                                // single vowel, nothing to swap
    check("bcd", "bcd");                            // no vowels at all
    check("aeiou", "uoiea");                        // all vowels
    check("hello!!! world?", "hollo!!! werld?");    // punctuation is printable ASCII, must be skipped
    check(".,;'[]", ".,;'[]");                      // no letters, exercises the '\0' guard in strchr
    check("aA", "Aa");                              // case is carried by the character, not the position
    {                                               // large: 3*10^5, the stated limit
        string big(300000, 'b');
        for (size_t i = 0; i < big.size(); i += 2) big[i] = (i % 4 == 0) ? 'a' : 'e';
        string want = Solution().reverseVowels(big);
        assert(want == SolutionExtract().reverseVowels(big));
        assert(Solution().reverseVowels(want) == big);   // reversing twice is the identity
    }
    puts("reverse-vowels-of-a-string: ok");
}
#endif
