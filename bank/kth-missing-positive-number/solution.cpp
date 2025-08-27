// kth-missing-positive-number | LC 1539 | Easy | https://leetcode.com/problems/kth-missing-positive-number/
// Approaches: 1) linear scan O(n + k)  2) binary search on the missing count O(log n) <- primary
// Constraints: 1 <= arr.length <= 1000, 1 <= arr[i] <= 1000, arr strictly increasing, 1 <= k <= 1000.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: binary search on "how many positives are missing before arr[i]". Time O(log n), Space O(1). PRIMARY.
// If the array were exactly 1,2,3,... then arr[i] would be i+1. So missing(i) = arr[i] - (i+1), and
// missing() is non-decreasing, which is what makes it binary-searchable.
// Find the first index whose missing count reaches k. Everything left of it accounts for lo values that
// are PRESENT, so the k-th missing number is lo + k.
class Solution {
public:
    int findKthPositive(vector<int>& arr, int k) {
        int lo = 0, hi = arr.size();                      // hi = n means the answer is past the array
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (arr[mid] - (mid + 1) < k) lo = mid + 1;
            else hi = mid;
        }
        return lo + k;
    }
};

// ===== Approach 1: walk the array, spend k on the gaps. Time O(n), Space O(1). The derivation.
// Same identity, checked one index at a time instead of bisected.
class SolutionLinear {
public:
    int findKthPositive(vector<int>& arr, int k) {
        for (int i = 0; i < (int)arr.size(); ++i) {
            if (arr[i] - (i + 1) >= k) return i + k;       // the k-th missing sits before arr[i]
        }
        return arr.size() + k;                             // ran out of array, keep counting past the end
    }
};

// ===== Approach 0: mark and count. Time O(max + k), Space O(max). Only sane because arr[i] <= 1000.
// Kept as the obviously-correct oracle the other two are checked against.
class SolutionBrute {
public:
    int findKthPositive(vector<int>& arr, int k) {
        unordered_set<int> present(arr.begin(), arr.end());
        int seen = 0;
        for (int v = 1;; ++v) {
            if (present.count(v)) continue;
            if (++seen == k) return v;
        }
    }
};
