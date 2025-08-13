// design-add-and-search-words-data-structure | LC 211 | Medium | https://leetcode.com/problems/design-add-and-search-words-data-structure/
// Approaches: 1) trie + DFS that branches on '.'  <- primary  2) bucket words by length, scan and match
// addWord takes lowercase a-z only; search may contain '.', which matches any single letter.
// Word length <= 25, at most 2 dots per search, up to 1e4 calls.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: trie, DFS with branching on '.'. add O(len); search O(len) with no dots,
// worst case O(26^d * len) with d dots, and d <= 2 by constraint. PRIMARY.
// The dot is the whole problem: a plain trie walk is a single path, a dot forks into every child,
// so the walk becomes a recursion that must return true if ANY branch reaches a terminal node.
class WordDictionary {
    struct Node {
        array<Node*, 26> next{};
        bool word = false;
    };
    deque<Node> pool;
    Node* root;

    Node* newNode() { pool.emplace_back(); return &pool.back(); }

    bool dfs(const Node* cur, const string& w, int i) const {
        if (i == (int)w.size()) return cur->word;
        if (w[i] != '.') {
            const Node* nxt = cur->next[w[i] - 'a'];
            return nxt && dfs(nxt, w, i + 1);
        }
        for (const Node* nxt : cur->next)          // '.': try every existing child
            if (nxt && dfs(nxt, w, i + 1)) return true;
        return false;
    }

public:
    WordDictionary() { pool.emplace_back(); root = &pool.back(); }

    void addWord(string word) {
        Node* cur = root;
        for (char c : word) {
            Node*& child = cur->next[c - 'a'];
            if (!child) child = newNode();
            cur = child;
        }
        cur->word = true;
    }

    bool search(string word) { return dfs(root, word, 0); }
};

// ===== Approach 2: bucket by length, linear scan. add O(1), search O(k * len) over the k words of
// that length. Fine for 1e4 calls, and it is the baseline the trie improves on: it re-reads whole
// words that share a prefix instead of sharing the walk.
class WordDictionaryScan {
    unordered_map<int, vector<string>> byLen;

public:
    WordDictionaryScan() {}

    void addWord(string word) { byLen[(int)word.size()].push_back(word); }

    bool search(string word) {
        auto it = byLen.find((int)word.size());
        if (it == byLen.end()) return false;
        for (const string& w : it->second) {
            bool ok = true;
            for (int i = 0; i < (int)w.size(); ++i)
                if (word[i] != '.' && word[i] != w[i]) { ok = false; break; }
            if (ok) return true;
        }
        return false;
    }
};
