// n-queens | LC 51 | Hard | https://leetcode.com/problems/n-queens/
// Approaches: 1) backtracking with column + two diagonal marks O(n!) <- primary  2) bitmask backtracking
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: row-by-row backtracking. Time O(n!), Space O(n^2) for the boards. PRIMARY.
// One queen per row is forced, so the only choice per row is the column. Three flat arrays make the
// attack test O(1): col[c], diag[r + c] (the "/" anti-diagonal is constant on r+c), and
// anti[r - c + n - 1] (the "\" diagonal is constant on r-c, shifted to keep the index non-negative).
class Solution {
public:
    vector<vector<string>> solveNQueens(int n) {
        vector<vector<string>> out;
        vector<int> pos(n, -1);                          // pos[r] = column of the queen in row r
        vector<char> col(n, 0), diag(2 * n - 1, 0), anti(2 * n - 1, 0);
        function<void(int)> place = [&](int r) {
            if (r == n) { out.push_back(render(pos, n)); return; }
            for (int c = 0; c < n; ++c) {
                if (col[c] || diag[r + c] || anti[r - c + n - 1]) continue;
                col[c] = diag[r + c] = anti[r - c + n - 1] = 1;
                pos[r] = c;
                place(r + 1);
                col[c] = diag[r + c] = anti[r - c + n - 1] = 0;
            }
        };
        place(0);
        return out;
    }

private:
    static vector<string> render(const vector<int>& pos, int n) {
        vector<string> board(n, string(n, '.'));
        for (int r = 0; r < n; ++r) board[r][pos[r]] = 'Q';
        return board;
    }
};

// ===== Approach 2: same search, three ints instead of three arrays. Time O(n!), Space O(n).
// `free = ~(col | diag | anti) & full` is the set of safe columns in this row. `p = free & -free`
// pops the lowest set bit. Descending, the diagonal masks shift by one: a queen at column c blocks
// c-1 on the next row's "/" and c+1 on its "\".
class SolutionBits {
public:
    vector<vector<string>> solveNQueens(int n) {
        vector<vector<string>> out;
        vector<int> pos;
        int full = (1 << n) - 1;
        function<void(int, int, int)> place = [&](int col, int diag, int anti) {
            if (col == full) {
                vector<string> board(n, string(n, '.'));
                for (int r = 0; r < n; ++r) board[r][pos[r]] = 'Q';
                out.push_back(board);
                return;
            }
            int free = ~(col | diag | anti) & full;
            while (free) {
                int p = free & -free;
                free ^= p;
                pos.push_back(__builtin_ctz(p));
                place(col | p, (diag | p) >> 1, (anti | p) << 1 & full);
                pos.pop_back();
            }
        };
        place(0, 0, 0);
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static vector<vector<string>> norm(vector<vector<string>> v) {
    sort(v.begin(), v.end());                            // board order is not specified
    return v;
}
int main() {
    for (int n = 1; n <= 9; ++n)                          // both approaches agree everywhere
        assert(norm(Solution().solveNQueens(n)) == norm(SolutionBits().solveNQueens(n)));
    {                                                    // sample: n = 4 has exactly two boards
        auto got = norm(Solution().solveNQueens(4));
        vector<vector<string>> want{{".Q..", "...Q", "Q...", "..Q."},
                                    {"..Q.", "Q...", "...Q", ".Q.."}};
        assert(got == norm(want));
    }
    {                                                    // sample: n = 1
        auto got = Solution().solveNQueens(1);
        assert((got == vector<vector<string>>{{"Q"}}));
    }
    { assert(Solution().solveNQueens(2).empty()); }       // no solution
    { assert(Solution().solveNQueens(3).empty()); }       // no solution
    { assert(Solution().solveNQueens(5).size() == 10); }
    { assert(Solution().solveNQueens(8).size() == 92); }  // the classic count
    {                                                    // n at the stated limit
        auto got = Solution().solveNQueens(9);
        assert(got.size() == 352);
        for (auto& b : got) {                            // every board is well formed and legal
            assert((int)b.size() == 9);
            vector<int> pos;
            for (int r = 0; r < 9; ++r) {
                assert((int)b[r].size() == 9);
                assert(count(b[r].begin(), b[r].end(), 'Q') == 1);
                pos.push_back(b[r].find('Q'));
            }
            for (int i = 0; i < 9; ++i)
                for (int j = i + 1; j < 9; ++j)
                    assert(pos[i] != pos[j] && abs(pos[i] - pos[j]) != j - i);
        }
    }
    puts("n-queens: ok");
}
#endif
