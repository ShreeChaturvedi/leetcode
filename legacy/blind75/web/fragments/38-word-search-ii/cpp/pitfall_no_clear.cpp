// PITFALL PROOF: never clears a terminal after collecting it. A word spellable from
// two different cells is pushed once per path. Compiles clean, wrong result (dupes).
#include <cassert>
#include <array>
#include <string>
#include <vector>
#include <cstddef>

struct TrieNode {
    std::array<TrieNode*, 26> kids{};
    std::string word;
};

using Grid = std::vector<std::vector<char>>;

TrieNode* build_trie(const std::vector<std::string>& words) {
    TrieNode* root = new TrieNode();
    for (const std::string& w : words) {
        TrieNode* node = root;
        for (const char ch : w) {
            if (node->kids[ch - 'a'] == nullptr) {
                node->kids[ch - 'a'] = new TrieNode();
            }
            node = node->kids[ch - 'a'];
        }
        node->word = w;
    }
    return root;
}

void free_trie(TrieNode* node) {
    if (node == nullptr) {
        return;
    }
    for (TrieNode* k : node->kids) {
        free_trie(k);
    }
    delete node;
}

// BUG: collects the word but never clears nxt->word, so a second path reports it again
void dfs(Grid& board, std::size_t r, std::size_t c, TrieNode* node,
         std::vector<std::string>& found) {
    char ch = board[r][c];
    if (ch == '#') {
        return;
    }
    TrieNode* nxt = node->kids[ch - 'a'];
    if (nxt == nullptr) {
        return;
    }
    if (!nxt->word.empty()) {
        found.push_back(nxt->word);          // no nxt->word.clear() after this
    }
    board[r][c] = '#';
    if (r > 0) {
        dfs(board, r - 1, c, nxt, found);
    }
    if (r + 1 < board.size()) {
        dfs(board, r + 1, c, nxt, found);
    }
    if (c > 0) {
        dfs(board, r, c - 1, nxt, found);
    }
    if (c + 1 < board[0].size()) {
        dfs(board, r, c + 1, nxt, found);
    }
    board[r][c] = ch;
}

std::vector<std::string> find_words(Grid& board,
                                    const std::vector<std::string>& words) {
    TrieNode* root = build_trie(words);
    std::vector<std::string> found;
    for (std::size_t r = 0; r < board.size(); ++r) {
        for (std::size_t c = 0; c < board[0].size(); ++c) {
            dfs(board, r, c, root, found);
        }
    }
    free_trie(root);
    return found;
}

int main() {
    // art is spellable from a(0,1) and from a(1,0); both share r(1,1)-t(2,1)
    Grid b = {
        {'e', 'a', 't'},
        {'a', 'r', 'z'},
        {'k', 't', 'q'},
    };
    auto r = find_words(b, {"art"});
    // BUG: art is reported twice, once per starting cell
    assert((r == std::vector<std::string>{"art", "art"}));
    return 0;
}
