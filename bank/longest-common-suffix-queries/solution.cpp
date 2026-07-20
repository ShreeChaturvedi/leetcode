// longest-common-suffix-queries | LC 3093 | Hard | https://leetcode.com/problems/longest-common-suffix-queries/
// Approaches: 1) trie over reversed container words, best index cached at every node O(total length) <- primary
//             2) brute force pairwise suffix match O(Q * C * L), kept as the test oracle
// Constraints: up to 1e4 words per side, each up to 5e3 long, total length <= 5e5 on each side.
// Tie-break, in order: longest common suffix, then SHORTEST word, then SMALLEST index.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: trie of reversed words. Time O(sum |container| + sum |query|), Space O(26 * total). PRIMARY.
// A common suffix is a common prefix of the reversed strings, so reverse everything and the problem is
// "walk the query down the trie as far as it goes".
//
// The part that makes it O(1) per query instead of a search: every node stores the answer for the set of
// container words passing through it, updated during insertion. So `best[node]` is already the winner
// under (shortest, then earliest) among all words having that node's path as a suffix. Storing the index
// only at word ends and searching the subtree afterwards is what turns this into a TLE.
//
// Two consequences that the samples do exercise:
//   - The root holds the best over ALL words (the empty common suffix), which is the answer for a query
//     sharing nothing, like "xyz" in sample 1.
//   - Descending as deep as the trie allows is right even when a shorter word matched less: sample 2's
//     "acbfgh" answers 0 because "fgh" beats "gh", although word 2 is shorter.
// The tie-break comparison is strict on length, so an equal-length word never displaces an earlier one,
// which is exactly the "occurred earlier" rule.
class Solution {
public:
    vector<int> stringIndices(vector<string>& wordsContainer, vector<string>& wordsQuery) {
        // node 0 is the root; child[v][c] == 0 means absent, since no real node can be the root.
        // At most 5e5 nodes, so 5e5 * 26 * 4 bytes ~ 52 MB: reserve up front rather than let the vector
        // double and briefly hold 1.5x that.
        size_t total = 1;
        for (const string& w : wordsContainer) total += w.size();
        vector<array<int, 26>> child(1);
        child.reserve(total);
        child[0].fill(0);
        vector<int> best(1, -1);
        best.reserve(total);

        auto better = [&](int cand, int cur) {                 // cand strictly beats cur?
            if (cur < 0) return true;
            size_t lc = wordsContainer[cand].size(), lu = wordsContainer[cur].size();
            return lc < lu;                                    // shorter wins; equal keeps the earlier one
        };

        for (int i = 0; i < (int)wordsContainer.size(); ++i) {
            const string& w = wordsContainer[i];
            int node = 0;
            if (better(i, best[0])) best[0] = i;                // the empty suffix
            for (int p = (int)w.size() - 1; p >= 0; --p) {      // reversed walk
                int c = w[p] - 'a';
                if (!child[node][c]) {
                    child.push_back({});
                    child.back().fill(0);
                    best.push_back(-1);
                    child[node][c] = (int)child.size() - 1;
                }
                node = child[node][c];
                if (better(i, best[node])) best[node] = i;
            }
        }

        vector<int> ans;
        ans.reserve(wordsQuery.size());
        for (const string& q : wordsQuery) {
            int node = 0;
            for (int p = (int)q.size() - 1; p >= 0; --p) {
                int nxt = child[node][q[p] - 'a'];
                if (!nxt) break;                               // no container word shares a longer suffix
                node = nxt;
            }
            ans.push_back(best[node]);
        }
        return ans;
    }
};

// ===== Approach 2: compare every query against every container word. Time O(Q * C * L), Space O(1). Oracle.
class SolutionBrute {
public:
    vector<int> stringIndices(vector<string>& wordsContainer, vector<string>& wordsQuery) {
        vector<int> ans;
        for (const string& q : wordsQuery) {
            int bestIdx = -1, bestLen = -1;
            for (int i = 0; i < (int)wordsContainer.size(); ++i) {
                const string& w = wordsContainer[i];
                int k = 0;
                while (k < (int)w.size() && k < (int)q.size() && w[w.size() - 1 - k] == q[q.size() - 1 - k]) ++k;
                if (bestIdx < 0 || k > bestLen ||
                    (k == bestLen && w.size() < wordsContainer[bestIdx].size())) {
                    bestIdx = i;
                    bestLen = k;
                }
            }
            ans.push_back(bestIdx);
        }
        return ans;
    }
};

