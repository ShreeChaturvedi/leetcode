// word-ladder-ii | LC 126 | Hard | https://leetcode.com/problems/word-ladder-ii/
// Approaches: 1) layered BFS building a parent DAG, then backtrack the DAG  <- primary
//             2) reverse BFS from endWord for distances, then forward DFS down the gradient
// LC 127 asks only for the length of a shortest ladder, so a plain BFS with "erase on first visit"
// is enough there. Here every shortest sequence must come out, and that one line breaks: the first
// visitor of a word is not its only shortest predecessor. What changes:
//
//   - Words must be removed from the dictionary ONE WHOLE LAYER AT A TIME, at the start of the
//     layer, never the moment a word is first seen. Inside a layer, several different words can all
//     be legitimate parents of the same next-layer word and every one of them has to be recorded.
//     Erasing eagerly keeps only whichever parent the iteration happened to reach first.
//   - Removing the layer is still mandatory. Skip it and you get same-layer and backward edges,
//     which produce non-shortest sequences and, with a naive backtrack, infinite recursion.
//   - BFS stops at the END of the layer that first contains endWord, not the instant endWord is
//     seen. Stopping early loses the parents recorded later in the same layer.
//
// Then the answer is every source-to-sink path in the parent DAG, which is what the backtracking
// pass enumerates. The statement's "sum of all shortest transformation sequences does not exceed
// 10^5" is what makes explicit enumeration affordable: the DAG can have exponentially many paths in
// general, and this bound is the promise that it does not here.
//
// endWord must be in wordList (sample 2); beginWord need not be, and may or may not appear in it.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: layered BFS + parent DAG + backtrack. PRIMARY.
// Time O(N * L * 26) for the BFS plus O(total output) for the enumeration. Space O(N * L).
// Neighbours come from mutating each of the L positions to each of 26 letters and probing the hash
// set, not from comparing all pairs of words.
class Solution {
public:
    vector<vector<string>> findLadders(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> dict(wordList.begin(), wordList.end());
        vector<vector<string>> res;
        if (!dict.count(endWord)) return res;          // no ladder can end anywhere else

        unordered_map<string, vector<string>> parents;
        unordered_set<string> cur{beginWord};
        bool found = false;
        while (!cur.empty() && !found) {
            for (const string& w : cur) dict.erase(w); // retire the whole layer, then expand it
            unordered_set<string> nxt;
            for (const string& w : cur) {
                string t = w;
                for (size_t i = 0; i < t.size(); ++i) {
                    char old = t[i];
                    for (char c = 'a'; c <= 'z'; ++c) {
                        if (c == old) continue;
                        t[i] = c;
                        if (!dict.count(t)) continue;
                        nxt.insert(t);
                        parents[t].push_back(w);       // every parent in this layer, not just one
                        if (t == endWord) found = true;
                    }
                    t[i] = old;
                }
            }
            cur.swap(nxt);
        }
        if (!found) return res;

        vector<string> path{endWord};
        backtrack(endWord, beginWord, parents, path, res);
        return res;
    }

private:
    void backtrack(const string& w, const string& beginWord,
                   const unordered_map<string, vector<string>>& parents,
                   vector<string>& path, vector<vector<string>>& res) {
        if (w == beginWord) {
            res.emplace_back(path.rbegin(), path.rend());   // built end-first, so reverse it
            return;
        }
        auto it = parents.find(w);
        if (it == parents.end()) return;
        for (const string& p : it->second) {
            path.push_back(p);
            backtrack(path.back(), beginWord, parents, path, res);
            path.pop_back();
        }
    }
};

