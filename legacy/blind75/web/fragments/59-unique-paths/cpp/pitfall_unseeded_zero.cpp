// PITFALL PROOF: a full 2-D table default-initialized to 0, with only the interior cells
// (r && c) summed. The top row and left column are never seeded to 1, so dp[1][1] = 0 + 0
// and that zero cascades to the corner. Compiles and runs; the answer is a wrong 0.
#include <cassert>
#include <vector>

int unique_paths_bug(int m, int n) {
    std::vector<std::vector<int>> dp(m, std::vector<int>(n, 0));   // BUG: never seeded to 1
    for (int r = 0; r < m; ++r) {
        for (int c = 0; c < n; ++c) {
            if (r && c) {
                dp[r][c] = dp[r - 1][c] + dp[r][c - 1];
            }
        }
    }
    return dp[m - 1][n - 1];
}

int main() {
    // correct answers are 10 and 28; the unseeded table collapses every interior sum to 0.
    assert(unique_paths_bug(3, 4) == 0);
    assert(unique_paths_bug(3, 7) == 0);

    return 0;
}
