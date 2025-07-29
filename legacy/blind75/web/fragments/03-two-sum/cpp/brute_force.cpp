#include <cassert>
#include <cstddef>
#include <vector>

// invariant: when (i, j) is checked, every earlier pair has already failed
std::vector<int> two_sum(const std::vector<int>& nums, int target) {
    for (std::size_t i = 0; i + 1 < nums.size(); ++i) {
        for (std::size_t j = i + 1; j < nums.size(); ++j) {
            if (nums[i] + nums[j] == target) {
                return {static_cast<int>(i), static_cast<int>(j)};
            }
        }
    }
    return {};    // unreachable, exactly one answer is promised
}

int main() {
    assert((two_sum({2, 7, 11, 15}, 9) == std::vector<int>{0, 1}));
    assert((two_sum({3, 2, 4}, 6) == std::vector<int>{1, 2}));
    assert((two_sum({3, 3}, 6) == std::vector<int>{0, 1}));
    assert((two_sum({-3, 4}, 1) == std::vector<int>{0, 1}));    // edge: n = 2, negative value
    return 0;
}
