#include <vector>
#include <algorithm>
#include <cassert>

// Largest product of a contiguous subarray. A negative x swaps the extremes, so carry both
// the running max and min product ending here. Freeze the old max before overwriting it,
// the new min still needs it. O(n) time, O(1) space.
int max_product(const std::vector<int>& nums) {
    int best = nums[0];
    int cur_max = nums[0];
    int cur_min = nums[0];
    for (std::size_t i = 1; i < nums.size(); ++i) {
        int x = nums[i];
        int prev_max = cur_max;
        cur_max = std::max({x, prev_max * x, cur_min * x});
        cur_min = std::min({x, prev_max * x, cur_min * x});
        best = std::max(best, cur_max);
    }
    return best;
}

int main() {
    assert(max_product({2, 3, -2, 4}) == 6);        // subarray [2,3]
    assert(max_product({-2, 3, -4}) == 24);         // whole array, two negatives cancel
    assert(max_product({-2, 0, -1}) == 0);          // zero beats every negative product
    assert(max_product({2, 0, -3, -4}) == 12);      // reset at 0, then [-3,-4]
    assert(max_product({-3, -3, -3, -3}) == 81);    // all four multiply to (-3)^4
    assert(max_product({-5}) == -5);                // edge: single element
    return 0;
}
