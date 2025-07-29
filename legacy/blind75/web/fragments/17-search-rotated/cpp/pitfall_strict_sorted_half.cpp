// PITFALL PROOF: uses strict < to pick the sorted half. Compiles clean, wrong result.
// When the window is two elements mid == lo, so nums[lo] == nums[mid]; strict < is false
// and control wrongly falls to the right-half branch. int indices are used here so the
// miss returns -1 cleanly instead of underflowing, keeping the < vs <= bug isolated.
#include <cassert>
#include <vector>

int search(const std::vector<int>& nums, int target) {
    int lo = 0, hi = static_cast<int>(nums.size()) - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] == target) return mid;
        if (nums[lo] < nums[mid]) {                        // BUG: < should be <=
            if (nums[lo] <= target && target < nums[mid]) hi = mid - 1;
            else lo = mid + 1;
        } else {
            if (nums[mid] < target && target <= nums[hi]) lo = mid + 1;
            else hi = mid - 1;
        }
    }
    return -1;
}

int main() {
    std::vector<int> v = {5, 1, 2, 3, 4};   // rotated, 1 sits at index 1
    assert(search(v, 1) == -1);             // wrong: the correct answer is 1
    assert(search(v, 3) == 3);              // a value the bug does not touch
    return 0;
}
