// last-stone-weight-ii | LC 1049 | Medium | https://leetcode.com/problems/last-stone-weight-ii/
// Approaches: 1) subset sum via bitset, O(n * sum / 64)  <- primary
//             2) the same subset sum as an explicit boolean knapsack, O(n * sum)
//             3) the greedy max-heap simulation from Last Stone Weight I, kept as the counterexample
//
// The reduction IS the problem. Smashing x against y leaves y - x, so every stone ends up in the final
// expression with a + or a - sign, and conversely any assignment of signs (with the result taken as an
// absolute value) is realisable by some order of smashes. So the game is: split the stones into two
// groups A and B and minimise |sum(A) - sum(B)|. Writing S for the total and s for sum(A), that is
// min |S - 2s| over all subset sums s, which is minimised by the largest reachable s <= S / 2. Partition
// / subset sum in disguise, and the answer is S - 2 * bestS.
//
// n <= 30 and stones[i] <= 100, so S <= 3000 and the knapsack table is tiny; 2^30 subsets is not.
//
// Two traps:
//   * The greedy from Last Stone Weight I (always smash the two heaviest) is a different problem and
//     does not optimise this one. It happens to be right on example 1 and wrong on example 2, where it
//     returns 9 against the true 5, so the official samples already separate it.
//     SolutionGreedyWRONG below pins both.
//   * In the knapsack loop, j must descend. Ascending j lets a stone be reused, turning this into an
//     unbounded knapsack: on example 2 that reaches 33 + 21 + 21 = 75 and answers 1 instead of 5.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: reachable subset sums in a bitset. Time O(n * sum / 64), Space O(sum). PRIMARY.
// dp[s] == 1 means some subset sums to s. Shifting the whole set left by a stone's weight adds that
// stone to every subset at once, which is the bit-parallel form of the knapsack loop below.
class Solution {
public:
    int lastStoneWeightII(vector<int>& stones) {
        const int MAXS = 3001;  // 30 stones * 100
        bitset<MAXS> dp;
        dp[0] = 1;
        int total = 0;
        for (int s : stones) {
            total += s;
            dp |= dp << s;
        }
        for (int s = total / 2; s >= 0; --s)
            if (dp[s]) return total - 2 * s;
        return total;  // unreachable: s == 0 is always in dp
    }
};

// ===== Approach 2: the explicit knapsack. Time O(n * sum), Space O(sum).
// Kept because it is where the bitset comes from, and because the descending j is the visible version
// of the "each stone once" rule that the shift enforces implicitly.
class SolutionDP {
public:
    int lastStoneWeightII(vector<int>& stones) {
        int total = accumulate(stones.begin(), stones.end(), 0);
        int half = total / 2;
        vector<char> can(half + 1, 0);
        can[0] = 1;
        for (int s : stones)
            for (int j = half; j >= s; --j)  // descending: s may be used at most once
                if (can[j - s]) can[j] = 1;
        for (int j = half; j >= 0; --j)
            if (can[j]) return total - 2 * j;
        return total;
    }
};

// ===== Approach 3: the WRONG greedy. This is Last Stone Weight I, LC 1046, verbatim.
// Smashing the two heaviest is locally optimal and globally not: it commits to a split the partition
// DP would not choose.
class SolutionGreedyWRONG {
public:
    int lastStoneWeightII(vector<int>& stones) {
        priority_queue<int> pq(stones.begin(), stones.end());
        while (pq.size() > 1) {
            int y = pq.top();
            pq.pop();
            int x = pq.top();
            pq.pop();
            if (y != x) pq.push(y - x);
        }
        return pq.empty() ? 0 : pq.top();
    }
};

