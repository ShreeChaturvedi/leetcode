// rank-transform-of-an-array | LC 1331 | Easy | https://leetcode.com/problems/rank-transform-of-an-array/
// Approaches: 1) sorted-unique + binary search  <- primary  2) sorted-unique + hash map
// Ranks start at 1, equal values share a rank, and ranks are consecutive: so the rank of x is
// simply (index of x in the sorted distinct array) + 1. n can be 0.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sort a copy, dedupe, lower_bound each element. Time O(n log n), Space O(n). PRIMARY.
class Solution {
public:
    vector<int> arrayRankTransform(vector<int>& arr) {
        vector<int> sorted = arr;
        sort(sorted.begin(), sorted.end());
        sorted.erase(unique(sorted.begin(), sorted.end()), sorted.end());
        vector<int> out(arr.size());
        for (size_t i = 0; i < arr.size(); ++i)
            out[i] = int(lower_bound(sorted.begin(), sorted.end(), arr[i]) - sorted.begin()) + 1;
        return out;
    }
};

// ===== Approach 2: same sort, but precompute value -> rank in a hash map. Time O(n log n), Space O(n).
// Kept because it is the version most people write; it trades the log n lookup for hashing overhead
// and, on this value range (-1e9..1e9), is usually the slower of the two in practice.
class SolutionMap {
public:
    vector<int> arrayRankTransform(vector<int>& arr) {
        vector<int> sorted = arr;
        sort(sorted.begin(), sorted.end());
        unordered_map<int, int> rank;
        rank.reserve(arr.size() * 2);
        for (int v : sorted)
            if (!rank.count(v)) rank[v] = int(rank.size()) + 1;   // first time seen == its rank
        vector<int> out(arr.size());
        for (size_t i = 0; i < arr.size(); ++i) out[i] = rank[arr[i]];
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> arr, vector<int> want) {
    vector<int> a = arr, b = arr;
    assert(Solution().arrayRankTransform(a) == want);
    assert(SolutionMap().arrayRankTransform(b) == want);
}
int main() {
    check({40, 10, 20, 30}, {4, 1, 2, 3});                    // sample 1
    check({100, 100, 100}, {1, 1, 1});                        // sample 2: all equal share rank 1
    check({37, 12, 28, 9, 100, 56, 80, 5, 12},                // sample 3: duplicates mid-array
          {5, 3, 4, 2, 8, 6, 7, 1, 3});
    check({}, {});                                            // n == 0 is allowed by the constraints
    check({7}, {1});                                          // single element
    check({-1000000000, 1000000000, 0}, {1, 3, 2});           // value bounds, no overflow anywhere
    {                                                         // large: 1e5 elements, ranks are 1..n
        vector<int> a(100000);
        for (int i = 0; i < 100000; ++i) a[i] = 100000 - i;
        auto got = Solution().arrayRankTransform(a);
        for (int i = 0; i < 100000; ++i) assert(got[i] == 100000 - i);
    }
    {                                                         // large with heavy duplication
        vector<int> a(100000, 5);
        a[0] = -5;
        auto got = Solution().arrayRankTransform(a);
        assert(got[0] == 1 && got[1] == 2 && got.back() == 2);
    }
    puts("rank-transform-of-an-array: ok");
}
#endif