// ===== Approach 2: reverse BFS for distances, then a forward DFS down the gradient.
// Time O(N * L * 26 + total output), Space O(N * L). No parent lists at all.
// BFS out of endWord over the dictionary gives d[w] = edges from w to endWord. A word sequence is a
// shortest ladder exactly when d drops by 1 at every step, because adjacent words differ in d by at
// most 1 and the total drop is fixed. So the DFS from beginWord only ever follows neighbours with
// d == d[current] - 1, and every branch it enters is guaranteed to reach endWord: no dead ends, so
// the enumeration cost is proportional to the output. This is the version to reach for when the DAG
// is wide, since it never materialises the parent lists.
class SolutionReverseBFS {
public:
    vector<vector<string>> findLadders(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> dict(wordList.begin(), wordList.end());
        vector<vector<string>> res;
        if (!dict.count(endWord)) return res;
        dict.insert(beginWord);

        unordered_map<string, int> d{{endWord, 0}};
        queue<string> q;
        q.push(endWord);
        while (!q.empty()) {
            string w = q.front();
            q.pop();
            int nd = d[w] + 1;
            string t = w;
            for (size_t i = 0; i < t.size(); ++i) {
                char old = t[i];
                for (char c = 'a'; c <= 'z'; ++c) {
                    if (c == old) continue;
                    t[i] = c;
                    if (dict.count(t) && !d.count(t)) { d[t] = nd; q.push(t); }
                }
                t[i] = old;
            }
        }
        if (!d.count(beginWord)) return res;

        vector<string> path{beginWord};
        dfs(beginWord, endWord, d, path, res);
        return res;
    }

private:
    void dfs(string w, const string& endWord, const unordered_map<string, int>& d,
             vector<string>& path, vector<vector<string>>& res) {
        if (w == endWord) { res.push_back(path); return; }
        int need = d.at(w) - 1;
        string t = w;
        for (size_t i = 0; i < t.size(); ++i) {
            char old = t[i];
            for (char c = 'a'; c <= 'z'; ++c) {
                if (c == old) continue;
                t[i] = c;
                auto it = d.find(t);
                if (it == d.end() || it->second != need) continue;
                path.push_back(t);
                dfs(t, endWord, d, path, res);
                path.pop_back();
            }
            t[i] = old;
        }
    }
};

#ifndef LEETCODE_SUBMIT
static vector<vector<string>> norm(vector<vector<string>> v) {
    sort(v.begin(), v.end());
    return v;
}

// Oracle: enumerate every simple path from beginWord to endWord by brute DFS, then keep the
// shortest ones. Exponential; tiny dictionaries only. A shortest ladder never repeats a word, so
// restricting to simple paths loses nothing.
static void allPaths(const string& cur, const string& endWord, const vector<string>& words,
                     vector<char>& used, vector<string>& path, vector<vector<string>>& out) {
    if (cur == endWord) { out.push_back(path); return; }
    for (size_t k = 0; k < words.size(); ++k) {
        if (used[k]) continue;
        const string& w = words[k];
        int diff = 0;
        for (size_t i = 0; i < w.size(); ++i) diff += w[i] != cur[i];
        if (diff != 1) continue;
        used[k] = 1;
        path.push_back(w);
        allPaths(w, endWord, words, used, path, out);
        path.pop_back();
        used[k] = 0;
    }
}
static vector<vector<string>> bruteforce(string beginWord, string endWord, vector<string> wordList) {
    vector<string> words;
    for (const string& w : wordList) if (w != beginWord) words.push_back(w);
    vector<char> used(words.size(), 0);
    vector<string> path{beginWord};
    vector<vector<string>> all;
    allPaths(beginWord, endWord, words, used, path, all);
    if (all.empty()) return {};
    size_t best = SIZE_MAX;
    for (const auto& p : all) best = min(best, p.size());
    vector<vector<string>> out;
    for (auto& p : all) if (p.size() == best) out.push_back(p);
    return out;
}

static void check(string beginWord, string endWord, vector<string> wordList,
                  vector<vector<string>> want) {
    auto a = wordList, b = wordList;
    assert(norm(Solution().findLadders(beginWord, endWord, a)) == norm(want));
    assert(norm(SolutionReverseBFS().findLadders(beginWord, endWord, b)) == norm(want));
}

