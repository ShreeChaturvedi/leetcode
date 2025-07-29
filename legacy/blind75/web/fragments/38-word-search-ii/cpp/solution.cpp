#include <cassert>
#include <array>
#include <string>
#include <vector>
#include <algorithm>
#include <cstddef>

// One trie of every target word, then ONE dfs over the whole grid: descend into a
// cell only while the trie still holds that prefix, collect the string stashed at a
// terminal node, and clear that string on first find so a word reports exactly once.
struct TrieNode {
    std::array<TrieNode*, 26> kids{};
    std::string word;                        // full word at a terminal, empty otherwise
};

using Grid = std::vector<std::vector<char>>;

// standard insert of every word, storing the word itself at its final node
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

// descend while the trie holds this prefix, collect at terminals, undo on the way out
void dfs(Grid& board, std::size_t r, std::size_t c, TrieNode* node,
         std::vector<std::string>& found) {
    char ch = board[r][c];
    if (ch == '#') {
        return;                              // cell already on this path
    }
    TrieNode* nxt = node->kids[ch - 'a'];
    if (nxt == nullptr) {
        return;                              // no word has this prefix, prune
    }
    if (!nxt->word.empty()) {
        found.push_back(nxt->word);
        nxt->word.clear();                   // erase it, so it reports once
    }
    board[r][c] = '#';                       // mark visited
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
    board[r][c] = ch;                        // unmark on backtrack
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
    // LeetCode example 1: eat and oath are spellable, pea and rain are not
    Grid b1 = {
        {'o', 'a', 'a', 'n'},
        {'e', 't', 'a', 'e'},
        {'i', 'h', 'k', 'r'},
        {'i', 'f', 'l', 'v'},
    };
    auto r1 = find_words(b1, {"oath", "pea", "eat", "rain"});
    std::sort(r1.begin(), r1.end());
    assert((r1 == std::vector<std::string>{"eat", "oath"}));

    // LeetCode example 2: "abcb" would have to reuse a 'b', so nothing matches
    Grid b2 = {{'a', 'b'}, {'c', 'd'}};
    auto r2 = find_words(b2, {"abcb"});
    assert(r2.empty());

    // the animation's grid: all three words reachable, art reachable two ways
    Grid b3 = {
        {'e', 'a', 't'},
        {'a', 'r', 'z'},
        {'k', 't', 'q'},
    };
    auto r3 = find_words(b3, {"eat", "ear", "art"});
    std::sort(r3.begin(), r3.end());
    assert((r3 == std::vector<std::string>{"art", "ear", "eat"}));

    // dedup: art can be spelled from two different 'a' cells, reported once
    Grid b4 = {
        {'e', 'a', 't'},
        {'a', 'r', 'z'},
        {'k', 't', 'q'},
    };
    auto r4 = find_words(b4, {"art"});
    assert((r4 == std::vector<std::string>{"art"}));

    // edge: single cell matches its own letter, but cannot supply two letters
    Grid b5 = {{'a'}};
    assert((find_words(b5, {"a"}) == std::vector<std::string>{"a"}));
    Grid b6 = {{'a'}};
    assert(find_words(b6, {"aa"}).empty());

    // edge: no words to search returns nothing
    Grid b7 = {{'a', 'b'}, {'c', 'd'}};
    assert(find_words(b7, {}).empty());

    return 0;
}
