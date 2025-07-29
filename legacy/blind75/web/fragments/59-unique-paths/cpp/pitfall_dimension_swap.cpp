// PITFALL PROOF: the row models one grid line, so its width is n and the inner loop must
// run to n. Swapping in m midway makes the inner bound c < m. For m < n the loop stops short
// and leaves real columns unfilled, a defined but wrong answer; for m > n it would index past
// the row (out of bounds). This proof uses m < n so the result is defined.
#include <cassert>
#include <vector>

int unique_paths_bug(int m, int n) {
    std::vector<int> row(n, 1);
    for (int r = 1; r < m; ++r) {
        for (int c = 1; c < m; ++c) {          // BUG: bound is m, should be n
            row[c] += row[c - 1];
        }
    }
    return row[n - 1];
}

int main() {
    // 2 x 4 grid, correct answer 4. The inner loop runs c < 2, so only row[1] is ever touched,
    // columns 2 and 3 keep their seed 1, and row[3] is returned as a wrong 1.
    assert(unique_paths_bug(2, 4) == 1);

    return 0;
}
