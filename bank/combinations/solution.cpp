// combinations | LC 77 | Medium | https://leetcode.com/problems/combinations/
// Approaches: 1) backtracking over a start index, pruned when too few numbers remain  <- primary
//             2) iterate the combination odometer, no recursion, O(1) extra space
//             3) enumerate all 2^n subsets and keep the ones of size k, for the derivation
// C++ only: this is index bookkeeping and it reads identically in every language.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: backtracking with a start index. Time O(k * C(n,k)), Space O(k). PRIMARY.
// Two decisions carry the whole problem:
//
//   start, not a used[] set. Passing i + 1 down means the path is always strictly increasing, so
//   each combination is generated in exactly one order and {1,2} can never also appear as {2,1}.
//   Passing `start` instead of `i + 1` is the classic slip and it produces {1,1}; passing 1 turns
//   this into a permutation generator. n = 4, k = 2 catches both, which is why the sample is enough.
//
//   the loop bound. Once path has p numbers, k - p more are needed and only n - i + 1 remain from i
//   upward, so any i past n - (k - p) + 1 can only lead to dead ends. Cutting there is what makes
//   the work proportional to the output rather than to the whole prefix tree. It is a pure speedup:
//   with i <= n the answer is identical, just slower.
//
// n <= 20 and k <= n, so the worst case is C(20,10) = 184756 combinations of 10 numbers. Recursion
// depth is k <= 20.
class Solution {
public:
    vector<vector<int>> combine(int n, int k) {
        vector<vector<int>> out;
        vector<int> path;
        path.reserve(k);
        go(n, k, 1, path, out);
        return out;
    }
private:
    void go(int n, int k, int start, vector<int>& path, vector<vector<int>>& out) {
        if ((int)path.size() == k) { out.push_back(path); return; }
        int need = k - (int)path.size();
        for (int i = start; i <= n - need + 1; ++i) {      // the prune
            path.push_back(i);
            go(n, k, i + 1, path, out);
            path.pop_back();
        }
    }
};

// ===== Approach 2: the combination odometer. Time O(k * C(n,k)), Space O(k), no recursion.
// Hold the current combination as k ascending numbers starting at 1..k and repeatedly advance it to
// the lexicographic successor: find the rightmost position j whose value can still grow (position j
// tops out at n - k + 1 + j), bump it, and reset everything to its right to consecutive values.
// When no position can grow, 1..k has walked all the way to n-k+1..n and the enumeration is done.
// Worth keeping because it makes explicit what the recursion's call stack was storing, and because
// it streams: the state is one k-element array regardless of how many combinations come out.
class SolutionOdometer {
public:
    vector<vector<int>> combine(int n, int k) {
        vector<vector<int>> out;
        vector<int> cur(k);
        iota(cur.begin(), cur.end(), 1);                   // 1, 2, ..., k
        while (true) {
            out.push_back(cur);
            int j = k - 1;
            while (j >= 0 && cur[j] == n - k + 1 + j) --j; // rightmost position with room left
            if (j < 0) break;
            ++cur[j];
            for (int t = j + 1; t < k; ++t) cur[t] = cur[t - 1] + 1;
        }
        return out;
    }
};

