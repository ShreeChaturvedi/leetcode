// first-completely-painted-row-or-column | LC 2661 | Medium |
// https://leetcode.com/problems/first-completely-painted-row-or-column/
// Approaches: 1) value -> cell lookup, count per row and per column, stop at the first full one, O(mn)  <- primary
//             2) same lookup, but score each row/column by the arrival time of its last cell, O(mn)
//
// arr and mat are both permutations of [1, m*n], so a plain array of size m*n+1 indexed by the value
// is the lookup, no hash map. That matters: m and n are each allowed up to 10^5 and only their
// product is bounded by 10^5, so the matrix can be 1 x 100000 and any per-dimension allocation has to
// be O(m + n), not O(m * n) in the wrong shape.
//
// Counting is enough. A row of n cells is complete the moment its count hits n, and since every value
// is painted exactly once the count can only be reached by the cell painted at the current index. So
// the first index at which any counter saturates is the answer. Return the index i, not arr[i].
//
// The degenerate shapes fall out of the same rule and are easy to get wrong: in a 1 x n matrix every
// column has a single cell, so the very first paint completes a column and the answer is 0. Same for
// n x 1 by rows. Nothing special-cases them here, but a solution that only tracks rows, or that
// starts its "complete?" test at index 1, misses them.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: per-row and per-column counters. Time O(mn), Space O(mn) for the lookup. PRIMARY.
class Solution {
public:
    int firstCompleteIndex(vector<int>& arr, vector<vector<int>>& mat) {
        int m = mat.size(), n = mat[0].size();
        vector<int> row(m * n + 1), col(m * n + 1);  // value -> its cell
        for (int r = 0; r < m; ++r)
            for (int c = 0; c < n; ++c) {
                row[mat[r][c]] = r;
                col[mat[r][c]] = c;
            }
        vector<int> rowCnt(m), colCnt(n);
        for (int i = 0;; ++i) {  // guaranteed to terminate: painting everything fills every row
            int v = arr[i];
            if (++rowCnt[row[v]] == n || ++colCnt[col[v]] == m) return i;
        }
    }
};

