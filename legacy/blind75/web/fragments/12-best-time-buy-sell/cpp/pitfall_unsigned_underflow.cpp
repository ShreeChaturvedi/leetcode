// PITFALL PROOF: unsigned diff. Compiles clean, wrong result.
// The bug is logical: a down day makes the subtraction wrap to a huge value.
#include <vector>
#include <algorithm>
#include <cstddef>
#include <cassert>
#include <limits>

// BUG: diff is unsigned, so prices[pos] < lowest underflows
unsigned max_profit(const std::vector<int>& prices) {
    unsigned result = 0;
    int lowest = prices[0];
    for (std::size_t pos = 1; pos < prices.size(); ++pos) {
        unsigned diff = prices[pos] - lowest;   // underflows when prices[pos] < lowest
        if (diff > result) result = diff;
        lowest = std::min(lowest, prices[pos]);
    }
    return result;
}

int main() {
    // real answer is 0, but the down day 2 -> 1 wraps to UINT_MAX
    assert(max_profit({2, 1}) == std::numeric_limits<unsigned>::max());
    return 0;
}
