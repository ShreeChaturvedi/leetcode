// PITFALL PROOF: the duplicate-anchor guard compares nums[i] to nums[i + 1],
// not nums[i - 1]. Compiles clean, wrong result: it skips the FIRST anchor of a
// duplicate run and keeps the last, dropping triplets that pair the repeat.
#include <cassert>
#include <vector>
#include <algorithm>
#include <cstddef>

std::vector<std::vector<int>> three_sum(std::vector<int>& nums) {
    std::ranges::sort(nums);
    std::vector<std::vector<int>> out;
    for (std::size_t i = 0; i < nums.size(); ++i) {
        if (nums[i] > 0) break;
        if (i + 1 < nums.size() && nums[i] == nums[i + 1]) continue;  // BUG: i + 1 not i - 1
        std::size_t l = i + 1, r = nums.size() - 1;
        while (l < r) {
            const int sum = nums[i] + nums[l] + nums[r];
            if (sum < 0) ++l;
            else if (sum > 0) --r;
            else {
                out.push_back({nums[i], nums[l], nums[r]});
                ++l; --r;
                while (l < r && nums[l] == nums[l - 1]) ++l;
                while (l < r && nums[r] == nums[r + 1]) --r;
            }
        }
    }
    return out;
}

int main() {
    std::vector<int> a{-1, 0, 1, 2, -1, -4};
    // the first -1 anchor (which could pair the second -1 and the 2) is skipped,
    // so [-1,-1,2] is lost and only [-1,0,1] survives
    assert((three_sum(a) == std::vector<std::vector<int>>{{-1, 0, 1}}));
    return 0;
}
