// maximum-height-by-stacking-cuboids | LC 1691 | Hard | https://leetcode.com/problems/maximum-height-by-stacking-cuboids/
// Stack a subset of cuboids, each freely rotatable, with every dimension of the upper <= the lower.
// Approaches: 1) search all 6 orientations of every cuboid over all stack orders, exponential, for the proof
//             2) sort each cuboid's own dimensions, then a 3-key LIS on total height  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: per-cuboid dimension sort + 3-key LIS. Time O(n^2), Space O(n). PRIMARY.
//
// THE INSIGHT IS THE PER-CUBOID SORT, not the LIS. Rotation makes each cuboid a multiset of three
// numbers rather than an ordered triple, and the claim is:
//
//   Some optimal stack orients EVERY cuboid with its dimensions ascending, tallest dimension up.
//
// Proof. Take any valid stack, cuboid 1 on top of 2 on top of ... , with chosen orientations
// o_1 <= o_2 <= ... <= o_s componentwise. Replace each o_i by sort(o_i), the same three numbers in
// ascending order. Two things to check.
//   Validity: componentwise domination survives sorting. For any vector x, its t-th smallest entry
//   is min over t-element index sets S of max_{i in S} x_i. If x <= y componentwise then every such
//   max is <=, hence every min is <=, hence sort(x) <= sort(y) componentwise. So the re-oriented
//   stack is still legal, in the same order, with the same cuboids.
//   Height: after sorting, each cuboid's height is its LARGEST dimension, which is at least whatever
//   its height was before. So the total did not drop.
// A stack of sorted orientations is one particular legal stack, so the best sorted-orientation stack
// equals the global optimum. That kills the 6^n orientation search outright, and it is why example 2
// answers 76 (rotate [76,35,3] to stand on its 35x3 face) rather than 45.
//
// What remains: with orientations fixed, sort the cuboids lexicographically so a legal support
// always appears earlier, and run an LIS-style DP maximizing summed height. All THREE dimensions are
// compared with <=; ties must be allowed or example 3 (six copies of the same box) returns 17
// instead of 102. Dimensions 0 and 1 alone are not enough -- see the [[1,2,9],[2,3,5]] test.
// n <= 100 and each dimension <= 100, so the answer is at most 10^4 and O(n^2) is 10^4 steps.
class Solution {
public:
    int maxHeight(vector<vector<int>>& cuboids) {
        vector<array<int, 3>> c;
        c.reserve(cuboids.size());
        for (auto& v : cuboids) {
            array<int, 3> a{v[0], v[1], v[2]};
            sort(a.begin(), a.end());                 // the whole trick: w <= l <= h, tallest side up
            c.push_back(a);
        }
        sort(c.begin(), c.end());                     // lexicographic: any legal support comes earlier

        int n = (int)c.size(), best = 0;
        vector<int> dp(n);
        for (int i = 0; i < n; ++i) {
            dp[i] = c[i][2];                          // cuboid i alone at the bottom
            for (int j = 0; j < i; ++j)
                if (c[j][0] <= c[i][0] && c[j][1] <= c[i][1] && c[j][2] <= c[i][2])
                    dp[i] = max(dp[i], dp[j] + c[i][2]);
            best = max(best, dp[i]);
        }
        return best;
    }
};

