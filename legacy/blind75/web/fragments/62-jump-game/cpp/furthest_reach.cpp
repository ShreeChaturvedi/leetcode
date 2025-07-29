#include <cassert>
#include <vector>
#include <algorithm>
#include <cstddef>

// greedy frontier: reach = furthest index reachable so far. If i outruns reach, index i is stranded.
bool can_jump(const std::vector<int>& nums) {
    std::size_t reach = 0;
    for (std::size_t i = 0; i < nums.size(); ++i) {
        if (i > reach) {
            return false;
        }
        reach = std::max(reach, i + nums[i]);
    }
    return true;
}

int main() {
    assert(can_jump({2, 3, 1, 1, 4}) == true);
    assert(can_jump({3, 2, 1, 0, 4}) == false);
    assert(can_jump({0}) == true);              // single index, already at the last
    assert(can_jump({1, 0, 1}) == false);       // 0 at index 1 caps reach at 1
    assert(can_jump({2, 0, 0}) == true);        // first jump clears both zeros
    return 0;
}
