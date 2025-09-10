// permutations | LC 46 | Medium | https://leetcode.com/problems/permutations/
// Approaches: 1) backtracking with a used[] mask O(n!*n)  2) in-place swap backtracking O(n!*n) <- primary
//             3) iterate std::next_permutation over the sorted array
// Constraints: 1 <= n <= 6, all values distinct, so n! <= 720. Order of the output does not matter.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: swap the pivot with each remaining element. Time O(n! * n), Space O(n) recursion. PRIMARY.
// nums[0..i) is the prefix already fixed, nums[i..n) is the unused multiset. Swapping element j into
// slot i needs no extra used[] array and no separate path vector: the array IS the path.
class Solution {
public:
    vector<vector<int>> permute(vector<int>& nums) {
        vector<vector<int>> out;
        backtrack(nums, 0, out);
        return out;
    }
private:
    void backtrack(vector<int>& nums, int i, vector<vector<int>>& out) {
        if (i == (int)nums.size()) { out.push_back(nums); return; }
        for (int j = i; j < (int)nums.size(); ++j) {
            swap(nums[i], nums[j]);
            backtrack(nums, i + 1, out);
            swap(nums[i], nums[j]);                       // undo, or the tail order silently rots
        }
    }
};

// ===== Approach 1: explicit path + used[] flags. Time O(n! * n), Space O(n). The readable derivation.
// This is the shape that generalizes: with duplicates (LC 47) you sort and skip
// `i > 0 && nums[i] == nums[i-1] && !used[i-1]`, which the swap version cannot express cleanly.
class SolutionUsed {
public:
    vector<vector<int>> permute(vector<int>& nums) {
        vector<vector<int>> out;
        vector<int> path;
        vector<char> used(nums.size(), 0);
        backtrack(nums, path, used, out);
        return out;
    }
private:
    void backtrack(vector<int>& nums, vector<int>& path, vector<char>& used, vector<vector<int>>& out) {
        if (path.size() == nums.size()) { out.push_back(path); return; }
        for (int i = 0; i < (int)nums.size(); ++i) {
            if (used[i]) continue;
            used[i] = 1;
            path.push_back(nums[i]);
            backtrack(nums, path, used, out);
            path.pop_back();
            used[i] = 0;
        }
    }
};

// ===== Approach 3: sort, then walk next_permutation. Time O(n! * n), Space O(1) extra.
// Emits in lexicographic order for free. next_permutation wraps to the smallest and returns false,
// so start from the sorted array and stop on the wrap.
class SolutionNext {
public:
    vector<vector<int>> permute(vector<int>& nums) {
        vector<int> a = nums;
        sort(a.begin(), a.end());
        vector<vector<int>> out;
        do { out.push_back(a); } while (next_permutation(a.begin(), a.end()));
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static vector<vector<int>> norm(vector<vector<int>> v) {   // output order is unspecified
    sort(v.begin(), v.end());
    return v;
}
static void check(vector<int> nums, vector<vector<int>> want) {
    vector<int> a = nums, b = nums, c = nums;
    want = norm(want);
    assert(norm(Solution().permute(a)) == want);
    assert(norm(SolutionUsed().permute(b)) == want);
    assert(norm(SolutionNext().permute(c)) == want);
    assert(a == nums);                                     // the swap version must restore the input
}
int main() {
    check({1, 2, 3}, {{1,2,3},{1,3,2},{2,1,3},{2,3,1},{3,1,2},{3,2,1}});   // sample 1
    check({0, 1}, {{0,1},{1,0}});                                          // sample 2
    check({1}, {{1}});                                                     // sample 3, n = 1
    check({-1, 0, 10}, {{-1,0,10},{-1,10,0},{0,-1,10},{0,10,-1},{10,-1,0},{10,0,-1}});  // negatives
    {   // n = 6, the stated limit: 720 permutations, all distinct, every one a rearrangement of nums
        vector<int> nums{5, -3, 0, 9, 1, -7};
        vector<int> a = nums, b = nums, c = nums;
        auto p1 = norm(Solution().permute(a));
        auto p2 = norm(SolutionUsed().permute(b));
        auto p3 = norm(SolutionNext().permute(c));
        assert(p1.size() == 720 && p1 == p2 && p2 == p3);
        assert(unique(p1.begin(), p1.end()) == p1.end());  // sorted, so unique() proves no duplicates
        vector<int> sorted = nums;
        sort(sorted.begin(), sorted.end());
        for (auto p : p1) { sort(p.begin(), p.end()); assert(p == sorted); }
    }
    puts("permutations: ok");
}
#endif
