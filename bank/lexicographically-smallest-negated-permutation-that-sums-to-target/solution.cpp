// lexicographically-smallest-negated-permutation-that-sums-to-target | LC 3752 | Medium |
// https://leetcode.com/problems/lexicographically-smallest-negated-permutation-that-sums-to-target/
// Approaches: 1) feasibility test, then greedy negate from n downwards, emit already sorted, O(n)
//                <- primary
//             2) the same greedy missing the lower feasibility bound, kept as the counterexample
//
// Setup. The answer holds each of 1..n exactly once, each with a sign of your choosing, in any order.
// Let S = n(n+1)/2 and let T be the set of values you negate. Then
//     sum = S - 2 * sum(T) = target   =>   sum(T) = (S - target) / 2.
// Write D = S - target and need = D / 2. Feasible iff need is a whole number in [0, S], i.e.
//     -S <= target <= S   and   (S - target) is even.
// Every integer in [0, S] IS a subset sum of {1, ..., n}, so those conditions are also sufficient.
//
// Ordering. All negatives are smaller than all positives, so for a fixed T the smallest arrangement
// is just ascending: the negated values in decreasing magnitude, then the untouched values ascending.
// Emitting -n, -(n-1), ..., then 1, 2, ... produces that directly, no sort needed.
//
// Choosing T. Position 0 of the answer is -max(T), so the first job is to make max(T) as large as
// possible: put n in T if need >= n. Then position 1 wants the next-largest negative, so try n-1,
// and so on. That is exactly "walk x from n down to 1, take x whenever need >= x". Greedy also always
// lands on need == 0 once need <= S: when x is skipped, need < x, and 1 + 2 + ... + (x-1) >= need
// still holds, so the remainder stays reachable.
//   Sanity check on example 1 (n = 3, target = 0): S = 6, need = 3, greedy takes {3} and prints
//   [-3, 1, 2]. The competing subset {1, 2} gives [-2, -1, 3], which is larger at position 0.
//   Taking MORE negatives is not automatically better: [-3, 1, 2] beats [-2, -1, 3] because -3 < -2
//   decides it before the second position is ever read.
//
// Overflow. n up to 10^5 puts S at about 5 * 10^9, past 32-bit, and |target| goes to 10^10. Compute
// S, D and need in long long; only the returned values are ints (each fits in [-n, n]).
//
// The bound that gets dropped. Example 2 (n = 1, target = 10^10) only exercises target > S, so a
// solution that checks the upper bound and the parity but forgets target >= -S passes both samples.
// It then runs the greedy with need > S, negates everything, and returns an array whose sum is -S,
// not target. n = 2, target = -5 is the separating input: the answer is [], the buggy version returns
// [-2, -1]. SolutionNoLowerBoundWRONG below is asserted on it. (An equivalent fix is to drop the
// range test and instead check need == 0 after the loop.)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: feasibility test + descending greedy. Time O(n), Space O(n) for the answer. PRIMARY.
class Solution {
public:
    vector<int> lexSmallestNegatedPerm(int n, long long target) {
        long long S = 1LL * n * (n + 1) / 2;
        if (target > S || target < -S) return {};
        long long D = S - target;                 // in [0, 2S]
        if (D % 2 != 0) return {};                // parity of the sum is fixed by S
        long long need = D / 2;                   // subset of 1..n to negate, in [0, S]

        vector<char> neg(n + 1, 0);
        for (int x = n; x >= 1; --x)
            if (need >= x) { neg[x] = 1; need -= x; }

        vector<int> out;
        out.reserve(n);
        for (int x = n; x >= 1; --x) if (neg[x]) out.push_back(-x);   // -n first: most negative
        for (int x = 1; x <= n; ++x) if (!neg[x]) out.push_back(x);   // then ascending positives
        return out;                                                    // already sorted ascending
    }
};

