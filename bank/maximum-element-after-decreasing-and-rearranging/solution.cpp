// maximum-element-after-decreasing-and-rearranging | LC 1846 | Medium |
// https://leetcode.com/problems/maximum-element-after-decreasing-and-rearranging/
// Approaches: 1) sort, then clamp each element to prev+1, O(n log n)  <- primary
//             2) counting sort clamped at n, O(n) time and space, since the answer never exceeds n
// arr.length <= 1e5, arr[i] in [1, 1e9]. All values are positive, so the "decrease to a smaller
// POSITIVE integer" restriction never bites: the target for slot 0 is 1 and every arr[i] >= 1.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sort + greedy clamp. Time O(n log n), Space O(1) beyond the sort. PRIMARY.
// Sorting is free to assume: rearranging is one of the allowed operations, and in the final array
// the maximum is reached by a non-decreasing run from 1, so putting the sorted order in place is
// optimal. Then walk left to right holding prev, the value already assigned:
//   prev = min(prev + 1, arr[i])
// You can never jump more than one above the previous slot (adjacent difference <= 1), and you can
// never exceed arr[i] because only decreases are allowed. Taking the max of the two is the greedy,
// and it is safe: raising a slot as high as legally possible never constrains a later slot, whose
// own cap is min(prev+1, arr[j]) and is monotone in prev.
// The answer is the last prev, which is the largest element since prev is non-decreasing.
class Solution {
public:
    int maximumElementAfterDecrementingAndRearranging(vector<int>& arr) {
        sort(arr.begin(), arr.end());
        int prev = 0;                                   // slot -1 is a virtual 0 so slot 0 lands on 1
        for (int x : arr) prev = min(prev + 1, x);
        return prev;
    }
};

// ===== Approach 2: counting sort clamped at n. Time O(n), Space O(n).
// The answer is at most n (n slots rising by at most 1 from 1), so any value above n is
// indistinguishable from n: bucket it there. Then the same greedy over the buckets. This is the
// version that matters when arr[i] is huge and n log n sorting is the bottleneck.
class SolutionCount {
public:
    int maximumElementAfterDecrementingAndRearranging(vector<int>& arr) {
        int n = (int)arr.size();
        vector<int> cnt(n + 1, 0);
        for (int x : arr) ++cnt[min(x, n)];             // x >= 1, so index 0 stays empty
        int prev = 0;
        for (int v = 1; v <= n; ++v)
            for (int k = 0; k < cnt[v]; ++k) prev = min(prev + 1, v);
        return prev;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    { vector<int> a{2,2,1,2,1};   assert(Solution().maximumElementAfterDecrementingAndRearranging(a) == 2); }
    { vector<int> a{100,1,1000};  assert(Solution().maximumElementAfterDecrementingAndRearranging(a) == 3); }
    { vector<int> a{1,2,3,4,5};   assert(Solution().maximumElementAfterDecrementingAndRearranging(a) == 5); }

    // single element: whatever it is, it must be decreased to 1.
    { vector<int> a{1};           assert(Solution().maximumElementAfterDecrementingAndRearranging(a) == 1); }
    { vector<int> a{1000000000};  assert(Solution().maximumElementAfterDecrementingAndRearranging(a) == 1); }

    // all identical: every duplicate past the first is stuck at the same value, so the run stalls.
    { vector<int> a{7,7,7,7};     assert(Solution().maximumElementAfterDecrementingAndRearranging(a) == 4); }
    { vector<int> a{2,2,2,2};     assert(Solution().maximumElementAfterDecrementingAndRearranging(a) == 2); }

    // the case that breaks "answer = number of distinct values": {1,1,2} has 2 distinct values and
    // answer 2, but {1,2,2,3} has 3 distinct and answer 3 while {5,5,5} has 1 distinct and answer 3.
    { vector<int> a{5,5,5};       assert(Solution().maximumElementAfterDecrementingAndRearranging(a) == 3); }

    // the case that breaks "answer = n": a value of 1 repeated caps everything.
    { vector<int> a{1,1,1,1};     assert(Solution().maximumElementAfterDecrementingAndRearranging(a) == 1); }

    // randomized cross-check of the two approaches.
    {
        mt19937 rng(1846);
        for (int t = 0; t < 2000; ++t) {
            int n = (int)(rng() % 9) + 1;
            vector<int> a(n);
            for (int& x : a) x = (int)(rng() % 12) + 1;
            vector<int> b = a;
            assert(Solution().maximumElementAfterDecrementingAndRearranging(a) ==
                   SolutionCount().maximumElementAfterDecrementingAndRearranging(b));
        }
    }

    // n at the stated limit with values at the stated limit.
    {
        vector<int> a(100000, 1000000000);
        vector<int> b = a;
        assert(Solution().maximumElementAfterDecrementingAndRearranging(a) == 100000);
        assert(SolutionCount().maximumElementAfterDecrementingAndRearranging(b) == 100000);
    }

    puts("maximum-element-after-decreasing-and-rearranging: ok");
}
#endif
