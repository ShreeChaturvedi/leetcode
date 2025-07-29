// PITFALL PROOF: shrinks with if instead of while, so left trims at most one char per
// right and the window never contracts to its minimum. Compiles clean, wrong result.
#include <cassert>
#include <string>
#include <array>
#include <algorithm>
#include <cstddef>

std::string min_window_buggy(const std::string& s, const std::string& t) {
    std::array<int, 128> need{};
    for (const unsigned char c : t) ++need[c];
    std::size_t required = 0;
    for (const int n : need) if (n > 0) ++required;
    std::array<int, 128> window{};
    std::size_t have = 0, left = 0;
    std::size_t best_len = s.size() + 1, best_left = 0;
    for (std::size_t right = 0; right < s.size(); ++right) {
        unsigned char c = s[right];
        ++window[c];
        if (need[c] > 0 && window[c] == need[c]) ++have;
        if (have == required) {                          // BUG: if, shrinks one step only
            if (right - left + 1 < best_len) {
                best_len = right - left + 1;
                best_left = left;
            }
            unsigned char d = s[left];
            --window[d];
            if (need[d] > 0 && window[d] < need[d]) --have;
            ++left;
        }
    }
    return best_len == s.size() + 1 ? "" : s.substr(best_left, best_len);
}

int main() {
    // correct minimum window is "BANC" (len 4); the if-shrink never trims deep enough
    // to reach it and reports the wider "ADOBEC" (len 6) instead.
    assert(min_window_buggy("ADOBECODEBANC", "ABC") == "ADOBEC");
    return 0;
}
