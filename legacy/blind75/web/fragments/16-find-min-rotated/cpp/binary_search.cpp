#include <cassert>
#include <vector>
#include <cstddef>

// smallest value = the single drop in a rotated ascending run
// compare nums[mid] against the fixed right end nums[hi]
int find_min(const std::vector<int>& nums) {
    std::size_t lo = 0;
    std::size_t hi = nums.size() - 1;
    while (lo < hi) {
        std::size_t mid = lo + (hi - lo) / 2;
        if (nums[mid] > nums[hi]) {
            lo = mid + 1;              // min is strictly right of mid
        } else {
            hi = mid;                  // mid may be the min, keep it
        }
    }
    return nums[lo];                   // lo == hi lands on the min
}

int main() {
    assert(find_min({4, 5, 6, 7, 0, 1, 2}) == 0);
    assert(find_min({3, 4, 5, 1, 2}) == 1);
    assert(find_min({1}) == 1);                 // single element
    assert(find_min({1, 2, 3, 4, 5}) == 1);     // not rotated, min at front
    assert(find_min({2, 1}) == 1);              // smallest rotation
    assert(find_min({5, 1, 2, 3, 4}) == 1);     // pivot near the front
    return 0;
}
