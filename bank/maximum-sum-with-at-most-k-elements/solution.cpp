// maximum-sum-with-at-most-k-elements | LC 3462 | Medium | https://leetcode.com/problems/maximum-sum-with-at-most-k-elements/
// Approaches: 1) per-row top limits[i], then global top k via nth_element  <- primary  2) size-k min-heap over the same candidates
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: shortlist each row, then take the global top k. Time O(n*m log m), Space O(n*m). PRIMARY.
// Two independent greedy steps, and both are safe:
//   1. Inside a row, only the largest limits[i] entries can ever be part of an optimal answer: any
//      chosen element can be swapped for a larger unchosen one in the same row without violating the
//      row cap. So each row contributes a shortlist of size min(limits[i], m).
//   2. Across rows the caps no longer interact, so the answer is just the k largest shortlisted values.
// "At most k" is the same as "exactly k" here only because grid[i][j] >= 0; with negatives you would
// stop early, and this code does too, since nth_element over a shorter list just sums what exists.
// Overflow is real: n*m <= 250000 values of up to 1e5 sum to 2.5e10, well past int32. Hence long long.
class Solution {
public:
    long long maxSum(vector<vector<int>>& grid, vector<int>& limits, int k) {
        vector<int> cand;
        cand.reserve((size_t)grid.size() * grid[0].size());
        for (size_t i = 0; i < grid.size(); ++i) {
            int take = min<int>(limits[i], (int)grid[i].size());
            if (take <= 0) continue;
            vector<int> row = grid[i];
            nth_element(row.begin(), row.begin() + (take - 1), row.end(), greater<int>());
            cand.insert(cand.end(), row.begin(), row.begin() + take);
        }
        int take = min<int>(k, (int)cand.size());
        if (take <= 0) return 0;
        nth_element(cand.begin(), cand.begin() + (take - 1), cand.end(), greater<int>());
        long long sum = 0;
        for (int j = 0; j < take; ++j) sum += cand[j];
        return sum;
    }
};

// ===== Approach 2: min-heap of size k over the shortlists. Time O(n*m log k), Space O(k).
// The version to reach for when the candidate list would not fit in memory: keep only the k best seen
// so far and evict the smallest. Same shortlisting step, since a row still cannot exceed its cap.
class SolutionHeap {
public:
    long long maxSum(vector<vector<int>>& grid, vector<int>& limits, int k) {
        if (k <= 0) return 0;
        priority_queue<int, vector<int>, greater<int>> keep;   // min-heap holding the k largest
        for (size_t i = 0; i < grid.size(); ++i) {
            int take = min<int>(limits[i], (int)grid[i].size());
            if (take <= 0) continue;
            vector<int> row = grid[i];
            sort(row.begin(), row.end(), greater<int>());
            for (int j = 0; j < take; ++j) {
                if ((int)keep.size() < k) keep.push(row[j]);
                else if (keep.top() < row[j]) { keep.pop(); keep.push(row[j]); }
            }
        }
        long long sum = 0;
        while (!keep.empty()) { sum += keep.top(); keep.pop(); }
        return sum;
    }
};

// ===== WRONG on purpose: take the k largest values in the whole grid, ignoring limits.
// It passes both official samples (asserted in main): in sample 1 the global top 2 (4, 3) happen to
// sit in the row whose cap is 2, and in sample 2 the global top 3 (8, 7, 6) happen to respect the
// caps. grid = [[10,9],[1,1]], limits = [1,2], k = 2 breaks it: the global top 2 is 10 + 9 = 19, but
// row 0 may contribute only one element, so the real answer is 10 + 1 = 11.
class SolutionWRONG {
public:
    long long maxSum(vector<vector<int>>& grid, vector<int>& limits, int k) {
        vector<int> all;
        for (auto& row : grid) all.insert(all.end(), row.begin(), row.end());
        sort(all.begin(), all.end(), greater<int>());
        long long sum = 0;
        for (int j = 0; j < min<int>(k, (int)all.size()); ++j) sum += all[j];
        return sum;
    }
};

#ifndef LEETCODE_SUBMIT
static void checkAll(vector<vector<int>> grid, vector<int> limits, int k, long long want) {
    assert(Solution().maxSum(grid, limits, k) == want);
    assert(SolutionHeap().maxSum(grid, limits, k) == want);
}

int main() {
    checkAll({{1, 2}, {3, 4}}, {1, 2}, 2, 7);              // sample 1
    checkAll({{5, 3, 7}, {8, 2, 6}}, {2, 2}, 3, 21);       // sample 2
    checkAll({{10, 9}, {1, 1}}, {1, 2}, 2, 11);            // separates SolutionWRONG (it says 19)
    checkAll({{7}}, {1}, 0, 0);                            // k = 0, allowed by the constraints
    checkAll({{7, 8}, {9, 9}}, {0, 2}, 2, 18);             // a row with limit 0 contributes nothing
    checkAll({{0, 0}, {0, 0}}, {2, 2}, 3, 0);              // all zeros, the other end of the value range
    checkAll({{4, 4, 4}}, {3, }, 2, 8);                    // single row, k below the cap

    { vector<vector<int>> g{{1, 2}, {3, 4}};       vector<int> l{1, 2}; assert(SolutionWRONG().maxSum(g, l, 2) == 7); }
    { vector<vector<int>> g{{5, 3, 7}, {8, 2, 6}}; vector<int> l{2, 2}; assert(SolutionWRONG().maxSum(g, l, 3) == 21); }
    { vector<vector<int>> g{{10, 9}, {1, 1}};      vector<int> l{1, 2}; assert(SolutionWRONG().maxSum(g, l, 2) == 19); }  // != 11

    // Full-size stress: 500 x 500 of the maximum value, every cap 500, k = n*m. Sum is 2.5e10, which
    // is the case an int accumulator silently truncates.
    {
        vector<vector<int>> big(500, vector<int>(500, 100000));
        vector<int> lim(500, 500);
        checkAll(big, lim, 250000, 25000000000LL);
    }
    puts("maximum-sum-with-at-most-k-elements: ok");
}
#endif
