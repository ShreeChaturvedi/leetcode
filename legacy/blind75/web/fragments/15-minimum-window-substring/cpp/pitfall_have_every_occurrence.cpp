// PITFALL PROOF: bumps have on every occurrence of a needed char instead of only
// when window[c] first reaches need[c]. Compiles clean, wrong result.
// have then counts occurrences, not distinct satisfied chars, so it hits required early.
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
    std::size_t best_len = s.size() + 1, best_left = 0;
    for (std::size_t right = 0; right < s.size(); ++right) {
        unsigned char c = s[right];
        ++window[c];
        if (need[c] > 0) ++have;                        // BUG: every occurrence, not first-reach
        while (have == required) {
            if (right - left + 1 < best_len) {
                best_len = right - left + 1;
                best_left = left;
            }
            unsigned char d = s[left];
            --window[d];
            if (need[d] > 0) --have;                    // symmetric buggy decrement
            ++left;
        }
    }
    return best_len == s.size() + 1 ? "" : s.substr(best_left, best_len);
}

int main() {
    // correct answer for ("AABC","ABC") is "ABC"; two A's plus one B trip have == 3
    // while C is still absent, so the buggy version reports the C-less window "AAB".
    assert(min_window_buggy("AABC", "ABC") == "AAB");
    return 0;
}
