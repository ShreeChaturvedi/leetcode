// PITFALL PROOF: compares nums[mid] against nums[lo] instead of nums[hi].
// Compiles clean; wrong on a non-rotated array. Only the comparison target is buggy.
#include <cassert>
#include <vector>
#include <cstddef>

int find_min(const std::vector<int>& nums) {
    std::size_t lo = 0;
    std::size_t hi = nums.size() - 1;
    while (lo < hi) {
        std::size_t mid = lo + (hi - lo) / 2;
        if (nums[mid] > nums[lo]) {    // BUG: lo moves, only hi is a fixed reference
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return nums[lo];
}

int main() {
    // non-rotated: every mid beats nums[lo], lo marches right off the true min
    assert(find_min({1, 2, 3, 4, 5}) == 4);   // wrong, true min is 1
    return 0;
}