// ===== Approach 2: last-arrival time per line. Time O(mn), Space O(mn).
// A row is complete at the index where its LAST cell gets painted, so its completion time is the max
// over its cells of "position in arr". The answer is the min of that over all rows and columns. No
// simulation, and it makes clear why the answer is a min of maxes.
class SolutionMaxArrival {
public:
    int firstCompleteIndex(vector<int>& arr, vector<vector<int>>& mat) {
        int m = mat.size(), n = mat[0].size();
        vector<int> when(m * n + 1);  // value -> index in arr
        for (int i = 0; i < (int)arr.size(); ++i) when[arr[i]] = i;

        int best = INT_MAX;
        vector<int> colDone(n, 0);
        for (int r = 0; r < m; ++r) {
            int rowDone = 0;
            for (int c = 0; c < n; ++c) {
                int t = when[mat[r][c]];
                rowDone = max(rowDone, t);
                colDone[c] = max(colDone[c], t);
            }
            best = min(best, rowDone);
        }
        for (int c = 0; c < n; ++c) best = min(best, colDone[c]);
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
namespace {
// paint one cell at a time and rescan the whole grid, straight from the statement
int brute(vector<int> arr, vector<vector<int>> mat) {
    int m = mat.size(), n = mat[0].size();
    vector<vector<bool>> on(m, vector<bool>(n, false));
    for (int i = 0; i < (int)arr.size(); ++i) {
        for (int r = 0; r < m; ++r)
            for (int c = 0; c < n; ++c)
                if (mat[r][c] == arr[i]) on[r][c] = true;
        for (int r = 0; r < m; ++r) {
            bool full = true;
            for (int c = 0; c < n; ++c) full = full && on[r][c];
            if (full) return i;
        }
        for (int c = 0; c < n; ++c) {
            bool full = true;
            for (int r = 0; r < m; ++r) full = full && on[r][c];
            if (full) return i;
        }
    }
    return -1;
}

void check(vector<int> arr, vector<vector<int>> mat, int want) {
    auto a1 = arr, a2 = arr;
    auto m1 = mat, m2 = mat;
    assert(Solution().firstCompleteIndex(a1, m1) == want);
    assert(SolutionMaxArrival().firstCompleteIndex(a2, m2) == want);
    assert(brute(arr, mat) == want);
}
}  // namespace

int main() {
    check({1, 3, 4, 2}, {{1, 4}, {2, 3}}, 2);                          // sample 1
    check({2, 8, 7, 4, 1, 3, 5, 6, 9}, {{3, 2, 5}, {1, 4, 6}, {8, 7, 9}}, 3);  // sample 2

    check({1}, {{1}}, 0);                          // 1 x 1
    check({3, 1, 2}, {{1, 2, 3}}, 0);              // 1 x n: every column is one cell, so index 0
    check({3, 1, 2}, {{1}, {2}, {3}}, 0);          // n x 1: same by rows
    check({1, 2, 3, 4}, {{1, 2}, {3, 4}}, 1);      // a row completes first
    check({2, 4, 1, 3}, {{1, 2}, {3, 4}}, 1);      // a column completes first, same shape

    // painting the diagonal first is the slowest 2x2 order, and the third paint completes a row and
    // a column at once: the shared index is still the answer
    check({1, 4, 3, 2}, {{1, 2}, {3, 4}}, 2);

    // randomised cross-check against the literal simulation
    {
        mt19937 rng(2661);
        for (int t = 0; t < 400; ++t) {
            int m = 1 + (int)(rng() % 4), n = 1 + (int)(rng() % 4);
            vector<int> vals(m * n);
            iota(vals.begin(), vals.end(), 1);
            vector<int> arr = vals;
            shuffle(arr.begin(), arr.end(), rng);
            shuffle(vals.begin(), vals.end(), rng);
            vector<vector<int>> mat(m, vector<int>(n));
            for (int r = 0; r < m; ++r)
                for (int c = 0; c < n; ++c) mat[r][c] = vals[r * n + c];
            int want = brute(arr, mat);
            auto a1 = arr, a2 = arr;
            auto m1 = mat, m2 = mat;
            assert(Solution().firstCompleteIndex(a1, m1) == want);
            assert(SolutionMaxArrival().firstCompleteIndex(a2, m2) == want);
        }
    }

    // m * n at the stated limit, in the shape that punishes an O(m * n) per-dimension allocation:
    // paint column 0 top to bottom first, so the answer is m - 1 and no row is ever close.
    {
        int m = 316, n = 316;  // 99856 <= 10^5
        vector<vector<int>> mat(m, vector<int>(n));
        for (int r = 0; r < m; ++r)
            for (int c = 0; c < n; ++c) mat[r][c] = r * n + c + 1;
        vector<int> arr;
        arr.reserve(m * n);
        for (int r = 0; r < m; ++r) arr.push_back(mat[r][0]);
        for (int r = 0; r < m; ++r)
            for (int c = 1; c < n; ++c) arr.push_back(mat[r][c]);
        auto a1 = arr, a2 = arr;
        auto m1 = mat, m2 = mat;
        assert(Solution().firstCompleteIndex(a1, m1) == m - 1);
        assert(SolutionMaxArrival().firstCompleteIndex(a2, m2) == m - 1);
    }

    // the 1 x 100000 shape the constraints allow, where m and n are wildly unequal
    {
        int m = 1, n = 100000;
        vector<vector<int>> mat(m, vector<int>(n));
        for (int c = 0; c < n; ++c) mat[0][c] = c + 1;
        vector<int> arr(n);
        iota(arr.begin(), arr.end(), 1);
        reverse(arr.begin(), arr.end());
        auto a1 = arr, a2 = arr;
        auto m1 = mat, m2 = mat;
        assert(Solution().firstCompleteIndex(a1, m1) == 0);
        assert(SolutionMaxArrival().firstCompleteIndex(a2, m2) == 0);
    }

    puts("first-completely-painted-row-or-column: ok");
}
#endif
