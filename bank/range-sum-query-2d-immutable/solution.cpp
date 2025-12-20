// range-sum-query-2d-immutable | LC 304 | Medium | https://leetcode.com/problems/range-sum-query-2d-immutable/
// Approaches: 1) row prefix sums, O(rows) per query  2) 2D prefix sums, O(1) per query  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: 2D prefix sums with a zero row and column. Build O(mn), query O(1),
// Space O(mn). PRIMARY. The statement requires O(1) sumRegion.
// pre[i][j] = sum of the rectangle from (0,0) to (i-1,j-1). Inclusion-exclusion:
//   sum(r1,c1,r2,c2) = pre[r2+1][c2+1] - pre[r1][c2+1] - pre[r2+1][c1] + pre[r1][c1]
// The extra row/column of zeros is what removes every r1 == 0 / c1 == 0 special case.
// Bounds: m, n <= 200 and |matrix[i][j]| <= 1e4, so the largest magnitude in pre is
// 200*200*1e4 = 4e8, inside int (2.1e9). Two of those subtracted is still 8e8, no overflow.
class NumMatrix {
public:
    NumMatrix(vector<vector<int>>& matrix) {
        int m = matrix.size(), n = m ? matrix[0].size() : 0;
        pre.assign(m + 1, vector<int>(n + 1, 0));
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j)
                pre[i + 1][j + 1] = matrix[i][j] + pre[i][j + 1] + pre[i + 1][j] - pre[i][j];
    }

    int sumRegion(int row1, int col1, int row2, int col2) {
        return pre[row2 + 1][col2 + 1] - pre[row1][col2 + 1] - pre[row2 + 1][col1] + pre[row1][col1];
    }

private:
    vector<vector<int>> pre;
};

// ===== Approach 1: prefix sums per row, then add up the rows the query spans. Build O(mn),
// query O(rows), Space O(mn). Kept for the derivation: it is the natural first step, it fails
// the stated O(1) requirement, and at 1e4 queries over 200 rows it is 2e6 adds, which is why
// this problem still accepts it in practice even though it is not what is asked for.
class NumMatrixRows {
public:
    NumMatrixRows(vector<vector<int>>& matrix) {
        int m = matrix.size(), n = m ? matrix[0].size() : 0;
        pre.assign(m, vector<int>(n + 1, 0));
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j) pre[i][j + 1] = pre[i][j] + matrix[i][j];
    }

    int sumRegion(int row1, int col1, int row2, int col2) {
        int total = 0;
        for (int i = row1; i <= row2; ++i) total += pre[i][col2 + 1] - pre[i][col1];
        return total;
    }

private:
    vector<vector<int>> pre;
};

#ifndef LEETCODE_SUBMIT
static int bruteSum(const vector<vector<int>>& a, int r1, int c1, int r2, int c2) {
    int s = 0;
    for (int i = r1; i <= r2; ++i)
        for (int j = c1; j <= c2; ++j) s += a[i][j];
    return s;
}

int main() {
    {   // the call sequence from the statement, asserting each return value
        vector<vector<int>> m{{3, 0, 1, 4, 2}, {5, 6, 3, 2, 1}, {1, 2, 0, 1, 5},
                              {4, 1, 0, 1, 7}, {1, 0, 3, 0, 5}};
        NumMatrix nm(m);
        assert(nm.sumRegion(2, 1, 4, 3) == 8);
        assert(nm.sumRegion(1, 1, 2, 2) == 11);
        assert(nm.sumRegion(1, 2, 2, 4) == 12);
        NumMatrixRows nr(m);
        assert(nr.sumRegion(2, 1, 4, 3) == 8);
        assert(nr.sumRegion(1, 1, 2, 2) == 11);
        assert(nr.sumRegion(1, 2, 2, 4) == 12);
        // the whole matrix, a single cell, and a query touching row 0 / col 0
        assert(nm.sumRegion(0, 0, 4, 4) == bruteSum(m, 0, 0, 4, 4));
        assert(nm.sumRegion(3, 4, 3, 4) == 7);
        assert(nm.sumRegion(0, 0, 0, 0) == 3);
        assert(nm.sumRegion(0, 0, 2, 0) == 3 + 5 + 1);
    }
    {   // 1x1, the stated minimum for m and n
        vector<vector<int>> m{{-10000}};
        NumMatrix nm(m);
        assert(nm.sumRegion(0, 0, 0, 0) == -10000);
    }
    {   // negatives everywhere, and a single row / single column matrix
        vector<vector<int>> m{{-1, -2, -3, -4}};
        NumMatrix nm(m);
        assert(nm.sumRegion(0, 0, 0, 3) == -10);
        assert(nm.sumRegion(0, 2, 0, 2) == -3);
        vector<vector<int>> c{{5}, {-5}, {7}};
        NumMatrix nc(c);
        assert(nc.sumRegion(0, 0, 2, 0) == 7);
        assert(nc.sumRegion(1, 0, 1, 0) == -5);
    }
    {   // random small matrices, every possible rectangle, against the O(area) brute
        mt19937 rng(304);
        for (int t = 0; t < 40; ++t) {
            int m = 1 + (int)(rng() % 6), n = 1 + (int)(rng() % 6);
            vector<vector<int>> a(m, vector<int>(n));
            for (auto& row : a) for (int& v : row) v = (int)(rng() % 20001) - 10000;
            NumMatrix nm(a);
            NumMatrixRows nr(a);
            for (int r1 = 0; r1 < m; ++r1)
                for (int r2 = r1; r2 < m; ++r2)
                    for (int c1 = 0; c1 < n; ++c1)
                        for (int c2 = c1; c2 < n; ++c2) {
                            int want = bruteSum(a, r1, c1, r2, c2);
                            assert(nm.sumRegion(r1, c1, r2, c2) == want);
                            assert(nr.sumRegion(r1, c1, r2, c2) == want);
                        }
        }
    }
    {   // the stated limits: 200x200 all at -10^4 then all at +10^4, so the full-matrix sum
        // sits at the extreme magnitude 4e8, plus 10^4 random queries checked against the
        // row-prefix version
        const int m = 200, n = 200;
        vector<vector<int>> lo(m, vector<int>(n, -10000)), hi(m, vector<int>(n, 10000));
        assert(NumMatrix(lo).sumRegion(0, 0, m - 1, n - 1) == -400000000);
        assert(NumMatrix(hi).sumRegion(0, 0, m - 1, n - 1) == 400000000);

        mt19937 rng(3040);
        vector<vector<int>> a(m, vector<int>(n));
        for (auto& row : a) for (int& v : row) v = (int)(rng() % 20001) - 10000;
        NumMatrix nm(a);
        NumMatrixRows nr(a);
        for (int q = 0; q < 10000; ++q) {
            int r1 = rng() % m, r2 = rng() % m, c1 = rng() % n, c2 = rng() % n;
            if (r1 > r2) swap(r1, r2);
            if (c1 > c2) swap(c1, c2);
            assert(nm.sumRegion(r1, c1, r2, c2) == nr.sumRegion(r1, c1, r2, c2));
        }
    }
    puts("range-sum-query-2d-immutable: ok");
}
#endif