// Polynomial validator for inputs too large to enumerate by brute force. Independently computes
// the shortest ladder length and the NUMBER of shortest ladders by a layer DP over an explicitly
// built adjacency list, then checks the returned sequences against both plus a well-formedness pass.
static void validate(const string& beginWord, const string& endWord, vector<string> wordList,
                     const vector<vector<string>>& res) {
    vector<string> ws{beginWord};
    for (const string& w : wordList) if (w != beginWord) ws.push_back(w);
    int m = (int)ws.size();
    unordered_map<string, int> id;
    for (int i = 0; i < m; ++i) id[ws[i]] = i;
    vector<vector<int>> adj(m);
    for (int i = 0; i < m; ++i)
        for (int j = i + 1; j < m; ++j) {
            int diff = 0;
            for (size_t k = 0; k < ws[i].size(); ++k) diff += ws[i][k] != ws[j][k];
            if (diff == 1) { adj[i].push_back(j); adj[j].push_back(i); }
        }
    vector<int> dist(m, -1);
    vector<long long> ways(m, 0);
    vector<int> order;
    dist[0] = 0;
    ways[0] = 1;
    queue<int> q;
    q.push(0);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);
        for (int v : adj[u]) if (dist[v] < 0) { dist[v] = dist[u] + 1; q.push(v); }
    }
    for (int u : order)
        for (int v : adj[u]) if (dist[v] == dist[u] + 1) ways[v] += ways[u];

    if (!id.count(endWord) || dist[id[endWord]] < 0) { assert(res.empty()); return; }
    int e = id[endWord];
    assert((long long)res.size() == ways[e]);
    for (const auto& p : res) {
        assert((int)p.size() == dist[e] + 1);
        assert(p.front() == beginWord && p.back() == endWord);
        for (size_t i = 1; i < p.size(); ++i) {
            assert(id.count(p[i]));
            int diff = 0;
            for (size_t k = 0; k < p[i].size(); ++k) diff += p[i][k] != p[i - 1][k];
            assert(diff == 1);
        }
    }
    auto s = norm(res);
    assert(unique(s.begin(), s.end()) == s.end());      // no duplicate sequences
}

static void checkBoth(string beginWord, string endWord, vector<string> wordList) {
    auto a = wordList, b = wordList;
    auto r1 = Solution().findLadders(beginWord, endWord, a);
    auto r2 = SolutionReverseBFS().findLadders(beginWord, endWord, b);
    assert(norm(r1) == norm(r2));
    validate(beginWord, endWord, wordList, r1);
}

