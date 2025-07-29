// PITFALL PROOF: sort then count, but a duplicate falls into the else and resets the run.
// [1,2,2,3] returns 2, the correct answer is 3. This is also O(n log n), not the asked O(n).
#include <cassert>
#include <vector>
#include <algorithm>
#include <cstddef>

std::size_t longest_consecutive(std::vector<int> nums) {
    if (nums.empty()) return 0;
    std::sort(nums.begin(), nums.end());
    std::size_t best = 1, cur = 1;
    for (std::size_t i = 1; i < nums.size(); ++i) {
        if (nums[i] == nums[i - 1] + 1) ++cur;   // consecutive, extend
        else cur = 1;                            // BUG: an equal neighbor also resets
        best = std::max(best, cur);
    }
    return best;
}

int main() {
    assert(longest_consecutive({100, 4, 200, 1, 3, 2}) == 4u);   // no duplicates: looks fine
    assert(longest_consecutive({1, 2, 2, 3}) == 2u);             // duplicate breaks it: correct is 3
    return 0;
}
