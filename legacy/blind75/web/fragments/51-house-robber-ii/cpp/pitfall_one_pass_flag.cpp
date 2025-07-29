// PITFALL PROOF: one pass with a boolean to "remember" if house 0 was robbed.
// Compiles clean, wrong result. The flag is set the instant house 0 is visited,
// not when it is actually taken, so this degenerates to always banning the last
// house and misses any answer that needs it.
#include <cassert>
#include <vector>
#include <algorithm>
#include <cstddef>

int rob_flag(const std::vector<int>& nums) {
    std::size_t n = nums.size();
    if (n == 1) return nums[0];
    int prev = 0, cur = 0;
    bool took_first = false;
    for (std::size_t i = 0; i < n; ++i) {
        int take = prev + nums[i];
        if (i == 0) took_first = true;
        if (i == n - 1 && took_first) take = cur;   // ban the wrap... always
        prev = cur;
        cur = std::max(cur, take);
    }
    return cur;
}

int main() {
    // the last house holds the prize, so the correct answer robs it: house 1 (or 3)
    // plus house 4 gives 11. the flag never lets the last house in, so it yields 2.
    assert(rob_flag({1, 1, 1, 1, 10}) == 2);   // wrong; correct is 11
    return 0;
}
