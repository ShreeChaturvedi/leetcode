// number-of-visible-people-in-a-queue | LC 1944 | Hard | https://leetcode.com/problems/number-of-visible-people-in-a-queue/
// Approaches: 1) brute running max, O(n^2)  2) monotonic decreasing stack, right to left, O(n)  <- primary
//
// Restating the visibility rule usefully: walking right from i, person i sees exactly the strict
// prefix maxima of heights[i+1..], and stops at (and including) the first one taller than
// heights[i]. So answer[i] = (number of people popped) + (1 if someone is still standing after).
//
// Right-to-left with a stack of heights that is strictly decreasing bottom to top: everything on
// the stack shorter than heights[i] is visible and then permanently hidden by i, so pop and count.
// If the stack is non-empty after popping, its top is taller than i and is the last person i sees,
// so add one. Each person is pushed and popped once, hence O(n) total despite the inner loop.
//
// n <= 1e5 makes the O(n^2) brute force a real timeout, not a theoretical one: [n, 1, 2, ..., n-1]
// costs ~5e9 comparisons there. Heights are distinct per the constraints, so > and >= behave the
// same on the pop test; using > keeps it correct if that guarantee were ever dropped.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: monotonic stack from the right. Time O(n), Space O(n). PRIMARY.
class Solution {
public:
    vector<int> canSeePersonsCount(vector<int>& heights) {
        int n = heights.size();
        vector<int> ans(n, 0), st;                      // st holds heights, decreasing bottom->top
        st.reserve(n);
        for (int i = n - 1; i >= 0; --i) {
            int seen = 0;
            while (!st.empty() && st.back() < heights[i]) { st.pop_back(); ++seen; }
            if (!st.empty()) ++seen;                    // the first taller person is visible too
            ans[i] = seen;
            st.push_back(heights[i]);
        }
        return ans;
    }
};

// ===== Approach 1: brute force from the definition. Time O(n^2), Space O(1) extra.
// Kept because it is where the prefix-maxima reading comes from: scan right, track the tallest
// seen so far, count anyone who beats it, stop once someone beats heights[i].
class SolutionBrute {
public:
    vector<int> canSeePersonsCount(vector<int>& heights) {
        int n = heights.size();
        vector<int> ans(n, 0);
        for (int i = 0; i < n; ++i) {
            int best = 0;                               // heights are >= 1, so 0 is below all
            for (int j = i + 1; j < n; ++j) {
                if (heights[j] > best) { ++ans[i]; best = heights[j]; }
                if (heights[j] > heights[i]) break;     // taller than i blocks everything beyond
            }
        }
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
static vector<int> both(vector<int> h) {
    vector<int> a = Solution().canSeePersonsCount(h);
    vector<int> b = SolutionBrute().canSeePersonsCount(h);
    assert(a == b);
    return a;
}

int main() {
    assert((both({10,6,8,5,11,9}) == vector<int>{3,1,2,1,1,0}));      // sample 1
    assert((both({5,1,2,3,10}) == vector<int>{4,1,1,1,0}));           // sample 2
    assert((both({7}) == vector<int>{0}));                            // n == 1, nobody to the right
    assert((both({1,2}) == vector<int>{1,0}));
    assert((both({2,1}) == vector<int>{1,0}));

    // Strictly increasing: everyone is blocked immediately by their neighbour, all 1s.
    assert((both({1,2,3,4,5}) == vector<int>{1,1,1,1,0}));
    // Strictly decreasing: the person after you is shorter and hides the rest, still all 1s.
    // This is the case where a stack that never pops would look right.
    assert((both({5,4,3,2,1}) == vector<int>{1,1,1,1,0}));
    // Tallest in front of an increasing run: person 0 sees every single one of them.
    assert((both({100,1,2,3,4}) == vector<int>{4,1,1,1,0}));
    // A valley: 9 sees 1 and 8 but not 7, because 8 blocks it.
    assert((both({9,1,8,7}) == vector<int>{2,1,1,0}));

    // Random cross-check of the stack against the definition-level brute force.
    {
        mt19937 rng(20260727);
        for (int trial = 0; trial < 300; ++trial) {
            int n = 1 + (int)(rng() % 12);
            vector<int> h(n);
            iota(h.begin(), h.end(), 1);                 // distinct, as the constraints promise
            shuffle(h.begin(), h.end(), rng);
            both(h);
        }
    }

    // Stress at n = 1e5, the worst case for the stack: one pop-everything step. Brute force would
    // do ~5e9 comparisons here, so only the stack version is run.
    {
        int n = 100000;
        vector<int> h(n);
        h[0] = n;
        for (int i = 1; i < n; ++i) h[i] = i;            // [n, 1, 2, ..., n-1], all distinct
        vector<int> ans = Solution().canSeePersonsCount(h);
        assert(ans[0] == n - 1);                         // person 0 sees the whole increasing run
        assert(ans[n - 1] == 0);
        for (int i = 1; i + 1 < n; ++i) assert(ans[i] == 1);
    }
    // Stress at n = 1e5 increasing, which grows the stack to full depth.
    {
        int n = 100000;
        vector<int> h(n);
        iota(h.begin(), h.end(), 1);
        vector<int> ans = Solution().canSeePersonsCount(h);
        assert(ans[n - 1] == 0);
        for (int i = 0; i + 1 < n; ++i) assert(ans[i] == 1);
    }
    puts("number-of-visible-people-in-a-queue: ok");
}
#endif
