// PITFALL PROOF: inner loop starts at j = 0, so every pair is swapped twice.
// Compiles clean; the transpose cancels itself and only the row reversal survives
// (a horizontal mirror), not a rotation.
#include <cassert>
#include <vector>
#include <algorithm>
#include <utility>
#include <cstddef>

void rotate(std::vector<std::vector<int>>& matrix) {
    std::size_t n = matrix.size();
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = 0; j < n; ++j) {   // BUG: j = 0, not i
            std::swap(matrix[i][j], matrix[j][i]);
        }
    }
    for (std::size_t i = 0; i < n; ++i) {
        std::reverse(matrix[i].begin(), matrix[i].end());
    }
}

int main() {
    std::vector<std::vector<int>> a = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    rotate(a);
    // transpose is a no-op, so only rows get reversed: a horizontal flip, not a rotation
    assert((a == std::vector<std::vector<int>>{{3, 2, 1}, {6, 5, 4}, {9, 8, 7}}));
    return 0;
}
