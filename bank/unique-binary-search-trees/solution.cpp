// unique-binary-search-trees | LC 96 | Medium | https://leetcode.com/problems/unique-binary-search-trees/
// Approaches: 1) Catalan DP over subtree size, O(n^2)  <- primary  2) Catalan multiplicative recurrence, O(n)
//             3) build every BST on 1..n and count them, exponential, test oracle only
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: DP. dp[k] = number of BSTs on k distinct keys. Time O(n^2), Space O(n). PRIMARY.
// The keys' values never matter, only how many go left and right of the root. Pick root rank r+1 out of k:
// r keys on the left, k-1-r on the right, independent -> dp[k] = sum_r dp[r] * dp[k-1-r]. This is Catalan C_k.
// n <= 19 and C_19 = 1767263190 < INT_MAX, so the answer fits in int, but accumulate in long long.
class Solution {
public:
    int numTrees(int n) {
        vector<long long> dp(n + 1, 0);
        dp[0] = 1;                                     // the empty tree is one shape, not zero
        for (int k = 1; k <= n; ++k)
            for (int r = 0; r < k; ++r)
                dp[k] += dp[r] * dp[k - 1 - r];
        return (int)dp[n];
    }
};

// ===== Approach 2: C_k = C_{k-1} * 2(2k-1) / (k+1). Time O(n), Space O(1).
// The division is exact at every step because C_{k-1} * 2(2k-1) is always divisible by k+1.
// Largest intermediate is C_18 * 2 * 37 = 3.5e10, so long long is required.
class SolutionCatalan {
public:
    int numTrees(int n) {
        long long c = 1;
        for (int k = 1; k <= n; ++k) c = c * 2 * (2 * k - 1) / (k + 1);
        return (int)c;
    }
};

// ===== Approach 3: actually construct every BST on the keys 1..n and count them. Oracle only.
// The DP above is a claim about counting, so the test needs something that does not assume the
// recurrence. This enumerates: pick each key as the root, take the cross product of the shapes on
// the keys below it and the shapes above it. Blows up fast, so only small n is checked against it.
class SolutionEnumerate {
public:
    int numTrees(int n) { return (int)gen(1, n).size(); }
private:
    struct Node { int v; Node* l; Node* r; };
    vector<Node*> gen(int lo, int hi) {
        if (lo > hi) return {nullptr};                 // the empty range has exactly one shape
        vector<Node*> out;
        for (int root = lo; root <= hi; ++root)
            for (Node* L : gen(lo, root - 1))
                for (Node* R : gen(root + 1, hi))
                    out.push_back(new Node{root, L, R});
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    assert(Solution().numTrees(3) == 5);               // sample 1
    assert(Solution().numTrees(1) == 1);               // sample 2, and the low end of the constraint
    assert(SolutionCatalan().numTrees(3) == 5);
    assert(SolutionCatalan().numTrees(1) == 1);

    // n = 0 is outside the stated bound (1 <= n <= 19) but both recurrences define it as the empty
    // tree, which is what makes dp[0] = 1 the right base case rather than 0.
    assert(Solution().numTrees(0) == 1);
    assert(SolutionCatalan().numTrees(0) == 1);

    {   // the Catalan numbers C_0..C_12, written out rather than derived
        const long long catalan[] = {1, 1, 2, 5, 14, 42, 132, 429, 1430, 4862, 16796, 58786, 208012};
        for (int n = 0; n <= 12; ++n) {
            assert(Solution().numTrees(n) == catalan[n]);
            assert(SolutionCatalan().numTrees(n) == catalan[n]);
        }
    }
    {   // independent check: enumerate the actual trees. Kept to n <= 8 (1430 shapes) because the
        // enumeration regenerates every subrange and gets expensive quickly.
        for (int n = 0; n <= 8; ++n) {
            int want = SolutionEnumerate().numTrees(n);
            assert(Solution().numTrees(n) == want);
            assert(SolutionCatalan().numTrees(n) == want);
        }
    }
    {   // n = 19, the stated maximum. C_19 = 1767263190 still fits in a signed 32-bit int, with
        // about 18% of the range to spare; C_20 = 6564120420 does not, which is exactly why the
        // constraint stops at 19. Both versions must agree there, and the O(n) one must not lose
        // the exactness of its division along the way.
        assert(Solution().numTrees(19) == 1767263190);
        assert(SolutionCatalan().numTrees(19) == 1767263190);
        assert(1767263190LL < (long long)INT_MAX);
        assert(6564120420LL > (long long)INT_MAX);
        for (int n = 0; n <= 19; ++n)
            assert(Solution().numTrees(n) == SolutionCatalan().numTrees(n));
    }
    puts("unique-binary-search-trees: ok");
}
#endif
