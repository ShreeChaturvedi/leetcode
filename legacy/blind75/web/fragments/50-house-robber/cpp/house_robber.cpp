#include <vector>
#include <algorithm>
#include <cassert>

// take = best loot if this house is robbed, skip = best if it is not.
// Hold the old pair in temps, then take from old skip, skip from old max.
int rob(const std::vector<int>& nums) {
    int take = 0;
    int skip = 0;
    for (const int value : nums) {
        int prev_take = take;
        int prev_skip = skip;
        take = prev_skip + value;
        skip = std::max(prev_take, prev_skip);
    }
    return std::max(take, skip);
}

int main() {
    assert(rob({2, 7, 9, 3, 1}) == 12);   // rob houses 0, 2, 4 -> 2 + 9 + 1
    assert(rob({1, 2, 3, 1}) == 4);       // rob houses 0, 2 -> 1 + 3
    assert(rob({2, 1, 1, 2}) == 4);       // rob houses 0, 3 -> 2 + 2
    assert(rob({2, 1, 1, 9}) == 11);      // skipping two in a row beats every-other
    assert(rob({5}) == 5);                // single house
    assert(rob({}) == 0);                 // edge: no houses
    return 0;
}
