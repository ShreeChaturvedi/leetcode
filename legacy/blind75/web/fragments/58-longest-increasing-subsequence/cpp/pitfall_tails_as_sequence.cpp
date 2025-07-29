// PITFALL PROOF: reading the tails array as the actual subsequence. tails.size() is the
// correct LIS length, but tails' CONTENTS need not be a valid subsequence: overwrites can
// leave values from positions that never appear together in order.
#include <cassert>
#include <vector>
#include <algorithm>

std::vector<int> lis_tails(const std::vector<int>& nums) {
    std::vector<int> tails;
    for (const int x : nums) {
        auto it = std::lower_bound(tails.begin(), tails.end(), x);
        if (it == tails.end()) {
            tails.push_back(x);
        } else {
            *it = x;
        }
    }
    return tails;
}

int main() {
    // nums = 2,6,8,3,4,5,1. The real LIS is 2,3,4,5 (length 4).
    std::vector<int> tails = lis_tails({2, 6, 8, 3, 4, 5, 1});
    // the length is right...
    assert(tails.size() == 4);
    // ...but the contents read 1,3,4,5, which is NOT a subsequence of the input in order:
    // the 1 sits at the last position, so no increasing run 1,3,4,5 exists in nums.
    std::vector<int> expected = {1, 3, 4, 5};
    assert(tails == expected);
    return 0;
}
