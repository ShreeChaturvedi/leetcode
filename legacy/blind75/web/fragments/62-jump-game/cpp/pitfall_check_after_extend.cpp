// PITFALL PROOF: extends the frontier before checking i. Compiles clean, wrong result.
// A stranded index vouches for itself because reach already absorbed its jump.
#include <cassert>
#include <vector>
#include <algorithm>
#include <cstddef>

// BUG: extend then check, so i is tested against a frontier it just inflated
bool can_jump(const std::vector<int>& nums) {
    std::size_t reach = 0;
    for (std::size_t i = 0; i < nums.size(); ++i) {
        reach = std::max(reach, i + nums[i]);   // extend first...
        if (i > reach) {
            return false;                       // ...check too late
        }
    }
    return true;
}

int main() {
    // [3,2,1,0,4] is unreachable: the 0 at index 3 caps a correct frontier at 3.
    // Extending before the check lets index 4 add 4 + 4 = 8, so this wrongly returns true.
    assert(can_jump({3, 2, 1, 0, 4}) == true);   // WRONG, correct answer is false
    return 0;
}
