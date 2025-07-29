#include <vector>
#include <cstddef>
#include <cstdint>
#include <algorithm>

// Track lowest price so far; profit if selling today = price - lowest; keep the max. O(n), O(1) space.
// Type design (Shree's choice): output range is Z+ U {0}, so an unsigned result encodes non-negativity.
// Subtraction is done in signed int (promotion) to stay safe, then cast back once known >= 0.
// Caveat: u16 caps at 65535 -> overflows if prices exceed that; uint32_t/size_t avoids the ceiling.

using u16 = std::uint16_t;

u16 max_profit(const std::vector<u16>& prices) {
    u16 result = 0, lowest = prices[0];
    for (std::size_t pos = 1; pos < prices.size(); ++pos) {
        int diff = prices[pos] - lowest;                     // signed via integer promotion
        if (diff > result) result = static_cast<u16>(diff);  // cast safe: diff > result >= 0
        lowest = std::min(lowest, prices[pos]);
    }
    return result;
}
