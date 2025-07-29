#include <cassert>
#include <vector>
#include <algorithm>

// area = shorter wall height * width, the short wall caps it
// its widest pool is right now, so drop it and step inward
int max_water(const std::vector<int>& heights) {
    int left = 0;
    int right = static_cast<int>(heights.size()) - 1;
    int best = 0;
    while (left < right) {
        int h = std::min(heights[left], heights[right]);
        int area = h * (right - left);
        best = std::max(best, area);
        if (heights[left] < heights[right]) ++left;
        else --right;
    }
    return best;
}

int main() {
    assert(max_water({1, 8, 6, 2, 5, 4, 8, 3, 7}) == 49);   // canonical
    assert(max_water({1, 1}) == 1);                         // edge: n == 2, tie
    assert(max_water({4, 3, 2, 1, 4}) == 16);               // outer walls win
    assert(max_water({2, 3}) == 2);                         // edge: n == 2, distinct
    assert(max_water({1, 2, 3, 4, 5}) == 6);                // monotonic, repeats ++left
    assert(max_water({1, 2, 1}) == 2);                      // inner wall irrelevant
    return 0;
}
