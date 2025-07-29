// PITFALL PROOF: on a mismatch this resets dp to 0 instead of inheriting the better
// neighbor. That computes the longest common SUBSTRING (contiguous run), not the
// subsequence. For "abcde"/"ace" the longest shared run is a single letter, so the
// answer collapses to 1. Compiles clean, wrong answer.
#include <string>
#include <vector>
#include <algorithm>
#include <cstddef>
#include <cassert>

int lcs_buggy(const std::string& text1, const std::string& text2) {
    std::size_t m = text1.size(), n = text2.size();
    std::vector<std::vector<int>> dp(m + 1, std::vector<int>(n + 1, 0));
    int best = 0;
    for (std::size_t i = 0; i < m; ++i) {
        for (std::size_t j = 0; j < n; ++j) {
            if (text1[i] == text2[j]) {
                dp[i + 1][j + 1] = dp[i][j] + 1;
            } else {
                dp[i + 1][j + 1] = 0;                        // BUG: mismatch restarts the run
            }
            best = std::max(best, dp[i + 1][j + 1]);         // substring uses the max cell
        }
    }
    return best;
}

int main() {
    // subsequence answer is 3, but the reset-to-0 measures the substring: 1
    assert(lcs_buggy("abcde", "ace") == 1);
    return 0;
}
