#include <array>
#include <cassert>
#include <string>

// BUGGY ON PURPOSE (pitfall 2): no size gate, early-negative test alone.
// A shorter t whose letters all appear in s never drives a slot negative.
bool valid_anagram(const std::string& s, const std::string& t) {
    std::array<int, 26> counts{};
    for (const char c : s) ++counts[c - 'a'];
    for (const char c : t) {
        if (--counts[c - 'a'] < 0) return false;
    }
    return true;
}

int main() {
    // demonstrates the bug: shorter t slips through
    assert(valid_anagram("ab", "a"));
    // happy path and surplus-letter rejection still behave
    assert(valid_anagram("anagram", "nagaram"));
    assert(!valid_anagram("rat", "car"));
    return 0;
}
