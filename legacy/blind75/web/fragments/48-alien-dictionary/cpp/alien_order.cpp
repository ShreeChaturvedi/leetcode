#include <string>
#include <vector>
#include <array>
#include <queue>
#include <cassert>

// Each adjacent word pair's first differing char is one precedence edge a -> b.
// Kahn topo-sort the letters that appear; a leftover letter means a cycle -> empty.
std::string alien_order(const std::vector<std::string>& words) {
    std::array<std::array<bool, 26>, 26> edge{};   // edge[a][b]: a precedes b
    std::array<int, 26> indeg{};
    std::array<bool, 26> seen{};
    for (const std::string& w : words)
        for (const char ch : w) seen[ch - 'a'] = true;
    for (std::size_t i = 0; i + 1 < words.size(); ++i) {
        const std::string& a = words[i];
        const std::string& b = words[i + 1];
        std::size_t j = 0;
        while (j < a.size() && j < b.size() && a[j] == b[j]) ++j;
        if (j == b.size() && j < a.size()) return "";   // prefix trap
        if (j == a.size() || j == b.size()) continue;
        int u = a[j] - 'a', v = b[j] - 'a';
        if (!edge[u][v]) { edge[u][v] = true; ++indeg[v]; }
    }
    std::queue<int> ready;
    std::size_t letters = 0;
    for (int c = 0; c < 26; ++c) {
        if (!seen[c]) continue;
        ++letters;
        if (indeg[c] == 0) ready.push(c);
    }
    std::string order;
    while (!ready.empty()) {
        int u = ready.front();
        ready.pop();
        order.push_back(static_cast<char>('a' + u));
        for (int v = 0; v < 26; ++v)
            if (edge[u][v] && --indeg[v] == 0) ready.push(v);
    }
    return order.size() == letters ? order : "";
}

int main() {
    assert(alien_order({"wrt", "wrf", "er", "ett", "rftt"}) == "wertf");  // the animation graph
    assert(alien_order({"z", "x"}) == "zx");                              // one edge, one order
    assert(alien_order({"ab", "ba"}) == "ab");                            // only a before b matters
    assert(alien_order({"z", "x", "z"}) == "");                           // z<x<z is a cycle
    assert(alien_order({"abc", "ab"}) == "");                             // prefix trap, out of order
    assert(alien_order({"abc"}) == "abc");                               // edge: lone word, isolated letters
    return 0;
}
