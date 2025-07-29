#include <array>
#include <cassert>
#include <string>

// one table, s adds and t removes, anagram leaves all 26 slots at zero
// invariant: counts[i] == occurrences of ('a'+i) in s minus occurrences in t so far
bool valid_anagram(const std::string& s, const std::string& t) {
    if (s.size() != t.size()) return false;
    std::array<int, 26> counts{};
    for (const char c : s) ++counts[c - 'a'];
    for (const char c : t) --counts[c - 'a'];
    for (const int count : counts) {
        if (count != 0) return false;
    }
    return true;
}

int main() {
    assert(valid_anagram("anagram", "nagaram"));
    assert(!valid_anagram("rat", "car"));
    assert(!valid_anagram("ab", "a"));       // edge: size gate fires
    assert(!valid_anagram("a", "ab"));       // edge: gate, other direction
    assert(!valid_anagram("aacc", "ccca"));  // edge: same letters, different counts
    assert(valid_anagram("a", "a"));
    return 0;
}
