// PITFALL PROOF: no start index, every call loops from 0. Compiles clean, wrong result.
// A deeper level can pick a smaller-indexed candidate, so the same multiset is emitted
// in several orders: [2,2,3], [2,3,2] and [3,2,2] are all recorded as distinct results.
#include <cassert>
#include <cstddef>
#include <vector>

void search(const std::vector<int>& cand, int target,
            std::vector<int>& path, std::vector<std::vector<int>>& out) {
    if (target == 0) {
        out.push_back(path);
        return;
    }
    for (std::size_t i = 0; i < cand.size(); ++i) {       // BUG: always from 0, no start
        if (cand[i] > target) {
            continue;
        }
        path.push_back(cand[i]);
        search(cand, target - cand[i], path, out);
        path.pop_back();
    }
}

std::vector<std::vector<int>> combination_sum(const std::vector<int>& cand, int target) {
    std::vector<std::vector<int>> out;
    std::vector<int> path;
    search(cand, target, path, out);
    return out;
}

int main() {
    using vv = std::vector<std::vector<int>>;
    // permutations of {2, 2, 3} all leak through as separate combinations.
    assert((combination_sum({2, 3, 7}, 7) == vv{{2, 2, 3}, {2, 3, 2}, {3, 2, 2}, {7}}));
    return 0;
}
