#include <cassert>
#include <vector>

// dp[r][c] = paths from above + from the left; only the previous row is ever read, so
// collapse the table to one rolling row of width n. row[0] is never rewritten, which keeps
// the left column seeded at 1. The problem guarantees the count fits in a signed 32-bit int.
int unique_paths(int m, int n) {
    std::vector<int> row(n, 1);
    for (int r = 1; r < m; ++r) {
        for (int c = 1; c < n; ++c) {
            row[c] += row[c - 1];
        }
    }
    return row[n - 1];
}

int main() {
    assert(unique_paths(3, 7) == 28);     // C(8, 2)
    assert(unique_paths(3, 2) == 3);      // C(3, 1)
    assert(unique_paths(3, 4) == 10);     // the animated case, C(5, 2)
    assert(unique_paths(1, 1) == 1);      // single cell, one trivial path
    assert(unique_paths(1, 10) == 1);     // single row, only rightward
    assert(unique_paths(10, 1) == 1);     // single column, only downward
    assert(unique_paths(2, 2) == 2);      // two corners

    return 0;
}
