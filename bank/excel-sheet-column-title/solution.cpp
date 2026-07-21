// excel-sheet-column-title | LC 168 | Easy | https://leetcode.com/problems/excel-sheet-column-title/
// Approaches: 1) decrement-then-mod base 26, O(log n)  <- primary
// Constraints: 1 <= columnNumber <= 2^31 - 1, so the answer is at most 7 letters (FXSHRXW).
//
// Excel columns are base 26 with digits 1..26 instead of 0..25: there is no zero digit, so Z is
// not "1 0" the way 26 would be in real base 26. Subtracting 1 before each mod/div shifts the
// digit set back to 0..25, which is exactly what % and / expect.
//
// The naive `s += 'A' + n % 26 - 1; n /= 26;` breaks on every multiple of 26: n % 26 == 0 gives
// 'A' - 1 == '@'. Sample 3 (701 -> "ZY") already separates it, because 701 / 26 == 26, so the
// second digit hits the multiple-of-26 case. No WRONG class needed here; the samples catch it.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: base 26 with a 1-based digit set. Time O(log n), Space O(log n). PRIMARY.
class Solution {
public:
    string convertToTitle(int columnNumber) {
        string s;
        while (columnNumber > 0) {
            --columnNumber;                                  // shift 1..26 down to 0..25
            s += char('A' + columnNumber % 26);
            columnNumber /= 26;
        }
        reverse(s.begin(), s.end());
        return s;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    Solution s;
    assert(s.convertToTitle(1) == "A");                      // sample 1
    assert(s.convertToTitle(28) == "AB");                    // sample 2
    assert(s.convertToTitle(701) == "ZY");                   // sample 3
    assert(s.convertToTitle(26) == "Z");                     // the off-by-one boundary
    assert(s.convertToTitle(27) == "AA");                    // first carry
    assert(s.convertToTitle(52) == "AZ");                    // carry out of a Z
    assert(s.convertToTitle(702) == "ZZ");                   // 26*26 + 26, both digits maximal
    assert(s.convertToTitle(703) == "AAA");                  // the wrap right after ZZ
    assert(s.convertToTitle(INT_MAX) == "FXSHRXW");          // n at the stated limit, 7 letters

    // Round trip over a dense range: title -> number must return the input.
    auto toNumber = [](const string& t) {
        long long v = 0;
        for (char c : t) v = v * 26 + (c - 'A' + 1);
        return v;
    };
    for (int i = 1; i <= 20000; ++i) assert(toNumber(s.convertToTitle(i)) == i);

    puts("excel-sheet-column-title: ok");
}
#endif
