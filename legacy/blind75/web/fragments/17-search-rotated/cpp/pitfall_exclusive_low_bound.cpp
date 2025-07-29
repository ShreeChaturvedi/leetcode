// PITFALL PROOF: strict < on the low end of the sorted-half range test. Compiles clean,
// wrong result. The low bound is inclusive: a target equal to nums[lo] reads as outside,
// so the half that holds it is dropped. int indices keep the miss clean (no underflow).
#include <cassert>
#include <vector>

int search(const std::vector<int>& nums, int target) {
    int lo = 0, hi = static_cast<int>(nums.size()) - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] == target) return mid;
        if (nums[lo] <= nums[mid]) {                       // left half sorted
            if (nums[lo] < target && target < nums[mid]) hi = mid - 1;   // BUG: low end must be <=
            else lo = mid + 1;
        } else {
            if (nums[mid] < target && target <= nums[hi]) lo = mid + 1;
            else hi = mid - 1;
        }
    }
    return -1;
}

int main() {
    std::vector<int> a = {4, 5, 6, 7, 0, 1, 2};
    assert(search(a, 0) == -1);         // wrong: 0 is at index 4, dropped by the strict low bound
    assert(search(a, 5) == 1);          // target != nums[lo] on its half, so unaffected
    return 0;
}
