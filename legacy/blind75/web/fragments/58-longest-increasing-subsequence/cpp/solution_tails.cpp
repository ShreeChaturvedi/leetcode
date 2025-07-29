#include <cassert>
#include <vector>
#include <algorithm>

// tails[k] = smallest tail of any increasing subsequence of length k + 1
int length_of_lis(const std::vector<int>& nums) {
    std::vector<int> tails;
    for (const int x : nums) {
        auto it = std::lower_bound(tails.begin(), tails.end(), x);
        if (it == tails.end()) {
            tails.push_back(x);
        } else {
            *it = x;
        }
    }
    return static_cast<int>(tails.size());
}

int main() {
    assert(length_of_lis({10, 9, 2, 5, 3, 7, 101, 18}) == 4);   // e.g. 2,5,7,18
    assert(length_of_lis({0, 1, 0, 3, 2, 3}) == 4);             // 0,1,2,3
    assert(length_of_lis({7, 7, 7, 7}) == 1);                   // strictly increasing
    assert(length_of_lis({}) == 0);                             // empty
    assert(length_of_lis({5}) == 1);                            // single element
    assert(length_of_lis({4, 3, 2, 1}) == 1);                   // strictly decreasing
    return 0;
}
