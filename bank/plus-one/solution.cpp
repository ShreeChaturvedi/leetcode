// plus-one | LC 66 | Easy | https://leetcode.com/problems/plus-one/
// Approaches: 1) full carry loop  2) early return on the first non-9 digit  <- primary
// C++ only: Python's arbitrary-precision int makes this int(''.join(...))+1, which teaches nothing.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: walk from the back, stop at the first digit below 9. Time O(n), Space O(1).
// Every 9 at the tail becomes 0. If the loop runs off the front the number was all 9s, and the
// answer is 1 followed by n zeros, which is the only case that changes the length.
class Solution {
public:
    vector<int> plusOne(vector<int>& digits) {
        for (int i = (int)digits.size() - 1; i >= 0; --i) {
            if (digits[i] < 9) { ++digits[i]; return digits; }
            digits[i] = 0;
        }
        digits.insert(digits.begin(), 1);
        return digits;
    }
};

// ===== Approach 1: explicit carry, the schoolbook version. Time O(n), Space O(1).
// Kept because it is the shape you reuse for add-binary and add-two-numbers; approach 2 is just
// this one with the observation that carry dies the moment a digit is not 9.
class SolutionCarry {
public:
    vector<int> plusOne(vector<int>& digits) {
        int carry = 1;
        for (int i = (int)digits.size() - 1; i >= 0 && carry; --i) {
            int s = digits[i] + carry;
            digits[i] = s % 10;
            carry = s / 10;
        }
        if (carry) digits.insert(digits.begin(), carry);
        return digits;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> digits, vector<int> want) {
    vector<int> a = digits, b = digits;
    assert(Solution().plusOne(a) == want);
    assert(SolutionCarry().plusOne(b) == want);
}
int main() {
    check({1, 2, 3}, {1, 2, 4});                      // sample 1
    check({4, 3, 2, 1}, {4, 3, 2, 2});                // sample 2
    check({9}, {1, 0});                               // sample 3: single 9, length grows
    check({0}, {1});                                  // the only legal leading zero
    check({9, 9, 9}, {1, 0, 0, 0});                   // all 9s: carry runs off the front
    check({1, 9, 9}, {2, 0, 0});                      // carry stops partway
    check({8, 9, 9, 9}, {9, 0, 0, 0});                // last digit before the length grows
    {                                                 // n at the stated limit, all 9s
        vector<int> a(100, 9), want(101, 0);
        want[0] = 1;
        assert(Solution().plusOne(a) == want);
    }
    {                                                 // 100 digits, no carry past the last
        vector<int> a(100, 1), want(100, 1);
        want[99] = 2;
        assert(Solution().plusOne(a) == want);
    }
    puts("plus-one: ok");
}
#endif
