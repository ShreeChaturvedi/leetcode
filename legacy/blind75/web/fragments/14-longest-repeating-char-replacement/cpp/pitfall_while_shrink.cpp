// PITFALL PROOF: shrink with a while loop instead of an if. Compiles clean, still correct.
// maxFreq only rises, so a fresh window is at most one over budget and this while runs at most
// once -> identical to the if, no wasted work. The if just states that invariant directly.
#include <cassert>
#include <string>
#include <array>
#include <algorithm>

int char_replacement(const std::string& s, int k) {
    std::array<int, 26> count{};
    int left = 0, maxFreq = 0, result = 0;
    int n = static_cast<int>(s.size());
    for (int right = 0; right < n; ++right) {
        maxFreq = std::max(maxFreq, ++count[s[right] - 'A']);
        while ((right - left + 1) - maxFreq > k) {     // provably iterates at most once here
            --count[s[left] - 'A'];
            ++left;
        }
        result = std::max(result, right - left + 1);
    }
    return result;
}

int main() {
    // same answers as the if version: the while never iterates more than once
    assert(char_replacement("ABAB", 2) == 4);
    assert(char_replacement("AABABBA", 1) == 4);
    assert(char_replacement("AAAA", 0) == 4);
    assert(char_replacement("ABCDE", 0) == 1);         // edge: all distinct, k=0
    return 0;
}
