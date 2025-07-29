// PITFALL PROOF: the merged interval is never pushed. Compiles clean, drops [3,10].
// The bug is purely logical: after the overlap loop the widened span lives only in new_iv.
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
    while (i < n && ivs[i][0] <= new_iv[1]) {
        new_iv[0] = std::min(new_iv[0], ivs[i][0]);
        new_iv[1] = std::max(new_iv[1], ivs[i][1]);
        ++i;
    }
    // BUG: forgot out.push_back(new_iv) here, the widened interval vanishes
    while (i < n) {
        out.push_back(ivs[i]);
        ++i;
    }
    return out;
}

int main() {
    using V = std::vector<std::vector<int>>;
    // the merged [3,10] is missing entirely
    assert((insert_interval({{1, 2}, {3, 5}, {6, 7}, {8, 10}, {12, 16}}, {4, 8})
            == V{{1, 2}, {12, 16}}));
    return 0;
}
