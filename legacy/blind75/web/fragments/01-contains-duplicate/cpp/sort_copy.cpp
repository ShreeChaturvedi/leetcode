#include <algorithm>
#include <cassert>
#include <cstddef>
#include <vector>

// sort a copy, keep the caller's array intact
// invariant: after sorting, any duplicate pair is adjacent at some (i, i+1)
bool contains_duplicate(const std::vector<int>& nums) {
    std::vector<int> sorted = nums;
    std::sort(sorted.begin(), sorted.end());
    for (std::size_t i = 0; i + 1 < sorted.size(); ++i) {
        if (sorted[i] == sorted[i + 1]) return true;
    }
    return false;
}

int main() {
    assert(contains_duplicate({1, 2, 3, 1}) == true);
    assert(contains_duplicate({1, 2, 3, 4}) == false);
    assert(contains_duplicate({1, 1, 1, 3, 3, 4, 3, 2, 4, 2}) == true);
    assert(contains_duplicate({7}) == false);       // single element
    assert(contains_duplicate({}) == false);        // empty, guard i + 1 < size() holds
    assert(contains_duplicate({-2, -2}) == true);   // negatives
    return 0;
}
