// find-the-winner-of-the-circular-game | LC 1823 | Medium |
// https://leetcode.com/problems/find-the-winner-of-the-circular-game/
// Approaches: 1) Josephus recurrence, O(n) time O(1) space  <- primary, answers the follow-up
//             2) queue simulation, O(n * k) time O(n) space, the literal reading of the rules
//             3) the "% n instead of % i" version of the recurrence, kept as the counterexample
//
// This is Josephus with 1-based labels. The whole trick is to solve it 0-indexed and add 1 at the end.
//
// Derivation. Let f(m) be the 0-based index of the winner among m people seated 0..m-1 with counting
// starting at seat 0. The first elimination is seat (k - 1) % m. What remains is m - 1 people, and if
// you renumber them starting from the seat just after the one eliminated, that is exactly the same
// game on m - 1 people. So if the winner of the smaller game sits at renumbered index f(m - 1), its
// index in the current circle is (f(m - 1) + k) % m:  seat (k-1)%m dies, the new "seat 0" is (k)%m,
// so add k and wrap. Base case f(1) = 0. Answer f(n) + 1.
//
// The wrap must be `% i` with i the CURRENT circle size, not `% n`. Sample 1 (n = 5, k = 2) already
// separates the two, so no separating input has to be invented; SolutionModNWRONG pins it there.
//
// n, k <= 500, so the simulation is fine on the judge too and is worth keeping as the definition of
// record: the recurrence is only trustworthy if it agrees with it, which the tests check exhaustively
// for every (n, k) with n <= 60 and again at n = k = 500.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: Josephus recurrence. Time O(n), Space O(1). PRIMARY.
// (win + k) cannot overflow: win < i <= 500 and k <= 500.
class Solution {
public:
    int findTheWinner(int n, int k) {
        int win = 0;                                       // f(1) = 0
        for (int i = 2; i <= n; ++i) win = (win + k) % i;   // f(i) from f(i-1)
        return win + 1;                                    // back to 1-based labels
    }
};

// ===== Approach 2: queue simulation. Time O(n * k), Space O(n). The rules, transcribed.
// Rotating k - 1 people to the back leaves the k-th at the front, and popping it is the elimination.
// Whoever is at the front afterwards is the "friend immediately clockwise", so the next round starts
// in the right place for free.
class SolutionSim {
public:
    int findTheWinner(int n, int k) {
        queue<int> q;
        for (int i = 1; i <= n; ++i) q.push(i);
        while (q.size() > 1) {
            for (int i = 1; i < k; ++i) { q.push(q.front()); q.pop(); }
            q.pop();
        }
        return q.front();
    }
};

// ===== WRONG: wraps on n rather than on the current circle size. Run against sample 1.
class SolutionModNWRONG {
public:
    int findTheWinner(int n, int k) {
        int win = 0;
        for (int i = 2; i <= n; ++i) win = (win + k) % n;
        return win + 1;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    assert(Solution().findTheWinner(5, 2) == 3);   // sample 1
    assert(Solution().findTheWinner(6, 5) == 1);   // sample 2
    assert(SolutionSim().findTheWinner(5, 2) == 3);
    assert(SolutionSim().findTheWinner(6, 5) == 1);

    // % n instead of % i, separated by sample 1: it says 4, the answer is 3.
    assert(SolutionModNWRONG().findTheWinner(5, 2) == 4);

    assert(Solution().findTheWinner(1, 1) == 1);     // n at the minimum, nobody is eliminated
    assert(Solution().findTheWinner(2, 2) == 1);     // friend 2 is counted second and leaves
    assert(Solution().findTheWinner(500, 1) == 500); // k = 1 kills 1, 2, 3, ... in order
    assert(Solution().findTheWinner(500, 500) == SolutionSim().findTheWinner(500, 500));   // k == n

    {   // the recurrence against the simulation for every legal (n, k) with n <= 60
        for (int n = 1; n <= 60; ++n)
            for (int k = 1; k <= n; ++k)
                assert(Solution().findTheWinner(n, k) == SolutionSim().findTheWinner(n, k));
    }
    {   // k = 2 has the closed form 2*L + 1 where n = 2^m + L and 0 <= L < 2^m
        for (int n = 1; n <= 500; ++n) {
            int p = 1;
            while (p * 2 <= n) p *= 2;
            assert(Solution().findTheWinner(n, 2) == 2 * (n - p) + 1);
        }
    }
    {   // n at the stated limit for a spread of k
        for (int k : {1, 2, 3, 7, 250, 499, 500})
            assert(Solution().findTheWinner(500, k) == SolutionSim().findTheWinner(500, k));
    }
    puts("find-the-winner-of-the-circular-game: ok");
}
#endif
