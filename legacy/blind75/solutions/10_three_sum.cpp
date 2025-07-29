#include <vector>
#include <tuple>
#include <ranges>
#include <cstddef>

// Sort, fix i, two-pointer the remainder for a pair summing to -nums[i]. O(n^2) time, O(1) extra.
// Dedup: skip repeated i's, and after a hit skip repeated left/right values (with bound checks).
// (LeetCode's signature is vector<vector<int>>; tuple is an equivalent own representation.)
std::vector<std::tuple<int, int, int>> three_sum(std::vector<int>& nums) {
    std::ranges::sort(nums);
    std::vector<std::tuple<int, int, int>> result;

    for (std::size_t i = 0; i < nums.size(); ++i) {
        if (i > 0 && nums[i] == nums[i - 1]) continue;          // skip duplicate first element
        std::size_t left = i + 1, right = nums.size() - 1;
        int target = -nums[i];
        while (left < right) {
            int sum = nums[left] + nums[right];
            if (sum < target) ++left;
            else if (sum > target) --right;
            else {
                result.push_back({nums[i], nums[left], nums[right]});
                ++left; --right;
                while (left < right && nums[left]  == nums[left  - 1]) ++left;   // skip dup left
                while (left < right && nums[right] == nums[right + 1]) --right;  // skip dup right
            }
        }
    }
    return result;
}
