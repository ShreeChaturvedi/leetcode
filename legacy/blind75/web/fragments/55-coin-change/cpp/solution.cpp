#include <cassert>
#include <climits>
#include <vector>
#include <algorithm>

// dp[a] = fewest coins for amount a, sentinel amount + 1 means unreachable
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
    return dp[amount] > amount ? -1 : dp[amount];
}

int main() {
    assert(coin_change({1, 2, 5}, 11) == 3);        // 5 + 5 + 1
    assert(coin_change({2}, 3) == -1);              // 3 is unmakeable from a single 2
    assert(coin_change({1}, 0) == 0);               // zero coins make zero
    assert(coin_change({1, 2, 5}, 7) == 2);         // 5 + 2, the animated case
    assert(coin_change({}, 0) == 0);                // no coins, amount already 0
    assert(coin_change({}, 4) == -1);               // no coins, amount positive
    assert(coin_change({INT_MAX}, 5) == -1);        // huge coin never fits, no overflow

    return 0;
}
