// group-anagrams | LC 49 | Medium | https://leetcode.com/problems/group-anagrams/
// Approaches: 1) sorted-string key O(N*K log K)  2) 26-count encoded key O(N*K)  <- primary
// C++ only: same hash-map-of-canonical-keys idea everywhere.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: 26-count signature as the key. Time O(N*K), Space O(N*K). PRIMARY.
// N = number of strings, K = max string length. No per-string sort.
// The key is built as "#c0#c1#...#c25". The '#' delimiters are REQUIRED: without them
// a=1,b=1 encodes to "11" and collides with a=11 encoding to "11".
// (Encoding into a string sidesteps writing a std::hash specialization for array<int,26>.)
class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, vector<string>> groups;
        for (const string& s : strs) {
            int count[26] = {};
            for (char c : s) ++count[c - 'a'];
            string key;
            for (int i = 0; i < 26; ++i) { key += '#'; key += to_string(count[i]); }
            groups[key].push_back(s);
        }
        vector<vector<string>> out;
        out.reserve(groups.size());
        for (auto& [k, v] : groups) out.push_back(std::move(v));
        return out;
    }
};

// ===== Approach 1: sorted string as the key. Time O(N*K log K), Space O(N*K).
// The obvious canonical form of a multiset of letters. With K <= 100 the log K factor is
// nothing, so in practice this is the one to write in an interview; approach 2 is the
// answer to "can you drop the sort?".
class SolutionSortKey {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, vector<string>> groups;
        for (const string& s : strs) {
            string key = s;
            sort(key.begin(), key.end());
            groups[key].push_back(s);
        }
        vector<vector<string>> out;
        out.reserve(groups.size());
        for (auto& [k, v] : groups) out.push_back(std::move(v));
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
// Both the group order and the order within a group are unspecified. Canonicalize before comparing.
static vector<vector<string>> norm(vector<vector<string>> g) {
    for (auto& v : g) sort(v.begin(), v.end());
    sort(g.begin(), g.end());
    return g;
}
static void check(vector<string> strs, vector<vector<string>> want) {
    want = norm(std::move(want));
    assert(norm(Solution().groupAnagrams(strs)) == want);
    assert(norm(SolutionSortKey().groupAnagrams(strs)) == want);
}
int main() {
    check({"eat", "tea", "tan", "ate", "nat", "bat"},           // sample 1
          {{"bat"}, {"nat", "tan"}, {"ate", "eat", "tea"}});
    check({""}, {{""}});                                        // sample 2: empty string is its own group
    check({"a"}, {{"a"}});                                      // sample 3
    check({"", "", "b"}, {{"", ""}, {"b"}});                    // duplicate empty strings group together
    check({"abc", "abc"}, {{"abc", "abc"}});                    // exact duplicates stay in one group
    check({"ab", "ba", "aab", "aba", "baa"},                    // different lengths never mix
          {{"ab", "ba"}, {"aab", "aba", "baa"}});
    {                                                           // the case the naive "same char set"
        vector<string> s{"aab", "abb"};                         // key would wrongly merge
        assert(Solution().groupAnagrams(s).size() == 2);
    }
    {                                                           // N = 1e4, K = 100: O(N^2) pairwise dies
        vector<string> big;
        big.reserve(10000);
        mt19937 rng(1);
        for (int i = 0; i < 10000; ++i) {
            string s(100, 'a');
            for (int j = 0; j < i % 100; ++j) s[j] = 'b';        // vary the COUNT of 'b', not its
            shuffle(s.begin(), s.end(), rng);                    // position: position is what an
            big.push_back(s);                                   // anagram key must ignore
        }
        auto got = Solution().groupAnagrams(big);
        assert(got.size() == 100);
        for (auto& g : got) assert(g.size() == 100);
    }
    puts("group-anagrams: ok");
}
#endif
