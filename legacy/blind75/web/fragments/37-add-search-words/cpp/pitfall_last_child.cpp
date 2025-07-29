// PITFALL PROOF: the dot fan-out keeps only the last child's result instead of
// short-circuiting on the first true. Compiles clean, wrong result.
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

    // BUG: matched is overwritten each iteration, so it holds only slot 25 ('z')
    static bool dfs(TrieNode* node, const std::string& w, std::size_t i) {
        if (node == nullptr) {
            return false;
        }
        if (i == w.size()) {
            return node->word;
        }
        if (w[i] == '.') {
            bool matched = false;
            for (TrieNode* kid : node->kids) {
                matched = dfs(kid, w, i + 1);   // keep the last child's result
            }
            return matched;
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

    // slot 25 ('z') is null, so matched ends false though bad/dad/mad all match:
    assert(d.search(".ad") == false);     // BUG: should be true
    // no-dot searches never enter the broken loop, so they still pass:
    assert(d.search("bad") == true);
    assert(d.search("pad") == false);
    return 0;
}
