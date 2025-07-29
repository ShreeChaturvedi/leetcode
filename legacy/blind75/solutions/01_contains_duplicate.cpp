#include <unordered_set>
#include <vector>
#include <algorithm>
#include <cstddef>

// Approach 1 — time optimized: O(n) time, O(n) space
class ContainsDuplicateTimeOptimized {
public:
    static bool contains_duplicate(const std::vector<int>& nums) {
        std::unordered_set<int> set;
        for (const int num : nums) if (!set.insert(num).second) return true;
        return false;
    }
};

// Approach 2 — space optimized: O(n log n) time, O(1) extra space (sorts in place)
// NOTE: non-const ref because we mutate the input. Copying to keep input intact would be O(n) space.
class ContainsDuplicateSpaceOptimized {
public:
    static bool contains_duplicate(std::vector<int>& nums) {
        std::sort(nums.begin(), nums.end());  // or std::ranges::sort(nums) with #include <ranges>
        for (std::size_t i = 0; i + 1 < nums.size(); ++i) {
            if (nums[i] == nums[i + 1]) return true;
        }
        return false;
    }
};
