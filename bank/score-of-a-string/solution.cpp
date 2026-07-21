// score-of-a-string | LC 3110 | Easy | https://leetcode.com/problems/score-of-a-string/
// Approaches: 1) one pass over adjacent pairs O(n)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sum |s[i] - s[i-1]| over adjacent pairs. Time O(n), Space O(1). PRIMARY.
// The only real trap is char signedness and promotion: s[i] - s[i-1] on chars promotes to int,
// so the subtraction is exact, but writing abs(s[i] - s[i-1]) with an unsigned type in between
// would wrap. Cast to int explicitly and the arithmetic is plainly signed.
// n <= 100 and letters are lowercase, so each term is at most 'z' - 'a' = 25 and the total is at
// most 99 * 25 = 2475. int is enormously wide enough; no overflow guard belongs here.
class Solution {
public:
    int scoreOfString(string s) {
        int score = 0;
        for (size_t i = 1; i < s.size(); ++i) score += abs(int(s[i]) - int(s[i - 1]));
        return score;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    // the two samples
    assert(Solution().scoreOfString("hello") == 13);
    assert(Solution().scoreOfString("zaz") == 50);

    // shortest legal input (2 <= s.length), both directions of the difference
    assert(Solution().scoreOfString("aa") == 0);
    assert(Solution().scoreOfString("az") == 25);
    assert(Solution().scoreOfString("za") == 25);

    // n at the stated limit, all identical: 99 zero terms
    assert(Solution().scoreOfString(string(100, 'q')) == 0);

    // n at the stated limit, maximum possible score: 99 alternations of 'a' and 'z'
    {
        string s;
        for (int i = 0; i < 100; ++i) s += (i % 2 ? 'z' : 'a');
        assert(Solution().scoreOfString(s) == 99 * 25);
    }

    // monotone run: differences telescope to 'z' - 'a' only if you sum the absolute values
    // wrong, which is the point. "abz" is 1 + 24 = 25, same as |'a' - 'z'|, so the next case
    // uses a non-monotone string where the two differ.
    assert(Solution().scoreOfString("abz") == 25);
    assert(Solution().scoreOfString("aza") == 50);  // signed sum would be 0

    puts("score-of-a-string: ok");
}
#endif
