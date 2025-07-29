// PITFALL PROOF: drops the two inner skip-duplicate loops, so equal values after a
// hit re-emit the identical triplet. Compiles clean, duplicate result.
#include <cassert>
#include <vector>
#include <algorithm>
#include <cstddef>

std::vector<std::vector<int>> three_sum(std::vector<int>& nums) {
    std::ranges::sort(nums);
    std::vector<std::vector<int>> out;
    for (std::size_t i = 0; i < nums.size(); ++i) {
        if (nums[i] > 0) break;
        if (i > 0 && nums[i] == nums[i - 1]) continue;
        std::size_t l = i + 1, r = nums.size() - 1;
        while (l < r) {
            const int sum = nums[i] + nums[l] + nums[r];
            if (sum < 0) ++l;
            else if (sum > 0) --r;
            else {
                out.push_back({nums[i], nums[l], nums[r]});
                ++l; --r;                                // BUG: no inner dup skip
            }
        }
    }
    return out;
}

int main() {
    std::vector<int> a{-2, 0, 0, 2, 2};
    // after the first hit the pointers land on equal values again, so [-2,0,2] repeats
    assert((three_sum(a) == std::vector<std::vector<int>>{{-2, 0, 2}, {-2, 0, 2}}));
    return 0;
}