// ===== Approach 3: every subset, filtered by popcount. Time O(2^n * k), Space O(k).
// What you write before seeing that the recursion can walk only the size-k subsets directly. At
// n = 20, k = 10 it inspects 1048576 masks to emit 184756 answers, so it is ~6x wasted work; at
// n = 20, k = 1 it is 50000x. Kept because it is the honest definition of the answer set -- the
// subsets of {1..n} of size k -- and so it is the reference the tests below check against.
class SolutionBitmask {
public:
    vector<vector<int>> combine(int n, int k) {
        vector<vector<int>> out;
        for (unsigned mask = 0; mask < (1u << n); ++mask) {
            if (__builtin_popcount(mask) != k) continue;
            vector<int> pick;
            for (int b = 0; b < n; ++b)
                if (mask >> b & 1) pick.push_back(b + 1);  // bit b is the number b + 1
            out.push_back(move(pick));
        }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
// "You may return the answer in any order", so every comparison sorts the outer list first. Each
// individual combination is required to be a set, not an ordering, but all three approaches emit
// them ascending, and the tests assert that rather than papering over it with an inner sort.
static vector<vector<int>> norm(vector<vector<int>> v) {
    sort(v.begin(), v.end());
    return v;
}

static long long choose(int n, int k) {
    long long r = 1;
    for (int i = 1; i <= k; ++i) r = r * (n - k + i) / i;
    return r;
}

// Structural check that does not depend on any one implementation being right: the correct answer
// is exactly the C(n,k) distinct ascending k-subsets of [1,n].
static void wellFormed(const vector<vector<int>>& got, int n, int k) {
    assert((long long)got.size() == choose(n, k));
    set<vector<int>> seen;
    for (const vector<int>& c : got) {
        assert((int)c.size() == k);
        assert(is_sorted(c.begin(), c.end()));
        assert(adjacent_find(c.begin(), c.end()) == c.end());       // no repeated number
        assert(c.front() >= 1 && c.back() <= n);
        seen.insert(c);
    }
    assert((long long)seen.size() == (long long)got.size());        // no repeated combination
}

int main() {
    {   // sample 1. It is stronger than it looks: it already separates every plausible wrong
        // version. Recursing with `start` instead of i + 1 adds [1,1]..[4,4]; recursing from 1 adds
        // the reversed pairs; the off-by-one prune i <= n - k + path.size() drops [3,4]. All three
        // change this exact output, so there is no separating input to construct beyond it.
        vector<vector<int>> want{{1, 2}, {1, 3}, {1, 4}, {2, 3}, {2, 4}, {3, 4}};
        assert(norm(Solution().combine(4, 2)) == want);
        assert(norm(SolutionOdometer().combine(4, 2)) == want);
        assert(norm(SolutionBitmask().combine(4, 2)) == want);
    }
    {   // sample 2: n = k = 1, the smallest legal input
        vector<vector<int>> want{{1}};
        assert(norm(Solution().combine(1, 1)) == want);
        assert(norm(SolutionOdometer().combine(1, 1)) == want);
        assert(norm(SolutionBitmask().combine(1, 1)) == want);
    }
    {   // k == n: one combination, everything. The prune bound is tight here (i <= 1 at the root),
        // so an off-by-one in it shows up as an empty answer.
        vector<vector<int>> want{{1, 2, 3, 4, 5}};
        assert(norm(Solution().combine(5, 5)) == want);
        assert(norm(SolutionOdometer().combine(5, 5)) == want);
    }
    {   // k == 1: n singletons, the shallowest recursion
        vector<vector<int>> want{{1}, {2}, {3}};
        assert(norm(Solution().combine(3, 1)) == want);
        assert(norm(SolutionOdometer().combine(3, 1)) == want);
    }
    {   // all three agree, and each is well formed, for every legal (n, k) up to n = 12
        for (int n = 1; n <= 12; ++n)
            for (int k = 1; k <= n; ++k) {
                vector<vector<int>> a = norm(Solution().combine(n, k));
                vector<vector<int>> b = norm(SolutionOdometer().combine(n, k));
                vector<vector<int>> c = norm(SolutionBitmask().combine(n, k));
                assert(a == b && b == c);
                wellFormed(a, n, k);
            }
    }
    {   // n = 20, the stated maximum, at the k that maximizes the output: C(20,10) = 184756.
        // The bitmask version is left out here; it would scan 2^20 masks for the same answer.
        vector<vector<int>> a = Solution().combine(20, 10);
        vector<vector<int>> b = SolutionOdometer().combine(20, 10);
        assert(a.size() == 184756);
        wellFormed(a, 20, 10);
        assert(norm(move(a)) == norm(move(b)));
    }
    {   // n = 20, k = 20 and k = 1: the two extremes at the size limit
        assert(Solution().combine(20, 20).size() == 1);
        assert(Solution().combine(20, 1).size() == 20);
        wellFormed(Solution().combine(20, 20), 20, 20);
        wellFormed(Solution().combine(20, 1), 20, 1);
    }
    puts("combinations: ok");
}
#endif
