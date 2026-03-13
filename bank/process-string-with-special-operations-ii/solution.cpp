// process-string-with-special-operations-ii | LC 3614 | Hard
// https://leetcode.com/problems/process-string-with-special-operations-ii/
// Approaches: 1) forward length pass, then walk s backwards mapping k down  <- primary, O(n)
//             2) build the string and index it, O(final length). Only for tiny inputs, kept as the
//                oracle the primary is checked against.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: track lengths forward, then resolve index k backwards. Time O(n), Space O(n).
// PRIMARY.
//
// The result can be 1e15 characters long, so it can never be materialized. But every operation is
// invertible ON A SINGLE INDEX, which is the whole trick: instead of asking "what does the string look
// like", ask "where did the character now sitting at position k come from one step earlier".
//
// Pass 1 records len[i] = length of result after processing s[0..i]:
//     letter -> prev + 1        '*' -> max(prev - 1, 0)        '#' -> 2 * prev        '%' -> prev
// '*' on an empty result is a no-op ("removes the last character, if it exists"), which is what makes
// example 3 answer '.' rather than underflowing. Duplicating an empty string is also a no-op, so the
// doubling needs no special case.
//
// Pass 2 walks i from the end with k always an index into the string as it stood AFTER step i, and
// rewrites k into an index into the string BEFORE step i, where prev = len[i-1]:
//   letter  the appended character is the last one, at index prev. If k == prev the answer is s[i]
//           and we are done. Otherwise k is untouched.
//   '*'     the string only got shorter, and k is a valid index into the shorter string, so k < prev
//           already. Nothing to do: the deleted character was never at k.
//   '#'     the second copy occupies [prev, 2*prev). If k lands there it is the same character as
//           k - prev in the first copy. This is the modulus the hint means, and it is a subtraction
//           rather than a `% prev` because the doubling happens once per '#', not repeatedly.
//   '%'     reversal maps index k to prev - 1 - k.
// Because a letter is the only operation that CREATES a character, the walk always terminates on one
// as long as k started in range. Out of range is checked up front against the final length.
//
// k is up to 1e15 and lengths up to 1e15, so both are long long; int overflows silently here. The
// statement guarantees the length never exceeds 1e15, so the doubling cannot overflow, but it is
// clamped anyway so a malformed input degrades instead of wrapping.
class Solution {
public:
    char processStr(string s, long long k) {
        const long long LIM = (long long)4e18;           // far above the stated 1e15 bound
        int n = (int)s.size();
        vector<long long> len(n);
        long long cur = 0;
        for (int i = 0; i < n; ++i) {
            char c = s[i];
            if (c == '*') cur = cur > 0 ? cur - 1 : 0;
            else if (c == '#') cur = cur > LIM / 2 ? LIM : cur * 2;
            else if (c != '%') ++cur;                    // '%' leaves the length alone
            len[i] = cur;
        }
        if (k < 0 || k >= cur) return '.';

        for (int i = n - 1; i >= 0; --i) {
            long long prev = i == 0 ? 0 : len[i - 1];
            char c = s[i];
            if (c == '#') {
                if (k >= prev) k -= prev;
            } else if (c == '%') {
                k = prev - 1 - k;
            } else if (c != '*') {                       // a letter: it lives at index prev
                if (k == prev) return c;
            }
            // '*' deletes, so k is already an index that existed before this step: nothing to do.
        }
        return '.';                                      // unreachable once the range check passes
    }
};

