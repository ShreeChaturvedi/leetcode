// maximize-active-section-with-trade-ii | LC 3501 | Hard | https://leetcode.com/problems/maximize-active-section-with-trade-ii/
// Approaches: 1) run decomposition + sparse table range max, with the two clipped runs handled by
//                hand. O(n log n) build, O(1) per query  <- primary
//             2) rebuild t = '1' + s[l..r] + '1' and scan it, O(n) per query. The derivation and
//                the test oracle.
//
// Part I (LC 3499) is this problem with a single query covering all of s. Its lesson carries over
// unchanged: blanking a '1'-run of length m that has zero-runs a and b beside it costs m ones and
// then refills a + m + b, so the GAIN IS EXACTLY a + b and the length of the traded block is
// irrelevant. The '1' pads exist only so the refilled zero block is always "surrounded by '1's",
// even at the ends; they never count toward the answer.
//
// Two things about this version specifically.
//
//   - The count returned is the number of active sections in ALL of s, not in the substring. Only
//     the TRADE is confined to s[l..r]. So the answer is ones(s) + bestGain(l, r), and ones(s) is a
//     single constant computed once. Example 3 query [1,5] is 6 = ones("1000100") + 4; scoring the
//     substring instead gives 5.
//   - The substring clips the two runs it lands in. Take the global run decomposition and let p be
//     the run holding l and q the run holding r. A '1'-run is tradable only if it has a '0'-run on
//     BOTH sides inside the window, so the candidates are exactly the '1'-runs with index in
//     [p+1, q-1] (a '1'-run at p or at q touches a pad and is never surrounded), and that splits
//     three ways:
//       i in [p+2, q-2]: both neighbours are whole runs, gain = len[i-1] + len[i+1]. Precompute
//                        that per run and answer with a range maximum.
//       i == p+1:        only if run p is a '0'-run. Its left neighbour is clipped to end[p]-l+1.
//       i == q-1:        only if run q is a '0'-run. Its right neighbour is clipped to r-start[q]+1.
//     Those three ranges tile [p+1, q-1] exactly, and when q < p+2 there is no candidate at all, so
//     the answer is just ones(s).
//
// Using the unclipped len[] at a boundary (example 3 query [1,5] -> 7 instead of 6), taking a plain
// range max over [p, q] with no containment rule (example 3 query [0,4] -> 7 instead of 2), and
// dropping the two boundary candidates (example 2 query [0,3] -> 1 instead of 4) are all separated
// by the official examples, so none of them needs a hand-built counterexample here.
//
// Sparse table rather than the tagged segment tree: ansSeg never changes after it is built, so an
// immutable O(m log m) structure with O(1) queries strictly beats an O(log m) segment tree.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: runs + sparse table. Time O(n log n + q), Space O(n log n). PRIMARY.
class Solution {
public:
    vector<int> maxActiveSectionsAfterTrade(string s, vector<vector<int>>& queries) {
        int n = (int)s.size();
        vector<int> id(n), st, en, ln;
        string ch;
        for (int i = 0; i < n;) {
            int j = i;
            while (j < n && s[j] == s[i]) ++j;
            for (int k = i; k < j; ++k) id[k] = (int)st.size();
            st.push_back(i);
            en.push_back(j - 1);
            ln.push_back(j - i);
            ch.push_back(s[i]);
            i = j;
        }
        int m = (int)st.size();
        int ones = (int)count(s.begin(), s.end(), '1');

        // Per-run gain when the run and both of its neighbours sit entirely inside the window.
        vector<int> seg(m, 0);
        for (int i = 1; i + 1 < m; ++i)
            if (ch[i] == '1') seg[i] = ln[i - 1] + ln[i + 1];

        int LOG = 1;
        while ((1 << LOG) <= m) ++LOG;
        vector<vector<int>> sp(LOG, vector<int>(m, 0));
        sp[0] = seg;
        for (int b = 1; b < LOG; ++b)
            for (int i = 0; i + (1 << b) <= m; ++i)
                sp[b][i] = max(sp[b - 1][i], sp[b - 1][i + (1 << (b - 1))]);
        vector<int> lg(m + 1, 0);
        for (int i = 2; i <= m; ++i) lg[i] = lg[i / 2] + 1;

        vector<int> ans;
        ans.reserve(queries.size());
        for (const auto& qr : queries) {
            int l = qr[0], r = qr[1];
            int p = id[l], q = id[r];
            if (q < p + 2) { ans.push_back(ones); continue; }   // no run is fully surrounded

            int best = 0;
            if (p + 2 <= q - 2) {                               // whole-run candidates
                int a = p + 2, b = q - 2, k = lg[b - a + 1];
                best = max(sp[k][a], sp[k][b - (1 << k) + 1]);
            }
            if (ch[p] == '0') {                                 // candidate run p+1
                int left = en[p] - l + 1;                       // run p clipped at l
                int j = p + 2;
                int right = (j == q) ? (r - st[q] + 1) : ln[j];
                best = max(best, left + right);
            }
            if (ch[q] == '0') {                                 // candidate run q-1
                int right = r - st[q] + 1;                      // run q clipped at r
                int j = q - 2;
                int left = (j == p) ? (en[p] - l + 1) : ln[j];
                best = max(best, left + right);
            }
            ans.push_back(ones + best);
        }
        return ans;
    }
};

