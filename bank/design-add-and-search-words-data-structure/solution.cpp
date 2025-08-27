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

#ifndef LEETCODE_SUBMIT
template <class T>
static void runAll() {
    {   // the exact sequence from the problem statement
        T d;                                  // ["WordDictionary","addWord" x3,"search" x4]
        d.addWord("bad");                     // [[],["bad"],["dad"],["mad"],["pad"],["bad"],[".ad"],["b.."]]
        d.addWord("dad");                     // -> [null,null,null,null,false,true,true,true]
        d.addWord("mad");
        assert(d.search("pad") == false);
        assert(d.search("bad") == true);
        assert(d.search(".ad") == true);
        assert(d.search("b..") == true);
    }
    {   // wildcards that must FAIL: right letters, wrong length; dot over a missing branch
        T d;
        d.addWord("bad");
        assert(!d.search("ba"));              // prefix only, no word ends there
        assert(!d.search("bad."));            // longer than anything stored
        assert(!d.search("...."));
        assert(d.search("..."));
        assert(d.search("b.d"));
        assert(!d.search("b.e"));
    }
    {   // all-dots and leading-dot on a set sharing no first letter, plus prefix-of-a-word
        T d;
        d.addWord("a");
        d.addWord("ab");
        assert(d.search("a") && d.search("ab"));
        assert(d.search(".") && d.search(".."));
        assert(!d.search("..."));
        assert(d.search("a.") && !d.search(".c"));
    }
    {   // duplicate adds, and a word whose path exists only as a prefix of a longer word
        T d;
        d.addWord("apple");
        d.addWord("apple");
        assert(d.search("apple"));
        assert(!d.search("appl"));            // interior node is not a word
        assert(d.search("appl."));            // the dot lands on the terminal 'e'
        assert(!d.search("appl.e"));          // 6 chars, nothing that long exists
        assert(d.search("app.e"));
        assert(d.search("....."));
    }
    {   // stress: 10000 words of length 25, two dots (the stated maximum) on every query path
        T d;
        vector<string> words;
        for (int i = 0; i < 10000; ++i) {
            string w(25, 'a');
            for (int k = 0, v = i; k < 4; ++k, v /= 26) w[24 - k] = char('a' + v % 26);
            words.push_back(w);
            d.addWord(w);
        }
        for (int i = 0; i < 10000; i += 97) {
            string q = words[i];
            q[0] = '.'; q[12] = '.';          // two dots, the constraint's worst case
            assert(d.search(q));
        }
        string miss(25, 'z');
        assert(!d.search(miss));
        miss[3] = '.';
        assert(!d.search(miss));
    }
}

int main() {
    runAll<WordDictionary>();
    runAll<WordDictionaryScan>();
    puts("design-add-and-search-words-data-structure: ok");
}
#endif
