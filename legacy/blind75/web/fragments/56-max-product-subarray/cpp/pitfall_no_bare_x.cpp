// PITFALL PROOF: drops the bare x candidate, so a subarray can never restart. Compiles clean.
#include <vector>
#include <algorithm>
#include <cassert>

// BUG: without x itself, a zero pins both extremes at 0 forever
int max_product(const std::vector<int>& nums) {
    int best = nums[0];
    int cur_max = nums[0];
    int cur_min = nums[0];
    for (std::size_t i = 1; i < nums.size(); ++i) {
        int x = nums[i];
        int prev_max = cur_max;
        cur_max = std::max(prev_max * x, cur_min * x);
        cur_min = std::min(prev_max * x, cur_min * x);
        best = std::max(best, cur_max);
    }
    return best;
}

int main() {
    // [0,2]: the subarray should restart at 2, but 0*2 pins both extremes at 0
    assert(max_product({0, 2}) == 0);
    return 0;
}
