// alien-dictionary | LC 269 | Hard | https://leetcode.com/problems/alien-dictionary/
// PREMIUM: the statement below was reconstructed from mirrors (doocs/leetcode, leetcode.ca) and
// the NeetCode twin "foreign-dictionary", which renames the method to foreignDictionary().
//   Given `words`, claimed to be sorted lexicographically under an unknown ordering of the 26
//   lowercase letters, return any ordering consistent with that claim, or "" if none exists.
//   The result must contain every distinct letter that appears anywhere in `words`.
//   1 <= words.length <= 100, 1 <= words[i].length <= 100, lowercase English only.
// Approaches: 1) Kahn BFS topological sort  <- primary   2) DFS with colours (post-order + cycle detect)
// C++ only: it is a topological sort, identical everywhere.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: Kahn's algorithm (BFS topological sort). Time O(C + 26^2), Space O(26^2). PRIMARY.
// C = total characters in words. Two things people get wrong, both tested below:
//   1. Only ADJACENT word pairs carry information, and only their FIRST differing character.
//      words[i] < words[i+1] says nothing about characters after that position.
//   2. If words[i+1] is a proper prefix of words[i] (["abc","ab"]) the input is impossible:
//      a prefix always sorts first. Return "" without looking at any edge.
// Isolated letters (in no constraint) still belong in the answer, so seed in-degree 0 for every
// letter that appears at all. A leftover node means a cycle, so the answer is "".
class Solution {
public:
    string alienOrder(vector<string>& words) {
        bool seen[26] = {};
        for (const string& w : words)
            for (char c : w) seen[c - 'a'] = true;

        bool edge[26][26] = {};                 // adjacency matrix dedups parallel edges for free
        int indeg[26] = {};
        for (size_t i = 0; i + 1 < words.size(); ++i) {
            const string &a = words[i], &b = words[i + 1];
            size_t j = 0, lim = min(a.size(), b.size());
            while (j < lim && a[j] == b[j]) ++j;
            if (j == lim) {
                if (a.size() > b.size()) return "";      // b is a proper prefix of a: impossible
                continue;                                // a is a prefix of b: consistent, no edge
            }
            int u = a[j] - 'a', v = b[j] - 'a';
            if (!edge[u][v]) { edge[u][v] = true; ++indeg[v]; }
        }

        queue<int> q;
        int total = 0;
        for (int c = 0; c < 26; ++c)
            if (seen[c]) { ++total; if (indeg[c] == 0) q.push(c); }

        string order;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            order += char('a' + u);
            for (int v = 0; v < 26; ++v)
                if (edge[u][v] && --indeg[v] == 0) q.push(v);
        }
        return (int)order.size() == total ? order : "";  // short means a cycle swallowed the rest
    }
};

// ===== Approach 2: DFS post-order with three-colour cycle detection. Same complexity.
// Kept because it is the other half of the topological-sort vocabulary: emit a node AFTER its
// successors, then reverse. White/grey/black distinguishes "not visited" from "on the current
// stack" (a grey hit is a back edge, i.e. a cycle) from "finished".
class SolutionDFS {
public:
    string alienOrder(vector<string>& words) {
        bool seen[26] = {}, edge[26][26] = {};
        for (const string& w : words)
            for (char c : w) seen[c - 'a'] = true;
        for (size_t i = 0; i + 1 < words.size(); ++i) {
            const string &a = words[i], &b = words[i + 1];
            size_t j = 0, lim = min(a.size(), b.size());
            while (j < lim && a[j] == b[j]) ++j;
            if (j == lim) { if (a.size() > b.size()) return ""; continue; }
            edge[a[j] - 'a'][b[j] - 'a'] = true;
        }

        vector<int> colour(26, 0);              // 0 white, 1 grey (on stack), 2 black (done)
        string rev;
        for (int c = 0; c < 26; ++c)
            if (seen[c] && colour[c] == 0 && !dfs(c, edge, seen, colour, rev)) return "";
        reverse(rev.begin(), rev.end());
        return rev;
    }

private:
    bool dfs(int u, bool edge[26][26], bool seen[26], vector<int>& colour, string& rev) {
        colour[u] = 1;
        for (int v = 0; v < 26; ++v) {
            if (!edge[u][v] || !seen[v]) continue;
            if (colour[v] == 1) return false;                       // back edge: cycle
            if (colour[v] == 0 && !dfs(v, edge, seen, colour, rev)) return false;
        }
        colour[u] = 2;
        rev += char('a' + u);                                       // post-order
        return true;
    }
};

