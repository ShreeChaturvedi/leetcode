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

#ifndef LEETCODE_SUBMIT
static void check(vector<int> arr, int k, int want) {
    assert(Solution().findKthPositive(arr, k) == want);
    assert(SolutionLinear().findKthPositive(arr, k) == want);
    assert(SolutionBrute().findKthPositive(arr, k) == want);
}
int main() {
    check({2, 3, 4, 7, 11}, 5, 9);        // sample 1: missing 1,5,6,8,9,...
    check({1, 2, 3, 4}, 2, 6);            // sample 2: nothing missing inside, answer is past the end
    check({2}, 1, 1);                     // the answer is before the first element
    check({1}, 1, 2);                     // the answer is one past the only element
    check({2, 3, 4, 7, 11}, 1, 1);
    check({2, 3, 4, 7, 11}, 4, 8);        // last missing value that still lies inside the array's span
    check({2, 3, 4, 7, 11}, 6, 10);
    check({2, 3, 4, 7, 11}, 7, 12);       // first answer past arr.back()
    check({1000}, 1000, 1001);            // arr[i] and k both at their stated maxima
    {   // exhaustive cross-check against the set-based oracle over every subset-shaped array up to 12
        for (int mask = 1; mask < (1 << 12); ++mask) {
            vector<int> arr;
            for (int b = 0; b < 12; ++b)
                if (mask >> b & 1) arr.push_back(b + 1);
            for (int k = 1; k <= 15; ++k) {
                int want = SolutionBrute().findKthPositive(arr, k);
                assert(Solution().findKthPositive(arr, k) == want);
                assert(SolutionLinear().findKthPositive(arr, k) == want);
            }
        }
    }
    {   // n and k at the stated limits, dense array: arr = 1..1000, so the answer is 1000 + k
        vector<int> arr(1000);
        iota(arr.begin(), arr.end(), 1);
        assert(Solution().findKthPositive(arr, 1000) == 2000);
        assert(SolutionLinear().findKthPositive(arr, 1000) == 2000);
    }
    puts("kth-missing-positive-number: ok");
}
#endif
