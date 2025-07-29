// PITFALL PROOF: cell dp[i+1][j+1] compares text1[i+1]/text2[j+1] instead of
// text1[i]/text2[j]. The letters sit one index ahead of the cell, so the recurrence
// pairs the wrong characters (and reads text1[m], the trailing '\0', on the last row).
// Compiles clean, wrong answer.
#include <string>
#include <vector>
#include <algorithm>
#include <cstddef>
#include <cassert>

int lcs_buggy(const std::string& text1, const std::string& text2) {
    std::size_t m = text1.size(), n = text2.size();
    std::vector<std::vector<int>> dp(m + 1, std::vector<int>(n + 1, 0));
    for (std::size_t i = 0; i < m; ++i) {
        for (std::size_t j = 0; j < n; ++j) {
            if (text1[i + 1] == text2[j + 1]) {              // BUG: should be text1[i], text2[j]
                dp[i + 1][j + 1] = dp[i][j] + 1;
            } else {
                dp[i + 1][j + 1] = std::max(dp[i][j + 1], dp[i + 1][j]);
            }
        }
    }
    return dp[m][n];
}

int main() {
    // true LCS("stone","longest") is 3 (one); the shifted compare mis-pairs to 4
    assert(lcs_buggy("stone", "longest") == 4);
    return 0;
}
