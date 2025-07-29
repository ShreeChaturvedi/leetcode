#include <cassert>
#include <vector>
#include <algorithm>
#include <cstddef>

// intervals sorted by start, non-overlapping. new_iv is inserted and merged, list stays sorted
std::vector<std::vector<int>> insert_interval(
        std::vector<std::vector<int>> ivs, std::vector<int> new_iv) {
    std::vector<std::vector<int>> out;
    std::size_t i = 0, n = ivs.size();
    // phase 1: copy intervals that end before new_iv starts
    while (i < n && ivs[i][1] < new_iv[0]) {
        out.push_back(ivs[i]);
        ++i;
    }
    // phase 2: absorb every overlapper by widening new_iv
    while (i < n && ivs[i][0] <= new_iv[1]) {
        new_iv[0] = std::min(new_iv[0], ivs[i][0]);
        new_iv[1] = std::max(new_iv[1], ivs[i][1]);
        ++i;
    }
    out.push_back(new_iv);
    // phase 3: copy the intervals that start after new_iv ends
    while (i < n) {
        out.push_back(ivs[i]);
        ++i;
    }
    return out;
}

int main() {
    using V = std::vector<std::vector<int>>;
    // leetcode example: touching endpoint [8,10] against a new end of 8 must merge
    assert((insert_interval({{1, 2}, {3, 5}, {6, 7}, {8, 10}, {12, 16}}, {4, 8})
            == V{{1, 2}, {3, 10}, {12, 16}}));
    // simple overlap in the middle
    assert((insert_interval({{1, 3}, {6, 9}}, {2, 5}) == V{{1, 5}, {6, 9}}));
    // empty input: the new interval is the whole answer
    assert((insert_interval({}, {5, 7}) == V{{5, 7}}));
    // new interval before everything, no merge
    assert((insert_interval({{3, 5}, {8, 10}}, {1, 2}) == V{{1, 2}, {3, 5}, {8, 10}}));
    // new interval after everything, no merge
    assert((insert_interval({{1, 2}, {3, 5}}, {8, 10}) == V{{1, 2}, {3, 5}, {8, 10}}));
    // new interval swallows every existing one
    assert((insert_interval({{2, 3}, {5, 6}, {8, 9}}, {1, 10}) == V{{1, 10}}));
    // touching on both sides: [1,2] and [6,8] joined through new [2,6]
    assert((insert_interval({{1, 2}, {6, 8}}, {2, 6}) == V{{1, 8}}));
    return 0;
}
