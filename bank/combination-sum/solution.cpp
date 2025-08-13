// combination-sum | LC 39 | Medium | https://leetcode.com/problems/combination-sum/
// Approaches: 1) index-advancing backtracking O(n^(t/m)) <- primary  2) pick/skip binary recursion
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: backtracking, loop from a start index. PRIMARY.
// Candidates are distinct and reusable, so the combination (not permutation) constraint is enforced
// by never looking left of `start`. Recursing with `i` (not `i + 1`) is what allows reuse.
// Sorting lets `break` kill the rest of the row once candidates[i] exceeds the remainder.
// Time O(n^(target/min)) worst case, Space O(target/min) for the recursion + path.
class Solution {
public:
    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        sort(candidates.begin(), candidates.end());
        vector<vector<int>> out;
        vector<int> path;
        dfs(candidates, 0, target, path, out);
        return out;
    }

private:
    void dfs(const vector<int>& c, int start, int rem, vector<int>& path, vector<vector<int>>& out) {
        if (rem == 0) { out.push_back(path); return; }
        for (int i = start; i < (int)c.size(); ++i) {
            if (c[i] > rem) break;                  // sorted: everything after is too big too
            path.push_back(c[i]);
            dfs(c, i, rem - c[i], path, out);       // i, not i + 1: the same candidate may repeat
            path.pop_back();
        }
    }
};

// ===== Approach 2: pick / skip binary recursion. Same complexity, different shape.
// At index i either take c[i] (staying at i) or drop c[i] forever (move to i + 1). Useful when the
// "for loop over the suffix" formulation does not click; it makes the two-way choice explicit.
class SolutionPickSkip {
public:
    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        sort(candidates.begin(), candidates.end());
        vector<vector<int>> out;
        vector<int> path;
        dfs(candidates, 0, target, path, out);
        return out;
    }

private:
    void dfs(const vector<int>& c, int i, int rem, vector<int>& path, vector<vector<int>>& out) {
        if (rem == 0) { out.push_back(path); return; }
        if (i == (int)c.size() || c[i] > rem) return;   // sorted, so c[i] > rem prunes the tail
        path.push_back(c[i]);
        dfs(c, i, rem - c[i], path, out);               // pick, reuse allowed
        path.pop_back();
        dfs(c, i + 1, rem, path, out);                  // skip forever
    }
};
