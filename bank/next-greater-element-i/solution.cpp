// next-greater-element-i | LC 496 | Easy | https://leetcode.com/problems/next-greater-element-i/
// Approaches: 1) monotonic decreasing stack over nums2 + hash map O(n + m) <- primary
//             2) brute force: find x in nums2, scan right O(n * m)
// nums1 is a subset of nums2 and all values across both are unique, so a value keys a lookup table
// cleanly. "Next greater" means the first element strictly greater to the RIGHT in nums2; -1 if none.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: monotonic stack, one pass over nums2. Time O(n + m), Space O(m). PRIMARY.
// Keep a stack of values still waiting for their answer, decreasing from bottom to top. A new value
// v is the next greater element for every stacked value below it, so pop those and record v. Each
// value is pushed once and popped once, so the nested loop is still linear.
class Solution {
public:
    vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
        unordered_map<int, int> next;                    // value -> its next greater element
        next.reserve(nums2.size() * 2);
        vector<int> st;
        for (int v : nums2) {
            while (!st.empty() && st.back() < v) {       // v resolves everything smaller below it
                next[st.back()] = v;
                st.pop_back();
            }
            st.push_back(v);
        }
        vector<int> out;
        out.reserve(nums1.size());
        for (int v : nums1) {
            auto it = next.find(v);                      // anything left on the stack has no answer
            out.push_back(it == next.end() ? -1 : it->second);
        }
        return out;
    }
};

// ===== Approach 2: brute force. Time O(n * m), Space O(1). The starting point.
// For each query, find it in nums2 and walk right until something bigger shows up. Fine at the
// stated limits (both arrays <= 1000) but it redoes the same rightward scans over and over.
class SolutionBrute {
public:
    vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
        vector<int> out;
        for (int v : nums1) {
            int ans = -1;
            size_t i = 0;
            while (i < nums2.size() && nums2[i] != v) ++i;
            for (++i; i < nums2.size(); ++i)
                if (nums2[i] > v) { ans = nums2[i]; break; }
            out.push_back(ans);
        }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> a, vector<int> b, vector<int> want) {
    assert(Solution().nextGreaterElement(a, b) == want);
    assert(SolutionBrute().nextGreaterElement(a, b) == want);
}
int main() {
    check({4, 1, 2}, {1, 3, 4, 2}, {-1, 3, -1});         // sample 1
    check({2, 4}, {1, 2, 3, 4}, {3, -1});                // sample 2
    check({1}, {1}, {-1});                               // single element, nothing to its right
    check({1, 2, 3}, {1, 2, 3}, {2, 3, -1});             // increasing: every answer is the neighbour
    check({3, 2, 1}, {3, 2, 1}, {-1, -1, -1});           // decreasing: the stack never pops
    check({5, 3}, {2, 5, 1, 3, 4}, {-1, 4});             // answer is several positions to the right
    check({0, 10000}, {10000, 0}, {-1, -1});             // boundary values from the constraints
    check({1, 3, 5, 2, 4}, {6, 5, 4, 3, 2, 1}, {-1, -1, -1, -1, -1});   // strictly decreasing nums2
    {                                                    // large: n = m = 1000, the stated limit
        int m = 1000;
        vector<int> b(m), a;
        for (int i = 0; i < m; ++i) b[i] = m - 1 - i;    // decreasing, then one big value at the end
        b.back() = 100000;
        for (int i = 0; i < m; ++i) a.push_back(b[i]);
        auto got = Solution().nextGreaterElement(a, b);
        assert(got.size() == (size_t)m);
        for (int i = 0; i + 1 < m; ++i) assert(got[i] == 100000);   // all resolved by the last element
        assert(got[m - 1] == -1);
        assert(got == SolutionBrute().nextGreaterElement(a, b));
    }
    puts("next-greater-element-i: ok");
}
#endif
