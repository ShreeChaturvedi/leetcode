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
    check("0", "1101", "1101");                       // one side is the identity
    check("1", "111", "1000");                        // carry ripples the whole way and grows
    check("1111", "1111", "11110");                   // every position carries
    check("1", "1", "10");                            // shortest case that grows
    check("110010", "10111", "1001001");              // ragged lengths, mixed carries
    {                                                 // 10^4 ones plus 1, where the 64-bit parse dies
        string a(10000, '1');
        string want = "1" + string(10000, '0');
        assert(Solution().addBinary(a, "1") == want);
    }
    {                                                 // both at the length limit
        string a(10000, '1'), b(10000, '1');
        string want = "1" + string(9999, '1') + "0";
        assert(Solution().addBinary(a, b) == want);
    }
    {                                                 // matches std::bitset addition on random pairs
        mt19937 rng(7);
        for (int t = 0; t < 300; ++t) {
            unsigned long long x = rng() % (1ULL << 20), y = rng() % (1ULL << 20);
            auto bin = [](unsigned long long v) {
                if (!v) return string("0");
                string r;
                for (; v; v >>= 1) r += char('0' + (v & 1ULL));
                reverse(r.begin(), r.end());
                return r;
            };
            assert(Solution().addBinary(bin(x), bin(y)) == bin(x + y));
        }
    }
    puts("add-binary: ok");
}
#endif
