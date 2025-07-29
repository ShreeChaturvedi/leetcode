#include <cassert>
#include <vector>
#include <algorithm>
#include <cstddef>

// straight-row robber over houses nums[lo..hi], two rolling sums, O(1) space
int rob_line(const std::vector<int>& nums, std::size_t lo, std::size_t hi) {
    int prev = 0;                       // best loot ending two houses back
    int cur = 0;                        // best loot ending at the previous house
    for (std::size_t i = lo; i <= hi; ++i) {
        int take = prev + nums[i];      // rob house i
        prev = cur;                     // slide the window forward one house
        cur = std::max(cur, take);      // keep the better of skip i or take i
    }
    return cur;
}

// circle: run the linear robber twice, never taking both ends
int rob(const std::vector<int>& nums) {
    std::size_t n = nums.size();
    if (n == 1) return nums[0];         // lone house, no neighbor to fight
    int drop_last = rob_line(nums, 0, n - 2);
    int drop_first = rob_line(nums, 1, n - 1);
    return std::max(drop_last, drop_first);
}

int main() {
    assert(rob({2, 3, 2}) == 3);        // ring of 3: rob the middle
    assert(rob({1, 2, 3, 1}) == 4);     // drop last wins: houses 0 and 2
    assert(rob({1, 2, 3}) == 3);        // drop first wins: house 2
    assert(rob({1, 2}) == 2);           // two houses, take the bigger
    assert(rob({5, 1, 1, 5}) == 6);     // circle keeps the two 5s apart
    assert(rob({7}) == 7);              // single house, the guarded path
    return 0;
}