// ===== Approach 1: exhaustive orientation + order search. Time O(n! * 6^n), Space O(n).
// Builds the stack bottom-up, trying every unused cuboid in every one of its 6 orientations. Assumes
// nothing about sorting dimensions, so it is the thing that actually tests the claim above.
// Exponential; usable up to about n = 6.
class SolutionBrute {
public:
    int maxHeight(vector<vector<int>>& cuboids) {
        int n = (int)cuboids.size();
        function<int(int, int, int, int)> rec = [&](int pw, int pl, int ph, int used) {
            int best = 0;
            for (int i = 0; i < n; ++i) {
                if (used >> i & 1) continue;
                array<int, 3> d{cuboids[i][0], cuboids[i][1], cuboids[i][2]};
                sort(d.begin(), d.end());
                do {
                    if (d[0] <= pw && d[1] <= pl && d[2] <= ph)
                        best = max(best, d[2] + rec(d[0], d[1], d[2], used | (1 << i)));
                } while (next_permutation(d.begin(), d.end()));
            }
            return best;
        };
        return rec(INT_MAX, INT_MAX, INT_MAX, 0);
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // sample 1
        vector<vector<int>> c{{50, 45, 20}, {95, 37, 53}, {45, 23, 12}};
        assert(Solution().maxHeight(c) == 190);
        assert(SolutionBrute().maxHeight(c) == 190);
    }
    {   // sample 2: nothing stacks, so the answer is the tallest single dimension available after
        // rotation. Ignoring rotation gives 45 here instead of 76.
        vector<vector<int>> c{{38, 25, 45}, {76, 35, 3}};
        assert(Solution().maxHeight(c) == 76);
        assert(SolutionBrute().maxHeight(c) == 76);
    }
    {   // sample 3: six rotations of the same box. Requires <= (not <) on all three comparisons;
        // a strict LIS returns 17.
        vector<vector<int>> c{{7, 11, 17}, {7, 17, 11}, {11, 7, 17}, {11, 17, 7}, {17, 7, 11}, {17, 11, 7}};
        assert(Solution().maxHeight(c) == 102);
        assert(SolutionBrute().maxHeight(c) == 102);
    }
    {   // SEPARATING CASE for comparing only two of the three dimensions. After the per-cuboid sort
        // these are already [1,2,9] and [2,3,5]; dims 0 and 1 both allow the stack but dim 2 (9 > 5)
        // forbids it, so neither box can sit on the other and the answer is just 9. A 2-key check
        // returns 14.
        vector<vector<int>> c{{1, 2, 9}, {2, 3, 5}};
        assert(Solution().maxHeight(c) == 9);
        assert(SolutionBrute().maxHeight(c) == 9);
    }
    {   // single cuboid: rotate so the tallest dimension is the height
        vector<vector<int>> c{{4, 100, 9}};
        assert(Solution().maxHeight(c) == 100);
        assert(SolutionBrute().maxHeight(c) == 100);
    }
    {   // SEPARATING CASE for greedy "take the tallest, then whatever still fits". The 100-tall
        // sliver blocks everything; the two 60s stack for 120.
        vector<vector<int>> c{{1, 1, 100}, {50, 50, 60}, {50, 50, 60}};
        assert(Solution().maxHeight(c) == 120);
        assert(SolutionBrute().maxHeight(c) == 120);
    }
    {   // input order must not matter, and the input triples arrive unsorted within themselves
        vector<vector<int>> c{{23, 12, 45}, {37, 95, 53}, {20, 50, 45}};
        assert(Solution().maxHeight(c) == 190);       // same three boxes as sample 1, permuted
    }
    {   // randomized agreement with the full orientation search, small n, small dimensions so
        // stacks actually happen
        mt19937 rng(3);
        for (int trial = 0; trial < 250; ++trial) {
            int n = 1 + (int)(rng() % 5);
            vector<vector<int>> c;
            for (int i = 0; i < n; ++i)
                c.push_back({1 + (int)(rng() % 6), 1 + (int)(rng() % 6), 1 + (int)(rng() % 6)});
            vector<vector<int>> a = c, b = c;
            assert(Solution().maxHeight(a) == SolutionBrute().maxHeight(b));
        }
    }
    {   // stress at the stated limits: n = 100 identical maximal cuboids, everything stacks
        vector<vector<int>> c(100, vector<int>{100, 100, 100});
        assert(Solution().maxHeight(c) == 10000);
    }
    {   // stress: 100 cuboids forming one strictly increasing chain, shuffled and each triple
        // scrambled. Every one of them belongs in the stack.
        vector<vector<int>> c;
        int expect = 0;
        for (int i = 1; i <= 100; ++i) { c.push_back({i, i, i}); expect += i; }
        mt19937 rng(5);
        for (auto& v : c) shuffle(v.begin(), v.end(), rng);
        shuffle(c.begin(), c.end(), rng);
        assert(Solution().maxHeight(c) == expect);    // 5050
    }
    puts("maximum-height-by-stacking-cuboids: ok");
}
#endif
