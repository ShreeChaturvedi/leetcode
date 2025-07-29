// PITFALL SNIPPET (compiles and even groups correctly, wrong on purpose):
// hash_combine-style mixer written from memory. The constant is misremembered,
// boost's is 0x9e3779b97f4a7c15 and this says ...7b15. Nobody at a whiteboard
// can verify or rederive it, which is the trap. Fold with h = h * 31 + x instead.
#include <array>
#include <cassert>
#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

struct count_hash {
    std::size_t operator()(const std::array<int, 26>& counts) const noexcept {
        std::size_t h = 0;
        for (const int x : counts) h ^= x + 0x9e3779b97f4a7b15 + (h << 6) + (h >> 2);
        return h;
    }
};

int main() {
    // still "works": the wrongness is unauditability, not a failing test
    std::unordered_map<std::array<int, 26>, std::vector<std::string>, count_hash> groups;
    std::array<int, 26> a{};
    ++a[4]; ++a[0]; ++a[19];                       // "eat" counts
    groups[a].push_back("eat");
    groups[a].push_back("tea");
    assert(groups.size() == 1 && groups[a].size() == 2);
    return 0;
}
