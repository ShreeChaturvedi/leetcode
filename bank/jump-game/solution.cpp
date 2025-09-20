// jump-game | LC 55 | Medium | https://leetcode.com/problems/jump-game/
// Approaches: 1) greedy furthest reach O(n)  <- primary  2) backward greedy on the leftmost good
// index  3) O(n^2) DP, kept because it is the natural first idea and shows what greedy replaces.
// nums[i] is a MAXIMUM jump, so any shorter hop is legal too. That is why reachability collapses
// to a single number instead of a set.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: track the furthest index reachable so far. Time O(n), Space O(1). PRIMARY.
// Walk left to right. If i ever exceeds reach, there is a wall of zeros you cannot clear, so stop.
// Otherwise extend reach. Reaching the last index at any point means done.
class Solution {
public:
    bool canJump(vector<int>& nums) {
        int reach = 0, n = nums.size();
        for (int i = 0; i < n; ++i) {
            if (i > reach) return false;                  // unreachable, and everything after it too
            reach = max(reach, i + nums[i]);
            if (reach >= n - 1) return true;
        }
        return true;                                      // n == 1: already at the last index
    }
};

// ===== Approach 2: backward greedy. Time O(n), Space O(1).
// Keep the leftmost index known to reach the end. Scanning right to left, i replaces it whenever
// i + nums[i] >= goal. Answer is goal == 0. Same complexity, and it is the shape that generalises
// to Jump Game II's "which index do I actually hop to".
class SolutionBackward {
public:
    bool canJump(vector<int>& nums) {
        int goal = (int)nums.size() - 1;
        for (int i = goal - 1; i >= 0; --i)
            if (i + nums[i] >= goal) goal = i;
        return goal == 0;
    }
};

// ===== Approach 3: DP. Time O(n^2), Space O(n). ok[i] = can I reach i.
// 1e4 elements makes this 1e8 in the worst case (an array of large values), which is the borderline
// TLE the greedy version exists to avoid.
class SolutionDP {
public:
    bool canJump(vector<int>& nums) {
        int n = nums.size();
        vector<char> ok(n, 0);
        ok[0] = 1;
        for (int i = 0; i < n; ++i) {
            if (!ok[i]) continue;
            for (int j = 1; j <= nums[i] && i + j < n; ++j) ok[i + j] = 1;
        }
        return ok[n - 1];
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, bool want) {
    assert(Solution().canJump(nums) == want);
    assert(SolutionBackward().canJump(nums) == want);
    assert(SolutionDP().canJump(nums) == want);
}
int main() {
    check({2, 3, 1, 1, 4}, true);                         // sample 1
    check({3, 2, 1, 0, 4}, false);                        // sample 2, the 0 at index 3 is a wall
    check({0}, true);                                     // n == 1: start IS the last index
    check({1}, true);
    check({0, 1}, false);                                 // stuck at index 0
    check({2, 0, 0}, true);                               // a 0 you jump over is harmless
    check({1, 0, 1, 0}, false);                           // first 0 blocks it
    check({1, 1, 1, 1, 1}, true);                         // exactly-enough jumps all the way
    check({5, 0, 0, 0, 0, 0}, true);                      // one jump clears every zero
    {                                                     // stress: 1e4 all-1s, walk the whole array
        vector<int> a(10000, 1);
        check(a, true);
    }
    {                                                     // stress: 1e4 all-1s with one 0 planted in
        vector<int> a(10000, 1);                          // the middle. Fails at exactly that index.
        a[5000] = 0;
        check(a, false);
    }
    {                                                     // stress for the DP's worst case: 1e4
        vector<int> a(10000, 100000);                     // elements each spraying 1e5 forward, so
        assert(Solution().canJump(a) == true);            // the O(n^2) loop does ~1e8 writes.
        assert(SolutionBackward().canJump(a) == true);    // Greedy answers in one pass.
    }
    puts("jump-game: ok");
}
#endif
