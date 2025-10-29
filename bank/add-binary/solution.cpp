// add-binary | LC 67 | Easy | https://leetcode.com/problems/add-binary/
// Approaches: 1) parse to unsigned long long and add  2) digit-by-digit with a carry  <- primary
// Strings are up to 10^4 bits, so approach 1 is wrong on the judge. It is kept to show exactly
// where it dies rather than to be used.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: single backward pass with a carry. Time O(max(n, m)), Space O(max(n, m)).
// One loop handles the ragged tails and the final carry: the condition keeps going while either
// string has digits left OR a carry is still pending, so no separate "copy the rest" pass.
// sum is 0..3, so the output bit is sum & 1 and the next carry is sum >> 1.
class Solution {
public:
    string addBinary(string a, string b) {
        string out;
        out.reserve(max(a.size(), b.size()) + 1);
        int i = (int)a.size() - 1, j = (int)b.size() - 1, carry = 0;
        while (i >= 0 || j >= 0 || carry) {
            int sum = carry;
            if (i >= 0) sum += a[i--] - '0';
            if (j >= 0) sum += b[j--] - '0';
            out += char('0' + (sum & 1));
            carry = sum >> 1;
        }
        reverse(out.begin(), out.end());
        return out;
    }
};

// ===== Approach 1: parse both to a 64-bit integer, add, print in binary. Time O(n), Space O(n).
// Correct only while both inputs fit in 64 bits. The constraint is 10^4 bits, so this overflows
// silently on the real input. This is the reason the problem is a string problem at all.
class SolutionInt {
public:
    string addBinary(string a, string b) {
        unsigned long long x = stoull(a, nullptr, 2) + stoull(b, nullptr, 2);
        if (x == 0) return "0";
        string out;
        for (; x; x >>= 1) out += char('0' + (x & 1ULL));
        reverse(out.begin(), out.end());
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(string a, string b, string want) {
    assert(Solution().addBinary(a, b) == want);
    if (a.size() < 32 && b.size() < 32)               // approach 1 is only valid for short inputs
        assert(SolutionInt().addBinary(a, b) == want);
}
int main() {
    check("11", "1", "100");                          // sample 1
    check("1010", "1011", "10101");                   // sample 2
    check("0", "0", "0");                             // both zero, output is not empty
    puts("add-binary: ok");
}
#endif
