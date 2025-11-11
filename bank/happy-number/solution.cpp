// happy-number | LC 202 | Easy | https://leetcode.com/problems/happy-number/
// Approaches: 1) hash set of seen values O(log n) space  2) Floyd cycle detection O(1) space  <- primary
// C++ only: identical arithmetic in any language.
#include <bits/stdc++.h>
using namespace std;

// digit-square-sum. n <= 2^31-1 has 10 digits, so this is at most 10*81 = 810: no overflow, and
// after one step every value lives in [1, 810]. That bound is why the sequence must cycle.
static int sq(int n) {
    int s = 0;
    for (; n; n /= 10) { int d = n % 10; s += d * d; }
    return s;
}

// ===== Approach 2: Floyd's tortoise and hare. Time O(log n), Space O(1). PRIMARY.
// The sequence is a functional graph walk, so it is eventually periodic: either it reaches the
// fixed point 1, or it enters the single other cycle (4 -> 16 -> 37 -> 58 -> 89 -> 145 -> 42 -> 20 -> 4).
// Same trick as linked-list cycle detection. Stop on fast == 1 rather than checking slow, because
// 1 is a self-loop and the pointers would otherwise meet there anyway.
class Solution {
public:
    bool isHappy(int n) {
        int slow = n, fast = sq(n);
        while (fast != 1 && slow != fast) {
            slow = sq(slow);
            fast = sq(sq(fast));
        }
        return fast == 1;
    }
};

// ===== Approach 1: remember every value seen. Time O(log n), Space O(log n).
// The obvious version, and the one that proves termination: values collapse below 810 immediately,
// so the set can never grow past that. Floyd only removes the memory.
class SolutionSet {
public:
    bool isHappy(int n) {
        unordered_set<int> seen;
        while (n != 1 && seen.insert(n).second) n = sq(n);
        return n == 1;
    }
};

// ===== Approach 3: the lookup-table shortcut. Time O(log n), Space O(1).
// Since there is exactly one non-trivial cycle and 4 is on it, iterating until n hits 1 or 4 is
// enough. Correct, but it is a memorized fact about base 10, not an algorithm; do not lead with it.
class SolutionCycleFact {
public:
    bool isHappy(int n) {
        while (n != 1 && n != 4) n = sq(n);
        return n == 1;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(int n, bool want) {
    assert(Solution().isHappy(n) == want);
    assert(SolutionSet().isHappy(n) == want);
    assert(SolutionCycleFact().isHappy(n) == want);
}
int main() {
    check(19, true);                                   // sample 1
    check(2, false);                                   // sample 2
    check(1, true);                                    // lower bound, already the fixed point
    check(7, true);                                    // single digit, happy
    check(4, false);                                   // sits on the unhappy cycle itself
    check(100, true);                                  // trailing zeros
    check(2147483647, false);                          // INT_MAX, the stated upper bound
    check(1000000000, true);                           // 1 followed by zeros
    {                                                  // all three agree over a wide sweep
        int happy = 0;
        for (int n = 1; n <= 20000; ++n) {
            bool a = Solution().isHappy(n);
            assert(a == SolutionSet().isHappy(n));
            assert(a == SolutionCycleFact().isHappy(n));
            happy += a;
        }
        assert(happy == 3038);                         // count of happy numbers in [1, 20000]
    }
    puts("happy-number: ok");
}
#endif
