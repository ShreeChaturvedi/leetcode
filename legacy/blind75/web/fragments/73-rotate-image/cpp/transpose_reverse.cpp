#include <cassert>
#include <vector>
#include <algorithm>
#include <utility>
#include <cstddef>

// rotate an n x n image 90 clockwise, in place:
// transpose across the main diagonal, then reverse each row
void rotate(std::vector<std::vector<int>>& matrix) {
    std::size_t n = matrix.size();
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = i; j < n; ++j) {   // j = i, swap each pair once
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
    assert((a == std::vector<std::vector<int>>{{7, 4, 1}, {8, 5, 2}, {9, 6, 3}}));

    std::vector<std::vector<int>> b = {{1, 2}, {3, 4}};
    rotate(b);
    assert((b == std::vector<std::vector<int>>{{3, 1}, {4, 2}}));

    std::vector<std::vector<int>> c = {{5}};   // 1x1 edge case
    rotate(c);
    assert((c == std::vector<std::vector<int>>{{5}}));

    // 4x4 exercises multiple off-diagonal swaps and even n
    std::vector<std::vector<int>> d = {
        {1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}, {13, 14, 15, 16}};
    rotate(d);
    assert((d == std::vector<std::vector<int>>{
        {13, 9, 5, 1}, {14, 10, 6, 2}, {15, 11, 7, 3}, {16, 12, 8, 4}}));

    return 0;
}
