// coin-change | LC 322 | Medium | https://leetcode.com/problems/coin-change/
// Approaches: 1) BFS over reachable amounts  2) bottom-up unbounded knapsack  <- primary
// C++ only: the DP table is the same everywhere.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: bottom-up DP. Time O(amount * coins), Space O(amount). PRIMARY.
// dp[a] = fewest coins summing to a. Every coin is reusable, so sweep amounts upward and let
// dp[a - c] already include c: that is what makes it unbounded rather than 0/1 knapsack.
// Greedy (take the largest coin first) is wrong: coins {1,3,4}, amount 6 gives 4+1+1 = 3 coins
// instead of 3+3 = 2. The sentinel amount+1 is unreachable, so it doubles as "impossible".
class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        const int INF = amount + 1;
        vector<int> dp(amount + 1, INF);
        dp[0] = 0;
        for (int a = 1; a <= amount; ++a)
            for (int c : coins)
                if (c <= a && dp[a - c] + 1 < dp[a])   // c <= a also guards coins near INT_MAX
                    dp[a] = dp[a - c] + 1;
        return dp[amount] == INF ? -1 : dp[amount];
    }
};

// ===== Approach 1: BFS on the amount graph. Time O(amount * coins), Space O(amount).
// Nodes are amounts, edges are "subtract a coin". The first time BFS reaches 0 it used the
// fewest edges, which is the fewest coins. Same complexity, but it makes the "shortest path"
// reading of the problem explicit and it stops early on easy inputs.
class SolutionBFS {
public:
    int coinChange(vector<int>& coins, int amount) {
        if (amount == 0) return 0;
        vector<char> seen(amount + 1, 0);
        queue<int> q;
        q.push(amount);
        seen[amount] = 1;
        for (int depth = 1; !q.empty(); ++depth) {
            for (int sz = q.size(); sz > 0; --sz) {
                int a = q.front();
                q.pop();
                for (int c : coins) {
                    if (c > a) continue;
                    int nxt = a - c;
                    if (nxt == 0) return depth;
                    if (seen[nxt]) continue;
                    seen[nxt] = 1;
                    q.push(nxt);
                }
            }
        }
        return -1;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> coins, int amount, int want) {
    assert(Solution().coinChange(coins, amount) == want);
    assert(SolutionBFS().coinChange(coins, amount) == want);
}
int main() {
    check({1, 2, 5}, 11, 3);                      // sample 1: 5 + 5 + 1
    check({2}, 3, -1);                            // sample 2: impossible
    check({1}, 0, 0);                             // sample 3: amount 0 needs no coins
    check({1}, 2, 2);
    check({2}, 0, 0);                             // impossible coin, but amount 0 still works
    check({1, 3, 4}, 6, 2);                       // greedy would answer 3
    check({2147483647}, 2, -1);                   // coin at the stated upper bound, no overflow
    check({186, 419, 83, 408}, 6249, 20);         // the classic slow case
    check({5, 10}, 3, -1);                        // every coin larger than the amount
    {                                             // amount at the stated limit
        vector<int> c{1, 2, 5};
        check(c, 10000, 2000);
    }
    {                                             // 12 coins at 10^4: the full stated worst case
        vector<int> c{1, 2, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
        assert(Solution().coinChange(c, 10000) == 272);   // 270 * 37 + 5 + 5; 271 is unreachable
        assert(SolutionBFS().coinChange(c, 10000) == 272);
    }
    puts("coin-change: ok");
}
#endif
