// rotate-array | LC 189 | Medium | https://leetcode.com/problems/rotate-array/
// Approaches: 1) three reversals, in place O(1) space  <- primary  2) copy into a new array
//             3) cyclic replacement, gcd(n, k) cycles
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: reverse all, then reverse each part. Time O(n), Space O(1). PRIMARY.
// Rotating right by k means the last k elements move to the front, order preserved. Reversing the
// whole array puts them in front but backwards; reversing the two segments separately fixes the order.
// k can exceed n, so reduce it first (k %= n); k == 0 must be a no-op, not a full reverse.
class Solution {
public:
    void rotate(vector<int>& nums, int k) {
        int n = nums.size();
        k %= n;
        reverse(nums.begin(), nums.end());
        reverse(nums.begin(), nums.begin() + k);
        reverse(nums.begin() + k, nums.end());
    }
};

// ===== Approach 2: write into a scratch array. Time O(n), Space O(n). The obvious first answer.
// The follow-up asks for O(1) space, which is the whole point of the problem.
class SolutionExtra {
public:
    void rotate(vector<int>& nums, int k) {
        int n = nums.size();
        vector<int> out(n);
        for (int i = 0; i < n; ++i) out[(i + k) % n] = nums[i];
        nums = out;
    }
};

// ===== Approach 3: cyclic replacement. Time O(n), Space O(1).
// Follow i -> (i + k) % n, carrying the displaced value, until you return to the start. The permutation
// splits into gcd(n, k) disjoint cycles, so you have to restart from each of the first gcd(n, k)
// indices; counting moved elements instead of computing the gcd works too. Same bound as the
// reversals but far easier to get wrong, which is why the reversal trick is the one to remember.
class SolutionCyclic {
public:
    void rotate(vector<int>& nums, int k) {
        int n = nums.size();
        k %= n;
        if (k == 0) return;
        for (int start = 0, moved = 0; moved < n; ++start) {
            int cur = start, val = nums[start];
            do {
                int nxt = (cur + k) % n;
                swap(val, nums[nxt]);                 // drop the carried value, pick up the evicted one
                cur = nxt;
                ++moved;
            } while (cur != start);
        }
    }
};

#ifndef LEETCODE_SUBMIT
static vector<int> rot(vector<int> a, int k) {
    vector<int> b = a, c = a;
    Solution().rotate(a, k);
    SolutionExtra().rotate(b, k);
    SolutionCyclic().rotate(c, k);
    assert(a == b && a == c);
    return a;
}

int main() {
    assert((rot({1,2,3,4,5,6,7}, 3) == vector<int>{5,6,7,1,2,3,4}));   // sample 1
    assert((rot({-1,-100,3,99}, 2) == vector<int>{3,99,-1,-100}));     // sample 2
    assert((rot({1,2,3}, 0) == vector<int>{1,2,3}));                   // k = 0, no-op
    assert((rot({1,2,3}, 3) == vector<int>{1,2,3}));                   // k == n, full turn
    assert((rot({1,2,3}, 7) == vector<int>{3,1,2}));                   // k > n, needs the modulo
    assert((rot({1}, 100) == vector<int>{1}));                         // single element
    assert((rot({1,2}, 1) == vector<int>{2,1}));
    {   // n at the stated limit: index i must land at (i + k) % n
        int n = 100000, k = 37891;
        vector<int> a(n);
        iota(a.begin(), a.end(), 0);
        vector<int> got = rot(a, k);
        for (int i = 0; i < n; ++i) assert(got[(i + k) % n] == i);
    }
    puts("rotate-array: ok");
}
#endif
