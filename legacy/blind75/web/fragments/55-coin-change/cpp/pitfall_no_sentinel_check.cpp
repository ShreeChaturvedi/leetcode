// PITFALL PROOF: fills the table correctly with the amount + 1 sentinel, then returns
// dp[amount] without checking it. Compiles clean, wrong result. An unmakeable amount
// leaves dp[amount] at the sentinel, so this hands back amount + 1 instead of -1.
#include <cassert>
#include <vector>
#include <algorithm>

int coin_change(const std::vector<int>& coins, int amount) {
    std::vector<int> dp(amount + 1, amount + 1);
    dp[0] = 0;
    for (int a = 1; a <= amount; ++a) {
        for (const int c : coins) {
            if (c <= a) {
                dp[a] = std::min(dp[a], dp[a - c] + 1);
            }
        }
    }
    return dp[amount];      // BUG: never converts the untouched sentinel to -1
}

int main() {
    // 3 is unmakeable from a single 2. The sentinel is amount + 1 = 4, so this returns 4.
    assert(coin_change({2}, 3) == 4);      // the leaked sentinel, not -1
    assert(coin_change({2}, 3) != -1);     // != the correct answer

    // reachable amounts are unaffected, which is what makes the bug easy to miss
    assert(coin_change({1, 2, 5}, 11) == 3);

    return 0;
}
