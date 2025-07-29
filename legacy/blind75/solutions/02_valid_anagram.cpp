#include <string>
#include <cstddef>

// O(n) time, O(1) space (fixed 26-slot table)
bool valid_anagram(const std::string& s, const std::string& t) {
    std::size_t counts[26] = {};  // could use std::uint16_t given |s|,|t| < 65535 after <cstdint>, but this is more scalable
    for (std::size_t i = 0; i < s.size(); ++i) ++counts[s[i] - 'a'];
    for (std::size_t i = 0; i < t.size(); ++i) --counts[t[i] - 'a'];  // ok: unsigned underflow is well-defined in C++ (wraps mod 2^N)
    for (int i = 0; i < 26; ++i) {
        if (counts[i]) return false;
    }
    return true;
}
