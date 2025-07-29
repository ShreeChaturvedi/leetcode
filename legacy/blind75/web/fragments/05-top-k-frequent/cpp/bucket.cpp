// Proof for content.html tab "Bucket by frequency".
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <unordered_map>
#include <vector>

// buckets[c] = values occurring exactly c times, c in 0..n, so n+1 buckets
// invariant: walking c from n down visits values in nonincreasing frequency
std::vector<int> top_k_frequent(const std::vector<int>& nums, const std::size_t k) {
    std::unordered_map<int, std::size_t> counts;
    for (const int num : nums) ++counts[num];

    std::vector<std::vector<int>> buckets(nums.size() + 1);
    for (const auto& [value, count] : counts) buckets[count].push_back(value);

    std::vector<int> result;
    result.reserve(k);
    for (std::size_t c = buckets.size(); c-- > 0;) {   // safe unsigned countdown
        for (const int value : buckets[c]) {
            result.push_back(value);
            if (result.size() == k) return result;
        }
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
    assert(normalized(top_k_frequent({7, 7, 7}, 1)) == (std::vector<int>{7}));           // count == n hits buckets[n]
    assert(normalized(top_k_frequent({4, 4, 5, 6}, 3)) == (std::vector<int>{4, 5, 6}));  // k == distinct
    return 0;
}
