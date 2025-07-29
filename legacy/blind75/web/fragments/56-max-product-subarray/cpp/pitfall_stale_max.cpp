// PITFALL PROOF: the min line multiplies by cur_max after it was already overwritten this
// step, instead of the frozen prev_max. Compiles clean, wrong result.
#include <vector>
#include <algorithm>
#include <cassert>

// BUG: cur_min reads cur_max, which the line above already updated
int max_product(const std::vector<int>& nums) {
    int best = nums[0];
    int cur_max = nums[0];
    int cur_min = nums[0];
    for (std::size_t i = 1; i < nums.size(); ++i) {
        int x = nums[i];
        int prev_max = cur_max;
        cur_max = std::max({x, prev_max * x, cur_min * x});
        cur_min = std::min({x, cur_max * x, cur_min * x});   // meant prev_max
        best = std::max(best, cur_max);
    }
    return best;
}

int main() {
    // correct answer is 81 ((-3)^4). The over-negative min feeds back into the max and
    // inflates it to 729.
    assert(max_product({-3, -3, -3, -3}) == 729);
    return 0;
}
