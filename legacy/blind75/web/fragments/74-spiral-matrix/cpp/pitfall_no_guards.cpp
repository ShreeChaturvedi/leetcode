// PITFALL PROOF: peels all four edges every lap with no guards. Compiles clean.
// On a lone leftover row, ++top pushes top past bottom and the bottom pass rewalks
// that same row, so cells come out duplicated. Here a single row 1,2,3 -> 1,2,3,2,1.
#include <cassert>
#include <vector>

std::vector<int> spiral_order(const std::vector<std::vector<int>>& matrix) {
    std::vector<int> out;
    int top = 0, bottom = static_cast<int>(matrix.size()) - 1;
    int left = 0, right = static_cast<int>(matrix[0].size()) - 1;
    while (top <= bottom && left <= right) {
        for (int c = left; c <= right; ++c) out.push_back(matrix[top][c]);
        ++top;
        for (int r = top; r <= bottom; ++r) out.push_back(matrix[r][right]);
        --right;
        // BUG: no if (top <= bottom) guard, rewalks the middle row
        for (int c = right; c >= left; --c) out.push_back(matrix[bottom][c]);
        --bottom;
        // BUG: no if (left <= right) guard, rewalks a lone column
        for (int r = bottom; r >= top; --r) out.push_back(matrix[r][left]);
        ++left;
    }
    return out;
}

int main() {
    // a single row is double-walked back to front instead of stopping at 1,2,3
    assert((spiral_order({{1, 2, 3}}) == std::vector<int>{1, 2, 3, 2, 1}));
    return 0;
}
