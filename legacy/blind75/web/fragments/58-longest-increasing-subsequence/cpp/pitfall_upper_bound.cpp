// PITFALL PROOF: upper_bound instead of lower_bound. Compiles clean, wrong result.
// upper_bound lands on the first tail strictly greater than x, so a value equal to an
// existing tail appends rather than overwriting. That measures the longest NON-decreasing
// run and overcounts the strictly increasing length.
#include <cassert>
#include <vector>
#include <algorithm>

int length_of_lis(const std::vector<int>& nums) {
    std::vector<int> tails;
    for (const int x : nums) {
        auto it = std::upper_bound(tails.begin(), tails.end(), x);   // BUG: should be lower_bound
        if (it == tails.end()) {
            tails.push_back(x);
        } else {
            *it = x;
        }
    }
    return static_cast<int>(tails.size());
}

int main() {
    // the strictly increasing LIS of four equal 7s is 1, but upper_bound appends each equal
    // value and reports 4.
    assert(length_of_lis({7, 7, 7, 7}) == 4);   // wrong: this is the non-decreasing length
    assert(length_of_lis({7, 7, 7, 7}) != 1);   // the correct strict answer is 1
    return 0;
}