// ===== WRONG: no lower feasibility bound. Separated by n = 2, target = -5, not by either sample.
class SolutionNoLowerBoundWRONG {
public:
    vector<int> lexSmallestNegatedPerm(int n, long long target) {
        long long S = 1LL * n * (n + 1) / 2;
        if (target > S) return {};
        long long D = S - target;
        if (D % 2 != 0) return {};
        long long need = D / 2;
        vector<char> neg(n + 1, 0);
        for (int x = n; x >= 1; --x)
            if (need >= x) { neg[x] = 1; need -= x; }
        vector<int> out;
        for (int x = n; x >= 1; --x) if (neg[x]) out.push_back(-x);
        for (int x = 1; x <= n; ++x) if (!neg[x]) out.push_back(x);
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
// Brute force for small n: over every subset of 1..n whose signed sum is target, take the
// lexicographically smallest ascending arrangement.
static vector<int> brute(int n, long long target) {
    vector<int> best;
    bool found = false;
    for (int mask = 0; mask < (1 << n); ++mask) {
        long long sum = 0;
        vector<int> cand;
        for (int x = 1; x <= n; ++x) sum += (mask >> (x - 1) & 1) ? -x : x;
        if (sum != target) continue;
        for (int x = 1; x <= n; ++x) cand.push_back((mask >> (x - 1) & 1) ? -x : x);
        sort(cand.begin(), cand.end());
        if (!found || cand < best) { best = cand; found = true; }
    }
    return best;
}
static void check(int n, long long target, vector<int> want) {
    assert(Solution().lexSmallestNegatedPerm(n, target) == want);
}
int main() {
    check(3, 0, {-3, 1, 2});     // sample 1
    check(1, 10000000000LL, {}); // sample 2, target far above S

    // Missing the lower bound. Both samples agree with the correct version...
    assert(SolutionNoLowerBoundWRONG().lexSmallestNegatedPerm(3, 0) == vector<int>({-3, 1, 2}));
    assert(SolutionNoLowerBoundWRONG().lexSmallestNegatedPerm(1, 10000000000LL).empty());
    // ...and n = 2, target = -5 separates them: -5 < -S = -3, so there is no answer at all, but the
    // buggy version negates everything and hands back an array summing to -3.
    check(2, -5, {});
    assert(SolutionNoLowerBoundWRONG().lexSmallestNegatedPerm(2, -5) == vector<int>({-2, -1}));

    check(1, 1, {1});            // n = 1, the only positive answer
    check(1, -1, {-1});          // n = 1, negated
    check(1, 0, {});             // parity: S = 1 is odd, so target 0 is unreachable
    check(1, -10000000000LL, {}); // target at the stated lower bound
    check(4, 1, {});             // parity again: S = 10, target 1 has the wrong parity
    check(3, 6, {1, 2, 3});      // target == S, nothing negated
    check(3, -6, {-3, -2, -1});  // target == -S, everything negated
    check(3, 2, {-2, 1, 3});     // the only subset summing to 2 is {2}
    check(4, 0, {-4, -1, 2, 3}); // need = 5; greedy picks {4, 1}, beating {3, 2} at position 0
    check(5, 3, {-5, -1, 2, 3, 4});   // need = 6; {5, 1} beats {4, 2} and {3, 2, 1}

    {   // exhaustive against the brute force for every n <= 10 and every target in [-S-2, S+2],
        // which sweeps both feasibility bounds and both parities
        for (int n = 1; n <= 10; ++n) {
            long long S = 1LL * n * (n + 1) / 2;
            for (long long t = -S - 2; t <= S + 2; ++t)
                assert(Solution().lexSmallestNegatedPerm(n, t) == brute(n, t));
        }
    }
    {   // n at the stated limit. S = 5000050000 overflows int, which is why it is computed in
        // long long; check the sum and that the absolute values really are a permutation.
        int n = 100000;
        long long S = 1LL * n * (n + 1) / 2;
        for (long long t : {0LL, S, -S, S - 2, -S + 2, 12345678LL, -1234567890LL, S - 1}) {
            auto got = Solution().lexSmallestNegatedPerm(n, t);
            if (llabs(t) > S || (S - t) % 2 != 0) { assert(got.empty()); continue; }
            assert((int)got.size() == n);
            long long sum = 0;
            vector<int> abs_;
            abs_.reserve(n);
            for (int v : got) { sum += v; abs_.push_back(abs(v)); }
            assert(sum == t);
            sort(abs_.begin(), abs_.end());
            for (int i = 0; i < n; ++i) assert(abs_[i] == i + 1);
            assert(is_sorted(got.begin(), got.end()));
        }
        assert(Solution().lexSmallestNegatedPerm(n, S + 1).empty());    // just past the upper bound
        assert(Solution().lexSmallestNegatedPerm(n, -S - 1).empty());   // just past the lower bound
        assert(Solution().lexSmallestNegatedPerm(n, 10000000000LL).empty());   // |target| bound
        assert(Solution().lexSmallestNegatedPerm(n, -10000000000LL).empty());
    }
    puts("lexicographically-smallest-negated-permutation-that-sums-to-target: ok");
}
#endif
