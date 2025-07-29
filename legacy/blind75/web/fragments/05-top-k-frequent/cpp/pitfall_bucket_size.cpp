// Pitfall snippet proof: buckets sized n instead of n + 1. Intended bug ONLY.
// Compiles clean. Running top_k_frequent({7, 7, 7}, 1) gives count == n == 3 and
// buckets[3] on a 3-slot vector, out of range, undefined behavior.
// Verified under -fsanitize=address,undefined: the run aborts.
#include <cstddef>
#include <unordered_map>
#include <vector>

std::vector<int> top_k_frequent(const std::vector<int>& nums, const std::size_t k) {
    std::unordered_map<int, std::size_t> counts;
    for (const int num : nums) ++counts[num];

    std::vector<std::vector<int>> buckets(nums.size());   // BUG: needs nums.size() + 1
    for (const auto& [value, count] : counts) buckets[count].push_back(value);

    std::vector<int> result;
    result.reserve(k);
    for (std::size_t c = buckets.size(); c-- > 0;) {
        for (const int value : buckets[c]) {
            result.push_back(value);
            if (result.size() == k) return result;
        }
    }
    return result;
}

int main() {
    top_k_frequent({7, 7, 7}, 1);   // one value fills the array: buckets[n] is past the end
    return 0;
}
