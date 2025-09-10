// largest-rectangle-in-histogram | LC 84 | Hard | https://leetcode.com/problems/largest-rectangle-in-histogram/
// Approaches: 1) monotonic increasing stack, one pass O(n)  <- primary
//             2) brute force: extend every left edge, tracking the running minimum O(n^2)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: monotonic increasing stack of indices. Time O(n), Space O(n). PRIMARY.
// Every maximal rectangle is bounded in height by some bar, so it is enough to ask, for each bar,
// how far it can extend before hitting something shorter. The stack keeps indices of increasing
// heights; when bar i is shorter, every taller index on top is finished and its width is
// i - (index below it in the stack) - 1. The sentinel height 0 at i == n flushes what is left.
// n <= 10^5 and heights <= 10^4 put the answer under 10^9, so int is safe.
class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        int n = (int)heights.size(), best = 0;
        vector<int> st;                                   // indices, heights[st] strictly increasing
        st.reserve(n + 1);
        for (int i = 0; i <= n; ++i) {
            int h = (i == n) ? 0 : heights[i];            // sentinel drains the stack
            while (!st.empty() && heights[st.back()] >= h) {
                int top = st.back();
                st.pop_back();
                int left = st.empty() ? -1 : st.back();   // first strictly shorter bar to the left
                best = max(best, heights[top] * (i - left - 1));
            }
            st.push_back(i);
        }
        return best;
    }
};

// ===== Approach 2: brute force over every span. Time O(n^2), Space O(1). TLEs at n = 10^5.
// The height of a span is its running minimum. This is the version worth stating out loud first:
// the stack in approach 1 is exactly this, with the observation that once a bar's span is closed
// it never needs revisiting.
class SolutionBrute {
public:
    int largestRectangleArea(vector<int>& heights) {
        int best = 0;
        for (int i = 0; i < (int)heights.size(); ++i) {
            int lo = heights[i];
            for (int j = i; j < (int)heights.size(); ++j) {
                lo = min(lo, heights[j]);
                best = max(best, lo * (j - i + 1));
            }
        }
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
static int brute(vector<int> h) { return SolutionBrute().largestRectangleArea(h); }
int main() {
    {                                                     // sample 1: bars 2 and 3 give 5 * 2
        vector<int> h{2, 1, 5, 6, 2, 3};
        assert(Solution().largestRectangleArea(h) == 10);
    }
    {                                                     // sample 2
        vector<int> h{2, 4};
        assert(Solution().largestRectangleArea(h) == 4);
    }
    {                                                     // single bar
        vector<int> h{1};
        assert(Solution().largestRectangleArea(h) == 1);
    }
    {                                                     // a zero-height bar splits the histogram
        vector<int> h{0};
        assert(Solution().largestRectangleArea(h) == 0);
    }
    {                                                     // equal bars: the whole span
        vector<int> h{3, 3, 3, 3};
        assert(Solution().largestRectangleArea(h) == 12);
    }
    {                                                     // strictly increasing, answer spans a suffix
        vector<int> h{1, 2, 3, 4, 5};
        assert(Solution().largestRectangleArea(h) == 9);
    }
    {                                                     // strictly decreasing, answer spans a prefix
        vector<int> h{5, 4, 3, 2, 1};
        assert(Solution().largestRectangleArea(h) == 9);
    }
    {                                                     // random cross-check against the O(n^2) brute force
        mt19937 rng(31);
        for (int trial = 0; trial < 400; ++trial) {
            vector<int> h(rng() % 25 + 1);
            for (int& x : h) x = (int)(rng() % 8);
            assert(Solution().largestRectangleArea(h) == brute(h));
        }
    }
    {                                                     // large: n and heights at the stated limits
        vector<int> h(100000, 10000);
        assert(Solution().largestRectangleArea(h) == 1000000000);  // still fits in int
        vector<int> up(10000);                            // 1..10000, heights at their 10^4 cap
        iota(up.begin(), up.end(), 1);                    // best is max over i of i * (n - i + 1)
        int want = 0;
        for (int i = 1; i <= 10000; ++i) want = max(want, i * (10000 - i + 1));
        assert(Solution().largestRectangleArea(up) == want);
        vector<int> saw(100000);                          // alternating 1 and 10000: best is the full 1-high span
        for (int i = 0; i < 100000; ++i) saw[i] = (i % 2) ? 10000 : 1;
        assert(Solution().largestRectangleArea(saw) == 100000);
    }
    puts("largest-rectangle-in-histogram: ok");
}
#endif
