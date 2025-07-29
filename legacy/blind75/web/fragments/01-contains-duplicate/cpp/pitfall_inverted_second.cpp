// PITFALL SNIPPET (compiles clean, wrong on purpose): inverted insert().second.
// Returns true on the first UNIQUE value instead of the first repeat.
#include <cassert>
#include <unordered_set>
#include <vector>

bool contains_duplicate(const std::vector<int>& nums) {
    std::unordered_set<int> seen;
    for (const int num : nums) {
        if (seen.insert(num).second) return true;   // the bug: missing !
    }
    return false;
}

int main() {
    // demonstrates the bug: all-distinct input reports a duplicate
    assert(contains_duplicate({1, 2}) == true);   // correct code would give false
    return 0;
}
