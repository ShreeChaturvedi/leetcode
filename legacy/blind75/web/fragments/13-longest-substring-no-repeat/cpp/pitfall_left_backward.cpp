// PITFALL PROOF: sets left = last[c] + 1 with no clearing and no max guard.
// Compiles clean, wrong result. When an old occurrence sits behind the current
// left, this rewinds the window backward and re-admits characters it already dropped.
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
            left = last[c] + 1;        // BUG: no max, left can jump backward; last is never cleared
        }
        if (i - left + 1 > longest) longest = i - left + 1;
        last[c] = i;
    }
    return static_cast<int>(longest);
}

int main() {
    assert(longest_unique_substr("abcabcbb") == 3);   // passes: no stale copy ever sits behind left
    // on abba, i=3 finds a's stale copy at 0, behind left=2, and rewinds left to 1,
    // re-admitting b. It returns 3 where the true answer is 2.
    assert(longest_unique_substr("abba") == 3);       // WRONG, correct is 2
    return 0;
}
