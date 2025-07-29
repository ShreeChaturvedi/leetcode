#include <algorithm>
#include <cassert>
#include <string>

// sort copies, keep the caller's strings intact
// invariant: sorting maps every anagram class to one canonical string
bool valid_anagram(const std::string& s, const std::string& t) {
    std::string a = s;
    std::string b = t;
    std::sort(a.begin(), a.end());
    std::sort(b.begin(), b.end());
    return a == b;
}

int main() {
    assert(valid_anagram("anagram", "nagaram"));
    assert(!valid_anagram("rat", "car"));
    assert(!valid_anagram("ab", "a"));       // edge: t shorter, letters covered by s
    assert(!valid_anagram("aacc", "ccca"));  // edge: same letters, different counts
    assert(valid_anagram("a", "a"));
    return 0;
}
