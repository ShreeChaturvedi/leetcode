// nim-game | LC 292 | Easy | https://leetcode.com/problems/nim-game/
// Approaches: 1) losing positions are exactly the multiples of 4, so return n % 4 != 0  <- primary
//             2) the game DP the formula comes from, O(n), only usable for small n
//
// The one-liner is worthless without the induction, so here it is.
// Let win(n) mean "the player about to move from a heap of n wins with optimal play".
//   win(0) = false. Facing an empty heap means the opponent just took the last stone and won.
//   win(n) = win(n-1) == false || win(n-2) == false || win(n-3) == false, for n >= 1, because a
//   move is a win exactly when it hands the opponent a position the opponent loses from.
// Claim: win(n) is false exactly when n % 4 == 0. Strong induction on n.
//   Base: n = 0 is a multiple of 4 and win(0) = false.
//   n % 4 == 0, n > 0: the three reachable heaps n-1, n-2, n-3 leave residues 3, 2, 1 mod 4, all
//     nonzero, so by the hypothesis every one of them is a win FOR THE OPPONENT. Every legal move
//     loses, so win(n) = false.
//   n % 4 != 0: let r = n % 4, which is 1, 2 or 3, all legal move sizes. Take r stones and leave
//     n - r, a multiple of 4, which by the hypothesis the opponent loses from. So win(n) = true.
// The winning strategy hiding in that argument: take r first, then answer every opponent move of k
// with 4 - k. Each round removes exactly 4 stones, the heap stays a multiple of 4 on their turn,
// and you take the last stone.
// n goes up to 2^31 - 1, so the DP is a derivation tool, never a submission: it would need billions
// of iterations and 2 GB of table.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: parity mod 4. Time O(1), Space O(1). PRIMARY.
class Solution {
public:
    bool canWinNim(int n) {
        return n % 4 != 0;
    }
};

// ===== Approach 2: game DP. Time O(n), Space O(n). Not submittable at the real constraint; it is
// here to generate the pattern the formula asserts, and the tests below check the two against each
// other over a few thousand positions.
class SolutionDP {
public:
    bool canWinNim(int n) {
        vector<char> win(n + 1, 0);
        win[0] = 0;                                    // empty heap: the player to move has lost
        for (int i = 1; i <= n; ++i)
            for (int take = 1; take <= 3 && take <= i; ++take)
                if (!win[i - take]) { win[i] = 1; break; }
        return win[n];
    }
};

// ===== WRONG on purpose: "you win when you can clear the heap in one move". Passes all three
// official samples (n = 1 true, n = 2 true, n = 4 false) because none of them is above 4 except the
// losing case itself. Separating input: n = 5, where you take 1, leave 4, and win.
class SolutionAtMostThreeWRONG {
public:
    bool canWinNim(int n) {
        return n <= 3;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    assert(Solution().canWinNim(4) == false);          // sample 1
    assert(Solution().canWinNim(1) == true);           // sample 2, n at the minimum
    assert(Solution().canWinNim(2) == true);           // sample 3
    assert(Solution().canWinNim(3) == true);
    assert(Solution().canWinNim(5) == true);           // take 1, leave the losing 4
    assert(Solution().canWinNim(8) == false);
    assert(Solution().canWinNim(2147483647) == true);  // n at the stated maximum, 2^31-1, 3 mod 4
    assert(Solution().canWinNim(2147483644) == false); // the largest multiple of 4 that fits

    // The formula against the DP it claims to summarise, over every position up to 5000.
    for (int n = 1; n <= 5000; ++n)
        assert(Solution().canWinNim(n) == (bool)SolutionDP().canWinNim(n));

    // And the DP against the raw recurrence, so the DP is not just agreeing with itself.
    {
        const int N = 5000;
        vector<char> win(N + 1, 0);
        for (int i = 1; i <= N; ++i)
            win[i] = (!win[i - 1]) || (i >= 2 && !win[i - 2]) || (i >= 3 && !win[i - 3]);
        for (int i = 0; i <= N; ++i) assert((bool)win[i] == (i % 4 != 0));
    }

    // The clear-it-in-one-move guess agrees on every official sample.
    assert(SolutionAtMostThreeWRONG().canWinNim(4) == false);
    assert(SolutionAtMostThreeWRONG().canWinNim(1) == true);
    assert(SolutionAtMostThreeWRONG().canWinNim(2) == true);
    assert(SolutionAtMostThreeWRONG().canWinNim(5) == false);   // want true

    puts("nim-game: ok");
}
#endif
