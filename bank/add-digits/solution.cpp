// add-digits | LC 258 | Easy | https://leetcode.com/problems/add-digits/
// Approaches: 1) simulate the digit-sum loop O(log n)  2) digital root, closed form O(1)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: digital root. Time O(1), Space O(1). PRIMARY.
// A number is congruent to its digit sum mod 9 (10^k == 1 mod 9), so repeated digit
// summing preserves n mod 9 and lands in [1,9] for n > 0. Plain `num % 9` is wrong at
// multiples of 9 (it gives 0, the answer is 9), hence the shift: 1 + (num-1) % 9.
class Solution {
public:
    int addDigits(int num) {
        if (num == 0) return 0;
        return 1 + (num - 1) % 9;
    }
};

// ===== Approach 1: simulate. Time O(log n) per pass, O(log* n) passes, Space O(1).
// The derivation: run this, notice the output only depends on num % 9.
class SolutionLoop {
public:
    int addDigits(int num) {
        while (num >= 10) {
            int s = 0;
            for (; num > 0; num /= 10) s += num % 10;
            num = s;
        }
        return num;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    assert(Solution().addDigits(38) == 2);              // sample
    assert(Solution().addDigits(0) == 0);               // sample, the only input with answer 0
    assert(Solution().addDigits(9) == 9);               // multiple of 9: naive num%9 would say 0
    assert(Solution().addDigits(99999) == 9);
    assert(Solution().addDigits(INT_MAX) == 1);         // 2147483647 -> 1 + 2147483646 % 9 = 1
    for (int n = 0; n <= 100000; ++n)                   // agree with the simulation everywhere
        assert(Solution().addDigits(n) == SolutionLoop().addDigits(n));
    assert(SolutionLoop().addDigits(INT_MAX) == 1);
    puts("add-digits: ok");
}
#endif
