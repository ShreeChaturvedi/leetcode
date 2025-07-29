// PITFALL PROOF: reads the answer from dp[m-1][n-1] instead of dp[m][n]. The table is
// (m+1) x (n+1), so dp[m][n] holds the full-string answer; dp[m-1][n-1] drops the last
// letter of each string. Compiles clean, wrong answer.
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
            if (text1[i] == text2[j]) {
                dp[i + 1][j + 1] = dp[i][j] + 1;
            } else {
                dp[i + 1][j + 1] = std::max(dp[i][j + 1], dp[i + 1][j]);
            }
        }
    }
    return dp[m - 1][n - 1];                                  // BUG: full answer is dp[m][n]
}

int main() {
    // true LCS("abcde","ace") is 3; dropping the last row/col undercounts to 2
    assert(lcs_buggy("abcde", "ace") == 2);
    return 0;
}
