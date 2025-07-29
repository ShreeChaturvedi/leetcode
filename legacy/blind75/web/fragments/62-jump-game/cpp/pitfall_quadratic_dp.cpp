// PITFALL PROOF: correct answer, but paints every landing spot from every reachable index -> O(n^2).
// The greedy frontier collapses all of this marking into one running max, O(n).
#include <cassert>
#include <vector>
#include <cstddef>

bool can_jump(const std::vector<int>& nums) {
    std::size_t n = nums.size();
    std::vector<bool> reachable(n, false);
    reachable[0] = true;
    for (std::size_t i = 0; i < n; ++i) {
        if (!reachable[i]) {
            continue;
        }
        for (std::size_t j = 1; j <= static_cast<std::size_t>(nums[i]) && i + j < n; ++j) {
            reachable[i + j] = true;            // mark every spot this index can land on
        }
    }
    return reachable[n - 1];
}

int main() {
    assert(can_jump({2, 3, 1, 1, 4}) == true);
    assert(can_jump({3, 2, 1, 0, 4}) == false);
    assert(can_jump({0}) == true);
    assert(can_jump({1, 0, 1}) == false);
    return 0;
}
