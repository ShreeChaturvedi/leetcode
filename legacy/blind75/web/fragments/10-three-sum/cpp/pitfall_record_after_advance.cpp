// PITFALL PROOF: advances and dedups l, r BEFORE recording, so the found triplet
// is never stored and a crossed-pointer read sneaks in. Compiles clean, wrong result.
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
                ++l; --r;                                        // BUG: advance first
                while (l < r && nums[l] == nums[l - 1]) ++l;
                while (l < r && nums[r] == nums[r + 1]) --r;
                out.push_back({nums[i], nums[l], nums[r]});       // ...record the wrong triplet
            }
        }
    }
    return out;
}

int main() {
    std::vector<int> a{-1, 0, 1, 2, -1, -4};
    // never stores the real [-1,-1,2], records [-1,0,1] then a crossed-index [-1,1,0]
    assert((three_sum(a) == std::vector<std::vector<int>>{{-1, 0, 1}, {-1, 1, 0}}));
    return 0;
}
