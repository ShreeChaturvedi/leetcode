// Group Anagrams
#include <vector>
#include <string>
#include <unordered_map>
#include <ranges>
#include <utility>

// Sort each string to a canonical signature, group by it. O(N*K log K), N strings, K = max length.
// Alternative O(N*K): use a 26-count frequency signature as the key (encode counts into a string
// key to avoid writing a custom std::hash). Wins only for long strings; here K<=100 so sort is fine.
std::vector<std::vector<std::string>> group_anagrams(const std::vector<std::string>& vec) {
    std::unordered_map<std::string, std::vector<std::string>> map;
    for (const std::string& e : vec) {
        std::string map_key = e;
        std::ranges::sort(map_key);
        map[map_key].push_back(e);      // key by the sorted signature, store the original
    }

    std::vector<std::vector<std::string>> result;
    result.reserve(map.size());
    for (auto& [k, v] : map) result.push_back(std::move(v));
    return result;
}

// ---- Alternative key: 26-count frequency signature, O(N*K) (no per-string sort) ----
// To hash an array/struct count-key directly (custom hash vs std::hash specialization),
// see ../../misc/hashing-composite-keys.md.

// "#c#c#..." string-encoded key: no custom hash (std::string is hashable).
// The '#' delimiter is REQUIRED, else a=1,b=1 -> "11" collides with a=11 -> "11".
static std::string encode_counts(const std::string& s) {
    int count[26] = {};
    for (char ch : s) ++count[ch - 'a'];
    std::string key;
    for (int i = 0; i < 26; ++i) { key += '#'; key += std::to_string(count[i]); }
    return key;                                           // e.g. "#1#0#0#...#2"
}

std::vector<std::vector<std::string>> group_anagrams_enc(const std::vector<std::string>& strs) {
    std::unordered_map<std::string, std::vector<std::string>> map;
    for (const std::string& s : strs) map[encode_counts(s)].push_back(s);
    std::vector<std::vector<std::string>> result;
    result.reserve(map.size());
    for (auto& [k, v] : map) result.push_back(std::move(v));
    return result;
}
