// Proof for content.html tab "Min-heap of size k".
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <functional>
#include <queue>
#include <unordered_map>
#include <utility>
#include <vector>

// min-heap of (count, value) capped at k: the root is the weakest of the top k
// std::greater flips the ordering, so top() is the SMALLEST count (a min-heap)
std::vector<int> top_k_frequent(const std::vector<int>& nums, const std::size_t k) {
    std::unordered_map<int, std::size_t> counts;
    for (const int num : nums) ++counts[num];

    using entry = std::pair<std::size_t, int>;  // count first, it drives the ordering
    std::priority_queue<entry, std::vector<entry>, std::greater<>> heap;
    for (const auto& [value, count] : counts) {
        heap.emplace(count, value);
        if (heap.size() > k) heap.pop();        // evict the current weakest
    }

    std::vector<int> result;
    result.reserve(k);
    while (!heap.empty()) {
        result.push_back(heap.top().second);
        heap.pop();
    }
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
