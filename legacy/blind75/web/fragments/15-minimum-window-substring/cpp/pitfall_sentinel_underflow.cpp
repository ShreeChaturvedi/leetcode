// PITFALL PROOF: a size_t best-length sentinel of -1 (wraps to SIZE_MAX) plus a
// "best_len < 0" not-found guard. best_len is unsigned, so the guard is dead code.
// When no window exists best_len stays huge and substr returns garbage.
// This file intentionally trips -Wtype-limits (the always-false unsigned compare IS the
// bug), so build it WITHOUT -Werror:  g++ -std=c++20 -Wall -Wextra pitfall_sentinel_underflow.cpp
#include <cassert>
#include <string>
#include <array>
#include <cstddef>

std::string min_window_buggy(const std::string& s, const std::string& t) {
    std::array<int, 128> need{};
    for (const unsigned char c : t) ++need[c];
    std::size_t required = 0;
    for (const int n : need) if (n > 0) ++required;
    std::array<int, 128> window{};
    std::size_t have = 0, left = 0;
    std::size_t best_len = -1;                            // BUG: unsigned sentinel, wraps to SIZE_MAX
    std::size_t best_left = 0;
    for (std::size_t right = 0; right < s.size(); ++right) {
        unsigned char c = s[right];
        ++window[c];
        if (need[c] > 0 && window[c] == need[c]) ++have;
        while (have == required) {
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
    if (best_len < 0) return "";                          // BUG: unsigned < 0 is never true
    return s.substr(best_left, best_len);
}

int main() {
    // no window exists for ("a","b"); the dead guard is skipped and substr(0, SIZE_MAX)
    // clamps to the whole string, handing back "a" instead of the correct "".
    assert(min_window_buggy("a", "b") == "a");
    return 0;
}
