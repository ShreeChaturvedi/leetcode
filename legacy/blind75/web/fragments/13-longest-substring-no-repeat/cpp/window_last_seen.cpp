#include <array>
#include <string>
#include <cstddef>
#include <cassert>

// Sliding window with a last-seen table. last[c] = index of c while it is inside the window,
// NONE once it leaves. On a repeat, advance left past the previous occurrence, clearing every
// vacated char so last[c] != NONE means exactly "c is currently in [left, i]".
// Each index enters and leaves the window at most once -> O(n) time, O(128) space.
constexpr std::size_t NONE = static_cast<std::size_t>(-1);   // dedicated "not in window" sentinel

int longest_unique_substr(const std::string& str) {
    std::array<std::size_t, 128> last;
    last.fill(NONE);
    std::size_t longest = 0, left = 0;
    for (std::size_t i = 0; i < str.size(); ++i) {
        unsigned char c = str[i];              // cast, a byte over 127 would index out of range
        if (last[c] != NONE) {                 // c already sits in the window
            std::size_t prev = last[c];
            while (left <= prev) last[static_cast<unsigned char>(str[left++])] = NONE;
        }
        if (i - left + 1 > longest) longest = i - left + 1;   // length is right - left + 1
        last[c] = i;
    }
    return static_cast<int>(longest);
}

int main() {
    assert(longest_unique_substr("abcabcbb") == 3);   // abc
    assert(longest_unique_substr("bbbbb") == 1);      // b
    assert(longest_unique_substr("pwwkew") == 3);     // wke
    assert(longest_unique_substr("abba") == 2);       // ab or ba, the case a rewinding left dies on
    assert(longest_unique_substr("dvdf") == 3);       // vdf, a stale copy leaves the window before it recurs
    assert(longest_unique_substr("tmmzuxt") == 5);    // mzuxt
    assert(longest_unique_substr("au") == 2);
    assert(longest_unique_substr(" ") == 1);          // single space, a valid ASCII char
    assert(longest_unique_substr("") == 0);           // edge: empty string
    return 0;
}
