// PITFALL PROOF: correct rotation math, but into a freshly allocated matrix.
// Compiles clean and returns the right answer; the flaw is the O(n^2) extra space
// and the return value, when the problem requires an in-place void rotate.
#include <cassert>
#include <vector>
#include <cstddef>

std::vector<std::vector<int>> rotate_copy(const std::vector<std::vector<int>>& matrix) {
    std::size_t n = matrix.size();
    std::vector<std::vector<int>> out(n, std::vector<int>(n));
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = 0; j < n; ++j) {
            out[j][n - 1 - i] = matrix[i][j];   // old (i,j) lands at (j, n-1-i)
        }
    }
    return out;   // BUG: allocates a second grid, violates the in-place constraint
}

int main() {
    std::vector<std::vector<int>> a = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    std::vector<std::vector<int>> out = rotate_copy(a);
    assert((out == std::vector<std::vector<int>>{{7, 4, 1}, {8, 5, 2}, {9, 6, 3}}));
    assert((a == std::vector<std::vector<int>>{{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}));   // original untouched
    return 0;
}
