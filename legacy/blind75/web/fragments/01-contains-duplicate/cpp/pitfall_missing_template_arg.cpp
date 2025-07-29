// PITFALL SNIPPET (does not compile, on purpose): std::unordered_set without
// its element type. An empty declaration gives CTAD nothing to deduce from.
#include <unordered_set>
#include <vector>

bool contains_duplicate(const std::vector<int>& nums) {
    std::unordered_set seen;   // the bug: needs std::unordered_set<int>
    for (const int num : nums) {
        if (!seen.insert(num).second) return true;
    }
    return false;
}
