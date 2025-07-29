// PITFALL PROOF: width as right - left + 1. Compiles clean, overstated result.
// Walls are posts, not cells: the width is the gap right - left. The + 1
// counts a phantom wall and inflates every area.
#include <cassert>
#include <vector>
#include <algorithm>

int max_water(const std::vector<int>& heights) {
    int left = 0;
    int right = static_cast<int>(heights.size()) - 1;
    int best = 0;
    while (left < right) {
        int h = std::min(heights[left], heights[right]);
        int area = h * (right - left + 1);   // BUG: off by one on width
        best = std::max(best, area);
        if (heights[left] < heights[right]) ++left;
        else --right;
    }
    return best;
}

int main() {
    // the real winning pool is 7 * 7 == 49. The + 1 reports 7 * 8 == 56.
    assert(max_water({1, 8, 6, 2, 5, 4, 8, 3, 7}) == 56);
    return 0;
}
