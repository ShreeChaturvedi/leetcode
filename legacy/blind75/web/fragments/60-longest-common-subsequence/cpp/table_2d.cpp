#include <string>
#include <vector>
#include <algorithm>
#include <cstddef>
#include <cassert>

// dp[i+1][j+1] = LCS length of text1[0..i] and text2[0..j]
int longest_common_subsequence(const std::string& text1, const std::string& text2) {
    std::size_t m = text1.size(), n = text2.size();
    std::vector<std::vector<int>> dp(m + 1, std::vector<int>(n + 1, 0));
    for (std::size_t i = 0; i < m; ++i) {
        for (std::size_t j = 0; j < n; ++j) {
            if (text1[i] == text2[j]) {
                dp[i + 1][j + 1] = dp[i][j] + 1;              // match: diagonal + 1
            } else {
                dp[i + 1][j + 1] = std::max(dp[i][j + 1], dp[i + 1][j]);  // best of up, left
            }
        }
    }
    return dp[m][n];                                          // whole strings, corner
}

int main() {
    assert(longest_common_subsequence("abcde", "ace") == 3);   // the animated case, LCS = ace
    assert(longest_common_subsequence("abc", "abc") == 3);
    assert(longest_common_subsequence("abc", "def") == 0);     // no shared letter
    assert(longest_common_subsequence("a", "a") == 1);
    assert(longest_common_subsequence("bl", "yby") == 1);      // interleaved, LCS = b
    assert(longest_common_subsequence("", "abc") == 0);        // edge: empty prefix
    return 0;
}
