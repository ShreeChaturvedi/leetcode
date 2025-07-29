// PITFALL PROOF: nums/num near-twin typo. EXPECTED TO FAIL COMPILATION.
// target - nums subtracts a whole std::vector from an int, the loop variable is num.
#include <cstddef>
#include <unordered_map>
#include <vector>

std::vector<int> two_sum(const std::vector<int>& nums, int target) {
    std::unordered_map<int, std::size_t> seen;
    std::size_t i = 0;
    for (const int num : nums) {
        const int need = target - nums;
        if (const auto it = seen.find(need); it != seen.end()) {
            return {static_cast<int>(it->second), static_cast<int>(i)};
        }
        seen[num] = i;
        ++i;
    }
    return {};
}
