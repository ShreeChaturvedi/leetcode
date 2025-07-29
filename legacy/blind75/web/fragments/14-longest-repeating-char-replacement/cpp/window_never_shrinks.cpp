#include <cassert>
#include <string>
#include <array>
#include <algorithm>

// count[c] = occurrences of letter c in the current window.
// A window is valid iff windowLen - maxFreq <= k: keep the most frequent letter, replace the rest.
// The window only ever grows, or slides right by one when invalid, so its size is monotone.
// maxFreq is never lowered: a stale (too-high) maxFreq can only hold the window at a size already
// reached, never inflate the answer past a real window -> harmless. O(n) time, O(26) space.
int char_replacement(const std::string& s, int k) {
    std::array<int, 26> count{};
    int left = 0, maxFreq = 0, result = 0;
    int n = static_cast<int>(s.size());
    for (int right = 0; right < n; ++right) {
        maxFreq = std::max(maxFreq, ++count[s[right] - 'A']);
        if ((right - left + 1) - maxFreq > k) {        // window invalid -> slide left by one
            --count[s[left] - 'A'];
            ++left;
        }
        result = std::max(result, right - left + 1);
    }
    return result;
}

int main() {
    assert(char_replacement("ABAB", 2) == 4);          // replace both B, or both A
    assert(char_replacement("AABABBA", 1) == 4);       // AABA -> AAAA with one swap
    assert(char_replacement("AAAA", 0) == 4);          // already uniform
    assert(char_replacement("", 0) == 0);              // edge: empty string
    assert(char_replacement("A", 0) == 1);             // edge: single char, no budget
    assert(char_replacement("ABCDE", 0) == 1);         // edge: all distinct, k=0
    return 0;
}
