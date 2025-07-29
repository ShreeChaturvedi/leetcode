// Pitfall snippet proof: default std::priority_queue (std::less, a MAX-heap) with
// pop-when-over-k. Intended bug ONLY: every pop evicts the highest count, so the
// k LEAST frequent survive. The assert below pins the wrong-answer behavior.
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <queue>
#include <unordered_map>
#include <utility>
#include <vector>

std::vector<int> top_k_frequent(const std::vector<int>& nums, const std::size_t k) {
    std::unordered_map<int, std::size_t> counts;
    for (const int num : nums) ++counts[num];

    using entry = std::pair<std::size_t, int>;   // (count, value)
    std::priority_queue<entry> heap;             // BUG: std::less, max-heap, evicts the strongest
    for (const auto& [value, count] : counts) {
        heap.emplace(count, value);
        if (heap.size() > k) heap.pop();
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
    // correct answer is {1, 2}. the bug keeps the two LEAST frequent, {2, 3}.
    assert(normalized(top_k_frequent({1, 1, 1, 2, 2, 3}, 2)) == (std::vector<int>{2, 3}));
    return 0;
}
