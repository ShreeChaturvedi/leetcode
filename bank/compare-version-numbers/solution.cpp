// compare-version-numbers | LC 165 | Medium | https://leetcode.com/problems/compare-version-numbers/
// Approaches: 1) two cursors, parse one revision at a time in place, missing revision reads as 0  <- primary
//             2) split both into int vectors, pad the shorter with zeros, compare elementwise
// C++ only: this is string scanning, identical in every language.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two cursors, no allocation. Time O(n + m), Space O(1). PRIMARY.
// Three things the statement asks for, in the order they bite:
//
//   1. Compare revisions as INTEGERS, not as strings. "2" vs "10" is the first example and string
//      comparison gets it backwards. "01" vs "001" is the second, and string comparison calls them
//      different when both are 1.
//   2. Keep going past the end of the shorter version, reading every missing revision as 0. Stopping
//      at min(len) is the trap: "1.0" vs "1.0.0.0" agrees either way, but "1.0" vs "1.0.1" does not.
//      The loop condition is therefore || over both cursors, not &&.
//   3. Return the sign, -1/0/1, not the difference. v1 - v2 is not in the required range.
//
// Parsing digit by digit rather than substring + stoi keeps it allocation free and, more usefully,
// cannot throw: a revision may be written with hundreds of leading zeros inside the 500-char budget,
// and stoi on the raw chunk of a *different* problem's input would be a range risk. Here the
// statement promises every revision fits in a 32-bit int, so long long is already one size up. The
// leading zeros fall out of cur = cur * 10 + d for free; there is nothing to strip.
class Solution {
public:
    int compareVersion(string version1, string version2) {
        size_t i = 0, j = 0;
        const size_t n = version1.size(), m = version2.size();
        while (i < n || j < m) {                       // || : the shorter one keeps yielding 0
            long long a = 0, b = 0;
            while (i < n && version1[i] != '.') a = a * 10 + (version1[i++] - '0');
            while (j < m && version2[j] != '.') b = b * 10 + (version2[j++] - '0');
            if (a != b) return a < b ? -1 : 1;
            ++i;                                       // step over the '.', or past the end
            ++j;
        }
        return 0;
    }
};

// ===== Approach 2: split, pad, compare. Time O(n + m), Space O(n + m).
// The version you write first. Materializing the revision lists makes the "missing revision is 0"
// rule literal instead of implicit, at the cost of two vectors. Kept because the padding is the
// clearest statement of rule 2 above.
class SolutionSplit {
public:
    int compareVersion(string version1, string version2) {
        auto split = [](const string& v) {
            vector<long long> out;
            stringstream ss(v);
            string tok;
            while (getline(ss, tok, '.')) out.push_back(stoll(tok));
            return out;
        };
        vector<long long> a = split(version1), b = split(version2);
        size_t k = max(a.size(), b.size());
        a.resize(k, 0);                                // missing revisions are 0
        b.resize(k, 0);
        for (size_t i = 0; i < k; ++i)
            if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
        return 0;
    }
};

// ===== WRONG on purpose: stops at the shorter version instead of padding it with zeros.
// It passes all three official examples. Example 3 is "1.0" vs "1.0.0.0", where the revisions this
// one never looks at happen to be zeros, so truncating is invisible there. The separating input has
// to put a NON-zero revision past the end of the shorter string: "1.0" vs "1.0.1" is -1, this
// returns 0. Kept to make the point that example 3 does not actually test the rule it illustrates.
class SolutionWrongTruncate {
public:
    int compareVersion(string version1, string version2) {
        auto split = [](const string& v) {
            vector<long long> out;
            stringstream ss(v);
            string tok;
            while (getline(ss, tok, '.')) out.push_back(stoll(tok));
            return out;
        };
        vector<long long> a = split(version1), b = split(version2);
        for (size_t i = 0; i < min(a.size(), b.size()); ++i)
            if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
        return 0;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(const string& v1, const string& v2, int want) {
    assert(Solution().compareVersion(v1, v2) == want);
    assert(SolutionSplit().compareVersion(v1, v2) == want);
    assert(Solution().compareVersion(v2, v1) == -want);        // antisymmetry, free extra case
    assert(SolutionSplit().compareVersion(v2, v1) == -want);
}

int main() {
    check("1.2", "1.10", -1);                  // sample 1: 2 < 10 as integers, "2" > "10" as strings
    check("1.01", "1.001", 0);                 // sample 2: leading zeros are not significant
    check("1.0", "1.0.0.0", 0);                // sample 3: trailing missing revisions read as 0
    check("1.0", "1.0.1", -1);                 // the case sample 3 only pretends to cover
    check("1", "1", 0);                        // shortest legal pair, no dot at all
    check("0", "0.0.0.0.0", 0);                // all zeros, different lengths
    check("1.0.0.0.0.1", "1", 1);              // the difference is six revisions deep
    check("7", "10", -1);                      // single revision, string order disagrees again
    check("1.2.3", "1.2.4", -1);               // decided on the last revision
    check("2.1", "1.9.9.9", 1);                // decided on the first, everything after is ignored
    check("0000000000000000001", "1", 0);      // 19 leading zeros, still the integer 1
    check("2147483647", "2147483646", 1);      // INT_MAX vs INT_MAX-1, the stated 32-bit ceiling
    check("2147483647.0", "2147483647", 0);
    {   // the truncating version really does pass every official example, then breaks on "1.0.1"
        SolutionWrongTruncate w;
        assert(w.compareVersion("1.2", "1.10") == -1);
        assert(w.compareVersion("1.01", "1.001") == 0);
        assert(w.compareVersion("1.0", "1.0.0.0") == 0);
        assert(w.compareVersion("1.0", "1.0.1") == 0);          // should be -1
    }
    {   // 500 characters, the stated maximum length: 250 revisions of "0." then a final digit.
        // Only the last revision differs, so every earlier one has to be parsed and compared.
        string a, b;
        for (int r = 0; r < 249; ++r) { a += "0."; b += "0."; }
        a += "1";
        b += "2";
        assert(a.size() == 499 && b.size() == 499);
        check(a, b, -1);
    }
    {   // 500 characters spent entirely on one revision's leading zeros. Digit-by-digit accumulation
        // stays at 0 the whole way, which is why no overflow guard is needed.
        string a(500, '0'), b = "0";
        check(a, b, 0);
    }
    puts("compare-version-numbers: ok");
}
#endif
