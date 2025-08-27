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
