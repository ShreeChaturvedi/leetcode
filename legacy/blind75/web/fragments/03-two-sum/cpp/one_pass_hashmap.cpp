#include <cassert>
#include <cstddef>
#include <unordered_map>
#include <vector>

// invariant: seen maps value -> index for exactly nums[0..i)
std::vector<int> two_sum(const std::vector<int>& nums, int target) {
    std::unordered_map<int, std::size_t> seen;      // value -> index seen so far
    for (std::size_t i = 0; i < nums.size(); ++i) {
        const int need = target - nums[i];
        if (const auto it = seen.find(need); it != seen.end()) {
            return {static_cast<int>(it->second), static_cast<int>(i)};
        }
        seen[nums[i]] = i;                          // insert AFTER the lookup
    }
    return {};    // unreachable, exactly one answer is promised
}

int main() {
    assert((two_sum({2, 7, 11, 15}, 9) == std::vector<int>{0, 1}));
    assert((two_sum({3, 2, 4}, 6) == std::vector<int>{1, 2}));    // no self-match on the 3
    assert((two_sum({3, 3}, 6) == std::vector<int>{0, 1}));       // same value, distinct indices
    assert((two_sum({-3, 4}, 1) == std::vector<int>{0, 1}));      // edge: n = 2, negative value
    return 0;
}
