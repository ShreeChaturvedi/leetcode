#include <unordered_map>
#include <vector>
#include <cstddef>
#include <utility>
#include <optional>

// Basic version: return indices, {-1,-1} if none. O(n) time, O(n) space.
std::vector<int> two_sum(const std::vector<int>& nums, int target) {
    std::unordered_map<int, int> map;                 // value -> index seen so far
    for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
        int comp = target - nums[i];
        if (map.contains(comp)) return {map.at(comp), i};
        map[nums[i]] = i;                             // insert AFTER check: can't reuse same element
    }
    return {-1, -1};
}

// Improved: optional (no sentinel), single find lookup, size_t indices.
std::optional<std::pair<std::size_t, std::size_t>> two_sum_improved(const std::vector<int>& nums, int target) {
    std::unordered_map<int, std::size_t> map;
    for (std::size_t i = 0; i < nums.size(); ++i) {
        int comp = target - nums[i];
        auto it = map.find(comp);                     // search the COMPLEMENT, not nums[i]
        if (it != map.end()) return std::pair{it->second, i};
        map[nums[i]] = i;
    }
    return std::nullopt;
}
