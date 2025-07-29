// PITFALL PROOF: search omits the is_word check, so it accepts any prefix.
// Compiles clean. The only defect is prefix-vs-word: search behaves like starts_with.
#include <array>
#include <memory>
#include <string>
#include <cassert>

struct TrieNode {
    std::array<std::unique_ptr<TrieNode>, 26> kids;
    bool is_word = false;
};

class Trie {
    TrieNode root;
    const TrieNode* walk(const std::string& s) const {
        const TrieNode* node = &root;
        for (const char c : s) {
            node = node->kids[c - 'a'].get();
            if (node == nullptr) return nullptr;
        }
        return node;
    }
public:
    void insert(const std::string& word) {
        TrieNode* node = &root;
        for (const char c : word) {
            auto& slot = node->kids[c - 'a'];
            if (slot == nullptr) slot = std::make_unique<TrieNode>();
            node = slot.get();
        }
        node->is_word = true;
    }
    // BUG: returns true for any reachable node, flag never checked
    bool search(const std::string& word) const {
        const TrieNode* node = walk(word);
        return node != nullptr;
    }
};

int main() {
    Trie t;
    t.insert("apple");
    // "appl" was never inserted, only reachable as a prefix of "apple".
    // The correct search returns false here; the buggy one returns true.
    assert(t.search("appl") == true);   // WRONG: should be false
    assert(t.search("app") == true);    // WRONG: should be false
    return 0;
}
