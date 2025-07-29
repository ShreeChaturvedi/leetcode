// PITFALL PROOF: pop_back is omitted, so the path never unwinds. Compiles clean,
// wrong result. Values pushed by earlier branches leak into every later branch, so
// the recorded combinations carry stale prefixes and overshoot the target.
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
        search(cand, target - cand[i], i, path, out);
        // BUG: path.pop_back() missing, so path keeps growing across siblings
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
    const vv got = combination_sum({2, 3, 7}, 7);
    assert(got != (vv{{2, 2, 3}, {7}}));            // not the correct answer
    // the recorded prefixes are polluted, so the first "combination" already overshoots 7:
    assert(!got.empty());
    int s0 = 0;
    for (const int v : got.front()) {
        s0 += v;
    }
    assert(s0 != 7);                                // stale prefix, sum is wrong
    return 0;
}
