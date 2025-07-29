#include <string>
#include <vector>
#include <array>
#include <queue>
#include <algorithm>
#include <cassert>

// PITFALL PROOF: adds an edge at every differing position, not just the first.
// Compiles clean, wrong result. Only the first difference is a real constraint; later
// positions are unordered, so scanning past it invents edges and can fabricate a cycle.
std::string alien_order(const std::vector<std::string>& words) {
    std::array<std::array<bool, 26>, 26> edge{};
    std::array<int, 26> indeg{};
    std::array<bool, 26> seen{};
    for (const std::string& w : words)
        for (const char ch : w) seen[ch - 'a'] = true;
    for (std::size_t i = 0; i + 1 < words.size(); ++i) {
        const std::string& a = words[i];
        const std::string& b = words[i + 1];
        std::size_t m = std::min(a.size(), b.size());
        for (std::size_t k = 0; k < m; ++k) {   // BUG: no break after the first difference
            if (a[k] != b[k]) {
                int u = a[k] - 'a', v = b[k] - 'a';
                if (!edge[u][v]) { edge[u][v] = true; ++indeg[v]; }
            }
        }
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
    // ["ab","ba"]: the only real constraint is a before b, so the answer is "ab".
    // Scanning every column adds a->b AND b->a, a false cycle, so this wrongly returns "".
    assert(alien_order({"ab", "ba"}) == "");
    return 0;
}
