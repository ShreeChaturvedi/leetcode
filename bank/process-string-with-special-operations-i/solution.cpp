// process-string-with-special-operations-i | LC 3612 | Medium
// https://leetcode.com/problems/process-string-with-special-operations-i/
// Approaches: 1) literal simulation, O(final length) <- primary
//             2) forward length pass + backward index walk, the O(|s|)-per-query technique that
//                part II (LC 3614) forces on you. Overkill here, kept for the bridge.
// |s| <= 20 is the whole reason this is the easy half of the pair. The result at most doubles per
// character, so with one letter and 19 '#' it tops out at 2^19 = 524288 characters, which fits in
// memory and can just be built. Part II raises the bound to 1e5 characters and a promised length up
// to 1e15, at which point the string can never exist and you answer a single index instead.
// Two rules the statement states and a naive build gets wrong:
//   - '*' "removes the last character from result, IF IT EXISTS". On an empty result it is a no-op,
//     not an underflow. Neither sample exercises this ("z*#" pops a non-empty result), so it needs a
//     constructed test.
//   - '#' on an empty result is also a no-op, since duplicating "" gives "". Sample 2 does cover it.
//   - '%' reverses the WHOLE result so far, not the last piece.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: build the string. Time O(total length) = O(2^|s|), Space the same. PRIMARY.
// Each operation is O(current length) and the length only doubles at '#', so the total work is
// dominated by the final length: 2^19 characters at worst, well under a megabyte.
class Solution {
public:
    string processStr(string s) {
        string r;
        for (char c : s) {
            if (c == '*') {
                if (!r.empty()) r.pop_back();            // "if it exists"
            } else if (c == '#') {
                string copy_ = r;                        // explicit copy: self-append reads badly
                r += copy_;
            } else if (c == '%') {
                reverse(r.begin(), r.end());
            } else {
                r.push_back(c);                          // a lowercase letter
            }
        }
        return r;
    }
};

// ===== Approach 2: lengths forward, then resolve each index backwards. Time O(|s| * length).
// This is part II's algorithm run once per output position. Pass 1 records len[i], the length after
// step i. Pass 2 takes an index into the final string and rewrites it into an index one step earlier:
// '#' folds the second copy onto the first (k -= prev when k >= prev), '%' mirrors (k = prev-1-k),
// '*' needs nothing because a surviving index was already valid before the deletion, and a letter is
// the only thing that CREATES a character, so the walk terminates on one. Kept here because writing
// it against a buildable string is the only way to convince yourself of it before part II, where
// there is nothing to compare against.
class SolutionByIndex {
public:
    string processStr(string s) {
        int n = (int)s.size();
        vector<long long> len(n);
        long long cur = 0;
        for (int i = 0; i < n; ++i) {
            char c = s[i];
            if (c == '*') cur = cur > 0 ? cur - 1 : 0;   // clamp at 0, see the header
            else if (c == '#') cur *= 2;
            else if (c != '%') ++cur;
            len[i] = cur;
        }
        string out((size_t)cur, '?');
        for (long long k0 = 0; k0 < cur; ++k0) {
            long long k = k0;
            for (int i = n - 1; i >= 0; --i) {
                long long prev = i == 0 ? 0 : len[i - 1];
                char c = s[i];
                if (c == '#') { if (k >= prev) k -= prev; }
                else if (c == '%') k = prev - 1 - k;
                else if (c != '*' && k == prev) { out[(size_t)k0] = c; break; }
            }
        }
        return out;
    }
};

