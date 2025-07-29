#include <cassert>
#include <vector>
#include <algorithm>
#include <cstddef>

// nums sorted ascending, then fix i and converge l, r toward a zero sum
std::vector<std::vector<int>> three_sum(std::vector<int>& nums) {
    std::ranges::sort(nums);
    std::vector<std::vector<int>> out;
    for (std::size_t i = 0; i < nums.size(); ++i) {
        if (nums[i] > 0) break;                        // sorted: nothing ahead reaches 0
        if (i > 0 && nums[i] == nums[i - 1]) continue;  // skip duplicate anchor
        std::size_t l = i + 1, r = nums.size() - 1;
        while (l < r) {
            const int sum = nums[i] + nums[l] + nums[r];
            if (sum < 0) ++l;                          // too small, raise the floor
            else if (sum > 0) --r;                     // too big, lower the ceiling
            else {
                out.push_back({nums[i], nums[l], nums[r]});
                ++l; --r;
                while (l < r && nums[l] == nums[l - 1]) ++l;   // skip duplicate l
                while (l < r && nums[r] == nums[r + 1]) --r;   // skip duplicate r
            }
        }
    }
    return out;
}

int main() {
    std::vector<int> a{-1, 0, 1, 2, -1, -4};
    assert((three_sum(a) == std::vector<std::vector<int>>{{-1, -1, 2}, {-1, 0, 1}}));

    std::vector<int> b{0, 1, 1};                       // anchor 1 > 0 breaks, no triplet
    assert(three_sum(b).empty());

    std::vector<int> c{0, 0, 0};                       // all zeros, one triplet
    assert((three_sum(c) == std::vector<std::vector<int>>{{0, 0, 0}}));

    std::vector<int> d{};                              // edge: empty, loop never runs
    assert(three_sum(d).empty());

    std::vector<int> e{-2, 0, 0, 2, 2};                // edge: inner dedup must fire once
    assert((three_sum(e) == std::vector<std::vector<int>>{{-2, 0, 2}}));

    return 0;
}
