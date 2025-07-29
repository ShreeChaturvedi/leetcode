#include <cassert>
#include <array>
#include <string>
#include <cstddef>

// Trie with a '.' wildcard. add_word inserts one letter per node; search DFS
// follows one child for a concrete letter and fans across all children for a dot.
struct TrieNode {
    std::array<TrieNode*, 26> kids{};
    bool word = false;
};

class WordDictionary {
public:
    WordDictionary() : root_(new TrieNode()) {}
    ~WordDictionary() { free_node(root_); }

    // walk the word, creating nodes, and flag the last as a word end
    void add_word(const std::string& w) {
        TrieNode* node = root_;
        for (const char ch : w) {
            if (node->kids[ch - 'a'] == nullptr) {
                node->kids[ch - 'a'] = new TrieNode();
            }
            node = node->kids[ch - 'a'];
        }
        node->word = true;
    }

    bool search(const std::string& w) const {
        return dfs(root_, w, 0);
    }

private:
    TrieNode* root_;

    // '.' fans across all 26 kids, first true short-circuits
    static bool dfs(TrieNode* node, const std::string& w, std::size_t i) {
        if (node == nullptr) {
            return false;                     // fell off the trie
        }
        if (i == w.size()) {
            return node->word;                // consumed w, is this a word end
        }
        if (w[i] == '.') {
            for (TrieNode* kid : node->kids) {
                if (dfs(kid, w, i + 1)) {
                    return true;              // a branch survived, done
                }
            }
            return false;                     // every branch died
        }
        return dfs(node->kids[w[i] - 'a'], w, i + 1);
    }

    static void free_node(TrieNode* n) {
        if (n == nullptr) {
            return;
        }
        for (TrieNode* k : n->kids) {
            free_node(k);
        }
        delete n;
    }
};

int main() {
    WordDictionary d;
    d.add_word("bad");
    d.add_word("dad");
    d.add_word("mad");

    // examples
    assert(d.search("pad") == false);     // no such word
    assert(d.search("bad") == true);      // exact
    assert(d.search(".ad") == true);      // dot fans, all three match
    assert(d.search("b..") == true);      // one branch, two dots

    // more dots
    assert(d.search("...") == true);      // any 3-letter stored word
    assert(d.search(".a.") == true);
    assert(d.search("..d") == true);
    assert(d.search(".") == false);       // no single-letter word exists
    assert(d.search("ba") == false);      // prefix, not a word end
    assert(d.search("badd") == false);    // longer than any stored word

    // edge: single-letter words and empty query
    WordDictionary e;
    e.add_word("a");
    assert(e.search("a") == true);
    assert(e.search(".") == true);        // dot matches the lone letter
    assert(e.search("b") == false);
    assert(e.search("") == false);        // nothing consumed, root is not a word

    return 0;
}
