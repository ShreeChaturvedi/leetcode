// decode-ways | LC 91 | Medium | https://leetcode.com/problems/decode-ways/
// Approaches: 1) top-down memo  2) two rolling counters O(1) space  <- primary
// C++ only: pure index arithmetic.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: rolling counters. Time O(n), Space O(1). PRIMARY.
// ways(i) = ways(i-1) if s[i] is a valid 1-char code, plus ways(i-2) if s[i-1..i] is 10..26.
// Every trap in this problem is a zero: '0' has no letter, so it can only survive as the second
// digit of 10 or 20. "06" is not "6" because the leading zero is not droppable, and "100" dies
// because the trailing 0 has no partner. The answer is guaranteed to fit in a 32-bit int.
class Solution {
public:
    int numDecodings(string s) {
        int n = s.size();
        if (n == 0 || s[0] == '0') return 0;
        int prev2 = 1, prev1 = 1;                 // ways(empty) = 1, ways(first char) = 1
        for (int i = 1; i < n; ++i) {
            int cur = 0;
            if (s[i] != '0') cur += prev1;                        // stand alone
            int two = (s[i - 1] - '0') * 10 + (s[i] - '0');
            if (two >= 10 && two <= 26) cur += prev2;             // pair with the previous digit
            if (cur == 0) return 0;                               // dead prefix, nothing recovers
            prev2 = prev1;
            prev1 = cur;
        }
        return prev1;
    }
};

// ===== Approach 1: top-down + memo. Time O(n), Space O(n). The derivation.
class SolutionMemo {
public:
    int numDecodings(string s) {
        vector<int> memo(s.size() + 1, -1);
        return go(s, 0, memo);
    }
private:
    int go(const string& s, int i, vector<int>& memo) {
        int n = s.size();
        if (i == n) return 1;                     // consumed everything: one valid decoding
        if (s[i] == '0') return 0;                // a code never starts with 0
        if (memo[i] != -1) return memo[i];
        int res = go(s, i + 1, memo);
        if (i + 1 < n && (s[i] == '1' || (s[i] == '2' && s[i + 1] <= '6')))
            res += go(s, i + 2, memo);
        return memo[i] = res;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(string s, int want) {
    assert(Solution().numDecodings(s) == want);
    assert(SolutionMemo().numDecodings(s) == want);
}
int main() {
    check("12", 2);                               // sample 1: "AB", "L"
    check("226", 3);                              // sample 2: "BZ", "VF", "BBF"
    check("06", 0);                               // sample 3: leading zero is not droppable
    check("0", 0);                                // a lone zero
    check("10", 1);                               // only "J"
    check("100", 0);                              // trailing zero with no partner
    check("27", 1);                               // 27 > 26, so only "BG"
    check("2101", 1);                             // "U J A"
    check("1201234", 3);
    check("230", 0);                              // 30 is out of range and 0 cannot stand alone
    check("11106", 2);                            // "AAJF" and "KJF", but not "1 1 10 6"
    {                                             // n at the stated limit, all ones -> Fibonacci
        vector<long long> f(101);
        f[0] = f[1] = 1;
        for (int i = 2; i <= 100; ++i) f[i] = f[i - 1] + f[i - 2];
        for (int n = 1; n <= 40; ++n) check(string(n, '1'), (int)f[n]);   // Fib(41) still fits
    }
    {                                             // 100 chars, the stated max length, with zeros
        string s;
        for (int i = 0; i < 25; ++i) s += "1020";
        check(s, 1);                              // every "10"/"20" is forced
    }
    puts("decode-ways: ok");
}
#endif
