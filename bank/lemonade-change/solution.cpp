// lemonade-change | LC 860 | Easy | https://leetcode.com/problems/lemonade-change/
// Approaches: 1) greedy, pay a $20 with a $10 + $5 before three $5s. O(n) time, O(1) space. <- primary
// Only two counters matter. A $5 needs no change, a $10 needs one $5, a $20 needs $15 which is
// either 10+5 or 5+5+5. The single decision in the problem is which of those two to use for a $20,
// and the answer is always 10+5: a $10 bill is useless for anything except a $20, while a $5 is the
// only bill that can pay change for a $10. Spending the more flexible bill first is what breaks.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: greedy counters. Time O(n), Space O(1). PRIMARY.
class Solution {
public:
    bool lemonadeChange(vector<int>& bills) {
        int five = 0, ten = 0;
        for (int b : bills) {
            if (b == 5) {
                ++five;
            } else if (b == 10) {
                if (five == 0) return false;
                --five;
                ++ten;
            } else {  // 20
                if (ten > 0 && five > 0) {
                    --ten;
                    --five;
                } else if (five >= 3) {
                    five -= 3;
                } else {
                    return false;
                }
            }
        }
        return true;
    }
};

// ===== The greedy that is wrong: for a $20, prefer three $5s over a $10 + $5.
// Kept only to be asserted wrong on [5,5,5,10,20,20]. Do not submit this.
class SolutionGreedyWrong {
public:
    bool lemonadeChange(vector<int>& bills) {
        int five = 0, ten = 0;
        for (int b : bills) {
            if (b == 5) {
                ++five;
            } else if (b == 10) {
                if (five == 0) return false;
                --five;
                ++ten;
            } else {
                if (five >= 3) five -= 3;
                else if (ten > 0 && five > 0) { --ten; --five; }
                else return false;
            }
        }
        return true;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {  // sample 1
        vector<int> a{5, 5, 5, 10, 20};
        assert(Solution().lemonadeChange(a) == true);
    }
    {  // sample 2: the first $5 is never collected, so the $10 cannot be changed
        vector<int> a{5, 5, 10, 10, 20};
        assert(Solution().lemonadeChange(a) == false);
    }
    {  // single bill, both ways
        vector<int> a{5};
        assert(Solution().lemonadeChange(a) == true);
        vector<int> b{10};
        assert(Solution().lemonadeChange(b) == false);
        vector<int> c{20};
        assert(Solution().lemonadeChange(c) == false);
    }
    {  // the case that separates the two greedies. Before the $20 the till is five=3, ten=1.
        // Correct pays 10+5 and keeps two $5s, so the trailing $10 is changeable.
        // Wrong pays 5+5+5, keeps a useless $10 and no $5, and dies on the trailing $10.
        vector<int> a{5, 5, 5, 5, 10, 20, 10};
        assert(Solution().lemonadeChange(a) == true);
        assert(SolutionGreedyWrong().lemonadeChange(a) == false);
    }
    {  // all fives, n at the stated limit
        vector<int> a(100000, 5);
        assert(Solution().lemonadeChange(a) == true);
    }
    {  // 5s then 10s: half the customers pay with a ten, exactly enough fives
        vector<int> a;
        for (int i = 0; i < 50000; ++i) a.push_back(5);
        for (int i = 0; i < 50000; ++i) a.push_back(10);
        assert(Solution().lemonadeChange(a) == true);
        a.push_back(10);
        assert(Solution().lemonadeChange(a) == false);
    }
    puts("lemonade-change: ok");
}
#endif