int main() {
    check("hit", "cog", {"hot", "dot", "dog", "lot", "log", "cog"},
          {{"hit", "hot", "dot", "dog", "cog"}, {"hit", "hot", "lot", "log", "cog"}});   // sample 1
    check("hit", "cog", {"hot", "dot", "dog", "lot", "log"}, {});                        // sample 2:
                                                                                        // endWord absent

    check("a", "c", {"a", "b", "c"}, {{"a", "c"}});      // L == 1, begin and end already adjacent,
                                                         // and "b" must NOT appear: it is not shorter
    check("hot", "dog", {"hot", "dog"}, {});             // no bridge word, disconnected
    check("hot", "dog", {"hot", "dot", "dog"}, {{"hot", "dot", "dog"}});
    check("red", "tax", {"ted", "tex", "red", "tax", "tad", "den", "rex", "pee"},
          {{"red", "ted", "tad", "tax"}, {"red", "ted", "tex", "tax"},
           {"red", "rex", "tex", "tax"}});               // three sequences, one word has 2 parents
    checkBoth("qa", "sq",
          {"si", "go", "se", "cm", "so", "ph", "mt", "db", "mb", "sb", "kr", "ln", "tm", "le", "av",
           "sm", "ar", "ci", "ca", "br", "ti", "ba", "to", "ra", "fa", "yo", "ow", "sn", "ya", "cr",
           "po", "fe", "ho", "ma", "re", "or", "rn", "au", "ur", "rh", "sr", "tc", "lt", "lo", "as",
           "fr", "nb", "yb", "if", "pb", "ge", "th", "pm", "rb", "sh", "co", "ga", "li", "ha", "hz",
           "no", "bi", "di", "hi", "qa", "pi", "os", "uh", "wm", "an", "me", "mo", "na", "la", "st",
           "er", "sc", "ne", "mn", "mi", "am", "ex", "pt", "io", "be", "fm", "ta", "tb", "ni", "mr",
           "pa", "he", "lr", "sq", "ye"});               // the classic wide-DAG regression case: 94
                                                         // words, far too many simple paths to
                                                         // enumerate, so it goes through validate()

    {   // random 3-letter dictionaries over {a,b,c} against the exhaustive simple-path oracle.
        // This is what catches an eager erase (drops parents) and a missing layer erase (emits
        // over-long or repeated-word sequences).
        mt19937 rng(126);
        vector<string> universe;
        for (char a = 'a'; a <= 'c'; ++a)
            for (char b = 'a'; b <= 'c'; ++b)
                for (char c = 'a'; c <= 'c'; ++c) universe.push_back(string{a, b, c});
        for (int trial = 0; trial < 800; ++trial) {
            vector<string> u = universe;
            shuffle(u.begin(), u.end(), rng);
            int k = 2 + (int)(rng() % 8);
            vector<string> list(u.begin(), u.begin() + k);
            string beginWord = u[k % u.size()];
            string endWord = list[rng() % list.size()];
            if (beginWord == endWord) continue;          // the statement forbids it
            check(beginWord, endWord, list, bruteforce(beginWord, endWord, list));
            checkBoth(beginWord, endWord, list);         // and the independent path-count DP agrees
        }
    }

    {   // the 5-bit hypercube over {a,b}: every one of the 5! = 120 orders of flipping the five
        // positions is a distinct shortest ladder, and the 'c'-bearing decoys must never appear.
        vector<string> list;
        for (int m = 0; m < 32; ++m) {
            string w(5, 'a');
            for (int b = 0; b < 5; ++b) if (m >> b & 1) w[b] = 'b';
            list.push_back(w);
        }
        for (int m = 0; m < 32 && (int)list.size() < 500; ++m) {   // decoys one flip off the cube
            string w(5, 'a');
            for (int b = 0; b < 5; ++b) if (m >> b & 1) w[b] = 'b';
            for (int p = 0; p < 5; ++p) { string x = w; x[p] = 'c'; list.push_back(x); }
        }
        auto a = list, b = list;
        auto r1 = Solution().findLadders("aaaaa", "bbbbb", a);
        auto r2 = SolutionReverseBFS().findLadders("aaaaa", "bbbbb", b);
        assert(r1.size() == 120);
        assert(norm(r1) == norm(r2));
        for (const auto& p : r1) {
            assert(p.size() == 6);
            assert(p.front() == "aaaaa" && p.back() == "bbbbb");
            for (const string& w : p) assert(w.find('c') == string::npos);
            for (size_t i = 1; i < p.size(); ++i) {
                int diff = 0;
                for (size_t j = 0; j < 5; ++j) diff += p[i][j] != p[i - 1][j];
                assert(diff == 1);
            }
        }
        assert(norm(r1).size() == 120);
        auto s = norm(r1);
        assert(unique(s.begin(), s.end()) == s.end());   // no duplicate sequences
    }

    {   // wordList at the stated limit of 500, 5-letter words, dense enough that the BFS actually
        // sweeps it: a long chain plus a pile of unrelated words.
        vector<string> list;
        for (int i = 0; i < 100; ++i) {                  // chain aaaaa -> baaaa -> ... via position 0
            string w(5, 'a');
            w[0] = char('a' + i % 26);
            w[1] = char('a' + i / 26);
            list.push_back(w);
        }
        mt19937 rng(500);
        while ((int)list.size() < 500) {
            string w(5, 'a');
            for (char& c : w) c = char('n' + rng() % 13);
            list.push_back(w);
        }
        auto a = list, b = list;
        auto r1 = Solution().findLadders("aaaaa", "baaaa", a);
        auto r2 = SolutionReverseBFS().findLadders("aaaaa", "baaaa", b);
        assert(norm(r1) == norm(r2));
        assert(r1.size() == 1 && r1[0].size() == 2);
    }
    puts("word-ladder-ii: ok");
}
#endif
