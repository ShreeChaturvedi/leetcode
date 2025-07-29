// PITFALL PROOF: the else branch does hi = mid - 1, stepping over a mid that is the min.
// Compiles clean; wrong on [3,1,2]. Only the shrink is buggy.
#include <cassert>
#include <vector>
#include <cstddef>

int find_min(const std::vector<int>& nums) {
    std::size_t lo = 0;
    std::size_t hi = nums.size() - 1;
    while (lo < hi) {
        std::size_t mid = lo + (hi - lo) / 2;
        if (nums[mid] > nums[hi]) {
            lo = mid + 1;
        } else {
            hi = mid - 1;              // BUG: mid itself may be the minimum
        }
    }
    return nums[lo];
}

int main() {
    // mid lands on the min (1), then hi = mid - 1 discards it
    assert(find_min({3, 1, 2}) == 3);     // wrong, true min is 1
    return 0;
}
