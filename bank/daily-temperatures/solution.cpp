// daily-temperatures | LC 739 | Medium | https://leetcode.com/problems/daily-temperatures/
// Approaches: 1) brute O(n^2)  2) monotonic stack O(n) <- primary  3) right-to-left jumping O(n)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: monotonic decreasing stack of INDICES. Time O(n), Space O(n). PRIMARY.
// The stack holds days still waiting for a warmer day, temperatures strictly decreasing bottom to top.
// Today resolves every waiting day it beats, and each index is pushed and popped once.
class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        int n = temperatures.size();
        vector<int> ans(n, 0);
        vector<int> st;                                   // indices, temps decreasing
        st.reserve(n);
        for (int i = 0; i < n; ++i) {
            while (!st.empty() && temperatures[st.back()] < temperatures[i]) {
                ans[st.back()] = i - st.back();
                st.pop_back();
            }
            st.push_back(i);
        }
        return ans;                                       // days left on the stack keep 0
    }
};

// ===== Approach 3: scan right to left, hop along answers already computed. Time O(n) amortized, Space O(1) extra.
// If day j is not warmer than day i, day i can skip straight to j + ans[j]: everything between j and
// that day is <= temperatures[j] <= temperatures[i]. ans[j] == 0 means nothing warmer exists at all.
class SolutionJump {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        int n = temperatures.size();
        vector<int> ans(n, 0);
        for (int i = n - 2; i >= 0; --i) {
            int j = i + 1;
            while (j < n && temperatures[j] <= temperatures[i]) {
                if (ans[j] == 0) { j = n; break; }         // no warmer day after j, so none after i
                j += ans[j];
            }
            if (j < n) ans[i] = j - i;
        }
        return ans;
    }
};

// ===== Approach 1: brute force, scan forward from every day. Time O(n^2), Space O(1). The starting point.
class SolutionBrute {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        int n = temperatures.size();
        vector<int> ans(n, 0);
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j)
                if (temperatures[j] > temperatures[i]) { ans[i] = j - i; break; }
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> t, vector<int> want) {
    vector<int> a = t, b = t, c = t;
    assert(Solution().dailyTemperatures(a) == want);
    assert(SolutionJump().dailyTemperatures(b) == want);
    assert(SolutionBrute().dailyTemperatures(c) == want);
}
int main() {
    check({73, 74, 75, 71, 69, 72, 76, 73}, {1, 1, 4, 2, 1, 1, 0, 0});   // sample 1
    check({30, 40, 50, 60}, {1, 1, 1, 0});                               // sample 2, strictly increasing
    check({30, 60, 90}, {1, 1, 0});                                      // sample 3
    check({50}, {0});                                                    // single day
    check({70, 70, 70, 70}, {0, 0, 0, 0});                               // all equal: > is strict, so never warmer
    check({100, 90, 80, 70}, {0, 0, 0, 0});                              // strictly decreasing, stack never pops
    check({70, 70, 71}, {2, 1, 0});                                      // ties then a break: equal must not resolve
    check({30, 100, 30, 30, 30, 31}, {1, 0, 3, 2, 1, 0});                 // the jump approach hops over the flat run
    {   // deep stack + late resolution: 30..99 descending, then one 100 that pops all of them
        int n = 100000;
        vector<int> t(n);
        for (int i = 0; i < n - 1; ++i) t[i] = 100 - (i % 70) - 1;       // 30..99, sawtooth
        t[n - 1] = 100;
        vector<int> a = t, b = t;
        auto s = Solution().dailyTemperatures(a);
        assert(s == SolutionJump().dailyTemperatures(b));
        assert(s.back() == 0);
        assert(s[n - 2] == 1);
    }
    {   // pure descending at the stated limit: worst case, the whole array sits on the stack
        int n = 100000;
        vector<int> t(n);
        for (int i = 0; i < n; ++i) t[i] = 100 - (i % 71);
        vector<int> a = t, b = t;
        assert(Solution().dailyTemperatures(a) == SolutionJump().dailyTemperatures(b));
    }
    puts("daily-temperatures: ok");
}
#endif
