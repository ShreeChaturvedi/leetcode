// minimum-adjacent-swaps-for-k-consecutive-ones | LC 1703 | Hard | https://leetcode.com/problems/minimum-adjacent-swaps-for-k-consecutive-ones/
// Binary array, adjacent swaps only, get k 1s into a contiguous block with the fewest moves.
// Approaches: 1) BFS over every reachable arrangement, ground truth, n <= ~14 only
//             2) window of k ones, cost = sum|q - median(q)| computed in O(k) per window
//             3) same, with prefix sums, O(1) per window  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 3: sliding window over the 1-positions, median + prefix sums. Time O(n), Space O(n). PRIMARY.
//
// Four reductions, in order:
//
//  1. Only the 1s matter. Let p[0..m-1] be their positions. An adjacent swap of a 1 and a 0 moves
//     one 1 by one cell; swapping equal values is pointless. So the answer is the total distance the
//     chosen 1s travel, and 1s never need to cross each other.
//
//  2. The k chosen 1s are CONSECUTIVE in p. If an unchosen 1 sits between two chosen ones, swap it
//     for whichever chosen endpoint is farther away: it is already inside the span, so the cost
//     strictly drops. This also means no stray 1 sits inside the block being formed.
//
//  3. Gathering into CONSECUTIVE cells, not onto a single point. For a window p[l..r] landing on
//     cells t, t+1, ..., t+k-1 the cost is sum_r |p[l+r] - (t+r)|. Subtracting the index is the whole
//     trick: with q[i] = p[i] - i it becomes sum |q - t|, an ordinary 1-median problem. Using p
//     directly solves the wrong problem (pile every 1 on one cell) and reports 2 for [1,1,1], k=3
//     instead of 0.
//
//  4. sum |q - t| is minimized at the MEDIAN of the window, not the mean. q is non-decreasing because
//     p is strictly increasing, so the median is just q[l + k/2]. Prefix sums then give each window's
//     cost in O(1).
//
// OVERFLOW: the return type is int and LeetCode guarantees the answer fits, but the intermediates
// do not. n = 10^5 with 50000 ones parked in the right half gives q == 50000 for every
// one of them and a prefix sum of 2.5e9, past INT_MAX, on an input whose answer is 0. Both the
// prefix array and q[mid]*count must be 64-bit.
class Solution {
public:
    int minMoves(vector<int>& nums, int k) {
        vector<long long> q;                       // q[i] = position of the i-th 1, minus i
        for (int i = 0, seen = 0; i < (int)nums.size(); ++i)
            if (nums[i]) q.push_back(i - seen++);
        int m = (int)q.size();

        vector<long long> pre(m + 1, 0);
        for (int i = 0; i < m; ++i) pre[i + 1] = pre[i] + q[i];

        long long best = LLONG_MAX;
        for (int l = 0; l + k <= m; ++l) {
            int r = l + k - 1, mid = l + k / 2;
            long long med = q[mid];
            long long left  = med * (mid - l) - (pre[mid] - pre[l]);
            long long right = (pre[r + 1] - pre[mid + 1]) - med * (r - mid);
            best = min(best, left + right);
        }
        return (int)best;
    }
};

// ===== Approach 2: same reduction, cost summed directly per window. Time O(n*k), Space O(n).
// The readable form of the recurrence above, and the reference the prefix-sum version is checked
// against. Too slow at n = 10^5 with k = 50000 (2.5e9 operations).
class SolutionQuadratic {
public:
    int minMoves(vector<int>& nums, int k) {
        vector<long long> q;
        for (int i = 0, seen = 0; i < (int)nums.size(); ++i)
            if (nums[i]) q.push_back(i - seen++);
        int m = (int)q.size();
        long long best = LLONG_MAX;
        for (int l = 0; l + k <= m; ++l) {
            long long med = q[l + k / 2], cost = 0;
            for (int i = l; i < l + k; ++i) cost += llabs(q[i] - med);
            best = min(best, cost);
        }
        return (int)best;
    }
};

