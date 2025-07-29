// Proof for content.html tab "Count + sort".
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <unordered_map>
#include <utility>
#include <vector>

// count, then sort the distinct (value, count) pairs by count, descending
// invariant: pairs holds exactly one entry per distinct value in nums
std::vector<int> top_k_frequent(const std::vector<int>& nums, const std::size_t k) {
    std::unordered_map<int, std::size_t> counts;
    for (const int num : nums) ++counts[num];

    std::vector<std::pair<int, std::size_t>> pairs(counts.begin(), counts.end());
    std::sort(pairs.begin(), pairs.end(),
              [](const auto& a, const auto& b) { return a.second > b.second; });

    std::vector<int> result;
    result.reserve(k);
    for (std::size_t i = 0; i < k; ++i) result.push_back(pairs[i].first);
    return result;
}

namespace {
std::vector<int> normalized(std::vector<int> v) {
    std::sort(v.begin(), v.end());
    return v;
}
}

int main() {
    assert(normalized(top_k_frequent({1, 1, 1, 2, 2, 3}, 2)) == (std::vector<int>{1, 2}));
    assert(normalized(top_k_frequent({1}, 1)) == (std::vector<int>{1}));
    assert(normalized(top_k_frequent({7, 7, 7}, 1)) == (std::vector<int>{7}));           // count == n edge
    assert(normalized(top_k_frequent({4, 4, 5, 6}, 3)) == (std::vector<int>{4, 5, 6}));  // k == distinct
    return 0;
}
