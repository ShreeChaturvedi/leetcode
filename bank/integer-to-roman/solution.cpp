// integer-to-roman | LC 12 | Medium | https://leetcode.com/problems/integer-to-roman/
// Approaches: 1) greedy over a value table that includes the six subtractive pairs <- primary
//             2) four digit-lookup tables, one per decimal place
// 1 <= num <= 3999. Putting IV/IX/XL/XC/CD/CM in the table is what makes plain greedy correct:
// without them, greedy on I/V/X/... emits IIII for 4.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: greedy, largest symbol that still fits. Time O(1), Space O(1). PRIMARY.
// At most 3 repeats of any symbol and at most 13 table steps, so the loop is bounded.
class Solution {
public:
    string intToRoman(int num) {
        static const int val[] = {1000, 900, 500, 400, 100, 90, 50, 40, 10, 9, 5, 4, 1};
        static const char* sym[] = {"M", "CM", "D", "CD", "C", "XC", "L", "XL",
                                    "X", "IX", "V", "IV", "I"};
        string out;
        for (int i = 0; i < 13; ++i)
            while (num >= val[i]) {
                num -= val[i];
                out += sym[i];
            }
        return out;
    }
};

// ===== Approach 2: precomputed digit tables. Time O(1), Space O(1).
// Roman numerals are positional in disguise: each decimal digit maps to a fixed string, so the
// answer is four table lookups concatenated. No arithmetic, no loop.
class SolutionDigits {
public:
    string intToRoman(int num) {
        static const char* th[] = {"", "M", "MM", "MMM"};
        static const char* hu[] = {"", "C", "CC", "CCC", "CD", "D", "DC", "DCC", "DCCC", "CM"};
        static const char* te[] = {"", "X", "XX", "XXX", "XL", "L", "LX", "LXX", "LXXX", "XC"};
        static const char* on[] = {"", "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX"};
        return string(th[num / 1000]) + hu[num / 100 % 10] + te[num / 10 % 10] + on[num % 10];
    }
};

#ifndef LEETCODE_SUBMIT
// Independent decoder, so the round trip checks the output means what it should.
static int romanToInt(const string& s) {
    unordered_map<char, int> v{{'I', 1}, {'V', 5}, {'X', 10}, {'L', 50},
                               {'C', 100}, {'D', 500}, {'M', 1000}};
    int total = 0;
    for (size_t i = 0; i < s.size(); ++i)
        total += (i + 1 < s.size() && v[s[i]] < v[s[i + 1]]) ? -v[s[i]] : v[s[i]];
    return total;
}
static void check(int num, string want) {
    assert(Solution().intToRoman(num) == want);
    assert(SolutionDigits().intToRoman(num) == want);
}
int main() {
    check(3749, "MMMDCCXLIX");                            // sample 1
    check(58, "LVIII");                                   // sample 2
    check(1994, "MCMXCIV");                               // sample 3
    check(1, "I");                                        // lower bound
    check(3999, "MMMCMXCIX");                             // upper bound, every subtractive pair but IV
    check(4, "IV");                                       // the case plain greedy gets wrong (IIII)
    check(9, "IX");
    check(40, "XL");
    check(90, "XC");
    check(400, "CD");
    check(900, "CM");
    for (int n = 1; n <= 3999; ++n) {                     // exhaustive: the whole input domain
        string a = Solution().intToRoman(n);
        assert(a == SolutionDigits().intToRoman(n));
        assert(romanToInt(a) == n);                       // round trip
        assert(a.size() <= 15);
    }
    puts("integer-to-roman: ok");
}
#endif
