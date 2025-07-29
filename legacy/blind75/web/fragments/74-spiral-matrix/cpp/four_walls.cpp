#include <cassert>
#include <vector>

// four walls: top, bottom, left, right. peel an edge, pull that wall in.
std::vector<int> spiral_order(const std::vector<std::vector<int>>& matrix) {
    std::vector<int> out;
    int top = 0, bottom = static_cast<int>(matrix.size()) - 1;
    int left = 0, right = static_cast<int>(matrix[0].size()) - 1;
    while (top <= bottom && left <= right) {
        for (int c = left; c <= right; ++c) out.push_back(matrix[top][c]);
        ++top;                                       // top row done, drop it
        for (int r = top; r <= bottom; ++r) out.push_back(matrix[r][right]);
        --right;                                     // right col done, drop it
        if (top <= bottom) {                          // rows left below?
            for (int c = right; c >= left; --c) out.push_back(matrix[bottom][c]);
            --bottom;                                // bottom row done, drop it
        }
        if (left <= right) {                          // columns left?
            for (int r = bottom; r >= top; --r) out.push_back(matrix[r][left]);
            ++left;                                  // left col done, drop it
        }
    }
    return out;
}

int main() {
    assert((spiral_order({{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}})
            == std::vector<int>{1, 2, 3, 4, 8, 12, 11, 10, 9, 5, 6, 7}));
    assert((spiral_order({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}})
            == std::vector<int>{1, 2, 3, 6, 9, 8, 7, 4, 5}));
    assert((spiral_order({{1, 2, 3}}) == std::vector<int>{1, 2, 3}));         // single row
    assert((spiral_order({{1}, {2}, {3}}) == std::vector<int>{1, 2, 3}));     // single column
    assert((spiral_order({{7}}) == std::vector<int>{7}));                     // single cell
    assert((spiral_order({{1, 2}, {3, 4}}) == std::vector<int>{1, 2, 4, 3})); // 2x2
    return 0;
}
