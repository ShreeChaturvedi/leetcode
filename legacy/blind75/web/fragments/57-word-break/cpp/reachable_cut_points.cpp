#include <cassert>
#include <string>
#include <vector>
#include <unordered_set>

// dp[i] = prefix s[0..i) splits into dict words, cut i reachable
bool word_break(const std::string& s, const std::vector<std::string>& dict) {
    std::unordered_set<std::string> words(dict.begin(), dict.end());
    std::size_t n = s.size();
    std::vector<bool> dp(n + 1, false);
    dp[0] = true;                                      // empty prefix is reachable
    for (std::size_t i = 1; i <= n; ++i) {
        for (std::size_t j = 0; j < i; ++j) {
            if (dp[j] && words.contains(s.substr(j, i - j))) {
                dp[i] = true;                          // cut i reachable from cut j
                break;
            }
        }
    }
    return dp[n];
}

int main() {
    assert(word_break("leetcode", {"leet", "code"}) == true);
    assert(word_break("applepenapple", {"apple", "pen"}) == true);
    assert(word_break("catsandog", {"cats", "dog", "sand", "and", "cat"}) == false);
    assert(word_break("aaaaaaa", {"aaaa", "aaa"}) == true);   // one word reused across the split
    assert(word_break("a", {"a"}) == true);
    assert(word_break("a", {"b"}) == false);                  // single char, no match, edge
    return 0;
}
