// PITFALL PROOF: measures the window as i - left instead of i - left + 1.
// Compiles clean, wrong result. The window spans indices left..i inclusive,
// so dropping the + 1 undercounts every window by one.
#include <array>
#include <string>
#include <cstddef>
#include <cassert>

constexpr std::size_t NONE = static_cast<std::size_t>(-1);

int longest_unique_substr(const std::string& str) {
    std::array<std::size_t, 128> last;
    last.fill(NONE);
    std::size_t longest = 0, left = 0;
    for (std::size_t i = 0; i < str.size(); ++i) {
        unsigned char c = str[i];
        if (last[c] != NONE) {
            std::size_t prev = last[c];
            while (left <= prev) last[static_cast<unsigned char>(str[left++])] = NONE;
        }
        if (i - left > longest) longest = i - left;   // BUG: missing the + 1
        last[c] = i;
    }
    return static_cast<int>(longest);
}

int main() {
    assert(longest_unique_substr("abcabcbb") == 2);   // WRONG, correct is 3 (abc)
    assert(longest_unique_substr("bbbbb") == 0);       // WRONG, correct is 1
    return 0;
}