// ===== WRONG on purpose: keep the LAST word of the minimum length instead of the first (<= not <).
// Both official samples have a unique shortest word at every node, so neither one ever exercises the
// index tie-break and both still pass. The assert below uses two equal-length words sharing a suffix.
class SolutionTieWRONG {
public:
    vector<int> stringIndices(vector<string>& wordsContainer, vector<string>& wordsQuery) {
        vector<array<int, 26>> child(1);
        child[0].fill(0);
        vector<int> best(1, -1);
        auto better = [&](int cand, int cur) {
            return cur < 0 || wordsContainer[cand].size() <= wordsContainer[cur].size();   // <= is the bug
        };
        for (int i = 0; i < (int)wordsContainer.size(); ++i) {
            const string& w = wordsContainer[i];
            int node = 0;
            if (better(i, best[0])) best[0] = i;
            for (int p = (int)w.size() - 1; p >= 0; --p) {
                int c = w[p] - 'a';
                if (!child[node][c]) {
                    child.push_back({});
                    child.back().fill(0);
                    best.push_back(-1);
                    child[node][c] = (int)child.size() - 1;
                }
                node = child[node][c];
                if (better(i, best[node])) best[node] = i;
            }
        }
        vector<int> ans;
        for (const string& q : wordsQuery) {
            int node = 0;
            for (int p = (int)q.size() - 1; p >= 0; --p) {
                int nxt = child[node][q[p] - 'a'];
                if (!nxt) break;
                node = nxt;
            }
            ans.push_back(best[node]);
        }
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<string> c, vector<string> q, vector<int> want) {
    assert(Solution().stringIndices(c, q) == want);
    assert(SolutionBrute().stringIndices(c, q) == want);
}
int main() {
    check({"abcd", "bcd", "xbcd"}, {"cd", "bcd", "xyz"}, {1, 1, 1});                 // sample 1
    check({"abcdefgh", "poiuygh", "ghghgh"}, {"gh", "acbfgh", "acbfegh"}, {2, 0, 2}); // sample 2
    check({"a"}, {"a", "b"}, {0, 0});                                                // single word, match and miss
    check({"ab", "cb"}, {"b"}, {0});                                                 // equal length tie -> earliest
    check({"xyz", "abc", "bc"}, {"q"}, {2});                                         // no shared suffix -> globally shortest
    check({"abb", "bb"}, {"bb"}, {1});                                               // same suffix length, shorter word wins
    check({"aaa", "aa", "a"}, {"aaaa"}, {0});                                        // query longer than every word: depth beats length
    check({"abc", "bc", "c"}, {"abc"}, {0});                                         // the full match beats the shorter words
    check({"aa", "ab"}, {"ba"}, {0});                                                // only word 0 shares the final 'a'

    // the <= tie-break passes both official samples, then picks the later of two equal-length words
    {
        vector<string> c1{"abcd", "bcd", "xbcd"}, q1{"cd", "bcd", "xyz"};
        assert((Solution().stringIndices(c1, q1) == vector<int>{1, 1, 1}));
        assert((SolutionTieWRONG().stringIndices(c1, q1) == vector<int>{1, 1, 1}));
        vector<string> c2{"abcdefgh", "poiuygh", "ghghgh"}, q2{"gh", "acbfgh", "acbfegh"};
        assert((SolutionTieWRONG().stringIndices(c2, q2) == vector<int>{2, 0, 2}));
        vector<string> c3{"ab", "cb"}, q3{"b"};
        assert((SolutionTieWRONG().stringIndices(c3, q3) == vector<int>{1}));        // wrong, the answer is 0
    }

    {   // randomized agreement with the brute force over a 2-letter alphabet, so ties are everywhere
        mt19937 rng(20260727);
        for (int t = 0; t < 300; ++t) {
            vector<string> c(1 + rng() % 6), q(1 + rng() % 6);
            for (string& s : c) { s.resize(1 + rng() % 5); for (char& ch : s) ch = 'a' + (char)(rng() % 2); }
            for (string& s : q) { s.resize(1 + rng() % 5); for (char& ch : s) ch = 'a' + (char)(rng() % 2); }
            check(c, q, SolutionBrute().stringIndices(c, q));
        }
    }
    {   // the stated ceilings: 1e4 words and 1e4 queries, 5e5 characters on each side, all one long chain
        // of 'a' plus a distinguishing tail. The brute force would be 1e4 * 1e4 * 50 = 5e9, so trie only.
        const int N = 10000, L = 50;
        vector<string> c(N), q(N);
        for (int i = 0; i < N; ++i) {
            c[i] = string(L, 'a');
            c[i][0] = 'a' + (char)(i % 26);              // differs only at the far (prefix) end
            q[i] = string(L, 'a');
            q[i][0] = 'a' + (char)((i * 7) % 26);
        }
        vector<int> got = Solution().stringIndices(c, q);
        assert(got.size() == (size_t)N);
        // every word has the same length and the same 49-character suffix, so the deepest reachable node
        // is shared and the tie-break falls through to the earliest index whose first letter matches
        for (int i = 0; i < N; ++i) {
            int want = -1;
            for (int j = 0; j < N; ++j) if (c[j][0] == q[i][0]) { want = j; break; }
            assert(got[i] == want);
        }
    }
    {   // the memory-heaviest shape allowed: 5e5 characters of random text, so the trie branches at
        // almost every step and really does allocate ~5e5 nodes (~52 MB of children).
        mt19937 rng(99);
        const int N = 10000, L = 50;
        vector<string> c(N), q(N);
        for (int i = 0; i < N; ++i) {
            c[i].resize(L); for (char& ch : c[i]) ch = 'a' + (char)(rng() % 26);
            q[i].resize(L); for (char& ch : q[i]) ch = 'a' + (char)(rng() % 26);
        }
        vector<int> got = Solution().stringIndices(c, q);
        // random 50-character words almost never share even a 2-character suffix, so nearly every query
        // falls back to a shallow node; just assert every answer is a legal index
        for (int i : got) assert(i >= 0 && i < N);
    }
    {   // one 5e3-character word, the per-word length ceiling, matched against itself
        vector<string> c{string(5000, 'z')}, q{string(5000, 'z')};
        assert((Solution().stringIndices(c, q) == vector<int>{0}));
    }
    puts("longest-common-suffix-queries: ok");
}
#endif
