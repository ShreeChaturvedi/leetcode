// PITFALL PROOF: the low is advanced only when a profit is booked.
// Compiles clean, wrong result. The bug is logical: lowest goes stale on down days.
#include <vector>
#include <algorithm>
#include <cstddef>
#include <cassert>

// BUG: lowest only moves inside the profit branch
int max_profit(const std::vector<int>& prices) {
    int result = 0;
    int lowest = prices[0];
    for (std::size_t pos = 1; pos < prices.size(); ++pos) {
        int diff = prices[pos] - lowest;
        if (diff > result) {
            result = diff;
            lowest = std::min(lowest, prices[pos]);   // stuck inside the branch
        }
    }
    return result;
}

int main() {
    // lowest never leaves 7, so every diff is negative and the answer collapses to 0
    assert(max_profit({7, 1, 5, 3, 6, 4}) == 0);   // correct answer is 5
    return 0;
}
