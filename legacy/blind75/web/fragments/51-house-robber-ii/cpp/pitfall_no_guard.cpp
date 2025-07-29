// PITFALL PROOF: the two passes with no single-house guard.
// For n == 1, n - 2 underflows std::size_t to a huge value, so the inclusive
// loop in rob_line walks far off the array (UB / crash). We DEMONSTRATE the
// underflow arithmetically rather than trigger the out-of-bounds read.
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

// BUG: no `if (n == 1)` guard. Safe only when n >= 2.
int rob_no_guard(const std::vector<int>& nums) {
    std::size_t n = nums.size();
    int drop_last = rob_line(nums, 0, n - 2);
    int drop_first = rob_line(nums, 1, n - 1);
    return std::max(drop_last, drop_first);
}

int main() {
    // with two or more houses the missing guard is harmless
    assert(rob_no_guard({1, 2, 3, 1}) == 4);

    // the trap: a lone house. both windows should be empty (answer nums[0]),
    // but n - 2 wraps around because std::size_t is unsigned.
    std::size_t n = 1;
    std::size_t hi = n - 2;                 // underflows to a giant value
    assert(hi > 1000000u);                  // the inclusive loop would run wild
    // so rob_no_guard({7}) is undefined behavior and is NOT called here.
    return 0;
}
