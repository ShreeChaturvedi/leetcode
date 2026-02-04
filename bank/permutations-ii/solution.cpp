// permutations-ii | LC 47 | Medium | https://leetcode.com/problems/permutations-ii/
// Approaches: 1) all n! permutations into a set  2) sort + used[] with the adjacent-duplicate skip
//             3) pick by distinct value from a frequency table  <- 2 is primary
//
// The whole difference from LC 46 is that equal values are interchangeable, so the n! search tree
// visits the same permutation once per arrangement of the equal copies. Dedup has to happen while
// building, not afterwards: [10,10,10,10,10,10,10,10] has 8! = 40320 leaves and one answer.
//
// The primary rule, after sorting so equal values are adjacent:
//
//     if (i > 0 && nums[i] == nums[i-1] && !used[i-1]) continue;
//
// Read it as: among a run of equal values, only ever consume them left to right. If nums[i-1] is
// still free, then picking nums[i] now would produce a branch identical to the one that picks
// nums[i-1] now, so cut it. Two things people get wrong:
//   - dropping the sort. The rule only sees adjacent equals, so on unsorted input the duplicates
//     never sit next to each other and nothing is pruned.
//   - writing used[i-1] instead of !used[i-1]. That still returns the right set, because it just
//     fixes the opposite consumption order, but it prunes far later: the dead branches are only
//     cut at the leaf, not at the top of the run.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: sort + backtracking with the adjacent-duplicate skip.
// Time O(n * (number of distinct permutations)), Space O(n). PRIMARY.
class Solution {
    vector<vector<int>> out;
    vector<int> cur;
    vector<char> used;

    void rec(vector<int>& nums) {
        if (cur.size() == nums.size()) {
            out.push_back(cur);
            return;
        }
        for (size_t i = 0; i < nums.size(); ++i) {
            if (used[i]) continue;
            if (i > 0 && nums[i] == nums[i - 1] && !used[i - 1]) continue;
            used[i] = 1;
            cur.push_back(nums[i]);
            rec(nums);
            cur.pop_back();
            used[i] = 0;
        }
    }

public:
    vector<vector<int>> permuteUnique(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        used.assign(nums.size(), 0);
        rec(nums);
        return out;
    }
};

// ===== Approach 3: recurse over distinct values with a frequency table.
// Each level tries each distinct value once, so duplicates are impossible by construction and no
// sort or used[] bookkeeping is needed. Same complexity, and it is the version that generalises
// when the "sort so equals are adjacent" trick is unavailable.
class SolutionCount {
    vector<vector<int>> out;
    vector<int> cur;
    vector<pair<int, int>> freq;  // value -> remaining count
    int n = 0;

    void rec() {
        if ((int)cur.size() == n) {
            out.push_back(cur);
            return;
        }
        for (auto& [v, c] : freq) {
            if (c == 0) continue;
            --c;
            cur.push_back(v);
            rec();
            cur.pop_back();
            ++c;
        }
    }

public:
    vector<vector<int>> permuteUnique(vector<int>& nums) {
        n = nums.size();
        map<int, int> m;
        for (int x : nums) ++m[x];
        freq.assign(m.begin(), m.end());
        rec();
        return out;
    }
};

// ===== Approach 1: generate all n! orderings and drop repeats with a set. Time O(n! * n log n).
// Correct and only 40320 leaves at n = 8, so it would even pass; kept because it is the version
// the pruning rule is derived from, and because it is the ground truth in the tests below.
class SolutionSet {
public:
    vector<vector<int>> permuteUnique(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        set<vector<int>> seen;
        do {
            seen.insert(nums);
        } while (next_permutation(nums.begin(), nums.end()));
        return vector<vector<int>>(seen.begin(), seen.end());
    }
};

#ifndef LEETCODE_SUBMIT
namespace {
vector<vector<int>> norm(vector<vector<int>> v) {
    sort(v.begin(), v.end());
    return v;
}
}  // namespace

int main() {
    {  // sample 1
        vector<int> a{1, 1, 2};
        assert(norm(Solution().permuteUnique(a)) ==
               (vector<vector<int>>{{1, 1, 2}, {1, 2, 1}, {2, 1, 1}}));
    }
    {  // sample 2: no duplicates, so it degenerates to LC 46 and must still give all 6
        vector<int> a{1, 2, 3};
        auto got = norm(Solution().permuteUnique(a));
        assert(got.size() == 6);
        assert(got == (vector<vector<int>>{
                          {1, 2, 3}, {1, 3, 2}, {2, 1, 3}, {2, 3, 1}, {3, 1, 2}, {3, 2, 1}}));
    }
    {  // n == 1, and the all-identical input: 8! leaves collapsing to one answer
        vector<int> a{5};
        assert(norm(Solution().permuteUnique(a)) == (vector<vector<int>>{{5}}));
        vector<int> b(8, 10);
        auto got = Solution().permuteUnique(b);
        assert(got.size() == 1 && got[0] == vector<int>(8, 10));
    }
    {  // negatives and a zero, since nums[i] can be -10..10
        vector<int> a{-1, 0, -1};
        assert(norm(Solution().permuteUnique(a)) ==
               (vector<vector<int>>{{-1, -1, 0}, {-1, 0, -1}, {0, -1, -1}}));
    }
    {  // the count is exactly the multinomial n! / prod(count!), and every row is distinct
        vector<int> a{1, 1, 2, 2, 2};  // 5! / (2! 3!) = 10
        auto got = Solution().permuteUnique(a);
        assert(got.size() == 10);
        assert(norm(got).size() == 10);
        auto g = norm(got);
        assert(unique(g.begin(), g.end()) == g.end());
        vector<int> b{1, 1, 2, 2, 3, 3};  // 6! / (2!2!2!) = 90
        assert(Solution().permuteUnique(b).size() == 90);
    }
    {  // n at the stated limit, all distinct: 8! = 40320
        vector<int> a{-4, -3, -2, -1, 1, 2, 3, 4};
        assert(Solution().permuteUnique(a).size() == 40320);
    }
    {  // all three approaches agree, including on unsorted input with duplicates spread apart,
        // which is the input that would break the skip rule if the sort were dropped
        mt19937 rng(47);
        for (int t = 0; t < 120; ++t) {
            int n = 1 + rng() % 6;
            vector<int> a(n);
            for (int& x : a) x = (int)(rng() % 3) - 1;  // heavy duplication
            vector<int> b = a, c = a;
            auto want = norm(SolutionSet().permuteUnique(a));
            assert(norm(Solution().permuteUnique(b)) == want);
            assert(norm(SolutionCount().permuteUnique(c)) == want);
        }
        vector<int> spread{2, 1, 2, 1, 2};
        vector<int> copy = spread;
        assert(norm(Solution().permuteUnique(spread)) == norm(SolutionSet().permuteUnique(copy)));
    }
    puts("permutations-ii: ok");
}
#endif
