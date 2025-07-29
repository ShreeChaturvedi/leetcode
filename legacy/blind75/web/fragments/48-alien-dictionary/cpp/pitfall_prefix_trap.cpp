#include <string>
#include <vector>
#include <array>
#include <queue>
#include <cassert>

// PITFALL PROOF: no prefix-trap guard. Compiles clean, wrong result.
// When b is a proper prefix of a, the scan ends with no differing char, so no edge is
// added and nothing flags the out-of-order words. An impossible input reports a full order.
std::string alien_order(const std::vector<std::string>& words) {
    std::array<std::array<bool, 26>, 26> edge{};
    std::array<int, 26> indeg{};
    std::array<bool, 26> seen{};
    for (const std::string& w : words)
        for (const char ch : w) seen[ch - 'a'] = true;
    for (std::size_t i = 0; i + 1 < words.size(); ++i) {
        const std::string& a = words[i];
        const std::string& b = words[i + 1];
        std::size_t j = 0;
        while (j < a.size() && j < b.size() && a[j] == b[j]) ++j;
        // BUG: missing  if (j == b.size() && j < a.size()) return "";
        if (j < a.size() && j < b.size()) {
            int u = a[j] - 'a', v = b[j] - 'a';
            if (!edge[u][v]) { edge[u][v] = true; ++indeg[v]; }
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
    // "abc" before "ab" is invalid (a word before its own prefix): real answer is "".
    // With no guard no edge forms, so this wrongly returns a full alphabet instead.
    assert(alien_order({"abc", "ab"}) == "abc");
    return 0;
}
