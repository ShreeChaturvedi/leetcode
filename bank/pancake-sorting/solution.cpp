// pancake-sorting | LC 969 | Medium | https://leetcode.com/problems/pancake-sorting/
// Approaches: 1) selection sort by flips: float the current maximum to the front, then to its home,
//                at most 2(n-1) flips, O(n^2) <- primary
//             2) same idea but never skipping a flip, so the count is exactly 2(n-1); kept to show
//                where the budget goes
// arr is a permutation of 1..n, so after the first pass the value that belongs at index size-1 is
// exactly `size`. Each round costs at most two flips and fixes one element, so 2(n-1) <= 198 flips
// for n = 100, comfortably inside the stated budget of 10n.
//
// The thing that actually matters here is how you TEST it: "any valid answer that sorts the array
// within 10 * arr.length flips will be judged as correct", so there is no expected output to compare
// against. Sample 1 lists [4,2,4,3] and this solution emits [3,4,2,3,2] for the same input; both are
// correct. Every check below therefore REPLAYS the returned flips against a copy of the input and
// asserts (a) the result is sorted, (b) every k is in [1, n], and (c) the flip count is within 10n.
// Diffing against the sample's literal list is the wrong test and would fail a correct solution.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: flip-based selection sort. Time O(n^2), Space O(1) beyond the output. PRIMARY.
// For size = n down to 2: find where `size` currently sits, flip it to the front (k = idx + 1),
// then flip the whole prefix of length `size` to drop it at index size-1. Skip either flip when it
// would be a no-op: idx == 0 means it is already at the front, and idx == size-1 means it is already
// home and both flips are pointless.
class Solution {
public:
    vector<int> pancakeSort(vector<int>& arr) {
        int n = (int)arr.size();
        vector<int> ops;
        for (int size = n; size >= 2; --size) {
            int idx = (int)(find(arr.begin(), arr.begin() + size, size) - arr.begin());
            if (idx == size - 1) continue;               // already in place, no flips needed
            if (idx > 0) {                               // k = 1 is a legal but useless flip
                reverse(arr.begin(), arr.begin() + idx + 1);
                ops.push_back(idx + 1);
            }
            reverse(arr.begin(), arr.begin() + size);
            ops.push_back(size);
        }
        return ops;
    }
};

// ===== Approach 2: the same algorithm with no skipping. Time O(n^2), Space O(1).
// Emits exactly 2(n-1) flips, including no-ops (k = 1 reverses a single element, k = size when the
// value is already home). Useful only for seeing that the bound is 2(n-1) and not something worse;
// approach 1 is strictly better output. On an already-sorted input this returns 2(n-1) flips where
// approach 1 returns none, and both are accepted.
class SolutionNoSkip {
public:
    vector<int> pancakeSort(vector<int>& arr) {
        int n = (int)arr.size();
        vector<int> ops;
        for (int size = n; size >= 2; --size) {
            int idx = (int)(find(arr.begin(), arr.begin() + size, size) - arr.begin());
            reverse(arr.begin(), arr.begin() + idx + 1);
            ops.push_back(idx + 1);
            reverse(arr.begin(), arr.begin() + size);
            ops.push_back(size);
        }
        return ops;
    }
};

#ifndef LEETCODE_SUBMIT
namespace {

// Replay `ops` on `original` and assert the problem's acceptance criteria. This is the only correct
// way to check a constructive answer whose output is not unique.
void check(const vector<int>& original, const vector<int>& ops) {
    int n = (int)original.size();
    assert((int)ops.size() <= 10 * n);                   // the stated flip budget
    vector<int> a = original;
    for (int k : ops) {
        assert(k >= 1 && k <= n);                        // 1 <= k <= arr.length
        reverse(a.begin(), a.begin() + k);
    }
    vector<int> want = original;
    sort(want.begin(), want.end());
    assert(a == want);
}

// Run one solution instance on a copy so the caller's array is untouched (both solutions sort their
// argument in place, which LeetCode allows).
template <class S>
void run(S sol, const vector<int>& input) {
    vector<int> work = input;
    vector<int> ops = sol.pancakeSort(work);
    check(input, ops);
    vector<int> want = input;
    sort(want.begin(), want.end());
    assert(work == want);                                // the in-place array is sorted too
}

}  // namespace

int main() {
    // Sample 1. The judge accepts any valid sequence, so assert the replay, not the literal list.
    {
        vector<int> in{3, 2, 4, 1};
        vector<int> work = in;
        vector<int> ops = Solution().pancakeSort(work);
        check(in, ops);
        assert(ops != (vector<int>{4, 2, 4, 3}));        // and it is NOT the sample's list
        assert(!ops.empty());
    }
    // Sample 2: already sorted. Approach 1 emits nothing; approach 2 emits 2(n-1) = 4 no-op flips.
    // The statement says both [] and [3,3] are accepted, so only the replay is asserted.
    {
        vector<int> in{1, 2, 3};
        vector<int> work = in;
        assert(Solution().pancakeSort(work).empty());
        run(Solution(), in);
        run(SolutionNoSkip(), in);
        vector<int> w2 = in;
        assert(SolutionNoSkip().pancakeSort(w2).size() == 4u);
    }

    // Degenerate sizes: n = 1 needs no flips, n = 2 needs at most one.
    {
        vector<int> in{1};
        vector<int> work = in;
        assert(Solution().pancakeSort(work).empty());
        run(Solution(), in);
    }
    {
        vector<int> in{2, 1};
        vector<int> work = in;
        vector<int> ops = Solution().pancakeSort(work);
        assert(ops == (vector<int>{2}));
        run(Solution(), in);
    }
    {
        vector<int> in{1, 2};
        vector<int> work = in;
        assert(Solution().pancakeSort(work).empty());
    }

    // Reverse-sorted: the worst case for "already in place" skipping.
    {
        vector<int> in(10);
        for (int i = 0; i < 10; ++i) in[i] = 10 - i;
        run(Solution(), in);
        run(SolutionNoSkip(), in);
    }

    // Every permutation of 1..7, both approaches. 5040 * 2 replays, exhaustive proof at small n.
    {
        vector<int> base(7);
        iota(base.begin(), base.end(), 1);
        sort(base.begin(), base.end());
        do {
            run(Solution(), base);
            run(SolutionNoSkip(), base);
        } while (next_permutation(base.begin(), base.end()));
    }

    // Random permutations at the stated maximum n = 100, checking the flip budget stays well under
    // 10n. Approach 1 never exceeds 2(n-1) = 198, approach 2 hits it exactly.
    {
        mt19937 rng(969);
        for (int trial = 0; trial < 300; ++trial) {
            vector<int> in(100);
            iota(in.begin(), in.end(), 1);
            shuffle(in.begin(), in.end(), rng);
            vector<int> work = in;
            vector<int> ops = Solution().pancakeSort(work);
            assert((int)ops.size() <= 198);
            check(in, ops);
            vector<int> w2 = in;
            vector<int> ops2 = SolutionNoSkip().pancakeSort(w2);
            assert(ops2.size() == 198u);
            check(in, ops2);
        }
    }
    // n = 100 reverse sorted, the classic adversarial case.
    {
        vector<int> in(100);
        for (int i = 0; i < 100; ++i) in[i] = 100 - i;
        vector<int> work = in;
        vector<int> ops = Solution().pancakeSort(work);
        assert((int)ops.size() <= 198);
        check(in, ops);
    }

    puts("pancake-sorting: ok");
}
#endif
