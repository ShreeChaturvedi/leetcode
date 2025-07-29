#include <algorithm>
#include <cassert>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

// sort a copy of each word, the sorted string names its group
// invariant: groups[key] holds every word seen whose sorted letters equal key
std::vector<std::vector<std::string>> group_anagrams(const std::vector<std::string>& strs) {
    std::unordered_map<std::string, std::vector<std::string>> groups;
    for (const std::string& s : strs) {
        std::string key = s;
        std::ranges::sort(key);
        groups[key].push_back(s);      // key by the sorted copy, store the original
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
