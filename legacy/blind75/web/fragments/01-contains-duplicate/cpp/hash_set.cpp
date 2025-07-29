#include <cassert>
#include <unordered_set>
#include <vector>

// one pass, the first failed insert is the answer
// invariant: seen holds exactly the values of nums[0..i)
bool contains_duplicate(const std::vector<int>& nums) {
    std::unordered_set<int> seen;
    for (const int num : nums) {
        if (!seen.insert(num).second) return true;
    }
    return false;
}

int main() {
    assert(contains_duplicate({1, 2, 3, 1}) == true);
    assert(contains_duplicate({1, 2, 3, 4}) == false);
    assert(contains_duplicate({1, 1, 1, 3, 3, 4, 3, 2, 4, 2}) == true);
    assert(contains_duplicate({7}) == false);           // single element
    assert(contains_duplicate({}) == false);            // empty
    assert(contains_duplicate({-2, -2}) == true);       // negatives
    assert(contains_duplicate({1, 3, 5, 3, 7}) == true); // the animation input
    return 0;
}
