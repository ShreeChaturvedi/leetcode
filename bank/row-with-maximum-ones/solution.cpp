// row-with-maximum-ones | LC 2643 | Easy | https://leetcode.com/problems/row-with-maximum-ones/
// Approaches: 1) one pass, strict > for the tie-break O(m * n)  <- primary
//             2) same scan written with accumulate, for the row sum O(m * n)
// C++ only. O(m * n) is the floor: every cell has to be looked at, so there is no faster approach to
// derive and no brute force worth keeping.
//
// The only thing that can go wrong is the tie-break. "In case there are multiple rows that have the
// maximum count of ones, the row with the smallest row number should be selected", so the comparison
// must be STRICT: `cnt > best` keeps the earliest winner, `cnt >= best` hands the answer to the last
// tied row. Sample 1 is exactly that separating input -- mat = [[0,1],[1,0]], both rows have one 1,
// and the answer is [0,1] not [1,1] -- so there is nothing to invent here; SolutionLastOnTie below is
// asserted against the sample itself.
//
// The other detail is that the return is [rowIndex, count], in that order, and the count is the
// maximum count, not the row index repeated. An all-zero matrix is legal (mat[i][j] is only stated to
// be 0 or 1, nothing forces a 1 to exist), and the answer there is [0, 0]: row 0 wins the tie among
// rows that all have zero ones. Starting best at -1 rather than 0 makes row 0 win by the same rule as
// everyone else instead of by initialisation.
//
// m, n <= 100, so at most 10^4 cells and the count fits in int with room to spare.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: single pass, strict >. Time O(m * n), Space O(1). PRIMARY.
class Solution {
public:
    vector<int> rowAndMaximumOnes(vector<vector<int>>& mat) {
        int bestRow = 0, best = -1;
        for (int i = 0; i < (int)mat.size(); ++i) {
            int cnt = 0;
            for (int v : mat[i]) cnt += v;          // entries are 0/1, so the sum IS the count of ones
            if (cnt > best) { best = cnt; bestRow = i; }   // strict: ties keep the earlier row
        }
        return {bestRow, best};
    }
};

// ===== Approach 2: the same thing with accumulate doing the row sum. Time O(m * n), Space O(1).
// Kept only to make the point that `count(row.begin(), row.end(), 1)` and `accumulate(...)` are the
// same number here precisely because the matrix is binary, and that swapping in count() is what keeps
// working if the statement ever allowed other values.
class SolutionAccumulate {
public:
    vector<int> rowAndMaximumOnes(vector<vector<int>>& mat) {
        vector<int> ans{0, -1};
        for (int i = 0; i < (int)mat.size(); ++i) {
            int cnt = (int)count(mat[i].begin(), mat[i].end(), 1);
            if (cnt > ans[1]) ans = {i, cnt};
        }
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
// ===== WRONG on purpose: >= instead of >, which returns the LAST row holding the maximum.
class SolutionLastOnTie {
public:
    vector<int> rowAndMaximumOnes(vector<vector<int>>& mat) {
        int bestRow = 0, best = -1;
        for (int i = 0; i < (int)mat.size(); ++i) {
            int cnt = 0;
            for (int v : mat[i]) cnt += v;
            if (cnt >= best) { best = cnt; bestRow = i; }
        }
        return {bestRow, best};
    }
};

static void check(vector<vector<int>> mat, const vector<int>& want) {
    assert(Solution().rowAndMaximumOnes(mat) == want);
    assert(SolutionAccumulate().rowAndMaximumOnes(mat) == want);
}

int main() {
    check({{0, 1}, {1, 0}}, {0, 1});                    // sample 1: tie, earliest row wins
    check({{0, 0, 0}, {0, 1, 1}}, {1, 2});              // sample 2
    check({{0, 0}, {1, 1}, {0, 0}}, {1, 2});            // sample 3
    check({{0}}, {0, 0});                               // 1x1 all zero: m = n = 1, no 1 anywhere
    check({{1}}, {0, 1});                               // 1x1 single one
    check({{0, 0}, {0, 0}, {0, 0}}, {0, 0});            // no ones at all: [0, 0], not [0, -1]
    check({{1, 1, 0}, {1, 0, 0}, {1, 1, 0}}, {0, 2});   // max tied between row 0 and row 2
    check({{0, 0, 1}, {1, 1, 1}, {1, 1, 0}}, {1, 3});   // winner in the middle, full row

    {   // the separating case is sample 1 itself, asserted so the tie-break cannot silently flip
        vector<vector<int>> mat{{0, 1}, {1, 0}};
        assert((SolutionLastOnTie().rowAndMaximumOnes(mat) == vector<int>{1, 1}));   // WRONG
        vector<vector<int>> ok{{0, 0, 0}, {0, 1, 1}};
        assert((SolutionLastOnTie().rowAndMaximumOnes(ok) == vector<int>{1, 2}));    // sample 2 passes
    }

    {   // m = n = 100, the stated limit, every cell a 1: every row ties at 100, row 0 must win
        vector<vector<int>> mat(100, vector<int>(100, 1));
        check(mat, {0, 100});
    }
    {   // m = n = 100 with the single densest row last, so the scan cannot stop early
        vector<vector<int>> mat(100, vector<int>(100, 0));
        for (int i = 0; i < 100; ++i)
            for (int j = 0; j < i; ++j) mat[i][j] = 1;   // row i has i ones
        check(mat, {99, 99});
    }
    puts("row-with-maximum-ones: ok");
}
#endif
