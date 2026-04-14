// frog-jump | LC 403 | Hard | https://leetcode.com/problems/frog-jump/
// Approaches: 1) forward DP over (stone, last jump) as a bitset per stone O(n^2) <- primary
// 2) top-down memo on the same state  3) WRONG: keep only the largest jump that reaches each stone
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: reachability over the state (stone index, size of the jump that landed there).
// Time O(n^2), Space O(n^2) bits. PRIMARY.
//
// "Can the frog be on stone i" is not a state: whether it can continue depends entirely on the size of
// the jump it just made. The state is the PAIR (i, k). Every transition is k -> {k-1, k, k+1}, so the
// answer is plain reachability, no ordering or optimisation involved, and a forward sweep in stone
// order is enough because every jump strictly increases the position.
//
// THE REPRESENTATION IS THE PROBLEM. The set of arriving jump sizes at a stone must be kept whole. Two
// bounds make a bitset the right container:
//   - k <= i. Jumps start at 1 and grow by at most 1, and reaching stone index i takes at most i
//     jumps, so no jump larger than i can ever land on stone i.
//   - hence k <= n - 1 <= 1999, and bitset<2001> covers every k plus the k = 0 sentinel.
// That is n bitsets of 2001 bits, about 500 KB, versus roughly 4 MB for vector<vector<char>> and far
// worse for the idiomatic unordered_map<int, unordered_set<int>>, which allocates a node per (stone,
// jump) pair. All three are O(n^2); only the constants differ, and n = 2000 makes them matter.
//
// The k = 0 sentinel encodes "on stone 0, has not jumped". Its successors are {-1, 0, 1} filtered to
// positive, which is exactly {1}: the statement's "the first jump must be 1 unit" falls out instead of
// being special-cased. Letting the first jump be free is a real bug and official example 2 catches it
// ([0,1,2,3,4,8,9,11] would become true via 0 -> 4 -> 8 -> 11), so it needs no constructed input.
//
// `nk >= 1` is the other filter that matters: k - 1 == 0 is a jump of zero units, which is not a jump
// and would let the frog sit still forever.
//
// Overflow: stones[i] can be 2^31 - 1, so stones[i] + nk is computed in long long. In practice a
// reachable stone sits at position at most 1 + 2 + ... + (n-1) < 2*10^6, so the sum can only overflow
// for stones the sweep never enters, but the cast costs nothing and the `np > stones[n-1]` guard makes
// the narrowing back to int provably safe.
class Solution {
public:
    bool canCross(vector<int>& stones) {
        int n = stones.size();
        if (stones[1] != 1) return false;                   // the only legal first jump is 1 unit
        unordered_map<int, int> idx;                        // stone position -> index
        idx.reserve(n * 2);
        for (int i = 0; i < n; ++i) idx[stones[i]] = i;

        vector<bitset<2001>> reach(n);
        reach[0].set(0);                                    // on stone 0, last jump "0"
        for (int i = 0; i < n; ++i) {
            int kmax = min(i, 1999);                        // no jump bigger than i can land on stone i
            for (int k = 0; k <= kmax; ++k) {
                if (!reach[i][k]) continue;
                for (int nk = max(1, k - 1); nk <= k + 1; ++nk) {   // nk >= 1: a 0-unit jump is not a jump
                    long long np = (long long)stones[i] + nk;
                    if (np > stones[n - 1]) continue;       // past the far bank; also keeps the cast safe
                    auto it = idx.find((int)np);
                    if (it == idx.end()) continue;          // water
                    if (it->second == n - 1) return true;
                    reach[it->second].set(nk);
                }
            }
        }
        return false;
    }
};

