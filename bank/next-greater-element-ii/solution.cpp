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
    puts("next-greater-element-ii: ok");
}
#endif
