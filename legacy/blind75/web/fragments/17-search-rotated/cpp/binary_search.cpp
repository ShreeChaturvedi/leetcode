#include <cassert>
#include <vector>
#include <cstddef>

// nums was sorted ascending then rotated, all values distinct
// one half of [lo, hi] is always sorted, so test if target sits in it
int search(const std::vector<int>& nums, int target) {
    std::size_t lo = 0, hi = nums.size() - 1;
    while (lo <= hi) {
        std::size_t mid = lo + (hi - lo) / 2;
        if (nums[mid] == target) return static_cast<int>(mid);
        if (nums[lo] <= nums[mid]) {                       // left half sorted
            if (nums[lo] <= target && target < nums[mid]) hi = mid - 1;
            else lo = mid + 1;
        } else {                                           // right half sorted
            if (nums[mid] < target && target <= nums[hi]) lo = mid + 1;
            else hi = mid - 1;
        }
    }
    return -1;
}
// hi = mid - 1 only runs when mid > lo (the sorted-half in-range test needs
// nums[lo] < nums[mid], i.e. lo < mid), so mid >= 1 and the size_t never underflows.

int main() {
    std::vector<int> a = {4, 5, 6, 7, 0, 1, 2};
    assert(search(a, 0) == 4);          // the animation case
    assert(search(a, 4) == 0);          // first element
    assert(search(a, 2) == 6);          // last element
    assert(search(a, 6) == 2);          // in-range test true, then narrows
    assert(search(a, 3) == -1);         // absent

    std::vector<int> b = {5, 6, 7, 0, 1, 2, 4};   // exercises the right-sorted half
    assert(search(b, 4) == 6);          // right half sorted, target inside
    assert(search(b, 6) == 1);          // right half sorted, target outside
    assert(search(b, 5) == 0);

    std::vector<int> one = {5};         // single element
    assert(search(one, 5) == 0);
    assert(search(one, 3) == -1);

    std::vector<int> two = {3, 1};      // two-element rotated window
    assert(search(two, 1) == 1);
    assert(search(two, 3) == 0);

    return 0;
}
