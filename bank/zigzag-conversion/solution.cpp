// zigzag-conversion | LC 6 | Medium | https://leetcode.com/problems/zigzag-conversion/
// Approaches: 1) simulate the walk into numRows buckets  2) read each row by index arithmetic <- primary
// There is no zigzag to build: row r's characters sit at fixed offsets inside a cycle of
// 2 * numRows - 2 characters, so you can emit the answer in one pass with no extra buffers.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: index arithmetic. Time O(n), Space O(1) beyond the output. PRIMARY.
// Cycle length is 2 * numRows - 2. Inside a cycle, row r holds the character on the way down at
// offset r, and (for the middle rows only) the character on the way up at offset cycle - r.
// Row 0 and row numRows-1 are the turning points and have exactly one character per cycle, which
// is why the second emit is guarded. numRows == 1 makes cycle 0 and must return early.
class Solution {
public:
    string convert(string s, int numRows) {
        int n = (int)s.size();
        if (numRows == 1 || numRows >= n) return s;
        int cycle = 2 * numRows - 2;
        string out;
        out.reserve(n);
        for (int r = 0; r < numRows; ++r)
            for (int base = 0; base + r < n; base += cycle) {
                out += s[base + r];
                int up = base + cycle - r;            // the diagonal character of this cycle
                if (r > 0 && r < numRows - 1 && up < n) out += s[up];
            }
        return out;
    }
};

// ===== Approach 1: simulate. Time O(n), Space O(n). The derivation.
// Walk the string, append each character to its current row, flip direction at the top and the
// bottom, then concatenate the rows. Obvious and easy to get right; the direction flip has to
// happen at row 0 and row numRows-1, not one step later.
class SolutionSim {
public:
    string convert(string s, int numRows) {
        if (numRows == 1) return s;
        vector<string> rows(numRows);
        int r = 0, step = 1;
        for (char c : s) {
            rows[r] += c;
            if (r == 0) step = 1;
            else if (r == numRows - 1) step = -1;
            r += step;
        }
        string out;
        for (auto& row : rows) out += row;
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(string s, int numRows, string want) {
    assert(Solution().convert(s, numRows) == want);
    assert(SolutionSim().convert(s, numRows) == want);
}
int main() {
    check("PAYPALISHIRING", 3, "PAHNAPLSIIGYIR");     // sample 1
    check("PAYPALISHIRING", 4, "PINALSIGYAHRPI");     // sample 2
    check("A", 1, "A");                               // sample 3: numRows 1, cycle would be 0
    check("AB", 1, "AB");                             // numRows 1 again, longer
    check("ABC", 5, "ABC");                           // numRows > s.size(), one char per row
    check("AB", 2, "AB");                             // exactly one full column
    check("ABCDE", 2, "ACEBD");                       // two rows: evens then odds
    check("A.,B", 2, "A,.B");                         // the punctuation the constraints allow
    check("PAYPALISHIRING", 2, "PYAIHRNAPLSIIG");     // sample string, minimum useful numRows
    check("PAYPALISHIRING", 14, "PAYPALISHIRING");    // numRows == n
    {                                                 // 1000 chars at the stated limit, cross-checked
        string s;
        mt19937 rng(11);
        for (int i = 0; i < 1000; ++i) s += char('a' + rng() % 26);
        for (int rows = 1; rows <= 1000; rows += 37)
            assert(Solution().convert(s, rows) == SolutionSim().convert(s, rows));
    }
    {                                                 // exhaustive agreement on every short string
        mt19937 rng(13);
        for (int t = 0; t < 400; ++t) {
            int n = 1 + rng() % 12;
            string s;
            for (int i = 0; i < n; ++i) s += char('a' + rng() % 4);
            for (int rows = 1; rows <= 6; ++rows)
                assert(Solution().convert(s, rows) == SolutionSim().convert(s, rows));
        }
    }
    puts("zigzag-conversion: ok");
}
#endif
