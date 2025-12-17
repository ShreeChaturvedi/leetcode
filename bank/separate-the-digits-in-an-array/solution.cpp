// separate-the-digits-in-an-array | LC 2553 | Easy | https://leetcode.com/problems/separate-the-digits-in-an-array/
// Approaches: 1) %10 into the output then reverse that run in place  <- primary  2) decimal string
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: pull digits low-to-high, reverse the run just appended. Time O(n*d), Space O(1) beyond output. PRIMARY.
// Reversing only the tail avoids a per-number temporary. nums[i] >= 1, so the while always runs at least once.
class Solution {
public:
    vector<int> separateDigits(vector<int>& nums) {
        vector<int> out;
        for (int v : nums) {
            size_t start = out.size();
            while (v > 0) { out.push_back(v % 10); v /= 10; }
            reverse(out.begin() + start, out.end());
        }
        return out;
    }
};

// ===== Approach 2: to_string. Time O(n*d), Space O(d) per number. Same algorithm, one allocation per element.
class SolutionString {
public:
    vector<int> separateDigits(vector<int>& nums) {
        vector<int> out;
        for (int v : nums)
            for (char c : to_string(v)) out.push_back(c - '0');
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, vector<int> want) {
    assert(Solution().separateDigits(nums) == want);
    assert(SolutionString().separateDigits(nums) == want);
}

int main() {
    check({13, 25, 83, 77}, {1, 3, 2, 5, 8, 3, 7, 7});   // sample 1
    check({7, 1, 3, 9}, {7, 1, 3, 9});                   // sample 2: every element is one digit
    check({10921}, {1, 0, 9, 2, 1});                     // the worked example in the statement
    check({1}, {1});                                     // single element, single digit
    check({5, 5, 5}, {5, 5, 5});                         // all the same
    // interior and trailing zeros: the %10 loop must keep going past a zero digit and must not
    // drop the trailing ones, which is why the guard is v > 0 and not "v has a nonzero digit left"
    check({100000}, {1, 0, 0, 0, 0, 0});                 // nums[i] at the stated maximum
    check({1000, 907, 10}, {1, 0, 0, 0, 9, 0, 7, 1, 0});
    {   // stress at the stated limits: 1000 numbers of 6 digits each
        vector<int> nums(1000, 100000);
        vector<int> got = Solution().separateDigits(nums);
        assert(got.size() == 6000);
        assert(got == SolutionString().separateDigits(nums));
    }
    {   // random cross-check of the digit arithmetic against the to_string version
        mt19937 rng(2553);
        for (int trial = 0; trial < 500; ++trial) {
            vector<int> nums(1 + rng() % 20);
            for (int& v : nums) v = 1 + (int)(rng() % 100000);
            assert(Solution().separateDigits(nums) == SolutionString().separateDigits(nums));
        }
    }
    puts("separate-the-digits-in-an-array: ok");
}
#endif
