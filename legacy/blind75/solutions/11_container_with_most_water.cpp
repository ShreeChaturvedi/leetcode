#include <vector>
#include <algorithm>

// Two-pointer greedy: start widest, move the SHORTER wall inward. O(n) time, O(1) space.
// Correctness (why moving the shorter wall never skips the optimum): see
// ../../misc/two-pointer-greedy-proof.md.
// No overflow: min height <= 1e4, width < 1e5, product < ~1e9 < INT_MAX.
int max_water(const std::vector<int>& heights) {
    int left = 0, right = static_cast<int>(heights.size()) - 1;
    int max_area = 0;
    while (left < right) {
        max_area = std::max(max_area, std::min(heights[left], heights[right]) * (right - left));
        if (heights[left] < heights[right]) ++left;
        else --right;
    }
    return max_area;
}