// ===== Approach 2: rebuild the augmented substring per query and scan it. Time O(n) per query.
// The literal reading of the statement, and the reference the fast version is checked against.
class SolutionScan {
public:
    vector<int> maxActiveSectionsAfterTrade(string s, vector<vector<int>>& queries) {
        int ones = (int)count(s.begin(), s.end(), '1');
        vector<int> ans;
        ans.reserve(queries.size());
        for (const auto& qr : queries) {
            string t = "1" + s.substr(qr[0], qr[1] - qr[0] + 1) + "1";
            vector<pair<char, int>> runs;
            for (size_t i = 0; i < t.size();) {
                size_t j = i;
                while (j < t.size() && t[j] == t[i]) ++j;
                runs.push_back({t[i], int(j - i)});
                i = j;
            }
            int best = 0;
            for (size_t k = 1; k + 1 < runs.size(); ++k)
                if (runs[k].first == '1' && runs[k - 1].first == '0' && runs[k + 1].first == '0')
                    best = max(best, runs[k - 1].second + runs[k + 1].second);
            ans.push_back(ones + best);
        }
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(string s, vector<vector<int>> queries, vector<int> want) {
    assert(Solution().maxActiveSectionsAfterTrade(s, queries) == want);
    assert(SolutionScan().maxActiveSectionsAfterTrade(s, queries) == want);
}
int main() {
    check("01", {{0, 1}}, {1});                                            // sample 1
    check("0100", {{0, 3}, {0, 2}, {1, 3}, {2, 3}}, {4, 3, 1, 1});         // sample 2
    check("1000100", {{1, 5}, {0, 6}, {0, 4}}, {6, 7, 2});                 // sample 3: the query that
                                                                           // punishes an unclipped
                                                                           // boundary run
    check("01010", {{0, 3}, {1, 4}, {1, 3}}, {4, 4, 2});                   // sample 4

    check("0", {{0, 0}}, {0});                                             // n == 1
    check("1", {{0, 0}}, {1});
    check("1111", {{0, 3}, {1, 2}}, {4, 4});                               // no zeros anywhere
    check("0000", {{0, 3}, {0, 0}}, {0, 0});                               // no '1'-run to blank
    check("101", {{0, 2}}, {2});                                           // both '1'-runs touch a pad
    check("00100", {{0, 4}, {1, 3}, {2, 2}}, {5, 3, 1});                   // clipping on both sides
    check("0011000", {{0, 6}, {1, 5}, {2, 4}}, {7, 5, 2});                 // the traded block is 2 long

    {   // exhaustive: every binary string up to length 12, every query, against the scan oracle
        for (int n = 1; n <= 12; ++n)
            for (int mask = 0; mask < (1 << n); ++mask) {
                string s(n, '0');
                for (int b = 0; b < n; ++b) if (mask >> b & 1) s[b] = '1';
                vector<vector<int>> qs;
                for (int l = 0; l < n; ++l)
                    for (int r = l; r < n; ++r) qs.push_back({l, r});
                auto want = SolutionScan().maxActiveSectionsAfterTrade(s, qs);
                assert(Solution().maxActiveSectionsAfterTrade(s, qs) == want);
            }
    }

    {   // longer random strings, random queries, still against the scan oracle
        mt19937 rng(3501);
        for (int trial = 0; trial < 300; ++trial) {
            int n = 1 + (int)(rng() % 200);
            string s(n, '0');
            int bias = 1 + (int)(rng() % 8);
            for (char& c : s) if ((int)(rng() % 10) < bias) c = '1';
            vector<vector<int>> qs;
            for (int i = 0; i < 60; ++i) {
                int l = rng() % n, r = rng() % n;
                if (l > r) swap(l, r);
                qs.push_back({l, r});
            }
            auto want = SolutionScan().maxActiveSectionsAfterTrade(s, qs);
            assert(Solution().maxActiveSectionsAfterTrade(s, qs) == want);
        }
    }

    {   // n and q both at the stated limit, 10^5. Alternating bits gives 10^5 runs, the worst case
        // for the sparse table, and a full-range query must match part I's answer for the string.
        const int n = 100000;
        string s(n, '0');
        for (int i = 1; i < n; i += 2) s[i] = '1';
        vector<vector<int>> qs;
        qs.reserve(100000);
        qs.push_back({0, n - 1});
        qs.push_back({0, 0});
        qs.push_back({0, 1});
        qs.push_back({0, 2});
        while ((int)qs.size() < 100000) {
            int l = (int)(qs.size() * 37 % n), r = (int)(qs.size() * 91 % n);
            if (l > r) swap(l, r);
            qs.push_back({l, r});
        }
        auto got = Solution().maxActiveSectionsAfterTrade(s, qs);
        assert(got.size() == 100000);
        assert(got[0] == 50000 + 2);      // ones = 50000, best gain 1 + 1
        assert(got[1] == 50000);          // single '0', nothing tradable
        assert(got[2] == 50000);          // "01": no '1'-run with zeros on both sides
        assert(got[3] == 50000 + 2);      // "010": the middle '1' merges the two zeros
    }

    {   // 10^5 zeros with one '1' in the middle: the full query fills everything reachable, and a
        // query clipped just inside must give a strictly smaller gain
        const int n = 100001;
        string s(n, '0');
        s[50000] = '1';
        vector<vector<int>> qs{{0, n - 1}, {1, n - 2}, {40000, 60000}, {50000, 50000}, {0, 50000}};
        auto want = SolutionScan().maxActiveSectionsAfterTrade(s, qs);
        assert(Solution().maxActiveSectionsAfterTrade(s, qs) == want);
        assert(want[0] == n);             // every section becomes active
        assert(want[1] == n - 2);
        assert(want[2] == 20001);
        assert(want[3] == 1);             // just the '1' itself, no zeros to merge
        assert(want[4] == 1);             // the '1' sits at the window edge, so it touches a pad
    }
    puts("maximize-active-section-with-trade-ii: ok");
}
#endif
