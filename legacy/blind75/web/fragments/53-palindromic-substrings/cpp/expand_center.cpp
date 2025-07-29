#include <cassert>
#include <string>
#include <cstddef>

// expand a center outward while both ends match; every step is one more palindrome
int expand(const std::string& s, std::size_t lo, std::size_t hi) {
    int found = 0;
    while (hi < s.size() && s[lo] == s[hi]) {
        ++found;                       // [lo, hi] is a palindrome
        if (lo == 0) break;            // guard: --lo would wrap size_t
        --lo;
        ++hi;
    }
    return found;
}

// try every odd center (c, c) and even center (c, c + 1)
int count_substrings(const std::string& s) {
    int total = 0;
    for (std::size_t c = 0; c < s.size(); ++c) {
        total += expand(s, c, c);
        total += expand(s, c, c + 1);
    }
    return total;
}

int main() {
    assert(count_substrings("abc") == 3);
    assert(count_substrings("aaa") == 6);
    assert(count_substrings("aba") == 4);
    assert(count_substrings("abba") == 6);   // "a","b","b","a","bb","abba"
    assert(count_substrings("") == 0);        // edge: empty string
    assert(count_substrings("a") == 1);       // edge: single character
    return 0;
}
