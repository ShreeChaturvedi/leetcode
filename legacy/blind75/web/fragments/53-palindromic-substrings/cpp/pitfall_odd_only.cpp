// PITFALL: only odd-length centers. Even palindromes (aa, abba) sit between two indices
// and have no single-index center, so they are all missed. Add expand(s, c, c + 1).
#include <cassert>
#include <string>
#include <cstddef>

int expand(const std::string& s, std::size_t lo, std::size_t hi) {
    int found = 0;
    while (hi < s.size() && s[lo] == s[hi]) {
        ++found;
        if (lo == 0) break;
        --lo;
        ++hi;
    }
    return found;
}

int count_substrings(const std::string& s) {
    int total = 0;
    for (std::size_t c = 0; c < s.size(); ++c) {
        total += expand(s, c, c);      // BUG: no even-center expand(s, c, c + 1)
    }
    return total;
}

int main() {
    assert(count_substrings("aaa") == 4);    // wrong: misses "aa" x2, true answer 6
    assert(count_substrings("abba") == 4);   // wrong: misses "bb" and "abba", true answer 6
    return 0;
}
