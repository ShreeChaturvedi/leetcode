// rearrange-array-elements-by-sign | LC 2149 | Medium | https://leetcode.com/problems/rearrange-array-elements-by-sign/
// Approaches: 1) split into two lists, then zip them  2) two write cursors, one pass  <- primary
// C++ only: the index arithmetic is the whole problem and it is language independent.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: two write cursors into the output. Time O(n), Space O(n) for the answer. PRIMARY.
// The guarantee that positives and negatives are equal in number is what makes this work: the k-th
// positive always lands at index 2k and the k-th negative at 2k+1, so a single read pass can place
// every element immediately. Relative order is preserved for free because each cursor only moves
// forward. No counting pass, no second array.
class Solution {
public:
    vector<int> rearrangeArray(vector<int>& nums) {
        vector<int> out(nums.size());
        int p = 0, n = 1;                              // next positive slot, next negative slot
        for (int x : nums) {
            if (x > 0) { out[p] = x; p += 2; }
            else       { out[n] = x; n += 2; }
        }
        return out;
    }
};

// ===== Approach 1: partition, then interleave. Time O(n), Space O(n).
// The first thing anyone writes: collect the two subsequences, then walk them together. Same
// complexity, but it touches the data twice and allocates two extra vectors. Kept because it makes
// the invariant obvious: the answer is exactly positives and negatives zipped, nothing is reordered.
class SolutionSplit {
public:
    vector<int> rearrangeArray(vector<int>& nums) {
        vector<int> pos, neg;
        pos.reserve(nums.size() / 2);
        neg.reserve(nums.size() / 2);
        for (int x : nums) (x > 0 ? pos : neg).push_back(x);
        vector<int> out;
        out.reserve(nums.size());
        for (size_t i = 0; i < pos.size(); ++i) {
            out.push_back(pos[i]);
            out.push_back(neg[i]);
        }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, vector<int> want) {
    assert(Solution().rearrangeArray(nums) == want);
    assert(SolutionSplit().rearrangeArray(nums) == want);
}
int main() {
    check({3, 1, -2, -5, 2, -4}, {3, -2, 1, -5, 2, -4});   // sample 1
    check({-1, 1}, {1, -1});                               // sample 2: n at the lower bound of 2
    check({1, -1}, {1, -1});                               // already alternating
    check({-1, -2, -3, 1, 2, 3}, {1, -1, 2, -2, 3, -3});   // all negatives first: order still held
    check({5, 5, -5, -5}, {5, -5, 5, -5});                 // duplicates, stability is unobservable
    check({100000, -100000}, {100000, -100000});           // value bounds
    {                                                      // n at the stated limit of 2e5
        int k = 100000;
        vector<int> nums, want;
        nums.reserve(2 * k);
        want.reserve(2 * k);
        for (int i = 1; i <= k; ++i) nums.push_back(i);     // all positives, then all negatives
        for (int i = 1; i <= k; ++i) nums.push_back(-i);
        for (int i = 1; i <= k; ++i) { want.push_back(i); want.push_back(-i); }
        check(nums, want);
    }
    puts("rearrange-array-elements-by-sign: ok");
}
#endif
