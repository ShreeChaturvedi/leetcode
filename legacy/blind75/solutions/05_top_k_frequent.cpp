#include <unordered_map>
#include <vector>
#include <cstddef>
#include <map>
#include <stdexcept>
#include <functional>

// Ordered-map (bucket-by-frequency) version. Correct, but O(n + d log d) ~ O(n log n).
// The follow-up ("beat n log n") wants the O(n) bucket-VECTOR (frequency-indexed) or an O(n log k) heap.
std::vector<int> topK(const std::vector<int>& nums, const std::size_t k) {
    if (k == 0) return {};
    if (k > nums.size())
        throw std::invalid_argument("k must be <= nums.size()");

    std::unordered_map<int, std::size_t> counts;                    // value -> frequency
    for (const int n : nums) ++counts[n];

    std::map<std::size_t, std::vector<int>, std::greater<>> buckets; // frequency -> values, high first
    for (const auto& [n, count] : counts) buckets[count].push_back(n);

    std::vector<int> result;
    result.reserve(k);
    for (const auto& [count, vals] : buckets) {
        auto it = vals.begin();
        while (result.size() < k && it != vals.end())
            result.push_back(*(it++));
        if (result.size() == k) return result;
    }
    return result;
}
