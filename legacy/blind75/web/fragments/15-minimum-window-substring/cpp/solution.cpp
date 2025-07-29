#include <cassert>
#include <string>
#include <array>
#include <cstddef>

// need[c] = how many of char c the target t requires
// expand right to cover t, then shrink left to the smallest window
std::string min_window(const std::string& s, const std::string& t) {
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
    return best_len == s.size() + 1 ? "" : s.substr(best_left, best_len);
}

int main() {
    assert(min_window("ADOBECODEBANC", "ABC") == "BANC");   // the worked example
    assert(min_window("a", "a") == "a");                    // single char
    assert(min_window("a", "aa") == "");                    // impossible, need two a's
    assert(min_window("ab", "b") == "b");                   // answer at the end
    assert(min_window("aa", "aa") == "aa");                 // multiplicity
    assert(min_window("bba", "ab") == "ba");                // duplicates and ordering
    assert(min_window("abc", "cba") == "abc");              // t is a permutation of the whole
    return 0;
}
