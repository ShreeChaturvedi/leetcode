// string-compression | LC 443 | Medium | https://leetcode.com/problems/string-compression/
// Approaches: 1) two pointers, read runs and write in place  <- primary
// The two rules people get wrong: a run of length 1 writes NO digit, and a run of length >= 10
// writes several digits ("bbbbbbbbbbbb" -> "b12", not "b" + one char). The write pointer never
// overtakes the read pointer because a run of length L costs at most 1 + digits(L) <= L cells.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: read/write two pointers. Time O(n), Space O(1). PRIMARY.
// `read` scans to the end of the current run, `write` is where the next output cell goes. Emitting
// the count by building the digits into a small buffer and copying them in order is simpler than
// computing the digit count up front.
class Solution {
public:
    int compress(vector<char>& chars) {
        int n = chars.size(), write = 0, read = 0;
        while (read < n) {
            char c = chars[read];
            int run = 0;
            while (read < n && chars[read] == c) { ++read; ++run; }
            chars[write++] = c;
            if (run > 1) {
                char buf[8];
                int len = 0;
                while (run) { buf[len++] = char('0' + run % 10); run /= 10; }
                while (len) chars[write++] = buf[--len];   // buf holds the digits reversed
            }
        }
        return write;
    }
};

// ===== Approach 2: same scan, but with to_string for the count. Time O(n), Space O(1) amortized.
// Identical algorithm, kept because it is what you actually write in an interview; the manual digit
// loop above only exists to make the "constant extra space" clause literally true.
class SolutionToString {
public:
    int compress(vector<char>& chars) {
        int n = chars.size(), write = 0;
        for (int read = 0; read < n;) {
            char c = chars[read];
            int j = read;
            while (j < n && chars[j] == c) ++j;
            chars[write++] = c;
            if (j - read > 1)
                for (char d : to_string(j - read)) chars[write++] = d;
            read = j;
        }
        return write;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<char> in, string want) {
    for (int which = 0; which < 2; ++which) {
        vector<char> a = in;
        int len = which ? SolutionToString().compress(a) : Solution().compress(a);
        assert(len == (int)want.size());
        assert(string(a.begin(), a.begin() + len) == want);   // cells past len are ignored
    }
}
int main() {
    check({'a', 'a', 'b', 'b', 'c', 'c', 'c'}, "a2b2c3");       // sample 1
    check({'a'}, "a");                                          // sample 2, single char, no digit
    check({'a', 'b', 'b', 'b', 'b', 'b', 'b', 'b', 'b', 'b', 'b', 'b', 'b'}, "ab12");  // sample 3
    check({'a', 'b', 'c'}, "abc");                              // all runs of length 1
    check({'A', 'a', 'A', 'a'}, "AaAa");                        // case sensitive, no run merging
    check({'1', '1', '1', '#', '#'}, "13#2");                   // digits and symbols as data
    check({'a', 'a', 'a', 'b', 'b', 'a', 'a'}, "a3b2a2");       // the same letter in two runs
    {                                                           // exactly 10: two digit chars
        vector<char> a(10, 'x');
        check(a, "x10");
    }
    {                                                           // exactly 9 then 1: "x9y"
        vector<char> a(9, 'x');
        a.push_back('y');
        check(a, "x9y");
    }
    {                                                           // n at the stated limit, 4 digits
        vector<char> a(2000, 'z');
        check(a, "z2000");
    }
    {                                                           // 2000 distinct-ish alternating chars: no compression at all
        vector<char> a;
        string want;
        for (int i = 0; i < 2000; ++i) { a.push_back(char('a' + i % 26)); want += char('a' + i % 26); }
        check(a, want);
    }
    puts("string-compression: ok");
}
#endif
