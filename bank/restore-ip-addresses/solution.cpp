// restore-ip-addresses | LC 93 | Medium | https://leetcode.com/problems/restore-ip-addresses/
// Approaches: 1) backtracking with pruning  <- primary  2) three nested cut positions
// Constraints: 1 <= s.length <= 20, digits only. No dots may be inserted inside a segment and no
// digits may be reordered or dropped, so the answer is empty unless 4 <= s.length <= 12.
// A segment is valid iff it is 1..3 digits, its value is <= 255, and it has no leading zero
// unless it is exactly "0". "0.0.0.0" is legal, "00.1.1.1" and "01.1.1.1" are not.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: backtracking, 4 segments of 1-3 digits. Time O(3^4 * n), Space O(n). PRIMARY.
// The two prunes that matter: with `part` segments still to place, the remaining digits must fit
// in [part, 3 * part], and the leading-zero check must break, not continue, since "0x" and "0xy"
// are invalid too.
class Solution {
public:
    vector<string> restoreIpAddresses(string s) {
        vector<string> out;
        vector<string> cur;
        backtrack(s, 0, cur, out);
        return out;
    }

private:
    void backtrack(const string& s, int i, vector<string>& cur, vector<string>& out) {
        int left = (int)s.size() - i, part = 4 - (int)cur.size();
        if (part == 0) {
            if (left == 0) out.push_back(cur[0] + "." + cur[1] + "." + cur[2] + "." + cur[3]);
            return;
        }
        if (left < part || left > 3 * part) return;             // cannot possibly fill the rest
        for (int len = 1; len <= 3 && i + len <= (int)s.size(); ++len) {
            string seg = s.substr(i, len);
            if (seg[0] == '0' && len > 1) break;                // "0" is the only segment with a 0 first
            if (stoi(seg) > 255) break;                         // longer prefixes only get bigger
            cur.push_back(seg);
            backtrack(s, i + len, cur, out);
            cur.pop_back();
        }
    }
};

// ===== Approach 2: enumerate the three dot positions directly. Time O(n^3) with n <= 12, Space O(1).
// No recursion and no candidate stack; the loop bounds encode the same pruning. Kept because it
// shows the search space really is tiny (at most 3*3*3 splits), which is why brute force is fine.
class SolutionCuts {
public:
    vector<string> restoreIpAddresses(string s) {
        vector<string> out;
        int n = (int)s.size();
        if (n < 4 || n > 12) return out;
        for (int a = 1; a <= 3 && a < n; ++a)
            for (int b = 1; b <= 3 && a + b < n; ++b)
                for (int c = 1; c <= 3 && a + b + c < n; ++c) {
                    int d = n - a - b - c;
                    if (d < 1 || d > 3) continue;
                    string p1 = s.substr(0, a), p2 = s.substr(a, b),
                           p3 = s.substr(a + b, c), p4 = s.substr(a + b + c, d);
                    if (ok(p1) && ok(p2) && ok(p3) && ok(p4))
                        out.push_back(p1 + "." + p2 + "." + p3 + "." + p4);
                }
        return out;
    }

private:
    static bool ok(const string& seg) {
        if (seg.size() > 1 && seg[0] == '0') return false;
        return stoi(seg) <= 255;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(string s, vector<string> want) {
    sort(want.begin(), want.end());                             // the judge accepts any order
    for (int which = 0; which < 2; ++which) {
        vector<string> got = which == 0 ? Solution().restoreIpAddresses(s)
                                        : SolutionCuts().restoreIpAddresses(s);
        sort(got.begin(), got.end());
        assert(got == want);
    }
}
int main() {
    check("25525511135", {"255.255.11.135", "255.255.111.35"});     // sample 1
    check("0000", {"0.0.0.0"});                                     // sample 2: zeros are legal alone
    check("101023", {"1.0.10.23", "1.0.102.3", "10.1.0.23",         // sample 3
                     "10.10.2.3", "101.0.2.3"});
    check("1", {});                                                 // too short for four segments
    check("111", {});                                               // still too short
    check("1111", {"1.1.1.1"});                                     // shortest possible input
    check("010010", {"0.10.0.10", "0.100.1.0"});                    // leading zeros prune most splits
    check("00000", {});                                             // 5 digits, but "00" is invalid
    check("255255255255", {"255.255.255.255"});                     // longest possible, exactly one
    check("256256256256", {});                                      // every segment overflows 255
    check("12345678901234567890", {});                              // n = 20, the stated max, impossible
    check("2552551113", {"255.25.51.113", "255.255.1.113",          // several 255 vs 25.5 splits
                         "255.255.11.13", "255.255.111.3"});
    check("1921680", {"1.9.216.80", "1.92.16.80", "1.92.168.0",     // 11 answers from 7 digits
                      "19.2.16.80", "19.2.168.0", "19.21.6.80", "19.21.68.0", "19.216.8.0",
                      "192.1.6.80", "192.1.68.0", "192.16.8.0"});
    puts("restore-ip-addresses: ok");
}
#endif