// ===== Approach 2: the same state, explored top-down with memoisation. Time O(n^2), Space O(n^2).
// Kept because it is the version people actually derive first ("from here, try three jumps") and
// because it makes the state explicit in the signature. The memo must be keyed on (i, k), not on i
// alone; keying on i alone is approach 3's mistake in a different costume.
// Recursion depth is bounded by n because every jump moves to a strictly later stone.
class SolutionMemo {
public:
    bool canCross(vector<int>& stones) {
        int n = stones.size();
        if (stones[1] != 1) return false;
        unordered_map<int, int> idx;
        idx.reserve(n * 2);
        for (int i = 0; i < n; ++i) idx[stones[i]] = i;
        // memo[i][k]: 0 unknown, 1 yes, 2 no. k ranges 0..n (k <= i <= n-1, plus slack).
        vector<vector<unsigned char>> memo(n, vector<unsigned char>(n + 2, 0));
        function<bool(int, int)> go = [&](int i, int k) -> bool {
            if (i == n - 1) return true;
            if (memo[i][k]) return memo[i][k] == 1;
            bool ok = false;
            for (int nk = max(1, k - 1); nk <= k + 1 && !ok; ++nk) {
                long long np = (long long)stones[i] + nk;
                if (np > stones[n - 1]) continue;
                auto it = idx.find((int)np);
                if (it != idx.end()) ok = go(it->second, nk);
            }
            memo[i][k] = ok ? 1 : 2;
            return ok;
        };
        return go(0, 0);
    }
};

// ===== Approach 3: WRONG. Collapses the set of arriving jump sizes down to its maximum, on the
// reasoning that a bigger jump can always be shortened by 1 anyway. It cannot be shortened by 2.
// Both official examples pass: [0,1,3,5,6,8,12,17] is reached along a strictly growing jump sequence,
// and [0,1,2,3,4,8,9,11] is false for a reason no bookkeeping recovers.
// The separating input is [0,1,3,4,6,7]. The real route is 0 -1-> 1 -2-> 3 -1-> 4 -2-> 6 -1-> 7, which
// needs stone 4 remembered with the SMALL arriving jump 1. Tracking only the max records stone 6 with
// jump 3 (via 3 -3-> 6), from which only 8, 9, 10 are reachable, and it reports false.
class SolutionWrongMaxJump {
public:
    bool canCross(vector<int>& stones) {
        int n = stones.size();
        unordered_map<int, int> idx;
        for (int i = 0; i < n; ++i) idx[stones[i]] = i;
        vector<int> best(n, -1);                            // largest jump known to land here, -1 = unreached
        best[0] = 0;
        for (int i = 0; i < n; ++i) {
            if (best[i] < 0) continue;
            int k = best[i];
            for (int nk = max(1, k - 1); nk <= k + 1; ++nk) {
                long long np = (long long)stones[i] + nk;
                if (np > stones[n - 1]) continue;
                auto it = idx.find((int)np);
                if (it != idx.end()) best[it->second] = max(best[it->second], nk);
            }
        }
        return best[n - 1] >= 0;
    }
};

