// PITFALL PROOF: correct answer, wrong complexity. std::find walks the whole dict
// on every (j, i) pair, so the O(n^2) fill balloons toward O(n^2 * dict * L).
// The results still match, proving the defect is efficiency, not correctness.
#include <cassert>
#include <algorithm>
#include <string>
#include <vector>

bool word_break(const std::string& s, const std::vector<std::string>& dict) {
    std::size_t n = s.size();
    std::vector<bool> dp(n + 1, false);
    dp[0] = true;
    for (std::size_t i = 1; i <= n; ++i) {
        for (std::size_t j = 0; j < i; ++j) {
            // BUG: linear scan of the dict instead of a hash set
            if (dp[j] && std::find(dict.begin(), dict.end(), s.substr(j, i - j)) != dict.end()) {
                dp[i] = true;
                break;
            }
        }
    }
    return dp[n];
}

int main() {
    // right answers, just slowly
    assert(word_break("leetcode", {"leet", "code"}) == true);
    assert(word_break("catsandog", {"cats", "dog", "sand", "and", "cat"}) == false);
    return 0;
}
