#include <string>
#include <cstdint>
#include <array>
#include <cstddef>

// Sliding window: last[c] = index of c's last occurrence within the window, or END if not in window.
// On a repeat, advance `left` past the previous occurrence, clearing vacated chars (keeps the
// "in window" invariant: last[c] != END iff c is currently in [left, i)).
// Each index enters/leaves the window once -> O(n) time, O(128) space.
// Kept unsigned output (length is non-negative); u16 ceiling (65535) safely covers any 128/256 alphabet.

using u16 = std::uint16_t;
constexpr std::size_t END = static_cast<std::size_t>(-1);   // dedicated "not in window" sentinel

u16 longest_unique_substr(const std::string& str) {
    std::array<std::size_t, 128> last;
    last.fill(END);
    std::size_t longest = 0, left = 0;
    for (std::size_t i = 0; i < str.size(); ++i) {
        unsigned char c = str[i];                          // cast: signed char >= 0x80 would OOB
        if (last[c] != END) {
            std::size_t prev = last[c];
            while (left <= prev) last[static_cast<unsigned char>(str[left++])] = END;
        }
        if (i - left + 1 > longest) longest = i - left + 1; // if-form avoids std::max(u16,int) mismatch
        last[c] = i;
    }
    return static_cast<u16>(longest);                       // length <= distinct ASCII (<=128)
}
