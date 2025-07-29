// PITFALL PROOF: children are raw owning pointers with no destructor.
// Compiles clean and returns correct answers. The only defect is memory:
// every `new TrieNode` leaks because nothing ever deletes it.
// (Build with -fsanitize=address,leak or run under valgrind to see the leaks.)
#include <array>
#include <string>
#include <cassert>

struct TrieNode {
    TrieNode* kids[26] = {};       // owns them by convention only
    bool is_word = false;
    // no destructor: none of these children are ever freed
};

class Trie {
    TrieNode root;
    const TrieNode* walk(const std::string& s) const {
        const TrieNode* node = &root;
        for (const char c : s) {
            node = node->kids[c - 'a'];
            if (node == nullptr) return nullptr;
        }
        return node;
    }
public:
    void insert(const std::string& word) {
        TrieNode* node = &root;
        for (const char c : word) {
            if (node->kids[c - 'a'] == nullptr) {
                node->kids[c - 'a'] = new TrieNode();   // leaks: no owner
            }
            node = node->kids[c - 'a'];
        }
        node->is_word = true;
    }
    bool search(const std::string& word) const {
        const TrieNode* node = walk(word);
        return node != nullptr && node->is_word;
    }
};

int main() {
    Trie t;
    t.insert("app");
    t.insert("apple");
    // Behaviorally correct; the bug is that these nodes are never reclaimed.
    assert(t.search("app") == true);
    assert(t.search("appl") == false);
    return 0;
}
