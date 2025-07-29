// PITFALL PROOF: the take branch recurses from i + 1 instead of i. Compiles clean,
// wrong result. Advancing the index forbids reusing candidates[i], so every reuse
// combination is lost and only the single-use ones survive.
#include <cassert>
#include <cstddef>
#include <vector>

void search(const std::vector<int>& cand, int target, std::size_t start,
            std::vector<int>& path, std::vector<std::vector<int>>& out) {
    if (target == 0) {
        out.push_back(path);
        return;
    }
    for (std::size_t i = start; i < cand.size(); ++i) {
        if (cand[i] > target) {
            continue;
        }
        path.push_back(cand[i]);
        search(cand, target - cand[i], i + 1, path, out);   // BUG: i + 1 kills reuse
        path.pop_back();
    }
}

std::vector<std::vector<int>> combination_sum(const std::vector<int>& cand, int target) {
    std::vector<std::vector<int>> out;
    std::vector<int> path;
    search(cand, target, 0, path, out);
    return out;
}

int main() {
    using vv = std::vector<std::vector<int>>;
    // [2, 2, 3] needs the 2 twice, but i + 1 forbids that, so only [7] survives.
    assert((combination_sum({2, 3, 7}, 7) == vv{{7}}));
    assert((combination_sum({2, 3, 7}, 7) != vv{{2, 2, 3}, {7}}));   // != the correct answer
    return 0;
}
