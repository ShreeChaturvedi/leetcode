// minimum-number-game | LC 2974 | Easy | https://leetcode.com/problems/minimum-number-game/
// Approaches: 1) sort + swap adjacent pairs O(n log n)  <- primary
//             2) min-heap, literal simulation of the statement O(n log n)
// C++ only: nothing about this differs between languages.
//
// The entire problem is reading the two sentences in the right order:
//   removal: Alice first, then Bob   -> Alice takes the smaller of the pair, Bob the larger
//   append:  Bob first,  then Alice  -> the LARGER goes into arr first
// So each round contributes (larger, smaller). Over the whole sorted array that is exactly "swap
// every adjacent pair", which is the hint.
//
// Reading the append order the same way round as the removal order gives back the plain sorted array.
// All three samples separate that misreading on their own ([5,4,2,3] -> [3,2,5,4], not [2,3,4,5]),
// so there is no wrong-solution class here to construct: getting the samples right IS the problem.
//
// nums.length is even and >= 2 by the constraints, so the i + 1 below is always in range and there is
// no odd-length leftover to handle. Values are 1..100 and duplicates are allowed; ties do not matter
// because a tie means the two elements are equal and swapping them is a no-op.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sort, then swap each adjacent pair in place. Time O(n log n), Space O(1) extra.
// PRIMARY. After sorting, round k removes nums[2k] (Alice) and nums[2k+1] (Bob), and arr wants Bob's
// first. So arr = nums with every (2k, 2k+1) swapped, which can be done on nums itself.
class Solution {
public:
    vector<int> numberGame(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        for (size_t i = 0; i + 1 < nums.size(); i += 2) swap(nums[i], nums[i + 1]);
        return nums;
    }
};

// ===== Approach 2: min-heap, transcribing the rules verbatim. Time O(n log n), Space O(n).
// Kept because it is the version to write when the rules are more complicated than "sort and swap",
// and because it makes the removal/append asymmetry impossible to fudge: alice and bob are named,
// popped in that order, then pushed in the other order.
class SolutionHeap {
public:
    vector<int> numberGame(vector<int>& nums) {
        priority_queue<int, vector<int>, greater<int>> pq(nums.begin(), nums.end());
        vector<int> arr;
        arr.reserve(nums.size());
        while (!pq.empty()) {
            int alice = pq.top(); pq.pop();      // Alice removes the minimum first
            int bob   = pq.top(); pq.pop();      // then Bob removes the new minimum
            arr.push_back(bob);                  // Bob appends first
            arr.push_back(alice);                // then Alice
        }
        return arr;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, const vector<int>& want) {
    vector<int> a = nums, b = nums;
    assert(Solution().numberGame(a) == want);
    assert(SolutionHeap().numberGame(b) == want);
}

int main() {
    check({5, 4, 2, 3}, {3, 2, 5, 4});                        // sample 1
    check({2, 5}, {5, 2});                                    // sample 2, n = 2 (the stated minimum)
    check({1, 2, 3, 4, 5, 6}, {2, 1, 4, 3, 6, 5});            // already sorted: the swap still happens
    check({7, 7, 7, 7}, {7, 7, 7, 7});                        // all equal: swapping ties is a no-op
    check({1, 1, 100, 100}, {1, 1, 100, 100});                // duplicates at both value bounds
    check({100, 1, 50, 50, 2, 99}, {2, 1, 50, 50, 100, 99});  // duplicates that end up split across a pair

    {   // n at the stated limit, 100 elements, reverse sorted so nothing is accidentally in place
        int n = 100;
        vector<int> nums(n), want(n);
        for (int i = 0; i < n; ++i) nums[i] = n - i;          // 100, 99, ..., 1
        for (int i = 0; i < n; i += 2) { want[i] = i + 2; want[i + 1] = i + 1; }
        check(nums, want);
    }
    puts("minimum-number-game: ok");
}
#endif
