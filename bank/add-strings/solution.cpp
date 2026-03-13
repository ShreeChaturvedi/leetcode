// add-strings | LC 415 | Easy | https://leetcode.com/problems/add-strings/
// Approaches: 1) single backward pass with a carry O(n)  <- primary  2) digit-vector schoolbook add
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: walk both strings from the least significant end, carrying.
// Time O(max(n1, n2)), Space O(max(n1, n2)) for the answer. PRIMARY.
//
// The point of the problem is that you may not call stoll/BigInteger: num1.length can be 1e4, so the
// value does not fit in any fixed-width integer. Three things people get wrong:
//   - the loop must keep going while EITHER index is alive OR the carry is nonzero, otherwise
//     "999" + "1" loses the leading 1;
//   - the result is built backwards, so reverse at the end;
//   - '0'-based digit conversion, not the raw char.
// No leading-zero cleanup is needed: the inputs have none, so the sum has none either.
class Solution {
public:
    string addStrings(string num1, string num2) {
        int i = (int)num1.size() - 1, j = (int)num2.size() - 1, carry = 0;
        string out;
        out.reserve(max(num1.size(), num2.size()) + 1);
        while (i >= 0 || j >= 0 || carry) {
            int d = carry;
            if (i >= 0) d += num1[i--] - '0';
            if (j >= 0) d += num2[j--] - '0';
            carry = d / 10;
            out.push_back(char('0' + d % 10));
        }
        reverse(out.begin(), out.end());
        return out;
    }
};

// ===== Approach 2: materialize both operands as little-endian digit vectors, add, then trim.
// Time O(n), Space O(n). Kept because it is the shape you need the moment the problem grows into
// multiplication or repeated addition, where a reusable digit vector beats re-parsing strings.
// It also has the extra step the one-pass version avoids: after adding, leading zeros can exist
// (here they cannot, but they can once subtraction or padded operands enter), so it trims.
class SolutionDigits {
public:
    string addStrings(string num1, string num2) {
        vector<int> a(num1.rbegin(), num1.rend()), b(num2.rbegin(), num2.rend());
        for (int &x : a) x -= '0';
        for (int &x : b) x -= '0';
        size_t n = max(a.size(), b.size());
        vector<int> c(n + 1, 0);
        for (size_t t = 0; t < n; ++t) {
            int d = c[t] + (t < a.size() ? a[t] : 0) + (t < b.size() ? b[t] : 0);
            c[t] = d % 10;
            c[t + 1] += d / 10;
        }
        while (c.size() > 1 && c.back() == 0) c.pop_back();
        string out;
        for (auto it = c.rbegin(); it != c.rend(); ++it) out.push_back(char('0' + *it));
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
// Reference adder over strings, used only to cross-check the stress case.
static string refAdd(const string &x, const string &y) {
    string r;
    int i = (int)x.size() - 1, j = (int)y.size() - 1, c = 0;
    while (i >= 0 || j >= 0 || c) {
        int d = c + (i >= 0 ? x[i--] - '0' : 0) + (j >= 0 ? y[j--] - '0' : 0);
        r += char('0' + d % 10);
        c = d / 10;
    }
    reverse(r.begin(), r.end());
    return r;
}

int main() {
    Solution s;
    SolutionDigits sd;

    // Samples.
    assert(s.addStrings("11", "123") == "134");
    assert(s.addStrings("456", "77") == "533");
    assert(s.addStrings("0", "0") == "0");

    // Carry propagating the whole way and growing the answer by a digit.
    assert(s.addStrings("999", "1") == "1000");
    assert(s.addStrings("1", "999") == "1000");
    assert(s.addStrings("9999999999", "1") == "10000000000");

    // Zero as an operand must not produce "" or a stray leading zero.
    assert(s.addStrings("0", "999") == "999");
    assert(s.addStrings("999", "0") == "999");

    // Wildly different lengths, no carry out of the short operand.
    assert(s.addStrings("1", "1234567890123456789012345678901234567890")
           == "1234567890123456789012345678901234567891");

    // Value well past 64 bits: 2^64 = 18446744073709551616, which unsigned long long cannot hold + 1.
    assert(s.addStrings("18446744073709551615", "1") == "18446744073709551616");

    // n at the stated limit, 1e4 digits: all 9s plus 1 becomes 1 followed by 1e4 zeros.
    {
        string big(10000, '9');
        string want = "1" + string(10000, '0');
        assert(s.addStrings(big, "1") == want);
        assert(sd.addStrings(big, "1") == want);
        // Two maximal operands.
        string want2 = "1" + string(9999, '9') + "8";
        assert(s.addStrings(big, big) == want2);
    }

    // Randomized cross-check of both approaches against the reference.
    {
        mt19937 rng(415);
        for (int t = 0; t < 2000; ++t) {
            auto gen = [&] {
                int len = 1 + (int)(rng() % 40);
                string v;
                v += char('1' + rng() % 9);                       // no leading zero
                for (int q = 1; q < len; ++q) v += char('0' + rng() % 10);
                if (rng() % 20 == 0) v = "0";                     // sometimes the bare zero
                return v;
            };
            string x = gen(), y = gen(), want = refAdd(x, y);
            assert(s.addStrings(x, y) == want);
            assert(sd.addStrings(x, y) == want);
        }
    }

    puts("add-strings: ok");
}
#endif
