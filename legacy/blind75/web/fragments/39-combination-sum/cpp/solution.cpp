#include <cassert>
#include <cstddef>
#include <vector>

// backtracking from a start index: take candidates[i] and recurse from i (reuse allowed),
// or let the loop move on to i + 1. prune when a candidate would pass the remaining target.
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
        search(cand, target - cand[i], i, path, out);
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
    assert((combination_sum({2, 3, 7}, 7) == vv{{2, 2, 3}, {7}}));
    assert((combination_sum({2, 3, 5}, 8) == vv{{2, 2, 2, 2}, {2, 3, 3}, {3, 5}}));
    assert((combination_sum({2}, 1) == vv{}));               // nothing fits
    assert((combination_sum({7}, 7) == vv{{7}}));            // single candidate equals target
    assert((combination_sum({8}, 7) == vv{}));               // every candidate overshoots
    return 0;
}