#ifndef LEETCODE_SUBMIT
// Reference: BFS over (position, last jump) with a plain hash set. Same idea, no packing, no pruning,
// no first-jump shortcut. Small inputs only.
static bool refBFS(const vector<int>& stones) {
    unordered_set<long long> S(stones.begin(), stones.end());
    long long last = stones.back();
    set<pair<long long, long long>> seen{{0, 0}};
    deque<pair<long long, long long>> dq{{0, 0}};
    while (!dq.empty()) {
        auto [p, k] = dq.front();
        dq.pop_front();
        if (p == last) return true;
        for (long long nk = k - 1; nk <= k + 1; ++nk) {
            if (nk <= 0) continue;
            long long np = p + nk;
            if (!S.count(np)) continue;
            if (seen.insert({np, nk}).second) dq.push_back({np, nk});
        }
    }
    return false;
}
static void check(vector<int> stones, bool want) {
    vector<int> a = stones, b = stones;
    assert(Solution().canCross(a) == want);
    assert(SolutionMemo().canCross(b) == want);
    if (stones.size() <= 60) assert(refBFS(stones) == want);
}
int main() {
    check({0, 1, 3, 5, 6, 8, 12, 17}, true);                // sample 1
    check({0, 1, 2, 3, 4, 8, 9, 11}, false);                // sample 2: the 4 -> 8 gap is too wide
    check({0, 1}, true);                                    // n == 2, the stated minimum
    check({0, 2}, false);                                   // the first jump must be exactly 1
    check({0, 1, 2}, true);                                 // 1, then 1 again
    check({0, 1, 3}, true);                                 // 1, then 2
    check({0, 1, 4}, false);                                // 1, then at most 2: cannot reach 4
    check({0, 1, 3, 6, 10, 15}, true);                      // triangular: every jump grows by 1
    check({0, 1, 3, 6, 10, 16}, false);                     // last gap 6 but max jump here is 5
    check({0, 1, 2, 3, 4, 5, 6, 7}, true);                  // contiguous, all jumps of 1
    check({0, 1, 2147483647}, false);                       // stated position extreme, unreachable
    check({0, 1, 3, 4, 5, 7, 9, 10, 12}, true);
    check({0, 1, 3, 4, 5, 7, 9, 10, 12, 16}, true);

    // The separating case for approach 3. Both official examples agree with it, so it has to be built.
    {
        vector<int> sep{0, 1, 3, 4, 6, 7};
        vector<int> a = sep, b = sep, c = sep;
        assert(Solution().canCross(a) == true);
        assert(refBFS(sep) == true);
        assert(SolutionWrongMaxJump().canCross(b) == false);        // documents the bug
        assert(SolutionMemo().canCross(c) == true);
        vector<int> s1{0, 1, 3, 5, 6, 8, 12, 17}, s2{0, 1, 2, 3, 4, 8, 9, 11};
        vector<int> d = s1, e = s2;                         // the samples do not separate them
        assert(SolutionWrongMaxJump().canCross(d) == true);
        assert(SolutionWrongMaxJump().canCross(e) == false);
    }

    for (int t = 0; t < 4000; ++t) {                        // randomised cross-check against the BFS
        mt19937 rng(403 + t);
        int span = 4 + (int)(rng() % 22);
        set<int> st{0, 1};                                  // stones[0] == 0; bias toward legal starts
        if (t % 5 == 0) st.erase(1);                        // ... but sometimes force an illegal one
        st.insert(1 + (int)(rng() % span));
        int extra = (int)(rng() % 7);
        for (int j = 0; j < extra; ++j) st.insert(1 + (int)(rng() % span));
        vector<int> stones(st.begin(), st.end());
        if (stones.size() < 2) continue;                    // 2 <= stones.length
        bool want = refBFS(stones);
        vector<int> a = stones, b = stones;
        assert(Solution().canCross(a) == want);
        assert(SolutionMemo().canCross(b) == want);
    }
    {                                                       // n at the stated limit of 2000
        int n = 2000;
        vector<int> tri(n);                                 // 0, 1, 3, 6, 10, ...: jump i on step i
        for (int i = 1; i < n; ++i) tri[i] = tri[i - 1] + i;
        assert(Solution().canCross(tri) == true);
        assert(SolutionMemo().canCross(tri) == true);

        vector<int> dense(n);                               // 0..1999: the worst case for state count
        iota(dense.begin(), dense.end(), 0);
        assert(Solution().canCross(dense) == true);
        assert(SolutionMemo().canCross(dense) == true);

        vector<int> far = dense;                            // dense, but the far bank is out of range
        far[n - 1] = 2147483647;
        assert(Solution().canCross(far) == false);
        assert(SolutionMemo().canCross(far) == false);

        vector<int> triShort = tri;                         // triangular with the last gap widened by 2
        triShort[n - 1] = tri[n - 2] + n + 1;               // max jump from tri[n-2] is n-1
        assert(Solution().canCross(triShort) == false);
        vector<int> gap(n);                                 // one impassable gap in the middle
        for (int i = 0; i < n; ++i) gap[i] = i;
        gap[n - 1] = gap[n - 2] + 100000;
        assert(Solution().canCross(gap) == false);
    }
    puts("frog-jump: ok");
}
#endif
