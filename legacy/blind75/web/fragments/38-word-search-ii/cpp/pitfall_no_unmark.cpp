// PITFALL PROOF: marks a cell visited but never restores it on backtrack. After the
// first walk a used cell stays '#' forever, so later walks skip it and legitimate
// words that cross it are missed. Compiles clean, wrong result (misses words).
#include <cassert>
#include <array>
#include <string>
#include <vector>
#include <algorithm>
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

// BUG: sets board[r][c] = '#' but never sets it back to ch before returning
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
        found.push_back(nxt->word);
        nxt->word.clear();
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
    // missing: board[r][c] = ch;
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
    // "ab" search marks (0,0) and (0,1) and never frees them, so the later "bc"
    // search finds no live 'b' to start from and the word is missed
    Grid b = {{'a', 'b', 'c'}};
    auto r = find_words(b, {"ab", "bc"});
    std::sort(r.begin(), r.end());
    // BUG: only "ab" survives, "bc" is lost
    assert((r == std::vector<std::string>{"ab"}));
    return 0;
}
