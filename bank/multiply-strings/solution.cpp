// multiply-strings | LC 43 | Medium | https://leetcode.com/problems/multiply-strings/
// Approaches: 1) digit convolution into an m+n buffer, carry once at the end O(m*n)  <- primary
//             2) schoolbook: one shifted partial product per digit of num2, added into an
//                accumulator with a string adder O(m*n)
// The statement forbids converting the inputs to an integer type or using a BigInteger library, so
// the digit array IS the point. C++ has no built-in big integer, which is exactly why this problem
// is a C++ problem; a Python answer would be `str(int(a)*int(b))` and would break the rule.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: convolution into a fixed m+n buffer. Time O(m*n), Space O(m+n). PRIMARY.
// buf[i + j + 1] collects the product of num1[i] and num2[j]. That index is forced by place value:
// num1[i] is the (m-1-i)th power of ten, num2[j] the (n-1-j)th, so their product sits at power
// (m+n-2-i-j), which is buffer slot (m+n-1) - (m+n-2-i-j) = i+j+1 when the buffer is written most
// significant first. Each slot can hold sums well past 9, so carry propagation is a single sweep at
// the end rather than inside the double loop.
// Sizes: m, n <= 200, so buf has at most 400 entries; each entry accumulates at most 200 terms of
// at most 81 plus carry, roughly 2e4, nowhere near int range. The product of an m-digit and an
// n-digit number has m+n or m+n-1 digits, so exactly one leading zero can appear and it must be
// stripped. The only all-zero result is when an input is "0" (inputs carry no other leading zeros),
// and then the answer is "0", not "".
class Solution {
public:
    string multiply(string num1, string num2) {
        int m = num1.size(), n = num2.size();
        vector<int> buf(m + n, 0);
        for (int i = m - 1; i >= 0; --i)
            for (int j = n - 1; j >= 0; --j)
                buf[i + j + 1] += (num1[i] - '0') * (num2[j] - '0');
        for (int k = m + n - 1; k > 0; --k) {          // one carry sweep, right to left
            buf[k - 1] += buf[k] / 10;
            buf[k] %= 10;
        }
        int start = 0;
        while (start + 1 < m + n && buf[start] == 0) ++start;   // at most one leading zero, but
        string out;                                             // keep the last digit either way
        out.reserve(m + n - start);
        for (int k = start; k < m + n; ++k) out.push_back(char('0' + buf[k]));
        return out;
    }
};

// ===== Approach 2: schoolbook, one shifted partial product per digit. Time O(m*n), Space O(m+n).
// What you do on paper: multiply num1 by a single digit of num2, shift left by the digit's
// position, add into a running total. Same complexity, more passes and a string adder to maintain,
// but it is the derivation approach 1 compresses, and it shares no index arithmetic with it, so it
// is a real cross-check in the tests below.
class SolutionSchoolbook {
public:
    string multiply(string num1, string num2) {
        if (num1 == "0" || num2 == "0") return "0";
        string total = "0";
        for (int j = (int)num2.size() - 1; j >= 0; --j) {
            string part = mulDigit(num1, num2[j] - '0');
            part.append(num2.size() - 1 - j, '0');     // shift by the digit's place value
            total = addStrings(total, part);
        }
        return total;
    }
private:
    static string mulDigit(const string& a, int d) {
        if (d == 0) return "0";
        string out;
        int carry = 0;
        for (int i = (int)a.size() - 1; i >= 0; --i) {
            int p = (a[i] - '0') * d + carry;
            out.push_back(char('0' + p % 10));
            carry = p / 10;
        }
        while (carry) { out.push_back(char('0' + carry % 10)); carry /= 10; }
        reverse(out.begin(), out.end());
        return out;
    }
    static string addStrings(const string& a, const string& b) {
        string out;
        int i = a.size() - 1, j = b.size() - 1, carry = 0;
        while (i >= 0 || j >= 0 || carry) {
            int s = carry;
            if (i >= 0) s += a[i--] - '0';
            if (j >= 0) s += b[j--] - '0';
            out.push_back(char('0' + s % 10));
            carry = s / 10;
        }
        while (out.size() > 1 && out.back() == '0') out.pop_back();
        reverse(out.begin(), out.end());
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(const string& a, const string& b, const string& want) {
    assert(Solution().multiply(a, b) == want);
    assert(SolutionSchoolbook().multiply(a, b) == want);
}

int main() {
    check("2", "3", "6");                                   // sample 1
    check("123", "456", "56088");                           // sample 2
    check("0", "0", "0");                                   // zero times zero, not "" and not "00"
    check("0", "52", "0");                                  // the leading-zero strip must not eat
    check("52", "0", "0");                                  // the final digit
    check("9", "9", "81");                                  // carry out of a single digit
    check("99", "99", "9801");                              // m+n digits exactly
    check("10", "10", "100");                               // internal zeros survive
    check("100", "1", "100");                               // trailing zeros survive
    check("123456789", "987654321", "121932631112635269"); // past 32-bit, inside the m+n buffer
    check("1", "999999999999999999999999", "999999999999999999999999");
    {   // exhaustive small cross-check against native arithmetic, which the submitted code may not
        // use but the test may: every pair in [0, 300] plus a random sweep up to 1e9
        for (int a = 0; a <= 300; ++a)
            for (int b = 0; b <= 300; ++b)
                check(to_string(a), to_string(b), to_string((long long)a * b));
        mt19937_64 rng(43);
        for (int t = 0; t < 3000; ++t) {
            long long a = rng() % 1000000000ULL, b = rng() % 1000000000ULL;
            check(to_string(a), to_string(b), to_string(a * b));
        }
    }
    {   // both inputs at the stated 200-digit limit: (10^200 - 1)^2 = 10^400 - 2*10^200 + 1,
        // which is 199 nines, an 8, 199 zeros, a 1. 400 digits, so no leading zero to strip.
        string big(200, '9');
        string want = string(199, '9') + "8" + string(199, '0') + "1";
        assert(want.size() == 400);
        check(big, big, want);
    }
    {   // 200 digits times 1 digit: the product is m+n-1 digits, so exactly one zero is stripped
        string a(200, '1');
        string want = string(199, '3') + "3";               // 111...1 * 3 = 333...3, 200 digits
        assert(Solution().multiply(a, "3") == want);
        assert(Solution().multiply(a, "3").size() == 200);  // buffer was 201 wide
    }
    puts("multiply-strings: ok");
}
#endif
