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

#ifndef LEETCODE_SUBMIT
static vector<vector<int>> norm(vector<vector<int>> v) {
    for (auto& r : v) sort(r.begin(), r.end());
    sort(v.begin(), v.end());
    return v;
}
static void check(vector<int> cand, int target, vector<vector<int>> want) {
    vector<int> a = cand, b = cand;                       // both solutions sort in place
    assert(norm(Solution().combinationSum(a, target)) == norm(want));
    assert(norm(SolutionPickSkip().combinationSum(b, target)) == norm(want));
}
int main() {
    check({2, 3, 6, 7}, 7, {{2, 2, 3}, {7}});             // sample 1
    check({2, 3, 5}, 8, {{2, 2, 2, 2}, {2, 3, 3}, {3, 5}});  // sample 2
    check({2}, 1, {});                                    // sample 3: no combination
    check({3}, 3, {{3}});                                 // single candidate, exact hit
    check({8, 7, 4, 3}, 11, {{3, 4, 4}, {3, 8}, {4, 7}}); // unsorted input, must still work
    check({40}, 40, {{40}});                              // candidate == target at the stated max
    {                                                     // deepest legal recursion: 2 repeated 20 times
        vector<int> a{2};
        auto got = Solution().combinationSum(a, 40);
        assert(got.size() == 1 && got[0].size() == 20);
    }
    {                                                     // stress: worst shape at the stated limits,
        vector<int> a(30);                                // 30 candidates 2..31, target 40
        iota(a.begin(), a.end(), 2);
        auto x = Solution().combinationSum(a, 40);
        vector<int> b = a;
        auto y = SolutionPickSkip().combinationSum(b, 40);
        assert(!x.empty() && norm(x) == norm(y));
    }
    puts("combination-sum: ok");
}
#endif
