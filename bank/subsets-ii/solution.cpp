// subsets-ii | LC 90 | Medium | https://leetcode.com/problems/subsets-ii/
// Approaches: 1) sort + backtracking that skips a repeated value at the same depth O(2^n * n)  <- primary
//             2) counts per distinct value: choose how many copies to take, no dedup logic at all
// C++ only: nothing here needs a second language.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sort, then backtrack skipping same-depth repeats. Time O(2^n * n), Space O(n). PRIMARY.
// LC 78 (`subsets`) is the same recursion without the one `continue` below. Duplicates in nums make
// two different index sets produce the same multiset, and the output must not contain a duplicate
// subset. Post-filtering with a set of sorted vectors works but does exponential wasted work and
// hashes every candidate.
//
// Sorting first puts equal values adjacent. Then, at a given recursion depth, the loop over "which
// element to place next" must consider each DISTINCT value at most once: choosing nums[i] versus
// nums[i+1] when they are equal builds the identical subset from here on. The guard is
//
//     if (i > start && nums[i] == nums[i - 1]) continue;
//
// and `i > start` is the load-bearing half. Without it the second copy of a value could never be
// appended at all, so {2, 2} would never be produced. With it, a repeat is skipped only when it is a
// sibling choice at this depth, never when it is the deeper continuation of the copy just taken.
//
// Every node of the recursion emits its current path, so the count is the number of distinct
// sub-multisets: prod over distinct values of (count + 1). n <= 10, so at most 2^10 = 1024 subsets.
class Solution {
public:
    vector<vector<int>> subsetsWithDup(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        vector<vector<int>> out;
        vector<int> path;
        dfs(nums, 0, path, out);
        return out;
    }
private:
    void dfs(const vector<int>& nums, int start, vector<int>& path, vector<vector<int>>& out) {
        out.push_back(path);
        for (int i = start; i < (int)nums.size(); ++i) {
            if (i > start && nums[i] == nums[i - 1]) continue;   // sibling repeat at this depth
            path.push_back(nums[i]);
            dfs(nums, i + 1, path, out);
            path.pop_back();
        }
    }
};

// ===== Approach 2: iterate over distinct values and their multiplicities. Time O(2^n * n), Space O(n).
// Reframes the problem so duplicates stop being a special case: a sub-multiset of a multiset is
// exactly a choice, per distinct value, of how many copies to take, from 0 up to its count. There is
// no dedup rule to remember and no sort-order dependency, which makes it the version that is hard to
// get subtly wrong.
class SolutionCounts {
public:
    vector<vector<int>> subsetsWithDup(vector<int>& nums) {
        map<int, int> freq;
        for (int v : nums) ++freq[v];
        vector<pair<int, int>> items(freq.begin(), freq.end());
        vector<vector<int>> out;
        vector<int> path;
        build(items, 0, path, out);
        return out;
    }
private:
    void build(const vector<pair<int, int>>& items, size_t k, vector<int>& path,
               vector<vector<int>>& out) {
        if (k == items.size()) { out.push_back(path); return; }
        auto [val, cnt] = items[k];
        for (int take = 0; take <= cnt; ++take) {
            build(items, k + 1, path, out);
            path.push_back(val);
        }
        path.resize(path.size() - (cnt + 1));   // undo the cnt + 1 pushes
    }
};

#ifndef LEETCODE_SUBMIT
// Output order is unspecified, so normalize: sort each subset, then sort the list of subsets.
static vector<vector<int>> norm(vector<vector<int>> v) {
    for (auto& s : v) sort(s.begin(), s.end());
    sort(v.begin(), v.end());
    return v;
}

int main() {
    {   // sample 1
        vector<int> a{1, 2, 2};
        vector<vector<int>> want{{}, {1}, {1, 2}, {1, 2, 2}, {2}, {2, 2}};
        assert(norm(Solution().subsetsWithDup(a)) == norm(want));
        vector<int> b{1, 2, 2};
        assert(norm(SolutionCounts().subsetsWithDup(b)) == norm(want));
    }
    {   // sample 2
        vector<int> a{0};
        vector<vector<int>> want{{}, {0}};
        assert(norm(Solution().subsetsWithDup(a)) == norm(want));
    }
    {   // all distinct: degenerates to LC 78, exactly 2^n subsets
        vector<int> a{1, 2, 3};
        assert(Solution().subsetsWithDup(a).size() == 8);
    }
    {   // all identical: n + 1 subsets, sizes 0..n. The case the `i > start` guard protects.
        vector<int> a{5, 5, 5, 5};
        auto got = norm(Solution().subsetsWithDup(a));
        vector<vector<int>> want{{}, {5}, {5, 5}, {5, 5, 5}, {5, 5, 5, 5}};
        assert(got == norm(want));
    }
    {   // negatives and the value-range boundaries, -10 .. 10, given unsorted
        vector<int> a{10, -10, -10};
        vector<vector<int>> want{{}, {-10}, {-10, -10}, {-10, 10}, {-10, -10, 10}, {10}};
        assert(norm(Solution().subsetsWithDup(a)) == norm(want));
    }
    {   // no duplicates in the OUTPUT, ever: the property the problem actually asks for
        vector<int> a{4, 4, 4, 1, 4};
        auto got = norm(Solution().subsetsWithDup(a));
        assert(adjacent_find(got.begin(), got.end()) == got.end());
        assert(got.size() == 10u);   // (4+1) copies of 4 * (1+1) copies of 1
    }
    {   // randomized: the two approaches must agree, and the count must match the product formula
        mt19937 rng(90);
        for (int t = 0; t < 300; ++t) {
            int n = 1 + rng() % 8;
            vector<int> a(n);
            for (int& v : a) v = (int)(rng() % 4) - 1;
            vector<int> b = a;
            auto x = norm(Solution().subsetsWithDup(a));
            auto y = norm(SolutionCounts().subsetsWithDup(b));
            assert(x == y);
            map<int, int> f;
            for (int v : b) ++f[v];
            size_t expect = 1;
            for (auto& [_, c] : f) expect *= (c + 1);
            assert(x.size() == expect);
            assert(adjacent_find(x.begin(), x.end()) == x.end());
        }
    }
    {   // n at the stated limit with all values distinct: 2^10 subsets
        vector<int> a{-10, -8, -6, -4, -2, 0, 2, 4, 6, 8};
        assert(Solution().subsetsWithDup(a).size() == 1024u);
    }
    puts("subsets-ii: ok");
}
#endif
