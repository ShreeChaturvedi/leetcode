// largest-odd-number-in-string | LC 1903 | Easy | https://leetcode.com/problems/largest-odd-number-in-string/
// Approaches: 1) every substring, compare as numbers O(n^3)  2) longest prefix ending on an odd
//             digit, scanning from the right O(n)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: rightmost odd digit, keep the prefix up to it. Time O(n), Space O(1). PRIMARY.
// The answer must start at index 0. num has no leading zeros, so among substrings a longer one is
// always the larger number, and any substring starting at i > 0 is no longer than num[0..n-1];
// dropping a leading digit can only shorten it (or tie in length only when i == 0). A number is odd
// iff its last digit is odd, so the best answer is the longest prefix whose last digit is odd:
// scan from the right for the last odd digit and cut there. No odd digit anywhere means "".
// (Leading zeros inside the answer are impossible only because the input has none; a substring
// starting at 0 inherits that.)
class Solution {
public:
    string largestOddNumber(string num) {
        for (int i = (int)num.size() - 1; i >= 0; --i)
            if ((num[i] - '0') % 2 == 1) return num.substr(0, i + 1);
        return "";
    }
};

// ===== Approach 1: enumerate all substrings, keep the largest odd one. Time O(n^3), Space O(n).
// Numeric comparison of decimal strings is "longer wins, else lexicographic", which only holds
// because there are no leading zeros. Quadratic count of substrings times O(n) compare: unusable at
// n = 10^5, but it is the definition and the reference the linear scan is checked against.
class SolutionBrute {
public:
    string largestOddNumber(string num) {
        string best;
        int n = (int)num.size();
        for (int i = 0; i < n; ++i)
            for (int j = i; j < n; ++j) {
                if ((num[j] - '0') % 2 == 0) continue;
                string cand = num.substr(i, j - i + 1);
                string trimmed = cand;                        // strip leading zeros before comparing
                size_t nz = trimmed.find_first_not_of('0');
                trimmed = nz == string::npos ? "0" : trimmed.substr(nz);
                string bestTrim = best;
                nz = bestTrim.find_first_not_of('0');
                bestTrim = best.empty() ? "" : (nz == string::npos ? "0" : bestTrim.substr(nz));
                if (bestTrim.empty() || trimmed.size() > bestTrim.size() ||
                    (trimmed.size() == bestTrim.size() && trimmed > bestTrim))
                    best = cand;
            }
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(const string& num, const string& want) {
    assert(Solution().largestOddNumber(num) == want);
    assert(SolutionBrute().largestOddNumber(num) == want);
}
int main() {
    check("52", "5");                                 // sample 1
    check("4206", "");                                // sample 2: no odd digit at all
    check("35427", "35427");                          // sample 3: already odd, whole string
    check("1", "1");                                  // single odd digit
    check("2", "");                                   // single even digit
    check("10001", "10001");                          // interior zeros are fine, only the head matters
    check("239537672423884969653287101", "239537672423884969653287101");
    check("1000", "1");                               // trailing zeros trimmed back to index 0
    {                                                 // brute vs linear on every length <= 6 string over
        const string digits = "0125";                 // a zero, two odds, one even
        vector<string> cur{""};
        for (int len = 1; len <= 6; ++len) {
            vector<string> next;
            for (const string& s : cur)
                for (char c : digits) next.push_back(s + c);
            for (const string& s : next)
                if (s[0] != '0') check(s, SolutionBrute().largestOddNumber(s));   // no leading zeros
            cur = next;
        }
    }
    {                                                 // n at the stated limit: 10^5 digits, answer is
        string big(100000, '2');                      // the whole prefix up to the one odd digit
        big[0] = '9';
        big[99998] = '7';
        assert(Solution().largestOddNumber(big) == big.substr(0, 99999));
        string allEven(100000, '8');
        allEven[0] = '2';
        assert(Solution().largestOddNumber(allEven).empty());
    }
    puts("largest-odd-number-in-string: ok");
}
#endif
