#include <string>
#include <array>
#include <algorithm>

// TAUGHT (not yet solved solo — re-derive later for spaced repetition).
// Key insight: a window is valid iff (windowLen - maxFreq) <= k, i.e. you keep the most frequent
// letter and replace the rest. Sliding window that only ever grows/slides:
//   - expand right, update maxFreq
//   - if invalid, slide left by ONE (if, not while) so the window never shrinks
//   - maxFreq is never decreased: a stale (too-high) maxFreq can only hold the window's size,
//     never inflate the answer past a size actually achieved -> harmless.
// O(n) time, O(26) space.
int char_replacement(const std::string& s, int k) {
    std::array<int, 26> count{};                       // letter counts in the current window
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
