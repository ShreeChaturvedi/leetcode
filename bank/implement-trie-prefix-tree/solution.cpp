// implement-trie-prefix-tree | LC 208 | Medium | https://leetcode.com/problems/implement-trie-prefix-tree/
// Approaches: 1) 26-way array children  <- primary  2) hash-map children (sparse/large alphabet)
// Words are lowercase a-z, length 1..2000, up to 3e4 calls, so the fixed 26-slot node is the right
// trade: O(1) child lookup, no hashing, at the cost of 26 pointers per node.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: 26-way array children. insert/search/startsWith all O(len). PRIMARY.
// search vs startsWith differ by exactly one line: search needs the terminal flag, startsWith does not.
// Nodes are owned by a deque<Node> pool so the destructor is trivial and there is no recursive delete.
class Trie {
    struct Node {
        array<Node*, 26> next{};      // value-initialized: all nullptr
        bool word = false;            // a word ENDS here (not just a prefix passing through)
    };
    deque<Node> pool;                 // deque: stable addresses across growth, unlike vector
    Node* root;

    Node* newNode() { pool.emplace_back(); return &pool.back(); }

    // Walk s from the root, return the node it lands on, or nullptr if the path breaks.
    Node* walk(const string& s) const {
        Node* cur = root;
        for (char c : s) {
            cur = cur->next[c - 'a'];
            if (!cur) return nullptr;
        }
        return cur;
    }

public:
    Trie() { pool.emplace_back(); root = &pool.back(); }

    void insert(string word) {
        Node* cur = root;
        for (char c : word) {
            Node*& child = cur->next[c - 'a'];
            if (!child) child = newNode();
            cur = child;
        }
        cur->word = true;
    }

    bool search(string word) {
        Node* n = walk(word);
        return n && n->word;          // the path exists AND a word ends there
    }

    bool startsWith(string prefix) {
        return walk(prefix) != nullptr;   // the path existing is the whole answer
    }
};

// ===== Approach 2: hash-map children. Same complexity, O(distinct children) memory per node.
// Worth it when the alphabet is large or the trie is sparse (unicode, words with few shared stems);
// slower constant here because every step hashes.
class TrieMap {
    struct Node {
        unordered_map<char, unique_ptr<Node>> next;
        bool word = false;
    };
    Node root;

    const Node* walk(const string& s) const {
        const Node* cur = &root;
        for (char c : s) {
            auto it = cur->next.find(c);
            if (it == cur->next.end()) return nullptr;
            cur = it->second.get();
        }
        return cur;
    }

public:
    TrieMap() {}

    void insert(string word) {
        Node* cur = &root;
        for (char c : word) {
            auto& child = cur->next[c];
            if (!child) child = make_unique<Node>();
            cur = child.get();
        }
        cur->word = true;
    }

    bool search(string word) {
        const Node* n = walk(word);
        return n && n->word;
    }

    bool startsWith(string prefix) { return walk(prefix) != nullptr; }
};

#ifndef LEETCODE_SUBMIT
template <class T>
static void runAll() {
    {   // the exact sequence from the problem statement
        T t;                                  // ["Trie","insert","search","search","startsWith","insert","search"]
        t.insert("apple");                    // [[],["apple"],["apple"],["app"],["app"],["app"],["app"]]
        assert(t.search("apple") == true);    // -> [null,null,true,false,true,null,true]
        assert(t.search("app") == false);     // "app" is only a prefix so far
        assert(t.startsWith("app") == true);
        t.insert("app");
        assert(t.search("app") == true);      // now it is a word
    }
    {   // one word is a strict prefix of another, both directions
        T t;
        t.insert("app");
        t.insert("apple");
        assert(t.search("app") && t.search("apple"));
        assert(!t.search("appl"));            // interior node, no terminal flag
        assert(t.startsWith("appl"));
        assert(!t.startsWith("apq"));
    }
    {   // single character, absent queries, re-insert
        T t;
        t.insert("a");
        assert(t.search("a") && t.startsWith("a"));
        assert(!t.search("b") && !t.startsWith("b"));
        assert(!t.search("ab"));               // longer than any stored word
        assert(!t.startsWith("ab"));
        t.insert("a");                         // duplicate insert must not break anything
        assert(t.search("a"));
    }
    {   // shared stems: every prefix of "abcde" is a prefix, only the inserted ones are words
        T t;
        t.insert("abcde");
        t.insert("abx");
        for (int len = 1; len <= 5; ++len) assert(t.startsWith(string("abcde").substr(0, len)));
        assert(t.search("abcde") && t.search("abx"));
        assert(!t.search("abc") && !t.search("ab") && !t.search("abcd"));
        assert(!t.startsWith("abz"));
    }
    {   // stress: 20000 distinct 5-letter words, plus a 2000-char word at the stated length limit
        T t;
        vector<string> words;
        for (int i = 0; i < 20000; ++i) {
            string w = "aaaaa";
            for (int k = 0, v = i; k < 5; ++k, v /= 26) w[4 - k] = char('a' + v % 26);
            words.push_back(w);
            t.insert(w);
        }
        for (const string& w : words) { assert(t.search(w)); assert(t.startsWith(w.substr(0, 3))); }
        assert(!t.search("zzzzzz"));
        string longWord(2000, 'q');
        t.insert(longWord);
        assert(t.search(longWord));
        assert(t.startsWith(longWord.substr(0, 1999)));
        assert(!t.search(longWord.substr(0, 1999)));
    }
}

int main() {
    runAll<Trie>();
    runAll<TrieMap>();
    puts("implement-trie-prefix-tree: ok");
}
#endif
