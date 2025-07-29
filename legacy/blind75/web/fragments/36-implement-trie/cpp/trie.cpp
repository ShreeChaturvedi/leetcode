#include <array>
#include <memory>
#include <string>
#include <cassert>

// each node owns 26 child slots (a..z) plus an end-of-word flag
struct TrieNode {
    std::array<std::unique_ptr<TrieNode>, 26> kids;
    bool is_word = false;
};

class Trie {
    TrieNode root;
    // follow letters from root, return node reached or nullptr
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
    // whole word: path exists AND lands on a flag
    bool search(const std::string& word) const {
        const TrieNode* node = walk(word);
        return node != nullptr && node->is_word;
    }
    // prefix: the path just needs to exist
    bool starts_with(const std::string& prefix) const {
        return walk(prefix) != nullptr;
    }
};

int main() {
    Trie t;
    t.insert("app");
    t.insert("apple");

    // the animation's examples
    assert(t.search("app") == true);          // exact word, is_word set
    assert(t.starts_with("app") == true);     // prefix exists
    assert(t.search("appl") == false);        // node exists, but no flag
    assert(t.search("apple") == true);
    assert(t.starts_with("appl") == true);    // still a valid prefix
    assert(t.starts_with("b") == false);      // absent branch
    assert(t.search("apples") == false);      // walks off the end

    // edge case: the empty string. an empty prefix always matches the root,
    // but an empty word is only "found" if "" was actually inserted.
    assert(t.starts_with("") == true);
    assert(t.search("") == false);
    Trie e;
    e.insert("");
    assert(e.search("") == true);             // the root node itself is flagged

    return 0;
}
