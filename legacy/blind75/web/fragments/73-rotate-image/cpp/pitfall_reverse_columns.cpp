// PITFALL PROOF: after a correct transpose, reversing COLUMNS instead of rows.
// Compiles clean; produces a 90 counterclockwise rotation, not clockwise.
#include <cassert>
#include <vector>
#include <utility>
#include <cstddef>

void rotate(std::vector<std::vector<int>>& matrix) {
    std::size_t n = matrix.size();
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = i; j < n; ++j) {
            std::swap(matrix[i][j], matrix[j][i]);
        }
    }
    // BUG: reverse each column (swap top and bottom rows) instead of each row
    for (std::size_t i = 0; i < n / 2; ++i) {
        std::swap(matrix[i], matrix[n - 1 - i]);
    }
}

int main() {
    std::vector<std::vector<int>> a = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    rotate(a);
    // counterclockwise result, the mirror image of the intended clockwise turn
    assert((a == std::vector<std::vector<int>>{{3, 6, 9}, {2, 5, 8}, {1, 4, 7}}));
    return 0;
}
