// PITFALL PROOF: strict < leaves touching intervals unmerged. Compiles clean, wrong split.
// The bug is purely logical: an interval whose start equals new_iv[1] fails the strict test.
#include <cassert>
#include <vector>
#include <algorithm>
#include <cstddef>

std::vector<std::vector<int>> insert_interval(
        std::vector<std::vector<int>> ivs, std::vector<int> new_iv) {
    std::vector<std::vector<int>> out;
    std::size_t i = 0, n = ivs.size();
    while (i < n && ivs[i][1] < new_iv[0]) {
        out.push_back(ivs[i]);
        ++i;
    }
    while (i < n && ivs[i][0] < new_iv[1]) {   // BUG: strict <, touching not merged
        new_iv[0] = std::min(new_iv[0], ivs[i][0]);
        new_iv[1] = std::max(new_iv[1], ivs[i][1]);
        ++i;
    }
    out.push_back(new_iv);
    while (i < n) {
        out.push_back(ivs[i]);
        ++i;
    }
    return out;
}

int main() {
    using V = std::vector<std::vector<int>>;
    // [8,10] touches the new end 8 but strict < skips it, so it stays separate
    assert((insert_interval({{1, 2}, {3, 5}, {6, 7}, {8, 10}, {12, 16}}, {4, 8})
            == V{{1, 2}, {3, 8}, {8, 10}, {12, 16}}));
    return 0;
}
