// PITFALL PROOF: first pass spans the whole ring, [0, n-1], instead of dropping
// the last house at [0, n-2]. Compiles clean, wrong result: the "drop last" pass
// can now take both house 0 and house n-1, the one pair the circle forbids.
#include <cassert>
#include <vector>
#include <algorithm>
#include <cstddef>

int rob_line(const std::vector<int>& nums, std::size_t lo, std::size_t hi) {
    int prev = 0, cur = 0;
    for (std::size_t i = lo; i <= hi; ++i) {
        int take = prev + nums[i];
        prev = cur;
        cur = std::max(cur, take);
    }
    return cur;
}

int rob_bad(const std::vector<int>& nums) {
    std::size_t n = nums.size();
    if (n == 1) return nums[0];
    int drop_last = rob_line(nums, 0, n - 1);   // BUG: should stop at n - 2
    int drop_first = rob_line(nums, 1, n - 1);
    return std::max(drop_last, drop_first);
}

int main() {
    // circle answer for {5,1,1,5} is 6 (the two 5s are adjacent on the ring).
    // the buggy first pass treats it as a straight row, robs house 0 and house 3
    // (5 + 5 = 10), and reports 10.
    assert(rob_bad({5, 1, 1, 5}) == 10);   // wrong; correct is 6
    return 0;
}