#ifndef LEETCODE_SUBMIT
// "If there are multiple solutions, return any of them", so never compare against a fixed string.
// Instead check the two properties that define a correct answer:
//   (a) `order` is a permutation of exactly the letters appearing in `words`;
//   (b) `words` is non-decreasing when compared under `order`.
static bool validOrder(const vector<string>& words, const string& order) {
    set<char> letters, inOrder(order.begin(), order.end());
    for (const string& w : words) letters.insert(w.begin(), w.end());
    if (inOrder.size() != order.size()) return false;      // no repeats
    if (inOrder != letters) return false;

    int rank[26];
    fill(begin(rank), end(rank), -1);
    for (int i = 0; i < (int)order.size(); ++i) rank[order[i] - 'a'] = i;

    for (size_t i = 0; i + 1 < words.size(); ++i) {
        const string &a = words[i], &b = words[i + 1];
        size_t j = 0, lim = min(a.size(), b.size());
        while (j < lim && a[j] == b[j]) ++j;
        if (j == lim) { if (a.size() > b.size()) return false; continue; }
        if (rank[a[j] - 'a'] > rank[b[j] - 'a']) return false;
    }
    return true;
}
static void checkOk(vector<string> words) {
    string a = Solution().alienOrder(words), b = SolutionDFS().alienOrder(words);
    assert(!a.empty() && validOrder(words, a));
    assert(!b.empty() && validOrder(words, b));
}
static void checkImpossible(vector<string> words) {
    assert(Solution().alienOrder(words).empty());
    assert(SolutionDFS().alienOrder(words).empty());
}
int main() {
    checkOk({"wrt", "wrf", "er", "ett", "rftt"});    // sample 1 (the reference answer is "wertf")
    { vector<string> w{"wrt", "wrf", "er", "ett", "rftt"};
      assert(Solution().alienOrder(w) == "wertf"); } // this instance happens to be fully determined
    checkOk({"z", "x"});                             // sample 2
    checkImpossible({"z", "x", "z"});                // sample 3: z < x and x < z is a cycle
    checkImpossible({"abc", "ab"});                  // the prefix rule: a prefix cannot sort later
    checkOk({"ab", "abc"});                          // the legal direction of the same shape
    checkOk({"a"});                                  // single word, no constraints at all
    checkOk({"z", "z"});                             // duplicate words: no edge, no contradiction
    checkOk({"ac", "ab", "zc", "zb"});               // c < b stated twice; parallel edges must not
                                                     // double-count in-degree
    {                                                // isolated letters must still appear: 'q' and
        vector<string> w{"aq", "ba"};                // 'b' are in no constraint from position 0
        string o = Solution().alienOrder(w);
        assert(validOrder(w, o) && o.size() == 4);   // a, q, b all present -> 3... plus none other
    }
    {                                                // 26 letters, a total order, forced answer
        vector<string> w;
        for (int i = 0; i < 26; ++i) w.push_back(string(1, char('z' - i)));
        string want = "zyxwvutsrqponmlkjihgfedcba";
        assert(Solution().alienOrder(w) == want);
        assert(SolutionDFS().alienOrder(w) == want);
    }
    {                                                // limits: 100 words of length 100.
        vector<string> w;                            // shared 99-char prefix, last char increasing
        string base(99, 'a');
        for (int i = 0; i < 26; ++i) w.push_back(base + char('a' + i));
        checkOk(w);
        assert(Solution().alienOrder(w).size() == 26);
    }
    checkImpossible({"ab", "ba", "ab"});             // a<b then b<a: two-node cycle
    puts("alien-dictionary: ok");
}
#endif
