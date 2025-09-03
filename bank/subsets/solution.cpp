// subsets | LC 78 | Medium | https://leetcode.com/problems/subsets/
// Approaches: 1) backtracking, take/skip per element O(n * 2^n) <- primary
//             2) bitmask enumeration  3) iterative cascading
// Elements are distinct (stated), so no duplicate-skipping is needed. That is the only difference
// from LC 90 (Subsets II), where you sort and skip equal siblings.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: backtracking. Time O(n * 2^n), Space O(n) of recursion. PRIMARY.
// Push the current prefix at EVERY node, not just at the leaves: each node of the decision tree is
// itself a valid subset. The loop-with-undo shape generalizes to permutations, combinations, and
// Subsets II, which is why it is primary over the shorter bitmask version.
class Solution {
public:
    vector<vector<int>> subsets(vector<int>& nums) {
        vector<vector<int>> out;
        vector<int> cur;
        function<void(int)> go = [&](int i) {
            out.push_back(cur);                          // the prefix itself is an answer
            for (int j = i; j < (int)nums.size(); ++j) {
                cur.push_back(nums[j]);
                go(j + 1);                               // j + 1: never reuse an index, so no duplicates
                cur.pop_back();
            }
        };
        go(0);
        return out;
    }
};

// ===== Approach 2: bitmask. Time O(n * 2^n), Space O(1) beyond the output.
// There are exactly 2^n subsets and exactly 2^n n-bit masks; bit i of the mask says "include
// nums[i]". n <= 10 so the mask fits in an int with room to spare. No recursion at all.
class SolutionBitmask {
public:
    vector<vector<int>> subsets(vector<int>& nums) {
        int n = nums.size();
        vector<vector<int>> out;
        out.reserve(1 << n);
        for (int mask = 0; mask < (1 << n); ++mask) {
            vector<int> sub;
            for (int i = 0; i < n; ++i)
                if (mask >> i & 1) sub.push_back(nums[i]);
            out.push_back(move(sub));
        }
        return out;
    }
};

// ===== Approach 3: cascading. Time O(n * 2^n), Space O(1) beyond the output.
// Start with {{}} and for each new element append a copy of every subset built so far with that
// element added. The result set doubles per element, which is the 2^n made physical.
class SolutionCascade {
public:
    vector<vector<int>> subsets(vector<int>& nums) {
        vector<vector<int>> out{{}};
        for (int v : nums) {
            int sz = out.size();                         // captured first: do not iterate what you grow
            for (int i = 0; i < sz; ++i) {
                auto s = out[i];                         // copy before push_back, which may reallocate
                s.push_back(v);
                out.push_back(move(s));
            }
        }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static vector<vector<int>> norm(vector<vector<int>> v) {
    for (auto& s : v) sort(s.begin(), s.end());          // subset order and element order are both free
    sort(v.begin(), v.end());
    return v;
}
static void check(vector<int> nums, vector<vector<int>> want) {
    want = norm(want);
    for (auto got : {Solution().subsets(nums), SolutionBitmask().subsets(nums),
                     SolutionCascade().subsets(nums)})
        assert(norm(got) == want);
}
int main() {
    check({1, 2, 3}, {{}, {1}, {2}, {1, 2}, {3}, {1, 3}, {2, 3}, {1, 2, 3}});   // sample 1
    check({0}, {{}, {0}});                                                       // sample 2
    check({-10, 10}, {{}, {-10}, {10}, {-10, 10}});      // boundary values from the constraints
    check({5, 1}, {{}, {5}, {1}, {5, 1}});               // unsorted input, order is not required
    {                                                    // n at the stated limit: 2^10 distinct subsets
        vector<int> a(10);
        iota(a.begin(), a.end(), 1);
        for (auto got : {Solution().subsets(a), SolutionBitmask().subsets(a),
                         SolutionCascade().subsets(a)}) {
            assert(got.size() == 1024);
            set<vector<int>> uniq;
            for (auto s : got) { sort(s.begin(), s.end()); uniq.insert(s); }
            assert(uniq.size() == 1024);                 // no subset repeats
            assert(uniq.count({}) && uniq.count(a));     // empty set and full set both present
        }
    }
    puts("subsets: ok");
}
#endif
