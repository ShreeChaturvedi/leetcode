// reorganize-string | LC 767 | Medium | https://leetcode.com/problems/reorganize-string/
// Approaches: 1) max-heap, pop the two most frequent O(n log 26)  2) count and interleave into
// even then odd slots O(n + 26 log 26)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: fill even indices first, then odd. Time O(n + 26 log 26), Space O(n). PRIMARY.
// Feasible iff maxCount <= (n + 1) / 2. Write the letters in descending count order into
// positions 0, 2, 4, ..., then 1, 3, 5, ...; two copies of the same letter always land at least
// two slots apart, and the only letter that could wrap from the even pass into the odd pass and
// touch itself is one with count > (n+1)/2, which the feasibility check already rejected.
// Starting with the MOST frequent letter is what makes that wrap safe.
class Solution {
public:
    string reorganizeString(string s) {
        int n = (int)s.size();
        array<int, 26> cnt{};
        for (char c : s) ++cnt[c - 'a'];

        array<int, 26> ord{};
        iota(ord.begin(), ord.end(), 0);
        sort(ord.begin(), ord.end(), [&](int a, int b) { return cnt[a] > cnt[b]; });

        if (cnt[ord[0]] > (n + 1) / 2) return "";       // too many of one letter, no arrangement exists

        string out(n, ' ');
        int pos = 0;                                     // 0,2,4,... then 1,3,5,...
        for (int idx : ord) {
            for (int k = 0; k < cnt[idx]; ++k) {
                out[pos] = char('a' + idx);
                pos += 2;
                if (pos >= n) pos = 1;                   // wrap to the odd slots
            }
        }
        return out;
    }
};

// ===== Approach 1: greedy max-heap. Time O(n log 26), Space O(26).
// Pop the two most frequent letters, emit one of each, push back what is left. Never emits the
// same letter twice in a row because the second pop is a different letter by construction.
class SolutionHeap {
public:
    string reorganizeString(string s) {
        array<int, 26> cnt{};
        for (char c : s) ++cnt[c - 'a'];
        priority_queue<pair<int, char>> pq;              // (count, letter), count first
        for (int i = 0; i < 26; ++i) if (cnt[i]) pq.push({cnt[i], char('a' + i)});

        string out;
        while (pq.size() >= 2) {
            auto [c1, a] = pq.top(); pq.pop();
            auto [c2, b] = pq.top(); pq.pop();
            out += a; out += b;
            if (--c1) pq.push({c1, a});
            if (--c2) pq.push({c2, b});
        }
        if (!pq.empty()) {
            auto [c, a] = pq.top();
            if (c > 1) return "";                        // more than one leftover copy: unavoidable pair
            out += a;
        }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
// The judge accepts ANY valid rearrangement, so assert the properties, not a fixed string.
static void ok(const string& s) {
    for (auto got : {Solution().reorganizeString(s), SolutionHeap().reorganizeString(s)}) {
        assert(!got.empty());
        string a = s, b = got;
        sort(a.begin(), a.end());
        sort(b.begin(), b.end());
        assert(a == b);                                  // same multiset of letters
        for (size_t i = 1; i < got.size(); ++i)
            assert(got[i] != got[i - 1]);                // no two adjacent equal
    }
}
static void impossible(const string& s) {
    assert(Solution().reorganizeString(s).empty());
    assert(SolutionHeap().reorganizeString(s).empty());
}

int main() {
    ok("aab");                                           // sample 1
    impossible("aaab");                                  // sample 2
    ok("a");                                             // n = 1 at the lower limit
    impossible("aa");                                    // two of one letter, nothing to separate them
    ok("ab");
    ok("aabb");
    ok("vvvlo");                                         // max count exactly (n+1)/2 on odd n
    ok("aaabc");                                         // 3 a's in n=5: exactly the feasibility edge
    impossible("aaaabc");                                // 4 a's in n=6: one over the edge
    ok("abcdefghijklmnopqrstuvwxyz");                    // all 26 distinct

    mt19937 rng(13);                                     // random strings, both approaches
    for (int t = 0; t < 4000; ++t) {
        int n = 1 + (int)(rng() % 12);
        int alpha = 1 + (int)(rng() % 4);
        string s;
        for (int i = 0; i < n; ++i) s += char('a' + rng() % alpha);
        array<int, 26> c{};
        for (char ch : s) ++c[ch - 'a'];
        bool feasible = *max_element(c.begin(), c.end()) <= (n + 1) / 2;
        if (feasible) ok(s); else impossible(s);
    }

    {                                                    // n = 500 at the stated limit
        string s(250, 'a');                              // 250 a's plus 250 others: exactly feasible
        for (int i = 0; i < 250; ++i) s += char('b' + i % 25);
        ok(s);
        string bad(251, 'a');                            // 251 a's in 500: one too many
        bad += string(249, 'b');
        impossible(bad);
    }
    puts("reorganize-string: ok");
}
#endif
