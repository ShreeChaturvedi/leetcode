// PITFALL PROOF: seeds the table with INT_MAX as "infinity". Compiles clean, wrong result.
// When dp[a - c] is still INT_MAX, dp[a - c] + 1 is signed overflow (UB); at -O0 it wraps
// to a large negative, so std::min latches onto garbage and an unmakeable amount reports a
// nonsense negative count instead of -1. Seeding with amount + 1 avoids the overflow entirely.
#include <cassert>
#include <climits>
#include <vector>
#include <algorithm>

int coin_change(const std::vector<int>& coins, int amount) {
    std::vector<int> dp(amount + 1, INT_MAX);   // BUG: sentinel overflows on + 1
    dp[0] = 0;
    for (int a = 1; a <= amount; ++a) {
        for (const int c : coins) {
            if (c <= a) {
                dp[a] = std::min(dp[a], dp[a - c] + 1);
            }
        }
    }
    return dp[amount] > amount ? -1 : dp[amount];
}

int main() {
    // 3 is unmakeable from a single 2, so the correct answer is -1. The overflow instead
    // corrupts dp[3] to a garbage negative, which passes the > amount guard and is returned.
    int r = coin_change({2}, 3);
    assert(r != -1);       // not the correct sentinel answer
    assert(r < 0);         // a nonsense negative from the overflow

    return 0;
}
