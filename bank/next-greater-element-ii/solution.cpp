// next-greater-element-ii | LC 503 | Medium | https://leetcode.com/problems/next-greater-element-ii/
// Approaches: 1) scan forward n-1 steps from each index  2) monotonic stack over 2n  <- primary
// Circular: after the last element comes the first. Constraints: n <= 10^4, |nums[i]| <= 10^9.
// "Greater" is strict, so equal values do not answer each other.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: decreasing monotonic stack, two laps. Time O(n), Space O(n). PRIMARY.
// The stack holds indices whose answer is still unknown, values decreasing from bottom to top.
// A new value pops everything smaller than it and is their answer. The circularity costs one extra
// lap: iterate i over 0 .. 2n-1 using nums[i % n], and only push during the first lap, because the
// second lap exists purely to answer indices left over from the first. Anything still on the stack
// at the end has no greater element anywhere, hence -1.
class Solution {
public:
    vector<int> nextGreaterElements(vector<int>& nums) {
        int n = (int)nums.size();
        vector<int> res(n, -1);
        vector<int> st;                               // indices, values decreasing bottom to top
        st.reserve(n);
        for (int i = 0; i < 2 * n; ++i) {
            int v = nums[i % n];
            while (!st.empty() && nums[st.back()] < v) { res[st.back()] = v; st.pop_back(); }
            if (i < n) st.push_back(i);
        }
        return res;
    }
};

// ===== Approach 1: brute force. Time O(n^2), Space O(1). The derivation.
// From each i, walk the next n-1 positions modulo n and stop at the first strictly greater value.
class SolutionBrute {
public:
    vector<int> nextGreaterElements(vector<int>& nums) {
        int n = (int)nums.size();
        vector<int> res(n, -1);
        for (int i = 0; i < n; ++i)
            for (int step = 1; step < n; ++step)
                if (nums[(i + step) % n] > nums[i]) { res[i] = nums[(i + step) % n]; break; }
        return res;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, vector<int> want) {
    auto a = nums, b = nums;
    assert(Solution().nextGreaterElements(a) == want);
    assert(SolutionBrute().nextGreaterElements(b) == want);
}
int main() {
    check({1, 2, 1}, {2, -1, 2});                     // sample 1: the last 1 wraps around
    check({1, 2, 3, 4, 3}, {2, 3, 4, -1, 4});         // sample 2
    check({5}, {-1});                                 // single element, nothing to wrap to
    check({2, 2, 2}, {-1, -1, -1});                   // "greater" is strict, equals do not count
    check({5, 4, 3, 2, 1}, {-1, 5, 5, 5, 5});         // decreasing: everyone wraps to the head
    check({1, 2, 3, 4, 5}, {2, 3, 4, 5, -1});         // increasing: only the max has no answer
    check({100, 1, 11, 1, 120, 111, 123, 1, -1, -100},
          {120, 11, 120, 120, 123, 123, -1, 100, 100, 100});  // wrap-around for the tail
    check({-1000000000, 1000000000}, {1000000000, -1});       // the stated value bounds
    check({3, 8, 4, 1, 2}, {8, -1, 8, 2, 3});         // wrap for the last two
    {                                                 // random cross-check against the brute force
        mt19937 rng(23);
        for (int t = 0; t < 500; ++t) {
            int n = 1 + rng() % 10;
            vector<int> v(n);
            for (int& x : v) x = (int)(rng() % 7) - 3;   // small range forces plenty of ties
            auto a = v, b = v;
            assert(Solution().nextGreaterElements(a) == SolutionBrute().nextGreaterElements(b));
        }
    }
    {                                                 // n at the stated limit, strictly decreasing:
        int n = 10000;                                // worst case for the stack, O(n^2) for the brute
        vector<int> v(n);
        for (int i = 0; i < n; ++i) v[i] = n - i;
        auto res = Solution().nextGreaterElements(v);
        assert(res[0] == -1);
        for (int i = 1; i < n; ++i) assert(res[i] == n);
    }
    puts("next-greater-element-ii: ok");
}
#endif
