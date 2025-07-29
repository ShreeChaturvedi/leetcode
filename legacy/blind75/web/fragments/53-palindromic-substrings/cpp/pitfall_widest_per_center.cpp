// PITFALL: counts at most one palindrome per center instead of one per widening.
// Compiles clean, undercounts. Every expansion step is its own palindrome, not just
// the widest one. Increment inside the loop.
#include <cassert>
#include <string>
#include <cstddef>

int expand(const std::string& s, std::size_t lo, std::size_t hi) {
    int widest = 0;
    while (hi < s.size() && s[lo] == s[hi]) {
        widest = 1;                    // BUG: "this center has a palindrome", scored once
        if (lo == 0) break;
        --lo;
        ++hi;
    }
    return widest;                     // 0 or 1, never the number of widenings
}

int count_substrings(const std::string& s) {
    int total = 0;
    for (std::size_t c = 0; c < s.size(); ++c) {
        total += expand(s, c, c);
        total += expand(s, c, c + 1);
    }
    return total;
}

int main() {
    assert(count_substrings("aaa") == 5);   // wrong: center 1's "a" and "aaa" collapse to one, true answer 6
    assert(count_substrings("aba") == 3);   // wrong: drops the wider "aba", true answer 4
    return 0;
}
