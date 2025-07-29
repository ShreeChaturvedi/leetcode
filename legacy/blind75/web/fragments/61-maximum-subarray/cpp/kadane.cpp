#include <vector>
#include <algorithm>
#include <cassert>

// Kadane: cur is the largest sum of a subarray ending at i. Restart the run at x
// when the prefix behind it is a net negative, cur = max(x, cur + x), best tracks
// the peak. Seed best and cur at nums[0], never 0, so an all-negative array returns
// its largest element. O(n) time, O(1) space.
int max_subarray(const std::vector<int>& nums) {
    int best = nums[0];
    int cur = nums[0];
    for (std::size_t i = 1; i < nums.size(); ++i) {
        int x = nums[i];
        cur = std::max(x, cur + x);
        best = std::max(best, cur);
    }
    return best;
}

int main() {
    assert(max_subarray({-2, 1, -3, 4, -1, 2, 1, -5, 4}) == 6);   // subarray [4,-1,2,1]
    assert(max_subarray({5, 4, -1, 7, 8}) == 23);                 // whole array
    assert(max_subarray({-3, -1, -2}) == -1);                     // all negative: largest element
    assert(max_subarray({1}) == 1);                               // edge: single element
    assert(max_subarray({-8}) == -8);                             // edge: single negative
    assert(max_subarray({0, -1, 0}) == 0);                        // zero prefix is a harmless tie
    return 0;
}
