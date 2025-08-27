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
