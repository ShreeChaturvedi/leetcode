#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

// anagrams share one 26-count signature, so count instead of sort
// std::hash<std::array<int, 26>> does not exist and cannot legally be added,
// so the map takes a hash functor as its third template argument
struct count_hash {
    std::size_t operator()(const std::array<int, 26>& counts) const noexcept {
        std::size_t h = 0;
        for (const int x : counts) h = h * 31 + x;   // odd, > 26, 2^5 - 1
        return h;
    }
};

// invariant: groups[key] holds every word seen with letter counts equal to key
std::vector<std::vector<std::string>> group_anagrams(const std::vector<std::string>& strs) {
    std::unordered_map<std::array<int, 26>, std::vector<std::string>, count_hash> groups;
    for (const std::string& s : strs) {
        std::array<int, 26> key{};                   // zeroed counts
        for (const char ch : s) ++key[ch - 'a'];
        groups[key].push_back(s);
    }

    std::vector<std::vector<std::string>> result;
    result.reserve(groups.size());
    for (auto& [key, group] : groups) result.push_back(std::move(group));
    return result;
}

// normalize for comparison: sort words inside each group, then sort the groups
static std::vector<std::vector<std::string>> normalized(std::vector<std::vector<std::string>> groups) {
    for (auto& g : groups) std::ranges::sort(g);
    std::ranges::sort(groups);
    return groups;
}

int main() {
    assert(normalized(group_anagrams({"eat", "tea", "tan", "ate", "nat", "bat"})) ==
           normalized({{"eat", "tea", "ate"}, {"tan", "nat"}, {"bat"}}));
    assert(normalized(group_anagrams({""})) == normalized({{""}}));
    assert(normalized(group_anagrams({"a"})) == normalized({{"a"}}));
    // same letter set, different counts: must NOT merge
    assert(normalized(group_anagrams({"aab", "abb", "bab", "aba"})) ==
           normalized({{"aab", "aba"}, {"abb", "bab"}}));
    // duplicate words land in the same group twice
    assert(normalized(group_anagrams({"ab", "ba", "ab"})) ==
           normalized({{"ab", "ba", "ab"}}));
    return 0;
}
