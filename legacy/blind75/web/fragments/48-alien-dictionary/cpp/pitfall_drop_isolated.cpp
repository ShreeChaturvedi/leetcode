#include <string>
#include <vector>
#include <array>
#include <queue>
#include <set>
#include <cassert>

// PITFALL PROOF: node set built only from edge endpoints. Compiles clean, wrong result.
// A letter that appears in the words but never as a first-diff char has no edge, so it
// never enters `nodes` and is dropped from the answer even though it must be ordered.
std::string alien_order(const std::vector<std::string>& words) {
    std::array<std::array<bool, 26>, 26> edge{};
    std::array<int, 26> indeg{};
    std::set<int> nodes;                          // BUG: only letters that took part in an edge
    for (std::size_t i = 0; i + 1 < words.size(); ++i) {
        const std::string& a = words[i];
        const std::string& b = words[i + 1];
        std::size_t j = 0;
        while (j < a.size() && j < b.size() && a[j] == b[j]) ++j;
        if (j == b.size() && j < a.size()) return "";
        if (j == a.size() || j == b.size()) continue;
        int u = a[j] - 'a', v = b[j] - 'a';
        if (!edge[u][v]) { edge[u][v] = true; ++indeg[v]; }
        nodes.insert(u);
        nodes.insert(v);
    }
    std::queue<int> ready;
    for (const int c : nodes) {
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
    return order.size() == nodes.size() ? order : "";
}

int main() {
    // ["ab","ad"] constrains b before d. 'a' appears but is never a first-diff char, so a
    // correct answer still contains it. This drops 'a' and wrongly returns "bd".
    assert(alien_order({"ab", "ad"}) == "bd");
    return 0;
}