// ===== Approach 1: BFS over arrangements. Time O(2^n * n), Space O(2^n). Ground truth, n <= ~14.
// Assumes none of the four reductions: it just swaps adjacent cells and counts moves. This is what
// makes it worth keeping, since every plausible-but-wrong variant of this problem (mean instead of
// median, p instead of p-i, non-adjacent windows) still passes all three official samples.
class SolutionBfs {
public:
    int minMoves(vector<int>& nums, int k) {
        int n = (int)nums.size(), start = 0;
        for (int i = 0; i < n; ++i) if (nums[i]) start |= 1 << i;
        auto good = [&](int mask) {
            int run = 0;
            for (int i = 0; i < n; ++i) {
                run = (mask >> i & 1) ? run + 1 : 0;
                if (run >= k) return true;
            }
            return false;
        };
        if (good(start)) return 0;
        vector<int> dist(1 << n, -1);
        deque<int> dq{start};
        dist[start] = 0;
        while (!dq.empty()) {
            int s = dq.front(); dq.pop_front();
            for (int i = 0; i + 1 < n; ++i) {
                if ((s >> i & 1) == (s >> (i + 1) & 1)) continue;   // swapping equal cells is a no-op
                int t = s ^ (1 << i) ^ (1 << (i + 1));
                if (dist[t] >= 0) continue;
                dist[t] = dist[s] + 1;
                if (good(t)) return dist[t];
                dq.push_back(t);
            }
        }
        return -1;                                                   // unreachable, k <= sum(nums)
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // sample 1
        vector<int> a{1, 0, 0, 1, 0, 1};
        assert(Solution().minMoves(a, 2) == 1);
        assert(SolutionQuadratic().minMoves(a, 2) == 1);
        assert(SolutionBfs().minMoves(a, 2) == 1);
    }
    {   // sample 2
        vector<int> a{1, 0, 0, 0, 0, 0, 1, 1};
        assert(Solution().minMoves(a, 3) == 5);
        assert(SolutionQuadratic().minMoves(a, 3) == 5);
        assert(SolutionBfs().minMoves(a, 3) == 5);
    }
    {   // sample 3: already satisfied
        vector<int> a{1, 1, 0, 1};
        assert(Solution().minMoves(a, 2) == 0);
        assert(SolutionBfs().minMoves(a, 2) == 0);
    }
    {   // SEPARATING CASE for using p instead of p - i. Consecutive, not co-located: the answer is 0,
        // but summing |p - median(p)| gives 2.
        vector<int> a{1, 1, 1};
        assert(Solution().minMoves(a, 3) == 0);
        assert(SolutionBfs().minMoves(a, 3) == 0);
    }
    {   // SEPARATING CASE for the mean instead of the median. Ones at 0, 1, 102 give q = [0,0,100];
        // the median costs 100, the mean (33.33) costs about 133.
        vector<int> a(103, 0);
        a[0] = a[1] = a[102] = 1;
        assert(Solution().minMoves(a, 3) == 100);
        assert(SolutionQuadratic().minMoves(a, 3) == 100);
    }
    {   // k = 1 is always free, and k = sum(nums) forces the whole set
        vector<int> a{0, 1, 0, 0, 1};
        assert(Solution().minMoves(a, 1) == 0);
        assert(Solution().minMoves(a, 2) == 2);       // ones at 1 and 4, q = [1,3], cost 2
        assert(SolutionBfs().minMoves(a, 2) == 2);
    }
    {   // all ones, and a single one
        vector<int> ones(8, 1);
        assert(Solution().minMoves(ones, 8) == 0);
        vector<int> solo{0, 0, 1, 0};
        assert(Solution().minMoves(solo, 1) == 0);
    }
    {   // the best window is in the middle, not at either end: a tight pair on each side of a gap
        vector<int> a{1, 1, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 1, 1};
        assert(Solution().minMoves(a, 3) == 0);       // the middle triple is already consecutive
        assert(Solution().minMoves(a, 4) == 4);
        assert(SolutionBfs().minMoves(a, 4) == 4);
    }
    {   // exhaustive agreement with BFS over every binary array up to length 12 and every legal k
        for (int n = 1; n <= 12; ++n)
            for (int mask = 1; mask < (1 << n); ++mask) {
                vector<int> a(n, 0);
                int ones = 0;
                for (int b = 0; b < n; ++b) if (mask >> b & 1) { a[b] = 1; ++ones; }
                for (int k = 1; k <= ones; ++k) {
                    int want = SolutionBfs().minMoves(a, k);
                    assert(Solution().minMoves(a, k) == want);
                    assert(SolutionQuadratic().minMoves(a, k) == want);
                }
            }
    }
    {   // OVERFLOW stress: n = 10^5, 50000 ones already contiguous in the right half. The answer is
        // 0, but the prefix sum of q reaches 50000*50000 = 2.5e9, which an int array wraps.
        vector<int> a(100000, 0);
        for (int i = 50000; i < 100000; ++i) a[i] = 1;
        assert(50000LL * 50000LL > (long long)INT_MAX);
        assert(Solution().minMoves(a, 50000) == 0);
    }
    {   // stress at the limit with a large nonzero answer: n = 10^5, a 1 at every even index,
        // k = all 50000 of them. q[i] = i, median index 25000, cost = 625000000.
        vector<int> a(100000, 0);
        for (int i = 0; i < 100000; i += 2) a[i] = 1;
        assert(Solution().minMoves(a, 50000) == 625000000);
        assert(Solution().minMoves(a, 2) == 1);
        assert(Solution().minMoves(a, 3) == 2);
    }
    {   // stress: 10^5 ones with no zeros anywhere, the degenerate maximum-density input
        vector<int> a(100000, 1);
        assert(Solution().minMoves(a, 100000) == 0);
    }
    puts("minimum-adjacent-swaps-for-k-consecutive-ones: ok");
}
#endif
