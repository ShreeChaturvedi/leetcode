// PITFALL PROOF: insert before the lookup lets an element match itself.
// Compiles clean on purpose. The asserts pin down the WRONG behavior.
#include <cassert>
#include <cstddef>
#include <unordered_map>
#include <vector>

std::vector<int> two_sum(const std::vector<int>& nums, int target) {
    std::unordered_map<int, std::size_t> seen;
    for (std::size_t i = 0; i < nums.size(); ++i) {
        seen[nums[i]] = i;
        const int need = target - nums[i];
        if (const auto it = seen.find(need); it != seen.end()) {
            return {static_cast<int>(it->second), static_cast<int>(i)};
        }
    }
    return {};
}

int main() {
    assert((two_sum({3, 2, 4}, 6) == std::vector<int>{0, 0}));      // wrong: 3 matched itself
    assert((two_sum({2, 7, 11, 15}, 9) == std::vector<int>{0, 1})); // hides when target != 2 * nums[i]
    return 0;
}
