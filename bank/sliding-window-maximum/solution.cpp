// sliding-window-maximum | LC 239 | Hard | https://leetcode.com/problems/sliding-window-maximum/
// Approaches: 1) monotonic deque of indices O(n)  <- primary
//             2) max-heap with lazy deletion O(n log n)  3) brute force per window O(nk)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: monotonic deque of indices. Time O(n), Space O(k). PRIMARY.
// The deque holds indices whose values strictly decrease, so the front is always the window max.
// A new element evicts every smaller one from the back: those can never be the max again, because
// the newcomer is larger AND survives longer. Each index is pushed and popped once, hence O(n).
// Store indices, not values, so the front can be aged out by position.
class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        int n = (int)nums.size();
        vector<int> ans;
        ans.reserve(max(0, n - k + 1));
        deque<int> dq;                                    // indices, nums[dq] decreasing
        for (int i = 0; i < n; ++i) {
            if (!dq.empty() && dq.front() <= i - k) dq.pop_front();   // left edge slid past
            while (!dq.empty() && nums[dq.back()] <= nums[i]) dq.pop_back();
            dq.push_back(i);
            if (i >= k - 1) ans.push_back(nums[dq.front()]);
        }
        return ans;
    }
};

// ===== Approach 2: max-heap with lazy deletion. Time O(n log n), Space O(n).
// A heap cannot remove the element that just left the window, so instead push (value, index) and
// discard stale tops at read time. Simpler to reach for under pressure, and fine for n = 10^5, but
// the heap can grow to n entries because nothing is ever evicted eagerly.
class SolutionHeap {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        int n = (int)nums.size();
        vector<int> ans;
        ans.reserve(max(0, n - k + 1));
        priority_queue<pair<int, int>> pq;                // (value, index), max by value
        for (int i = 0; i < n; ++i) {
            pq.emplace(nums[i], i);
            if (i >= k - 1) {
                while (pq.top().second <= i - k) pq.pop();  // stale: fell out of the window
                ans.push_back(pq.top().first);
            }
        }
        return ans;
    }
};

// ===== Approach 3: recompute each window. Time O(nk), Space O(1). TLEs at n = 10^5, k = 10^4.
class SolutionBrute {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        vector<int> out;
        for (int i = 0; i + k <= (int)nums.size(); ++i)
            out.push_back(*max_element(nums.begin() + i, nums.begin() + i + k));
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static vector<int> brute(vector<int> a, int k) { return SolutionBrute().maxSlidingWindow(a, k); }
int main() {
    {                                                     // sample 1
        vector<int> a{1, 3, -1, -3, 5, 3, 6, 7};
        assert((Solution().maxSlidingWindow(a, 3) == vector<int>{3, 3, 5, 5, 6, 7}));
    }
    {                                                     // sample 2, single element
        vector<int> a{1};
        assert((Solution().maxSlidingWindow(a, 1) == vector<int>{1}));
    }
    {                                                     // k == 1 is the identity
        vector<int> a{9, 2, 7, 4};
        assert(Solution().maxSlidingWindow(a, 1) == a);
    }
    {                                                     // k == n, one window
        vector<int> a{9, 2, 7, 4};
        assert((Solution().maxSlidingWindow(a, 4) == vector<int>{9}));
    }
    {                                                     // decreasing input: the max ages out every step
        vector<int> a{5, 4, 3, 2, 1};
        assert((Solution().maxSlidingWindow(a, 2) == vector<int>{5, 4, 3, 2}));
    }
    {                                                     // duplicates, where a <= vs < in the eviction matters
        vector<int> a{2, 2, 2, 2};
        assert((Solution().maxSlidingWindow(a, 2) == vector<int>{2, 2, 2}));
    }
    {                                                     // value bounds from the constraints
        vector<int> a{INT_MIN, INT_MAX, INT_MIN};
        assert((Solution().maxSlidingWindow(a, 2) == vector<int>{INT_MAX, INT_MAX}));
    }
    {                                                     // random cross-check against the O(nk) brute force
        mt19937 rng(23);
        for (int trial = 0; trial < 300; ++trial) {
            int n = (int)(rng() % 30) + 1, k = (int)(rng() % n) + 1;
            vector<int> a(n);
            for (int& x : a) x = (int)(rng() % 21) - 10;
            auto want = brute(a, k);
            assert(Solution().maxSlidingWindow(a, k) == want);
            assert(SolutionHeap().maxSlidingWindow(a, k) == want);
        }
    }
    {                                                     // large: n at the 10^5 limit, would be 10^9 ops if O(nk)
        int n = 100000, k = 10000;
        vector<int> a(n);
        mt19937 rng(5);
        for (int& x : a) x = (int)(rng() % 1000000);
        auto got = Solution().maxSlidingWindow(a, k);
        assert((int)got.size() == n - k + 1);
        assert(got.front() == *max_element(a.begin(), a.begin() + k));
        assert(got.back() == *max_element(a.end() - k, a.end()));
        assert(SolutionHeap().maxSlidingWindow(a, k) == got);
    }
    puts("sliding-window-maximum: ok");
}
#endif
