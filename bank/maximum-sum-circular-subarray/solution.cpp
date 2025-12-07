// maximum-sum-circular-subarray | LC 918 | Medium | https://leetcode.com/problems/maximum-sum-circular-subarray/
// Approaches: 1) two Kadanes, max(best straight, total - worst straight)  <- primary
//             2) prefix sums + monotonic deque over the doubled array, O(n)
//             3) brute O(n^2), the oracle the tests check the other two against.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: Kadane twice. Time O(n), Space O(1). PRIMARY.
// A circular subarray is either straight (no wrap) or it wraps, and a wrapping subarray is exactly
// the complement of a straight one, so its sum is total - (sum of some straight middle block).
// Maximize that by minimizing the middle block, i.e. run Kadane for the minimum too.
//
// THE TRAP: when every element is negative the minimum subarray is the whole array, so
// total - minSum == 0, which claims the empty subarray. The problem demands a non-empty one.
// Guard with `maxSum < 0` (equivalently minSum == total) and return maxSum, the least negative
// element. Without this line [-3,-2,-3] returns 0 instead of -2 and the sample catches you.
class Solution {
public:
    int maxSubarraySumCircular(vector<int>& nums) {
        int total = 0;
        int curMax = 0, maxSum = INT_MIN;
        int curMin = 0, minSum = INT_MAX;
        for (int x : nums) {
            total += x;
            curMax = max(curMax + x, x);
            maxSum = max(maxSum, curMax);
            curMin = min(curMin + x, x);
            minSum = min(minSum, curMin);
        }
        if (maxSum < 0) return maxSum;          // all negative: the wrap branch would say 0
        return max(maxSum, total - minSum);
    }
};

// ===== Approach 2: prefix sums over nums+nums with a monotonic deque. Time O(n), Space O(n).
// Concatenating the array makes every circular subarray a straight window of length <= n. With
// P[i] the prefix sum, the best window ending at j is P[j] - min(P[i]) for j-n <= i < j, and a
// deque keeping P increasing serves that sliding minimum in O(1) amortized. Slower in practice but
// it generalizes to "at most k elements", which the Kadane trick cannot.
class SolutionDeque {
public:
    int maxSubarraySumCircular(vector<int>& nums) {
        int n = nums.size();
        vector<long long> P(2 * n + 1, 0);
        for (int i = 0; i < 2 * n; ++i) P[i + 1] = P[i] + nums[i % n];
        long long best = LLONG_MIN;
        deque<int> dq;                          // indices into P, P values increasing
        dq.push_back(0);
        for (int j = 1; j <= 2 * n; ++j) {
            while (!dq.empty() && dq.front() < j - n) dq.pop_front();   // window is <= n elements
            best = max(best, P[j] - P[dq.front()]);
            while (!dq.empty() && P[dq.back()] >= P[j]) dq.pop_back();
            dq.push_back(j);
        }
        return (int)best;
    }
};

// ===== Approach 3: brute force. Time O(n^2), Space O(1). Kept as the test oracle.
class SolutionBrute {
public:
    int maxSubarraySumCircular(vector<int>& nums) {
        int n = nums.size();
        int best = INT_MIN;
        for (int i = 0; i < n; ++i) {
            int sum = 0;
            for (int len = 1; len <= n; ++len) {
                sum += nums[(i + len - 1) % n];
                best = max(best, sum);
            }
        }
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> v, int want) {
    vector<int> a = v, b = v, c = v;
    assert(Solution().maxSubarraySumCircular(a) == want);
    assert(SolutionDeque().maxSubarraySumCircular(b) == want);
    assert(SolutionBrute().maxSubarraySumCircular(c) == want);
}
int main() {
    check({1, -2, 3, -2}, 3);            // sample 1, best is straight
    check({5, -3, 5}, 10);               // sample 2, best wraps
    check({-3, -2, -3}, -2);             // sample 3, ALL NEGATIVE: total - minSum == 0 is wrong
    check({-1}, -1);                     // single negative element
    check({7}, 7);                       // single positive element
    check({-5, -2, -9}, -2);             // all negative again, minimum is the whole array
    check({3, 1, 4}, 8);                 // all positive: the whole array, wrap or not
    check({0, 0, 0}, 0);                 // all zero, answer is 0 but only via a non-empty subarray
    check({-2, 4, -5, 4, -5, 9, 4}, 15); // wrap picking up the tail 9,4 and the head is worse
    check({2, -2, 2, -2}, 2);            // ties between wrapping and straight
    check({-30000, 30000}, 30000);       // value bounds from the constraints

    {   // 300 random arrays against the brute oracle, negatives included on purpose
        mt19937 rng(918);
        for (int t = 0; t < 300; ++t) {
            int n = 1 + (int)(rng() % 12);
            vector<int> v(n);
            for (int& x : v) x = (int)(rng() % 21) - 10;
            vector<int> a = v, b = v, c = v;
            int want = SolutionBrute().maxSubarraySumCircular(c);
            assert(Solution().maxSubarraySumCircular(a) == want);
            assert(SolutionDeque().maxSubarraySumCircular(b) == want);
        }
        for (int t = 0; t < 100; ++t) {         // all-negative arrays only
            int n = 1 + (int)(rng() % 10);
            vector<int> v(n);
            for (int& x : v) x = -1 - (int)(rng() % 10);
            vector<int> a = v, c = v;
            assert(Solution().maxSubarraySumCircular(a) == SolutionBrute().maxSubarraySumCircular(c));
        }
    }
    {   // n at the stated limit, 3*10^4: O(n^2) would be 9*10^8 ops, the two O(n) ones must agree
        int n = 30000;
        vector<int> v(n);
        mt19937 rng(7);
        for (int& x : v) x = (int)(rng() % 60001) - 30000;
        vector<int> a = v, b = v;
        assert(Solution().maxSubarraySumCircular(a) == SolutionDeque().maxSubarraySumCircular(b));
    }
    puts("maximum-sum-circular-subarray: ok");
}
#endif
