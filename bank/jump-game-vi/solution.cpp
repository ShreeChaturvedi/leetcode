// jump-game-vi | LC 1696 | Medium | https://leetcode.com/problems/jump-game-vi/
// Approaches: 1) DP + monotonic deque sliding-window maximum, O(n)  <- primary
//             2) DP + lazy-deletion max-heap, O(n log n)
//             3) DP scanning all k predecessors, O(n*k) (the shape of the recurrence, TLEs)
//
// dp[i] = nums[i] + max(dp[i-k .. i-1]), dp[0] = nums[0], answer dp[n-1]. Every index is reachable
// (you can always step +1), so there is no unreachable case to guard.
//
// The window is a fixed-width max over dp, so the deque holds indices with strictly decreasing dp:
// pop from the front once the index falls out of [i-k, i-1], pop from the back while the incoming
// dp is >= the tail (a larger, newer value makes older smaller ones permanently useless). Each
// index enters and leaves once, hence O(n) total despite k being up to 1e5.
//
// n and k are both up to 1e5 and k may exceed n, so the window clamp matters. |nums[i]| <= 1e4 and
// n <= 1e5 bound |dp| by 1e9, which fits in int; no 64-bit accumulator is required.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: monotonic deque. Time O(n), Space O(n). PRIMARY.
class Solution {
public:
    int maxResult(vector<int>& nums, int k) {
        int n = (int)nums.size();
        vector<int> dp(n);
        deque<int> dq;  // indices, dp values strictly decreasing front to back
        dp[0] = nums[0];
        dq.push_back(0);
        for (int i = 1; i < n; ++i) {
            while (!dq.empty() && dq.front() < i - k) dq.pop_front();
            dp[i] = dp[dq.front()] + nums[i];
            while (!dq.empty() && dp[dq.back()] <= dp[i]) dq.pop_back();
            dq.push_back(i);
        }
        return dp[n - 1];
    }
};

// ===== Approach 2: max-heap with lazy deletion. Push (dp[i], i); before reading the max, discard
// tops whose index has fallen out of the window. Time O(n log n), Space O(n).
class SolutionHeap {
public:
    int maxResult(vector<int>& nums, int k) {
        int n = (int)nums.size();
        priority_queue<pair<int, int>> pq;  // (dp value, index), largest first
        int best = nums[0];
        pq.emplace(best, 0);
        for (int i = 1; i < n; ++i) {
            while (pq.top().second < i - k) pq.pop();
            best = pq.top().first + nums[i];
            pq.emplace(best, i);
        }
        return best;
    }
};

// ===== Approach 3: the plain recurrence, scanning back up to k predecessors.
// Time O(n*k) = 1e10 at the limits, Space O(n). Test oracle.
class SolutionBrute {
public:
    int maxResult(vector<int>& nums, int k) {
        int n = (int)nums.size();
        vector<int> dp(n, INT_MIN);
        dp[0] = nums[0];
        for (int i = 1; i < n; ++i) {
            int best = INT_MIN;
            for (int j = max(0, i - k); j < i; ++j) best = max(best, dp[j]);
            dp[i] = best + nums[i];
        }
        return dp[n - 1];
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    // sample 1
    {
        vector<int> a{1, -1, -2, 4, -7, 3};
        assert(Solution().maxResult(a, 2) == 7);
        assert(SolutionHeap().maxResult(a, 2) == 7);
        assert(SolutionBrute().maxResult(a, 2) == 7);
    }
    // sample 2
    {
        vector<int> a{10, -5, -2, 4, 0, 3};
        assert(Solution().maxResult(a, 3) == 17);
        assert(SolutionHeap().maxResult(a, 3) == 17);
    }
    // sample 3: the best route is forced through negatives and nets exactly 0
    {
        vector<int> a{1, -5, -20, 4, -1, 3, -6, -3};
        assert(Solution().maxResult(a, 2) == 0);
        assert(SolutionHeap().maxResult(a, 2) == 0);
    }
    // n = 1: you are already at the last index, score is nums[0] and no jump happens
    {
        vector<int> a{-3};
        assert(Solution().maxResult(a, 1) == -3);
        assert(SolutionHeap().maxResult(a, 1) == -3);
    }
    // k >= n - 1: one jump straight from 0 to the end
    {
        vector<int> a{5, -100, -100, 6};
        assert(Solution().maxResult(a, 3) == 11);
        assert(Solution().maxResult(a, 100000) == 11);
    }
    // k = 1: every index must be visited, so the answer is the whole sum
    {
        vector<int> a{1, -1, 5, -3, 2};
        assert(Solution().maxResult(a, 1) == 4);
        assert(SolutionBrute().maxResult(a, 1) == 4);
    }
    // all negative: the answer is negative, so an accumulator initialized to 0 would be wrong
    {
        vector<int> a{-1, -2, -3, -4};
        assert(Solution().maxResult(a, 2) == -7);   // 0 -> 1 -> 3, that is -1 + -2 + -4
        assert(SolutionBrute().maxResult(a, 2) == -7);
    }
    // randomized cross-check against the O(n*k) recurrence
    {
        mt19937 rng(101);
        for (int t = 0; t < 500; ++t) {
            int n = 1 + (int)(rng() % 40);
            int k = 1 + (int)(rng() % 12);
            vector<int> a(n);
            for (int& x : a) x = (int)(rng() % 41) - 20;
            int want = SolutionBrute().maxResult(a, k);
            assert(Solution().maxResult(a, k) == want);
            assert(SolutionHeap().maxResult(a, k) == want);
        }
    }
    // stress at the stated limits: n = 1e5, k = 1e5. Approach 3 would be 1e10 steps.
    {
        int n = 100000;
        vector<int> a(n);
        mt19937 rng(5);
        for (int& x : a) x = (int)(rng() % 20001) - 10000;
        int got = Solution().maxResult(a, 100000);
        assert(got == SolutionHeap().maxResult(a, 100000));
        // k >= n - 1 allows the direct 0 -> n-1 jump, so the optimum is at least that; it is
        // usually strictly better because positive indices in between are worth detouring through
        assert(got >= a[0] + a[n - 1]);
    }
    // worst-case magnitude: 1e5 copies of 1e4 with k = 1 forces the full 1e9 sum, still an int
    {
        vector<int> a(100000, 10000);
        assert(Solution().maxResult(a, 1) == 1000000000);
    }
    puts("jump-game-vi: ok");
}
#endif
