// PITFALL PROOF: special-cases a trailing dot and returns true when a child
// merely exists, never checking that child's word flag. Compiles clean, wrong result.
#include <cassert>
#include <array>
#include <string>
#include <cstddef>

struct TrieNode {
    std::array<TrieNode*, 26> kids{};
    bool word = false;
};

class WordDictionary {
public:
    WordDictionary() : root_(new TrieNode()) {}
    ~WordDictionary() { free_node(root_); }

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

    // BUG: a trailing dot returns true if any child exists, ignoring child->word
    static bool dfs(TrieNode* node, const std::string& w, std::size_t i) {
        if (node == nullptr) {
            return false;
        }
        if (i == w.size()) {
            return node->word;
        }
        if (w[i] == '.') {
            if (i + 1 == w.size()) {
                for (TrieNode* kid : node->kids) {
                    if (kid != nullptr) {
                        return true;          // a child exists, call it a match
                    }
                }
                return false;
            }
            for (TrieNode* kid : node->kids) {
                if (dfs(kid, w, i + 1)) {
                    return true;
                }
            }
            return false;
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

    // b -> a exists, and the trailing dot returns true off that child,
    // though no two-letter word was ever stored. Correct answer is false.
    assert(d.search("b.") == true);       // BUG: should be false
    // real matches still pass, so the bug hides:
    assert(d.search(".ad") == true);
    assert(d.search("bad") == true);
    return 0;
}
