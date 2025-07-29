// PITFALL PROOF: dp[0] is never set true. Compiles clean, always returns false.
// The bug is purely the missing seed: with no reachable cut, dp[j] is false for
// every j, so no slice is ever tested and nothing lights up.
#include <cassert>
#include <string>
#include <vector>
#include <unordered_set>

bool word_break(const std::string& s, const std::vector<std::string>& dict) {
    std::unordered_set<std::string> words(dict.begin(), dict.end());
    std::size_t n = s.size();
    std::vector<bool> dp(n + 1, false);
    // BUG: no dp[0] = true seed
    for (std::size_t i = 1; i <= n; ++i) {
        for (std::size_t j = 0; j < i; ++j) {
            if (dp[j] && words.contains(s.substr(j, i - j))) {
                dp[i] = true;
                break;
            }
        }
    }
    return dp[n];
}

int main() {
    // a plainly splittable string comes back false: no cut is ever reachable
    assert(word_break("leetcode", {"leet", "code"}) == false);
    assert(word_break("a", {"a"}) == false);
    return 0;
}
