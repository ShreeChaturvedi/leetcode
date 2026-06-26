// minimum-swaps-to-group-all-1s-together | LC 1151 | Medium (Premium) | https://leetcode.com/problems/minimum-swaps-to-group-all-1s-together/
// Approaches: 1) fixed-size sliding window of width ones  <- primary  2) prefix sums over the same windows
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: slide a window of width `ones`, minimise the zeros inside it. Time O(n), Space O(1). PRIMARY.
// A swap here is between ANY two positions, not adjacent ones, so the cost of choosing a target
// window is just the number of zeros in it: each zero inside pairs with a one outside, one swap each,
// and the counts match because the window width equals the total number of ones. So
//     answer = min over windows of (zeros in window) = ones - max over windows of (ones in window).
// That "any two positions" reading is the whole difference from LC 1703, where moves are adjacent
// swaps and the answer is a median/distance sum instead. Sample 1 already separates the two
// (1 here, 2 there), so the mistake shows up immediately.
// Edge case not in any sample: ones == 0 means an all-zero array, the window has width 0, and the
// answer is 0. The loop below returns 0 there because best stays 0 and ones - best = 0.
// Also worth noting: this is the linear version, not the circular one. LC 2134 is the circular
// variant, and sample 3 separates them (wrapping window [6..10]+[0] holds 4 ones and would give 2).
class Solution {
public:
    int minSwaps(vector<int>& data) {
        int n = (int)data.size();
        int ones = 0;
        for (int v : data) ones += v;
        if (ones <= 1) return 0;                      // 0 or 1 ones are already grouped
        int cur = 0, best = 0;
        for (int i = 0; i < n; ++i) {
            cur += data[i];
            if (i >= ones) cur -= data[i - ones];     // keep exactly `ones` cells in the window
            best = max(best, cur);
        }
        return ones - best;
    }
};

// ===== Approach 2: prefix sums, then read each window off in O(1). Time O(n), Space O(n).
// Same windows, spelled out. Useful when several window widths get queried, or when you want the
// window bounds visible for debugging.
class SolutionPrefix {
public:
    int minSwaps(vector<int>& data) {
        int n = (int)data.size();
        vector<int> pre(n + 1, 0);
        for (int i = 0; i < n; ++i) pre[i + 1] = pre[i] + data[i];
        int ones = pre[n];
        if (ones <= 1) return 0;
        int best = 0;
        for (int i = 0; i + ones <= n; ++i) best = max(best, pre[i + ones] - pre[i]);
        return ones - best;
    }
};

#ifndef LEETCODE_SUBMIT
// Reference: try every landing window explicitly and count the zeros in it.
static int bruteForce(const vector<int>& data) {
    int n = (int)data.size(), ones = 0;
    for (int v : data) ones += v;
    if (ones <= 1) return 0;
    int best = INT_MAX;
    for (int i = 0; i + ones <= n; ++i) {
        int zeros = 0;
        for (int j = i; j < i + ones; ++j) zeros += (data[j] == 0);
        best = min(best, zeros);
    }
    return best;
}

static void checkAll(vector<int> data, int want) {
    assert(Solution().minSwaps(data) == want);
    assert(SolutionPrefix().minSwaps(data) == want);
    assert(bruteForce(data) == want);
}

int main() {
    checkAll({1, 0, 1, 0, 1}, 1);                          // sample 1
    checkAll({0, 0, 0, 1, 0}, 0);                          // sample 2, a single 1
    checkAll({1, 0, 1, 0, 1, 0, 0, 1, 1, 0, 1}, 3);        // sample 3
    checkAll({0}, 0);                                      // n = 1, no ones at all
    checkAll({1}, 0);                                      // n = 1, one 1
    checkAll({0, 0, 0, 0}, 0);                             // all zeros: window width 0
    checkAll({1, 1, 1, 1}, 0);                             // all ones: window is the whole array
    checkAll({1, 1, 0, 0, 1, 1}, 2);                       // two equal blocks, every width-4 window holds 2 ones
    checkAll({1, 0, 0, 0, 0, 0, 1}, 1);                    // ones at both ends, far apart

    // Randomised cross-check against the explicit window scan.
    {
        mt19937 rng(1151);
        for (int iter = 0; iter < 500; ++iter) {
            int n = 1 + (int)(rng() % 14);
            vector<int> d(n);
            for (int i = 0; i < n; ++i) d[i] = (int)(rng() % 2);
            checkAll(d, bruteForce(d));
        }
    }

    // n at the stated limit: 1e5 alternating bits, 5e4 ones. The best window of width 5e4 holds
    // 25000 ones, so 25000 swaps. The brute force is quadratic, so only the two real solutions run.
    {
        vector<int> big(100000);
        for (int i = 0; i < 100000; ++i) big[i] = i % 2;
        assert(Solution().minSwaps(big) == 25000);
        assert(SolutionPrefix().minSwaps(big) == 25000);
    }
    puts("minimum-swaps-to-group-all-1s-together: ok");
}
#endif
