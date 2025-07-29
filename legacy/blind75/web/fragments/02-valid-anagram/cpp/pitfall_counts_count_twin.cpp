#include <array>
#include <cassert>
#include <string>

// BUGGY ON PURPOSE (pitfall 1): the t loop increments counts, the s table,
// instead of count. count stays all zero.
bool valid_anagram(const std::string& s, const std::string& t) {
    if (s.size() != t.size()) return false;
    std::array<int, 26> counts{};
    std::array<int, 26> count{};
    for (const char c : s) ++counts[c - 'a'];
    for (const char c : t) ++counts[c - 'a'];
    return counts == count;
}

int main() {
    // demonstrates the bug: a real anagram pair is reported false
    assert(!valid_anagram("anagram", "nagaram"));
    // and every other non-empty equal-length pair too
    assert(!valid_anagram("a", "a"));
    return 0;
}