#ifndef LEETCODE_SUBMIT
namespace {
void check(vector<int> stones, int want) {
    vector<int> a = stones, b = stones;
    assert(Solution().lastStoneWeightII(a) == want);
    assert(SolutionDP().lastStoneWeightII(b) == want);
}

// Ground truth #1: every sign assignment, straight from the reduction. n <= 20 here.
int bruteSigns(const vector<int>& stones) {
    int n = stones.size(), best = INT_MAX;
    for (int mask = 0; mask < (1 << n); ++mask) {
        int s = 0;
        for (int i = 0; i < n; ++i) s += (mask >> i & 1) ? stones[i] : -stones[i];
        best = min(best, abs(s));
    }
    return best;
}

// Ground truth #2: play the actual game, every order of smashes. This is what validates the reduction
// itself rather than assuming it. Exponential, so only for tiny inputs.
int bruteGame(vector<int> v) {
    if (v.size() <= 1) return v.empty() ? 0 : v[0];
    int best = INT_MAX;
    for (size_t i = 0; i < v.size(); ++i)
        for (size_t j = i + 1; j < v.size(); ++j) {
            vector<int> nxt;
            for (size_t t = 0; t < v.size(); ++t)
                if (t != i && t != j) nxt.push_back(v[t]);
            int d = abs(v[i] - v[j]);
            if (d) nxt.push_back(d);  // x == y destroys both stones
            best = min(best, bruteGame(nxt));
        }
    return best;
}
}  // namespace

int main() {
    check({2, 7, 4, 1, 8, 1}, 1);       // sample 1
    check({31, 26, 33, 21, 40}, 5);     // sample 2

    // the greedy agrees on sample 1 and is caught by sample 2, so the official examples separate it
    {
        vector<int> s1{2, 7, 4, 1, 8, 1}, s2{31, 26, 33, 21, 40};
        assert(SolutionGreedyWRONG().lastStoneWeightII(s1) == 1);
        assert(SolutionGreedyWRONG().lastStoneWeightII(s2) == 9);  // truth is 5
    }

    check({1}, 1);            // one stone, nothing to smash
    check({100}, 100);
    check({5, 5}, 0);         // equal pair annihilates
    check({1, 2}, 1);
    check({1, 1, 1}, 1);      // odd total, so the answer cannot be 0
    check({2, 2, 2, 2}, 0);
    check({1, 2, 3}, 0);      // 3 = 1 + 2, a perfect partition the greedy also finds
    check({1, 1, 4}, 2);      // greedy-hostile: 4 - 1 - 1 = 2 is the best possible
    check({100, 100, 100}, 100);
    // sample 2 plus one big stone: 40 + 33 + 31 + 21 = 125 against 126, so the answer drops to 1
    check({31, 26, 33, 21, 40, 100}, 1);

    // the reduction itself, checked against exhaustive play on small inputs
    {
        mt19937 rng(1049);
        for (int t = 0; t < 60; ++t) {
            int n = 1 + (int)(rng() % 5);
            vector<int> a(n);
            for (int& x : a) x = 1 + (int)(rng() % 12);
            int want = bruteGame(a);
            assert(bruteSigns(a) == want);
            check(a, want);
        }
    }

    // randomised cross-check against the sign enumeration on bigger inputs
    {
        mt19937 rng(2049);
        for (int t = 0; t < 300; ++t) {
            int n = 1 + (int)(rng() % 14);
            vector<int> a(n);
            for (int& x : a) x = 1 + (int)(rng() % 100);
            check(a, bruteSigns(a));
        }
    }

    // n and the values at the stated limits: 30 stones of 100 (2^30 subsets, sum 3000)
    {
        vector<int> a(30, 100);
        check(a, 0);                 // 15 against 15
        a[0] = 99;
        check(a, 1);                 // total is odd, so 1 is the floor and it is reachable
        vector<int> b(29, 100);
        check(b, 100);               // odd count of equal stones
        // powers of two up to 64 plus filler: every sum below the total is reachable, so an odd total
        // gives exactly 1
        vector<int> c{1, 2, 4, 8, 16, 32, 64, 100, 100, 100, 99};
        check(c, bruteSigns(c));
    }

    puts("last-stone-weight-ii: ok");
}
#endif
