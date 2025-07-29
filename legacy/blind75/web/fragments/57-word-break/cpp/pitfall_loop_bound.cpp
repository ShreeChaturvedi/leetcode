// PITFALL PROOF: outer loop stops at i < n, so the last cut is never filled.
// Compiles clean, always returns false for a non-empty string. There are n + 1
// cut points (0..n) but only n characters, and this loop off-by-ones on that gap.
#include <cassert>
#include <string>
#include <vector>
#include <unordered_set>

bool word_break(const std::string& s, const std::vector<std::string>& dict) {
    std::unordered_set<std::string> words(dict.begin(), dict.end());
    std::size_t n = s.size();
    std::vector<bool> dp(n + 1, false);
    dp[0] = true;
    for (std::size_t i = 1; i < n; ++i) {              // BUG: i < n stops one cut short
        for (std::size_t j = 0; j < i; ++j) {
            if (dp[j] && words.contains(s.substr(j, i - j))) {
                dp[i] = true;
                break;
            }
        }
    }
    return dp[n];                                      // dp[n] never written
}

int main() {
    // dp[8] is never computed, so the target cut stays false
    assert(word_break("leetcode", {"leet", "code"}) == false);
    return 0;
}