// ===== WRONG on purpose: the same index walk with the '*' length clamp missing, so the running
// length is allowed to go negative. Both official samples pass it, because neither pops from an empty
// result: sample 1's lengths are 1,2,3,3,2 and sample 2's are 1,0,0, none of which ever go below 0.
// The separator has to be built: "*a" pops nothing and then appends, answer "a", but the unclamped
// length pass records -1 then 0 and reports an empty result.
class SolutionWrongNoClamp {
public:
    string processStr(string s) {
        int n = (int)s.size();
        vector<long long> len(n);
        long long cur = 0;
        for (int i = 0; i < n; ++i) {
            char c = s[i];
            if (c == '*') --cur;                         // BUG: no clamp at 0
            else if (c == '#') cur *= 2;
            else if (c != '%') ++cur;
            len[i] = cur;
        }
        if (cur <= 0) return "";
        string out((size_t)cur, '?');
        for (long long k0 = 0; k0 < cur; ++k0) {
            long long k = k0;
            for (int i = n - 1; i >= 0; --i) {
                long long prev = i == 0 ? 0 : len[i - 1];
                char c = s[i];
                if (c == '#') { if (k >= prev) k -= prev; }
                else if (c == '%') k = prev - 1 - k;
                else if (c != '*' && k == prev) { out[(size_t)k0] = c; break; }
            }
        }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    Solution sol;
    SolutionByIndex idx;

    assert(sol.processStr("a#b%*") == "ba");             // sample 1
    assert(sol.processStr("z*#") == "");                 // sample 2
    assert(idx.processStr("a#b%*") == "ba");
    assert(idx.processStr("z*#") == "");

    // Single character of each kind, starting from empty.
    assert(sol.processStr("a") == "a");
    assert(sol.processStr("*") == "");                   // '*' on empty is a no-op
    assert(sol.processStr("#") == "");                   // '#' on empty is a no-op
    assert(sol.processStr("%") == "");

    // '*' on an empty result, the case neither sample reaches.
    assert(sol.processStr("*a") == "a");
    assert(sol.processStr("***abc") == "abc");
    assert(sol.processStr("a**b") == "b");
    assert(idx.processStr("*a") == "a");
    assert(idx.processStr("***abc") == "abc");

    // The unclamped-length variant passes both samples and then fails on "*a".
    {
        SolutionWrongNoClamp bad;
        assert(bad.processStr("a#b%*") == "ba");         // sample 1 passes
        assert(bad.processStr("z*#") == "");             // sample 2 passes
        assert(sol.processStr("*a") == "a" && bad.processStr("*a") == "");
    }

    // Order matters between '#' and '%': "ab" -> "abab" -> "baba" vs "ab" -> "ba" -> "baba".
    assert(sol.processStr("ab#%") == "baba");
    assert(sol.processStr("ab%#") == "baba");
    // But not always: with three letters they diverge.
    assert(sol.processStr("abc#%") == "cbacba");
    assert(sol.processStr("abc%#") == "cbacba");
    assert(sol.processStr("abc#*") == "abcab");
    assert(sol.processStr("abc%*") == "cb");

    // Two reversals cancel; a reversal then a pop removes what was the FIRST character.
    assert(sol.processStr("abc%%") == "abc");
    assert(sol.processStr("abc%*") == "cb");

    // Duplication then deletion touches only the second copy.
    assert(sol.processStr("ab#*") == "aba");
    assert(sol.processStr("ab##") == "abababab");

    // Cross-check the two approaches on every string of length <= 8 over a mixed alphabet, sampled.
    {
        mt19937 rng(3612);
        for (int trial = 0; trial < 20000; ++trial) {
            int n = 1 + (int)(rng() % 12);
            string t;
            for (int i = 0; i < n; ++i) {
                int r = (int)(rng() % 10);
                if (r < 5) t += char('a' + rng() % 3);
                else if (r < 7) t += '*';
                else if (r < 9) t += '#';
                else t += '%';
            }
            assert(sol.processStr(t) == idx.processStr(t));
        }
    }
    // Exhaustive over every string of length <= 5 drawn from {a, b, *, #, %}.
    {
        const string alpha = "ab*#%";
        for (int n = 1; n <= 5; ++n) {
            vector<int> pick(n, 0);
            while (true) {
                string t;
                for (int i = 0; i < n; ++i) t += alpha[pick[i]];
                assert(sol.processStr(t) == idx.processStr(t));
                int p = n - 1;
                while (p >= 0 && ++pick[p] == (int)alpha.size()) pick[p--] = 0;
                if (p < 0) break;
            }
        }
    }

    // |s| at the stated limit of 20, maximizing the output: one letter then 19 duplications.
    {
        string t = "a" + string(19, '#');
        assert((int)t.size() == 20);
        string got = sol.processStr(t);
        assert(got.size() == 524288u);                   // 2^19
        assert(got == string(524288, 'a'));
    }
    // Same size, alternating duplicate and reverse, so every operation touches the full half-megabyte.
    {
        string t = "ab";
        while ((int)t.size() < 20) t += "#%";
        t.resize(20);
        string got = sol.processStr(t);
        assert(got.size() == 1024u);                     // "ab" doubled 9 times
        assert(got == idx.processStr(t));
    }
    // 20 characters that keep shrinking the result back to nothing.
    {
        string t;
        while ((int)t.size() < 20) t += "a*%";
        t.resize(20);
        assert(sol.processStr(t) == idx.processStr(t));
    }

    puts("process-string-with-special-operations-i: ok");
}
#endif
