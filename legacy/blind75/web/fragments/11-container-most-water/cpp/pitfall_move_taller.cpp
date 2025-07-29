// PITFALL PROOF: advances the TALLER wall. Compiles clean, wrong result.
// The exchange argument only dominates the shorter wall. Moving the taller
// one discards a wall that could still pair with a taller partner.
#include <cassert>
#include <vector>
#include <algorithm>

int max_water(const std::vector<int>& heights) {
    int left = 0;
    int right = static_cast<int>(heights.size()) - 1;
    int best = 0;
    while (left < right) {
        int h = std::min(heights[left], heights[right]);
        int area = h * (right - left);
        best = std::max(best, area);
        if (heights[left] < heights[right]) --right;   // BUG: moves the taller wall
        else ++left;
    }
    return best;
}

int main() {
    // left wall (height 1) is never dropped, so every pool is capped at 1.
    // best stalls at 1 * 8 == 8 instead of the real 49.
    assert(max_water({1, 8, 6, 2, 5, 4, 8, 3, 7}) == 8);
    return 0;
}
