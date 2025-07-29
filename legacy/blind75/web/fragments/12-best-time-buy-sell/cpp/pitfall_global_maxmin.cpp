// PITFALL PROOF: global max minus min. Compiles clean, wrong result.
// The bug is logical: max and min ignore the buy-before-sell order.
#include <vector>
#include <algorithm>
#include <cassert>

// BUG: sell (max) may fall before buy (min)
int max_profit(std::vector<int>& prices) {
    int hi = *std::max_element(prices.begin(), prices.end());
    int lo = *std::min_element(prices.begin(), prices.end());
    return hi - lo;
}

int main() {
    std::vector<int> falling{7, 6, 4, 3, 1};
    // real answer is 0 (prices only fall), but hi - lo reports 6
    assert(max_profit(falling) == 6);
    return 0;
}
