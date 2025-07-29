#include <vector>
#include <algorithm>
#include <cstddef>
#include <cassert>

// track the cheapest buy seen so far, best profit if we sell today
int max_profit(const std::vector<int>& prices) {
    int result = 0;
    int lowest = prices[0];
    for (std::size_t pos = 1; pos < prices.size(); ++pos) {
        int diff = prices[pos] - lowest;   // signed, negative on a down day
        if (diff > result) {
            result = diff;                 // a better sell than any before
        }
        lowest = std::min(lowest, prices[pos]);
    }
    return result;
}

int main() {
    assert(max_profit({7, 1, 5, 3, 6, 4}) == 5);   // buy 1 (day 1), sell 6 (day 4)
    assert(max_profit({7, 6, 4, 3, 1}) == 0);      // only falls, no trade
    assert(max_profit({1, 2}) == 1);
    assert(max_profit({5}) == 0);                  // single day, cannot sell
    assert(max_profit({2, 4, 1}) == 2);            // low (1) comes after the best sell
    return 0;
}
