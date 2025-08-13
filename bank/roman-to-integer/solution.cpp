// roman-to-integer | LC 13 | Easy | https://leetcode.com/problems/roman-to-integer/
// Approaches: 1) sum, subtract on a smaller-before-larger pair  <- primary  2) match two-char prefixes
// Constraints: 1 <= s.length <= 15, s is a valid roman numeral in [1, 3999].
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: single pass, look one char ahead. Time O(n), Space O(1). PRIMARY.
// A roman numeral is additive EXCEPT where a smaller symbol sits directly before a larger one
// (IV, IX, XL, XC, CD, CM). So add every symbol, and negate the ones whose successor is bigger.
// No table of the six subtractive pairs is needed; the ordering rule generates them.
class Solution {
public:
    int romanToInt(string s) {
        auto val = [](char c) {
            switch (c) {
                case 'I': return 1;    case 'V': return 5;
                case 'X': return 10;   case 'L': return 50;
                case 'C': return 100;  case 'D': return 500;
                default:  return 1000;                        // 'M'
            }
        };
        int total = 0;
        for (size_t i = 0; i < s.size(); ++i) {
            int v = val(s[i]);
            if (i + 1 < s.size() && v < val(s[i + 1])) total -= v;
            else total += v;
        }
        return total;
    }
};

// ===== Approach 2: greedy two-char match. Time O(n), Space O(1). Literal transcription of the rules.
// Reads longest-token-first, so it needs the six subtractive pairs spelled out. More table, less insight.
class SolutionPairs {
public:
    int romanToInt(string s) {
        static const vector<pair<string, int>> tok = {
            {"CM", 900}, {"CD", 400}, {"XC", 90}, {"XL", 40}, {"IX", 9}, {"IV", 4},
            {"M", 1000}, {"D", 500}, {"C", 100}, {"L", 50}, {"X", 10}, {"V", 5}, {"I", 1}};
        int total = 0;
        for (size_t i = 0; i < s.size();)
            for (auto& [t, v] : tok)
                if (s.compare(i, t.size(), t) == 0) { total += v; i += t.size(); break; }
        return total;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(string s, int want) {
    assert(Solution().romanToInt(s) == want);
    assert(SolutionPairs().romanToInt(s) == want);
}
int main() {
    check("III", 3);                    // sample 1, pure additive
    check("LVIII", 58);                 // sample 2
    check("MCMXCIV", 1994);             // sample 3, three subtractive pairs in one string
    check("I", 1);                      // shortest input
    check("IV", 4);                     // the subtractive case a naive sum gets wrong (would say 6)
    check("IX", 9);
    check("MMMCMXCIX", 3999);           // largest representable value, 9 chars
    check("MMMDCCCLXXXVIII", 3888);     // longest valid numeral, 15 chars, the stated length bound
    check("XL", 40);
    check("CDXLIV", 444);               // subtractive at every magnitude
    puts("roman-to-integer: ok");
}
#endif
