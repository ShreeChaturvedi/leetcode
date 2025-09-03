// valid-sudoku | LC 36 | Medium | https://leetcode.com/problems/valid-sudoku/
// Approaches: 1) three bitmasks, one pass  <- primary  2) hash set of "d in row r" style keys
// Board is always 9x9 of '1'..'9' or '.'. Only the FILLED cells are checked; the board need not be
// solvable, and unfilled cells impose nothing.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: 27 bitmasks. Time O(81), Space O(1). PRIMARY.
// One int per row, column, and 3x3 box; bit d-1 means digit d is already used there.
// Box index is (r/3)*3 + c/3, the standard 2D->1D collapse of the block grid.
class Solution {
public:
    bool isValidSudoku(vector<vector<char>>& board) {
        int row[9] = {}, col[9] = {}, box[9] = {};
        for (int r = 0; r < 9; ++r)
            for (int c = 0; c < 9; ++c) {
                if (board[r][c] == '.') continue;
                int bit = 1 << (board[r][c] - '1');
                int b = (r / 3) * 3 + c / 3;
                if ((row[r] & bit) || (col[c] & bit) || (box[b] & bit)) return false;
                row[r] |= bit; col[c] |= bit; box[b] |= bit;
            }
        return true;
    }
};

// ===== Approach 2: one hash set of encoded keys. Time O(81), Space O(81).
// Each filled cell contributes three keys; a duplicate insert is a violation. Slower and allocates,
// but it is the version that scales to an NxN board without worrying about the mask width.
class SolutionSet {
public:
    bool isValidSudoku(vector<vector<char>>& board) {
        unordered_set<string> seen;
        for (int r = 0; r < 9; ++r)
            for (int c = 0; c < 9; ++c) {
                if (board[r][c] == '.') continue;
                string d(1, board[r][c]);
                if (!seen.insert("r" + to_string(r) + d).second) return false;
                if (!seen.insert("c" + to_string(c) + d).second) return false;
                if (!seen.insert("b" + to_string(r / 3) + to_string(c / 3) + d).second) return false;
            }
        return true;
    }
};

#ifndef LEETCODE_SUBMIT
static vector<vector<char>> parse(const vector<string>& rows) {
    vector<vector<char>> b;
    for (auto& s : rows) b.emplace_back(s.begin(), s.end());
    return b;
}
static void check(const vector<string>& rows, bool want) {
    auto b = parse(rows);
    assert(Solution().isValidSudoku(b) == want);
    assert(SolutionSet().isValidSudoku(b) == want);
}
int main() {
    const vector<string> sample = {"53..7....", "6..195...", ".98....6.", "8...6...3", "4..8.3..1",
                                   "7...2...6", ".6....28.", "...419..5", "....8..79"};
    check(sample, true);                                    // sample 1

    vector<string> sample2 = sample;                        // sample 2: leading 5 -> 8, dup 8 in the top-left box
    sample2[0][0] = '8';
    check(sample2, false);

    check(vector<string>(9, "........."), true);            // empty board: nothing to violate

    {   // row duplicate only (columns and boxes stay clean)
        vector<string> g(9, ".........");
        g[0][0] = '1'; g[0][8] = '1';
        check(g, false);
    }
    {   // column duplicate only
        vector<string> g(9, ".........");
        g[0][0] = '1'; g[8][0] = '1';
        check(g, false);
    }
    {   // box duplicate only: (1,1) and (2,2) share a box but no row and no column
        vector<string> g(9, ".........");
        g[1][1] = '9'; g[2][2] = '9';
        check(g, false);
    }
    {   // same row index inside DIFFERENT boxes is legal: catches a wrong box formula like r/3 + c/3
        vector<string> g(9, ".........");
        g[0][0] = '5'; g[3][3] = '5'; g[6][6] = '5';
        check(g, true);
    }
    {   // fully filled and valid: a real solved grid
        check({"534678912", "672195348", "198342567", "859761423", "426853791",
               "713924856", "961537284", "287419635", "345286179"}, true);
    }
    puts("valid-sudoku: ok");
}
#endif
