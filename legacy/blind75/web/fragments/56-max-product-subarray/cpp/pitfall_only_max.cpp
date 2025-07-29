// PITFALL PROOF: tracks only the running max, drops the min. Compiles clean, wrong result.
#include <vector>
#include <algorithm>
#include <cassert>

// BUG: a negative x needs the discarded min to swing back to a large positive
int max_product(const std::vector<int>& nums) {
    int cur_max = nums[0];
    int best = nums[0];
    for (std::size_t i = 1; i < nums.size(); ++i) {
        cur_max = std::max(nums[i], cur_max * nums[i]);
        best = std::max(best, cur_max);
    }
    return best;
}

int main() {
    // whole array is -2 * 3 * -4 = 24, but without the min the two negatives never meet
    assert(max_product({-2, 3, -4}) == 3);
    return 0;
}
