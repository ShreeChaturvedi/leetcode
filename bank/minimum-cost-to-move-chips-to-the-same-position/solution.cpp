// minimum-cost-to-move-chips-to-the-same-position | LC 1217 | Easy | https://leetcode.com/problems/minimum-cost-to-move-chips-to-the-same-position/
// Approaches: 1) try every existing position as the target, O(n^2)  2) parity counts, O(n)  <- primary
//
// Free moves are +-2, so a chip can reach any position of the same parity for nothing. Cost to
// send a chip from p to target t is therefore ((p - t) mod 2), never |p - t|: position 1 and
// position 1e9 are one step apart, which is exactly what example 3 is testing. Distance is a red
// herring and the values going up to 1e9 exist only to punish anyone who sums distances.
//
// So collapse everything to two piles, even positions and odd positions, and pay 1 per chip in
// the smaller pile. min(evens, odds). Any target of the majority parity is optimal, and one always
// exists among the input positions unless a pile is empty, in which case the answer is 0.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: count parities. Time O(n), Space O(1). PRIMARY.
class Solution {
public:
    int minCostToMoveChips(vector<int>& position) {
        int odd = 0;
        for (int p : position) odd += p & 1;
        return min(odd, (int)position.size() - odd);
    }
};

// ===== Approach 1: brute force over targets. Time O(n^2), Space O(1). Kept because it is what
// makes the parity insight visible: the inner sum only ever depends on (p ^ t) & 1.
class SolutionBrute {
public:
    int minCostToMoveChips(vector<int>& position) {
        int best = INT_MAX;
        for (int t : position) {                        // an optimal target is always some chip's
            int cost = 0;                               // current position, so only these matter
            for (int p : position) cost += (p ^ t) & 1;
            best = min(best, cost);
        }
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
static int both(vector<int> pos) {
    int a = Solution().minCostToMoveChips(pos);
    assert(a == SolutionBrute().minCostToMoveChips(pos));
    return a;
}

int main() {
    assert(both({1,2,3}) == 1);                          // sample 1
    assert(both({2,2,2,3,3}) == 2);                      // sample 2
    assert(both({1,1000000000}) == 1);                   // sample 3: distance is irrelevant
    assert(both({5}) == 0);                              // one chip, already together
    assert(both({4,4,4,4}) == 0);                        // all identical
    assert(both({1,3,5,7,9}) == 0);                      // all odd, all free to gather
    assert(both({2,4,6,8}) == 0);                        // all even
    assert(both({1,2}) == 1);                            // a tie between the two piles

    // Values at the constraint edges, both parities, far apart. Only the parity split matters.
    assert(both({1, 999999999, 1000000000}) == 1);       // two odd, one even
    assert(both({1, 2, 1000000000, 999999999}) == 2);    // 2 vs 2, either target costs 2

    // The naive "sum of absolute distances to the best target" answers 999999999 on sample 3 and
    // something enormous here; the real answer is bounded by n / 2 <= 50.
    {
        vector<int> pos;
        for (int i = 0; i < 50; ++i) { pos.push_back(1); pos.push_back(1000000000); }
        assert(both(pos) == 50);                         // n = 100, the stated limit
    }
    // n at the limit with a lopsided split: 99 odd, 1 even.
    {
        vector<int> pos(99, 7);
        pos.push_back(8);
        assert(both(pos) == 1);
    }
    // Random cross-check of the parity formula against the brute force over targets.
    {
        mt19937 rng(20260727);
        for (int trial = 0; trial < 400; ++trial) {
            int n = 1 + (int)(rng() % 40);
            vector<int> pos(n);
            for (int& p : pos) p = 1 + (int)(rng() % 1000000000);
            both(pos);
        }
    }
    puts("minimum-cost-to-move-chips-to-the-same-position: ok");
}
#endif
