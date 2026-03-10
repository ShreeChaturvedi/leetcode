// combination-sum-ii | LC 40 | Medium | https://leetcode.com/problems/combination-sum-ii/
// Approaches: 1) sort + same-depth duplicate skip O(2^n) <- primary  2) group by value, choose a count
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: backtracking with the same-depth duplicate skip. Time O(2^n * n), Space O(n).
// PRIMARY.
// Two changes from combination-sum (LC 39), and only one of them is obvious:
//   1. recurse with i + 1, not i, because each candidate may be used once.
//   2. `if (i > start && c[i] == c[i-1]) continue;` because the INPUT has duplicates, so two equal
//      candidates at different indices would otherwise generate the identical combination twice.
// The guard is `i > start`, not `i > 0`. That is the whole problem. At a given depth the loop picks
// which value goes in this slot; picking value v twice in that role is what duplicates the output,
// so the second and later copies of v are skipped. But i == start is the FIRST copy at this depth,
// and it must be allowed even when c[start] == c[start-1], because c[start-1] is the copy the
// parent already put in the path. That is how [1,1,6] survives while a second [1,7] does not.
// `i > 0` instead of `i > start` compiles, passes nothing with repeats inside one combination, and
// silently loses [1,1,6] from sample 1.
// Sorting is mandatory here, not an optimisation: the skip compares neighbours, so equal values must
// be adjacent. It also lets `break` cut the row once c[i] > rem, since all candidates are positive
// (1 <= candidates[i] <= 50).
// n <= 100 and target <= 30, so the recursion depth is at most 30 and the tree is heavily pruned.
class Solution {
public:
    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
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
            if (c[i] > rem) break;                          // sorted, so the rest of the row is worse
            if (i > start && c[i] == c[i - 1]) continue;    // same value already tried in THIS slot
            path.push_back(c[i]);
            dfs(c, i + 1, rem - c[i], path, out);           // i + 1: each element is used once
            path.pop_back();
        }
    }
};

// ===== Approach 2: collapse to (value, multiplicity) and choose how many copies to take.
// Time O(prod(cnt_v + 1)), Space O(distinct). Kept because it removes the duplicate problem instead
// of patching it: distinct values cannot collide, so no skip rule is needed at all. Useful when the
// input is 100 candidates drawn from 50 values, where the multiplicities are large.
class SolutionCounts {
public:
    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
        map<int, int> cnt;
        for (int x : candidates) ++cnt[x];
        vector<pair<int, int>> items(cnt.begin(), cnt.end());   // sorted by value
        vector<vector<int>> out;
        vector<int> path;
        dfs(items, 0, target, path, out);
        return out;
    }

private:
    void dfs(const vector<pair<int, int>>& it, int i, int rem, vector<int>& path,
             vector<vector<int>>& out) {
        if (rem == 0) { out.push_back(path); return; }
        if (i == (int)it.size() || it[i].first > rem) return;
        auto [v, avail] = it[i];
        int maxTake = min(avail, rem / v);
        for (int take = 0; take <= maxTake; ++take) {           // take == 0 is "skip this value"
            dfs(it, i + 1, rem - take * v, path, out);
            path.push_back(v);                                  // grow the path for the next take
        }
        path.resize(path.size() - (maxTake + 1));               // undo all maxTake + 1 pushes
    }
};

#ifndef LEETCODE_SUBMIT
// Reference: enumerate every subset for small n and dedupe. Encodes the definition, not the trick.
static vector<vector<int>> bySubsets(vector<int> c, int target) {
    int n = c.size();
    sort(c.begin(), c.end());
    set<vector<int>> uniq;
    for (int mask = 0; mask < (1 << n); ++mask) {
        vector<int> pick;
        int s = 0;
        for (int i = 0; i < n; ++i) if (mask >> i & 1) { pick.push_back(c[i]); s += c[i]; }
        if (s == target && !pick.empty()) uniq.insert(pick);    // c is sorted, so pick is sorted
    }
    return {uniq.begin(), uniq.end()};
}
static vector<vector<int>> norm(vector<vector<int>> v) {
    for (auto& r : v) sort(r.begin(), r.end());
    sort(v.begin(), v.end());
    return v;
}
static void check(vector<int> cand, int target, vector<vector<int>> want) {
    vector<int> a = cand, b = cand;                            // both solutions read/sort in place
    assert(norm(Solution().combinationSum2(a, target)) == norm(want));
    assert(norm(SolutionCounts().combinationSum2(b, target)) == norm(want));
}
int main() {
    check({10, 1, 2, 7, 6, 1, 5}, 8,                           // sample 1. [1,1,6] uses both 1s, and
          {{1, 1, 6}, {1, 2, 5}, {1, 7}, {2, 6}});             // [1,7] must appear once, not twice.
    check({2, 5, 2, 1, 2}, 5, {{1, 2, 2}, {5}});               // sample 2: three 2s, take exactly two
    check({1}, 1, {{1}});                                      // n == 1, exact hit
    check({2}, 1, {});                                         // no combination at all
    check({1, 1, 1, 1}, 2, {{1, 1}});                          // all identical: one combination, not
                                                               // C(4,2) = 6 copies of it
    check({5, 5, 5}, 5, {{5}});                                // duplicates at the top level
    check({3, 1, 3, 5, 1, 1}, 8,                               // unsorted input, two duplicate runs.
          {{1, 1, 1, 5}, {1, 1, 3, 3}, {3, 5}});               // uses all three 1s in one combination
    check({50, 50}, 30, {});                                   // every candidate exceeds the target
    check({1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, 30,                 // all distinct: no skip should fire
          bySubsets({1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, 30));
    for (int t = 0; t < 300; ++t) {                            // randomised cross-check vs subsets
        mt19937 rng(9000 + t);
        int n = (int)(rng() % 12) + 1;
        vector<int> a(n);
        for (int& x : a) x = (int)(rng() % 8) + 1;             // small range forces heavy duplication
        int target = (int)(rng() % 20) + 1;
        vector<int> b = a, c = a;
        assert(norm(Solution().combinationSum2(b, target)) == norm(bySubsets(a, target)));
        assert(norm(SolutionCounts().combinationSum2(c, target)) == norm(bySubsets(a, target)));
    }
    {                                                          // stated limits: 100 candidates, and
        vector<int> a(100, 1);                                 // 100 copies of 1 with target 30 has
        auto got = Solution().combinationSum2(a, 30);          // exactly one answer, thirty 1s. A
        assert(got.size() == 1 && got[0].size() == 30);        // missing skip explodes to C(100,30).
    }
    {                                                          // 100 candidates over 50 values
        vector<int> a;
        for (int v = 1; v <= 50; ++v) { a.push_back(v); a.push_back(v); }
        vector<int> b = a;
        auto x = Solution().combinationSum2(a, 30);
        auto y = SolutionCounts().combinationSum2(b, 30);
        assert(!x.empty() && norm(x) == norm(y));
    }
    puts("combination-sum-ii: ok");
}
#endif
