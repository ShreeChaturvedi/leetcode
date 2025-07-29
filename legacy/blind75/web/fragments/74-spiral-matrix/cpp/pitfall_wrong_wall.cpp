// PITFALL PROOF: after walking the top row it shrinks the wrong wall (--bottom instead
// of ++top). Compiles clean, wrong result. The top row is never retired, so it gets
// rewalked and the real bottom row is skipped. Each pass must retire its OWN wall.
#include <algorithm>
#include <cassert>
#include <vector>

std::vector<int> spiral_order(const std::vector<std::vector<int>>& matrix) {
    std::vector<int> out;
    int top = 0, bottom = static_cast<int>(matrix.size()) - 1;
    int left = 0, right = static_cast<int>(matrix[0].size()) - 1;
    while (top <= bottom && left <= right) {
        for (int c = left; c <= right; ++c) out.push_back(matrix[top][c]);
        --bottom;   // BUG: top row was consumed, so top must move (++top), not bottom
        for (int r = top; r <= bottom; ++r) out.push_back(matrix[r][right]);
        --right;
        if (top <= bottom) {
            for (int c = right; c >= left; --c) out.push_back(matrix[bottom][c]);
            --bottom;
        }
        if (left <= right) {
            for (int r = bottom; r >= top; --r) out.push_back(matrix[r][left]);
            ++left;
        }
    }
    return out;
}

int main() {
    const std::vector<int> got = spiral_order({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}});
    const std::vector<int> correct{1, 2, 3, 6, 9, 8, 7, 4, 5};
    assert(got != correct);                                          // broken order
    assert(std::find(got.begin(), got.end(), 9) == got.end());       // real bottom row skipped
    return 0;
}