// ===== Approach 2: simulate literally. Time and space O(final length), so it is only usable when the
// result is small. Kept because it is the definition, and because it is the oracle the randomized
// test below checks approach 1 against. On the real constraints it needs 1e15 bytes and is hopeless,
// which is the entire reason part II exists as a separate problem from part I.
class SolutionBuild {
public:
    char processStr(string s, long long k) {
        string r;
        for (char c : s) {
            if (c == '*') {
                if (!r.empty()) r.pop_back();
            } else if (c == '#') {
                r += r;
            } else if (c == '%') {
                reverse(r.begin(), r.end());
            } else {
                r.push_back(c);
            }
        }
        if (k < 0 || k >= (long long)r.size()) return '.';
        return r[(size_t)k];
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    Solution s;
    SolutionBuild sb;

    // Samples.
    assert(s.processStr("a#b%*", 1) == 'a');             // result "ba"
    assert(s.processStr("cd%#*#", 3) == 'd');            // result "dcddcd"
    assert(s.processStr("z*#", 0) == '.');               // result "", k out of bounds

    // Every index of sample 1 and 2, including one past the end.
    assert(s.processStr("a#b%*", 0) == 'b');
    assert(s.processStr("a#b%*", 2) == '.');
    {
        const string want = "dcddcd";
        for (int i = 0; i < (int)want.size(); ++i) assert(s.processStr("cd%#*#", i) == want[i]);
        assert(s.processStr("cd%#*#", (long long)want.size()) == '.');
    }

    // Single character, and k = 0 exactly in range.
    assert(s.processStr("a", 0) == 'a');
    assert(s.processStr("a", 1) == '.');

    // '*' on an empty result is a no-op, not an underflow. "***a" is just "a".
    assert(s.processStr("***a", 0) == 'a');
    assert(s.processStr("***a", 1) == '.');
    assert(s.processStr("*", 0) == '.');

    // '#' on an empty result is also a no-op.
    assert(s.processStr("##", 0) == '.');
    assert(s.processStr("#a#", 0) == 'a');
    assert(s.processStr("#a#", 1) == 'a');
    assert(s.processStr("#a#", 2) == '.');

    // '%' on an empty or single-character result changes nothing.
    assert(s.processStr("%a%", 0) == 'a');

    // Reversal after duplication: "ab" -> "abab" -> "baba".
    {
        const string want = "baba";
        for (int i = 0; i < 4; ++i) assert(s.processStr("ab#%", i) == want[i]);
    }
    // Duplication after reversal: "ab" -> "ba" -> "baba".
    {
        const string want = "baba";
        for (int i = 0; i < 4; ++i) assert(s.processStr("ab%#", i) == want[i]);
    }
    // Two reversals cancel.
    {
        const string want = "abc";
        for (int i = 0; i < 3; ++i) assert(s.processStr("abc%%", i) == want[i]);
    }

    // k = 0 with a large negative-going prefix, and k at the last valid index.
    assert(s.processStr("abc*", 1) == 'b');
    assert(s.processStr("abc*", 2) == '.');

    // Randomized cross-check against the literal build, over every k in range plus one past the end.
    {
        mt19937 rng(3614);
        for (int trial = 0; trial < 4000; ++trial) {
            int n = 1 + (int)(rng() % 12);
            string t;
            for (int i = 0; i < n; ++i) {
                int r = (int)(rng() % 10);
                if (r < 5) t += char('a' + rng() % 4);
                else if (r < 7) t += '*';
                else if (r < 9) t += '#';
                else t += '%';
            }
            // Build once to learn the length, then probe every index.
            string built;
            for (char c : t) {
                if (c == '*') { if (!built.empty()) built.pop_back(); }
                else if (c == '#') built += built;
                else if (c == '%') reverse(built.begin(), built.end());
                else built.push_back(c);
            }
            for (long long k = 0; k <= (long long)built.size() + 1; ++k) {
                char want = k < (long long)built.size() ? built[(size_t)k] : '.';
                assert(s.processStr(t, k) == want);
                assert(sb.processStr(t, k) == want);
            }
        }
    }

    // Length far past what any machine can hold: "ab" doubled 39 times is 2^40 characters, and the
    // result is "ab" repeated, so index k is 'a' when k is even. Approach 2 cannot run this at all.
    {
        string t = "ab" + string(39, '#');
        long long total = 2LL << 39;                     // 2 * 2^39
        assert(total == 1099511627776LL);
        assert(s.processStr(t, 0) == 'a');
        assert(s.processStr(t, 1) == 'b');
        assert(s.processStr(t, 999999999999LL) == 'b');  // odd index
        assert(s.processStr(t, 999999999998LL) == 'a');
        assert(s.processStr(t, total - 1) == 'b');
        assert(s.processStr(t, total) == '.');
    }
    // Same, with a reversal on top: the string becomes "ba" repeated 2^39 times.
    {
        string t = "ab" + string(39, '#') + "%";
        long long total = 2LL << 39;
        assert(s.processStr(t, 0) == 'b');
        assert(s.processStr(t, 1) == 'a');
        assert(s.processStr(t, total - 1) == 'a');
    }

    // Stress at the stated limits: |s| = 1e5 and a final length of 99967 * 2^33 = 8.6e14, just under
    // the promised 1e15. The result is the 99967-character base repeated, so index k is base[k % L].
    {
        const int L = 99967, H = 33;
        string base(L, 'a');
        for (int i = 0; i < L; ++i) base[i] = char('a' + i % 26);
        string t = base + string(H, '#');
        assert((int)t.size() == 100000);
        long long total = (long long)L << H;
        assert(total == 858709991358464LL && total < 1000000000000000LL);
        for (long long k : {0LL, 1LL, (long long)L - 1, (long long)L, total / 3, total - 1})
            assert(s.processStr(t, k) == base[(size_t)(k % L)]);
        assert(s.processStr(t, total) == '.');
        assert(s.processStr(t, 1000000000000000LL) == '.');   // k at its stated maximum
    }

    // |s| = 1e5 of pure operations that keep the string tiny, so the backward walk runs the full
    // length without ever terminating early on the first few characters.
    {
        string t = "q";
        while ((int)t.size() < 100000) t += "%#*";
        t.resize(100000);
        char got = s.processStr(t, 0);
        assert(got == sb.processStr(t, 0));
        assert(s.processStr(t, 1000000000000000LL) == '.');
    }

    puts("process-string-with-special-operations-ii: ok");
}
#endif
